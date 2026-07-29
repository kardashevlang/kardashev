//SPEC: §44.1 `@arg` takes exactly TWO arguments (allocator, index) — a wrong count is the builtin-arity error
//ERR: E0320

pub fn main() void {
    var a: Allocator = c_allocator();
    var s: []u8 = @arg(a);   // the allocator alone is not enough
    print(s.len);
}
