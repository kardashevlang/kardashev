//SPEC: §40.1 a loop label is scoped to its own FUNCTION — naming a label that only exists in another function is E0121
//ERR: E0121

// `helper` labels a loop `lp`. In `main` that name is not on the
// enclosing-loop stack at all, so the jump has no target: the label
// namespace does not span functions. (A module-global label namespace
// would compile this, which is exactly what the test rules out.)
fn helper() void {
    var i: i64 = 0;
    lp: while (i < 2) : (i = i + 1) {
        break :lp;
    }
}

pub fn main() void {
    helper();
    var j: i64 = 0;
    while (j < 2) : (j = j + 1) {
        break :lp;
    }
}
