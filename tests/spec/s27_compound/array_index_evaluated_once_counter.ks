//SPEC: §27.3 the index of an array-element place is evaluated ONCE per compound assignment — a side-effecting index expression fires once, not twice
//OUT: 5
//OUT: 14
//OUT: 6
//OUT: 40
//OUT: 2
//OUT: 2

// `pick` bumps a counter every time it runs and returns the index. `a[i] op= e`
// lowers as an index hoist followed by `place = place <op> (rhs)`, so five
// compound statements must leave the counter at 5 — a naive
// `a[pick()] = a[pick()] op e` expansion would leave 10.
fn pick(hits: *i64, at: usize) usize {
    hits.* = hits.* + 1;
    return at;
}

pub fn main() void {
    var a: [5]i64 = [5]i64{ 10, 10, 10, 10, 10 };
    var hits: i64 = 0;
    a[pick(&hits, 0)] += 4;   // 14
    a[pick(&hits, 1)] -= 4;   // 6
    a[pick(&hits, 2)] *= 4;   // 40
    a[pick(&hits, 3)] /= 4;   // 2
    a[pick(&hits, 4)] %= 4;   // 2
    print(hits);              // 5 — one evaluation per statement
    print(a[0]);              // 14
    print(a[1]);              // 6
    print(a[2]);              // 40
    print(a[3]);              // 2
    print(a[4]);              // 2
}
