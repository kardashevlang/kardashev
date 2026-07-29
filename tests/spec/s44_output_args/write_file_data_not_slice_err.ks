//SPEC: §44.1 `@writeFile`'s data must be a `[]u8` — there is no implicit rendering of an integer
//ERR: E0110

pub fn main() void {
    var n: i64 = 42;
    var ok: bool = @writeFile("/tmp/kardc_spec_s44_never_written.tmp", n);
    if (ok) { print(1); }
}
