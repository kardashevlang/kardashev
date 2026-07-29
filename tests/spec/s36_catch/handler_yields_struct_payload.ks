//SPEC: §36.1 `default` must be a `T` for ANY payload type — a struct payload takes a struct-valued handler, and the result is a struct value
//OUT: 102
//OUT: -100
//OUT: 6

const Pt = struct {
    x: i64,
    y: i64,
};

fn find(n: i64) !Pt {
    if (n > 2) {
        return error.Sole;   // the only error name -> code 1 (§12.1)
    }
    return Pt{ .x = n, .y = n * 2 };
}

pub fn main() void {
    var a: Pt = find(1) catch |e| Pt{ .x = 0 - @as(i64, e), .y = 0 };
    print(a.x * 100 + a.y);   // ok: {1,2} -> 102

    var b: Pt = find(9) catch |e| Pt{ .x = 0 - @as(i64, e), .y = 0 };
    print(b.x * 100 + b.y);   // handler: {-1,0} -> -100

    // The whole catch expression is a `Pt` value, so a field reads off it.
    print((find(9) catch |e| Pt{ .x = @as(i64, e) + 5, .y = 0 }).x);   // 1+5
}
