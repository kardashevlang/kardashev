//SPEC: §35.1 x §36.2 `unreachable` adopts the type a CAPTURING `catch |e|` handler must produce, and that handler is lazy — on the ok path it never runs
//OUT: 42

fn half(n: i64) !i64 {
    if (n % 2 != 0) {
        return error.Odd;
    }
    return n / 2;
}

pub fn main() void {
    // §35.1: the diverging `unreachable` adopts the i64 the handler owes.
    // §36.2: unlike the eager non-capturing form (§12.3), the capturing
    // handler is evaluated only on the error path — half(84) is ok, so the
    // unreachable is never evaluated and the program exits 0.
    var v: i64 = half(84) catch |e| unreachable;
    print(v);
}
