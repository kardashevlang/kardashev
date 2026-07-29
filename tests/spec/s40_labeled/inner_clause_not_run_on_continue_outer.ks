//SPEC: §40.2 `continue :L` runs only L's continue-clause — the abandoned inner loop's own clause does NOT run
//OUT: 6
//OUT: 3
//OUT: 3

pub fn main() void {
    var i: i64 = 0;
    var inner_clause: i64 = 0;
    var outer_clause: i64 = 0;
    outer: while (i < 3) : (outer_clause = outer_clause + 1) {
        i = i + 1;
        var j: i64 = 0;
        while (j < 5) : (inner_clause = inner_clause + 1) {
            j = j + 1;
            if (j == 3) {
                continue :outer;   // must NOT also tick the inner clause
            }
        }
    }
    // Each outer pass falls off the inner body twice (j 0->1, 1->2), ticking the
    // inner clause twice, then jumps out at j == 3 without ticking it again.
    print(inner_clause);  // 3 x 2 = 6 (an inner tick on the jump would give 9)
    print(outer_clause);  // 3 — one per `continue :outer`
    print(i);             // 3
}
