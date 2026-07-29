//SPEC: §44 every `@arg` call allocates a FRESH copy — mutating one result is invisible through another
//OUT: 1
//OUT: 0
//OUT: 1
//OUT: 9

pub fn main() void {
    var a: Allocator = c_allocator();
    var s1: []u8 = @arg(a, 0);
    var s2: []u8 = @arg(a, 0);

    if (s1.len == s2.len) { print(1); } else { print(0); }   // same argument, same length

    // argv strings are NUL-terminated, so no byte of argv[0] is 0 — writing a 0
    // is a change both copies would show if they shared the buffer.
    s1[0] = 0;
    print(s1[0]);                                            // 0 — the copy is heap-backed and mutable
    if (s2[0] != 0) { print(1); } else { print(0); }         // 1 — the other copy is untouched

    free(a, s1);
    free(a, s2);
    print(9);
}
