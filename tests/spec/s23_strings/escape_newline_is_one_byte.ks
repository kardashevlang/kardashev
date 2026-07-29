//SPEC: §23.1 `\n` in a string literal decodes to ONE byte (0x0A) — `.len` counts decoded bytes and `print` writes the embedded newline
//OUT: 3
//OUT: 97
//OUT: 10
//OUT: 98
//OUT: a
//OUT: b

pub fn main() void {
    var s: []u8 = "a\nb";
    print(s.len);   // 3 decoded bytes, not the 4 source characters
    print(s[0]);    // 'a' = 97
    print(s[1]);    // the escape is a single byte: '\n' = 10
    print(s[2]);    // 'b' = 98
    print(s);       // the 3 bytes, then print's own '\n' → two output lines
}
