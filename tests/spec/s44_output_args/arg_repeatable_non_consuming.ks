//SPEC: §44 `@argc`/`@arg` are pure ACCESSORS — unlike §41's stdin reads they consume nothing, so repeats yield the same argument
//OUT: 1
//OUT: 1
//OUT: 1
//OUT: 9

pub fn main() void {
    var a: Allocator = c_allocator();
    var n0: i64 = @argc();

    var s1: []u8 = @arg(a, 0);
    var s2: []u8 = @arg(a, 0);
    var s3: []u8 = @arg(a, 0);
    if (s1.len == s2.len and s2.len == s3.len) { print(1); } else { print(0); }
    if (s1[0] == s3[0]) { print(1); } else { print(0); }   // the same bytes, not a drained stream

    free(a, s1);
    free(a, s2);
    free(a, s3);

    if (@argc() == n0) { print(1); } else { print(0); }    // reading arguments never changes the count
    print(9);
}
