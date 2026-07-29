//SPEC: §44 `@writeFile` writes exactly `data.len` BYTES — embedded newlines are data, and the trailing one survives the round trip
//OUT: 1
//OUT: 6
//OUT: al
//OUT: be
//OUT:
//
// "al\nbe\n" is 6 bytes (a l NL b e NL); `print` of the read-back slice adds
// one more newline, so the last stdout line is empty.

pub fn main() void {
    var a: Allocator = c_allocator();
    var p: []u8 = "/tmp/kardc_spec_s44_newline_bytes.tmp";

    if (@writeFile(p, "al\nbe\n")) { print(1); } else { print(0); }
    var back: []u8 = @readFile(a, p);
    print(back.len);   // 6 — no line framing added or dropped
    print(back);
    free(a, back);
}
