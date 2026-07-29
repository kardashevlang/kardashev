//SPEC: §36.1 the capture is an `i32` error CODE whatever the payload `T` is — the handler still has to produce a `T`
//OUT: 1
//OUT: 1
//OUT: 1

// Exactly one error name is mentioned, so its 1-based code (§12.1) is 1 —
// and it is the SAME captured value for all three payload types below.
fn bad_i64() !i64 {
    return error.Sole;
}

fn bad_u8() !u8 {
    return error.Sole;
}

fn bad_bool() !bool {
    return error.Sole;
}

pub fn main() void {
    // T = i64: `e` is an i32, so reaching the i64 payload needs an explicit
    // widen (§3 has no implicit integer conversions).
    var a: i64 = bad_i64() catch |e| @as(i64, e);
    print(a);

    // T = u8: the same i32 code, narrowed to the payload type.
    var b: u8 = bad_u8() catch |e| @as(u8, e);
    print(b);

    // T = bool: the code is an integer even here — compare it, then yield the
    // bool the payload demands.
    var c: bool = bad_bool() catch |e| e == 1;
    if (c) {
        print(1);
    } else {
        print(0);
    }
}
