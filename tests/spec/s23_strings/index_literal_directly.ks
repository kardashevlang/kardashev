//SPEC: §23.1 `s[i]` applies to a literal with no binding — the element is a `u8` byte, and the index may be computed
//OUT: 97
//OUT: 99
//OUT: 90
//OUT: 98

pub fn main() void {
    print("abc"[0]);        // 'a' = 97
    print("abc"[2]);        // 'c' = 99
    var c: u8 = "Z"[0];     // the element type IS u8 — it binds without a cast
    print(c);
    var i: usize = 1;
    print("abc"[i]);        // a computed index into a literal: 'b' = 98
}
