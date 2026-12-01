#!/bin/sh
# Exercise the installed, relocatable toolchain from an unrelated directory.
set -eu
root=$(CDPATH= cd -P "$(dirname "$0")/.." && pwd)
[ "$#" -le 1 ] || { echo "usage: $0 [path/to/bin/kard]" >&2; exit 2; }
launcher=
if [ "$#" -eq 1 ]; then
    case $1 in /*) launcher=$1 ;; *) launcher=$PWD/$1 ;; esac
fi

work=$(mktemp -d "${TMPDIR:-/tmp}/kard-cli.XXXXXXXX")
case $work in /*) ;; *) work=$PWD/$work ;; esac
trap 'rm -rf "$work"' 0
trap 'exit 1' HUP INT TERM
cd "$work"

fail() { echo "selfhost CLI test: $*" >&2; exit 1; }
expect_status() {
    want=$1
    shift
    status=0
    "$@" >stdout 2>stderr || status=$?
    if [ "$status" -ne "$want" ]; then
        cat stderr >&2
        fail "$*: expected exit $want, got $status"
    fi
}
expect_error() {
    [ ! -s stdout ] || fail "compiler diagnostic leaked to standard output"
    grep -F "$1" stderr >/dev/null || { cat stderr >&2; fail "missing diagnostic $1"; }
}

# An accidental runtime fallback to a bootstrap tool must fail even on a
# developer machine that has the original compiler installed.
mkdir forbidden
cat >forbidden/cargo <<'EOF'
#!/bin/sh
echo "$0" >> "$KARD_FORBIDDEN_LOG"
exit 97
EOF
chmod +x forbidden/cargo
for tool in rustc kard kardc; do ln -s cargo "forbidden/$tool"; done
KARD_FORBIDDEN_LOG=$work/forbidden.log
PATH=$work/forbidden:$PATH
export KARD_FORBIDDEN_LOG PATH

if [ -z "$launcher" ]; then
    "$root/selfhost/bootstrap.sh" --out "$work/initial install"
    mv "$work/initial install" "$work/moved install"
    launcher="$work/moved install/bin/kard"
fi
version=$(sed -n 's/^version = "\([^"]*\)"/\1/p' "$root/crates/kardc/Cargo.toml")
[ "$("$launcher" version)" = "kardashev $version (self-hosted)" ] || fail "self-hosted version differs from package"

cat >'add ten.ks' <<'EOF'
pub fn add_ten(n: i64) i64 { return n + 0x0a; }
EOF
cat >'two files.ks' <<'EOF'
@import("add ten.ks");
pub fn main() void { print(add_ten(0b101)); }
EOF
expect_status 0 "$launcher" build 'two files.ks' -o 'native output'
expect_status 0 './native output'
printf '15\n' >expected
cmp expected stdout
expect_status 0 "$launcher" emit-c 'two files.ks' -o program.c
expect_status 0 "$launcher" emit-c 'two files.ks'
[ -s program.c ] || fail "no C emitted"
cmp program.c stdout

# The installed generation must reproduce the portable snapshot from source.
expect_status 0 "$launcher" emit-c "$root/selfhost/compiler.ks" -o checked-compiler.c
cmp "$root/selfhost/seed/kardc.c" checked-compiler.c

cat >only-tests.ks <<'EOF'
test "arithmetic" { expect(0xff == 255); }
EOF
expect_status 0 "$launcher" test only-tests.ks
grep -F '1/1 tests passed' stderr >/dev/null || fail "test harness did not run"

cat >args.ks <<'EOF'
@import("std");
pub fn main() i32 {
    print(imin64(8, 4));
    print(@arg(c_allocator(), 1));
    return 27;
}
EOF
expect_status 27 "$launcher" run args.ks -- 'a b; $(touch injected)'
printf '%s\n' 4 'a b; $(touch injected)' >expected
cmp expected stdout
[ ! -e injected ] || fail "program argument was interpreted as shell input"

printf '%s\n' 'pub fn main() i32 { var n: i64 = 1; return n; }' >bad.ks
cp program.c previous.c
expect_status 1 "$launcher" emit-c --assume-checked bad.ks -o program.c
expect_error E0110
cmp previous.c program.c
printf '%s\n' 'pub fn main() void { print(0b102); }' >bad.ks
expect_status 1 "$launcher" emit-c bad.ks
expect_error E0002
printf '%s\n' 'pub fn main() void { @unknown(); }' >unsupported.ks
expect_status 3 "$launcher" emit-c --assume-checked unsupported.ks -o program.c
expect_error 'C emitter does not support'
cmp previous.c program.c
expect_status 3 "$launcher" emit-c "$root/examples/enums.ks" -o program.c
expect_error 'semantic checker does not support'
cmp previous.c program.c
expect_status 0 "$launcher" emit-c --assume-checked "$root/examples/enums.ks" -o enum.c

# Type substitution must check both the instantiated body and its caller.
cat >generic.ks <<'EOF'
fn identity(comptime T: type, value: T) T { return value; }
pub fn main() i32 { return identity(i32, 7); }
EOF
expect_status 7 "$launcher" run generic.ks
sed 's/return value/return true/' generic.ks >bad-generic.ks
expect_status 1 "$launcher" emit-c bad-generic.ks -o program.c
expect_error E0110
cmp previous.c program.c
sed 's/i32, 7/i32, true/' generic.ks >bad-generic.ks
expect_status 1 "$launcher" emit-c bad-generic.ks
expect_error E0110

cat >box.ks <<'EOF'
fn Box(comptime T: type) type {
    return struct {
        item: T,
        fn set(self: *Self, next: T) void { self.item = next; }
    };
}
const IntBox = Box(i32);
pub fn main() i32 {
    var box: IntBox = IntBox{ .item = 3 };
    box.set(9);
    return box.item;
}
EOF
expect_status 9 "$launcher" run box.ks
sed 's/self.item = next/self.item = true/' box.ks >bad-box.ks
expect_status 1 "$launcher" emit-c bad-box.ks
expect_error E0110

# Rebuild an edited frontend with the installed compiler. A binary copied
# from the seed would still print the old usage text.
mkdir 'compiler sources'
cp "$root"/selfhost/*.ks 'compiler sources/'
sed 's/usage: kardc program|test/usage: rebuilt-frontend program|test/' \
    "$root/selfhost/compiler.ks" >'compiler sources/compiler.ks'
expect_status 0 "$launcher" build 'compiler sources/compiler.ks' -o next-frontend
expect_status 2 ./next-frontend
grep -F 'usage: rebuilt-frontend program|test' stdout >/dev/null || fail "edited frontend was not rebuilt"
# A valid rebuild proves generation; an invalid method call inside the
# same compiler must fail semantic checking before any output is replaced.
sed 's/line.append(a, root);/line.append(a, true);/' \
    "$root/selfhost/compiler.ks" >'compiler sources/compiler.ks'
expect_status 1 "$launcher" emit-c 'compiler sources/compiler.ks' -o program.c
expect_error E0110
cmp previous.c program.c

expect_status 0 "$launcher" test "$root/examples/counter.ks"
sed 's/c.bumped(5)/c.bumped(true)/' "$root/examples/counter.ks" >bad-counter.ks
expect_status 1 "$launcher" emit-c bad-counter.ks
expect_error "byte $(LC_ALL=C awk 'BEGIN { off=0 } /bumped\(true\)/ { print off+index($0,"true")-1; exit } {off+=length($0)+1}' bad-counter.ks): E0110"
[ ! -e "$KARD_FORBIDDEN_LOG" ] || fail "launcher invoked a bootstrap tool"
