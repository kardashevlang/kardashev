//SPEC: §23.1 `\\` decodes to a single backslash byte (0x5C) — the byte survives into `print` verbatim
//OUT: 3
//OUT: 92
//OUT: a\b

pub fn main() void {
    var s: []u8 = "a\\b";
    print(s.len);   // 3 bytes: 'a', '\', 'b'
    print(s[1]);    // '\' = 92
    print(s);       // a\b — one backslash, not two
}
