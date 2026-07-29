//SPEC: §44 a write whose path cannot be opened — here an existing DIRECTORY — reports failure as plain `false`, the one-bit error convention
//OUT: 0
//OUT: 0
//OUT: 1
//OUT: ok
//OUT: 9
//
// "/" exists on every supported target and can never be `fopen`ed for writing,
// so both builtins take their failure path. The failure carries no cause
// (§44.3), is not a trap, and does not poison later writes.

pub fn main() void {
    var a: Allocator = c_allocator();

    if (@writeFile("/", "d")) { print(1); } else { print(0); }    // 0 — EISDIR, not a panic
    if (@appendFile("/", "d")) { print(1); } else { print(0); }   // 0 — same convention for append

    // A later, legal write still succeeds: the failed ones changed nothing.
    if (@writeFile("/tmp/kardc_spec_s44_after_failure.tmp", "ok")) { print(1); } else { print(0); }
    var back: []u8 = @readFile(a, "/tmp/kardc_spec_s44_after_failure.tmp");
    print(back);   // ok
    free(a, back);

    print(9);   // and the program runs to a normal exit 0
}
