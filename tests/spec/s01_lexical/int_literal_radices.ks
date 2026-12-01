//SPEC: §1 binary and hexadecimal literals denote i64 magnitudes up to 2^63 - 1; prefix and hex digit case do not change the value
//OUT: 343
//OUT: -10
//OUT: 9223372036854775807

pub fn main() void {
    print(0xAb * 0B10 + 1);
    print(-0b1010);
    print(0X7fffffffffffffff);
}
