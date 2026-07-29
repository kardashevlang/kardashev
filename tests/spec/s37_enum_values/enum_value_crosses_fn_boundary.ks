//SPEC: §37 an explicitly-valued enum keeps its value across function boundaries — returned from a callee, passed as an argument, copied into a local
//OUT: 80
//OUT: 1
//OUT: 136
//OUT: 71
//OUT: 12

const Cmd = enum { Get = 71, Put = 80, Del = 68 };

fn decode(n: i64) Cmd {
    return @enumFromInt(Cmd, n);   // the enum value leaves the callee
}

fn letter(c: Cmd) i64 {
    return @intFromEnum(c);        // and enters another one
}

fn twice(c: Cmd) i64 {
    return letter(c) + letter(c);  // crossing again, nested
}

pub fn main() void {
    var c: Cmd = decode(80);
    print(letter(c));
    if (c == Cmd.Put) { print(1); } else { print(0); }   // 80 really is .Put

    print(twice(.Del));            // 68 + 68
    print(letter(decode(71)));     // a call result straight into a parameter

    var d: Cmd = c;                // a copy keeps the value
    print(letter(d) - letter(.Del));   // 80 - 68
}
