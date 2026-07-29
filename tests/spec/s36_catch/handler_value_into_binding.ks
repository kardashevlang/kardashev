//SPEC: §36.1 the whole `expr catch |e| default` is a plain `T` value: it initialises a `var` or a `const`, and is assignable to an existing place
//OUT: 11
//OUT: 21
//OUT: 7
//OUT: 31

fn bad() !i64 {
    return error.Sole;   // the only error name -> code 1 (§12.1)
}

fn ok(n: i64) !i64 {
    return n;
}

pub fn main() void {
    var v: i64 = bad() catch |e| @as(i64, e) + 10;     // 1 + 10
    print(v);

    const c: i64 = bad() catch |e| @as(i64, e) + 20;   // an immutable binding too
    print(c);

    v = ok(7) catch |e| @as(i64, e);                   // assignment, ok path
    print(v);

    v = bad() catch |e| @as(i64, e) + 30;              // assignment, error path
    print(v);
}
