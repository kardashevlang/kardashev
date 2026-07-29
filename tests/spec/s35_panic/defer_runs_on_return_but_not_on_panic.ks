//SPEC: §4.4 x §35.2 the very same `defer` flushes when the frame returns normally, but NOT when the frame ends in `@panic`
//EXIT: 101
//OUT: 1
//OUT: 2
//OUT: 3

fn ok() void {
    defer print(2);   // flushes on the fall-through exit edge
    print(1);
}

fn boom() void {
    defer print(4);   // never flushes: exit(101) happens first
    print(3);
    @panic("no way back");
}

pub fn main() void {
    ok();
    boom();
    print(99);        // never reached
}
