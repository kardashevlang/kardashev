//SPEC: §23.1 `\"` embeds a quote byte (0x22) in the value without terminating the literal
//OUT: 4
//OUT: 34
//OUT: 34
//OUT: "hi"

pub fn main() void {
    var s: []u8 = "\"hi\"";
    print(s.len);   // 4 bytes: '"' 'h' 'i' '"' — the escapes did not close the string
    print(s[0]);    // '"' = 34
    print(s[3]);    // '"' = 34
    print(s);       // "hi"
}
