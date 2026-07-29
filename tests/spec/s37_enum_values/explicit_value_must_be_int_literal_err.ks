//SPEC: §37.1 an explicit value is an integer LITERAL in v0.143 — a named `const` in that position does not parse
//ERR: E0200

const BASE = 100;

const Code = enum {
    Ok = BASE,   // not a literal: no comptime folding happens for enum values
    Fail,
};

pub fn main() void {
    print(@intFromEnum(Code.Ok));
}
