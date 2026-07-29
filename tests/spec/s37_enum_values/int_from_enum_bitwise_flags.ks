//SPEC: §37 x §28 power-of-two explicit values make `@intFromEnum` results composable with the bitwise operators
//OUT: 6
//OUT: 1
//OUT: 0
//OUT: 7

const Perm = enum { Exec = 1, Write = 2, Read = 4 };

fn both(a: Perm, b: Perm) i64 {
    return @intFromEnum(a) | @intFromEnum(b);
}

fn has(mask: i64, p: Perm) bool {
    return (mask & @intFromEnum(p)) != 0;
}

pub fn main() void {
    var m: i64 = both(.Read, .Write);   // 4 | 2 — disjoint bits only because the values are 1,2,4
    print(m);
    if (has(m, .Read)) { print(1); } else { print(0); }
    if (has(m, .Exec)) { print(1); } else { print(0); }
    m = m | @intFromEnum(Perm.Exec);
    print(m);                           // 6 | 1
}
