//SPEC: §37.2 a multi-label arm groups explicitly-valued variants under one body; the uncovered variant needs the `else`
//OUT: 1
//OUT: 1
//OUT: 2
//OUT: 0
//OUT: 2

const Tok = enum { Plus = 43, Comma = 44, Minus = 45, Slash = 47 };

fn kind(t: Tok) i64 {
    switch (t) {
        .Plus, .Minus => { return 1; },   // two labels, one body
        .Slash => { return 2; },
        else => { return 0; },            // .Comma is the only variant left
    }
}

pub fn main() void {
    print(kind(.Plus));
    print(kind(.Minus));
    print(kind(@enumFromInt(Tok, 47)));   // reaches .Slash by VALUE 47, not ordinal 3
    print(kind(.Comma));
    print(@intFromEnum(Tok.Minus) - @intFromEnum(Tok.Plus));   // 45 - 43
}
