//SPEC: §40.1 a loop label is scoped to its function — the same spelling in another function is a different, unrelated loop
//OUT: 3
//OUT: 5
//OUT: 8

fn first() i64 {
    var i: i64 = 0;
    var n: i64 = 0;
    lp: while (i < 4) : (i = i + 1) {
        var j: i64 = 0;
        while (j < 4) : (j = j + 1) {
            n = n + 1;
            if (n == 3) {
                break :lp;    // this function's `lp`, reached on the 1st pass
            }
        }
    }
    return n;
}

fn second() i64 {
    var i: i64 = 0;
    var n: i64 = 0;
    lp: while (i < 4) : (i = i + 1) {   // same spelling, unrelated loop
        var j: i64 = 0;
        while (j < 4) : (j = j + 1) {
            n = n + 1;
            if (n == 5) {
                break :lp;    // reached only on the 2nd outer pass
            }
        }
    }
    return n;
}

pub fn main() void {
    print(first());             // 3 — i=0, j=0,1,2 then out of both loops
    print(second());            // 5 — i=0 runs j=0..3 in full, i=1 breaks at j=0
    print(first() + second());  // 8 — each call re-enters its own labels
}
