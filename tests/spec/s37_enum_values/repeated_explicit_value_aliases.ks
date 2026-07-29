//SPEC: §37 two variants may carry the SAME explicit value (only duplicate variant *names* are rejected); they compare equal and the counter still advances from it
//OUT: 3
//OUT: 3
//OUT: 1
//OUT: 4

const Sig = enum {
    Halt = 3,
    Stop = 3,   // an alias for the same value — a duplicate name would be E0211, a duplicate value is not
    Next,       // auto: 4 = 3 + 1, from the value that was *used*
};

pub fn main() void {
    print(@intFromEnum(Sig.Halt));
    print(@intFromEnum(Sig.Stop));
    var a: Sig = .Halt;
    var b: Sig = .Stop;
    if (a == b) {       // enum comparison is by value, so aliases are equal
        print(1);
    } else {
        print(0);
    }
    print(@intFromEnum(Sig.Next));
}
