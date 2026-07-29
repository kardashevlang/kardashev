//SPEC: §27+§30.1 every compound operator applied to `self.field` inside a pointer-receiver method writes THROUGH the pointer to the caller's struct
//OUT: 25
//OUT: 21
//OUT: 63
//OUT: 15
//OUT: 1

// One `Acc` value threads through all five operators; each result is read back
// from the caller's `a`, so a method that mutated a by-value copy would leave
// every line at 10.
const Acc = struct {
    n: i64,

    fn add(self: *Acc, v: i64) void {
        self.n += v;
    }
    fn sub(self: *Acc, v: i64) void {
        self.n -= v;
    }
    fn mul(self: *Acc, v: i64) void {
        self.n *= v;
    }
    fn div(self: *Acc, v: i64) void {
        self.n /= v;
    }
    fn rem(self: *Acc, v: i64) void {
        self.n %= v;
    }
};

pub fn main() void {
    var a: Acc = Acc{ .n = 10 };
    a.add(15);
    print(a.n);      // 25
    a.sub(4);
    print(a.n);      // 21
    a.mul(3);
    print(a.n);      // 63
    a.div(4);
    print(a.n);      // 15
    a.rem(7);
    print(a.n);      // 1
}
