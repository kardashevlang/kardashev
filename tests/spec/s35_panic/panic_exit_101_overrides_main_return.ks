//SPEC: §35 x §4.5 the panic's exit code 101 replaces the value `main` would have returned as the process exit code
//EXIT: 101
//OUT: 1

pub fn main() i32 {
    print(1);
    @panic("aborting");
    // Without the panic §3/§4.5 would make this the process exit code (7);
    // kd_panic exit(101)s first, so the wire `return (int) kd_main();` in the
    // C main never runs.
    return 7;
}
