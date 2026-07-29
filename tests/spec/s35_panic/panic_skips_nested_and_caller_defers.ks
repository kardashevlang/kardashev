//SPEC: §35.2 `@panic` ends the whole process: the inner block's, the callee frame's and the caller frame's pending defers are ALL skipped
//EXIT: 101
//OUT: 1
//OUT: 3

fn deep() void {
    defer print(30);      // callee-frame defer
    {
        defer print(20);  // inner-block defer
        print(3);
        @panic("all the way down");
    }
}

pub fn main() void {
    defer print(10);      // caller-frame defer
    print(1);
    deep();
    print(99);            // never reached
}
