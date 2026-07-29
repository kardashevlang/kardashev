//SPEC: §27.2 a `u8` compound assignment computes in `u8` — every result is truncated back to 8 bits, the place's own width, not the wider intermediate
//OUT: 44
//OUT: 240
//OUT: 208
//OUT: 41
//OUT: 5

// u8 range 0..255, two's-complement wrap on overflow/underflow (§28.4 pins
// `(u8 200) + (u8 100)` == 44 exactly).
pub fn main() void {
    var x: u8 = 200;
    x += 100;      // 300 mod 256
    print(x);      // 44
    x -= 60;       // -16 mod 256
    print(x);      // 240
    x *= 3;        // 720 mod 256
    print(x);      // 208
    x /= 5;        // 208 / 5, no truncation needed
    print(x);      // 41
    x %= 6;        // 41 % 6
    print(x);      // 5
}
