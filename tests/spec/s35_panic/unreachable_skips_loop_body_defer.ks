//SPEC: §35.2 x §4.4 a loop-body `defer` flushes on every completed iteration, but not on the iteration that reaches `unreachable`
//EXIT: 101
//OUT: 0
//OUT: 100
//OUT: 1
//OUT: 101
//OUT: 2

pub fn main() void {
    var i: i64 = 0;
    while (i < 5) : (i = i + 1) {
        // Flushes at the end of each iteration, BEFORE the continue-clause
        // runs (§4.4), so it sees the un-incremented i: 100 then 101.
        defer print(100 + i);
        print(i);
        if (i == 2) {
            unreachable;   // exit(101) here — 102 is never printed
        }
    }
}
