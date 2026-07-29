//SPEC: §35.2 x §4.4 `@panic` exits the process immediately — it is not a defer exit edge, so a pending `defer` in the same scope never runs
//EXIT: 101
//OUT: 1

pub fn main() void {
    // §4.4 flushes defers at fall-through / return / break / continue only.
    // `@panic` is none of those: kd_panic writes to stderr and exit(101)s, so
    // this body is never reached.
    defer print(9);
    print(1);
    @panic("stop");
}
