//SPEC: §44 the in-range window is exactly `0 ≤ i < @argc()` — index `@argc()` is the first empty one, whatever the argument count
//OUT: 0
//OUT: 0
//OUT: 9
//
// Pinned relative to `@argc()`, so the rule holds however many arguments the
// program was started with.

pub fn main() void {
    var a: Allocator = c_allocator();
    var n: i64 = @argc();

    var last: []u8 = @arg(a, n - 1);   // the last IN-RANGE index — a real copy, no trap
    free(a, last);

    print(@arg(a, n).len);       // 0 — one past the last argument
    print(@arg(a, n + 1).len);   // 0 — and beyond
    print(9);                    // out of range is empty, never fatal
}
