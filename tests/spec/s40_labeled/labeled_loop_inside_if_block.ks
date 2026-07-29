//SPEC: §40 a labeled loop may sit inside an `if` block — `break :L` lands just after L, so the REST of the `if` body still runs
//OUT: 5
//OUT: 7
//OUT: 9
//OUT: 3

pub fn main() void {
    var flag: bool = true;
    var hits: i64 = 0;
    if (flag) {
        print(5);                    // before the labeled loop
        var i: i64 = 0;
        scan: while (i < 4) : (i = i + 1) {
            var j: i64 = 0;
            while (j < 4) : (j = j + 1) {
                hits = hits + 1;
                if (hits == 3) {
                    break :scan;     // out of both loops, still inside the `if`
                }
            }
        }
        print(7);                    // reached: the break did not leave the `if`
    }
    print(9);
    print(hits);                     // 3 — i=0/j=0,1,2 then the break
}
