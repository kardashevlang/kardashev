//! Compare the native compiler's program-mode C with the Rust pipeline.
use kardc::backend::{cc_build, BuildOptions, OptLevel};
use kardc::emit_c::EmitMode;
use std::fs;
use std::path::{Path, PathBuf};
use std::process::Command;

#[test]
fn native_compiler_emits_identical_c_for_every_example() {
    let root = Path::new(env!("CARGO_MANIFEST_DIR")).join("../..");
    let scratch = std::env::temp_dir().join(format!("kard_examples_{}", std::process::id()));
    fs::create_dir(&scratch).expect("create example parity directory");
    let compiler = scratch.join("kardc");
    let source = kardc::compile_program(&root.join("selfhost/compiler.ks"), EmitMode::Program)
        .expect("compile the native compiler frontend");
    let opts = BuildOptions {
        opt: OptLevel::O0,
        ..BuildOptions::default()
    };
    cc_build(&source, &compiler, &opts).expect("link the native compiler");
    let std_path = root.join("crates/kardc/src/std.ks");

    let mut examples: Vec<PathBuf> = fs::read_dir(root.join("examples"))
        .expect("read examples")
        .map(|entry| entry.expect("read example entry").path())
        .filter(|path| path.extension().is_some_and(|ext| ext == "ks"))
        .collect();
    examples.sort();
    assert!(
        examples.len() >= 41,
        "example corpus shrank to {}",
        examples.len()
    );
    let mut unchecked = Vec::new();
    for example in &examples {
        let name = example.file_name().unwrap();
        let expected = kardc::compile_program(example, EmitMode::Program)
            .unwrap_or_else(|diags| panic!("Rust rejected {name:?}: {diags:?}"));
        let c_path = scratch.join(name).with_extension("c");
        let mut cmd = Command::new(&compiler);
        cmd.arg("program").arg(example).arg(&std_path).arg(&c_path);
        let mut result = cmd.output().expect("run the native compiler");
        if result.status.code() == Some(3)
            && String::from_utf8_lossy(&result.stdout).contains("--assume-checked")
        {
            unchecked.push(name);
            result = cmd
                .arg("--assume-checked")
                .output()
                .expect("emit validated example");
        }
        assert!(
            result.status.success(),
            "native compiler rejected {name:?}: {}{}",
            String::from_utf8_lossy(&result.stdout),
            String::from_utf8_lossy(&result.stderr)
        );
        let actual = fs::read(c_path).expect("read native C output");
        if actual != expected.as_bytes() {
            let offset = actual
                .iter()
                .zip(expected.as_bytes())
                .position(|(a, b)| a != b)
                .unwrap_or(actual.len().min(expected.len()));
            panic!("native C differs from Rust for {name:?} at byte {offset}");
        }
    }
    fs::remove_dir_all(scratch).expect("remove example parity directory");
    let checked = examples.len() - unchecked.len();
    eprintln!("{checked}/{} examples checked natively", examples.len());
    assert!(
        checked >= 31,
        "only {checked} checked natively; remaining: {unchecked:?}"
    );
}
