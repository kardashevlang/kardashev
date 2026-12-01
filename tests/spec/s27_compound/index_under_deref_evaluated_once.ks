//SPEC: §27 a compound assignment evaluates the index that selects a pointer once
//OUT: 1
//OUT: 17

const Ref = struct { p: *i64, };

fn next(calls: *i64) usize {
    calls.* += 1;
    return 0;
}

pub fn main() void {
    var calls: i64 = 0;
    var value: i64 = 10;
    var refs: [1]Ref = [1]Ref{ Ref{ .p = &value } };

    refs[next(&calls)].p.* += 7;
    print(calls);
    print(value);
}
