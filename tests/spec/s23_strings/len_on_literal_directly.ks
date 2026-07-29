//SPEC: §23.1 `.len` applies to a literal with no binding — the decoded byte count, typed `usize`
//OUT: 9
//OUT: 11
//OUT: 2
//OUT: 7

pub fn main() void {
    print("kardashev".len);          // 9 bytes
    print("hello world".len);        // 11 — the space is a byte like any other
    var n: usize = "hi".len;         // the field is a usize, no cast needed
    print(n);
    print("kardashev".len - n);      // usize arithmetic on two literal lengths
}
