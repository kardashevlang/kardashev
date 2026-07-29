//SPEC: §40.2+§21.2 a labeled `break`/`continue` is a NORMAL exit — the flushed scopes run their `defer`s only, never their `errdefer`s
//OUT: 1
//OUT: 20
//OUT: 10
//OUT: 20
//OUT: 10
//OUT: 2

pub fn main() void {
    print(1);
    var i: i64 = 0;
    outer: while (i < 2) : (i = i + 1) {
        defer print(10);
        errdefer print(910);       // must never fire — no error return here
        var j: i64 = 0;
        while (j < 5) : (j = j + 1) {
            defer print(20);
            errdefer print(920);   // must never fire
            if (i == 0) {
                continue :outer;   // normal exit: 20, 10 — no 920/910
            }
            break :outer;          // normal exit: 20, 10 — no 920/910
        }
    }
    print(2);
}
