//SPEC: §40.2 `break :L` flushes each crossed scope in reverse registration order — LIFO within a scope, innermost scope first
//OUT: 22
//OUT: 21
//OUT: 12
//OUT: 11
//OUT: 9

pub fn main() void {
    var i: i64 = 0;
    outer: while (i < 3) : (i = i + 1) {
        defer print(11);        // registered first  -> flushed LAST of this scope
        defer print(12);        // registered second -> flushed FIRST of this scope
        var j: i64 = 0;
        while (j < 3) : (j = j + 1) {
            defer print(21);
            defer print(22);
            break :outer;       // 22, 21 (inner) then 12, 11 (outer body)
        }
    }
    print(9);
}
