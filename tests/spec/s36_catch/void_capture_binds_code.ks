//SPEC: §36.1 + §12.3 over a `!void` operand the capture still binds the error code, and the (void) handler runs as a statement on the error path only
//OUT: 2
//OUT: 901

// A `!void` union is payload-less (§12.3), so the handler yields nothing —
// but it still gets the code. One error name in the program -> code 1 (§12.1).
fn step(n: i64) !void {
    if (n > 5) {
        return error.Sole;
    }
    print(n);
}

pub fn main() void {
    // Success: the handler must NOT run (stdout is exactly the two lines
    // above, so a stray 900+ line would fail the file).
    step(2) catch |e| print(900 + e);
    // Failure: the handler runs with `e` == 1, so 901.
    step(9) catch |e| print(900 + e);
}
