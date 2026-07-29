//SPEC: §36.2 the capturing form hoists its `!T` operand into a temp — the operand is evaluated exactly once, on the ok path and on the error path alike
//OUT: 9
//OUT: 3
//OUT: 9
//OUT: 1

// `src` prints one witness line per evaluation. A lowering that mentioned the
// operand twice (e.g. `cond ? val : default` over the raw expression) would
// print 9 twice per call.
fn src(n: i64) !i64 {
    print(9);
    if (n > 5) {
        return error.Sole;   // the only error name -> code 1 (§12.1)
    }
    return n;
}

pub fn main() void {
    print(src(3) catch |e| @as(i64, e));   // 9, then the payload 3
    print(src(7) catch |e| @as(i64, e));   // 9, then the code 1
}
