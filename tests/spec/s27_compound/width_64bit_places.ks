//SPEC: §27.2 a 64-bit compound assignment computes at 64 bits — `i64`, `u64` and `usize` places all carry values past 2^32
//OUT: 10000000000
//OUT: 1428571428
//OUT: 571428
//OUT: 18000000000
//OUT: 1000000000
//OUT: 4294967295
//OUT: 8589934590
//OUT: 589934534

// Every intermediate here exceeds 32 bits, so a place (or an rhs literal)
// narrowed to 32 bits would print a wrapped value instead.
pub fn main() void {
    var a: i64 = 5000000000;
    a += 5000000000;
    print(a);            // 10000000000
    a /= 7;              // 7 * 1428571428 = 9999999996
    print(a);            // 1428571428
    a %= 1000000;        // 1428571428 - 1428 * 1000000
    print(a);            // 571428
    var b: u64 = 9000000000;
    b *= 2;
    print(b);            // 18000000000
    b -= 17000000000;
    print(b);            // 1000000000
    var c: usize = 4294967296;   // 2^32
    c -= 1;
    print(c);            // 4294967295
    c *= 2;
    print(c);            // 8589934590
    c %= 1000000007;     // 8589934590 - 8 * 1000000007
    print(c);            // 589934534
}
