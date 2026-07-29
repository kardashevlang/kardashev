//SPEC: §27.1+§28.4 narrow-width truncation is a property of the TYPE, not of the place form — an array element, a struct field and a slice element all wrap like a plain local
//OUT: 44
//OUT: 251
//OUT: 4464
//OUT: 13392
//OUT: -106
//OUT: -116
//OUT: -116

const R = struct {
    w: u16,
};

pub fn main() void {
    var a: [2]u8 = [2]u8{ 200, 5 };
    a[0] += 100;      // 300 mod 256
    print(a[0]);      // 44
    a[1] -= 10;       // -5 mod 256
    print(a[1]);      // 251

    var r: R = R{ .w = 60000 };
    r.w += 10000;     // 70000 mod 65536
    print(r.w);       // 4464
    r.w *= 3;         // 13392, inside u16
    print(r.w);       // 13392

    var b: [2]i8 = [2]i8{ 100, 20 };
    var s: []i8 = b[0..2];
    s[0] += 50;       // 150 → 150 - 256
    print(s[0]);      // -106
    s[1] *= 7;        // 140 → 140 - 256
    print(s[1]);      // -116
    print(b[1]);      // -116 — the wrapped value reached the backing array
}
