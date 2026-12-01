//! Verify the bootstrap trust root independently of the self-hosted frontend,
//! then exercise the installed compiler with the Rust tools disabled.

use std::fs;
use std::path::Path;
use std::process::Command;

use kardc::emit_c::EmitMode;

#[test]
fn portable_seed_matches_the_type_checked_compiler() {
    let root = Path::new(env!("CARGO_MANIFEST_DIR")).join("../..");
    let reference = kardc::compile_program(&root.join("selfhost/compiler.ks"), EmitMode::Program)
        .expect("the full Rust checker must accept the self-hosted compiler and its dependencies");
    let seed = fs::read(root.join("selfhost/seed/kardc.c")).unwrap();
    assert!(
        reference.as_bytes() == seed,
        "bootstrap seed is stale; reproduce it using the steps in docs/selfhosting.md"
    );
}

#[test]
fn c_seed_bootstraps_a_relocatable_native_toolchain() {
    let script = Path::new(env!("CARGO_MANIFEST_DIR")).join("../../tests/selfhost_cli.sh");
    let status = Command::new("sh").arg(script).status().unwrap();
    assert!(
        status.success(),
        "native bootstrap and CLI tests returned {status}"
    );
}
