//SPEC: §44.1 `@argc` takes NO arguments — any argument is the builtin-arity error
//ERR: E0320

pub fn main() void {
    var n: i64 = @argc(0);   // the count takes nothing, not an index
    print(n);
}
