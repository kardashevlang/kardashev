//SPEC: §23.1 `.len` is the BYTE length — a multi-byte UTF-8 character in a literal counts as its bytes, and indexing walks bytes
//OUT: 5
//OUT: 102
//OUT: 195
//OUT: 169
//OUT: café
//OUT: caf

pub fn main() void {
    // "café" is 4 characters but 5 UTF-8 bytes: 'c' 'a' 'f' 0xC3 0xA9.
    var s: []u8 = "café";
    print(s.len);       // 5, not 4
    print(s[2]);        // 'f' = 102
    print(s[3]);        // 0xC3 = 195, the lead byte of 'é'
    print(s[4]);        // 0xA9 = 169, its continuation byte
    print(s);           // café — the bytes come back out unchanged
    print(s[0..3]);     // caf — a slice cuts at a BYTE boundary
}
