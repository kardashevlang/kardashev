//SPEC: §37 an explicit value SETS the running counter — a later `= 0` moves it back down and the next bare variant resumes from there
//OUT: 5
//OUT: 0
//OUT: 1
//OUT: 2
//OUT: 3

const Sensor = enum {
    Hot = 5,     // counter -> 6
    Zero = 0,    // explicit, below the previous value: counter -> 1
    One,         // auto: 1 (from the reset counter, NOT 6)
    Two = 2,     // explicit again: counter -> 3
    Three,       // auto: 3
};

pub fn main() void {
    print(@intFromEnum(Sensor.Hot));
    print(@intFromEnum(Sensor.Zero));
    print(@intFromEnum(Sensor.One));
    print(@intFromEnum(Sensor.Two));
    print(@intFromEnum(Sensor.Three));
}
