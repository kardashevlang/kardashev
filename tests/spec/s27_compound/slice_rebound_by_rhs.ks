//SPEC: §27.3 the destination element belongs to the original slice when the rhs replaces the view
//OUT: 13
//OUT: 20

const View = struct { data: []i64, };

fn redirect(view: *View, dest: []i64) i64 {
    view.data = dest;
    return 3;
}

pub fn main() void {
    var a: [1]i64 = [1]i64{ 10 };
    var b: [1]i64 = [1]i64{ 20 };
    var view: View = View{ .data = a[0..1] };
    view.data[0] += redirect(&view, b[0..1]);
    print(a[0]);
    print(b[0]);
}
