//SPEC: §40.2 `break :L` flushes only out to AND INCLUDING L's body scope — a `defer` in a scope ENCLOSING L is untouched and runs at its own exit
//OUT: 1
//OUT: 30
//OUT: 20
//OUT: 2
//OUT: 10
//OUT: 3

pub fn main() void {
    print(1);
    {
        defer print(10);            // OUTSIDE the labeled loop — must not flush
        var i: i64 = 0;
        outer: while (i < 3) : (i = i + 1) {
            defer print(20);        // outer loop-body scope — flushed
            var j: i64 = 0;
            while (j < 3) : (j = j + 1) {
                defer print(30);    // inner loop-body scope — flushed
                break :outer;       // 30 then 20, and there the flush STOPS
            }
        }
        print(2);                   // after the loop, still inside the block
    }
    print(3);                       // the block's defer (10) ran just before this
}
