//SPEC: §27+§14.1 each of `+= -= *= /= %=` applies to an array-element place — `a[k] op= e` means `a[k] = a[k] op e`
//OUT: 27
//OUT: 13
//OUT: 140
//OUT: 2
//OUT: 6

// Every element starts at 20 and takes exactly one operator, so a wrong
// op-mapping (or a write landing on the wrong element) shows up as a single
// changed line rather than a shifted chain.
pub fn main() void {
    var a: [5]i64 = [5]i64{ 20, 20, 20, 20, 20 };
    a[0] += 7;     // 20 + 7
    a[1] -= 7;     // 20 - 7
    a[2] *= 7;     // 20 * 7
    a[3] /= 7;     // 20 / 7, integer division
    a[4] %= 7;     // 20 % 7
    print(a[0]);   // 27
    print(a[1]);   // 13
    print(a[2]);   // 140
    print(a[3]);   // 2
    print(a[4]);   // 6
}
