//SPEC: §23.1+§14 a string reaches an ARRAY element through a named struct — `[N][]u8` is inexpressible, `[N]Row` with a `[]u8` field is not
//OUT: ada
//OUT: bob
//OUT: 3
//OUT: 98
//OUT: cy

const Row = struct {
    name: []u8,
};

pub fn main() void {
    var rows: [3]Row = [3]Row{
        Row{ .name = "ada" },
        Row{ .name = "bob" },
        Row{ .name = "cyrus" },
    };
    print(rows[0].name);        // ada
    print(rows[1].name);        // bob
    print(rows[1].name.len);    // 3
    print(rows[1].name[0]);     // 'b' = 98
    print(rows[2].name[0..2]);  // cy — a sub-slice of a string in an array element
}
