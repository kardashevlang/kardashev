//SPEC: §36.1 + §12.1 `catch` binds at the lowest precedence, so a whole method-call chain is its operand — the capture guards the chain's final `!T`
//OUT: 3
//OUT: 1000

const Box = struct {
    n: i64,

    fn bumped(self: Box, by: i64) Box {
        return Box{ .n = self.n + by };
    }

    // Only the LAST link of the chain is fallible.
    fn checked(self: Box) !i64 {
        if (self.n > 10) {
            return error.Sole;   // the only error name -> code 1 (§12.1)
        }
        return self.n;
    }
};

pub fn main() void {
    var b: Box = Box{ .n = 1 };
    // Parsed as `(b.bumped(2).checked()) catch |e| …` — not `b.bumped(2).(…)`.
    print(b.bumped(2).checked() catch |e| @as(i64, e) * 1000);    // 1+2 = 3
    print(b.bumped(20).checked() catch |e| @as(i64, e) * 1000);   // 21 > 10 -> 1000
}
