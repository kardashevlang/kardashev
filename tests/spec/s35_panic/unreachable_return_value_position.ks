//SPEC: §35.1 `return unreachable;` type-checks — the diverging expression adopts the function's return type — and exits 101 when that return is executed
//EXIT: 101
//OUT: 5

fn pick(b: bool) i64 {
    if (b) {
        return 5;
    }
    return unreachable;   // adopts i64; evaluating it exits 101
}

pub fn main() void {
    print(pick(true));    // 5 — the good path never touches the unreachable
    print(pick(false));
}
