//SPEC: §40 `break :L` inside a `switch` arm leaves loop L — the switch does not swallow it the way a plain `break` would in C
//OUT: 211
//OUT: 2

pub fn main() void {
    var i: i64 = 0;
    var log: i64 = 0;
    outer: while (i < 5) : (i = i + 1) {
        var j: i64 = 0;
        while (j < 5) : (j = j + 1) {
            switch (i * 10 + j) {
                21 => { break :outer; },
                else => { log = log + 1; },
            }
        }
        log = log + 100;      // the tail after the inner loop
    }
    // i=0: five else arms (5) + tail (100) = 105
    // i=1: five else arms (5) + tail (100) = 210
    // i=2: j=0 else (211), then j=1 hits 21 -> out of BOTH loops, no tail
    print(log);  // 211
    print(i);    // 2 — the outer clause did not run on the break
}
