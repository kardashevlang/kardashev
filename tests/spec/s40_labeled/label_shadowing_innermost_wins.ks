//SPEC: §40.1 an inner loop's label SHADOWS an identically named outer one — a labeled jump targets the innermost enclosing match
//OUT: 33
//OUT: 3

pub fn main() void {
    var i: i64 = 0;
    var hits: i64 = 0;
    lp: while (i < 3) : (i = i + 1) {
        var j: i64 = 0;
        lp: while (j < 3) : (j = j + 1) {
            var k: i64 = 0;
            while (k < 3) : (k = k + 1) {
                hits = hits + 1;
                break :lp;
            }
        }
        hits = hits + 10;
    }
    print(hits);
    print(i);
}
