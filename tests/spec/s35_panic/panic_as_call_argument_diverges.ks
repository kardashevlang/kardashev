//SPEC: §35.1 `@panic` in an argument position adopts the parameter type and diverges before the call is ever made
//EXIT: 101
//OUT: 1

fn twice(n: i64) i64 {
    print(2);   // never runs: the argument diverges before the callee is entered
    return n * 2;
}

pub fn main() void {
    print(1);
    print(twice(@panic("no argument for you")));
    print(3);   // never reached
}
