//SPEC: §1 hexadecimal magnitude 2^63 exceeds i64::MAX and gives E0002
//ERR: E0002

pub fn main() void {
    print(0x8000000000000000);
}
