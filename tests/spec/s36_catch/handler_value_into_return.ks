//SPEC: §36.1 + §12.2 the handler's value is the `T` a `return` yields — directly for a `T` function, and widened to `!T` (success) for an error-union one
//OUT: 50
//OUT: 7
//OUT: 50
//OUT: 9

fn bad(n: i64) !i64 {
    if (n > 0) {
        return error.Sole;   // the only error name -> code 1 (§12.1)
    }
    return n + 50;
}

fn plain(n: i64) i64 {
    // The catch strips the error union: this returns a plain i64.
    return bad(n) catch |e| @as(i64, e) * 7;
}

fn wrapped(n: i64) !i64 {
    // Same expression in an `!i64` function: the i64 result coerces to the
    // SUCCESS side of the union (§12.2), so `wrapped` can never fail.
    return bad(n) catch |e| @as(i64, e) * 9;
}

pub fn main() void {
    print(plain(0));                             // ok path -> 50
    print(plain(2));                             // error path -> 1*7
    print(wrapped(0) catch |e| @as(i64, e));     // 50, handler skipped
    print(wrapped(2) catch |e| @as(i64, e));     // 1*9 as a SUCCESS value, not an error
}
