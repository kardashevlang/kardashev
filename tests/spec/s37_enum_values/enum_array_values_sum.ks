//SPEC: §37 x §14 an explicitly-valued enum is an ordinary element type: array elements keep their values through iteration and index-assignment
//OUT: 61
//OUT: 10
//OUT: 5
//OUT: 41

const Coin = enum { Penny = 1, Nickel = 5, Dime = 10, Quarter = 25 };

pub fn main() void {
    var purse: [4]Coin = [4]Coin{ .Quarter, .Dime, .Penny, .Quarter };

    var total: i64 = 0;
    for (purse) |c| {
        total += @intFromEnum(c);
    }
    print(total);                    // 25 + 10 + 1 + 25

    print(@intFromEnum(purse[1]));   // indexing yields the element's value
    purse[0] = .Nickel;              // index-assignment of a contextual enum literal
    print(@intFromEnum(purse[0]));

    var again: i64 = 0;
    for (purse) |c| {
        again += @intFromEnum(c);
    }
    print(again);                    // 5 + 10 + 1 + 25
}
