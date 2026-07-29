//SPEC: §27.2+§28.4 an `i8` compound assignment computes in `i8` — an overflowing result wraps two's-complement into -128..127
//OUT: -106
//OUT: 44
//OUT: -56
//OUT: 44
//OUT: 8
//OUT: 2

// i8 range -128..127. `/=` and `%=` stay on non-negative operands so the pin is
// the width, not C's rounding direction.
pub fn main() void {
    var x: i8 = 100;
    x += 50;       // 150 → 150 - 256
    print(x);      // -106
    x *= 2;        // -212 → -212 + 256
    print(x);      // 44
    x -= 100;      // -56, in range
    print(x);      // -56
    x += 100;      // 44, in range
    print(x);      // 44
    x /= 5;        // 44 / 5
    print(x);      // 8
    x %= 3;        // 8 % 3
    print(x);      // 2
}
