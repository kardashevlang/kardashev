//SPEC: §37 `@enumFromInt(E, n)` does NO range check (v0.143): an `n` that names a variant IS that variant; an `n` that names none is still built, equals no variant and falls to `else`
//OUT: 2
//OUT: 1
//OUT: 0
//OUT: 0
//OUT: 0
//OUT: 500

const Http = enum { Ok = 200, NotFound = 404 };

fn label(h: Http) i64 {
    var r: i64 = -1;          // stays -1 only if no arm at all ran
    switch (h) {
        .Ok => { r = 1; },
        .NotFound => { r = 2; },
        else => { r = 0; },   // every variant is covered, yet this arm is reachable
    }
    return r;
}

pub fn main() void {
    var good: Http = @enumFromInt(Http, 404);   // in range: 404 IS .NotFound
    print(label(good));
    if (good == Http.NotFound) { print(1); } else { print(0); }

    var bad: Http = @enumFromInt(Http, 500);    // out of range: accepted, unchecked
    print(label(bad));                          // no variant matches -> `else`
    if (bad == Http.Ok) { print(1); } else { print(0); }
    if (bad == Http.NotFound) { print(1); } else { print(0); }
    print(@intFromEnum(bad));                   // preserved raw: not clamped, not trapped
}
