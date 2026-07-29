//SPEC: §44 successive `@appendFile`s each add at the END — the file reads back as the writes concatenated in order
//OUT: 1
//OUT: 1
//OUT: 1
//OUT: 6
//OUT: abbccc
//
// The leading `@writeFile` truncates, so the two appends always start from the
// same one-byte file however many times the corpus is run.

pub fn main() void {
    var a: Allocator = c_allocator();
    var p: []u8 = "/tmp/kardc_spec_s44_append_twice.tmp";

    if (@writeFile(p, "a")) { print(1); } else { print(0); }
    if (@appendFile(p, "bb")) { print(1); } else { print(0); }
    if (@appendFile(p, "ccc")) { print(1); } else { print(0); }

    var back: []u8 = @readFile(a, p);
    print(back.len);   // 1 + 2 + 3 — each append extended, none replaced
    print(back);       // abbccc — appended in call order
    free(a, back);
}
