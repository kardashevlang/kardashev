//SPEC: §27.2+§28.4+§30.1 a compound assignment on a narrow field through a pointer receiver still computes in the field's type — the `u8` result wraps mod 256
//OUT: 44
//OUT: 52
//OUT: 46
//OUT: 242

// The write goes through `(*self).kd_b`; the value must be the u8 arithmetic
// result, not C's promoted `int`.
const Reg = struct {
    b: u8,

    fn add(self: *Reg, v: u8) void {
        self.b += v;
    }
    fn mul(self: *Reg, v: u8) void {
        self.b *= v;
    }
    fn sub(self: *Reg, v: u8) void {
        self.b -= v;
    }
};

pub fn main() void {
    var r: Reg = Reg{ .b = 200 };
    r.add(100);    // 300 mod 256
    print(r.b);    // 44
    r.mul(7);      // 308 mod 256
    print(r.b);    // 52
    r.add(250);    // 302 mod 256
    print(r.b);    // 46
    r.sub(60);     // -14 mod 256
    print(r.b);    // 242
}
