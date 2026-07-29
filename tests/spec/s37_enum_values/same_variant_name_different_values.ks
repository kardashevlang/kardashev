//SPEC: §37 explicit values are per-enum: two enums may share variant NAMES and give them different values, and `.V` takes its value from the expected enum
//OUT: 0
//OUT: 200
//OUT: 1
//OUT: 500
//OUT: 201

const Unix = enum { Ok = 0, Err = 1 };
const Http = enum { Ok = 200, Err = 500 };

fn ucode(u: Unix) i64 {
    return @intFromEnum(u);
}

fn hcode(h: Http) i64 {
    return @intFromEnum(h);
}

pub fn main() void {
    print(ucode(.Ok));    // the same spelling `.Ok` ...
    print(hcode(.Ok));    // ... resolves against the parameter's enum
    print(ucode(.Err));
    print(hcode(.Err));
    print(hcode(.Ok) + ucode(.Err));   // 200 + 1
}
