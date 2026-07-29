//SPEC: §40 a `continue :outer` placed BEFORE the inner loop skips that loop entirely for the iteration
//OUT: 6
//OUT: 4

pub fn main() void {
    var i: i64 = 0;
    var inner_bodies: i64 = 0;
    outer: while (i < 4) : (i = i + 1) {
        if (i % 2 == 0) {
            continue :outer;     // the loop written below never starts at all
        }
        var j: i64 = 0;
        while (j < 3) : (j = j + 1) {
            inner_bodies = inner_bodies + 1;
        }
    }
    print(inner_bodies);  // only i=1 and i=3 reach the inner loop: 2 x 3 = 6
    print(i);             // 4 — the outer clause ran on the jumping path too
}
