//SPEC: §1 trailing identifier characters belong to a prefixed literal and must be valid digits of its base
//ERR: E0002

pub fn main() void {
    print(0xFFu8);
}
