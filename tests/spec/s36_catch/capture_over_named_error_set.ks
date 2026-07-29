//SPEC: §36.1 + §34.2 a `Set!T` operand captures exactly as a global `!T` does — set members live in the one global code space, so distinct members capture distinct nonzero codes
//OUT: 50
//OUT: 1
//OUT: 1

const IoErr = error{ NotFound, Denied };

fn open(n: i32) IoErr!i32 {
    if (n == 0) {
        return error.NotFound;
    }
    if (n == 1) {
        return error.Denied;
    }
    return n * 10;
}

pub fn main() void {
    // A named set is a sema-only constraint (§34.3) — the union, and therefore
    // the capture, is the same `i32` code machinery as for a global `!T`.
    var nf: i32 = open(0) catch |e| e;
    var dn: i32 = open(1) catch |e| e;

    print(open(5) catch |e| e);   // ok path: the payload 50, handler skipped

    if (nf > 0) {                 // codes are 1-based; 0 means "no error"
        print(1);
    } else {
        print(0);
    }
    if (nf == dn) {               // two distinct members -> two distinct codes
        print(0);
    } else {
        print(1);
    }
}
