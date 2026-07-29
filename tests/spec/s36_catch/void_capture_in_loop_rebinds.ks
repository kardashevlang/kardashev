//SPEC: §36.1 a `catch |e|` absorbs the error, so a loop body keeps going — and `e` is bound afresh on each failing iteration
//OUT: 1
//OUT: -1
//OUT: 3
//OUT: -1

// One error name -> code 1 (§12.1).
fn odd_only(n: i64) !void {
    if (n % 2 == 0) {
        return error.Even;
    }
    print(n);
}

pub fn main() void {
    var i: i64 = 1;
    while (i <= 4) : (i = i + 1) {
        // The catch consumes the failure, so the `while` is never cut short:
        // all four iterations produce a line.
        odd_only(i) catch |e| print(0 - e);
    }
}
