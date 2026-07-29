//SPEC: §40.1 a label on a NESTED loop does not enclose the code after it — `continue :inner` from the outer body is an error
//ERR: E0121

pub fn main() void {
    var i: i64 = 0;
    while (i < 3) : (i = i + 1) {
        var j: i64 = 0;
        inner: while (j < 3) : (j = j + 1) {
        }
        continue :inner;   // `inner` is nested below, never enclosing
    }
}
