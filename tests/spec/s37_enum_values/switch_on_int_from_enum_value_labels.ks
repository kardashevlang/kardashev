//SPEC: §37 x §13.2 `switch (@intFromEnum(e))` is an INTEGER switch: its labels are the explicit values themselves and an `else` is required
//OUT: 1
//OUT: 5
//OUT: 9

const Op = enum { Nop = 0, Load = 16, Store = 32 };

fn cost(o: Op) i64 {
    switch (@intFromEnum(o)) {
        0 => { return 1; },
        16 => { return 5; },
        else => { return 9; },   // an integer scrutinee can never be proven exhaustive
    }
}

pub fn main() void {
    print(cost(.Nop));     // value 0  -> label 0
    print(cost(.Load));    // value 16 -> label 16 (ordinally it would be 1, hitting `else`)
    print(cost(.Store));   // value 32 -> no label -> else
}
