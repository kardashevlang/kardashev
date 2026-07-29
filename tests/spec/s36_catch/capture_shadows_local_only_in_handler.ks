//SPEC: §36.1 the capture is bound in a scope wrapping ONLY the handler — it shadows a same-named local inside, and leaves it untouched outside
//OUT: 700
//OUT: 1
//OUT: 700

fn bad() !i64 {
    return error.Sole;   // the only error name -> code 1 (§12.1)
}

pub fn main() void {
    var e: i64 = 700;
    print(e);

    // Inside the handler `e` resolves to the capture (the i32 code 1), not to
    // the i64 local — a lowering that failed to shadow would print 700 here.
    var v: i64 = bad() catch |e| @as(i64, e);
    print(v);

    // The outer binding survives the handler unchanged.
    print(e);
}
