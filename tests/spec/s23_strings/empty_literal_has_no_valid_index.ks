//SPEC: §23.1 the empty string is a zero-length `[]u8` — EVERY index is out of range, so a bounds-checked read of `""[0]` panics (exit 101)
//EXIT: 101
//OUT: 0

fn zero() usize {
    return 0;   // computed at runtime so nothing folds the index away
}

pub fn main() void {
    var e: []u8 = "";
    print(e.len);       // 0
    print(e[zero()]);   // 0 >= 0 — out of range: panic, this never prints
}
