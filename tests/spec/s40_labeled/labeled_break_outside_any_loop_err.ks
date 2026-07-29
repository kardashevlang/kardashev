//SPEC: §40.1 a labeled `break` outside every loop is an error — the enclosing-label stack is empty, so nothing can be named
//ERR: E0121

pub fn main() void {
    var i: i64 = 0;
    i = i + 1;
    break :nowhere;   // not inside any loop at all
}
