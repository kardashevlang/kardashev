//SPEC: §1 prefixed integers can supply array sizes (§14), enum values (§37), and the endpoints of a switch range (§39)
//OUT: 42
//OUT: 11
//OUT: 11
//OUT: 7

const Channel = enum { Red = 0x2A };

fn select(n: i64) i64 {
    var choices: [0b10]i64 = [2]i64{ 7, 11 };
    switch (n) {
        0B101001..0x2a => { return choices[1]; },
        else => { return choices[0]; },
    }
}

pub fn main() void {
    print(@intFromEnum(Channel.Red));
    print(select(41));
    print(select(42));
    print(select(43));
}
