//SPEC: §40 `continue :mid` from the third nesting level advances the MIDDLE loop — neither the innermost nor the outermost
//OUT: 12
//OUT: 0
//OUT: 6
//OUT: 2

pub fn main() void {
    var i: i64 = 0;
    var deep: i64 = 0;     // innermost bodies executed
    var tails: i64 = 0;    // the tail after the m-loop's inner loop
    var seen_m: i64 = 0;   // m's value once the middle loop is done
    while (i < 2) : (i = i + 1) {
        var m: i64 = 0;
        mid: while (m < 3) : (m = m + 1) {
            var p: i64 = 0;
            while (p < 4) : (p = p + 1) {
                deep = deep + 1;
                if (p == 1) {
                    continue :mid;   // next m — not next p, not next i
                }
            }
            tails = tails + 1;       // never reached
        }
        seen_m = seen_m + m;
    }
    print(deep);    // 2 outer x 3 middle x 2 innermost (p=0,1) = 12
    print(tails);   // 0 — the jump skipped the middle loop's tail every time
    print(seen_m);  // 3 + 3 = 6 — mid's clause ran, so it reached its bound
    print(i);       // 2 — the outer loop was never a target
}
