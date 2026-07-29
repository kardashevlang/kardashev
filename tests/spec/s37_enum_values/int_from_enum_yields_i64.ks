//SPEC: §37 `@intFromEnum(e)` has type `i64` — it feeds an `i64` parameter, signed arithmetic and an inferred `var`
//OUT: 16160
//OUT: -73
//OUT: 81

const Port = enum { Echo = 7, Http = 80, Alt = 8080 };

fn double(n: i64) i64 {
    return n * 2;
}

pub fn main() void {
    print(double(@intFromEnum(Port.Alt)));   // an i64 argument, no cast needed

    // Signed: the difference of two enum values may be negative.
    var d: i64 = @intFromEnum(Port.Echo) - @intFromEnum(Port.Http);
    print(d);                                 // 7 - 80

    var v = @intFromEnum(Port.Http);          // the local infers i64
    print(v + 1);
}
