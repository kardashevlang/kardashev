//SPEC: §44 a zero-length `[]u8` is legal data — writing it succeeds with zero bytes, appending it leaves the file unchanged
//OUT: 1
//OUT: 0
//OUT: 1
//OUT: 3
//OUT: 1
//OUT: 3
//OUT: abc

pub fn main() void {
    var a: Allocator = c_allocator();
    var p: []u8 = "/tmp/kardc_spec_s44_empty_slice.tmp";

    var src: []u8 = "abc";
    var empty: []u8 = src[1..1];   // a runtime empty view, not the "" literal

    if (@writeFile(p, empty)) { print(1); } else { print(0); }   // true: `data.len` bytes written is 0 of 0
    var d0: []u8 = @readFile(a, p);
    print(d0.len);   // 0
    free(a, d0);

    if (@writeFile(p, src)) { print(1); } else { print(0); }
    var d1: []u8 = @readFile(a, p);
    print(d1.len);   // 3
    free(a, d1);

    if (@appendFile(p, empty)) { print(1); } else { print(0); }  // true — but appends nothing
    var d2: []u8 = @readFile(a, p);
    print(d2.len);   // still 3
    print(d2);       // abc
    free(a, d2);
}
