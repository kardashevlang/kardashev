//SPEC: §23.1+§1 a NUL byte is NOT expressible in a string literal — `\0` is outside the escape set \n \t \\ \" and is E0001
//ERR: E0001

// Consequence: no `[]u8` literal can carry an interior NUL, so the `.len` of a
// string is always the whole value — never a NUL-terminated prefix of it.
pub fn main() void {
    var s: []u8 = "a\0b";
    print(s.len);
}
