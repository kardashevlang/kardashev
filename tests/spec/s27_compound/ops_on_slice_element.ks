//SPEC: §27+§15.2 each of `+= -= *= /= %=` applies to a slice-element place, writing the backing storage at the slice's offset
//OUT: 99
//OUT: 27
//OUT: 13
//OUT: 140
//OUT: 2
//OUT: 6

// The view starts at offset 1, so `s[k]` must reach `a[k + 1]`: a compound
// write that forgot the slice base would hit a[0] (pinned at 99).
pub fn main() void {
    var a: [6]i64 = [6]i64{ 99, 20, 20, 20, 20, 20 };
    var s: []i64 = a[1..6];
    s[0] += 7;     // a[1] = 27
    s[1] -= 7;     // a[2] = 13
    s[2] *= 7;     // a[3] = 140
    s[3] /= 7;     // a[4] = 2
    s[4] %= 7;     // a[5] = 6
    print(a[0]);   // 99 — outside the view, untouched
    print(a[1]);   // 27
    print(a[2]);   // 13
    print(a[3]);   // 140
    print(a[4]);   // 2
    print(a[5]);   // 6
}
