//SPEC: §40 `break :L` where L labels the loop it sits DIRECTLY in behaves exactly like a plain `break` — only that loop is left
//OUT: 12
//OUT: 4
//OUT: 4

pub fn main() void {
    var i: i64 = 0;
    var seen: i64 = 0;
    var tails: i64 = 0;
    while (i < 4) : (i = i + 1) {
        var j: i64 = 0;
        inner: while (j < 100) : (j = j + 1) {
            if (j == 3) {
                break :inner;    // its own label — the enclosing loop is untouched
            }
            seen = seen + 1;
        }
        tails = tails + 1;       // the code AFTER the inner loop still runs
    }
    print(seen);   // 4 outer iterations x 3 inner bodies (j=0,1,2) = 12
    print(tails);  // 4 — the labeled break did not leave the outer loop
    print(i);      // 4 — the outer loop ran to completion
}
