//SPEC: §27.2 a 64-bit compound assignment computes at 64 bits — an `i64` and a `u64` place both carry values past 2^32
//OUT: 10000000000
//OUT: 1428571428
//OUT: 571428
//OUT: 18000000000
//OUT: 1000000000
//OUT: 4294967295
//OUT: 8589934590
//OUT: 589934534

// Each place holds a value past 2^32 at some point in its sequence, so a
// place (or an rhs literal) narrowed to 32 bits would wrap and print a
// different number. `usize` is deliberately absent: SPEC never pins its
// width (§19 contemplates non-host targets), so a >2^32 `usize` literal is
// not a spec fact — the same reason s03_sema/as_width_zoo.ks keeps its
// `usize` values in range on any target.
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
    var c: u64 = 4294967296;     // 2^32
    c -= 1;
    print(c);            // 4294967295
    c *= 2;
    print(c);            // 8589934590
    c %= 1000000007;     // 8589934590 - 8 * 1000000007
    print(c);            // 589934534
}
