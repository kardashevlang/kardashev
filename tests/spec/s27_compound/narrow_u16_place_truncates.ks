//SPEC: §27.2+§28.4 a `u16` compound assignment computes in `u16` — results are truncated back to 16 bits
//OUT: 4464
//OUT: 65000
//OUT: 64464
//OUT: 64
//OUT: 1

// u16 range 0..65535, wrapping mod 65536.
pub fn main() void {
    var x: u16 = 60000;
    x += 10000;    // 70000 mod 65536
    print(x);      // 4464
    x -= 5000;     // -536 mod 65536
    print(x);      // 65000
    x *= 2;        // 130000 mod 65536
    print(x);      // 64464
    x /= 1000;     // 64464 / 1000
    print(x);      // 64
    x %= 9;        // 64 % 9
    print(x);      // 1
}
