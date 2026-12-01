//SPEC: §27.3 a compound write uses the original pointee even when its rhs changes the pointer
//OUT: 13
//OUT: 20

const Ref = struct { p: *i64, };

fn redirect(ref: *Ref, dest: *i64) i64 {
    ref.p = dest;
    return 3;
}

pub fn main() void {
    var a: i64 = 10;
    var b: i64 = 20;
    var ref: Ref = Ref{ .p = &a };
    ref.p.* += redirect(&ref, &b);
    print(a);
    print(b);
}
