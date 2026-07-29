//SPEC: §36.1 a catch may nest inside another catch's OPERAND — the inner handler's value feeds the outer operand, and each capture belongs to its own handler
//OUT: 104
//OUT: 501

// One error name in the program -> code 1 (§12.1), for both hops.
fn src(n: i64) !i32 {
    if (n > 0) {
        return error.Sole;
    }
    return 4;
}

fn conv(k: i32) !i64 {
    if (k == 1) {
        return error.Sole;
    }
    return @as(i64, k) + 100;
}

pub fn main() void {
    // The inner catch sits in an argument of the outer catch's operand. Both
    // captures are spelled `e`, but the inner one is NOT in scope in the outer
    // handler (it belongs to the operand side).
    print(conv(src(0) catch |e| e) catch |e| @as(i64, e) + 500);
    // src(0) is ok -> 4; conv(4) is ok -> 104; the outer handler is skipped.

    print(conv(src(9) catch |e| e) catch |e| @as(i64, e) + 500);
    // src(9) fails -> the inner handler yields the code 1; conv(1) then fails
    // -> the outer handler sees code 1 -> 501.
}
