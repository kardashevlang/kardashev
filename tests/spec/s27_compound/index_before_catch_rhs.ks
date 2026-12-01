//SPEC: §27.3 the element is selected before evaluating a catch-with-capture rhs (§36)
//OUT: 13
//OUT: 20
//OUT: 1

fn advance(i: *usize) !i64 {
    i.* += 1;
    return 3;
}

pub fn main() void {
    var values: [2]i64 = [2]i64{ 10, 20 };
    var i: usize = 0;
    values[i] += advance(&i) catch |e| 0;
    print(values[0]);
    print(values[1]);
    print(i);
}
