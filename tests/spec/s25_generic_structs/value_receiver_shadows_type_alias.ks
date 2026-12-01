//SPEC: §10 / §26 a local value shadows a type alias in method-call receiver position, for both dispatch and return-type inference
//OUT: 42
//OUT: 7

fn Box(comptime T: type) type {
    return struct {
        value: T,
        fn make(v: T) Self { return Self{ .value = v }; }
        fn get(self: Self) T { return self.value; }
    };
}
const B = Box(i32);

const Reading = struct {
    value: i64,
    fn get(self: Reading) ?i64 { return self.value; }
};

pub fn main() void {
    {
        var B: Reading = Reading{ .value = 42 };
        var reading = B.get();
        print(reading orelse -1);
    }
    print(B.make(7).get());
}
