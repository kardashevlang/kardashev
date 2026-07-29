//SPEC: §44.1 `@arg`'s first argument must be an `Allocator` — the result is a fresh allocation, as in §41
//ERR: E0321

pub fn main() void {
    var s: []u8 = @arg(7, 0);   // 7 is an index-looking integer, not an allocator
    print(s.len);
}
