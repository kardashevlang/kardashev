//SPEC: §35.1 x §13.2 an `else => unreachable` arm may accompany arms that ALREADY cover every variant; being statically impossible, it never runs
//OUT: 4
//OUT: 1

const Dir = enum { N, S, E, W };

fn code(d: Dir) i64 {
    switch (d) {
        .N => { return 1; },
        .S => { return 2; },
        .E => { return 3; },
        .W => { return 4; },
        else => { unreachable; },   // exhaustive above -> can never be taken
    }
}

pub fn main() void {
    print(code(.W));
    print(code(.N));
}
