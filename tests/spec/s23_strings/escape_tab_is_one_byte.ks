//SPEC: §23.1 `\t` in a string literal decodes to ONE byte (0x09) — the 4-character source literal is a 3-byte `[]u8`
//OUT: 3
//OUT: 97
//OUT: 9
//OUT: 98
//OUT: 0

pub fn main() void {
    var s: []u8 = "a\tb";
    print(s.len);   // 3
    print(s[0]);    // 'a' = 97
    print(s[1]);    // '\t' = 9
    print(s[2]);    // 'b' = 98
    // Proof the escape is not kept as the two source characters '\' and 't':
    // byte 1 would then be '\' = 92 and the literal would be 4 bytes long.
    if (s[1] == 92) { print(1); } else { print(0); }   // 0
}
