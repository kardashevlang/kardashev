//SPEC: §27.2+§28.4 an `i16` compound assignment computes in `i16` — an overflowing result wraps two's-complement into -32768..32767
//OUT: -32536
//OUT: 32000
//OUT: 30464
//OUT: 304
//OUT: 4

// i16 range -32768..32767, wrapping mod 65536 in both directions.
pub fn main() void {
    var x: i16 = 30000;
    x += 3000;     // 33000 → 33000 - 65536
    print(x);      // -32536
    x -= 1000;     // -33536 → -33536 + 65536
    print(x);      // 32000
    x *= 3;        // 96000 → 96000 - 65536
    print(x);      // 30464
    x /= 100;      // 30464 / 100
    print(x);      // 304
    x %= 100;      // 304 % 100
    print(x);      // 4
}
