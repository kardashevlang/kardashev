//SPEC: §1 a decimal digit outside the binary alphabet makes the whole literal malformed
//ERR: E0002

pub fn main() void {
    print(0b102);
}
