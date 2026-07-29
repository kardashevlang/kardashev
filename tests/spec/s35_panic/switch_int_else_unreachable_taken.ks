//SPEC: §35 an `else => unreachable` arm asserts the case is impossible — when it IS taken, control reaches `unreachable` and the process exits 101
//EXIT: 101
//OUT: 111

fn digit(n: i64) i64 {
    switch (n) {
        0 => { return 100; },
        1 => { return 111; },
        // §13.2 forces an `else` for an integer scrutinee; the caller is
        // supposed to guarantee n is 0 or 1, so this arm is "impossible".
        else => { unreachable; },
    }
}

pub fn main() void {
    print(digit(1));   // 111
    print(digit(7));   // the assertion is violated -> exit 101
}
