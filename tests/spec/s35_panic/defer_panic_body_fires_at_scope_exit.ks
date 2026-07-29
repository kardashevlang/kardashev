//SPEC: §4.4 x §35.2 a `defer @panic(…)` body runs at the scope's fall-through exit — the later-registered defer has already run, the earlier-registered one never does
//EXIT: 101
//OUT: 0
//OUT: 1

pub fn main() void {
    defer print(3);              // registered 1st -> would flush LAST
    defer @panic("in a defer");  // registered 2nd
    defer print(1);              // registered 3rd -> flushes FIRST
    print(0);
    // Fall-through flush is LIFO: 1, then the panic exits 101, so 3 is lost.
}
