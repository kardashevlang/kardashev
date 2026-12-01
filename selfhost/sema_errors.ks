// Intern the payload types used by optionals (§11) and error unions (§12).
// The two wrappers share payload IDs, but occupy disjoint type-code bands.
pub const SY_OPTIONAL_BASE: i64 = 5000000;
pub const SY_ERROR_BASE: i64 = 6000000;

pub fn sy_is_optional(t: i64) bool {
    return t >= SY_OPTIONAL_BASE and t < SY_ERROR_BASE;
}

pub fn sy_is_error_union(t: i64) bool {
    return t >= SY_ERROR_BASE and t < 7000000;
}

pub const SyWrappedTypes = struct {
    inner: []i64,
    count: usize,

    fn init(a: Allocator, nodes: usize) Self {
        // A distinct wrapped payload comes from a type or expression node,
        // or from a builtin scalar used as an expected type.
        return Self{ .inner = alloc(a, i64, nodes + 16), .count = 0 };
    }

    fn wrap(self: *Self, band: i64, inner: i64) i64 {
        var i: usize = 0;
        while (i < self.count) : (i += 1) {
            if (self.inner[i] == inner) { return band + @as(i64, i); }
        }
        self.inner[i] = inner;
        self.count += 1;
        return band + @as(i64, i);
    }

    fn payload(self: *Self, t: i64) i64 {
        if (sy_is_optional(t)) { return self.inner[@as(usize, t - SY_OPTIONAL_BASE)]; }
        return self.inner[@as(usize, t - SY_ERROR_BASE)];
    }
};
