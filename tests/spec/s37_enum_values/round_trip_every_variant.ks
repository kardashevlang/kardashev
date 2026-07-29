//SPEC: §37 `@enumFromInt(E, @intFromEnum(e))` is the identity on EVERY variant of an explicitly-valued enum
//OUT: 15
//OUT: 65
//OUT: 21

const Key = enum { Esc = 27, Space = 32, Zero = 48, A = 65 };

fn stable(k: Key) bool {
    return @enumFromInt(Key, @intFromEnum(k)) == k;
}

pub fn main() void {
    // One bit per variant, so a single broken round-trip changes the total.
    var score: i64 = 0;
    if (stable(.Esc)) { score += 1; }
    if (stable(.Space)) { score += 2; }
    if (stable(.Zero)) { score += 4; }
    if (stable(.A)) { score += 8; }
    print(score);                                            // all four survive

    print(@intFromEnum(@enumFromInt(Key, 65)));              // the other direction
    print(@intFromEnum(Key.Zero) - @intFromEnum(Key.Esc));   // 48 - 27
}
