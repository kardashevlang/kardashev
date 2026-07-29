//SPEC: §27+§30.3 a compound assignment inside a pointer-receiver method invoked on an INDEXED receiver lands in the real element — array and slice alike
//OUT: 1
//OUT: 11
//OUT: 15
//OUT: 84
//OUT: 4

// `cells[i].bump(9)` auto-refs the bounds-checked element pointer, so the
// `self.n += v` inside must update the array's own storage; the slice view then
// reaches the same element.
const Cell = struct {
    n: i64,

    fn bump(self: *Cell, v: i64) void {
        self.n += v;
    }
    fn scale(self: *Cell, v: i64) void {
        self.n *= v;
    }
    fn clamp(self: *Cell, v: i64) void {
        self.n %= v;
    }
};

pub fn main() void {
    var cells: [3]Cell = [3]Cell{ Cell{ .n = 1 }, Cell{ .n = 2 }, Cell{ .n = 3 } };
    var i: usize = 1;
    cells[i].bump(9);      // cells[1].n = 11
    cells[2].scale(5);     // cells[2].n = 15
    print(cells[0].n);     // 1 — untouched
    print(cells[1].n);     // 11
    print(cells[2].n);     // 15
    var s: []Cell = cells[0..3];
    s[0].bump(41);         // backing cells[0].n = 42
    s[0].scale(2);         // 84
    print(cells[0].n);     // 84
    s[0].clamp(10);        // 84 % 10
    print(cells[0].n);     // 4
}
