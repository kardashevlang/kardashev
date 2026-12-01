#!/bin/sh
# Build the native frontend from a seed, then rebuild it twice and compare its C.
set -eu

usage() {
    echo "Usage: $0 [--out DIR] [--seed RUST_KARD | --selfhost-seed KARD]"
    echo "By default, CC builds the checked-in C seed. The default output is target/selfhost."
}

die() {
    echo "bootstrap: $*" >&2
    exit 1
}

root=$(CDPATH= cd -P "$(dirname "$0")/.." && pwd)
out=$root/target/selfhost
seed=
seed_kind=
while [ "$#" -gt 0 ]; do
    case $1 in
        --out|--seed|--selfhost-seed)
            [ "$#" -ge 2 ] && [ -n "$2" ] || die "$1 requires a path"
            if [ "$1" = --out ]; then
                out=$2
            else
                [ -z "$seed" ] || die "specify just one seed"
                seed_kind=$1
                seed=$2
            fi
            shift 2
            ;;
        -h|--help) usage; exit 0 ;;
        *) usage >&2; die "unknown argument: $1" ;;
    esac
done

case $out in /*) ;; *) out=$PWD/$out ;; esac
mkdir -p "$out"
work=$(mktemp -d "$out/.kard-bootstrap.XXXXXXXX")
locked=no
publishing=no
cleanup() {
    status=$?
    trap - 0 HUP INT TERM
    if [ "$publishing" = yes ]; then
        # Backups are in the private staging directory. A marker accompanies
        # each attempted rename, including destinations that were absent.
        for path in bin/kard libexec/kardc lib/kard/std.ks; do
            name=${path##*/}
            [ -f "$work/install-$name" ] || continue
            if [ -e "$work/old-$name" ] || [ -L "$work/old-$name" ]; then
                mv -f "$work/old-$name" "$out/$path" || {
                    echo "bootstrap: could not restore $path; backups in $work" >&2
                    exit 1
                }
            else
                rm -f "$out/$path"
            fi
        done
    fi
    if [ "$locked" = yes ]; then rmdir "$out/.kard-publish-lock"; fi
    rm -rf "$work"
    exit "$status"
}
trap cleanup 0
trap 'exit 1' HUP INT TERM

src=$root/selfhost/compiler.ks
std=$root/crates/kardc/src/std.ks
cc=${CC:-cc}
# macOS may have a usable standalone SDK alongside an unavailable Xcode.
if [ -z "${CC:-}${DEVELOPER_DIR:-}" ] && [ -x /Library/Developer/CommandLineTools/usr/bin/clang ] && ! cc --version >/dev/null 2>&1; then
    export DEVELOPER_DIR=/Library/Developer/CommandLineTools
fi
compile_c() {
    # Match the Rust backend: diagnostics from generated C are shown on failure.
    "$cc" -std=c11 -ffp-contract=off -O2 "$1" -o "$2" 2>"$work/cc.log" || {
        cat "$work/cc.log" >&2
        die "C compilation failed for $1"
    }
}

if [ -z "$seed" ]; then
    compile_c "$root/selfhost/seed/kardc.c" "$work/stage0"
    "$work/stage0" program "$src" "$std" "$work/initial.c" --assume-checked
    compile_c "$work/initial.c" "$work/stage1"
elif [ "$seed_kind" = --selfhost-seed ]; then
    "$seed" build --assume-checked "$src" -o "$work/stage1"
else
    "$seed" build "$src" -o "$work/stage1"
fi

"$work/stage1" program "$src" "$std" "$work/stage1.c" --assume-checked
compile_c "$work/stage1.c" "$work/stage2"
"$work/stage2" program "$src" "$std" "$work/stage2.c" --assume-checked
cmp "$work/stage1.c" "$work/stage2.c" || die "stage 2 emitted different C for the compiler"
compile_c "$work/stage2.c" "$work/stage3"
"$work/stage3" program "$src" "$std" "$work/stage3.c" --assume-checked
cmp "$work/stage2.c" "$work/stage3.c" || die "stage 3 emitted different C for the compiler"

# Exercise the checked path independently of self-compilation.
"$work/stage3" program "$root/examples/hello.ks" "$std" "$work/hello.c"
compile_c "$work/hello.c" "$work/hello"
"$work/hello" > "$work/actual"
printf '%s\n' 45 999 > "$work/expected"
cmp "$work/expected" "$work/actual" || die "stage 3 compiled hello.ks incorrectly"

cp "$root/selfhost/kard" "$work/kard"
chmod 755 "$work/kard"
cp "$std" "$work/std.ks"
mv "$work/stage3" "$work/kardc"

# Serialize publication only. Replace the three owned files individually
# so a caller can also keep unrelated files under the installation prefix.
mkdir "$out/.kard-publish-lock" || die "cannot acquire publish lock in $out"
locked=yes
for dir in lib lib/kard libexec bin; do
    [ ! -L "$out/$dir" ] || die "cannot install through directory symlink: $out/$dir"
    mkdir -p "$out/$dir"
done
for path in lib/kard/std.ks libexec/kardc bin/kard; do
    if [ -e "$out/$path" ] || [ -L "$out/$path" ]; then
        [ -f "$out/$path" ] || die "expected a regular file: $out/$path"
        cp -pP "$out/$path" "$work/old-${path##*/}"
    fi
done
publishing=yes
for path in lib/kard/std.ks libexec/kardc bin/kard; do
    name=${path##*/}
    : > "$work/install-$name"
    mv -f "$work/$name" "$out/$path"
done
publishing=no
echo "Bootstrap verified. Installed $out/bin/kard"
