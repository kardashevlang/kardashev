//SPEC: §23.1+§1 the escape set is exactly \n \t \\ \" — there is no hex escape, so `\x41` cannot spell a byte and is E0001
//ERR: E0001

// A string's bytes are whatever the source bytes decode to; a numeric byte
// value has no literal spelling. `\x` is simply an unknown escape.
pub fn main() void {
    var s: []u8 = "\x41";
    print(s.len);
}
