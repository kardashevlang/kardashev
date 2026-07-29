//SPEC: §27 a compound assignment evaluates its place ONCE — including a place rooted in a CALL
//OUT: 15
//OUT: 1

// `note` bumps a counter and returns the pointer it was handed, so the
// number of times the PLACE was evaluated is observable. §27 is normative:
// `place op= rhs` means `place = place op rhs` *with the place evaluated
// once*, so the counter must read 1, not 2.
fn note(c: *i64, t: *i64) *i64 {
    c.* = c.* + 1;
    return t;
}

pub fn main() void {
    var calls: i64 = 0;
    var v: i64 = 10;
    note(&calls, &v).* += 5;
    print(v);
    print(calls);
}
