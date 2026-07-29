//SPEC: §27.3 the index of a slice-element place is evaluated ONCE per compound assignment, and the write lands in the backing storage
//OUT: 3
//OUT: 100
//OUT: 36
//OUT: 90
//OUT: 2

// Same counter pin as for arrays, but through a `[]i64` view offset by 1: the
// three compound statements must call `tick` exactly three times.
fn tick(n: *i64, at: usize) usize {
    n.* = n.* + 1;
    return at;
}

pub fn main() void {
    var a: [4]i64 = [4]i64{ 100, 30, 30, 30 };
    var s: []i64 = a[1..4];
    var n: i64 = 0;
    s[tick(&n, 0)] += 6;   // a[1] = 36
    s[tick(&n, 1)] *= 3;   // a[2] = 90
    s[tick(&n, 2)] %= 7;   // a[3] = 30 % 7 = 2
    print(n);              // 3
    print(a[0]);           // 100 — outside the view
    print(a[1]);           // 36
    print(a[2]);           // 90
    print(a[3]);           // 2
}
