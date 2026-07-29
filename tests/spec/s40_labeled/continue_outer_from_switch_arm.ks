//SPEC: §40 `continue :L` inside a `switch` arm starts L's next iteration — the switch does not capture it
//OUT: 8
//OUT: 4

pub fn main() void {
    var i: i64 = 0;
    var log: i64 = 0;
    outer: while (i < 4) : (i = i + 1) {
        var j: i64 = 0;
        while (j < 4) : (j = j + 1) {
            switch (j) {
                2 => { continue :outer; },
                else => { log = log + 1; },
            }
        }
        log = log + 100;   // never reached: every iteration jumps out at j == 2
    }
    print(log);  // 4 outer iterations x 2 else arms (j=0,1) = 8
    print(i);    // 4 — the outer clause ran on each `continue :outer`
}
