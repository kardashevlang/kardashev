//SPEC: §37.1 an explicit value is an integer LITERAL in v0.143 — a negated literal (`= -1`) is not one, so the declaration does not parse
//ERR: E0200

const Temp = enum {
    Below = -1,   // `-` is an operator token, not part of the literal
    Zero = 0,
    Above = 1,
};

pub fn main() void {
    print(@intFromEnum(Temp.Zero));
}
