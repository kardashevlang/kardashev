# Build the self-hosted compiler

As of v0.194, a clean checkout can build a native kardashev compiler using a
POSIX shell, standard Unix utilities and a host C11 compiler with its C
library. The checkout contains the bootstrap seed as portable C. Rust and
Cargo are optional for this build.

## Bootstrap and run

Run the bootstrap from the repository root, then use the installed compiler.

```sh
./selfhost/bootstrap.sh
KARD="$PWD/target/selfhost/bin/kard"
"$KARD" run examples/hello.ks        # prints 45, then 999
"$KARD" test examples/hello.ks
"$KARD" build examples/hello.ks -o target/hello
"$KARD" emit-c examples/hello.ks -o target/hello.c
```

The default prefix is `target/selfhost`. Use `--out DIR` to install elsewhere.
`CC` selects a C compiler executable and defaults to `cc`. This invocation
builds with Clang and installs under the user's home directory.

```sh
CC=clang ./selfhost/bootstrap.sh --out "$HOME/.local/kardashev"
"$HOME/.local/kardashev/bin/kard" run --release examples/hello.ks
```

| Installed path | Role |
| --- | --- |
| `bin/kard` | POSIX shell driver for `emit-c`, `build`, `run` and `test`. It invokes the native frontend and the host C compiler, launches the program or test harness, and propagates its exit status. |
| `libexec/kardc` | Native frontend built from `selfhost/compiler.ks`. The lexer, parser, module resolver, semantic checker and C emitter are written in kardashev. |
| `lib/kard/std.ks` | Standard library source used to resolve `@import("std")`. |

Move the three paths together to relocate the bundle. The launcher finds
the frontend and library relative to itself. Native builds need the host C
compiler at the new location. For commands such as `fmt`, `doc`, `init`,
`bench`, and building targets described by `build.ks`, use the Rust toolchain.

## Which programs can it compile?

By default the frontend resolves imports, checks the entire flattened
module, then emits C. The semantic checker covers integer and boolean
expressions, functions, arrays, slices, allocator operations and plain
structs, including code split across files when every declaration is
supported. A type error in this subset fails compilation.

The C emitter supports more of the language, including generics, struct
methods, error unions and tagged unions. For a program already validated
with the Rust compiler, use `--assume-checked` to emit code when a construct
falls outside the self-hosted checker's coverage. The repository's generic
array-list example can be run this way.

```sh
"$KARD" run --assume-checked examples/arraylist.ks
```

The decision applies to **the entire flattened module**. One unsupported
declaration, including one in an imported library, means the frontend can
skip semantic validation of the whole program with this flag. A fully
supported module still receives its normal type checks. Lexing, parsing,
import resolution and the emitter's own feature checks always run. The
frontend reports an unsupported emitter construct before writing C.

Diagnostics identify the root path and a byte offset in the concatenated
source of the root and its imports. An offset for an imported declaration
can exceed the root file's length. The resolver folds relative path
components for deduplication and cycle detection. Because `@readFile`
returns an empty slice on a read error, an empty ordinary imported file
is reported as `E0291`. An empty root is an empty module. The public driver
checks that the root file exists and is readable before compilation.

## How the bootstrap is verified

1. The host C compiler builds the checked-in `selfhost/seed/kardc.c`. That
   seed emits C from the current `selfhost/compiler.ks` and its imports.
   The host compiles this C into stage 1.
2. Stage 1 emits its own source and the host builds stage 2. Stage 2 repeats
   the process to build stage 3. The script compares all three stages'
   self-emitted C byte for byte. Self-compilation uses `--assume-checked`
   because the frontend itself uses features beyond its semantic subset.
3. Stage 3 compiles `examples/hello.ks` with semantic checking enabled. The
   script builds and runs the result, checks the two output lines, then
   installs stage 3 and the rest of the bundle.

Two options permit a previously built compiler to serve as the seed.

```sh
./selfhost/bootstrap.sh --seed ./target/release/kard
./selfhost/bootstrap.sh --selfhost-seed /path/to/installed/bin/kard
```

The first uses an existing Rust-built `kard` to build stage 1. The second
uses an installed self-hosted driver. Both run the same fixed-point and
execution checks. The checked-in C snapshot can bootstrap edits to the
frontend because the comparison begins with the newly built stage 1.

## Regenerate the C seed and test it

After changing the frontend, bootstrap it from the existing seed, then
use the newly installed compiler to regenerate the snapshot.

```sh
./selfhost/bootstrap.sh
./target/selfhost/bin/kard emit-c --assume-checked selfhost/compiler.ks -o selfhost/seed/kardc.c
cargo test --release --test selfhost_bootstrap
```

The Rust integration test checks that the seed matches the output of the
full Rust compiler byte for byte and exercises the bootstrapped CLI.
The differential suites also compare the two implementations over the
repository corpus.

| Rust integration test | Comparison |
| --- | --- |
| `selfhost_lexer` | Token kinds, spans and lexical diagnostics |
| `selfhost_parser` | AST dumps and parse diagnostics |
| `selfhost_sema` | Acceptance or first semantic diagnostic code and byte offset within its tested subset |
| `selfhost_emit` | Generated C in program and test modes, supported-subset decisions, and the emitter's own bootstrap fixed point |

Run any row with `cargo test --release --test NAME`. The corresponding
`lexdump.ks`, `astdump.ks`, `semadump.ks` and `cdump.ks` drivers supply
the comparison output. The mirrors began with the lexer in v0.159, and the
C emitter first reproduced itself in v0.182. The semantic mirror began in
v0.186 and reached plain structs in v0.188. See the
[stage history](../ROADMAP-RUST-ZIG.md) and [release notes](../CHANGELOG.md).
