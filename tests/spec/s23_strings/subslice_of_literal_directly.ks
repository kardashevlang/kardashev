//SPEC: §23.1 `s[lo..hi]` on a literal yields a `[]u8` view — and re-slicing that view is relative to the VIEW, not to the literal
//OUT: rdash
//OUT: 5
//OUT: da
//OUT: ashev
//OUT: v

pub fn main() void {
    // "kardashev" = k(0) a(1) r(2) d(3) a(4) s(5) h(6) e(7) v(8)
    var mid: []u8 = "kardashev"[2..7];
    print(mid);         // rdash
    print(mid.len);     // 5
    var inner: []u8 = mid[1..3];   // indices 1,2 OF mid → 'd','a'
    print(inner);       // da — absolute indices into the literal would give "ar"
    print("kardashev"[4..9]);   // ashev — a slice expression prints directly
    print("kardashev"[8..9]);   // v — a one-byte view of the last byte
}
