//SPEC: §35 the `@panic` message is any `[]u8` expression and is written to STDERR — it never appears on stdout, and the exit code is 101
//EXIT: 101
//OUT: 1

pub fn main() void {
    const msg: []u8 = "fatal: reactor offline";
    print(1);
    // A sub-slice of a []u8 is still a []u8 (§15.2 / §23.1). The 15 bytes
    // "reactor offline" go to stderr, so stdout stays exactly the line above.
    @panic(msg[7..22]);
}
