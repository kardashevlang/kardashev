//SPEC: §27.2+§28.4 a 32-bit compound assignment computes at 32 bits — `i32` keeps values past `i16`'s range, `u32` past `i32`'s and wraps mod 2^32
//OUT: 500000000
//OUT: 2000000000
//OUT: 666666666
//OUT: 666666
//OUT: 205032704
//OUT: 205032703
//OUT: 615098109
//OUT: 87871158
//OUT: 158

pub fn main() void {
    var a: i32 = 2000000000;
    a -= 1500000000;
    print(a);          // 500000000
    a *= 4;            // 2000000000, still inside i32
    print(a);          // 2000000000
    a /= 3;            // 2000000000 / 3
    print(a);          // 666666666
    a %= 1000000;      // 666666666 - 666 * 1000000
    print(a);          // 666666
    var b: u32 = 4000000000;
    b += 500000000;    // 4500000000 mod 4294967296
    print(b);          // 205032704
    b -= 1;
    print(b);          // 205032703
    b *= 3;            // 615098109, still inside u32
    print(b);          // 615098109
    b /= 7;            // 615098109 / 7
    print(b);          // 87871158
    b %= 1000;         // 87871158 % 1000
    print(b);          // 158
}
