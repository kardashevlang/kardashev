//SPEC: §40.1 two SEQUENTIAL loops in one function may spell the same label — each jump targets its own enclosing loop
//OUT: 1
//OUT: 3

pub fn main() void {
    var a: i64 = 0;
    lp: while (a < 9) : (a = a + 1) {
        if (a == 1) { break :lp; }
    }
    var b: i64 = 0;
    lp: while (b < 9) : (b = b + 1) {
        if (b == 3) { break :lp; }
    }
    print(a);
    print(b);
}
