//SPEC: §40 `continue :L` where L labels the loop it sits DIRECTLY in behaves exactly like a plain `continue` — L's clause runs exactly once
//OUT: 4
//OUT: 4
//OUT: 2

pub fn main() void {
    var j: i64 = 0;
    var clause: i64 = 0;   // how many times the continue-clause ran
    var body: i64 = 0;     // how many times the body reached its end
    same: while (j < 4) : (clause = clause + 1) {
        j = j + 1;
        if (j < 3) {
            continue :same;   // the clause must fire ONCE, not twice, not zero
        }
        body = body + 1;
    }
    print(j);       // 4 — the loop terminated, so the clause really advanced it
    print(clause);  // 4 — two `continue :same` exits plus two fall-throughs
    print(body);    // 2 — j=3 and j=4 skipped the `continue`
}
