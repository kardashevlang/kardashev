//SPEC: §36.1 a capturing catch is a full expression — unlike `try` (§12.1, statement-level only) it may sit in an arbitrary nested position such as a call argument
//OUT: 1001
//OUT: 37

fn bad(n: i64) !i64 {
    if (n > 0) {
        return error.Sole;   // the only error name -> code 1 (§12.1)
    }
    return n + 100;
}

fn mix(a: i64, b: i64) i64 {
    return a * 10 + b;
}

pub fn main() void {
    // BOTH arguments are catch expressions, one taking each path.
    print(mix(bad(0) catch |e| @as(i64, e), bad(1) catch |e| @as(i64, e)));
    // bad(0) -> 100, bad(1) -> code 1  =>  100*10 + 1

    // A handler expression mixed with an ordinary argument.
    print(mix(3, bad(1) catch |e| @as(i64, e) + 6));   // 3*10 + (1+6)
}
