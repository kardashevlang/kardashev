//SPEC: §36.1 + §21.2 a `catch |e|` absorbs the failure, so the catching function exits by a SUCCESS edge — its `defer` flushes but its `errdefer` does not
//OUT: 10
//OUT: 31
//OUT: 50
//OUT: 40
//OUT: 1

fn bad(n: i64) !i64 {
    if (n > 0) {
        return error.Sole;   // the only error name -> code 1 (§12.1)
    }
    return n + 8;
}

fn caught(n: i64) !i64 {
    defer print(10);      // registered first
    errdefer print(20);   // registered second
    // The handler swallows the error, so the `return` below is a success
    // return: only the `defer` flushes (§21.2), never the `errdefer`.
    var v: i64 = bad(n) catch |e| @as(i64, e) + 30;
    return v;
}

fn propagated(n: i64) !i64 {
    defer print(40);      // registered first
    errdefer print(50);   // registered second -> flushes first
    // The same failure, unhandled: a `try` propagation is an error-return
    // edge, so BOTH flush, in reverse registration order.
    var v: i64 = try bad(n);
    return v;
}

pub fn main() void {
    print(caught(1) catch |e| @as(i64, e));       // 10, then 1 + 30
    print(propagated(1) catch |e| @as(i64, e));   // 50, 40, then the code 1
}
