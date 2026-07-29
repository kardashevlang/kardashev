// std.ks — the kardashev standard library, bundled into the compiler and
// pulled in with `@import("std");` (v0.145).
//
// It is flattened into the importing program (#include-style), so after the
// import its public items are available by bare name: `ArrayList(i32)`,
// `HashMap(i32)`, `imin`, `imax`, etc. Written entirely in the language.

// --- small numeric helpers -------------------------------------------------

/// The smaller of `a` and `b`.
pub fn imin(a: i32, b: i32) i32 {
    if (a < b) {
        return a;
    }
    return b;
}

/// The larger of `a` and `b`.
pub fn imax(a: i32, b: i32) i32 {
    if (a > b) {
        return a;
    }
    return b;
}

/// The absolute value of `x`.
pub fn iabs(x: i32) i32 {
    if (x < 0) {
        return 0 - x;
    }
    return x;
}

// --- string utilities (over `[]u8`) ----------------------------------------

/// Byte-for-byte equality of two strings.
pub fn str_eq(a: []u8, b: []u8) bool {
    if (a.len != b.len) {
        return false;
    }
    var i: usize = 0;
    while (i < a.len) : (i += 1) {
        if (a[i] != b[i]) {
            return false;
        }
    }
    return true;
}

/// Does `s` begin with `prefix`?
pub fn str_starts_with(s: []u8, prefix: []u8) bool {
    if (prefix.len > s.len) {
        return false;
    }
    var i: usize = 0;
    while (i < prefix.len) : (i += 1) {
        if (s[i] != prefix[i]) {
            return false;
        }
    }
    return true;
}

/// Index of the first byte equal to `c`, or -1 if absent.
pub fn str_index_of(s: []u8, c: u8) i32 {
    var i: usize = 0;
    while (i < s.len) : (i += 1) {
        if (s[i] == c) {
            return @as(i32, i);
        }
    }
    return 0 - 1;
}

/// Concatenate `x` and `y` into a freshly-allocated `[]u8` (free it with
/// `free(a, result)`).
pub fn str_concat(a: Allocator, x: []u8, y: []u8) []u8 {
    var out: []u8 = alloc(a, u8, x.len + y.len);
    var i: usize = 0;
    while (i < x.len) : (i += 1) {
        out[i] = x[i];
    }
    var j: usize = 0;
    while (j < y.len) : (j += 1) {
        out[x.len + j] = y[j];
    }
    return out;
}

// --- ArrayList(V) — a growable list -----------------------------------------

/// A growable list of `V` on an explicit allocator — `init(a)`, `push(a, x)`,
/// `get(i)`, `set(i, x)`, `len()`, `deinit(a)` — doubling capacity on growth.
pub fn ArrayList(comptime V: type) type {
    return struct {
        items: []V,
        count: usize,

        fn init(a: Allocator) Self {
            return Self{ .items = alloc(a, V, 4), .count = 0 };
        }

        fn push(self: *Self, a: Allocator, x: V) void {
            if (self.count == self.items.len) {
                var grown: []V = alloc(a, V, self.items.len * 2);
                var i: usize = 0;
                while (i < self.count) : (i += 1) {
                    grown[i] = self.items[i];
                }
                free(a, self.items);
                self.items = grown;
            }
            self.items[self.count] = x;
            self.count += 1;
        }

        fn get(self: Self, i: usize) V {
            return self.items[i];
        }

        fn set(self: *Self, i: usize, x: V) void {
            self.items[i] = x;
        }

        fn len(self: Self) usize {
            return self.count;
        }

        fn deinit(self: Self, a: Allocator) void {
            free(a, self.items);
        }
    };
}

// --- HashMap(V) — an i32-keyed open-addressing map --------------------------

const SLOT_EMPTY: i32 = 0;
const SLOT_FULL: i32 = 1;
const SLOT_TOMB: i32 = 2;

/// An `i32`-keyed open-addressing hash map of `V` values — `init(a)`,
/// `put(a, key, val)`, `get(key, fallback)`, `has(key)`, `remove(key)`,
/// `len()`, `deinit(a)` — with tombstone deletion and grow-and-rehash.
pub fn HashMap(comptime V: type) type {
    return struct {
        keys: []i32,
        vals: []V,
        state: []i32,
        cap: usize,
        count: usize,

        fn with_cap(a: Allocator, c: usize) Self {
            var s: Self = Self{
                .keys = alloc(a, i32, c),
                .vals = alloc(a, V, c),
                .state = alloc(a, i32, c),
                .cap = c,
                .count = 0,
            };
            var i: usize = 0;
            while (i < c) : (i += 1) {
                s.state[i] = SLOT_EMPTY;
            }
            return s;
        }

        fn init(a: Allocator) Self {
            return Self.with_cap(a, 8);
        }

        fn find(self: Self, key: i32) usize {
            var i: usize = @as(usize, iabs(key)) % self.cap;
            while (self.state[i] != SLOT_EMPTY) : (i = (i + 1) % self.cap) {
                if (self.state[i] == SLOT_FULL) {
                    if (self.keys[i] == key) {
                        return i;
                    }
                }
            }
            return i;
        }

        fn grow(self: *Self, a: Allocator) void {
            var ok: []i32 = self.keys;
            var ov: []V = self.vals;
            var os: []i32 = self.state;
            var oc: usize = self.cap;
            var fresh: Self = Self.with_cap(a, oc * 2);
            var i: usize = 0;
            while (i < oc) : (i += 1) {
                if (os[i] == SLOT_FULL) {
                    fresh.insert(ok[i], ov[i]);
                }
            }
            free(a, ok);
            free(a, ov);
            free(a, os);
            self.keys = fresh.keys;
            self.vals = fresh.vals;
            self.state = fresh.state;
            self.cap = fresh.cap;
            self.count = fresh.count;
        }

        fn insert(self: *Self, key: i32, val: V) void {
            var i: usize = self.find(key);
            if (self.state[i] != SLOT_FULL) {
                self.state[i] = SLOT_FULL;
                self.keys[i] = key;
                self.count += 1;
            }
            self.vals[i] = val;
        }

        fn put(self: *Self, a: Allocator, key: i32, val: V) void {
            if ((self.count + 1) * 4 >= self.cap * 3) {
                self.grow(a);
            }
            self.insert(key, val);
        }

        fn has(self: Self, key: i32) bool {
            return self.state[self.find(key)] == SLOT_FULL;
        }

        fn get(self: Self, key: i32, fallback: V) V {
            var i: usize = self.find(key);
            if (self.state[i] == SLOT_FULL) {
                return self.vals[i];
            }
            return fallback;
        }

        fn remove(self: *Self, key: i32) bool {
            var i: usize = self.find(key);
            if (self.state[i] == SLOT_FULL) {
                self.state[i] = SLOT_TOMB;
                self.count -= 1;
                return true;
            }
            return false;
        }

        fn len(self: Self) usize {
            return self.count;
        }

        fn deinit(self: Self, a: Allocator) void {
            free(a, self.keys);
            free(a, self.vals);
            free(a, self.state);
        }
    };
}

// --- math64 — 64-bit integer math ------------------------------------------
//
// i64 counterparts of the i32 helpers above, plus gcd/lcm, fast integer
// exponentiation, floor square root and floor-division/remainder. All
// functions are written to avoid C signed-overflow UB on in-range inputs;
// the per-function caveats below mark the inputs that cannot be represented
// (e.g. `iabs64` of the minimum i64).

/// Smaller of two `i64` values.
pub fn imin64(a: i64, b: i64) i64 {
    if (a < b) {
        return a;
    }
    return b;
}

/// Larger of two `i64` values.
pub fn imax64(a: i64, b: i64) i64 {
    if (a > b) {
        return a;
    }
    return b;
}

/// Absolute value of an `i64`. Caveat: the minimum i64
/// (-9223372036854775808) has no positive counterpart, so `x` must be
/// greater than it.
pub fn iabs64(x: i64) i64 {
    if (x < 0) {
        return 0 - x;
    }
    return x;
}

/// Sign of `x`: -1 if negative, 0 if zero, 1 if positive.
pub fn sign(x: i64) i64 {
    if (x < 0) {
        return 0 - 1;
    }
    if (x > 0) {
        return 1;
    }
    return 0;
}

/// Clamp `x` into the inclusive range `[lo, hi]` (assumes `lo <= hi`).
pub fn clamp64(x: i64, lo: i64, hi: i64) i64 {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

/// Greatest common divisor of `a` and `b` (Euclid). The result is
/// non-negative and `gcd(0, 0) == 0`. Caveat: takes absolute values first,
/// so neither argument may be the minimum i64.
pub fn gcd(a: i64, b: i64) i64 {
    var x: i64 = iabs64(a);
    var y: i64 = iabs64(b);
    while (y != 0) {
        var t: i64 = x % y;
        x = y;
        y = t;
    }
    return x;
}

/// Least common multiple of `a` and `b`: 0 if either is 0, otherwise the
/// non-negative lcm. Caveat: overflows i64 (C UB) when the true lcm exceeds
/// 9223372036854775807 — the caller must keep |a|/gcd * |b| in range.
pub fn lcm(a: i64, b: i64) i64 {
    if (a == 0 or b == 0) {
        return 0;
    }
    var g: i64 = gcd(a, b);
    return (iabs64(a) / g) * iabs64(b);
}

/// `base` raised to `exp` by squaring (O(log exp)). `exp < 0` returns 0;
/// `ipow(0, 0) == 1` (the usual integer-math convention). Caveat: the
/// mathematical result must fit in i64 or the multiplications overflow
/// (C UB); in-range results like `ipow(2, 62)` are computed exactly —
/// the squared base is never computed past the final step.
pub fn ipow(base: i64, exp: i64) i64 {
    if (exp < 0) {
        return 0;
    }
    var result: i64 = 1;
    var b: i64 = base;
    var e: i64 = exp;
    while (e > 0) : (e = e / 2) {
        if (e % 2 == 1) {
            result = result * b;
        }
        if (e > 1) {
            b = b * b;
        }
    }
    return result;
}

/// Floor of the square root of `x`; negative `x` returns 0. Integer Newton
/// iteration from an above-the-root initial guess — exact for all i64,
/// including 9223372036854775807 -> 3037000499, and never forms `(r+1)^2`,
/// so there is no overflow near the top of the range.
pub fn isqrt(x: i64) i64 {
    if (x < 0) {
        return 0;
    }
    if (x < 2) {
        return x;
    }
    var r: i64 = x / 2 + 1;
    var nr: i64 = (r + x / r) / 2;
    while (nr < r) {
        r = nr;
        nr = (r + x / r) / 2;
    }
    return r;
}

/// Floor division (rounds toward negative infinity, unlike `/` which
/// truncates toward zero): `div_floor(-7, 2) == -4`. `b` must be non-zero
/// (division by zero is C UB).
pub fn div_floor(a: i64, b: i64) i64 {
    var q: i64 = a / b;
    if (a % b != 0 and ((a < 0) != (b < 0))) {
        return q - 1;
    }
    return q;
}

/// Euclidean-style floor remainder, the companion of `div_floor`:
/// `a == b * div_floor(a, b) + mod_floor(a, b)`, and the result has the
/// sign of `b` (or is 0) — `mod_floor(-7, 2) == 1`. `b` must be non-zero
/// (division by zero is C UB).
pub fn mod_floor(a: i64, b: i64) i64 {
    var r: i64 = a % b;
    if (r != 0 and ((r < 0) != (b < 0))) {
        return r + b;
    }
    return r;
}

// --- slices — generic slice algorithms (v0.154) -----------------------------
//
// Free generic functions over `[]T` (call style: `sort(i64, xs)`). All
// in-place operations require the slice's backing storage to be mutable.

// Insertion sort of xs[lo..=hi] (inclusive i64 bounds). Used by sort() for
// short runs; stable shifting of elements greater than the inserted value.
fn slices_insertion(comptime T: type, xs: []T, lo: i64, hi: i64) void {
    var i: i64 = lo + 1;
    while (i <= hi) : (i += 1) {
        var x: T = xs[@as(usize, i)];
        var j: i64 = i - 1;
        while (j >= lo) {
            if (xs[@as(usize, j)] > x) {
                xs[@as(usize, j + 1)] = xs[@as(usize, j)];
                j -= 1;
            } else {
                break;
            }
        }
        xs[@as(usize, j + 1)] = x;
    }
}

// Recursive quicksort of xs[lo..=hi]: median-of-3 pivot, Hoare-style
// partition, insertion sort for sub-ranges shorter than 17 elements. Both
// partitions are strictly smaller than the input range, so it terminates
// (including on all-equal inputs).
fn slices_qsort(comptime T: type, xs: []T, lo: i64, hi: i64) void {
    if (hi - lo < 16) {
        if (lo < hi) {
            slices_insertion(T, xs, lo, hi);
        }
        return;
    }
    var mid: i64 = lo + (hi - lo) / 2;
    // Median-of-3: order xs[lo] <= xs[mid] <= xs[hi]; the median lands at mid.
    if (xs[@as(usize, mid)] < xs[@as(usize, lo)]) {
        var t0: T = xs[@as(usize, lo)];
        xs[@as(usize, lo)] = xs[@as(usize, mid)];
        xs[@as(usize, mid)] = t0;
    }
    if (xs[@as(usize, hi)] < xs[@as(usize, lo)]) {
        var t1: T = xs[@as(usize, lo)];
        xs[@as(usize, lo)] = xs[@as(usize, hi)];
        xs[@as(usize, hi)] = t1;
    }
    if (xs[@as(usize, hi)] < xs[@as(usize, mid)]) {
        var t2: T = xs[@as(usize, mid)];
        xs[@as(usize, mid)] = xs[@as(usize, hi)];
        xs[@as(usize, hi)] = t2;
    }
    var pivot: T = xs[@as(usize, mid)];
    var i: i64 = lo;
    var j: i64 = hi;
    while (i <= j) {
        while (xs[@as(usize, i)] < pivot) {
            i += 1;
        }
        while (xs[@as(usize, j)] > pivot) {
            j -= 1;
        }
        if (i <= j) {
            var t: T = xs[@as(usize, i)];
            xs[@as(usize, i)] = xs[@as(usize, j)];
            xs[@as(usize, j)] = t;
            i += 1;
            j -= 1;
        }
    }
    slices_qsort(T, xs, lo, j);
    slices_qsort(T, xs, i, hi);
}

/// Sort `xs` in place, ascending. Quicksort (median-of-3 pivot) switching to
/// insertion sort for runs shorter than 17 elements; not stable.
pub fn sort(comptime T: type, xs: []T) void {
    if (xs.len < 2) {
        return;
    }
    slices_qsort(T, xs, 0, @as(i64, xs.len) - 1);
}

/// Reverse `xs` in place.
pub fn reverse(comptime T: type, xs: []T) void {
    if (xs.len < 2) {
        return;
    }
    var i: usize = 0;
    var j: usize = xs.len - 1;
    while (i < j) {
        var t: T = xs[i];
        xs[i] = xs[j];
        xs[j] = t;
        i += 1;
        j -= 1;
    }
}

/// Binary search in ascending-sorted `xs`: an index holding `x`, or -1 if
/// absent. With duplicates, any matching index may be returned.
pub fn binary_search(comptime T: type, xs: []T, x: T) i64 {
    var lo: i64 = 0;
    var hi: i64 = @as(i64, xs.len) - 1;
    while (lo <= hi) {
        var mid: i64 = lo + (hi - lo) / 2;
        var v: T = xs[@as(usize, mid)];
        if (v == x) {
            return mid;
        }
        if (v < x) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return 0 - 1;
}

/// First index of `x` in `xs` (linear scan), or -1 if absent.
pub fn index_of_elem(comptime T: type, xs: []T, x: T) i64 {
    var i: usize = 0;
    while (i < xs.len) : (i += 1) {
        if (xs[i] == x) {
            return @as(i64, i);
        }
    }
    return 0 - 1;
}

/// Does `xs` contain `x`?
pub fn contains(comptime T: type, xs: []T, x: T) bool {
    return index_of_elem(T, xs, x) >= 0;
}

/// Set every element of `xs` to `v`.
pub fn fill(comptime T: type, xs: []T, v: T) void {
    var i: usize = 0;
    while (i < xs.len) : (i += 1) {
        xs[i] = v;
    }
}

/// Copy the first `min(dst.len, src.len)` elements of `src` into `dst`.
/// The extra tail of the longer slice is left untouched.
pub fn copy_into(comptime T: type, dst: []T, src: []T) void {
    var n: usize = src.len;
    if (dst.len < n) {
        n = dst.len;
    }
    var i: usize = 0;
    while (i < n) : (i += 1) {
        dst[i] = src[i];
    }
}

/// Sum of all elements (empty slice -> 0). The caller must ensure the total
/// fits in i64; overflow is not checked.
pub fn sum64(xs: []i64) i64 {
    var acc: i64 = 0;
    for (xs) |x| {
        acc += x;
    }
    return acc;
}

/// Smallest element of `xs` (empty slice -> i64 max, 9223372036854775807).
pub fn min_in(xs: []i64) i64 {
    var best: i64 = 9223372036854775807;
    for (xs) |x| {
        if (x < best) {
            best = x;
        }
    }
    return best;
}

/// Largest element of `xs` (empty slice -> i64 min, -9223372036854775808).
pub fn max_in(xs: []i64) i64 {
    var best: i64 = (0 - 9223372036854775807) - 1;
    for (xs) |x| {
        if (x > best) {
            best = x;
        }
    }
    return best;
}

/// Is `xs` sorted ascending (non-decreasing)? Empty and single-element
/// slices are sorted.
pub fn is_sorted(comptime T: type, xs: []T) bool {
    if (xs.len < 2) {
        return true;
    }
    var i: usize = 1;
    while (i < xs.len) : (i += 1) {
        if (xs[i - 1] > xs[i]) {
            return false;
        }
    }
    return true;
}


// --- text: integer parse/format + StrBuilder ---------------------------------

/// Parse a decimal integer (optional leading '-', digits only). Returns null
/// on an empty string, a stray sign, any non-digit byte, or i64 overflow;
/// exactly i64 min/max parse successfully.
pub fn parse_i64(s: []u8) ?i64 {
    if (s.len == 0) {
        return null;
    }
    var neg: bool = false;
    var i: usize = 0;
    if (s[0] == 45) {
        neg = true;
        i = 1;
    }
    if (i >= s.len) {
        return null;
    }
    // Accumulate NEGATIVE (|i64 min| > i64 max, so the negative range covers
    // both extremes); overflow-check before each step, no signed-overflow UB.
    var min: i64 = (0 - 9223372036854775807) - 1;
    var acc: i64 = 0;
    while (i < s.len) : (i += 1) {
        var c: u8 = s[i];
        if (c < 48 or c > 57) {
            return null;
        }
        var d: i64 = @as(i64, c) - 48;
        if (acc < (min + d) / 10) {
            return null;
        }
        acc = acc * 10 - d;
    }
    if (neg) {
        return acc;
    }
    if (acc == min) {
        return null;
    }
    return 0 - acc;
}

/// Render `v` in decimal into a freshly-allocated `[]u8` (free it with
/// `free(a, result)`). Handles i64 min by working with the negative absolute
/// value (no negation UB).
pub fn fmt_i64(a: Allocator, v: i64) []u8 {
    // n = -|v| is always representable.
    var n: i64 = v;
    if (v > 0) {
        n = 0 - v;
    }
    var digits: usize = 1;
    var t: i64 = n;
    while (t <= 0 - 10) {
        t = t / 10;
        digits += 1;
    }
    var total: usize = digits;
    if (v < 0) {
        total += 1;
    }
    var out: []u8 = alloc(a, u8, total);
    if (v < 0) {
        out[0] = 45;
    }
    var m: i64 = n;
    var i: usize = total;
    var k: usize = 0;
    while (k < digits) : (k += 1) {
        i -= 1;
        var d: i64 = 0 - (m % 10);
        out[i] = @as(u8, 48 + d);
        m = m / 10;
    }
    return out;
}

/// Render `v` in lowercase hexadecimal (no leading zeros, "0" for 0) into a
/// freshly-allocated `[]u8` (free it with `free(a, result)`).
pub fn fmt_u64_hex(a: Allocator, v: u64) []u8 {
    var digits: usize = 1;
    var t: u64 = v;
    while (t >= 16) {
        t = t / 16;
        digits += 1;
    }
    var out: []u8 = alloc(a, u8, digits);
    var m: u64 = v;
    var i: usize = digits;
    var k: usize = 0;
    while (k < digits) : (k += 1) {
        i -= 1;
        var d: u64 = m % 16;
        if (d < 10) {
            out[i] = @as(u8, 48 + d);       // '0' + d
        } else {
            out[i] = @as(u8, 87 + d);       // 'a' + (d - 10)
        }
        m = m / 16;
    }
    return out;
}

/// Does `s` end with `suffix`? (Every string ends with the empty string.)
pub fn str_ends_with(s: []u8, suffix: []u8) bool {
    if (suffix.len > s.len) {
        return false;
    }
    var off: usize = s.len - suffix.len;
    var i: usize = 0;
    while (i < suffix.len) : (i += 1) {
        if (s[off + i] != suffix[i]) {
            return false;
        }
    }
    return true;
}

/// Index of the last byte equal to `c`, or -1 if absent (mirrors
/// `str_index_of`'s i32 return).
pub fn str_last_index_of(s: []u8, c: u8) i32 {
    var i: usize = s.len;
    while (i > 0) {
        i -= 1;
        if (s[i] == c) {
            return @as(i32, i);
        }
    }
    return 0 - 1;
}

/// How many bytes of `s` equal `c`?
pub fn str_count(s: []u8, c: u8) usize {
    var n: usize = 0;
    for (s) |b| {
        if (b == c) {
            n += 1;
        }
    }
    return n;
}

// --- StrBuilder — a growable byte/string builder -----------------------------

/// A growable byte buffer for assembling strings: `append` slices, single
/// bytes, or decimal integers, then `build` an exact-length `[]u8` copy.
/// Doubles its capacity like ArrayList; pass the same Allocator throughout.
pub const StrBuilder = struct {
    buf: []u8,
    count: usize,

    /// An empty builder (initial capacity 8 bytes).
    fn init(a: Allocator) Self {
        return Self{ .buf = alloc(a, u8, 8), .count = 0 };
    }

    // Grow (doubling) until at least `extra` more bytes fit.
    fn reserve(self: *Self, a: Allocator, extra: usize) void {
        if (self.count + extra <= self.buf.len) {
            return;
        }
        var cap: usize = self.buf.len * 2;
        while (cap < self.count + extra) {
            cap = cap * 2;
        }
        var grown: []u8 = alloc(a, u8, cap);
        var i: usize = 0;
        while (i < self.count) : (i += 1) {
            grown[i] = self.buf[i];
        }
        free(a, self.buf);
        self.buf = grown;
    }

    /// Append all bytes of `s`.
    fn append(self: *Self, a: Allocator, s: []u8) void {
        self.reserve(a, s.len);
        var i: usize = 0;
        while (i < s.len) : (i += 1) {
            self.buf[self.count + i] = s[i];
        }
        self.count += s.len;
    }

    /// Append a single byte.
    fn append_byte(self: *Self, a: Allocator, b: u8) void {
        self.reserve(a, 1);
        self.buf[self.count] = b;
        self.count += 1;
    }

    /// Append the decimal rendering of `v` (same format as `fmt_i64`).
    fn append_i64(self: *Self, a: Allocator, v: i64) void {
        var t: []u8 = fmt_i64(a, v);
        self.append(a, t);
        free(a, t);
    }

    /// Number of bytes appended so far.
    fn len(self: Self) usize {
        return self.count;
    }

    /// A freshly-allocated copy of exactly `len()` bytes (free it with
    /// `free(a, result)`); the builder stays usable.
    fn build(self: Self, a: Allocator) []u8 {
        var out: []u8 = alloc(a, u8, self.count);
        var i: usize = 0;
        while (i < self.count) : (i += 1) {
            out[i] = self.buf[i];
        }
        return out;
    }

    /// Free the builder's internal buffer.
    fn deinit(self: Self, a: Allocator) void {
        free(a, self.buf);
    }
};

// --- Deque(T) — a double-ended queue on a growable ring buffer --------------

/// A double-ended queue backed by a growable ring buffer: pushes and pops at
/// both ends are amortised O(1). Logical index `i` lives at physical slot
/// `(head + i) % buf.len`; when full the buffer doubles, re-linearising the
/// ring so the front lands back at slot 0.
pub fn Deque(comptime T: type) type {
    return struct {
        buf: []T,      // ring storage; capacity == buf.len
        head: usize,   // physical slot of the front element
        count: usize,  // live elements

        /// A fresh empty deque with a small initial capacity (4 slots).
        fn init(a: Allocator) Self {
            return Self{ .buf = alloc(a, T, 4), .head = 0, .count = 0 };
        }

        /// Release the backing buffer; the deque must not be used afterwards.
        fn deinit(self: Self, a: Allocator) void {
            free(a, self.buf);
        }

        /// Number of elements currently held.
        fn len(self: Self) usize {
            return self.count;
        }

        /// True when the deque holds no elements.
        fn is_empty(self: Self) bool {
            return self.count == 0;
        }

        // Double the capacity, copying the ring out in logical order so the
        // fresh buffer is linear again (head back at slot 0).
        fn grow(self: *Self, a: Allocator) void {
            var fresh: []T = alloc(a, T, self.buf.len * 2);
            var i: usize = 0;
            while (i < self.count) : (i += 1) {
                fresh[i] = self.buf[(self.head + i) % self.buf.len];
            }
            free(a, self.buf);
            self.buf = fresh;
            self.head = 0;
        }

        /// Append `v` at the back, doubling the capacity when full.
        fn push_back(self: *Self, a: Allocator, v: T) void {
            if (self.count == self.buf.len) {
                self.grow(a);
            }
            self.buf[(self.head + self.count) % self.buf.len] = v;
            self.count += 1;
        }

        /// Prepend `v` at the front, doubling the capacity when full.
        fn push_front(self: *Self, a: Allocator, v: T) void {
            if (self.count == self.buf.len) {
                self.grow(a);
            }
            self.head = (self.head + self.buf.len - 1) % self.buf.len;
            self.buf[self.head] = v;
            self.count += 1;
        }

        /// Remove and return the back element. Unchecked, like
        /// `ArrayList.get`: popping an empty deque is undefined (it returns
        /// whatever stale value the buffer holds) — guard with `is_empty()`.
        fn pop_back(self: *Self) T {
            self.count -= 1;
            return self.buf[(self.head + self.count) % self.buf.len];
        }

        /// Remove and return the front element. Unchecked: popping an empty
        /// deque is undefined (it returns whatever stale value the buffer
        /// holds) — guard with `is_empty()`.
        fn pop_front(self: *Self) T {
            var v: T = self.buf[self.head];
            self.head = (self.head + 1) % self.buf.len;
            self.count -= 1;
            return v;
        }

        /// The front element without removing it. Unchecked: undefined on an
        /// empty deque — guard with `is_empty()`.
        fn front(self: Self) T {
            return self.buf[self.head];
        }

        /// The back element without removing it. Unchecked: undefined on an
        /// empty deque — guard with `is_empty()`.
        fn back(self: Self) T {
            return self.buf[(self.head + self.count - 1) % self.buf.len];
        }
    };
}

// --- BitSet — a heap-backed dynamic bit set over []u64 words ----------------

// Words needed to hold `nbits` bits (ceil division by 64).
fn bitset_words_for(nbits: usize) usize {
    return (nbits + 63) / 64;
}

// The single-bit mask for bit `i` within its word.
fn bitset_mask(i: usize) u64 {
    return @as(u64, 1) << @as(u64, i % 64);
}

// Set-bit count of one word (Kernighan's clear-lowest-bit loop).
fn bitset_popcount(w: u64) usize {
    var x: u64 = w;
    var n: usize = 0;
    while (x != 0) : (x = x & (x - 1)) {
        n += 1;
    }
    return n;
}

fn bitset_min(a: usize, b: usize) usize {
    if (a < b) {
        return a;
    }
    return b;
}

/// A heap-backed dynamic bit set over `[]u64` words. Bit indexes are
/// range-guarded: `set`/`clear`/`toggle` with `i >= nbits` are no-ops and
/// `has` returns `false`. Create with `BitSet.init`, release with `deinit`.
pub const BitSet = struct {
    words: []u64,
    nbits: usize,

    /// A zeroed set holding `nbits` bits. Free it with `deinit(a)`.
    fn init(a: Allocator, nbits: usize) Self {
        var w: []u64 = alloc(a, u64, bitset_words_for(nbits));
        var i: usize = 0;
        while (i < w.len) : (i += 1) {
            w[i] = 0;
        }
        return Self{ .words = w, .nbits = nbits };
    }

    /// Set bit `i` to 1 (no-op when `i >= nbits`).
    fn set(self: *Self, i: usize) void {
        if (i >= self.nbits) {
            return;
        }
        self.words[i / 64] = self.words[i / 64] | bitset_mask(i);
    }

    /// Clear bit `i` to 0 (no-op when `i >= nbits`).
    fn clear(self: *Self, i: usize) void {
        if (i >= self.nbits) {
            return;
        }
        self.words[i / 64] = self.words[i / 64] & ~bitset_mask(i);
    }

    /// Flip bit `i` (no-op when `i >= nbits`).
    fn toggle(self: *Self, i: usize) void {
        if (i >= self.nbits) {
            return;
        }
        self.words[i / 64] = self.words[i / 64] ^ bitset_mask(i);
    }

    /// Is bit `i` set? Returns `false` when `i >= nbits`.
    fn has(self: Self, i: usize) bool {
        if (i >= self.nbits) {
            return false;
        }
        return (self.words[i / 64] & bitset_mask(i)) != 0;
    }

    /// Number of set bits (population count over all words).
    fn count(self: Self) usize {
        var n: usize = 0;
        var i: usize = 0;
        while (i < self.words.len) : (i += 1) {
            n += bitset_popcount(self.words[i]);
        }
        return n;
    }

    /// In-place union: `self = self | other`. Both sets are assumed to have
    /// equal `nbits`; with mismatched sizes only the shorter word span is
    /// combined (no out-of-range access).
    fn union_with(self: *Self, other: Self) void {
        var n: usize = bitset_min(self.words.len, other.words.len);
        var i: usize = 0;
        while (i < n) : (i += 1) {
            self.words[i] = self.words[i] | other.words[i];
        }
    }

    /// In-place intersection: `self = self & other`. Both sets are assumed to
    /// have equal `nbits`; with mismatched sizes only the shorter word span is
    /// combined (no out-of-range access).
    fn intersect_with(self: *Self, other: Self) void {
        var n: usize = bitset_min(self.words.len, other.words.len);
        var i: usize = 0;
        while (i < n) : (i += 1) {
            self.words[i] = self.words[i] & other.words[i];
        }
    }

    /// In-place difference: `self = self & ~other`. Both sets are assumed to
    /// have equal `nbits`; with mismatched sizes only the shorter word span is
    /// combined (no out-of-range access).
    fn difference_with(self: *Self, other: Self) void {
        var n: usize = bitset_min(self.words.len, other.words.len);
        var i: usize = 0;
        while (i < n) : (i += 1) {
            self.words[i] = self.words[i] & ~other.words[i];
        }
    }

    /// `true` when no bit is set.
    fn is_empty(self: Self) bool {
        var i: usize = 0;
        while (i < self.words.len) : (i += 1) {
            if (self.words[i] != 0) {
                return false;
            }
        }
        return true;
    }

    /// The number of bits this set holds (its `nbits`).
    fn capacity(self: Self) usize {
        return self.nbits;
    }

    /// Clear every bit to 0 (capacity unchanged).
    fn clear_all(self: *Self) void {
        var i: usize = 0;
        while (i < self.words.len) : (i += 1) {
            self.words[i] = 0;
        }
    }

    /// Release the backing words. The set must not be used afterwards.
    fn deinit(self: Self, a: Allocator) void {
        free(a, self.words);
    }
};

// --- rng — deterministic PRNG + shuffle --------------------------------------

/// A deterministic pseudo-random number generator (xorshift64*). Seed it once
/// with `Rng.init(seed)`; the same seed always yields the same sequence.
pub const Rng = struct {
    state: u64,

    /// Create a generator from `seed`. xorshift64* requires a nonzero state,
    /// so seed 0 is mapped to the fixed constant 88172645463325252.
    pub fn init(seed: u64) Rng {
        var s: u64 = seed;
        if (s == 0) {
            s = 88172645463325252;
        }
        return Rng{ .state = s };
    }

    /// Next raw 64-bit value (xorshift64*: three xor-shifts update the state,
    /// the output is `state * 2685821657736338717` — u64 arithmetic wraps
    /// modulo 2^64 by definition, so plain `*` is the wrapping multiply).
    pub fn next_u64(self: *Rng) u64 {
        var x: u64 = self.state;
        x = x ^ (x >> 12);
        x = x ^ (x << 25);
        x = x ^ (x >> 27);
        self.state = x;
        return x * 2685821657736338717;
    }

    /// Next value in `[0, n)`, by modulo — the small modulo bias for `n` not
    /// a power of two is accepted by design. `n == 0` returns 0 (no draw is
    /// well-defined below zero); `n == 1` always returns 0.
    pub fn next_below(self: *Rng, n: u64) u64 {
        if (n == 0) {
            return 0;
        }
        return self.next_u64() % n;
    }

    /// Next value in the inclusive range `[lo, hi]`. A degenerate range
    /// (`lo >= hi`) returns `lo` without consuming a draw. The span is
    /// computed in u64 so no signed overflow occurs even for extreme bounds;
    /// the full i64 range maps one raw draw via a two's-complement cast.
    pub fn next_i64_in(self: *Rng, lo: i64, hi: i64) i64 {
        if (lo >= hi) {
            return lo;
        }
        var span: u64 = @as(u64, hi) - @as(u64, lo);
        var bound: u64 = span + 1;
        if (bound == 0) {
            return @as(i64, self.next_u64());
        }
        var off: u64 = self.next_below(bound);
        return @as(i64, @as(u64, lo) + off);
    }
};

/// Shuffle `xs` in place with the Fisher-Yates algorithm, drawing positions
/// from `r` (one `next_below(i + 1)` per element, from the last index down to
/// 1). Deterministic for a given seed; empty and single-element slices are
/// no-ops that consume no draws.
pub fn shuffle(comptime T: type, r: *Rng, xs: []T) void {
    var i: usize = xs.len;
    while (i > 1) {
        i -= 1;
        var j: usize = @as(usize, r.next_below(@as(u64, i) + 1));
        var tmp: T = xs[i];
        xs[i] = xs[j];
        xs[j] = tmp;
    }
}

// --- numtext — float/number text conversions + ASCII case utils --------------
//
// f64 parse/format, overflow-safe u64 parse, u64/padded-i64 formatting, and
// ASCII case mapping. Formatting is fixed-point over double arithmetic: the
// fraction is rounded half-up on the BINARY value, so decimal-looking ties
// follow the f64 representation (fmt_f64(2.675, 2) is "2.67" because the
// nearest double to 2.675 is 2.67499999999999982...).

// 10 raised to `n` (n >= 0) in f64, by squaring. Exact for n <= 22 (every
// power of 10 up to 10^22 is exactly representable); larger n round, and far
// larger n overflow to +inf — exactly what parse_f64's scaling wants.
fn numtext_pow10_f64(n: i64) f64 {
    var r: f64 = 1.0;
    var b: f64 = 10.0;
    var e: i64 = n;
    while (e > 0) : (e = e / 2) {
        if (e % 2 == 1) {
            r = r * b;
        }
        if (e > 1) {
            b = b * b;
        }
    }
    return r;
}

// ASCII lower-fold of one byte: 'A'..'Z' -> 'a'..'z', all others unchanged.
fn numtext_lower_byte(c: u8) u8 {
    if (c >= 65 and c <= 90) {
        return c + 32;
    }
    return c;
}

// Fixed-point rendering of a finite w >= 2^63 (always an exact integer:
// every double >= 2^53 is integral). Splits w into m0 * 2^k by exact
// halving, seeds a little-endian decimal digit array from m0 and doubles it
// k times (schoolbook carry), then emits sign + digits + '.' + d zeros.
fn numtext_fmt_big(a: Allocator, w: f64, d: i64, neg: bool) []u8 {
    var h: f64 = w;
    var k: i64 = 0;
    while (h >= 9223372036854775808.0) : (k += 1) {
        h = h / 2.0;        // exponent decrement: always exact
    }
    var m0: u64 = @as(u64, h);
    // Largest double < 2^1024 < 10^309, so 340 digit slots are plenty.
    var dig: []u8 = alloc(a, u8, 340);
    var nd: usize = 0;
    while (m0 > 0) : (m0 = m0 / 10) {
        dig[nd] = @as(u8, m0 % 10);
        nd += 1;
    }
    var t: i64 = 0;
    while (t < k) : (t += 1) {
        var carry: u8 = 0;
        var j: usize = 0;
        while (j < nd) : (j += 1) {
            var x: u8 = dig[j] * 2 + carry;     // <= 19, fits u8
            dig[j] = x % 10;
            carry = x / 10;
        }
        if (carry > 0) {
            dig[nd] = carry;
            nd += 1;
        }
    }
    var total: usize = nd;
    if (neg) {
        total += 1;
    }
    if (d > 0) {
        total += 1 + @as(usize, d);
    }
    var out: []u8 = alloc(a, u8, total);
    var i: usize = 0;
    if (neg) {
        out[0] = 45;        // '-'
        i = 1;
    }
    var r: usize = nd;
    while (r > 0) {
        r -= 1;
        out[i] = 48 + dig[r];
        i += 1;
    }
    if (d > 0) {
        out[i] = 46;        // '.'
        i += 1;
        var z: i64 = 0;
        while (z < d) : (z += 1) {
            out[i] = 48;    // '0'
            i += 1;
        }
    }
    free(a, dig);
    return out;
}

/// Parse a decimal floating-point string into an `f64`, or null on any
/// deviation from `[+|-] digits [. digits] [(e|E) [+|-] digits]` (at least
/// one mantissa digit somewhere; exponent digits required after `e`). So
/// "0.5", "-3.25", "+2.5", "5.", ".5", "1e3", "2.5E-2" parse; "", ".", "-",
/// "e3", "1e", "1e+", "1.2.3", " 1", "inf" and "nan" do not. Digits
/// accumulate in f64 (mantissas past ~15 significant digits round); the
/// exponent scales by an exact power of 10 (multiply for positive, divide
/// for negative), so values overflow to +/-inf and underflow to 0 instead
/// of failing.
pub fn parse_f64(s: []u8) ?f64 {
    var i: usize = 0;
    var neg: bool = false;
    if (i < s.len and (s[i] == 43 or s[i] == 45)) {     // '+' / '-'
        neg = s[i] == 45;
        i += 1;
    }
    var m: f64 = 0.0;
    var any: bool = false;
    while (i < s.len) {
        var c: u8 = s[i];
        if (c < 48 or c > 57) {
            break;
        }
        m = m * 10.0 + @as(f64, c - 48);
        any = true;
        i += 1;
    }
    var fracd: i64 = 0;
    if (i < s.len and s[i] == 46) {                     // '.'
        i += 1;
        while (i < s.len) {
            var c2: u8 = s[i];
            if (c2 < 48 or c2 > 57) {
                break;
            }
            m = m * 10.0 + @as(f64, c2 - 48);
            fracd += 1;
            any = true;
            i += 1;
        }
    }
    if (!any) {
        return null;
    }
    var exp: i64 = 0;
    if (i < s.len and (s[i] == 101 or s[i] == 69)) {    // 'e' / 'E'
        i += 1;
        var eneg: bool = false;
        if (i < s.len and (s[i] == 43 or s[i] == 45)) {
            eneg = s[i] == 45;
            i += 1;
        }
        var eany: bool = false;
        while (i < s.len) {
            var c3: u8 = s[i];
            if (c3 < 48 or c3 > 57) {
                break;
            }
            if (exp < 100000) {     // clamp: anything larger is +/-inf or 0 anyway
                exp = exp * 10 + @as(i64, c3 - 48);
            }
            eany = true;
            i += 1;
        }
        if (!eany) {
            return null;
        }
        if (eneg) {
            exp = 0 - exp;
        }
    }
    if (i != s.len) {
        return null;
    }
    var r: f64 = m;
    if (m != 0.0) {                 // skip scaling 0 (avoids 0 * inf = NaN)
        var e10: i64 = exp - fracd;
        if (e10 > 0) {
            r = m * numtext_pow10_f64(e10);
        }
        if (e10 < 0) {
            r = m / numtext_pow10_f64(0 - e10);
        }
    }
    if (neg) {
        return 0.0 - r;
    }
    return r;
}

/// Render `v` in unsigned decimal into a freshly-allocated `[]u8` (free it
/// with `free(a, result)`). The full u64 range, "0" for 0.
pub fn fmt_u64(a: Allocator, v: u64) []u8 {
    var digits: usize = 1;
    var t: u64 = v;
    while (t >= 10) {
        t = t / 10;
        digits += 1;
    }
    var out: []u8 = alloc(a, u8, digits);
    var m: u64 = v;
    var i: usize = digits;
    var k: usize = 0;
    while (k < digits) : (k += 1) {
        i -= 1;
        out[i] = @as(u8, 48 + (m % 10));
        m = m / 10;
    }
    return out;
}

/// Render `v` as fixed-point decimal with exactly `decimals` fraction digits
/// (clamped into 0..17; 0 means no '.') into a freshly-allocated `[]u8`
/// (free it with `free(a, result)`). The fraction is rounded half-up on the
/// binary value of `v` — see the module note on 2.675. NaN renders as
/// "nan", infinities as "inf"/"-inf"; every finite double works, including
/// magnitudes >= 2^63 (rendered exactly via decimal doubling). -0.0 renders
/// unsigned ("0.0").
pub fn fmt_f64(a: Allocator, v: f64, decimals: i64) []u8 {
    var d: i64 = decimals;
    if (d < 0) {
        d = 0;
    }
    if (d > 17) {
        d = 17;
    }
    if (v != v) {
        return str_concat(a, "nan", "");        // fresh copy: caller frees
    }
    var neg: bool = v < 0.0;
    var w: f64 = v;
    if (neg) {
        w = 0.0 - v;
    }
    if (w > 0.0 and w / 2.0 == w) {             // only +inf survives both
        if (neg) {
            return str_concat(a, "-inf", "");
        }
        return str_concat(a, "inf", "");
    }
    if (w >= 9223372036854775808.0) {           // 2^63: out of u64-truncation range
        return numtext_fmt_big(a, w, d, neg);
    }
    var ip: u64 = @as(u64, w);
    var fp: f64 = w - @as(f64, ip);             // exact: low bits of w
    var p10: u64 = 1;
    var k: i64 = 0;
    while (k < d) : (k += 1) {
        p10 = p10 * 10;                         // <= 10^17, fits u64
    }
    var fr: u64 = @as(u64, fp * @as(f64, p10) + 0.5);
    if (fr >= p10) {                            // rounded up into the next unit
        fr = 0;
        ip += 1;
    }
    var ips: []u8 = fmt_u64(a, ip);
    var total: usize = ips.len;
    if (neg) {
        total += 1;
    }
    if (d > 0) {
        total += 1 + @as(usize, d);
    }
    var out: []u8 = alloc(a, u8, total);
    var i: usize = 0;
    if (neg) {
        out[0] = 45;                            // '-'
        i = 1;
    }
    var j: usize = 0;
    while (j < ips.len) : (j += 1) {
        out[i] = ips[j];
        i += 1;
    }
    free(a, ips);
    if (d > 0) {
        out[i] = 46;                            // '.'
        i += 1;
        var frs: []u8 = fmt_u64(a, fr);
        var z: usize = @as(usize, d) - frs.len; // fr < p10 -> at most d digits
        var zi: usize = 0;
        while (zi < z) : (zi += 1) {
            out[i] = 48;                        // '0' left-pad
            i += 1;
        }
        var fi: usize = 0;
        while (fi < frs.len) : (fi += 1) {
            out[i] = frs[fi];
            i += 1;
        }
        free(a, frs);
    }
    return out;
}

/// Parse an unsigned decimal integer (digits only — no sign, no spaces).
/// Returns null on an empty string, any non-digit byte, or u64 overflow;
/// exactly 18446744073709551615 (u64 max) parses successfully.
pub fn parse_u64(s: []u8) ?u64 {
    if (s.len == 0) {
        return null;
    }
    var acc: u64 = 0;
    var i: usize = 0;
    while (i < s.len) : (i += 1) {
        var c: u8 = s[i];
        if (c < 48 or c > 57) {
            return null;
        }
        var d: u64 = @as(u64, c - 48);
        // u64 max = 18446744073709551615 = 1844674407370955161 * 10 + 5.
        if (acc > 1844674407370955161) {
            return null;
        }
        if (acc == 1844674407370955161 and d > 5) {
            return null;
        }
        acc = acc * 10 + d;
    }
    return acc;
}

/// Render `v` in decimal padded to at least `width` bytes into a
/// freshly-allocated `[]u8` (free it with `free(a, result)`). `zero_pad`
/// false pads with leading spaces ("   -42"); true pads with zeros AFTER
/// the sign ("-00042"). When the plain rendering is already `width` or
/// longer (including any `width <= 0`) it is returned unpadded.
pub fn fmt_i64_pad(a: Allocator, v: i64, width: i64, zero_pad: bool) []u8 {
    var body: []u8 = fmt_i64(a, v);
    if (@as(i64, body.len) >= width) {
        return body;
    }
    var total: usize = @as(usize, width);
    var out: []u8 = alloc(a, u8, total);
    var i: usize = 0;
    var src: usize = 0;
    if (zero_pad and v < 0) {
        out[0] = 45;            // '-' first, zeros after it
        i = 1;
        src = 1;                // skip body's own '-'
    }
    var pad: u8 = 32;           // ' '
    if (zero_pad) {
        pad = 48;               // '0'
    }
    var stop: usize = total - (body.len - src);
    while (i < stop) : (i += 1) {
        out[i] = pad;
    }
    while (src < body.len) : (src += 1) {
        out[i] = body[src];
        i += 1;
    }
    free(a, body);
    return out;
}

/// ASCII-lowercase copy of `s` ('A'..'Z' -> 'a'..'z', everything else byte-
/// for-byte, so UTF-8 multibyte sequences pass through untouched) in a
/// freshly-allocated `[]u8` (free it with `free(a, result)`).
pub fn to_lower(a: Allocator, s: []u8) []u8 {
    var out: []u8 = alloc(a, u8, s.len);
    var i: usize = 0;
    while (i < s.len) : (i += 1) {
        out[i] = numtext_lower_byte(s[i]);
    }
    return out;
}

/// ASCII-uppercase copy of `s` ('a'..'z' -> 'A'..'Z', everything else byte-
/// for-byte) in a freshly-allocated `[]u8` (free it with `free(a, result)`).
pub fn to_upper(a: Allocator, s: []u8) []u8 {
    var out: []u8 = alloc(a, u8, s.len);
    var i: usize = 0;
    while (i < s.len) : (i += 1) {
        var c: u8 = s[i];
        if (c >= 97 and c <= 122) {
            c -= 32;
        }
        out[i] = c;
    }
    return out;
}

/// Are `x` and `y` equal ignoring ASCII letter case? Allocation-free
/// per-byte comparison after lower-folding 'A'..'Z' only — non-letter bytes
/// must match exactly ('@' never equals '`').
pub fn eq_ignore_case(x: []u8, y: []u8) bool {
    if (x.len != y.len) {
        return false;
    }
    var i: usize = 0;
    while (i < x.len) : (i += 1) {
        if (numtext_lower_byte(x[i]) != numtext_lower_byte(y[i])) {
            return false;
        }
    }
    return true;
}


// --- baseenc — base64 + hex codecs over []u8 ---------------------------------
//
// Allocating encoders/decoders for RFC 4648 standard base64 (alphabet
// A-Z a-z 0-9 + /, `=` padding) and lowercase hex.
//
// Error convention: `![]u8` is not expressible (error unions wrap NAMED
// types only), so the decoders return an EMPTY slice on any invalid input.
// An empty result is also the correct decoding of an empty input, so a
// caller that must tell "error" apart from "decoded nothing" should check
// the input first (`text.len != 0` plus `b64_decoded_len(text) == 0` for
// base64, odd `text.len` for hex). Every result — including the empty one —
// is freshly allocated and safe to release with `free(a, result)`.

// A freshly-allocated zero-length slice (the codecs' empty/error result;
// never a static literal, so the caller can always `free` it).
fn baseenc_empty(a: Allocator) []u8 {
    return alloc(a, u8, 0);
}

// The base64 character for a 6-bit value 0..63 (standard alphabet).
fn baseenc_b64_char(v: u64) u8 {
    if (v < 26) {
        return @as(u8, 65 + v);      // 'A' + v
    }
    if (v < 52) {
        return @as(u8, 71 + v);      // 'a' + (v - 26)
    }
    if (v < 62) {
        return @as(u8, v - 4);       // '0' + (v - 52)
    }
    if (v == 62) {
        return 43;                   // '+'
    }
    return 47;                       // '/'
}

// The 6-bit value of a base64 character, or -1 when it is not in the
// standard alphabet ('=' is padding, not alphabet: it yields -1 too).
fn baseenc_b64_val(c: u8) i32 {
    if (c >= 65 and c <= 90) {       // 'A'..'Z'
        return @as(i32, c) - 65;
    }
    if (c >= 97 and c <= 122) {      // 'a'..'z'
        return @as(i32, c) - 71;
    }
    if (c >= 48 and c <= 57) {       // '0'..'9'
        return @as(i32, c) + 4;
    }
    if (c == 43) {                   // '+'
        return 62;
    }
    if (c == 47) {                   // '/'
        return 63;
    }
    return 0 - 1;
}

/// Base64-encoded length for `n` input bytes: 4 output characters per
/// started 3-byte group (RFC 4648 with `=` padding) — 0 -> 0, 1..3 -> 4,
/// 4..6 -> 8, and so on.
pub fn b64_encoded_len(n: usize) usize {
    return (n + 2) / 3 * 4;
}

/// Decoded byte count of a base64 `text`, judged by length and trailing
/// padding only: `text.len / 4 * 3` minus one per trailing `=` (at most
/// two). Returns 0 when `text.len` is not a positive multiple of 4. Note
/// this helper does not validate the alphabet: `b64_decode` can still
/// reject a `text` this function sizes.
pub fn b64_decoded_len(text: []u8) usize {
    if (text.len == 0 or text.len % 4 != 0) {
        return 0;
    }
    var n: usize = text.len / 4 * 3;
    if (text[text.len - 1] == 61) {          // '='
        n -= 1;
        if (text[text.len - 2] == 61) {
            n -= 1;
        }
    }
    return n;
}

/// Encode `data` as RFC 4648 standard base64 (alphabet A-Z a-z 0-9 + /,
/// `=` padding) into a freshly-allocated `[]u8` of exactly
/// `b64_encoded_len(data.len)` bytes — free it with `free(a, result)`.
/// Empty input yields an empty (zero-length, still freeable) result.
pub fn b64_encode(a: Allocator, data: []u8) []u8 {
    var out: []u8 = alloc(a, u8, b64_encoded_len(data.len));
    var i: usize = 0;
    var o: usize = 0;
    while (i + 3 <= data.len) : (i += 3) {
        var n: u64 = (@as(u64, data[i]) << 16) | (@as(u64, data[i + 1]) << 8) | @as(u64, data[i + 2]);
        out[o] = baseenc_b64_char((n >> 18) & 63);
        out[o + 1] = baseenc_b64_char((n >> 12) & 63);
        out[o + 2] = baseenc_b64_char((n >> 6) & 63);
        out[o + 3] = baseenc_b64_char(n & 63);
        o += 4;
    }
    var rem: usize = data.len - i;
    if (rem == 1) {
        var n1: u64 = @as(u64, data[i]) << 16;
        out[o] = baseenc_b64_char((n1 >> 18) & 63);
        out[o + 1] = baseenc_b64_char((n1 >> 12) & 63);
        out[o + 2] = 61;                     // '='
        out[o + 3] = 61;
    }
    if (rem == 2) {
        var n2: u64 = (@as(u64, data[i]) << 16) | (@as(u64, data[i + 1]) << 8);
        out[o] = baseenc_b64_char((n2 >> 18) & 63);
        out[o + 1] = baseenc_b64_char((n2 >> 12) & 63);
        out[o + 2] = baseenc_b64_char((n2 >> 6) & 63);
        out[o + 3] = 61;                     // '='
    }
    return out;
}

/// Decode RFC 4648 standard base64 into a freshly-allocated `[]u8` — free
/// it with `free(a, result)`. Strict: `text.len` must be a multiple of 4,
/// every character must come from the standard alphabet, and `=` may appear
/// only as one or two FINAL padding characters; ANY violation returns an
/// empty slice (see the module-header error convention — `![]u8` is not
/// expressible). The unused low bits of a padded final group are ignored,
/// not required to be zero. `""` decodes to an empty slice (success).
pub fn b64_decode(a: Allocator, text: []u8) []u8 {
    if (text.len == 0) {
        return baseenc_empty(a);
    }
    if (text.len % 4 != 0) {
        return baseenc_empty(a);
    }
    // Padding: at most the final two characters (text.len >= 4 here).
    var pad: usize = 0;
    if (text[text.len - 1] == 61) {          // '='
        pad = 1;
        if (text[text.len - 2] == 61) {
            pad = 2;
        }
    }
    // Every non-padding character must be in the alphabet; this also
    // rejects '=' anywhere before the final padding run.
    var body: usize = text.len - pad;
    var k: usize = 0;
    while (k < body) : (k += 1) {
        if (baseenc_b64_val(text[k]) < 0) {
            return baseenc_empty(a);
        }
    }
    var out: []u8 = alloc(a, u8, text.len / 4 * 3 - pad);
    var g: usize = 0;
    var o: usize = 0;
    while (g + 4 < text.len) : (g += 4) {    // every group but the last
        var n: u64 = (@as(u64, baseenc_b64_val(text[g])) << 18) | (@as(u64, baseenc_b64_val(text[g + 1])) << 12) | (@as(u64, baseenc_b64_val(text[g + 2])) << 6) | @as(u64, baseenc_b64_val(text[g + 3]));
        out[o] = @as(u8, (n >> 16) & 255);
        out[o + 1] = @as(u8, (n >> 8) & 255);
        out[o + 2] = @as(u8, n & 255);
        o += 3;
    }
    // Last group (g == text.len - 4): padding characters contribute 0 bits.
    var c2: u64 = 0;
    var c3: u64 = 0;
    if (pad < 2) {
        c2 = @as(u64, baseenc_b64_val(text[g + 2]));
    }
    if (pad < 1) {
        c3 = @as(u64, baseenc_b64_val(text[g + 3]));
    }
    var last: u64 = (@as(u64, baseenc_b64_val(text[g])) << 18) | (@as(u64, baseenc_b64_val(text[g + 1])) << 12) | (c2 << 6) | c3;
    out[o] = @as(u8, (last >> 16) & 255);
    if (pad < 2) {
        out[o + 1] = @as(u8, (last >> 8) & 255);
    }
    if (pad < 1) {
        out[o + 2] = @as(u8, last & 255);
    }
    return out;
}

// The lowercase hex character for a 4-bit value 0..15.
fn baseenc_hex_digit(v: u8) u8 {
    if (v < 10) {
        return 48 + v;               // '0' + v
    }
    return 87 + v;                   // 'a' + (v - 10)
}

// The value of a hex character (accepts 0-9, a-f and A-F), or -1 when it
// is not a hex digit.
fn baseenc_hex_val(c: u8) i32 {
    if (c >= 48 and c <= 57) {       // '0'..'9'
        return @as(i32, c) - 48;
    }
    if (c >= 97 and c <= 102) {      // 'a'..'f'
        return @as(i32, c) - 87;
    }
    if (c >= 65 and c <= 70) {       // 'A'..'F'
        return @as(i32, c) - 55;
    }
    return 0 - 1;
}

/// Encode `data` as lowercase hex, two characters per byte, into a
/// freshly-allocated `[]u8` of `data.len * 2` bytes — free it with
/// `free(a, result)`. Empty input yields an empty (freeable) result.
pub fn hex_encode(a: Allocator, data: []u8) []u8 {
    var out: []u8 = alloc(a, u8, data.len * 2);
    var i: usize = 0;
    while (i < data.len) : (i += 1) {
        out[i * 2] = baseenc_hex_digit(data[i] / 16);
        out[i * 2 + 1] = baseenc_hex_digit(data[i] % 16);
    }
    return out;
}

/// Decode a hex string (case-insensitive: 0-9, a-f, A-F) into a
/// freshly-allocated `[]u8` of `text.len / 2` bytes — free it with
/// `free(a, result)`. An odd-length input or any non-hex character returns
/// an empty slice (see the module-header error convention — `![]u8` is not
/// expressible). `""` decodes to an empty slice (success).
pub fn hex_decode(a: Allocator, text: []u8) []u8 {
    if (text.len % 2 != 0) {
        return baseenc_empty(a);
    }
    var k: usize = 0;
    while (k < text.len) : (k += 1) {
        if (baseenc_hex_val(text[k]) < 0) {
            return baseenc_empty(a);
        }
    }
    var out: []u8 = alloc(a, u8, text.len / 2);
    var j: usize = 0;
    while (j < out.len) : (j += 1) {
        out[j] = @as(u8, baseenc_hex_val(text[j * 2]) * 16 + baseenc_hex_val(text[j * 2 + 1]));
    }
    return out;
}

// --- hashes — checksums & non-crypto hashes over []u8 ------------------------
//
// One-shot digests of a byte slice, plus a streaming Crc32. All arithmetic is
// unsigned (u32 wraps mod 2^32, u64 mod 2^64 — C-defined), so there is no
// overflow UB anywhere in this module. None of these are cryptographic.

// One step of reflected CRC-32 (IEEE 802.3, polynomial 0xEDB88320 =
// 3988292384): xor the byte into the low bits, then 8 conditional
// shift-and-xor rounds. Operates on the *internal* (pre-final-xor) state.
fn hashes_crc32_byte(crc: u32, b: u8) u32 {
    var c: u32 = crc ^ @as(u32, b);
    var k: i64 = 0;
    while (k < 8) : (k += 1) {
        if ((c & 1) != 0) {
            c = (c >> 1) ^ 3988292384;  // 0xEDB88320
        } else {
            c = c >> 1;
        }
    }
    return c;
}

/// CRC-32 of `data` (IEEE 802.3, the zlib/PNG/Ethernet checksum): reflected,
/// polynomial 0xEDB88320, init and final xor 0xFFFFFFFF. Empty input -> 0;
/// `crc32("123456789") == 3421780262` (0xCBF43926). Uses a 16-entry nibble
/// table built locally (no globals); equals the streaming `Crc32` result.
pub fn crc32(data: []u8) u32 {
    // table[n] = the CRC state reached by shifting nibble n through 4 rounds.
    var table: [16]u32 = [16]u32{ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    var n: usize = 0;
    while (n < 16) : (n += 1) {
        var e: u32 = @as(u32, n);
        var k: i64 = 0;
        while (k < 4) : (k += 1) {
            if ((e & 1) != 0) {
                e = (e >> 1) ^ 3988292384;  // 0xEDB88320
            } else {
                e = e >> 1;
            }
        }
        table[n] = e;
    }
    var c: u32 = 4294967295;                // ~0: initial state
    for (data) |b| {
        c = c ^ @as(u32, b);
        c = table[@as(usize, c & 15)] ^ (c >> 4);   // low nibble
        c = table[@as(usize, c & 15)] ^ (c >> 4);   // high nibble
    }
    return c ^ 4294967295;                  // final xor
}

/// Streaming CRC-32 (same parameters as `crc32`): feed any number of `update`
/// slices, then read the digest with `final`. `final` does not consume the
/// state, so more `update`s may follow (the digest then covers all bytes fed
/// so far). `Crc32.init()` -> `update(...)` -> `final()` over the
/// concatenation of the updates equals one-shot `crc32` of the whole input.
pub const Crc32 = struct {
    state: u32,   // internal state = digest-so-far ^ 0xFFFFFFFF

    /// A fresh hasher (no bytes fed; `final()` of it is 0, like `crc32("")`).
    fn init() Self {
        return Self{ .state = 4294967295 };
    }

    /// Feed all bytes of `data` (an empty slice is a no-op).
    fn update(self: *Self, data: []u8) void {
        var c: u32 = self.state;
        for (data) |b| {
            c = hashes_crc32_byte(c, b);
        }
        self.state = c;
    }

    /// The CRC-32 of every byte fed so far (applies the final xor; the
    /// hasher itself is left untouched).
    fn final(self: Self) u32 {
        return self.state ^ 4294967295;
    }
};

/// FNV-1a 32-bit hash of `data`: h = 2166136261, then per byte
/// h = (h ^ byte) * 16777619, wrapping mod 2^32. Empty input returns the
/// offset basis 2166136261. Fast and well-distributed for hash tables;
/// not cryptographic.
pub fn fnv1a32(data: []u8) u32 {
    var h: u32 = 2166136261;        // FNV-1a 32-bit offset basis
    for (data) |b| {
        h = h ^ @as(u32, b);
        h = h * 16777619;           // FNV 32-bit prime, wraps mod 2^32
    }
    return h;
}

/// FNV-1a 64-bit hash of `data`: h = 14695981039346656037, then per byte
/// h = (h ^ byte) * 1099511628211, wrapping mod 2^64. Empty input returns
/// the offset basis 14695981039346656037 (0xcbf29ce484222325).
pub fn fnv1a64(data: []u8) u64 {
    // The offset basis exceeds the i64 literal range, so build it by u64
    // wraparound: 0 - 3750763034362895579 == 2^64 - 3750763034362895579
    //           == 14695981039346656037.
    var h: u64 = 0;
    h = h - 3750763034362895579;
    for (data) |b| {
        h = h ^ @as(u64, b);
        h = h * 1099511628211;      // FNV 64-bit prime, wraps mod 2^64
    }
    return h;
}

/// Adler-32 checksum of `data` (the zlib checksum, RFC 1950): two running
/// sums mod 65521 — `s1` of the bytes (starting at 1), `s2` of the `s1`
/// values — packed as `(s2 << 16) | s1`. Empty input -> 1;
/// `adler32("Wikipedia") == 300286872` (0x11E60398).
pub fn adler32(data: []u8) u32 {
    var s1: u32 = 1;
    var s2: u32 = 0;
    for (data) |b| {
        s1 = (s1 + @as(u32, b)) % 65521;
        s2 = (s2 + s1) % 65521;
    }
    return (s2 << 16) | s1;
}

/// djb2 string hash (Bernstein): h = 5381, then per byte h = h * 33 + byte,
/// wrapping mod 2^32. Empty input -> 5381; `djb2("a") == 177670`
/// (5381 * 33 + 97). The classic additive variant (not the xor variant).
pub fn djb2(data: []u8) u32 {
    var h: u32 = 5381;
    for (data) |b| {
        h = h * 33 + @as(u32, b);
    }
    return h;
}

// --- strops — splitting / joining / trimming / replacing over `[]u8` ---------
//
// Splitting is iterator-style (no closures in the language, and `?[]u8` is
// not expressible, so iteration is a `next(*Self) bool` + `current(Self) []u8`
// two-call protocol). Subslice-returning functions (`trim*`, `current`) are
// ZERO-COPY views into the input — the input must outlive them and there is
// nothing to free. Allocating functions (`split_collect`, `join`, `replace`)
// return fresh storage: free results with `free(a, result)` and collected
// span lists with `.deinit(a)`.

// Is `b` ASCII whitespace? (space 32, tab 9, LF 10, CR 13)
fn strops_is_space(b: u8) bool {
    return b == 32 or b == 9 or b == 10 or b == 13;
}

// Does `needle` occur in `s` starting exactly at index `at`?
fn strops_match_at(s: []u8, needle: []u8, at: usize) bool {
    if (at + needle.len > s.len) {
        return false;
    }
    var k: usize = 0;
    while (k < needle.len) : (k += 1) {
        if (s[at + k] != needle[k]) {
            return false;
        }
    }
    return true;
}

// First index i >= start with s[i .. i + needle.len] == needle, or -1 if
// absent. Requires needle.len >= 1 (callers guard the empty-needle case).
fn strops_find_from(s: []u8, needle: []u8, start: usize) i64 {
    if (needle.len > s.len) {
        return 0 - 1;
    }
    var i: usize = start;
    var last: usize = s.len - needle.len;
    while (i <= last) : (i += 1) {
        if (strops_match_at(s, needle, i)) {
            return @as(i64, i);
        }
    }
    return 0 - 1;
}

/// An `(off, len)` pair naming the subslice `src[off .. off + len]` of some
/// source string. `split_collect` returns these instead of slices because a
/// generic type argument must be a bare type name — `ArrayList([]u8)` is not
/// expressible. Recover the field text with `src[p.off .. p.off + p.len]`,
/// or hand the whole list to `join`.
pub const SpanPair = struct {
    off: usize,
    len: usize,
};

/// Iterator over the fields of a string split on a single separator byte.
/// Protocol (the language has no closures and `?[]u8` is not expressible,
/// so iteration is two calls):
///
///     var it: Splitter = split_init("a,b", 44);
///     while (it.next()) {
///         var field: []u8 = it.current();
///     }
///
/// `next` advances to the following field, returning `true` while one was
/// produced; `current` is the field most recently advanced to, a zero-copy
/// subslice of the source. Empty fields between consecutive separators ARE
/// yielded, a leading/trailing separator yields a leading/trailing empty
/// field, and the empty string yields exactly one empty field — the field
/// count always equals separator-count + 1. Iterate with a `var` binding
/// (`next` is a pointer-receiver method).
pub const Splitter = struct {
    src: []u8,
    sep: u8,
    pos: usize,
    cur_off: usize,
    cur_len: usize,
    done: bool,

    /// Advance to the next field; `true` if one was produced.
    fn next(self: *Self) bool {
        if (self.done) {
            return false;
        }
        var start: usize = self.pos;
        var i: usize = start;
        while (i < self.src.len) : (i += 1) {
            if (self.src[i] == self.sep) {
                break;
            }
        }
        self.cur_off = start;
        self.cur_len = i - start;
        if (i < self.src.len) {
            self.pos = i + 1;
        } else {
            self.done = true;
        }
        return true;
    }

    /// The current field — call only after a `next()` that returned `true`.
    fn current(self: Self) []u8 {
        return self.src[self.cur_off..self.cur_off + self.cur_len];
    }
};

/// Iterator over the fields of a string split on a multi-byte separator
/// string. Same `next`/`current` protocol and empty-field rules as
/// `Splitter`; separator matches are found left-to-right and never overlap
/// (after a match the scan resumes past it, so `"aaa"` split on `"aa"` is
/// `""`, `"a"`). An EMPTY separator never matches: the whole source is
/// yielded as a single field.
pub const StrSplitter = struct {
    src: []u8,
    sep: []u8,
    pos: usize,
    cur_off: usize,
    cur_len: usize,
    done: bool,

    /// Advance to the next field; `true` if one was produced.
    fn next(self: *Self) bool {
        if (self.done) {
            return false;
        }
        self.cur_off = self.pos;
        if (self.sep.len == 0) {
            self.cur_len = self.src.len - self.pos;
            self.done = true;
            return true;
        }
        var m: i64 = strops_find_from(self.src, self.sep, self.pos);
        if (m < 0) {
            self.cur_len = self.src.len - self.pos;
            self.done = true;
        } else {
            self.cur_len = @as(usize, m) - self.pos;
            self.pos = @as(usize, m) + self.sep.len;
        }
        return true;
    }

    /// The current field — call only after a `next()` that returned `true`.
    fn current(self: Self) []u8 {
        return self.src[self.cur_off..self.cur_off + self.cur_len];
    }
};

/// A `Splitter` over the fields of `s` separated by the byte `sep` —
/// zero-copy, nothing to free. See `Splitter` for the iteration protocol
/// and the empty-field rules.
pub fn split_init(s: []u8, sep: u8) Splitter {
    return Splitter{
        .src = s,
        .sep = sep,
        .pos = 0,
        .cur_off = 0,
        .cur_len = 0,
        .done = false,
    };
}

/// A `StrSplitter` over the fields of `s` separated by the string `sep` —
/// zero-copy, nothing to free. See `StrSplitter` for the protocol, the
/// non-overlapping match rule and the empty-separator guard.
pub fn split_init_str(s: []u8, sep: []u8) StrSplitter {
    return StrSplitter{
        .src = s,
        .sep = sep,
        .pos = 0,
        .cur_off = 0,
        .cur_len = 0,
        .done = false,
    };
}

/// All fields of `s` split on the byte `sep`, in order, as `(off, len)`
/// spans into `s` (empty fields included — same rules as `Splitter`, so the
/// list always holds separator-count + 1 spans and is never empty). Returns
/// a fresh `ArrayList(SpanPair)`; release it with `.deinit(a)`.
pub fn split_collect(a: Allocator, s: []u8, sep: u8) ArrayList(SpanPair) {
    var out: ArrayList(SpanPair) = ArrayList(SpanPair).init(a);
    var it: Splitter = split_init(s, sep);
    while (it.next()) {
        out.push(a, SpanPair{ .off = it.cur_off, .len = it.cur_len });
    }
    return out;
}

/// `s` without leading ASCII whitespace (space/tab/LF/CR) — a zero-copy
/// subslice of `s`, nothing to free.
pub fn trim_start(s: []u8) []u8 {
    var i: usize = 0;
    while (i < s.len and strops_is_space(s[i])) {
        i += 1;
    }
    return s[i..s.len];
}

/// `s` without trailing ASCII whitespace (space/tab/LF/CR) — a zero-copy
/// subslice of `s`, nothing to free.
pub fn trim_end(s: []u8) []u8 {
    var j: usize = s.len;
    while (j > 0 and strops_is_space(s[j - 1])) {
        j -= 1;
    }
    return s[0..j];
}

/// `s` without leading or trailing ASCII whitespace (space/tab/LF/CR) —
/// zero-copy. Interior whitespace is kept; an all-whitespace `s` trims to
/// the empty string.
pub fn trim(s: []u8) []u8 {
    return trim_end(trim_start(s));
}

/// Join the `parts` spans of `src` with `sep` between consecutive fields:
/// `f0 sep f1 sep … fN`. An empty list joins to the empty string. Returns a
/// freshly-allocated string; free with `free(a, result)`. Round-trip law:
/// `join(a, s, split_collect(a, s, b), <the 1-byte string of b>)` rebuilds
/// `s` exactly.
pub fn join(a: Allocator, src: []u8, parts: ArrayList(SpanPair), sep: []u8) []u8 {
    var b: StrBuilder = StrBuilder.init(a);
    var k: usize = 0;
    while (k < parts.len()) : (k += 1) {
        if (k > 0) {
            b.append(a, sep);
        }
        var p: SpanPair = parts.get(k);
        b.append(a, src[p.off..p.off + p.len]);
    }
    var out: []u8 = b.build(a);
    b.deinit(a);
    return out;
}

/// `s` with every occurrence of `from` replaced by `to` — matches are found
/// left-to-right and never overlap (after a match the scan resumes past the
/// replaced bytes, so `replace("aaa", "aa", "b")` is `"ba"`). Returns a
/// freshly-allocated string (even when nothing matched); free with
/// `free(a, result)`. Guard: an EMPTY `from` matches nowhere and returns an
/// unchanged copy of `s`.
pub fn replace(a: Allocator, s: []u8, from: []u8, to: []u8) []u8 {
    var b: StrBuilder = StrBuilder.init(a);
    if (from.len == 0) {
        b.append(a, s);
    } else {
        var i: usize = 0;
        while (i < s.len) {
            if (strops_match_at(s, from, i)) {
                b.append(a, to);
                i += from.len;
            } else {
                b.append_byte(a, s[i]);
                i += 1;
            }
        }
    }
    var out: []u8 = b.build(a);
    b.deinit(a);
    return out;
}

// --- glob — glob pattern matching over []u8 ----------------------------------
//
// A single entry point, `glob_match`, implementing the classic shell-style
// glob dialect over raw bytes with an ITERATIVE two-pointer star-backtrack
// matcher (no recursion), plus `glob_is_literal` to detect pattern-free
// strings. Worst case O(len(pattern) * len(text)); typical patterns are
// linear.

// Length in bytes of the single pattern element starting at `p` (`p` must be
// in range). `\x` escapes span 2 bytes (a dangling trailing `\` spans 1);
// `[...]` classes span up to and including their closing `]`, where a `]`
// directly after `[` or `[!` counts as a literal member, not the closer; an
// unterminated class falls back to a 1-byte literal `[`. Everything else
// (including `*` and `?`) is 1 byte.
fn glob_elem_len(pattern: []u8, p: usize) usize {
    var c: u8 = pattern[p];
    if (c == 92) {                                     // '\\' escape
        if (p + 1 < pattern.len) {
            return 2;
        }
        return 1;                                      // dangling: literal '\\'
    }
    if (c == 91) {                                     // '[' class
        var i: usize = p + 1;
        if (i < pattern.len and pattern[i] == 33) {    // '!' negation
            i += 1;
        }
        if (i < pattern.len and pattern[i] == 93) {    // ']' first => literal member
            i += 1;
        }
        while (i < pattern.len) : (i += 1) {
            if (pattern[i] == 93) {                    // closing ']'
                return (i + 1) - p;
            }
        }
        return 1;                                      // unterminated: literal '['
    }
    return 1;                                          // '?', '*' or plain byte
}

// Does the single pattern element starting at `p` match the text byte `c`?
// Handles `?`, `\x` escapes, `[...]` / `[!...]` classes with inclusive byte
// ranges, and plain literal bytes. `*` is never passed here (the main loop
// consumes stars itself); were it passed, it would compare as a literal.
fn glob_elem_match(pattern: []u8, p: usize, c: u8) bool {
    var pc: u8 = pattern[p];
    if (pc == 63) {                                    // '?': any one byte
        return true;
    }
    if (pc == 92) {                                    // '\\' escape
        if (p + 1 < pattern.len) {
            return pattern[p + 1] == c;
        }
        return c == 92;                                // dangling: literal '\\'
    }
    if (pc == 91) {                                    // '[' class
        var elen: usize = glob_elem_len(pattern, p);
        if (elen == 1) {
            return c == 91;                            // unterminated: literal '['
        }
        var i: usize = p + 1;
        var neg: bool = false;
        if (pattern[i] == 33) {                        // '!'
            neg = true;
            i += 1;
        }
        var last: usize = p + elen - 1;                // index of the closing ']'
        var hit: bool = false;
        while (i < last) {
            if (i + 2 < last and pattern[i + 1] == 45) {   // 'x-y' range ('-')
                if (pattern[i] <= c and c <= pattern[i + 2]) {
                    hit = true;
                }
                i += 3;
            } else {
                if (pattern[i] == c) {                 // literal member
                    hit = true;
                }
                i += 1;
            }
        }
        if (neg) {
            return !hit;
        }
        return hit;
    }
    return pc == c;                                    // plain literal byte
}

/// Glob-match `pattern` against the whole of `text` (raw bytes, case
/// sensitive, no special treatment of `/` or leading dots). Supported
/// dialect:
///
///   - `*` matches any run of bytes, including the empty run.
///   - `?` matches exactly one byte of any value.
///   - `[abc]` matches one byte that is a member; `[a-z]` is an inclusive
///     byte-value range; members and ranges mix (`[a-cx0-9]`). `[!...]`
///     negates the set (`!` only — `^` is not a negation marker). A `]`
///     placed directly after `[` or `[!` is a literal member; a `-` that is
///     first, last, or right after a range is literal. A class needs a
///     closing `]`: an unterminated `[` (this includes `[]`, whose `]` is
///     taken as a member) matches a literal `[` byte. Backslash is NOT
///     special inside a class.
///   - `\x` matches the pattern byte `x` literally (`\*` matches `*`); a
///     trailing lone `\` matches a literal backslash.
///   - every other byte matches itself.
///
/// Iterative two-pointer matcher with star backtracking: on a mismatch after
/// a `*`, the most recent star re-expands by one byte and matching resumes —
/// for whole-string glob matching only the latest star ever needs to retry,
/// so no recursion or stack is required. Worst case O(len(pattern) *
/// len(text)).
pub fn glob_match(pattern: []u8, text: []u8) bool {
    var p: usize = 0;        // next pattern element
    var t: usize = 0;        // next text byte
    var has_star: bool = false;
    var star_p: usize = 0;   // pattern index just after the latest '*'
    var star_t: usize = 0;   // text index the latest '*' expansion started at
    while (t < text.len) {
        if (p < pattern.len and pattern[p] == 42) {    // '*'
            star_p = p + 1;
            star_t = t;
            has_star = true;
            p += 1;                                    // try the empty run first
        } else if (p < pattern.len and glob_elem_match(pattern, p, text[t])) {
            p += glob_elem_len(pattern, p);
            t += 1;
        } else if (has_star) {
            star_t += 1;                               // star eats one more byte
            t = star_t;
            p = star_p;
        } else {
            return false;
        }
    }
    // Text consumed: only (possibly star) pattern tail may remain.
    while (p < pattern.len and pattern[p] == 42) {
        p += 1;
    }
    return p == pattern.len;
}

/// True when `pattern` contains none of the glob metacharacter bytes `*`,
/// `?`, `[`, `\` — for such patterns `glob_match(pattern, text)` is exactly
/// `str_eq(pattern, text)`. Conservative: a pattern that only *behaves*
/// literally (e.g. an unterminated `[abc`) still returns `false`.
pub fn glob_is_literal(pattern: []u8) bool {
    for (pattern) |b| {
        if (b == 42 or b == 63 or b == 91 or b == 92) {
            return false;
        }
    }
    return true;
}

// --- json — a JSON parser + serializer (arena-style, zero-copy) -------------
//
// A real RFC-8259-shaped JSON reader/writer with no recursive types: the
// document is an ARENA of `JsonNode`s held in one growable `[]JsonNode`,
// linked by i32 indices (`first_child` / `next_sibling`, -1 = none). Strings,
// object keys and number texts are ZERO-COPY spans (`off`/`len`) into the
// original input, so a parsed `Json` borrows `src` and allocates only the
// node arena. Parse errors never panic: `Json.ok` goes false and `err_pos`
// records the byte offset of the FIRST error.

/// Node kind: the JSON `null` literal.
pub const JSON_NULL: u8 = 0;
/// Node kind: the JSON `false` literal.
pub const JSON_FALSE: u8 = 1;
/// Node kind: the JSON `true` literal.
pub const JSON_TRUE: u8 = 2;
/// Node kind: a number (`num` holds the f64 value, `str_off`/`str_len` its
/// source text).
pub const JSON_NUM: u8 = 3;
/// Node kind: a string (`str_off`/`str_len` span the RAW content between the
/// quotes — escapes validated but not decoded; see `Json.str_decode`).
pub const JSON_STR: u8 = 4;
/// Node kind: an array (children linked via `first_child`/`next_sibling`).
pub const JSON_ARR: u8 = 5;
/// Node kind: an object (children are the member values; each carries its
/// key's raw span in `key_off`/`key_len`).
pub const JSON_OBJ: u8 = 6;
/// The "no such node" kind returned by `Json.kind_of` for an invalid index.
pub const JSON_BAD: u8 = 255;

/// Maximum container nesting depth accepted by `json_parse` (a value nested
/// inside more than this many arrays/objects is a parse error, never a stack
/// overflow — the parser recurses at most this deep).
pub const JSON_MAX_DEPTH: i32 = 64;

// Is `c` an ASCII decimal digit?
fn json_is_digit(c: u8) bool {
    return c >= 48 and c <= 57;
}

// Is `c` an ASCII hex digit (0-9 a-f A-F)?
fn json_is_hex(c: u8) bool {
    if (c >= 48 and c <= 57) {
        return true;
    }
    if (c >= 97 and c <= 102) {
        return true;
    }
    return c >= 65 and c <= 70;
}

// m * 10^e in f64. `m` is a non-negative integer-valued mantissa accumulated
// from decimal digits. 10^k is formed by repeated multiplication (exact up to
// 10^22) and applied with ONE multiply or divide, so short decimals like
// "2.75" or "1e2" convert exactly; |e| is clamped to 400 (beyond that the
// result saturates to inf / 0 anyway). m == 0 short-circuits to 0 so a huge
// exponent on a zero mantissa cannot form 0 * inf (NaN).
fn json_scale10(m: f64, e: i64) f64 {
    if (m == 0.0) {
        return 0.0;
    }
    var k: i64 = e;
    if (k > 400) {
        k = 400;
    }
    if (k < 0 - 400) {
        k = 0 - 400;
    }
    var i: i64 = k;
    if (i < 0) {
        i = 0 - i;
    }
    var p: f64 = 1.0;
    while (i > 0) : (i -= 1) {
        p = p * 10.0;
    }
    if (k >= 0) {
        return m * p;
    }
    return m / p;
}

/// One arena node of a parsed JSON document. Nodes live in `Json.nodes` and
/// reference each other by index (i32, -1 = none) — JSON's recursive shape
/// with no recursive type. All spans index the ORIGINAL input (`Json.src`).
pub const JsonNode = struct {
    /// One of the `JSON_*` kind constants.
    kind: u8,
    /// The numeric value (kind `JSON_NUM` only; else 0).
    num: f64,
    /// Raw source span: string content between the quotes (escapes NOT
    /// decoded), or the number's text. 0/0 for other kinds.
    str_off: usize,
    str_len: usize,
    /// Raw source span of this node's object key (members of an object only;
    /// 0/0 elsewhere — an object member always has a key, possibly empty).
    key_off: usize,
    key_len: usize,
    /// Arena index of the first child (arrays/objects), -1 if none.
    first_child: i32,
    /// Arena index of the last child (parse-time O(1) append), -1 if none.
    last_child: i32,
    /// Arena index of the next sibling under the same parent, -1 if none.
    next_sibling: i32,
    /// Number of direct children (array elements / object members).
    child_count: i32,
};

/// A parsed JSON document: a node arena over a borrowed `src`. Build one with
/// `json_parse`, inspect it with the accessors below, serialize it back with
/// `json_emit`, release it with `deinit`. `src` must outlive the `Json` (all
/// string/key/number accessors return zero-copy views into it). On a parse
/// error `ok` is false, `err_pos` is the byte offset of the first error and
/// `root()` is -1; accessors on a failed parse return their miss values.
pub const Json = struct {
    /// The original input text (borrowed, never freed by `deinit`).
    src: []u8,
    /// The node arena; `count` entries of `nodes` are live.
    nodes: []JsonNode,
    count: usize,
    /// Arena index of the document's root value, -1 after a failed parse.
    root_idx: i32,
    /// True iff the whole input parsed as exactly one JSON value.
    ok: bool,
    /// Byte offset into `src` of the FIRST parse error (0 when `ok`).
    err_pos: usize,
    // Internal parse state: input cursor + the last scanned string span.
    pos: usize,
    scratch_off: usize,
    scratch_len: usize,

    // Record the first error position; later errors keep the first.
    fn set_err(self: *Self, p: usize) void {
        if (self.ok) {
            self.ok = false;
            self.err_pos = p;
        }
    }

    // Advance the cursor past JSON whitespace (space, tab, LF, CR).
    fn skip_ws(self: *Self) void {
        while (self.pos < self.src.len) {
            var c: u8 = self.src[self.pos];
            if (c == 32 or c == 9 or c == 10 or c == 13) {
                self.pos += 1;
            } else {
                break;
            }
        }
    }

    // Append a fresh zeroed node of `kind` to the arena (doubling growth)
    // and return its index.
    fn push_node(self: *Self, a: Allocator, kind: u8) i32 {
        if (self.count == self.nodes.len) {
            var grown: []JsonNode = alloc(a, JsonNode, self.nodes.len * 2);
            var i: usize = 0;
            while (i < self.count) : (i += 1) {
                grown[i] = self.nodes[i];
            }
            free(a, self.nodes);
            self.nodes = grown;
        }
        self.nodes[self.count] = JsonNode{
            .kind = kind,
            .num = 0.0,
            .str_off = 0,
            .str_len = 0,
            .key_off = 0,
            .key_len = 0,
            .first_child = 0 - 1,
            .last_child = 0 - 1,
            .next_sibling = 0 - 1,
            .child_count = 0,
        };
        self.count += 1;
        return @as(i32, self.count - 1);
    }

    // Link `child` as the last child of `parent` (O(1) via last_child).
    fn append_child(self: *Self, parent: i32, child: i32) void {
        var p: JsonNode = self.nodes[@as(usize, parent)];
        if (p.last_child >= 0) {
            self.nodes[@as(usize, p.last_child)].next_sibling = child;
        } else {
            p.first_child = child;
        }
        p.last_child = child;
        p.child_count += 1;
        self.nodes[@as(usize, parent)] = p;
    }

    // Scan a string at the cursor (src[pos] == '"'). Validates escapes
    // (\" \\ \/ \b \f \n \r \t and \uXXXX with 4 hex digits) and rejects
    // unescaped control bytes (< 0x20). On success the cursor is past the
    // closing quote and scratch_off/scratch_len span the RAW content.
    fn scan_string(self: *Self) bool {
        self.pos += 1;
        var start: usize = self.pos;
        while (self.pos < self.src.len) {
            var c: u8 = self.src[self.pos];
            if (c == 34) {
                self.scratch_off = start;
                self.scratch_len = self.pos - start;
                self.pos += 1;
                return true;
            }
            if (c == 92) {
                self.pos += 1;
                if (self.pos >= self.src.len) {
                    self.set_err(self.pos);
                    return false;
                }
                var e: u8 = self.src[self.pos];
                if (e == 34 or e == 92 or e == 47 or e == 98 or e == 102
                    or e == 110 or e == 114 or e == 116) {
                    // " \ / b f n r t
                    self.pos += 1;
                } else if (e == 117) {
                    // \uXXXX — exactly four hex digits
                    self.pos += 1;
                    var k: i32 = 0;
                    while (k < 4) : (k += 1) {
                        if (self.pos >= self.src.len) {
                            self.set_err(self.pos);
                            return false;
                        }
                        if (!json_is_hex(self.src[self.pos])) {
                            self.set_err(self.pos);
                            return false;
                        }
                        self.pos += 1;
                    }
                } else {
                    self.set_err(self.pos);
                    return false;
                }
            } else if (c < 32) {
                self.set_err(self.pos);
                return false;
            } else {
                self.pos += 1;
            }
        }
        self.set_err(self.pos);
        return false;
    }

    // Parse a number at the cursor (strict JSON grammar: optional '-', "0" or
    // [1-9][0-9]*, optional fraction, optional exponent — no leading zeros,
    // no bare '.', no '+' sign on the mantissa). The f64 value accumulates
    // decimal digits and scales once via json_scale10: short decimals are
    // exact; very long mantissas round in f64; huge exponents saturate to
    // inf / 0. Returns the node index, or -1 after set_err.
    fn parse_number(self: *Self, a: Allocator) i32 {
        var start: usize = self.pos;
        var neg: bool = false;
        if (self.src[self.pos] == 45) {
            neg = true;
            self.pos += 1;
        }
        if (self.pos >= self.src.len) {
            self.set_err(self.pos);
            return 0 - 1;
        }
        if (!json_is_digit(self.src[self.pos])) {
            self.set_err(self.pos);
            return 0 - 1;
        }
        var m: f64 = 0.0;
        if (self.src[self.pos] == 48) {
            // a leading 0 is a whole integer part by itself
            self.pos += 1;
        } else {
            while (self.pos < self.src.len and json_is_digit(self.src[self.pos])) {
                m = m * 10.0 + @as(f64, @as(i64, self.src[self.pos]) - 48);
                self.pos += 1;
            }
        }
        var fd: i64 = 0;
        if (self.pos < self.src.len and self.src[self.pos] == 46) {
            self.pos += 1;
            if (self.pos >= self.src.len) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            if (!json_is_digit(self.src[self.pos])) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            while (self.pos < self.src.len and json_is_digit(self.src[self.pos])) {
                m = m * 10.0 + @as(f64, @as(i64, self.src[self.pos]) - 48);
                fd += 1;
                self.pos += 1;
            }
        }
        var e10: i64 = 0;
        if (self.pos < self.src.len and (self.src[self.pos] == 101 or self.src[self.pos] == 69)) {
            self.pos += 1;
            var eneg: bool = false;
            if (self.pos < self.src.len and (self.src[self.pos] == 43 or self.src[self.pos] == 45)) {
                eneg = self.src[self.pos] == 45;
                self.pos += 1;
            }
            if (self.pos >= self.src.len) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            if (!json_is_digit(self.src[self.pos])) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            var ev: i64 = 0;
            while (self.pos < self.src.len and json_is_digit(self.src[self.pos])) {
                if (ev < 100000) {
                    // clamp: anything larger only saturates further
                    ev = ev * 10 + (@as(i64, self.src[self.pos]) - 48);
                }
                self.pos += 1;
            }
            if (eneg) {
                e10 = 0 - ev;
            } else {
                e10 = ev;
            }
        }
        var v: f64 = json_scale10(m, e10 - fd);
        if (neg) {
            v = 0.0 - v;
        }
        var id: i32 = self.push_node(a, JSON_NUM);
        var n: JsonNode = self.nodes[@as(usize, id)];
        n.num = v;
        n.str_off = start;
        n.str_len = self.pos - start;
        self.nodes[@as(usize, id)] = n;
        return id;
    }

    // Parse an array at the cursor (src[pos] == '['). Strict commas: no
    // trailing comma, elements separated by exactly one ','.
    fn parse_array(self: *Self, a: Allocator, depth: i32) i32 {
        var id: i32 = self.push_node(a, JSON_ARR);
        self.pos += 1;
        self.skip_ws();
        if (self.pos < self.src.len and self.src[self.pos] == 93) {
            self.pos += 1;
            return id;
        }
        while (true) {
            var child: i32 = self.parse_value(a, depth + 1);
            if (child < 0) {
                return 0 - 1;
            }
            self.append_child(id, child);
            self.skip_ws();
            if (self.pos >= self.src.len) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            var c: u8 = self.src[self.pos];
            if (c == 93) {
                self.pos += 1;
                return id;
            }
            if (c != 44) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            self.pos += 1;
        }
        return 0 - 1; // unreachable: the loop always returns
    }

    // Parse an object at the cursor (src[pos] == '{'). Each member is
    // "key" ':' value; the member VALUE node carries the key's raw span.
    fn parse_object(self: *Self, a: Allocator, depth: i32) i32 {
        var id: i32 = self.push_node(a, JSON_OBJ);
        self.pos += 1;
        self.skip_ws();
        if (self.pos < self.src.len and self.src[self.pos] == 125) {
            self.pos += 1;
            return id;
        }
        while (true) {
            self.skip_ws();
            if (self.pos >= self.src.len) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            if (self.src[self.pos] != 34) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            if (!self.scan_string()) {
                return 0 - 1;
            }
            var koff: usize = self.scratch_off;
            var klen: usize = self.scratch_len;
            self.skip_ws();
            if (self.pos >= self.src.len) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            if (self.src[self.pos] != 58) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            self.pos += 1;
            var child: i32 = self.parse_value(a, depth + 1);
            if (child < 0) {
                return 0 - 1;
            }
            var n: JsonNode = self.nodes[@as(usize, child)];
            n.key_off = koff;
            n.key_len = klen;
            self.nodes[@as(usize, child)] = n;
            self.append_child(id, child);
            self.skip_ws();
            if (self.pos >= self.src.len) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            var c: u8 = self.src[self.pos];
            if (c == 125) {
                self.pos += 1;
                return id;
            }
            if (c != 44) {
                self.set_err(self.pos);
                return 0 - 1;
            }
            self.pos += 1;
        }
        return 0 - 1; // unreachable: the loop always returns
    }

    // Parse one JSON value at the cursor. Bounded recursion: `depth` counts
    // container nesting from 1 at the root; past JSON_MAX_DEPTH it errors.
    fn parse_value(self: *Self, a: Allocator, depth: i32) i32 {
        if (depth > JSON_MAX_DEPTH) {
            self.set_err(self.pos);
            return 0 - 1;
        }
        self.skip_ws();
        if (self.pos >= self.src.len) {
            self.set_err(self.pos);
            return 0 - 1;
        }
        var c: u8 = self.src[self.pos];
        if (c == 110) {
            // n
            if (str_starts_with(self.src[self.pos..self.src.len], "null")) {
                self.pos += 4;
                return self.push_node(a, JSON_NULL);
            }
            self.set_err(self.pos);
            return 0 - 1;
        }
        if (c == 116) {
            // t
            if (str_starts_with(self.src[self.pos..self.src.len], "true")) {
                self.pos += 4;
                return self.push_node(a, JSON_TRUE);
            }
            self.set_err(self.pos);
            return 0 - 1;
        }
        if (c == 102) {
            // f
            if (str_starts_with(self.src[self.pos..self.src.len], "false")) {
                self.pos += 5;
                return self.push_node(a, JSON_FALSE);
            }
            self.set_err(self.pos);
            return 0 - 1;
        }
        if (c == 34) {
            // "
            if (!self.scan_string()) {
                return 0 - 1;
            }
            var off: usize = self.scratch_off;
            var len: usize = self.scratch_len;
            var id: i32 = self.push_node(a, JSON_STR);
            var n: JsonNode = self.nodes[@as(usize, id)];
            n.str_off = off;
            n.str_len = len;
            self.nodes[@as(usize, id)] = n;
            return id;
        }
        if (c == 91) {
            // [
            return self.parse_array(a, depth);
        }
        if (c == 123) {
            // {
            return self.parse_object(a, depth);
        }
        if (c == 45 or json_is_digit(c)) {
            return self.parse_number(a);
        }
        self.set_err(self.pos);
        return 0 - 1;
    }

    /// Arena index of the root value, or -1 after a failed parse.
    fn root(self: Self) i32 {
        return self.root_idx;
    }

    /// The kind of node `idx` (a `JSON_*` constant), or `JSON_BAD` when `idx`
    /// is not a live node index.
    fn kind_of(self: Self, idx: i32) u8 {
        if (idx < 0 or @as(usize, idx) >= self.count) {
            return JSON_BAD;
        }
        return self.nodes[@as(usize, idx)].kind;
    }

    /// The numeric value of a `JSON_NUM` node; 0.0 for any other/invalid node.
    fn num_at(self: Self, idx: i32) f64 {
        if (self.kind_of(idx) != JSON_NUM) {
            return 0.0;
        }
        return self.nodes[@as(usize, idx)].num;
    }

    /// Zero-copy view of node `idx`'s raw source span: a string's content
    /// between the quotes (escape sequences still encoded — `\n` is the two
    /// bytes `\` `n`; use `str_decode` for the decoded bytes) or a number's
    /// exact source text. Empty for any other/invalid node. A VIEW into
    /// `src` — do not free it.
    fn str_at(self: Self, idx: i32) []u8 {
        var k: u8 = self.kind_of(idx);
        if (k != JSON_STR and k != JSON_NUM) {
            return "";
        }
        var n: JsonNode = self.nodes[@as(usize, idx)];
        var hi: usize = n.str_off + n.str_len;
        return self.src[n.str_off..hi];
    }

    /// Zero-copy view of the raw (still-escaped) object key carried by node
    /// `idx` (a member value of some object). Empty for non-members and
    /// invalid indexes. A VIEW into `src` — do not free it.
    fn key_at(self: Self, idx: i32) []u8 {
        if (idx < 0 or @as(usize, idx) >= self.count) {
            return "";
        }
        var n: JsonNode = self.nodes[@as(usize, idx)];
        var hi: usize = n.key_off + n.key_len;
        return self.src[n.key_off..hi];
    }

    /// Decode a `JSON_STR` node's content into a freshly-allocated `[]u8`
    /// (free it with `free(a, result)`): `\" \\ \/ \b \f \n \r \t` become
    /// their bytes; a `\uXXXX` escape decodes to a single `?` placeholder
    /// byte (documented limitation — no UTF-8 encoding of code points).
    /// Non-escape bytes (including UTF-8 sequences) copy through unchanged.
    /// Any other/invalid node yields a freshly-allocated empty slice.
    fn str_decode(self: Self, a: Allocator, idx: i32) []u8 {
        if (self.kind_of(idx) != JSON_STR) {
            return alloc(a, u8, 0);
        }
        var n: JsonNode = self.nodes[@as(usize, idx)];
        var b: StrBuilder = StrBuilder.init(a);
        var i: usize = 0;
        while (i < n.str_len) {
            var c: u8 = self.src[n.str_off + i];
            if (c == 92) {
                i += 1;
                var e: u8 = self.src[n.str_off + i];
                if (e == 98) {
                    b.append_byte(a, 8); // \b
                } else if (e == 102) {
                    b.append_byte(a, 12); // \f
                } else if (e == 110) {
                    b.append_byte(a, 10); // \n
                } else if (e == 114) {
                    b.append_byte(a, 13); // \r
                } else if (e == 116) {
                    b.append_byte(a, 9); // \t
                } else if (e == 117) {
                    b.append_byte(a, 63); // \uXXXX -> '?'
                    i += 4;
                } else {
                    b.append_byte(a, e); // \" \\ \/ keep the escaped byte
                }
                i += 1;
            } else {
                b.append_byte(a, c);
                i += 1;
            }
        }
        var out: []u8 = b.build(a);
        b.deinit(a);
        return out;
    }

    /// Number of direct children of an array (elements) or object (members);
    /// 0 for any other/invalid node.
    fn arr_len(self: Self, idx: i32) usize {
        var k: u8 = self.kind_of(idx);
        if (k != JSON_ARR and k != JSON_OBJ) {
            return 0;
        }
        return @as(usize, self.nodes[@as(usize, idx)].child_count);
    }

    /// Arena index of child `i` (0-based) of an array — or, positionally, of
    /// an object's i-th member value. -1 when out of range or `idx` is not a
    /// container. O(i) sibling walk.
    fn arr_get(self: Self, idx: i32, i: usize) i32 {
        var k: u8 = self.kind_of(idx);
        if (k != JSON_ARR and k != JSON_OBJ) {
            return 0 - 1;
        }
        var cur: i32 = self.nodes[@as(usize, idx)].first_child;
        var step: usize = 0;
        while (cur >= 0 and step < i) {
            cur = self.nodes[@as(usize, cur)].next_sibling;
            step += 1;
        }
        return cur;
    }

    /// Arena index of the member value whose key equals `key` in object
    /// `idx`, or -1 (missing key, or `idx` not an object). Keys compare as
    /// RAW bytes (`str_eq` on the undecoded span): a key containing escapes
    /// must be queried in its escaped spelling. With duplicate keys the
    /// FIRST match wins.
    fn obj_get(self: Self, idx: i32, key: []u8) i32 {
        if (self.kind_of(idx) != JSON_OBJ) {
            return 0 - 1;
        }
        var cur: i32 = self.nodes[@as(usize, idx)].first_child;
        while (cur >= 0) {
            var n: JsonNode = self.nodes[@as(usize, cur)];
            var hi: usize = n.key_off + n.key_len;
            if (str_eq(self.src[n.key_off..hi], key)) {
                return cur;
            }
            cur = n.next_sibling;
        }
        return 0 - 1;
    }

    /// Release the node arena (pass the allocator given to `json_parse`).
    /// `src` is borrowed and is NOT freed. The `Json` must not be used
    /// afterwards.
    fn deinit(self: Self, a: Allocator) void {
        free(a, self.nodes);
    }
};

/// Parse `src` as one JSON document into an arena `Json` (release it with
/// `deinit(a)`; `src` is borrowed and must outlive the result). Full JSON:
/// `null`/`true`/`false`, numbers (sign, fraction, exponent — value held as
/// `f64`, short decimals exactly; the original text is kept too), strings
/// with escape validation (`\" \\ \/ \b \f \n \r \t`, `\uXXXX`), arrays,
/// objects, and `space`/`tab`/`CR`/`LF` whitespace. Strict where JSON is:
/// no trailing commas, no leading zeros ("01" fails), no trailing garbage
/// after the root value, unescaped control bytes rejected, container depth
/// capped at `JSON_MAX_DEPTH`. On ANY error the result has `ok == false`,
/// `err_pos` = the first bad byte's offset, and `root() == -1` (so every
/// accessor returns its documented miss value).
pub fn json_parse(a: Allocator, src: []u8) Json {
    var j: Json = Json{
        .src = src,
        .nodes = alloc(a, JsonNode, 8),
        .count = 0,
        .root_idx = 0 - 1,
        .ok = true,
        .err_pos = 0,
        .pos = 0,
        .scratch_off = 0,
        .scratch_len = 0,
    };
    var root: i32 = j.parse_value(a, 1);
    if (root >= 0) {
        j.skip_ws();
        if (j.pos < j.src.len) {
            j.set_err(j.pos); // trailing garbage after the root value
        } else {
            j.root_idx = root;
        }
    }
    return j;
}

// Serialize the subtree rooted at `idx` into `b` (minified). Strings and
// numbers are reproduced from their raw source spans — already-valid JSON
// text, so emission is escape-correct and numbers lose no precision.
// Recursion is bounded by JSON_MAX_DEPTH (every Json comes from json_parse).
fn json_emit_node(a: Allocator, j: Json, b: *StrBuilder, idx: i32) void {
    var n: JsonNode = j.nodes[@as(usize, idx)];
    if (n.kind == JSON_NULL) {
        b.append(a, "null");
        return;
    }
    if (n.kind == JSON_FALSE) {
        b.append(a, "false");
        return;
    }
    if (n.kind == JSON_TRUE) {
        b.append(a, "true");
        return;
    }
    if (n.kind == JSON_NUM or n.kind == JSON_STR) {
        var hi: usize = n.str_off + n.str_len;
        if (n.kind == JSON_STR) {
            b.append_byte(a, 34); // "
        }
        b.append(a, j.src[n.str_off..hi]);
        if (n.kind == JSON_STR) {
            b.append_byte(a, 34); // "
        }
        return;
    }
    if (n.kind != JSON_ARR and n.kind != JSON_OBJ) {
        return; // defensive: unreachable for nodes built by json_parse
    }
    var open: u8 = 91; // [
    var close: u8 = 93; // ]
    if (n.kind == JSON_OBJ) {
        open = 123; // {
        close = 125; // }
    }
    b.append_byte(a, open);
    var cur: i32 = n.first_child;
    var first: bool = true;
    while (cur >= 0) {
        if (!first) {
            b.append_byte(a, 44); // ,
        }
        first = false;
        var c: JsonNode = j.nodes[@as(usize, cur)];
        if (n.kind == JSON_OBJ) {
            b.append_byte(a, 34); // "
            var khi: usize = c.key_off + c.key_len;
            b.append(a, j.src[c.key_off..khi]);
            b.append_byte(a, 34); // "
            b.append_byte(a, 58); // :
        }
        json_emit_node(a, j, b, cur);
        cur = c.next_sibling;
    }
    b.append_byte(a, close);
}

/// Serialize `j` back to JSON text in a freshly-allocated `[]u8` (free it
/// with `free(a, result)`). Output is MINIFIED (no whitespace). Strings,
/// object keys and numbers are emitted from their raw source spans, so the
/// text round-trips losslessly (escapes preserved verbatim, numbers keep
/// their exact original spelling — `0.50` stays `0.50`, `1e2` stays `1e2`).
/// A failed parse (`ok == false`) yields an empty (freshly-allocated) slice.
pub fn json_emit(a: Allocator, j: Json) []u8 {
    var b: StrBuilder = StrBuilder.init(a);
    if (j.root_idx >= 0) {
        json_emit_node(a, j, &b, j.root_idx);
    }
    var out: []u8 = b.build(a);
    b.deinit(a);
    return out;
}


// --- heap — a binary max-heap / priority queue over i64 ----------------------
//
// One array-backed binary MAX-heap, exposed two ways: `Heap` is the growable
// priority queue over an explicit `Allocator` (doubling by alloc + copy +
// free — there is no `realloc`, SPEC §16.3), and `heapify` / `heap_sort` /
// `heap_is_valid` are free functions over storage the CALLER owns, so a
// fixed `[N]i64` array can be heaped and sorted without allocating at all.
// Both share the same two sift primitives, so the heap the container
// maintains is byte-for-byte the heap the free functions accept.
//
// Layout: the largest element sits at index 0; the children of index `i` are
// `2i+1` and `2i+2`, its parent is `(i-1)/2`. The invariant is
// `xs[parent] >= xs[child]` for every child — exactly what `heap_is_valid`
// checks. Equal elements are allowed everywhere; nothing here is stable, so
// the order among equal elements is unspecified.
//
// Empty-heap convention (honest): `peek_max`, `pop_max` and `replace_max`
// return `?i64` and yield `null` on an empty heap — no panic, and no stale
// read of whatever the buffer still holds (`Deque.pop_front` is explicitly
// unchecked; this is not). `?i64` IS expressible (§11, unlike `?[]u8`), and
// a heap of `i64` may legitimately contain i64 min, so a sentinel return
// would be genuinely ambiguous — the optional is worth its unwrap. Use
// `h.pop_max().?` when `len()` has already been checked, `orelse <default>`
// otherwise. `drain_desc`/`heap_k_largest` allocate; every other operation
// except `push` is allocation-free.

// Move the element at `start` UP toward the root while it is greater than
// its parent, restoring the heap property after an insertion at `start`.
// Only the path to the root is touched: O(log n) comparisons. The slice
// length is irrelevant here (sifting up never looks at children), so callers
// may pass the whole backing buffer.
fn heap_sift_up(xs: []i64, start: usize) void {
    var i: usize = start;
    while (i > 0) {
        var parent: usize = (i - 1) / 2;
        if (xs[parent] >= xs[i]) {
            break;
        }
        var t: i64 = xs[parent];
        xs[parent] = xs[i];
        xs[i] = t;
        i = parent;
    }
}

// Move the element at `start` DOWN past the LARGER of its two children while
// it is smaller than that child, restoring the heap property inside the
// region `xs[0..n]`. `n` may be smaller than `xs.len`: `heap_sort` shrinks
// the heap region while the sorted tail stays in the same slice, and `Heap`
// passes its live count rather than its capacity.
fn heap_sift_down(xs: []i64, n: usize, start: usize) void {
    var i: usize = start;
    while (true) {
        var l: usize = i * 2 + 1;
        if (l >= n) {
            break;                      // no children: done
        }
        var big: usize = l;
        var r: usize = l + 1;
        if (r < n and xs[r] > xs[l]) {
            big = r;
        }
        if (xs[i] >= xs[big]) {
            break;                      // parent already dominates
        }
        var t: i64 = xs[i];
        xs[i] = xs[big];
        xs[big] = t;
        i = big;
    }
}

/// Is `xs` a valid binary max-heap — is every node at index `i` at least as
/// large as its children at `2i+1` and `2i+2`? Empty and single-element
/// slices are heaps, and so is any slice of equal elements. O(n), no
/// allocation, `xs` untouched.
pub fn heap_is_valid(xs: []i64) bool {
    var i: usize = 0;
    while (i < xs.len) : (i += 1) {
        var l: usize = i * 2 + 1;
        if (l < xs.len and xs[i] < xs[l]) {
            return false;
        }
        var r: usize = l + 1;
        if (r < xs.len and xs[i] < xs[r]) {
            return false;
        }
    }
    return true;
}

/// Rearrange `xs` in place into a valid binary max-heap (Floyd's bottom-up
/// build: sift every internal node down, from the last one — index
/// `xs.len / 2 - 1` — back to the root). O(n), strictly cheaper than
/// `xs.len` separate insertions. Slices shorter than 2 elements are already
/// heaps and are left untouched. `heap_is_valid(xs)` is true afterwards for
/// every input.
pub fn heapify(xs: []i64) void {
    if (xs.len < 2) {
        return;
    }
    var i: usize = xs.len / 2;          // one past the last internal node
    while (i > 0) {
        i -= 1;
        heap_sift_down(xs, xs.len, i);
    }
}

/// Sort `xs` in place, ASCENDING, by heapsort: build a max-heap over the
/// whole slice, then repeatedly swap the root (the largest element still in
/// the heap) with the last unsorted slot and sift the new root down over the
/// heap region, which shrinks by one each round. O(n log n) in the WORST
/// case with no allocation and no recursion — the trade against the
/// `sort(i64, xs)` quicksort, which is faster on average but O(n^2) on an
/// adversarial input and recurses. Not stable. Empty and single-element
/// slices are no-ops.
pub fn heap_sort(xs: []i64) void {
    if (xs.len < 2) {
        return;
    }
    heapify(xs);
    var n: usize = xs.len;
    while (n > 1) {
        n -= 1;                         // xs[n] becomes its final slot
        var t: i64 = xs[0];
        xs[0] = xs[n];
        xs[n] = t;
        heap_sift_down(xs, n, 0);
    }
}

/// A growable binary MAX-heap (priority queue) of `i64` on an explicit
/// allocator: `push` in O(log n), `peek_max` in O(1), `pop_max` in
/// O(log n). Build one with `Heap.init(a)`, `Heap.init_capacity(a, n)` or
/// `Heap.from_slice(a, xs)`; release it with `deinit(a)`. Pass the SAME
/// allocator to every call. `peek_max`/`pop_max`/`replace_max` return
/// `?i64` — `null` means empty (see the module header). The live elements
/// are `items[0..count]`, always a valid heap between calls, so
/// `heap_is_valid(h.items[0..h.len()])` holds at every observation point.
pub const Heap = struct {
    items: []i64,       // backing storage; only items[0..count] is live
    count: usize,       // number of live elements

    /// An empty heap with a small initial capacity (4 slots). Free it with
    /// `deinit(a)`.
    fn init(a: Allocator) Self {
        return Self{ .items = alloc(a, i64, 4), .count = 0 };
    }

    /// An empty heap whose buffer already holds at least `cap` elements, so
    /// `cap` pushes cannot reallocate. `cap == 0` still allocates one slot
    /// (doubling from zero would never grow). Free it with `deinit(a)`.
    fn init_capacity(a: Allocator, cap: usize) Self {
        var c: usize = cap;
        if (c == 0) {
            c = 1;
        }
        return Self{ .items = alloc(a, i64, c), .count = 0 };
    }

    /// A heap holding a COPY of every element of `xs`, built in O(n) with
    /// Floyd's `heapify` instead of `xs.len` sift-ups. `xs` itself is not
    /// modified and need not outlive the heap. Free it with `deinit(a)`.
    fn from_slice(a: Allocator, xs: []i64) Self {
        var cap: usize = xs.len;
        if (cap == 0) {
            cap = 1;
        }
        var buf: []i64 = alloc(a, i64, cap);
        var i: usize = 0;
        while (i < xs.len) : (i += 1) {
            buf[i] = xs[i];
        }
        heapify(buf[0..xs.len]);
        return Self{ .items = buf, .count = xs.len };
    }

    // Double the backing buffer: allocate, copy the live prefix, free the
    // old storage (there is no `realloc`, SPEC §16.3).
    fn grow(self: *Self, a: Allocator) void {
        var grown: []i64 = alloc(a, i64, self.items.len * 2);
        var i: usize = 0;
        while (i < self.count) : (i += 1) {
            grown[i] = self.items[i];
        }
        free(a, self.items);
        self.items = grown;
    }

    /// Insert `x`, restoring the heap property by sifting it up, O(log n).
    /// The buffer doubles when full (amortised O(1) allocation cost).
    fn push(self: *Self, a: Allocator, x: i64) void {
        if (self.count == self.items.len) {
            self.grow(a);
        }
        self.items[self.count] = x;
        self.count += 1;
        heap_sift_up(self.items, self.count - 1);
    }

    /// Push every element of `xs`, in order. Equivalent to a `push` loop;
    /// for a heap that is still EMPTY, `Heap.from_slice` is the O(n) way.
    fn push_slice(self: *Self, a: Allocator, xs: []i64) void {
        for (xs) |x| {
            self.push(a, x);
        }
    }

    /// The largest element without removing it, or `null` when the heap is
    /// empty. O(1).
    fn peek_max(self: Self) ?i64 {
        if (self.count == 0) {
            return null;
        }
        return self.items[0];
    }

    /// Remove and return the largest element, or `null` when the heap is
    /// empty (the heap is then left untouched). The last element takes the
    /// root's place and sifts down, O(log n). The buffer never shrinks.
    fn pop_max(self: *Self) ?i64 {
        if (self.count == 0) {
            return null;
        }
        var top: i64 = self.items[0];
        self.count -= 1;
        if (self.count > 0) {
            self.items[0] = self.items[self.count];
            heap_sift_down(self.items, self.count, 0);
        }
        return top;
    }

    /// Replace the largest element with `x` in ONE sift-down and return the
    /// element replaced. On an empty heap this returns `null` and changes
    /// nothing — `x` is NOT inserted, because growing needs an allocator
    /// this signature does not take; use `push` for that case. Cheaper than
    /// `pop_max` then `push` (one sift instead of two) and it never
    /// reallocates, which makes it the bounded top-k primitive.
    fn replace_max(self: *Self, x: i64) ?i64 {
        if (self.count == 0) {
            return null;
        }
        var top: i64 = self.items[0];
        self.items[0] = x;
        heap_sift_down(self.items, self.count, 0);
        return top;
    }

    /// Number of elements currently held.
    fn len(self: Self) usize {
        return self.count;
    }

    /// True when the heap holds no elements.
    fn is_empty(self: Self) bool {
        return self.count == 0;
    }

    /// Slots the backing buffer currently holds — always `>= len()`. Grows
    /// by doubling and never shrinks (`clear` and `pop_max` keep it).
    fn capacity(self: Self) usize {
        return self.items.len;
    }

    /// Drop every element, KEEPING the backing buffer for reuse: no
    /// allocation and no free, so the heap stays usable and `deinit(a)` is
    /// still required to release the storage.
    fn clear(self: *Self) void {
        self.count = 0;
    }

    /// Every element in DESCENDING order in a freshly-allocated `[]i64` of
    /// exactly `len()` elements, DRAINING the heap (empty afterwards, but
    /// still usable — its buffer is retained). Free the result with
    /// `free(a, result)`; an empty heap yields a zero-length slice that is
    /// still freeable. O(n log n).
    fn drain_desc(self: *Self, a: Allocator) []i64 {
        var out: []i64 = alloc(a, i64, self.count);
        var i: usize = 0;
        while (self.count > 0) : (i += 1) {
            out[i] = self.pop_max().?;
        }
        return out;
    }

    /// Release the backing buffer. The heap must not be used afterwards.
    fn deinit(self: Self, a: Allocator) void {
        free(a, self.items);
    }
};

/// The `k` largest elements of `xs` in DESCENDING order, in a
/// freshly-allocated `[]i64` — free it with `free(a, result)`. `k` above
/// `xs.len` is clamped, so the result always holds `min(k, xs.len)`
/// elements; `k == 0` yields a zero-length (still freeable) slice. `xs` is
/// NOT modified: the work happens in a private copy. O(n + k log n) — one
/// Floyd build plus `k` pops, cheaper than sorting when `k` is small.
pub fn heap_k_largest(a: Allocator, xs: []i64, k: usize) []i64 {
    var n: usize = k;
    if (n > xs.len) {
        n = xs.len;
    }
    var h: Heap = Heap.from_slice(a, xs);
    var out: []i64 = alloc(a, i64, n);
    var i: usize = 0;
    while (i < n) : (i += 1) {
        out[i] = h.pop_max().?;
    }
    h.deinit(a);
    return out;
}


// --- datetime — proleptic-Gregorian civil date arithmetic on i64 -------------
//
// Pure CIVIL DATE math: no OS clock, no time zones, no time of day. The
// calendar is the PROLEPTIC Gregorian one — the Gregorian rules projected
// backwards through the 1582 reform and past year 1 into year 0 and negative
// ("astronomical") years, where year 0 is 1 BC, year -1 is 2 BC, and so on.
// Every year has the usual twelve months and the plain Gregorian leap rule
// applies at every point in time, so dates before 1582 will NOT agree with
// the Julian calendar that was in civil use back then — that is the standard
// ISO-8601 convention and it is what makes date arithmetic total.
//
// The pivot is the `days_from_civil` / `civil_from_days` pair (Howard
// Hinnant's chronological algorithms, the ones behind C++20 `<chrono>`):
// they shift the year to start on March 1 — so the leap day is last and
// every other month length is regular — and count 400-year "eras" of exactly
// 146097 days. The result is branch-light integer arithmetic that is exact
// for negative days without any special casing, and an epoch day count that
// round-trips: `civil_from_days(days_from_civil(y, m, d))` is `y`-`m`-`d`
// for every real date. Day 0 is 1970-01-01 (a Thursday), 1969-12-31 is -1.
//
// Everything here is `i64` and allocation-free except `fmt_iso_date` (and
// the `CivilDate.fmt` method), which take an explicit `Allocator` like the
// rest of std. Nothing panics on nonsense input: predicates return false,
// `days_in_month` returns 0 for a month outside 1..12, and `parse_iso_date`
// reports a validity flag instead of failing. Caveat: the arithmetic is not
// overflow-checked — keep years within roughly +/-25 million (the day count
// and the `y * 12` in `add_months` must fit in i64), which every real
// calendar use does by a wide margin.

/// Is `y` a leap year in the proleptic Gregorian calendar? Divisible by 4,
/// except centuries, except multiples of 400. The test is sign-agnostic, so
/// it applies unchanged to year 0 and to negative years: 0 and -400 are
/// leap, -100 is not, -4 is.
pub fn is_leap_year(y: i64) bool {
    if (y % 4 != 0) {
        return false;
    }
    if (y % 100 != 0) {
        return true;
    }
    return y % 400 == 0;
}

/// The number of days in month `m` (1..12) of year `y` — 31/30 as usual and
/// 28 or 29 for February according to `is_leap_year`. A month outside 1..12
/// returns 0 (no panic), which also makes `is_valid_date` reject it.
pub fn days_in_month(y: i64, m: i64) i64 {
    if (m < 1 or m > 12) {
        return 0;
    }
    if (m == 2) {
        if (is_leap_year(y)) {
            return 29;
        }
        return 28;
    }
    if (m == 4 or m == 6 or m == 9 or m == 11) {
        return 30;
    }
    return 31;
}

/// The number of days in year `y`: 366 in a leap year, 365 otherwise.
pub fn days_in_year(y: i64) i64 {
    if (is_leap_year(y)) {
        return 366;
    }
    return 365;
}

/// Is `y`-`m`-`d` a real calendar date? The month must be 1..12 and the day
/// 1..`days_in_month(y, m)`; the year is unrestricted (every i64 year exists
/// in the proleptic calendar).
pub fn is_valid_date(y: i64, m: i64, d: i64) bool {
    if (m < 1 or m > 12) {
        return false;
    }
    if (d < 1) {
        return false;
    }
    return d <= days_in_month(y, m);
}

/// Days since the epoch 1970-01-01 for the civil date `y`-`m`-`d` (negative
/// before the epoch): 1970-01-01 -> 0, 1970-01-02 -> 1, 1969-12-31 -> -1,
/// 2000-03-01 -> 11017, 0000-03-01 -> -719468.
///
/// Hinnant's algorithm: March-based years (`m <= 2` counts as the tail of
/// the previous year, putting the leap day last) turn the month lengths into
/// the regular pattern `(153 * mp + 2) / 5`; the year is then split into a
/// 400-year era of exactly 146097 days plus a year-of-era in 0..399, so
/// every division below has a non-negative dividend and C's truncating `/`
/// is already the floor. `d` outside the month's real range is not rejected
/// — it simply extends past the month end (`days_from_civil(2024, 1, 32)`
/// equals `days_from_civil(2024, 2, 1)`), which is occasionally useful and
/// always consistent.
pub fn days_from_civil(y: i64, m: i64, d: i64) i64 {
    var ay: i64 = y;
    if (m <= 2) {
        ay -= 1;
    }
    var era: i64 = ay / 400;
    if (ay < 0) {
        era = (ay - 399) / 400;         // floor for negative years
    }
    var yoe: i64 = ay - era * 400;      // [0, 399]
    var mp: i64 = m - 3;                // March-based month index
    if (m <= 2) {
        mp = m + 9;
    }
    var doy: i64 = (153 * mp + 2) / 5 + d - 1;              // [0, 365]
    var doe: i64 = yoe * 365 + yoe / 4 - yoe / 100 + doy;   // [0, 146096]
    return era * 146097 + doe - 719468;
}

/// The day of the week of `y`-`m`-`d`, 0 = Sunday through 6 = Saturday.
/// 1970-01-01 (day 0) was a Thursday, so this is `(days + 4) mod 7` taken
/// with a FLOOR remainder (`mod_floor`) — correct for pre-epoch dates too.
pub fn day_of_week(y: i64, m: i64, d: i64) i64 {
    return mod_floor(days_from_civil(y, m, d) + 4, 7);
}

/// The 1-based day of the year of `y`-`m`-`d`: 1 for January 1, 365 in a
/// common year and 366 in a leap year for December 31. Computed as the
/// distance from January 1 of the same year, so it needs a valid month.
pub fn day_of_year(y: i64, m: i64, d: i64) i64 {
    return days_from_civil(y, m, d) - days_from_civil(y, 1, 1) + 1;
}

/// Signed number of days from the FIRST date to the SECOND — the value `n`
/// for which `add_days(y1, m1, d1, n)` is `y2`-`m2`-`d2`. Positive when the
/// second date is later, 0 when they are the same day, negative when it is
/// earlier.
pub fn date_diff_days(y1: i64, m1: i64, d1: i64, y2: i64, m2: i64, d2: i64) i64 {
    return days_from_civil(y2, m2, d2) - days_from_civil(y1, m1, d1);
}

/// Chronological comparison of two civil dates: -1 when the first is
/// earlier, 0 when they are the same date, 1 when the first is later.
/// Compares the (year, month, day) fields directly, so it is allocation- and
/// division-free and orders out-of-range field values sensibly too.
pub fn date_cmp(y1: i64, m1: i64, d1: i64, y2: i64, m2: i64, d2: i64) i64 {
    if (y1 != y2) {
        return sign(y1 - y2);
    }
    if (m1 != m2) {
        return sign(m1 - m2);
    }
    return sign(d1 - d2);
}

/// ISO-8601 weekday number of `y`-`m`-`d`: Monday 1 … Sunday 7. Same
/// information as `day_of_week`, renumbered for the ISO week rules below.
pub fn iso_weekday(y: i64, m: i64, d: i64) i64 {
    var w: i64 = day_of_week(y, m, d);
    if (w == 0) {
        return 7;
    }
    return w;
}

// The number of ISO weeks in year `y`: 53 when the year starts on a Thursday
// or when a leap year starts on a Wednesday (either way it contains 53
// Thursdays), 52 otherwise.
fn datetime_iso_weeks_in_year(y: i64) i64 {
    var jan1: i64 = day_of_week(y, 1, 1);
    if (jan1 == 4) {
        return 53;
    }
    if (jan1 == 3 and is_leap_year(y)) {
        return 53;
    }
    return 52;
}

// The raw ISO week index of a date within its own calendar year: 0 when the
// date belongs to the last week of the previous year, and one past
// `datetime_iso_weeks_in_year(y)` when it belongs to week 1 of the next.
// The dividend is at least 1 - 7 + 10 = 4, so `/` is exact here.
fn datetime_iso_week_raw(y: i64, m: i64, d: i64) i64 {
    return (day_of_year(y, m, d) - iso_weekday(y, m, d) + 10) / 7;
}

/// The ISO-8601 week number (1..53) containing `y`-`m`-`d`. Weeks run Monday
/// to Sunday and week 1 is the one holding the year's first Thursday, so the
/// first days of January can belong to week 52/53 of the previous
/// week-numbering year and the last days of December to week 1 of the next —
/// use `iso_week_year` for the year that pairs with this number
/// (2021-01-01 is 2020-W53, 2019-12-30 is 2020-W01).
pub fn iso_week_of_year(y: i64, m: i64, d: i64) i64 {
    var w: i64 = datetime_iso_week_raw(y, m, d);
    if (w < 1) {
        return datetime_iso_weeks_in_year(y - 1);
    }
    if (w > datetime_iso_weeks_in_year(y)) {
        return 1;
    }
    return w;
}

/// The ISO-8601 week-numbering year of `y`-`m`-`d` — the year that owns the
/// week `iso_week_of_year` returns. It is `y` itself except for the few days
/// at either end of January/December that fall into a neighbouring year's
/// week (2021-01-01 -> 2020, 2019-12-30 -> 2020).
pub fn iso_week_year(y: i64, m: i64, d: i64) i64 {
    var w: i64 = datetime_iso_week_raw(y, m, d);
    if (w < 1) {
        return y - 1;
    }
    if (w > datetime_iso_weeks_in_year(y)) {
        return y + 1;
    }
    return y;
}

/// The English name of weekday `w` in `day_of_week`'s numbering (0 = Sunday
/// … 6 = Saturday), or `""` when `w` is out of range. A static view — there
/// is nothing to free.
pub fn weekday_name(w: i64) []u8 {
    if (w == 0) {
        return "Sunday";
    }
    if (w == 1) {
        return "Monday";
    }
    if (w == 2) {
        return "Tuesday";
    }
    if (w == 3) {
        return "Wednesday";
    }
    if (w == 4) {
        return "Thursday";
    }
    if (w == 5) {
        return "Friday";
    }
    if (w == 6) {
        return "Saturday";
    }
    return "";
}

/// The English name of month `m` (1 = January … 12 = December), or `""` when
/// `m` is out of range. A static view — there is nothing to free.
pub fn month_name(m: i64) []u8 {
    if (m == 1) {
        return "January";
    }
    if (m == 2) {
        return "February";
    }
    if (m == 3) {
        return "March";
    }
    if (m == 4) {
        return "April";
    }
    if (m == 5) {
        return "May";
    }
    if (m == 6) {
        return "June";
    }
    if (m == 7) {
        return "July";
    }
    if (m == 8) {
        return "August";
    }
    if (m == 9) {
        return "September";
    }
    if (m == 10) {
        return "October";
    }
    if (m == 11) {
        return "November";
    }
    if (m == 12) {
        return "December";
    }
    return "";
}

// Append `v` to `b` as two digits, zero-padded (values 0..9 gain a leading
// '0'). Anything outside 0..99 is appended by `fmt_i64`'s plain rendering,
// so a malformed field stays visible instead of being silently truncated.
fn datetime_pad2(b: *StrBuilder, a: Allocator, v: i64) void {
    if (v >= 0 and v < 10) {
        b.append_byte(a, 48);           // '0'
    }
    b.append_i64(a, v);
}

/// Render the civil date `y`-`m`-`d` as ISO-8601 `YYYY-MM-DD` into a
/// freshly-allocated `[]u8` (free it with `free(a, result)`). The year is
/// zero-padded to four digits and keeps any extra digits ("10000-01-01"); a
/// negative year uses ISO-8601's expanded form — a leading '-' then four
/// padded digits ("-0044-03-15"). Month and day are exactly two digits.
/// Nothing is validated here: the caller's fields are rendered as given
/// (`fmt_iso_date(a, 2024, 13, 40)` is "2024-13-40"), which keeps the
/// formatter total and makes bad data legible. Round-trip note: the output
/// feeds straight back into `parse_iso_date` for years -9999..9999; a year
/// needing five or more digits still renders, but `parse_iso_date` reads
/// exactly four year digits and will reject it.
pub fn fmt_iso_date(a: Allocator, y: i64, m: i64, d: i64) []u8 {
    var b: StrBuilder = StrBuilder.init(a);
    if (y < 0) {
        b.append_byte(a, 45);           // '-'
    }
    var ay: i64 = iabs64(y);
    var digits: i64 = 1;
    var t: i64 = ay;
    while (t >= 10) : (t = t / 10) {
        digits += 1;
    }
    while (digits < 4) : (digits += 1) {
        b.append_byte(a, 48);           // '0' left-pad of the year
    }
    b.append_i64(a, ay);
    b.append_byte(a, 45);               // '-'
    datetime_pad2(&b, a, m);
    b.append_byte(a, 45);               // '-'
    datetime_pad2(&b, a, d);
    var out: []u8 = b.build(a);
    b.deinit(a);
    return out;
}

/// A civil date as a plain (year, month, day) triple — the result type of
/// `civil_from_days`, `add_days`, `add_months`, `add_years` and the payload
/// of `ParsedDate`. `y` is the astronomical year (0 == 1 BC, negatives
/// before that), `m` is 1..12 and `d` is 1..31; the struct itself imposes
/// nothing, so `valid()` is the check. The methods mirror the free functions
/// of this module for a fluent style: `CivilDate.from_days(0).plus_days(59)`.
pub const CivilDate = struct {
    /// The (astronomical, possibly negative or zero) year.
    y: i64,
    /// The month, 1 = January … 12 = December.
    m: i64,
    /// The day of the month, 1-based.
    d: i64,

    /// The civil date `z` days after the epoch 1970-01-01 (negative `z` is
    /// before it) — the inverse of `days_from_civil`, exact for every i64
    /// day count that keeps the year in range.
    ///
    /// Hinnant's algorithm run backwards: shift into the March-based era
    /// scale, recover the era and day-of-era, invert the leap pattern for
    /// the year-of-era, then the regular March-based month lengths for the
    /// month and day, and finally shift January/February back into the
    /// following calendar year.
    fn from_days(z0: i64) Self {
        var z: i64 = z0 + 719468;               // shift epoch to 0000-03-01
        var era: i64 = z / 146097;
        if (z < 0) {
            era = (z - 146096) / 146097;        // floor for negative days
        }
        var doe: i64 = z - era * 146097;                                // [0, 146096]
        var yoe: i64 = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;  // [0, 399]
        var yy: i64 = yoe + era * 400;
        var doy: i64 = doe - (365 * yoe + yoe / 4 - yoe / 100);         // [0, 365]
        var mp: i64 = (5 * doy + 2) / 153;                              // [0, 11]
        var dd: i64 = doy - (153 * mp + 2) / 5 + 1;                     // [1, 31]
        var mm: i64 = mp + 3;
        if (mp >= 10) {
            mm = mp - 9;                        // January / February
        }
        if (mm <= 2) {
            yy += 1;                            // back to the calendar year
        }
        return Self{ .y = yy, .m = mm, .d = dd };
    }

    /// Days since 1970-01-01 for this date (`days_from_civil`).
    fn to_days(self: Self) i64 {
        return days_from_civil(self.y, self.m, self.d);
    }

    /// Is this a real calendar date (`is_valid_date`)?
    fn valid(self: Self) bool {
        return is_valid_date(self.y, self.m, self.d);
    }

    /// The day of the week, 0 = Sunday … 6 = Saturday (`day_of_week`).
    fn weekday(self: Self) i64 {
        return day_of_week(self.y, self.m, self.d);
    }

    /// The 1-based day of the year (`day_of_year`).
    fn yday(self: Self) i64 {
        return day_of_year(self.y, self.m, self.d);
    }

    /// This date shifted by `n` days (negative shifts backwards).
    fn plus_days(self: Self, n: i64) Self {
        return Self.from_days(self.to_days() + n);
    }

    /// Chronological comparison with `other`: -1 earlier, 0 equal, 1 later
    /// (`date_cmp`).
    fn cmp(self: Self, other: Self) i64 {
        return date_cmp(self.y, self.m, self.d, other.y, other.m, other.d);
    }

    /// Is this the same date as `other`? (Structs have no `==`.)
    fn eq(self: Self, other: Self) bool {
        return self.y == other.y and self.m == other.m and self.d == other.d;
    }

    /// This date as freshly-allocated ISO-8601 `YYYY-MM-DD` text (free it
    /// with `free(a, result)`) — see `fmt_iso_date`.
    fn fmt(self: Self, a: Allocator) []u8 {
        return fmt_iso_date(a, self.y, self.m, self.d);
    }
};

/// The civil date `z` days after the epoch 1970-01-01 (negative `z` is
/// before it): `civil_from_days(0)` is 1970-01-01, `civil_from_days(-1)` is
/// 1969-12-31. Exact inverse of `days_from_civil` for every real date.
pub fn civil_from_days(z: i64) CivilDate {
    return CivilDate.from_days(z);
}

/// The date `n` days after `y`-`m`-`d` (negative `n` counts backwards):
/// `add_days(2024, 2, 28, 1)` is 2024-02-29 and `add_days(1970, 1, 1, -1)`
/// is 1969-12-31. Exact for any span — it is a day-count round trip, not a
/// month-by-month walk.
pub fn add_days(y: i64, m: i64, d: i64, n: i64) CivilDate {
    return civil_from_days(days_from_civil(y, m, d) + n);
}

/// The date `n` months after `y`-`m`-`d` (negative `n` counts backwards),
/// with the day CLAMPED to the end of the target month — the usual calendar
/// convention, since "one month after January 31" has no exact meaning:
/// `add_months(2023, 1, 31, 1)` is 2023-02-28, `add_months(2024, 1, 31, 1)`
/// is 2024-02-29 and `add_months(2024, 3, 31, -1)` is 2024-02-29. Clamping
/// makes the operation non-invertible (adding then subtracting a month can
/// move the day), unlike `add_days`.
pub fn add_months(y: i64, m: i64, d: i64, n: i64) CivilDate {
    var total: i64 = y * 12 + (m - 1) + n;      // months since year 0, January
    var ny: i64 = div_floor(total, 12);
    var nm: i64 = mod_floor(total, 12) + 1;
    var last: i64 = days_in_month(ny, nm);
    var nd: i64 = d;
    if (nd > last) {
        nd = last;
    }
    return CivilDate{ .y = ny, .m = nm, .d = nd };
}

/// The date `n` years after `y`-`m`-`d` (negative `n` counts backwards),
/// clamping February 29 to February 28 when the target year is not a leap
/// year: `add_years(2024, 2, 29, 1)` is 2025-02-28 while
/// `add_years(2024, 2, 29, 4)` is 2028-02-29. Exactly `add_months` by
/// `12 * n`.
pub fn add_years(y: i64, m: i64, d: i64, n: i64) CivilDate {
    return add_months(y, m, d, n * 12);
}

/// The result of `parse_iso_date`: a `CivilDate` plus the validity flag that
/// says whether the input really was a well-formed, calendar-valid ISO date.
/// When `ok` is false, `date` is the epoch 1970-01-01 — a defined value, not
/// a meaningful one, so always test `ok` first.
pub const ParsedDate = struct {
    /// True iff the whole input parsed AND named a real calendar date.
    ok: bool,
    /// The parsed date; 1970-01-01 when `ok` is false.
    date: CivilDate,
};

// Are the `n` bytes of `s` starting at `at` all ASCII digits? (`at + n` is
// assumed in range — every caller has already checked the length.)
fn datetime_all_digits(s: []u8, at: usize, n: usize) bool {
    var i: usize = 0;
    while (i < n) : (i += 1) {
        var c: u8 = s[at + i];
        if (c < 48 or c > 57) {
            return false;
        }
    }
    return true;
}

// The unsigned value of the `n` decimal digits of `s` starting at `at`
// (digits already validated by `datetime_all_digits`).
fn datetime_digits(s: []u8, at: usize, n: usize) i64 {
    var v: i64 = 0;
    var i: usize = 0;
    while (i < n) : (i += 1) {
        v = v * 10 + (@as(i64, s[at + i]) - 48);
    }
    return v;
}

/// Parse ISO-8601 `YYYY-MM-DD` (optionally with a leading '-' for a negative
/// year, ISO's expanded form: "-0044-03-15") into a `ParsedDate`. STRICT —
/// the whole string must be exactly the date, with four year digits, two
/// month digits, two day digits and '-' separators; no spaces, no sign other
/// than a leading '-', no trailing text, no shortened fields ("1970-1-1" is
/// rejected). The date must also exist: "2023-02-29" and "1970-13-01" parse
/// syntactically but come back with `ok == false`, as does "-0000-01-01"
/// (ISO-8601 forbids a negative zero year). On any rejection `date` is the
/// epoch 1970-01-01.
pub fn parse_iso_date(s: []u8) ParsedDate {
    var bad: ParsedDate = ParsedDate{
        .ok = false,
        .date = CivilDate{ .y = 1970, .m = 1, .d = 1 },
    };
    var off: usize = 0;
    var neg: bool = false;
    if (s.len > 0 and s[0] == 45) {             // '-' expanded negative year
        neg = true;
        off = 1;
    }
    if (s.len != off + 10) {
        return bad;
    }
    if (s[off + 4] != 45 or s[off + 7] != 45) { // the two separators
        return bad;
    }
    if (!datetime_all_digits(s, off, 4)) {
        return bad;
    }
    if (!datetime_all_digits(s, off + 5, 2)) {
        return bad;
    }
    if (!datetime_all_digits(s, off + 8, 2)) {
        return bad;
    }
    var y: i64 = datetime_digits(s, off, 4);
    if (neg) {
        if (y == 0) {
            return bad;                         // "-0000" is not a year
        }
        y = 0 - y;
    }
    var m: i64 = datetime_digits(s, off + 5, 2);
    var d: i64 = datetime_digits(s, off + 8, 2);
    if (!is_valid_date(y, m, d)) {
        return bad;
    }
    return ParsedDate{
        .ok = true,
        .date = CivilDate{ .y = y, .m = m, .d = d },
    };
}


// --- sha256 — SHA-256 (FIPS 180-4) + HMAC-SHA-256 (RFC 2104/4231) -----------
//
// A byte-oriented SHA-256 over `[]u8`: the streaming `Sha256` hasher, one-shot
// `sha256` / `sha256_hex`, and keyed `hmac_sha256` / `hmac_sha256_verify`.
// Messages are whole bytes only (the bit-oriented variants of FIPS 180-4 are
// not offered), so the padded length always lands on a byte boundary.
//
// All state arithmetic is `u32`, which wraps modulo 2^32 by definition — the
// additions of the compression function and the `(x >> n) | (x << (32 - n))`
// rotations therefore need no explicit masking (a u32 shift-left truncates,
// so the wrapped-out high bits are already gone). Rotation distances are all
// in 1..31, so neither shift is ever by 32 (which would be undefined).
//
// Nothing here is allocation-hungry: the hasher is a value type holding a
// 64-byte block buffer, so `Sha256`, `sha256_into` and `hmac_sha256_into`
// allocate nothing at all. The `[]u8`-returning wrappers (`sha256`,
// `sha256_hex`, `hmac_sha256`, `hmac_sha256_hex`) take an explicit Allocator
// and hand back fresh storage — free it with `free(a, result)`.
//
// Digests are big-endian, per the standard: `h[0]` supplies bytes 0..3, and
// `sha256_hex` is the usual lowercase 64-character spelling.

/// Length of a SHA-256 digest in bytes (32).
pub const SHA256_DIGEST_LEN: usize = 32;

/// SHA-256's block size in bytes (64) — also HMAC's key-block size.
pub const SHA256_BLOCK_LEN: usize = 64;

/// Length of the lowercase hex spelling of a digest, in bytes (64).
pub const SHA256_HEX_LEN: usize = 64;

// The 64 round constants K[0..63] of FIPS 180-4 §4.2.2 (the first 32 bits of
// the fractional parts of the cube roots of the first 64 primes), in decimal.
fn sha256_k_table() [64]u32 {
    return [64]u32{
        1116352408, 1899447441, 3049323471, 3921009573,
        961987163, 1508970993, 2453635748, 2870763221,
        3624381080, 310598401, 607225278, 1426881987,
        1925078388, 2162078206, 2614888103, 3248222580,
        3835390401, 4022224774, 264347078, 604807628,
        770255983, 1249150122, 1555081692, 1996064986,
        2554220882, 2821834349, 2952996808, 3210313671,
        3336571891, 3584528711, 113926993, 338241895,
        666307205, 773529912, 1294757372, 1396182291,
        1695183700, 1986661051, 2177026350, 2456956037,
        2730485921, 2820302411, 3259730800, 3345764771,
        3516065817, 3600352804, 4094571909, 275423344,
        430227734, 506948616, 659060556, 883997877,
        958139571, 1322822218, 1537002063, 1747873779,
        1955562222, 2024104815, 2227730452, 2361852424,
        2428436474, 2756734187, 3204031479, 3329325298,
    };
}

// A zeroed 64-word message schedule (the language has no array-typed consts,
// so zeroed arrays come from a literal).
fn sha256_zero_w() [64]u32 {
    return [64]u32{
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    };
}

// A zeroed 64-byte block (used for the hasher's buffer and HMAC's key block).
fn sha256_zero_block() [64]u8 {
    return [64]u8{
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    };
}

// Rotate `x` right by `n` bits. `n` must be in 1..31: the companion left
// shift is by `32 - n`, and a shift by 32 (or more) is undefined in C.
fn sha256_rotr(x: u32, n: u32) u32 {
    return (x >> n) | (x << (32 - n));
}

// Byte-slice equality that always inspects every byte of `x` (no early exit
// on the first difference) — used to compare MACs, where a timing signal
// would leak how much of a forged tag was correct. Lengths differing is
// reported immediately: the tag length is not a secret.
fn sha256_ct_eq(x: []u8, y: []u8) bool {
    if (x.len != y.len) {
        return false;
    }
    var diff: u8 = 0;
    var i: usize = 0;
    while (i < x.len) : (i += 1) {
        diff = diff | (x[i] ^ y[i]);
    }
    return diff == 0;
}

/// A streaming SHA-256 hasher (FIPS 180-4). Feed the message with any number
/// of `update` calls, then write the 32-byte digest with `finish`:
///
///     var h: Sha256 = Sha256.init();
///     h.update("ab");
///     h.update("c");
///     var out: []u8 = alloc(a, u8, 32);
///     h.finish(out);              // digest of "abc"
///
/// `finish` takes the hasher BY VALUE and pads a private copy, so it neither
/// consumes nor disturbs the state: calling it twice yields the same digest,
/// and more `update`s may follow (the next digest then covers every byte fed
/// so far). A `Sha256` is a plain value — copying the variable snapshots the
/// hash state, which is exactly how a prefix can be hashed once and extended
/// several different ways. Nothing is allocated and there is nothing to free.
pub const Sha256 = struct {
    /// The eight chaining words H[0..7]; serialized big-endian (H[0] first)
    /// they form the digest.
    h: [8]u32,
    /// The partial block: `buf_len` (< 64) bytes of the current block.
    buf: [64]u8,
    buf_len: usize,
    /// Total message bytes fed so far (the padded length is `total * 8` bits,
    /// taken modulo 2^64 as the standard prescribes).
    total: u64,

    /// A fresh hasher over the empty message. Its `finish` is the digest of
    /// "" (e3b0c442...7852b855).
    fn init() Self {
        return Self{
            // The initial hash value of FIPS 180-4 §5.3.3 (the first 32 bits
            // of the fractional parts of the square roots of the first eight
            // primes), in decimal.
            .h = [8]u32{
                1779033703, 3144134277, 1013904242, 2773480762,
                1359893119, 2600822924, 528734635, 1541459225,
            },
            .buf = sha256_zero_block(),
            .buf_len = 0,
            .total = 0,
        };
    }

    /// Discard all fed bytes and return to the `init` state, so the hasher
    /// can be reused for another message.
    fn reset(self: *Self) void {
        self.* = Self.init();
    }

    // Hash the full 64-byte block sitting in `buf` into `h` (FIPS 180-4
    // §6.2.2): big-endian load of W[0..15], the 48-word schedule expansion,
    // then 64 rounds over the working variables a..h.
    fn compress(self: *Self) void {
        var k: [64]u32 = sha256_k_table();
        var w: [64]u32 = sha256_zero_w();
        var t: usize = 0;
        while (t < 16) : (t += 1) {
            w[t] = (@as(u32, self.buf[t * 4]) << 24)
                | (@as(u32, self.buf[t * 4 + 1]) << 16)
                | (@as(u32, self.buf[t * 4 + 2]) << 8)
                | @as(u32, self.buf[t * 4 + 3]);
        }
        var i: usize = 16;
        while (i < 64) : (i += 1) {
            var x: u32 = w[i - 15];
            var y: u32 = w[i - 2];
            // sigma0(x) = ROTR^7 ^ ROTR^18 ^ SHR^3
            var s0: u32 = sha256_rotr(x, 7) ^ sha256_rotr(x, 18) ^ (x >> 3);
            // sigma1(y) = ROTR^17 ^ ROTR^19 ^ SHR^10
            var s1: u32 = sha256_rotr(y, 17) ^ sha256_rotr(y, 19) ^ (y >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        var a: u32 = self.h[0];
        var b: u32 = self.h[1];
        var c: u32 = self.h[2];
        var d: u32 = self.h[3];
        var e: u32 = self.h[4];
        var f: u32 = self.h[5];
        var g: u32 = self.h[6];
        var hv: u32 = self.h[7];
        var r: usize = 0;
        while (r < 64) : (r += 1) {
            // Sigma1(e) = ROTR^6 ^ ROTR^11 ^ ROTR^25; Ch(e,f,g)
            var bs1: u32 = sha256_rotr(e, 6) ^ sha256_rotr(e, 11) ^ sha256_rotr(e, 25);
            var ch: u32 = (e & f) ^ (~e & g);
            var t1: u32 = hv + bs1 + ch + k[r] + w[r];
            // Sigma0(a) = ROTR^2 ^ ROTR^13 ^ ROTR^22; Maj(a,b,c)
            var bs0: u32 = sha256_rotr(a, 2) ^ sha256_rotr(a, 13) ^ sha256_rotr(a, 22);
            var maj: u32 = (a & b) ^ (a & c) ^ (b & c);
            var t2: u32 = bs0 + maj;
            hv = g;
            g = f;
            f = e;
            e = d + t1;
            d = c;
            c = b;
            b = a;
            a = t1 + t2;
        }
        self.h[0] = self.h[0] + a;
        self.h[1] = self.h[1] + b;
        self.h[2] = self.h[2] + c;
        self.h[3] = self.h[3] + d;
        self.h[4] = self.h[4] + e;
        self.h[5] = self.h[5] + f;
        self.h[6] = self.h[6] + g;
        self.h[7] = self.h[7] + hv;
    }

    /// Feed every byte of `data` (an empty slice is a no-op). Any split of a
    /// message across `update` calls yields the same digest as one call with
    /// the whole message.
    fn update(self: *Self, data: []u8) void {
        var i: usize = 0;
        while (i < data.len) : (i += 1) {
            self.buf[self.buf_len] = data[i];
            self.buf_len += 1;
            if (self.buf_len == SHA256_BLOCK_LEN) {
                self.compress();
                self.buf_len = 0;
            }
        }
        self.total += @as(u64, data.len);
    }

    /// Write the 32-byte digest of everything fed so far into `out`, most
    /// significant byte first. `out` should be at least `SHA256_DIGEST_LEN`
    /// bytes; a shorter slice receives the leading `out.len` bytes (a
    /// truncated digest — the RFC 4231 truncation convention) rather than
    /// panicking, and a longer one keeps its tail untouched. The receiver is
    /// taken by value, so the hasher is left exactly as it was.
    fn finish(self: Self, out: []u8) void {
        var s: Self = self;
        var bits: u64 = s.total * 8;        // length in bits, mod 2^64
        // Padding: a single 1 bit (0x80), zeros, then the 64-bit length in
        // the last 8 bytes of the final block. `p` walks the block being
        // padded (`buf_len` is always < 64, so the 0x80 always fits).
        var p: usize = s.buf_len;
        s.buf[p] = 128;
        p += 1;
        if (p > 56) {
            while (p < SHA256_BLOCK_LEN) : (p += 1) {
                s.buf[p] = 0;
            }
            s.compress();
            p = 0;
        }
        while (p < 56) : (p += 1) {
            s.buf[p] = 0;
        }
        var k: usize = 0;
        while (k < 8) : (k += 1) {
            s.buf[56 + k] = @as(u8, (bits >> @as(u64, (7 - k) * 8)) & 255);
        }
        s.compress();
        var n: usize = out.len;
        if (n > SHA256_DIGEST_LEN) {
            n = SHA256_DIGEST_LEN;
        }
        var j: usize = 0;
        while (j < n) : (j += 1) {
            out[j] = @as(u8, (s.h[j / 4] >> @as(u32, (3 - j % 4) * 8)) & 255);
        }
    }

    /// Number of message bytes fed so far.
    fn byte_len(self: Self) u64 {
        return self.total;
    }
};

/// SHA-256 of `msg` written into `out` (see `Sha256.finish` for the
/// `out`-length rules: 32 bytes wanted, shorter truncates, longer keeps its
/// tail). Allocates nothing.
pub fn sha256_into(msg: []u8, out: []u8) void {
    var h: Sha256 = Sha256.init();
    h.update(msg);
    h.finish(out);
}

/// SHA-256 of `msg` as a freshly-allocated 32-byte digest (free it with
/// `free(a, result)`). `sha256(a, "abc")` is the FIPS 180-4 sample digest
/// ba7816bf 8f01cfea 414140de 5dae2223 b00361a3 96177a9c b410ff61 f20015ad.
pub fn sha256(a: Allocator, msg: []u8) []u8 {
    var out: []u8 = alloc(a, u8, SHA256_DIGEST_LEN);
    sha256_into(msg, out);
    return out;
}

/// SHA-256 of `msg` as a freshly-allocated 64-byte lowercase hex string (free
/// it with `free(a, result)`) — the customary way a digest is written down.
pub fn sha256_hex(a: Allocator, msg: []u8) []u8 {
    var d: []u8 = sha256(a, msg);
    var out: []u8 = hex_encode(a, d);
    free(a, d);
    return out;
}

/// HMAC-SHA-256 (RFC 2104) of `msg` under `key`, written into `out` (same
/// `out`-length rules as `Sha256.finish`, so a short `out` gives the
/// truncated MAC of RFC 4231's "HMAC-SHA-256-128"). Keys longer than
/// `SHA256_BLOCK_LEN` are replaced by their own SHA-256 digest and shorter
/// ones are zero-padded on the right, exactly as the RFC specifies — note
/// that a key and its padding therefore denote the same MAC. Allocates
/// nothing.
pub fn hmac_sha256_into(key: []u8, msg: []u8, out: []u8) void {
    // K0: the key reduced to exactly one block.
    var k0: [64]u8 = sha256_zero_block();
    if (key.len > SHA256_BLOCK_LEN) {
        sha256_into(key, k0[0..SHA256_DIGEST_LEN]);     // tail stays zero
    } else {
        var i: usize = 0;
        while (i < key.len) : (i += 1) {
            k0[i] = key[i];
        }
    }
    // Inner hash: H((K0 ^ ipad) || msg), ipad = 0x36 repeated.
    var pad: [64]u8 = sha256_zero_block();
    var j: usize = 0;
    while (j < SHA256_BLOCK_LEN) : (j += 1) {
        pad[j] = k0[j] ^ 54;
    }
    var inner: Sha256 = Sha256.init();
    inner.update(pad[0..SHA256_BLOCK_LEN]);
    inner.update(msg);
    var idig: [64]u8 = sha256_zero_block();             // first 32 bytes used
    inner.finish(idig[0..SHA256_DIGEST_LEN]);
    // Outer hash: H((K0 ^ opad) || inner), opad = 0x5c repeated.
    var m: usize = 0;
    while (m < SHA256_BLOCK_LEN) : (m += 1) {
        pad[m] = k0[m] ^ 92;
    }
    var outer: Sha256 = Sha256.init();
    outer.update(pad[0..SHA256_BLOCK_LEN]);
    outer.update(idig[0..SHA256_DIGEST_LEN]);
    outer.finish(out);
}

/// HMAC-SHA-256 of `msg` under `key` as a freshly-allocated 32-byte MAC (free
/// it with `free(a, result)`). RFC 4231 test case 1 (a 20-byte 0x0b key over
/// "Hi There") is b0344c61...2e32cff7. See `hmac_sha256_into` for the key
/// reduction rules.
pub fn hmac_sha256(a: Allocator, key: []u8, msg: []u8) []u8 {
    var out: []u8 = alloc(a, u8, SHA256_DIGEST_LEN);
    hmac_sha256_into(key, msg, out);
    return out;
}

/// HMAC-SHA-256 of `msg` under `key` as a freshly-allocated 64-byte lowercase
/// hex string (free it with `free(a, result)`).
pub fn hmac_sha256_hex(a: Allocator, key: []u8, msg: []u8) []u8 {
    var d: []u8 = hmac_sha256(a, key, msg);
    var out: []u8 = hex_encode(a, d);
    free(a, d);
    return out;
}

/// Does `tag` match the HMAC-SHA-256 of `msg` under `key`? The comparison
/// runs over every byte of `tag` without an early exit, so a wrong tag takes
/// the same time whatever its first mismatching byte — always verify a MAC
/// with this rather than `str_eq`. A `tag` shorter than 32 bytes is checked
/// against the correspondingly truncated MAC (RFC 4231 allows truncation);
/// an empty or over-long `tag` never matches. Allocates nothing.
pub fn hmac_sha256_verify(key: []u8, msg: []u8, tag: []u8) bool {
    if (tag.len == 0 or tag.len > SHA256_DIGEST_LEN) {
        return false;
    }
    var want: [64]u8 = sha256_zero_block();
    hmac_sha256_into(key, msg, want[0..tag.len]);
    return sha256_ct_eq(want[0..tag.len], tag);
}


// --- utf8 — UTF-8 validation & code point handling over []u8 ----------------
//
// Strict RFC 3629 / Unicode Table 3-7 UTF-8. A sequence is accepted only in
// its SHORTEST form (no overlongs), the surrogate range U+D800..U+DFFF is
// rejected (surrogates are not scalar values) and the code space stops at
// U+10FFFF — so the lead bytes C0, C1 and F5..FF never begin a sequence, and
// `E0`/`ED`/`F0`/`F4` constrain their first continuation byte. Every decode
// is bounds-checked, so no function here reads past the end of its input.
//
// Code points are `u32` and byte positions are `usize`. The decoder reports
// its outcome in a `Utf8Cp` value rather than `?u32` (an optional wraps named
// types only, and a decode must also report how many bytes it consumed). The
// canonical scan is:
//
//     var i: usize = 0;
//     while (i < s.len) {
//         var c: Utf8Cp = utf8_decode_at(s, i);
//         if (!c.ok) { ... }          // c.size is 1: skip the bad byte
//         i += c.size;
//     }
//
// `size` is never 0 while `i < s.len`, so such a loop always terminates.
// The boundary helpers (`utf8_is_boundary`, `utf8_next_boundary`,
// `utf8_prev_boundary`) work purely off the lead/continuation bit pattern, so
// they stay useful — and total — on possibly-invalid bytes.

/// The result of decoding one code point: `cp` is the scalar value, `size`
/// the number of bytes it occupied and `ok` whether the sequence was valid.
/// On a decode error `cp` is 0, `ok` is false and `size` is 1 (resynchronise
/// by skipping one byte); for a start index at or past the end of the string
/// `size` is 0 instead, so a scan can distinguish "bad byte" from "no byte".
pub const Utf8Cp = struct {
    /// The decoded Unicode scalar value; 0 when `ok` is false.
    cp: u32,
    /// Bytes consumed: 1..4 when `ok`, 1 on a decode error, 0 when the start
    /// index was at or past `s.len`.
    size: usize,
    /// True iff a valid, shortest-form, non-surrogate sequence was decoded.
    ok: bool,
};

// The failure result: no value, `n` bytes for the caller to skip.
fn utf8_bad(n: usize) Utf8Cp {
    return Utf8Cp{ .cp = 0, .size = n, .ok = false };
}

// Is `b` a continuation byte (0b10xxxxxx, i.e. 0x80..0xBF)?
fn utf8_is_cont(b: u8) bool {
    return (b & 192) == 128;
}

/// Decode the code point starting at byte index `i` of `s`. Returns a
/// `Utf8Cp`: on success `cp` is the scalar value and `size` its 1..4 byte
/// length; on any violation of strict UTF-8 — a continuation or C0/C1/F5..FF
/// byte in lead position, a truncated sequence, a bad continuation byte, an
/// overlong encoding, a surrogate, or a value above U+10FFFF — `ok` is false
/// and `size` is 1. An `i` at or past `s.len` yields `size == 0`.
pub fn utf8_decode_at(s: []u8, i: usize) Utf8Cp {
    if (i >= s.len) {
        return utf8_bad(0);
    }
    var b0: u8 = s[i];
    if (b0 < 128) {
        return Utf8Cp{ .cp = @as(u32, b0), .size = 1, .ok = true };
    }
    var need: usize = 0;        // continuation bytes still required
    var lo: u8 = 128;           // allowed range of the FIRST continuation
    var hi: u8 = 191;
    var acc: u32 = 0;           // the code point being assembled
    if (b0 >= 194 and b0 <= 223) {
        // C2..DF: two bytes, U+0080..U+07FF (C0/C1 would be overlong).
        need = 1;
        acc = @as(u32, b0 & 31);
    } else if (b0 >= 224 and b0 <= 239) {
        // E0..EF: three bytes, U+0800..U+FFFF.
        need = 2;
        acc = @as(u32, b0 & 15);
        if (b0 == 224) {
            lo = 160;           // E0 A0..BF: below U+0800 would be overlong
        }
        if (b0 == 237) {
            hi = 159;           // ED 80..9F: keeps out U+D800..U+DFFF
        }
    } else if (b0 >= 240 and b0 <= 244) {
        // F0..F4: four bytes, U+10000..U+10FFFF.
        need = 3;
        acc = @as(u32, b0 & 7);
        if (b0 == 240) {
            lo = 144;           // F0 90..BF: below U+10000 would be overlong
        }
        if (b0 == 244) {
            hi = 143;           // F4 80..8F: caps the range at U+10FFFF
        }
    } else {
        return utf8_bad(1);     // 80..C1 and F5..FF never lead a sequence
    }
    if (i + need >= s.len) {
        return utf8_bad(1);     // truncated at the end of the string
    }
    var b1: u8 = s[i + 1];
    if (b1 < lo or b1 > hi) {
        return utf8_bad(1);
    }
    acc = (acc << 6) | @as(u32, b1 & 63);
    var k: usize = 2;
    while (k <= need) : (k += 1) {
        var bk: u8 = s[i + k];
        if (!utf8_is_cont(bk)) {
            return utf8_bad(1);
        }
        acc = (acc << 6) | @as(u32, bk & 63);
    }
    return Utf8Cp{ .cp = acc, .size = need + 1, .ok = true };
}

/// Byte offset of the first invalid sequence in `s`, or -1 when all of `s` is
/// valid UTF-8 (the empty string is valid). The offset is the index of the
/// sequence's FIRST byte, which is what an error message wants to point at.
pub fn utf8_first_invalid(s: []u8) i64 {
    var i: usize = 0;
    while (i < s.len) {
        var c: Utf8Cp = utf8_decode_at(s, i);
        if (!c.ok) {
            return @as(i64, i);
        }
        i += c.size;
    }
    return 0 - 1;
}

/// Is `s` valid strict UTF-8? Equivalent to `utf8_first_invalid(s) < 0`; the
/// empty string is valid, and so is any pure-ASCII string.
pub fn utf8_is_valid(s: []u8) bool {
    return utf8_first_invalid(s) < 0;
}

/// The number of code points in `s`, or -1 when `s` is not valid UTF-8. For
/// valid input the result is at most `s.len` (equal exactly for ASCII).
pub fn utf8_len(s: []u8) i64 {
    var n: i64 = 0;
    var i: usize = 0;
    while (i < s.len) {
        var c: Utf8Cp = utf8_decode_at(s, i);
        if (!c.ok) {
            return 0 - 1;
        }
        i += c.size;
        n += 1;
    }
    return n;
}

/// How many bytes `cp` needs in UTF-8: 1 below U+0080, 2 below U+0800, 3
/// below U+10000, 4 up to U+10FFFF — and 0 for a value that has NO encoding
/// (a surrogate U+D800..U+DFFF, or anything above U+10FFFF).
pub fn utf8_encoded_len(cp: u32) usize {
    if (cp < 128) {
        return 1;
    }
    if (cp < 2048) {
        return 2;
    }
    if (cp < 65536) {
        if (cp >= 55296 and cp <= 57343) {
            return 0;                       // U+D800..U+DFFF: not a scalar
        }
        return 3;
    }
    if (cp <= 1114111) {
        return 4;                           // up to U+10FFFF
    }
    return 0;
}

/// Encode `cp` into the front of `dst` and return the number of bytes
/// written. Writes nothing and returns 0 when `cp` has no encoding
/// (`utf8_encoded_len(cp) == 0`) or when `dst` is too short — so a 4-byte
/// `dst` never fails on an encodable code point. Allocation-free.
pub fn utf8_encode_into(dst: []u8, cp: u32) usize {
    var n: usize = utf8_encoded_len(cp);
    if (n == 0 or n > dst.len) {
        return 0;
    }
    if (n == 1) {
        dst[0] = @as(u8, cp);
        return 1;
    }
    if (n == 2) {
        dst[0] = @as(u8, 192 | (cp >> 6));
        dst[1] = @as(u8, 128 | (cp & 63));
        return 2;
    }
    if (n == 3) {
        dst[0] = @as(u8, 224 | (cp >> 12));
        dst[1] = @as(u8, 128 | ((cp >> 6) & 63));
        dst[2] = @as(u8, 128 | (cp & 63));
        return 3;
    }
    dst[0] = @as(u8, 240 | (cp >> 18));
    dst[1] = @as(u8, 128 | ((cp >> 12) & 63));
    dst[2] = @as(u8, 128 | ((cp >> 6) & 63));
    dst[3] = @as(u8, 128 | (cp & 63));
    return 4;
}

/// Encode `cp` into a freshly-allocated `[]u8` of exactly
/// `utf8_encoded_len(cp)` bytes — free it with `free(a, result)`. A code
/// point with no encoding (surrogate or above U+10FFFF) yields an EMPTY
/// (zero-length, still freeable) slice, the same error convention the base64
/// and hex codecs use.
pub fn utf8_encode(a: Allocator, cp: u32) []u8 {
    var n: usize = utf8_encoded_len(cp);
    var out: []u8 = alloc(a, u8, n);
    // `out` is exactly the encoded length, so the write always fills it and
    // the returned count (discarded here) is always `n` — including the 0 of
    // an unencodable `cp`, which allocates and writes nothing.
    utf8_encode_into(out, cp);
    return out;
}

/// Does byte index `i` sit on a code point boundary of `s`? True for 0 and
/// for `s.len`, false for an index inside a multi-byte sequence (a
/// continuation byte) and for any `i > s.len`. Judged from the byte pattern
/// alone, so it is meaningful on invalid input too.
pub fn utf8_is_boundary(s: []u8, i: usize) bool {
    if (i > s.len) {
        return false;
    }
    if (i == s.len) {
        return true;
    }
    return !utf8_is_cont(s[i]);
}

/// The first code point boundary STRICTLY after `i`: skips one byte, then
/// any continuation bytes. `s.len` when there is no later boundary (and for
/// any `i >= s.len`), so repeated calls always terminate at `s.len`.
pub fn utf8_next_boundary(s: []u8, i: usize) usize {
    if (i >= s.len) {
        return s.len;
    }
    var j: usize = i + 1;
    while (j < s.len) {
        if (!utf8_is_cont(s[j])) {
            return j;
        }
        j += 1;
    }
    return s.len;
}

/// The last code point boundary STRICTLY before `i` (an `i` past `s.len` is
/// treated as `s.len`): steps back one byte, then over any continuation
/// bytes. 0 when there is no earlier boundary, so repeated calls always
/// terminate at 0.
pub fn utf8_prev_boundary(s: []u8, i: usize) usize {
    var j: usize = i;
    if (j > s.len) {
        j = s.len;
    }
    if (j == 0) {
        return 0;
    }
    j -= 1;
    while (j > 0) {
        if (!utf8_is_cont(s[j])) {
            return j;
        }
        j -= 1;
    }
    return 0;
}

/// Byte offset at which code point number `n` (0-based) starts. `n` equal to
/// the code point count yields `s.len` (the one-past-the-end offset), and -1
/// means `n` is beyond that or `s` is invalid before reaching it. O(n).
pub fn utf8_cp_offset(s: []u8, n: usize) i64 {
    var i: usize = 0;
    var k: usize = 0;
    while (k < n) : (k += 1) {
        if (i >= s.len) {
            return 0 - 1;               // fewer than n code points
        }
        var c: Utf8Cp = utf8_decode_at(s, i);
        if (!c.ok) {
            return 0 - 1;
        }
        i += c.size;
    }
    return @as(i64, i);
}

/// The substring of `s` holding code points `start_cp` (inclusive) through
/// `end_cp` (exclusive), copied into a freshly-allocated `[]u8` — free it
/// with `free(a, result)`. Both indexes are CLAMPED to the code point count,
/// so an over-long range simply reaches the end of the string; an empty or
/// reversed range (`start_cp >= end_cp` after clamping) and an INVALID `s`
/// both yield an empty (zero-length, still freeable) slice. The result is
/// always whole code points, never a split sequence.
pub fn utf8_sub_cp(a: Allocator, s: []u8, start_cp: usize, end_cp: usize) []u8 {
    var total: i64 = utf8_len(s);
    if (total < 0) {
        return alloc(a, u8, 0);         // not valid UTF-8: nothing to cut
    }
    var count: usize = @as(usize, total);
    var st: usize = start_cp;
    var en: usize = end_cp;
    if (st > count) {
        st = count;
    }
    if (en > count) {
        en = count;
    }
    if (st >= en) {
        return alloc(a, u8, 0);
    }
    // Both offsets are >= 0 here: st and en are within the code point count
    // of an already-validated string.
    var lo: usize = @as(usize, utf8_cp_offset(s, st));
    var hi: usize = @as(usize, utf8_cp_offset(s, en));
    var out: []u8 = alloc(a, u8, hi - lo);
    var i: usize = 0;
    while (i < out.len) : (i += 1) {
        out[i] = s[lo + i];
    }
    return out;
}


// --- csv — RFC 4180 CSV parsing & emission over []u8 -------------------------
//
// A record-at-a-time reader (`CsvReader`), a one-record parser
// (`csv_parse_line`) and the two emitters (`csv_emit_field` / `csv_emit_row`),
// all over raw bytes. Fields are DECODED on the way in (the surrounding quotes
// are removed and a doubled `""` collapses to one `"`) and RE-ENCODED on the
// way out (quoted only when the field holds a comma, a quote, CR or LF), so
// `csv_emit_row(a, csv_parse_line(a, line))` reproduces every well-formed
// `line` — modulo unnecessary quoting in the input, which is dropped.
//
// A parsed record is a `CsvRow`: the decoded bytes of all its fields packed
// into one owned buffer plus one `(off, len)` `SpanPair` per field. The same
// type is what the emitters consume, so a row can equally be BUILT with
// `CsvRow.init` + `push` and then written out.
//
// Supported (the RFC 4180 grammar):
//   - comma-separated fields; a record always has separator-count + 1 fields,
//     so the empty line is one empty field;
//   - quoted fields carrying commas, CR, LF and doubled quotes (`""` -> `"`);
//   - records terminated by CRLF, by a bare LF or by a bare CR, plus a final
//     record with no terminator at all.
//
// Deliberately NOT supported (never silently — the behaviour below is what
// you get, and it is tested):
//   - any delimiter but `,` and any quote but `"` (no TSV, no semicolons);
//   - backslash escapes: `\` is an ordinary data byte, so `"a\"` is the two
//     bytes `a\`, not `a"`;
//   - header rows, per-column types, and column-count checking — a row is a
//     list of byte fields and ragged records are all accepted;
//   - comment lines, blank-line skipping (a blank line IS a record holding
//     one empty field) and whitespace trimming (spaces are data: ` a , b `
//     has the fields ` a ` and ` b `);
//   - character encodings: everything is bytes. No BOM is stripped, no UTF-8
//     validation happens, and multibyte sequences simply flow through;
//   - streaming: the reader works over one in-memory `[]u8` (read the file
//     with `@readFile` first), and there is no error channel — malformed
//     quoting is accepted under the three leniency rules documented on
//     `CsvReader`.
//
// Byte values appear as literals throughout (the language has no character
// literals): 44 `,`, 34 `"`, 13 CR, 10 LF.

/// One decoded CSV record: every field's bytes concatenated into one owned
/// buffer (`data`, `dlen` live bytes) plus one `SpanPair` per field
/// (`spans`, `count` live). Field text is therefore always a zero-copy
/// subslice of the row itself — `get(i)` — and never a view into the CSV
/// source, so a row outlives the text it was parsed from.
///
/// Both a parse result (`csv_parse_line`, `CsvReader`) and a builder:
/// `CsvRow.init(a)` then `push(a, field)` per field, then `csv_emit_row`.
/// Release it with `deinit(a)`, and pass the SAME allocator to every call.
pub const CsvRow = struct {
    /// Decoded field bytes, all fields back to back; `data.len` is capacity.
    data: []u8,
    /// Live byte count in `data`.
    dlen: usize,
    /// One `(off, len)` span into `data` per field; `spans.len` is capacity.
    spans: []SpanPair,
    /// Number of fields held.
    count: usize,

    /// An empty row — no fields, small initial capacity. Free it with
    /// `deinit(a)`.
    fn init(a: Allocator) Self {
        return Self{
            .data = alloc(a, u8, 16),
            .dlen = 0,
            .spans = alloc(a, SpanPair, 4),
            .count = 0,
        };
    }

    // Grow `data` (doubling) until `extra` further bytes fit.
    fn reserve_data(self: *Self, a: Allocator, extra: usize) void {
        if (self.dlen + extra <= self.data.len) {
            return;
        }
        var cap: usize = self.data.len * 2;
        while (cap < self.dlen + extra) {
            cap = cap * 2;
        }
        var grown: []u8 = alloc(a, u8, cap);
        var i: usize = 0;
        while (i < self.dlen) : (i += 1) {
            grown[i] = self.data[i];
        }
        free(a, self.data);
        self.data = grown;
    }

    // Append one decoded byte to the field currently under construction.
    fn push_byte(self: *Self, a: Allocator, b: u8) void {
        self.reserve_data(a, 1);
        self.data[self.dlen] = b;
        self.dlen += 1;
    }

    // Close the field that began at byte offset `off`, recording its span
    // (growing the span array by doubling when it is full).
    fn end_field(self: *Self, a: Allocator, off: usize) void {
        if (self.count == self.spans.len) {
            var grown: []SpanPair = alloc(a, SpanPair, self.spans.len * 2);
            var i: usize = 0;
            while (i < self.count) : (i += 1) {
                grown[i] = self.spans[i];
            }
            free(a, self.spans);
            self.spans = grown;
        }
        self.spans[self.count] = SpanPair{ .off = off, .len = self.dlen - off };
        self.count += 1;
    }

    /// Append `f` as one more field. Its bytes are COPIED into the row, so
    /// `f` may be freed or overwritten afterwards. `f` is taken as decoded
    /// data: quoting happens only at emission time.
    fn push(self: *Self, a: Allocator, f: []u8) void {
        var off: usize = self.dlen;
        self.reserve_data(a, f.len);
        var i: usize = 0;
        while (i < f.len) : (i += 1) {
            self.data[off + i] = f[i];
        }
        self.dlen += f.len;
        self.end_field(a, off);
    }

    /// Number of fields in the record.
    fn len(self: Self) usize {
        return self.count;
    }

    /// The `(off, len)` span of field `i` into `data`, or `(0, 0)` when `i`
    /// is out of range (which is also a legitimate empty field — use `len()`
    /// to tell them apart).
    fn span(self: Self, i: usize) SpanPair {
        if (i >= self.count) {
            return SpanPair{ .off = 0, .len = 0 };
        }
        return self.spans[i];
    }

    /// Field `i`, decoded, as a zero-copy view into the row's own buffer —
    /// the empty string when `i` is out of range. The view is invalidated by
    /// the next `push`, `clear`, `deinit`, or reader `next` on this row.
    fn get(self: Self, i: usize) []u8 {
        if (i >= self.count) {
            return "";
        }
        var p: SpanPair = self.spans[i];
        return self.data[p.off..p.off + p.len];
    }

    /// Drop every field, keeping the buffers for reuse (what the reader does
    /// between records). Capacity is unchanged; earlier `get` views die.
    fn clear(self: *Self) void {
        self.dlen = 0;
        self.count = 0;
    }

    /// Release both buffers. The row must not be used afterwards.
    fn deinit(self: Self, a: Allocator) void {
        free(a, self.data);
        free(a, self.spans);
    }

    // Parse exactly ONE record out of `src` starting at byte `from`,
    // appending its fields to `self`, and return the index just past the
    // record (past its terminator, if it had one). The three leniency rules
    // documented on `CsvReader` live here.
    fn scan_from(self: *Self, a: Allocator, src: []u8, from: usize) usize {
        var p: usize = from;
        while (true) {
            var start: usize = self.dlen;
            if (p < src.len and src[p] == 34) {
                // Quoted field: `""` is one literal quote, everything else up
                // to the closing quote (commas, CR, LF included) is data.
                p += 1;
                var closed: bool = false;
                while (p < src.len and !closed) {
                    var c: u8 = src[p];
                    if (c == 34) {
                        if (p + 1 < src.len and src[p + 1] == 34) {
                            self.push_byte(a, 34);
                            p += 2;
                        } else {
                            p += 1;
                            closed = true;
                        }
                    } else {
                        self.push_byte(a, c);
                        p += 1;
                    }
                }
            }
            // Unquoted field, or the tail after a closing quote: raw bytes up
            // to the next delimiter or record terminator.
            while (p < src.len and src[p] != 44 and src[p] != 13 and src[p] != 10) {
                self.push_byte(a, src[p]);
                p += 1;
            }
            self.end_field(a, start);
            if (p >= src.len) {
                return p;                      // last record, no terminator
            }
            if (src[p] == 44) {
                p += 1;                        // another field follows
            } else {
                if (src[p] == 13) {
                    p += 1;
                    if (p < src.len and src[p] == 10) {
                        p += 1;                // CRLF counts as one terminator
                    }
                } else {
                    p += 1;                    // bare LF
                }
                return p;
            }
        }
        return p;                              // unreachable: the loop returns
    }
};

/// A record-at-a-time reader over an in-memory CSV text. Protocol (the
/// language has no closures, so iteration is call-based):
///
///     var r: CsvReader = CsvReader.init(a, src);
///     while (r.next(a)) {
///         var k: usize = 0;
///         while (k < r.field_count()) : (k += 1) {
///             var f: []u8 = r.field(k);      // decoded, zero-copy
///         }
///     }
///     r.deinit(a);
///
/// `next` decodes the following record into the reader's single reusable
/// `CsvRow` and returns `true` while one was produced; the fields of the
/// previous record die at that point. `src` is borrowed only during
/// iteration (fields are copied into the row), and the whole reader costs
/// one row's worth of heap.
///
/// Records end at CRLF, at a bare LF or at a bare CR; the final record may
/// end at the input's end instead. A terminator at the very end of the input
/// does NOT produce a further empty record, but a blank line in the middle
/// does produce a record of one empty field. An EMPTY input yields no
/// records at all (`next` is false immediately) — unlike `csv_parse_line`,
/// which is asked for exactly one record and answers with one empty field.
///
/// Malformed quoting never fails — the reader is lenient in exactly three
/// documented ways:
///   - an unterminated quoted field runs to the end of the input
///     (`"abc` yields the single field `abc`);
///   - bytes between a closing quote and the next delimiter/terminator are
///     appended to the same field (`"ab"cd` yields `abcd`);
///   - a quote inside an unquoted field is an ordinary data byte
///     (`a"b` yields `a"b`).
pub const CsvReader = struct {
    /// The borrowed CSV text.
    src: []u8,
    /// Byte offset of the next record.
    pos: usize,
    /// The reusable row holding the current record's decoded fields.
    row: CsvRow,
    /// How many records `next` has produced so far.
    rec: usize,

    /// A reader positioned at the first record of `src`. Release it with
    /// `deinit(a)`; pass the same allocator to `next`.
    fn init(a: Allocator, src: []u8) Self {
        return Self{ .src = src, .pos = 0, .row = CsvRow.init(a), .rec = 0 };
    }

    /// Decode the next record into the reader; `true` while one was produced.
    fn next(self: *Self, a: Allocator) bool {
        if (self.pos >= self.src.len) {
            return false;
        }
        self.row.clear();
        self.pos = self.row.scan_from(a, self.src, self.pos);
        self.rec += 1;
        return true;
    }

    /// Number of fields in the current record (0 before the first `next`).
    fn field_count(self: Self) usize {
        return self.row.len();
    }

    /// Field `i` of the current record — a decoded, zero-copy view that is
    /// valid until the next `next`. Out-of-range `i` gives the empty string.
    fn field(self: Self, i: usize) []u8 {
        return self.row.get(i);
    }

    /// How many records have been produced so far (1 during the first).
    fn record_count(self: Self) usize {
        return self.rec;
    }

    /// The current record itself, for handing to `csv_emit_row` or for
    /// span-level access. A copy of the row header sharing the reader's
    /// buffers — do NOT `deinit` it, and do not use it after the next
    /// `next`.
    fn current(self: Self) CsvRow {
        return self.row;
    }

    /// Release the reader's row buffers (`src` is borrowed and is not freed).
    fn deinit(self: Self, a: Allocator) void {
        self.row.deinit(a);
    }
};

/// Parse `line` as exactly ONE CSV record and return its decoded fields as a
/// fresh `CsvRow` (`row.len()` fields, `row.get(i)` / `row.span(i)` each) —
/// release it with `row.deinit(a)`.
///
/// The record ends at the first UNQUOTED CRLF/LF/CR, or at the end of the
/// input; anything after that terminator is ignored, so this is a
/// single-record entry point — use `CsvReader` for a multi-record text. Every
/// leniency rule of `CsvReader` applies. `csv_parse_line(a, "")` yields one
/// empty field, matching the "separator count + 1" rule.
pub fn csv_parse_line(a: Allocator, line: []u8) CsvRow {
    var row: CsvRow = CsvRow.init(a);
    row.scan_from(a, line, 0);                 // end offset not needed here
    return row;
}

/// Does `s` have to be quoted to survive a CSV round trip? True exactly when
/// it holds a comma (44), a double quote (34), a CR (13) or an LF (10).
/// Leading/trailing spaces do NOT force quoting (RFC 4180 keeps them as
/// data, and this parser preserves them).
pub fn csv_needs_quote(s: []u8) bool {
    for (s) |b| {
        if (b == 44 or b == 34 or b == 13 or b == 10) {
            return true;
        }
    }
    return false;
}

/// Encode `s` as one CSV field in a freshly-allocated `[]u8` (free it with
/// `free(a, result)`). Minimal quoting: when `csv_needs_quote(s)` is false
/// the result is a plain copy of `s`; otherwise it is `s` wrapped in double
/// quotes with every interior quote doubled — `a"b` becomes `"a""b"`. The
/// empty field encodes as the empty string (not `""`).
pub fn csv_emit_field(a: Allocator, s: []u8) []u8 {
    if (!csv_needs_quote(s)) {
        var plain: []u8 = alloc(a, u8, s.len);
        var k: usize = 0;
        while (k < s.len) : (k += 1) {
            plain[k] = s[k];
        }
        return plain;
    }
    // Exact size: the two wrapping quotes plus one extra byte per doubling.
    var out: []u8 = alloc(a, u8, s.len + 2 + str_count(s, 34));
    out[0] = 34;
    var i: usize = 1;
    var j: usize = 0;
    while (j < s.len) : (j += 1) {
        var c: u8 = s[j];
        out[i] = c;
        i += 1;
        if (c == 34) {
            out[i] = 34;
            i += 1;
        }
    }
    out[i] = 34;
    return out;
}

/// Encode every field of `row` as one CSV record — `csv_emit_field` of each,
/// joined with commas — into a freshly-allocated `[]u8` (free it with
/// `free(a, result)`). NO line terminator is appended: the caller chooses
/// CRLF or LF between records. A row with no fields emits the empty string;
/// a row of one empty field emits the empty string too (they are the same
/// CSV line, which is why a blank line parses back as one empty field).
pub fn csv_emit_row(a: Allocator, row: CsvRow) []u8 {
    var b: StrBuilder = StrBuilder.init(a);
    var i: usize = 0;
    while (i < row.len()) : (i += 1) {
        if (i > 0) {
            b.append_byte(a, 44);
        }
        var f: []u8 = csv_emit_field(a, row.get(i));
        b.append(a, f);
        free(a, f);
    }
    var out: []u8 = b.build(a);
    b.deinit(a);
    return out;
}

/// Decode ONE already-split raw CSV field into a freshly-allocated `[]u8`
/// (free it with `free(a, result)`) — the exact inverse of
/// `csv_emit_field`, so `csv_unescape_field(a, csv_emit_field(a, s))` equals
/// `s` for every `s`. A field that does not start with `"` is copied
/// verbatim; a quoted one loses its wrapping quotes and collapses each `""`
/// to one `"`, with the same leniency as the reader (an unterminated quote
/// runs to the end, bytes after the closing quote are appended).
pub fn csv_unescape_field(a: Allocator, raw: []u8) []u8 {
    var b: StrBuilder = StrBuilder.init(a);
    if (raw.len < 2 or raw[0] != 34) {
        b.append(a, raw);
    } else {
        var i: usize = 1;
        var closed: bool = false;
        while (i < raw.len and !closed) {
            var c: u8 = raw[i];
            if (c == 34) {
                if (i + 1 < raw.len and raw[i + 1] == 34) {
                    b.append_byte(a, 34);
                    i += 2;
                } else {
                    i += 1;
                    closed = true;
                }
            } else {
                b.append_byte(a, c);
                i += 1;
            }
        }
        while (i < raw.len) : (i += 1) {
            b.append_byte(a, raw[i]);          // tail after the closing quote
        }
    }
    var out: []u8 = b.build(a);
    b.deinit(a);
    return out;
}


// --- stats — descriptive statistics over []i64 and []f64 ---------------------
//
// Centre (`mean_i64`, `mean_f64`, `median_i64`, `mode_i64`), spread
// (`variance_f64`/`stddev_f64` and their population twins, `min_max_f64`,
// `percentile_f64`) and association (`covariance_f64`, `pearson_f64`), plus
// the two summation kernels everything else is built on (`sum_f64` naive,
// `sum_f64_kahan` compensated) and the `sqrt_f64` the language has no
// builtin for.
//
// Conventions across the whole module:
//
//   - SAMPLE statistics by default: `variance_f64`, `stddev_f64`,
//     `covariance_f64` divide by n-1 (Bessel's correction — the unbiased
//     estimator for a sample drawn from a larger population). Divide-by-n
//     population versions are the separate `variance_pop_f64` /
//     `stddev_pop_f64`.
//   - EMPTY / too-short inputs never panic and never divide by zero: they
//     return 0.0 (`mode_i64`, which returns `?i64`, returns null instead).
//     n < 2 is "too short" for every n-1 statistic.
//   - Functions that need sorted data (`median_i64`, `percentile_f64`,
//     `mode_i64`) COPY their input onto the passed Allocator and sort the
//     copy, so the caller's slice is never reordered; the copy is freed
//     before returning. They are the only allocating functions here — every
//     other one is a straight-line scan over the input.
//   - Accumulation uses Kahan-Babuska compensated summation everywhere
//     except in `sum_f64`, which is deliberately the naive left-to-right
//     loop so the two can be compared.

// Compensated (Kahan-Babuska) sum of `xs`: `c` carries the low-order part
// lost by the previous addition and is folded back into the next term, so
// the running error stays bounded instead of growing with n. Shared by
// `sum_f64_kahan`, `mean_f64` and the two-pass moment routines.
fn stats_kahan_sum(xs: []f64) f64 {
    var s: f64 = 0.0;
    var c: f64 = 0.0;
    for (xs) |x| {
        var y: f64 = x - c;
        var t: f64 = s + y;
        c = (t - s) - y;        // the part of y that did not fit into t
        s = t;
    }
    return s;
}

// Compensated sum of (x - m)^2 over `xs` — the second-pass kernel of the
// two-pass variance. `m` is the already-computed mean, so the deviations
// are small and no catastrophic cancellation happens here.
fn stats_dev2_sum(xs: []f64, m: f64) f64 {
    var s: f64 = 0.0;
    var c: f64 = 0.0;
    for (xs) |x| {
        var d: f64 = x - m;
        var y: f64 = d * d - c;
        var t: f64 = s + y;
        c = (t - s) - y;
        s = t;
    }
    return s;
}

// Compensated sum of (x - mx) * (y - my) over the first `n` elements of both
// slices — the second pass of the two-pass covariance.
fn stats_codev_sum(xs: []f64, ys: []f64, n: usize, mx: f64, my: f64) f64 {
    var s: f64 = 0.0;
    var c: f64 = 0.0;
    var i: usize = 0;
    while (i < n) : (i += 1) {
        var y: f64 = (xs[i] - mx) * (ys[i] - my) - c;
        var t: f64 = s + y;
        c = (t - s) - y;
        s = t;
    }
    return s;
}

// The usable pair length of two samples: the shorter of the two.
fn stats_pair_len(xs: []f64, ys: []f64) usize {
    if (ys.len < xs.len) {
        return ys.len;
    }
    return xs.len;
}

/// Square root of `x` (the language has no `@sqrt` builtin, so `stddev_f64`
/// and `pearson_f64` need this one). `x` is first reduced by exact
/// multiplication/division by 4 into `[1, 4)` — powers of two never lose a
/// bit — then Newton-Raphson (`g = (g + m/g) / 2`) runs on the reduced
/// value and the result is scaled back by the recorded power of two. From
/// the AM-GM start `(m + 1) / 2` the iterates are non-increasing and stay at
/// or above the true root, so the loop stops as soon as a step fails to make
/// progress; the answer is within an ulp of the exact root and is EXACT
/// whenever the root is (`sqrt_f64(100.0) == 10.0`, `sqrt_f64(2.25) == 1.5`).
/// Guards: NaN returns NaN, `+inf` returns `+inf`, and every `x <= 0`
/// (including -0.0 and all negatives — there is no imaginary result and no
/// error union over f64) returns 0.0.
pub fn sqrt_f64(x: f64) f64 {
    if (x != x) {
        return x;                       // NaN propagates
    }
    if (x <= 0.0) {
        return 0.0;                     // negatives, +0.0 and -0.0
    }
    if (x / 2.0 == x) {
        return x;                       // +inf (finite x always halves)
    }
    var m: f64 = x;
    var s: f64 = 1.0;                   // sqrt(x) == sqrt(m) * s
    while (m >= 4.0) {
        m = m / 4.0;
        s = s * 2.0;
    }
    while (m < 1.0) {
        m = m * 4.0;
        s = s / 2.0;
    }
    var g: f64 = (m + 1.0) / 2.0;       // >= sqrt(m) by AM-GM
    var i: i64 = 0;
    while (i < 40) : (i += 1) {
        var ng: f64 = (g + m / g) / 2.0;
        if (ng >= g) {
            break;                      // converged (or would oscillate)
        }
        g = ng;
    }
    return g * s;                       // exact: s is a power of two
}

/// Naive left-to-right sum of `xs` (empty -> 0.0). Fast and obvious, but the
/// rounding error grows with n and small terms vanish entirely once the
/// running total dwarfs them — see `sum_f64_kahan` for the compensated
/// alternative.
pub fn sum_f64(xs: []f64) f64 {
    var s: f64 = 0.0;
    for (xs) |x| {
        s = s + x;
    }
    return s;
}

/// Compensated (Kahan-Babuska) sum of `xs` (empty -> 0.0): each addition's
/// lost low bits are carried in a running compensation term and folded into
/// the next one, so the error does not accumulate with n. Adding eight 1.0s
/// to 20000000000000000.0 gives 20000000000000000.0 with `sum_f64` (every
/// 1.0 falls off the bottom of the mantissa) but 20000000000000008.0 here.
pub fn sum_f64_kahan(xs: []f64) f64 {
    return stats_kahan_sum(xs);
}

/// Arithmetic mean of `xs` (empty -> 0.0), summed with compensation, so the
/// result is the correctly rounded mean for any input a compensated sum
/// resolves exactly.
pub fn mean_f64(xs: []f64) f64 {
    if (xs.len == 0) {
        return 0.0;
    }
    return stats_kahan_sum(xs) / @as(f64, xs.len);
}

/// Arithmetic mean of `xs` as an f64 (empty -> 0.0). The elements are added
/// in i64 (exactly), then converted once — so the only rounding is the final
/// division, and integers beyond 2^53 round when converted. Caveat: the
/// total must fit in i64; overflow is not checked (same rule as `sum64`).
pub fn mean_i64(xs: []i64) f64 {
    if (xs.len == 0) {
        return 0.0;
    }
    var acc: i64 = 0;
    for (xs) |x| {
        acc += x;
    }
    return @as(f64, acc) / @as(f64, xs.len);
}

/// Median of `xs` as an f64 (empty -> 0.0): the middle element for an odd
/// count, the average of the two middle elements for an even one (so
/// `median_i64` of `{1, 2}` is 1.5). `xs` is COPIED onto `a` and the copy is
/// sorted, so the caller's slice keeps its original order; the copy is freed
/// before returning. Caveat: elements beyond 2^53 lose their low bits in the
/// conversion to f64.
pub fn median_i64(a: Allocator, xs: []i64) f64 {
    if (xs.len == 0) {
        return 0.0;
    }
    var tmp: []i64 = alloc(a, i64, xs.len);
    copy_into(i64, tmp, xs);
    sort(i64, tmp);
    var n: usize = tmp.len;
    var m: f64 = 0.0;
    if (n % 2 == 1) {
        m = @as(f64, tmp[n / 2]);
    } else {
        var lo: f64 = @as(f64, tmp[n / 2 - 1]);
        var hi: f64 = @as(f64, tmp[n / 2]);
        m = (lo + hi) / 2.0;
    }
    free(a, tmp);
    return m;
}

/// The most frequently occurring value of `xs`, or null when `xs` is empty.
/// Ties go to the SMALLEST tied value (`mode_i64` of `{2, 2, 1, 1}` is 1).
/// `xs` is COPIED onto `a` and the copy is sorted so equal values form runs;
/// the caller's slice is left untouched and the copy is freed before
/// returning. O(n log n) time, O(n) space.
pub fn mode_i64(a: Allocator, xs: []i64) ?i64 {
    if (xs.len == 0) {
        return null;
    }
    var tmp: []i64 = alloc(a, i64, xs.len);
    copy_into(i64, tmp, xs);
    sort(i64, tmp);
    var best: i64 = tmp[0];
    var best_n: usize = 1;
    var cur: i64 = tmp[0];
    var cur_n: usize = 1;
    var i: usize = 1;
    while (i < tmp.len) : (i += 1) {
        if (tmp[i] == cur) {
            cur_n += 1;
        } else {
            cur = tmp[i];
            cur_n = 1;
        }
        if (cur_n > best_n) {           // strict: the first (smallest) run wins ties
            best_n = cur_n;
            best = cur;
        }
    }
    free(a, tmp);
    return best;
}

/// SAMPLE variance of `xs` — the sum of squared deviations divided by
/// n-1 (Bessel's correction), the unbiased estimate of the variance of the
/// population `xs` was drawn from. Fewer than two elements -> 0.0 (there is
/// no sample variance of a single observation). Two-pass: the mean first,
/// then a compensated sum of squared deviations, which avoids the
/// cancellation that ruins the textbook `E[x^2] - E[x]^2` form. Use
/// `variance_pop_f64` when `xs` IS the whole population.
pub fn variance_f64(xs: []f64) f64 {
    if (xs.len < 2) {
        return 0.0;
    }
    var m: f64 = mean_f64(xs);
    return stats_dev2_sum(xs, m) / @as(f64, xs.len - 1);
}

/// SAMPLE standard deviation of `xs`: the square root of `variance_f64`
/// (n-1 denominator). Fewer than two elements -> 0.0.
pub fn stddev_f64(xs: []f64) f64 {
    return sqrt_f64(variance_f64(xs));
}

/// POPULATION variance of `xs` — squared deviations divided by n, for when
/// `xs` is the entire population rather than a sample of one. Empty -> 0.0;
/// a single element -> 0.0 (its only deviation is zero). This is
/// `variance_f64` scaled by (n-1)/n.
pub fn variance_pop_f64(xs: []f64) f64 {
    if (xs.len == 0) {
        return 0.0;
    }
    var m: f64 = mean_f64(xs);
    return stats_dev2_sum(xs, m) / @as(f64, xs.len);
}

/// POPULATION standard deviation of `xs`: the square root of
/// `variance_pop_f64` (n denominator). Empty or single element -> 0.0.
pub fn stddev_pop_f64(xs: []f64) f64 {
    return sqrt_f64(variance_pop_f64(xs));
}

/// The smallest and largest element of a sample, as returned by
/// `min_max_f64` — one pass instead of two, and the pair travels together.
pub const MinMaxF64 = struct {
    /// The smallest element (0.0 for an empty sample).
    min: f64,
    /// The largest element (0.0 for an empty sample).
    max: f64,

    /// `max - min`: the spread of the sample. Zero for a constant sample
    /// and for the empty one.
    fn range(self: Self) f64 {
        return self.max - self.min;
    }

    /// The midpoint `(min + max) / 2` — the centre of the range, which is
    /// not in general the mean or the median.
    fn midpoint(self: Self) f64 {
        return (self.min + self.max) / 2.0;
    }
};

/// The smallest and largest element of `xs` in ONE pass, as a `MinMaxF64`.
/// An empty `xs` yields `{ .min = 0.0, .max = 0.0 }` (there are no
/// infinities to name in the language, and the pair stays usable). NaN
/// elements are never smaller or larger than the running extremes, so they
/// are skipped unless `xs[0]` is one.
pub fn min_max_f64(xs: []f64) MinMaxF64 {
    if (xs.len == 0) {
        return MinMaxF64{ .min = 0.0, .max = 0.0 };
    }
    var lo: f64 = xs[0];
    var hi: f64 = xs[0];
    for (xs) |x| {
        if (x < lo) {
            lo = x;
        }
        if (x > hi) {
            hi = x;
        }
    }
    return MinMaxF64{ .min = lo, .max = hi };
}

/// The `p`-th percentile of `xs` (`p` in 0..100, clamped) by LINEAR
/// INTERPOLATION between the two neighbouring order statistics — the
/// "inclusive" / C=1 method, the default of NumPy's `percentile` and of
/// spreadsheet `PERCENTILE.INC`:
///
///     rank = p / 100 * (n - 1);  lo = floor(rank);
///     result = v[lo] + (rank - lo) * (v[lo + 1] - v[lo])
///
/// so `p == 0` is the minimum, `p == 100` the maximum, and for
/// `{1, 2, 3, 4}` the quartiles are 1.75, 2.5 and 3.25. `p == 50` therefore
/// agrees with the usual median definition. Empty `xs` -> 0.0. `xs` is
/// COPIED onto `a` and the copy sorted (the caller's slice is not
/// reordered); the copy is freed before returning.
pub fn percentile_f64(a: Allocator, xs: []f64, p: f64) f64 {
    if (xs.len == 0) {
        return 0.0;
    }
    var q: f64 = p;
    if (q < 0.0) {
        q = 0.0;
    }
    if (q > 100.0) {
        q = 100.0;
    }
    var tmp: []f64 = alloc(a, f64, xs.len);
    copy_into(f64, tmp, xs);
    sort(f64, tmp);
    var rank: f64 = q / 100.0 * @as(f64, tmp.len - 1);
    var lo: usize = @as(usize, @as(i64, rank));     // rank >= 0: truncation == floor
    var out: f64 = tmp[lo];
    if (lo + 1 < tmp.len) {
        var frac: f64 = rank - @as(f64, lo);
        out = out + frac * (tmp[lo + 1] - tmp[lo]);
    }
    free(a, tmp);
    return out;
}

/// SAMPLE covariance of the paired samples `xs` and `ys`: the sum of
/// `(x - mean(x)) * (y - mean(y))` divided by n-1. When the slices differ in
/// length only the first `min(xs.len, ys.len)` pairs are used; fewer than two
/// pairs -> 0.0. Two-pass with a compensated accumulator, like
/// `variance_f64` — and `covariance_f64(xs, xs) == variance_f64(xs)`.
pub fn covariance_f64(xs: []f64, ys: []f64) f64 {
    var n: usize = stats_pair_len(xs, ys);
    if (n < 2) {
        return 0.0;
    }
    var mx: f64 = mean_f64(xs[0..n]);
    var my: f64 = mean_f64(ys[0..n]);
    return stats_codev_sum(xs, ys, n, mx, my) / @as(f64, n - 1);
}

/// Pearson product-moment correlation coefficient of the paired samples `xs`
/// and `ys`: `covariance_f64(xs, ys) / (stddev_f64(xs) * stddev_f64(ys))`.
/// The n-1 denominators cancel, so this is also the population correlation.
/// The result lies in [-1, 1] — +1 for an exactly increasing linear
/// relation, -1 for a decreasing one, 0 for none — and is clamped to that
/// range, since rounding can push a perfect fit a bit past 1.0. As with
/// `covariance_f64`, only the first `min(xs.len, ys.len)` pairs are used and
/// fewer than two pairs -> 0.0. A CONSTANT sample has zero deviation and
/// hence an undefined correlation; rather than divide by zero this returns
/// 0.0 ("no linear relation detected").
pub fn pearson_f64(xs: []f64, ys: []f64) f64 {
    var n: usize = stats_pair_len(xs, ys);
    if (n < 2) {
        return 0.0;
    }
    var sx: f64 = stddev_f64(xs[0..n]);
    var sy: f64 = stddev_f64(ys[0..n]);
    if (sx == 0.0 or sy == 0.0) {
        return 0.0;
    }
    var r: f64 = covariance_f64(xs[0..n], ys[0..n]) / (sx * sy);
    if (r > 1.0) {
        return 1.0;
    }
    if (r < 0.0 - 1.0) {
        return 0.0 - 1.0;
    }
    return r;
}


// --- bigint — arbitrary-precision integers over base-10^9 limbs --------------
//
// `BigInt` is a SIGN-MAGNITUDE integer: a `bool` sign flag beside a
// non-negative magnitude held little-endian in a `[]i64` of base-1000000000
// limbs on an explicit Allocator. Limb 0 is the least significant and every
// limb is in `[0, 1000000000)`, so one limb is exactly 9 decimal digits and a
// limb pair multiplies to less than 10^18 — the schoolbook accumulator peaks
// just above 10^18, far inside i64, so no step of `mul` can overflow.
//
// The representation is CANONICAL: leading zero limbs are trimmed, so `n` is
// always the exact live limb count (never 0 — zero is one limb holding 0), and
// the sign of zero is always `false`. There is no "-0": `from_str(a, "-0")`
// and `x.sub(a, x)` both compare equal to `from_i64(a, 0)` and render as "0".
//
// NEGATIVE-RESULT CONVENTION: subtraction crossing zero is exact, never
// wrapped or clamped — `3 - 5` is the value -2 (magnitude 2, `neg == true`),
// `to_str` renders it "-2", `cmp` orders it below every non-negative value and
// `signum` reports -1. Sign is carried entirely by the flag; the magnitude is
// always the absolute value.
//
// OWNERSHIP: every value-producing operation (`from_i64`, `from_str`, `add`,
// `sub`, `mul`, `divmod_small`, `clone`, `abs`, `negated`) allocates fresh limb
// storage — release each result exactly once with `deinit(a)`, passing the
// allocator it was built with. Operands are borrowed read-only: they stay
// valid and their owner must still release them. Inspectors (`cmp`, `is_zero`,
// `signum`, `eq`, `to_i64`) allocate nothing; `to_str` returns a fresh `[]u8`
// to release with `free(a, result)`.

/// The limb radix: every limb of a `BigInt` magnitude holds a value in
/// `[0, BIGINT_BASE)`, so one limb carries exactly 9 decimal digits.
pub const BIGINT_BASE: i64 = 1000000000;

/// Decimal digits per limb — `BIGINT_BASE == 10^BIGINT_LIMB_DIGITS`.
pub const BIGINT_LIMB_DIGITS: usize = 9;

/// Largest absolute divisor `divmod_small` accepts. The inner step forms
/// `rem * BIGINT_BASE + limb` with `rem < |d|`, whose maximum is
/// `|d| * 10^9 - 1`; that stays at or below i64 max exactly while
/// `|d| <= 9223372036`.
pub const BIGINT_MAX_SMALL: i64 = 9223372036;

// Is `c` an ASCII decimal digit?
fn bigint_is_digit(c: u8) bool {
    return c >= 48 and c <= 57;
}

// Add the magnitudes x[0..xn] + y[0..yn] into `out`, writing exactly
// max(xn, yn) + 1 limbs (the top one is the final carry, often 0 — every
// caller hands the result to `BigInt.wrap`, which trims). Each limb sum is
// below 2 * 10^9, so the carry is always 0 or 1.
fn bigint_add_into(x: []i64, xn: usize, y: []i64, yn: usize, out: []i64) void {
    var n: usize = xn;
    if (yn > n) {
        n = yn;
    }
    var carry: i64 = 0;
    var i: usize = 0;
    while (i < n) : (i += 1) {
        var s: i64 = carry;
        if (i < xn) {
            s += x[i];
        }
        if (i < yn) {
            s += y[i];
        }
        if (s >= BIGINT_BASE) {
            s -= BIGINT_BASE;
            carry = 1;
        } else {
            carry = 0;
        }
        out[i] = s;
    }
    out[n] = carry;
}

// Subtract the magnitudes x[0..xn] - y[0..yn] into `out`, writing exactly xn
// limbs (leading zeros included — `BigInt.wrap` trims them). REQUIRES
// |x| >= |y|; the caller compares magnitudes first.
fn bigint_sub_into(x: []i64, xn: usize, y: []i64, yn: usize, out: []i64) void {
    var borrow: i64 = 0;
    var i: usize = 0;
    while (i < xn) : (i += 1) {
        var d: i64 = x[i] - borrow;
        if (i < yn) {
            d -= y[i];
        }
        if (d < 0) {
            d += BIGINT_BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        out[i] = d;
    }
}

// Schoolbook product of the magnitudes x[0..xn] * y[0..yn] into `out`, writing
// exactly xn + yn limbs (zeroed first; a zero top limb is trimmed by
// `BigInt.wrap`). The accumulator `out[i+j] + x[i]*y[j] + carry` is bounded by
// (10^9-1) + (10^9-1)^2 + (10^9-1) = 10^18 - 1, so it never overflows i64, and
// the row carry stays below 10^9. The carry fix-up after each row runs at most
// twice: limbs above row i-1's reach are still 0.
fn bigint_mul_into(x: []i64, xn: usize, y: []i64, yn: usize, out: []i64) void {
    var t: usize = 0;
    while (t < xn + yn) : (t += 1) {
        out[t] = 0;
    }
    var i: usize = 0;
    while (i < xn) : (i += 1) {
        var carry: i64 = 0;
        var j: usize = 0;
        while (j < yn) : (j += 1) {
            var cur: i64 = out[i + j] + x[i] * y[j] + carry;
            out[i + j] = cur % BIGINT_BASE;
            carry = cur / BIGINT_BASE;
        }
        var k: usize = i + yn;
        while (carry > 0) {
            var up: i64 = out[k] + carry;
            out[k] = up % BIGINT_BASE;
            carry = up / BIGINT_BASE;
            k += 1;
        }
    }
}

// Compare the magnitudes x[0..xn] and y[0..yn]: -1, 0 or 1. Both must be
// trimmed (no leading zero limbs), which every `BigInt` guarantees, so the
// limb counts decide first and a most-significant-first scan breaks ties.
fn bigint_cmp_mag(x: []i64, xn: usize, y: []i64, yn: usize) i32 {
    if (xn != yn) {
        if (xn < yn) {
            return 0 - 1;
        }
        return 1;
    }
    var i: usize = xn;
    while (i > 0) {
        i -= 1;
        if (x[i] != y[i]) {
            if (x[i] < y[i]) {
                return 0 - 1;
            }
            return 1;
        }
    }
    return 0;
}

/// An arbitrary-precision integer: sign flag + base-10^9 magnitude limbs on an
/// Allocator. Build with `BigInt.from_i64` / `BigInt.from_str`, combine with
/// `add` / `sub` / `mul` / `divmod_small`, inspect with `cmp` / `is_zero` /
/// `signum` / `eq` / `to_i64`, render with `to_str`, and release EVERY value
/// you were handed with `deinit(a)`. See the module header for the canonical
/// form (no "-0", trimmed limbs) and the exact-negative convention.
pub const BigInt = struct {
    /// Backing limb storage, little-endian base-10^9; only `limbs[0..n]` is
    /// live (the allocation may be longer). Freed by `deinit`.
    limbs: []i64,
    /// Live limb count — always at least 1, and `limbs[n - 1] != 0` unless the
    /// value is zero.
    n: usize,
    /// Sign flag: true when the value is strictly negative. Always false for
    /// zero (there is no "-0").
    neg: bool,

    // Wrap raw limb storage as a canonical BigInt: trim leading zero limbs and
    // force the sign of a zero magnitude to positive. Takes ownership of
    // `limbs`.
    fn wrap(limbs: []i64, n: usize, neg: bool) Self {
        var m: usize = n;
        while (m > 1 and limbs[m - 1] == 0) {
            m -= 1;
        }
        var s: bool = neg;
        if (m == 1 and limbs[0] == 0) {
            s = false;
        }
        return Self{ .limbs = limbs, .n = m, .neg = s };
    }

    /// The exact value of `v`, including i64 min (the magnitude is built from
    /// the NEGATIVE absolute value, so no negation overflows). Three limbs
    /// always suffice: 10^27 exceeds the whole i64 range.
    pub fn from_i64(a: Allocator, v: i64) Self {
        var limbs: []i64 = alloc(a, i64, 3);
        // m = -|v| <= 0 is representable for every i64; C `%` and `/` truncate
        // toward zero, so `0 - (m % BASE)` is the non-negative low limb.
        var m: i64 = v;
        if (v > 0) {
            m = 0 - v;
        }
        var i: usize = 0;
        while (true) {
            limbs[i] = 0 - (m % BIGINT_BASE);
            m = m / BIGINT_BASE;
            i += 1;
            if (m == 0) {
                break;
            }
        }
        return Self.wrap(limbs, i, v < 0);
    }

    /// Parse a decimal integer of any length: an optional leading `+`/`-` then
    /// one or more ASCII digits, nothing else (no spaces, no underscores, no
    /// exponent). Returns null — allocating nothing — on an empty string, a
    /// lone sign, or any non-digit byte. Leading zeros are accepted and
    /// dropped ("007" parses as 7), and "-0" yields canonical zero.
    pub fn from_str(a: Allocator, s: []u8) ?Self {
        var i: usize = 0;
        var neg: bool = false;
        if (s.len > 0 and (s[0] == 45 or s[0] == 43)) {   // '-' / '+'
            neg = s[0] == 45;
            i = 1;
        }
        if (i >= s.len) {
            return null;                                  // empty or sign alone
        }
        var k: usize = i;
        while (k < s.len) : (k += 1) {
            if (!bigint_is_digit(s[k])) {
                return null;
            }
        }
        // First significant digit; an all-zero body keeps the final '0'.
        var f: usize = i;
        while (f + 1 < s.len and s[f] == 48) {
            f += 1;
        }
        var digits: usize = s.len - f;
        var nlimbs: usize = (digits + BIGINT_LIMB_DIGITS - 1) / BIGINT_LIMB_DIGITS;
        var limbs: []i64 = alloc(a, i64, nlimbs);
        var li: usize = 0;
        var hi: usize = s.len;
        while (hi > f) {
            var lo: usize = f;
            if (hi - f > BIGINT_LIMB_DIGITS) {
                lo = hi - BIGINT_LIMB_DIGITS;
            }
            var acc: i64 = 0;
            var d: usize = lo;
            while (d < hi) : (d += 1) {
                acc = acc * 10 + (@as(i64, s[d]) - 48);
            }
            limbs[li] = acc;
            li += 1;
            hi = lo;
        }
        return Self.wrap(limbs, li, neg);
    }

    /// Decimal text of this value in a freshly-allocated `[]u8` (free it with
    /// `free(a, result)`): a leading '-' for negatives, no '+' for positives,
    /// no leading zeros, "0" for zero. Every limb but the most significant is
    /// zero-padded to its full 9 digits.
    pub fn to_str(self: Self, a: Allocator) []u8 {
        var b: StrBuilder = StrBuilder.init(a);
        if (self.neg) {
            b.append_byte(a, 45);                         // '-'
        }
        var i: usize = self.n - 1;
        b.append_i64(a, self.limbs[i]);                   // top limb, unpadded
        while (i > 0) {
            i -= 1;
            var v: i64 = self.limbs[i];
            var p: i64 = 100000000;                       // 10^8
            while (p > 0) : (p = p / 10) {
                b.append_byte(a, @as(u8, 48 + (v / p) % 10));
            }
        }
        var out: []u8 = b.build(a);
        b.deinit(a);
        return out;
    }

    // self + (other with its sign replaced by `other_neg`) — the shared engine
    // of `add` and `sub`. Like signs add magnitudes; unlike signs subtract the
    // smaller magnitude from the larger and take the larger's sign (equal
    // magnitudes cancel to canonical zero).
    fn add_signed(self: Self, a: Allocator, other: Self, other_neg: bool) Self {
        if (self.neg == other_neg) {
            var cap: usize = self.n;
            if (other.n > cap) {
                cap = other.n;
            }
            var out: []i64 = alloc(a, i64, cap + 1);
            bigint_add_into(self.limbs, self.n, other.limbs, other.n, out);
            return Self.wrap(out, cap + 1, self.neg);
        }
        var c: i32 = bigint_cmp_mag(self.limbs, self.n, other.limbs, other.n);
        if (c == 0) {
            return Self.from_i64(a, 0);
        }
        if (c > 0) {
            var big: []i64 = alloc(a, i64, self.n);
            bigint_sub_into(self.limbs, self.n, other.limbs, other.n, big);
            return Self.wrap(big, self.n, self.neg);
        }
        var small: []i64 = alloc(a, i64, other.n);
        bigint_sub_into(other.limbs, other.n, self.limbs, self.n, small);
        return Self.wrap(small, other.n, other_neg);
    }

    /// `self + other` as a fresh value (release it with `deinit(a)`); both
    /// operands are left untouched.
    pub fn add(self: Self, a: Allocator, other: Self) Self {
        return self.add_signed(a, other, other.neg);
    }

    /// `self - other` as a fresh value (release it with `deinit(a)`). Crossing
    /// zero is exact: the result is the true negative value, sign flag set and
    /// magnitude equal to the absolute difference.
    pub fn sub(self: Self, a: Allocator, other: Self) Self {
        return self.add_signed(a, other, !other.neg);
    }

    /// `self * other` as a fresh value (release it with `deinit(a)`).
    /// Schoolbook O(n*m) over the limbs; the sign is the XOR of the operand
    /// signs, and a zero product is canonically positive.
    pub fn mul(self: Self, a: Allocator, other: Self) Self {
        var out: []i64 = alloc(a, i64, self.n + other.n);
        bigint_mul_into(self.limbs, self.n, other.limbs, other.n, out);
        return Self.wrap(out, self.n + other.n, self.neg != other.neg);
    }

    /// Divide by the machine-sized `d`, returning the quotient (a fresh
    /// `BigInt` — release `.q` with `deinit(a)`) and the remainder `.r` as an
    /// i64. TRUNCATING division, exactly like i64 `/` and `%`: the quotient
    /// rounds toward zero and the remainder takes the sign of `self`, so
    /// `q * d + r == self` always. `d` must be non-zero (division by zero is C
    /// UB) and `|d| <= BIGINT_MAX_SMALL`.
    pub fn divmod_small(self: Self, a: Allocator, d: i64) BigDivMod {
        var dm: i64 = d;
        if (d < 0) {
            dm = 0 - d;
        }
        var out: []i64 = alloc(a, i64, self.n);
        var rem: i64 = 0;
        var i: usize = self.n;
        while (i > 0) {
            i -= 1;
            var cur: i64 = rem * BIGINT_BASE + self.limbs[i];
            out[i] = cur / dm;
            rem = cur % dm;
        }
        var r: i64 = rem;
        if (self.neg) {
            r = 0 - rem;
        }
        return BigDivMod{ .q = Self.wrap(out, self.n, self.neg != (d < 0)), .r = r };
    }

    /// Three-way signed comparison: -1 when `self < other`, 0 when equal, 1
    /// when greater. Allocation-free; signs decide first, then magnitudes.
    pub fn cmp(self: Self, other: Self) i32 {
        if (self.neg != other.neg) {
            if (self.neg) {
                return 0 - 1;
            }
            return 1;
        }
        var c: i32 = bigint_cmp_mag(self.limbs, self.n, other.limbs, other.n);
        if (self.neg) {
            return 0 - c;
        }
        return c;
    }

    /// Do `self` and `other` hold the same value? (`cmp(other) == 0`.)
    pub fn eq(self: Self, other: Self) bool {
        return self.cmp(other) == 0;
    }

    /// Is this value zero? True only for the canonical zero (one limb of 0).
    pub fn is_zero(self: Self) bool {
        return self.n == 1 and self.limbs[0] == 0;
    }

    /// Sign of the value: -1 when negative, 0 when zero, 1 when positive.
    pub fn signum(self: Self) i32 {
        if (self.is_zero()) {
            return 0;
        }
        if (self.neg) {
            return 0 - 1;
        }
        return 1;
    }

    /// An independent copy sharing no storage with `self` (release it with
    /// `deinit(a)`); the copy holds exactly `self.n` limbs.
    pub fn clone(self: Self, a: Allocator) Self {
        var out: []i64 = alloc(a, i64, self.n);
        var i: usize = 0;
        while (i < self.n) : (i += 1) {
            out[i] = self.limbs[i];
        }
        return Self{ .limbs = out, .n = self.n, .neg = self.neg };
    }

    /// `|self|` as a fresh value (release it with `deinit(a)`).
    pub fn abs(self: Self, a: Allocator) Self {
        var c: Self = self.clone(a);
        c.neg = false;
        return c;
    }

    /// `-self` as a fresh value (release it with `deinit(a)`). Negating zero
    /// yields canonical (positive) zero, never "-0".
    pub fn negated(self: Self, a: Allocator) Self {
        var c: Self = self.clone(a);
        if (!c.is_zero()) {
            c.neg = !c.neg;
        }
        return c;
    }

    /// The value as an i64, or null when it does not fit (the whole i64 range
    /// works, including i64 min). Allocation-free: the accumulation runs on
    /// the negative magnitude and checks each step before it could overflow.
    pub fn to_i64(self: Self) ?i64 {
        var min: i64 = (0 - 9223372036854775807) - 1;
        var acc: i64 = 0;
        var i: usize = self.n;
        while (i > 0) {
            i -= 1;
            if (acc < min / BIGINT_BASE) {
                return null;                    // acc * BASE would pass i64 min
            }
            acc = acc * BIGINT_BASE;
            if (acc < min + self.limbs[i]) {
                return null;                    // acc - limb would pass i64 min
            }
            acc = acc - self.limbs[i];
        }
        if (self.neg) {
            return acc;
        }
        if (acc == min) {
            return null;                        // |i64 min| is not a positive i64
        }
        return 0 - acc;
    }

    /// Release the limb storage (pass the allocator the value was built with).
    /// The value must not be used afterwards, and each value must be released
    /// exactly once — `clone`, `add`, `mul` and friends never share storage.
    pub fn deinit(self: Self, a: Allocator) void {
        free(a, self.limbs);
    }
};

/// The result of `BigInt.divmod_small`: the quotient `q` (a fresh `BigInt` the
/// caller must `deinit`) beside the i64 remainder `r`. Truncating semantics —
/// `q * d + r == the dividend`, with `r` carrying the dividend's sign.
pub const BigDivMod = struct {
    /// The quotient — owned by the caller, release it with `q.deinit(a)`.
    q: BigInt,
    /// The remainder, `|r| < |d|`, signed like the dividend.
    r: i64,
};
