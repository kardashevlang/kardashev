//SPEC: §23.1 strings compare with slice ops alone — equal `.len` plus an equal `u8` at every index, no operator or library needed
//OUT: 1
//OUT: 0
//OUT: 0
//OUT: 1
//OUT: 0

fn bytes_eq(a: []u8, b: []u8) bool {
    if (a.len != b.len) {
        return false;
    }
    var i: usize = 0;
    while (i < a.len) : (i = i + 1) {
        if (a[i] != b[i]) {   // `u8 != u8` — the elements compare as integers
            return false;
        }
    }
    return true;
}

pub fn main() void {
    if (bytes_eq("kardashev", "kardashev")) { print(1); } else { print(0); }  // 1
    if (bytes_eq("kardashev", "kardasheV")) { print(1); } else { print(0); }  // 0: 'v'=118 vs 'V'=86 at index 8
    if (bytes_eq("kard", "kardashev")) { print(1); } else { print(0); }       // 0: 4 != 9, no byte is read
    if (bytes_eq("", "")) { print(1); } else { print(0); }                    // 1: 0 == 0 and the loop never runs
    if (bytes_eq("", "a")) { print(1); } else { print(0); }                   // 0: 0 != 1
}
