//SPEC: §44 `@writeFile` TRUNCATES — a shorter second write becomes the WHOLE contents, it does not overwrite in place
//OUT: 1
//OUT: 8
//OUT: 1
//OUT: 2
//OUT: xy
//
// A leftover file from a previous run cannot change the result: the first
// write truncates. (There is no `@deleteFile` to clean up with, §44.3.)

pub fn main() void {
    var a: Allocator = c_allocator();
    var p: []u8 = "/tmp/kardc_spec_s44_truncate_shorter.tmp";

    if (@writeFile(p, "abcdefgh")) { print(1); } else { print(0); }
    var d1: []u8 = @readFile(a, p);
    print(d1.len);   // 8
    free(a, d1);

    if (@writeFile(p, "xy")) { print(1); } else { print(0); }
    var d2: []u8 = @readFile(a, p);
    print(d2.len);   // 2 — not 8 with "xy" pasted over the front
    print(d2);       // xy
    free(a, d2);
}
