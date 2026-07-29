//SPEC: §37 variants declared before the first explicit `= N` keep the 0-based default; the explicit value then reseeds the counter
//OUT: 0
//OUT: 1
//OUT: 10
//OUT: 11
//OUT: 10

const Level = enum {
    Debug,        // no explicit value anywhere before it: the counter starts at 0
    Info,         // auto: 1
    Warn = 10,    // explicit: the counter jumps to 10
    Error,        // auto: 11 — one past the explicit value, not one past `Info`
};

pub fn main() void {
    print(@intFromEnum(Level.Debug));
    print(@intFromEnum(Level.Info));
    print(@intFromEnum(Level.Warn));
    print(@intFromEnum(Level.Error));
    // The gap is real arithmetic on the resolved values, not on ordinals
    // (ordinally this difference would be 3 - 1 = 2).
    print(@intFromEnum(Level.Error) - @intFromEnum(Level.Info));
}
