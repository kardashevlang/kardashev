//SPEC: §12.1 vs §36.2 the two catch forms side by side — the non-capturing default is EAGER (it runs on the ok path too), the capturing handler is LAZY
//OUT: 1
//OUT: 5
//OUT: 5
//OUT: 3
//OUT: 63
//OUT: 4
//OUT: 64

// `tick` prints a witness whenever it is evaluated and returns tag + 60.
fn tick(tag: i64) i64 {
    print(tag);
    return tag + 60;
}

fn ok() !i64 {
    return 5;
}

fn bad() !i64 {
    return error.Sole;   // the only error name -> code 1 (§12.1)
}

pub fn main() void {
    print(ok() catch tick(1));                      // eager: 1, then the payload 5
    print(ok() catch |e| tick(@as(i64, e) + 1));    // lazy: NO witness, just 5
    print(bad() catch tick(3));                     // 3, then the default 63
    print(bad() catch |e| tick(@as(i64, e) + 3));   // e == 1 -> tick(4): 4, then 64
}
