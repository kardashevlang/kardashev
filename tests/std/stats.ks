// tests/std/stats.ks — std stats module tests (descriptive statistics).
//
// Every public item is exercised: mean_i64, mean_f64, median_i64, mode_i64,
// variance_f64/stddev_f64 (sample, n-1) and their population twins,
// percentile_f64, min_max_f64, sum_f64 / sum_f64_kahan, covariance_f64,
// pearson_f64 and sqrt_f64.
//
// Expected values are hand-computed. Exact `==` is used only where the whole
// computation is exact in binary floating point (dyadic values, small
// integers and their means/variances); everywhere else the comparison is an
// explicit tolerance band around a constant taken from the published decimal
// expansion (sqrt(2) = 1.41421356237309504880...,
// sqrt(2.5) = 1.58113883008418966600..., 32/7 = 4.57142857142857142857...).
// The allocating routines (median_i64, mode_i64, percentile_f64) are checked
// for BOTH their result and their promise not to reorder the caller's slice.
//
// Run with `kard test tests/std/stats.ks`.

@import("std");

// |x| for a f64 — the tolerance checks below read `stats_near(a, b, tol)`.
fn stats_abs(x: f64) f64 {
    if (x < 0.0) {
        return 0.0 - x;
    }
    return x;
}

// Is `x` within `tol` of `y`?
fn stats_near(x: f64, y: f64, tol: f64) bool {
    return stats_abs(x - y) < tol;
}

test "sqrt_f64: exact on dyadic and integer squares" {
    expect(sqrt_f64(0.0) == 0.0);
    expect(sqrt_f64(1.0) == 1.0);
    expect(sqrt_f64(4.0) == 2.0);
    expect(sqrt_f64(9.0) == 3.0);
    expect(sqrt_f64(16.0) == 4.0);
    expect(sqrt_f64(100.0) == 10.0);
    expect(sqrt_f64(1024.0) == 32.0);
    expect(sqrt_f64(1000000.0) == 1000.0);
    expect(sqrt_f64(0.25) == 0.5);
    expect(sqrt_f64(0.0625) == 0.25);
    expect(sqrt_f64(2.25) == 1.5);
    expect(sqrt_f64(6.25) == 2.5);
    // 10^16 = (10^8)^2; both endpoints are exactly representable.
    expect(sqrt_f64(10000000000000000.0) == 100000000.0);
}

test "sqrt_f64: irrational roots and guards" {
    // sqrt(2) = 1.41421356237309504880168872420969807856967187537694...
    var r2: f64 = sqrt_f64(2.0);
    expect(stats_near(r2, 1.4142135623730951, 0.000000000000001));
    expect(stats_near(r2 * r2, 2.0, 0.000000000000001));
    // sqrt(3) = 1.73205080756887729352744634150587236694280525381038...
    var r3: f64 = sqrt_f64(3.0);
    expect(stats_near(r3, 1.7320508075688772, 0.000000000000001));
    // sqrt(0.5) = 0.70710678118654752440084436210484903928483593768847...
    expect(stats_near(sqrt_f64(0.5), 0.7071067811865476, 0.000000000000001));
    expect(sqrt_f64(2.0) < sqrt_f64(3.0));              // monotone
    // Guards: negatives have no real root and collapse to 0.0.
    expect(sqrt_f64(0.0 - 4.0) == 0.0);
    expect(sqrt_f64(0.0 - 0.5) == 0.0);
    // Tiny and huge dyadic inputs still round-trip through the reduction:
    // 2^-8 -> 2^-4 and 2^40 -> 2^20.
    expect(sqrt_f64(0.00390625) == 0.0625);
    expect(sqrt_f64(1099511627776.0) == 1048576.0);
}

test "sum_f64: naive sum, exact on dyadic values" {
    var e: [1]f64 = [1]f64{0.0};
    expect(sum_f64(e[0..0]) == 0.0);            // empty
    var d: [3]f64 = [3]f64{ 0.5, 0.25, 0.125 };
    expect(sum_f64(d[0..3]) == 0.875);
    var m: [4]f64 = [4]f64{ 1.0, 0.0 - 2.0, 3.0, 0.0 - 4.0 };
    expect(sum_f64(m[0..4]) == 0.0 - 2.0);
    var one: [1]f64 = [1]f64{7.5};
    expect(sum_f64(one[0..1]) == 7.5);
}

test "sum_f64_kahan: compensation recovers what the naive sum drops" {
    // 2e16 has an ulp of 4 (it sits in [2^54, 2^55)), so a lone 1.0 added to
    // it always rounds straight back to 2e16: the naive loop loses all eight
    // ones. The Kahan compensation carries them and lands on the exact total
    // 20000000000000008.0 (a multiple of 4, hence representable).
    var xs: [9]f64 = [9]f64{
        20000000000000000.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    };
    var naive: f64 = sum_f64(xs[0..9]);
    var comp: f64 = sum_f64_kahan(xs[0..9]);
    expect(naive == 20000000000000000.0);
    expect(comp == 20000000000000008.0);
    expect(comp - naive == 8.0);

    // Ten tenths: the naive loop cannot reach 1.0 (the classic
    // 0.9999999999999999); the compensated one is at least as close.
    var t: [10]f64 = [10]f64{ 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1, 0.1 };
    var n2: f64 = sum_f64(t[0..10]);
    var c2: f64 = sum_f64_kahan(t[0..10]);
    expect(n2 != 1.0);
    expect(stats_abs(c2 - 1.0) <= stats_abs(n2 - 1.0));
    expect(stats_near(c2, 1.0, 0.000000000000001));

    // On exactly-representable input both kernels agree.
    var d: [4]f64 = [4]f64{ 1.5, 2.25, 0.25, 4.0 };
    expect(sum_f64(d[0..4]) == 8.0);
    expect(sum_f64_kahan(d[0..4]) == 8.0);
    expect(sum_f64_kahan(d[0..0]) == 0.0);
}

test "mean_f64" {
    var e: [1]f64 = [1]f64{9.0};
    expect(mean_f64(e[0..0]) == 0.0);           // empty -> 0.0
    expect(mean_f64(e[0..1]) == 9.0);           // single
    var xs: [4]f64 = [4]f64{ 1.0, 2.0, 3.0, 4.0 };
    expect(mean_f64(xs[0..4]) == 2.5);          // 10/4
    var ys: [4]f64 = [4]f64{ 0.5, 1.5, 2.5, 3.5 };
    expect(mean_f64(ys[0..4]) == 2.0);          // 8/4
    var zs: [3]f64 = [3]f64{ 0.0 - 3.0, 0.0, 3.0 };
    expect(mean_f64(zs[0..3]) == 0.0);
    var neg: [2]f64 = [2]f64{ 0.0 - 1.0, 0.0 - 4.0 };
    expect(mean_f64(neg[0..2]) == 0.0 - 2.5);
    // Compensated accumulation: the eight ones are not lost, so the mean
    // differs from the one the naive sum would have produced.
    var big: [9]f64 = [9]f64{
        20000000000000000.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0,
    };
    expect(mean_f64(big[0..9]) != sum_f64(big[0..9]) / 9.0);
    expect(mean_f64(big[0..9]) == sum_f64_kahan(big[0..9]) / 9.0);
}

test "mean_i64" {
    var e: [1]i64 = [1]i64{4};
    expect(mean_i64(e[0..0]) == 0.0);           // empty -> 0.0
    expect(mean_i64(e[0..1]) == 4.0);           // single
    var xs: [5]i64 = [5]i64{ 1, 2, 3, 4, 5 };
    expect(mean_i64(xs[0..5]) == 3.0);          // 15/5
    var ev: [2]i64 = [2]i64{ 1, 2 };
    expect(mean_i64(ev[0..2]) == 1.5);          // 3/2
    var sym: [2]i64 = [2]i64{ 0 - 4, 4 };
    expect(mean_i64(sym[0..2]) == 0.0);
    var neg: [4]i64 = [4]i64{ 0 - 1, 0 - 2, 0 - 3, 0 - 4 };
    expect(mean_i64(neg[0..4]) == 0.0 - 2.5);   // -10/4
    // Summed in i64 first, so 2^52 + 1 is added exactly; the mean
    // 2251799813685248.5 = 2^51 + 1/2 is itself exactly representable.
    var wide: [2]i64 = [2]i64{ 4503599627370496, 1 };
    expect(mean_i64(wide[0..2]) == 2251799813685248.5);
}

test "median_i64: odd, even, and no mutation of the caller's slice" {
    var a: Allocator = c_allocator();
    var xs: [5]i64 = [5]i64{ 5, 1, 4, 2, 3 };
    expect(median_i64(a, xs[0..5]) == 3.0);
    // The slice must come back in its ORIGINAL order.
    expect(xs[0] == 5);
    expect(xs[1] == 1);
    expect(xs[2] == 4);
    expect(xs[3] == 2);
    expect(xs[4] == 3);

    var ev: [4]i64 = [4]i64{ 4, 1, 3, 2 };
    expect(median_i64(a, ev[0..4]) == 2.5);     // (2 + 3) / 2
    expect(ev[0] == 4);
    expect(ev[3] == 2);

    var one: [1]i64 = [1]i64{7};
    expect(median_i64(a, one[0..1]) == 7.0);
    expect(median_i64(a, one[0..0]) == 0.0);    // empty -> 0.0

    var two: [2]i64 = [2]i64{ 0 - 3, 1 };
    expect(median_i64(a, two[0..2]) == 0.0 - 1.0);

    var neg: [3]i64 = [3]i64{ 0 - 5, 0 - 1, 0 - 3 };
    expect(median_i64(a, neg[0..3]) == 0.0 - 3.0);

    var dup: [4]i64 = [4]i64{ 2, 2, 2, 2 };
    expect(median_i64(a, dup[0..4]) == 2.0);

    var srt: [6]i64 = [6]i64{ 1, 2, 3, 10, 20, 30 };
    expect(median_i64(a, srt[0..6]) == 6.5);    // (3 + 10) / 2
}

test "median_i64: larger sample on the heap" {
    var a: Allocator = c_allocator();
    var xs: []i64 = alloc(a, i64, 101);
    var i: usize = 0;
    while (i < 101) : (i += 1) {
        xs[i] = @as(i64, 100 - i);              // 100, 99, ..., 0
    }
    expect(median_i64(a, xs) == 50.0);          // the 51st of 0..100
    expect(xs[0] == 100);                       // still descending
    expect(xs[100] == 0);
    free(a, xs);
}

test "mode_i64: most frequent value, smallest on a tie" {
    var a: Allocator = c_allocator();
    var xs: [6]i64 = [6]i64{ 1, 2, 2, 3, 3, 3 };
    expect((mode_i64(a, xs[0..6]) orelse 0) == 3);
    expect(xs[0] == 1);                         // input untouched
    expect(xs[5] == 3);

    var tie: [4]i64 = [4]i64{ 2, 2, 1, 1 };
    expect((mode_i64(a, tie[0..4]) orelse 0) == 1);      // tie -> smallest

    var uniq: [3]i64 = [3]i64{ 3, 1, 2 };
    expect((mode_i64(a, uniq[0..3]) orelse 0) == 1);     // all tie at 1

    var one: [1]i64 = [1]i64{42};
    expect((mode_i64(a, one[0..1]) orelse 0) == 42);
    expect((mode_i64(a, one[0..0]) orelse 777) == 777);         // empty -> null

    var neg: [3]i64 = [3]i64{ 0 - 5, 0 - 5, 3 };
    expect((mode_i64(a, neg[0..3]) orelse 0) == 0 - 5);

    var late: [7]i64 = [7]i64{ 9, 1, 9, 1, 9, 4, 4 };
    expect((mode_i64(a, late[0..7]) orelse 0) == 9);     // 3 nines beats 2+2
}

test "variance_f64 / stddev_f64: sample (n-1) convention" {
    var xs: [5]f64 = [5]f64{ 1.0, 2.0, 3.0, 4.0, 5.0 };
    // mean 3; deviations -2,-1,0,1,2; squares sum to 10; 10/4 = 2.5.
    expect(variance_f64(xs[0..5]) == 2.5);
    // sqrt(2.5) = 1.58113883008418966599944677221635926685977756966260...
    var s: f64 = stddev_f64(xs[0..5]);
    expect(stats_near(s, 1.5811388300841897, 0.000000000000001));
    expect(stats_near(s * s, 2.5, 0.000000000000001));

    // The textbook 8-point sample: mean 5, squared deviations sum to 32.
    var w: [8]f64 = [8]f64{ 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 };
    // 32/7 = 4.57142857142857142857...
    expect(stats_near(variance_f64(w[0..8]), 4.571428571428571, 0.000000000001));

    // Degenerate: constant sample, single element, empty.
    var c: [3]f64 = [3]f64{ 7.0, 7.0, 7.0 };
    expect(variance_f64(c[0..3]) == 0.0);
    expect(stddev_f64(c[0..3]) == 0.0);
    var one: [1]f64 = [1]f64{5.0};
    expect(variance_f64(one[0..1]) == 0.0);     // n < 2
    expect(stddev_f64(one[0..1]) == 0.0);
    expect(variance_f64(one[0..0]) == 0.0);
    expect(stddev_f64(one[0..0]) == 0.0);
}

test "variance_pop_f64 / stddev_pop_f64: population (n) convention" {
    var w: [8]f64 = [8]f64{ 2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0 };
    expect(variance_pop_f64(w[0..8]) == 4.0);   // 32/8
    expect(stddev_pop_f64(w[0..8]) == 2.0);     // exact square root

    var xs: [5]f64 = [5]f64{ 1.0, 2.0, 3.0, 4.0, 5.0 };
    expect(variance_pop_f64(xs[0..5]) == 2.0);  // 10/5
    // sqrt(2) = 1.41421356237309504880...
    expect(stats_near(stddev_pop_f64(xs[0..5]), 1.4142135623730951, 0.000000000000001));

    // The two conventions differ by the factor (n-1)/n exactly here.
    expect(variance_f64(xs[0..5]) == 2.5);
    expect(variance_pop_f64(xs[0..5]) * 5.0 == variance_f64(xs[0..5]) * 4.0);

    var one: [1]f64 = [1]f64{5.0};
    expect(variance_pop_f64(one[0..1]) == 0.0); // a lone point has no spread
    expect(stddev_pop_f64(one[0..1]) == 0.0);
    expect(variance_pop_f64(one[0..0]) == 0.0);
}

test "variance is shift invariant and scales by the square" {
    var xs: [5]f64 = [5]f64{ 1.0, 2.0, 3.0, 4.0, 5.0 };
    var shifted: [5]f64 = [5]f64{ 1001.0, 1002.0, 1003.0, 1004.0, 1005.0 };
    var scaled: [5]f64 = [5]f64{ 2.0, 4.0, 6.0, 8.0, 10.0 };
    expect(variance_f64(shifted[0..5]) == variance_f64(xs[0..5]));
    expect(variance_f64(scaled[0..5]) == variance_f64(xs[0..5]) * 4.0);
    expect(stddev_f64(scaled[0..5]) == stddev_f64(xs[0..5]) * 2.0);
}

test "min_max_f64" {
    var xs: [4]f64 = [4]f64{ 3.5, 0.0 - 2.0, 7.25, 0.0 };
    var mm: MinMaxF64 = min_max_f64(xs[0..4]);
    expect(mm.min == 0.0 - 2.0);
    expect(mm.max == 7.25);
    expect(mm.range() == 9.25);
    expect(mm.midpoint() == 2.625);             // (-2 + 7.25) / 2

    var one: [1]f64 = [1]f64{1.5};
    var m1: MinMaxF64 = min_max_f64(one[0..1]);
    expect(m1.min == 1.5);
    expect(m1.max == 1.5);
    expect(m1.range() == 0.0);
    expect(m1.midpoint() == 1.5);

    var me: MinMaxF64 = min_max_f64(one[0..0]); // empty -> zeros
    expect(me.min == 0.0);
    expect(me.max == 0.0);
    expect(me.range() == 0.0);

    var neg: [3]f64 = [3]f64{ 0.0 - 1.0, 0.0 - 5.0, 0.0 - 3.0 };
    var mn: MinMaxF64 = min_max_f64(neg[0..3]);
    expect(mn.min == 0.0 - 5.0);
    expect(mn.max == 0.0 - 1.0);
    expect(mn.range() == 4.0);
    expect(mn.midpoint() == 0.0 - 3.0);

    // Already-ordered and reverse-ordered inputs give the same answer.
    var up: [3]f64 = [3]f64{ 1.0, 2.0, 3.0 };
    var down: [3]f64 = [3]f64{ 3.0, 2.0, 1.0 };
    var mu: MinMaxF64 = min_max_f64(up[0..3]);
    var md: MinMaxF64 = min_max_f64(down[0..3]);
    expect(mu.min == md.min);
    expect(mu.max == md.max);
    expect(mu.min == 1.0);
    expect(mu.max == 3.0);
}

test "percentile_f64: linear interpolation on four points" {
    var a: Allocator = c_allocator();
    var xs: [4]f64 = [4]f64{ 3.0, 1.0, 4.0, 2.0 };      // unsorted on purpose
    expect(percentile_f64(a, xs[0..4], 0.0) == 1.0);
    expect(percentile_f64(a, xs[0..4], 25.0) == 1.75);   // 1 + 0.75*(2-1)
    expect(percentile_f64(a, xs[0..4], 50.0) == 2.5);    // 2 + 0.5*(3-2)
    expect(percentile_f64(a, xs[0..4], 75.0) == 3.25);   // 3 + 0.25*(4-3)
    expect(percentile_f64(a, xs[0..4], 100.0) == 4.0);
    // The caller's slice keeps its original order.
    expect(xs[0] == 3.0);
    expect(xs[1] == 1.0);
    expect(xs[2] == 4.0);
    expect(xs[3] == 2.0);
    // Out-of-range percentiles clamp to the extremes.
    expect(percentile_f64(a, xs[0..4], 0.0 - 5.0) == 1.0);
    expect(percentile_f64(a, xs[0..4], 150.0) == 4.0);
}

test "percentile_f64: odd counts, degenerate inputs, median agreement" {
    var a: Allocator = c_allocator();
    var xs: [5]f64 = [5]f64{ 5.0, 3.0, 1.0, 4.0, 2.0 };
    expect(percentile_f64(a, xs[0..5], 0.0) == 1.0);
    expect(percentile_f64(a, xs[0..5], 25.0) == 2.0);    // rank 1 exactly
    expect(percentile_f64(a, xs[0..5], 50.0) == 3.0);    // rank 2 exactly
    expect(percentile_f64(a, xs[0..5], 75.0) == 4.0);    // rank 3 exactly
    expect(percentile_f64(a, xs[0..5], 100.0) == 5.0);
    // rank = 0.1 * 4 = 0.4 -> 1 + 0.4 * (2 - 1)
    expect(stats_near(percentile_f64(a, xs[0..5], 10.0), 1.4, 0.000000000000001));

    var one: [1]f64 = [1]f64{42.0};
    expect(percentile_f64(a, one[0..1], 0.0) == 42.0);   // n == 1: every p
    expect(percentile_f64(a, one[0..1], 37.5) == 42.0);
    expect(percentile_f64(a, one[0..1], 100.0) == 42.0);
    expect(percentile_f64(a, one[0..0], 50.0) == 0.0);   // empty -> 0.0

    var dup: [4]f64 = [4]f64{ 2.0, 2.0, 2.0, 2.0 };
    expect(percentile_f64(a, dup[0..4], 33.0) == 2.0);

    // p == 50 is the median: same data as i64 and as f64.
    var ev: [4]i64 = [4]i64{ 4, 1, 3, 2 };
    var evf: [4]f64 = [4]f64{ 4.0, 1.0, 3.0, 2.0 };
    expect(percentile_f64(a, evf[0..4], 50.0) == median_i64(a, ev[0..4]));
}

test "percentile_f64: 101 heap points make percentiles land on integers" {
    var a: Allocator = c_allocator();
    var xs: []f64 = alloc(a, f64, 101);
    var i: usize = 0;
    while (i < 101) : (i += 1) {
        xs[i] = @as(f64, 100 - i);              // 100.0 down to 0.0
    }
    // n - 1 == 100, so rank == p and every whole p is an exact order statistic.
    expect(percentile_f64(a, xs, 0.0) == 0.0);
    expect(percentile_f64(a, xs, 25.0) == 25.0);
    expect(percentile_f64(a, xs, 50.0) == 50.0);
    expect(percentile_f64(a, xs, 90.0) == 90.0);
    expect(percentile_f64(a, xs, 100.0) == 100.0);
    expect(xs[0] == 100.0);                     // input still descending
    expect(xs[100] == 0.0);
    var mm: MinMaxF64 = min_max_f64(xs);
    expect(mm.min == 0.0);
    expect(mm.max == 100.0);
    free(a, xs);
}

test "covariance_f64" {
    var xs: [5]f64 = [5]f64{ 1.0, 2.0, 3.0, 4.0, 5.0 };
    var ys: [5]f64 = [5]f64{ 2.0, 4.0, 6.0, 8.0, 10.0 };
    // means 3 and 6; sum of products of deviations 8+2+0+2+8 = 20; 20/4 = 5.
    expect(covariance_f64(xs[0..5], ys[0..5]) == 5.0);
    expect(covariance_f64(ys[0..5], xs[0..5]) == 5.0);      // symmetric

    var rev: [5]f64 = [5]f64{ 10.0, 8.0, 6.0, 4.0, 2.0 };
    expect(covariance_f64(xs[0..5], rev[0..5]) == 0.0 - 5.0);

    // cov(x, x) is the sample variance of x.
    expect(covariance_f64(xs[0..5], xs[0..5]) == variance_f64(xs[0..5]));
    expect(covariance_f64(xs[0..5], xs[0..5]) == 2.5);

    // A constant second sample has zero deviation everywhere.
    var flat: [5]f64 = [5]f64{ 1.0, 1.0, 1.0, 1.0, 1.0 };
    expect(covariance_f64(xs[0..5], flat[0..5]) == 0.0);

    // Mismatched lengths use the first min(len) pairs: {1,2} against {2,4}
    // has means 1.5 and 3, deviation products 0.5 + 0.5 = 1, over n-1 = 1.
    expect(covariance_f64(xs[0..5], ys[0..2]) == 1.0);
    expect(covariance_f64(xs[0..2], ys[0..5]) == 1.0);

    // Fewer than two pairs -> 0.0.
    expect(covariance_f64(xs[0..1], ys[0..1]) == 0.0);
    expect(covariance_f64(xs[0..0], ys[0..0]) == 0.0);
}

test "pearson_f64" {
    var xs: [5]f64 = [5]f64{ 1.0, 2.0, 3.0, 4.0, 5.0 };
    var ys: [5]f64 = [5]f64{ 2.0, 4.0, 6.0, 8.0, 10.0 };
    var r: f64 = pearson_f64(xs[0..5], ys[0..5]);
    expect(stats_near(r, 1.0, 0.000000000001));         // perfect positive
    expect(r <= 1.0);                                   // clamped

    var rev: [5]f64 = [5]f64{ 10.0, 8.0, 6.0, 4.0, 2.0 };
    var rn: f64 = pearson_f64(xs[0..5], rev[0..5]);
    expect(stats_near(rn, 0.0 - 1.0, 0.000000000001));  // perfect negative
    expect(rn >= 0.0 - 1.0);

    // Affine invariance: shifting/scaling either sample leaves r alone.
    var shifted: [5]f64 = [5]f64{ 102.0, 104.0, 106.0, 108.0, 110.0 };
    expect(stats_near(pearson_f64(xs[0..5], shifted[0..5]), 1.0, 0.000000000001));

    // A partly-ordered pair: means 3 and 3, sum of deviation products
    // 2+2+0+0+4 = 8, cov = 2, both variances 2.5, so r = 2 / 2.5 = 0.8.
    var zs: [5]f64 = [5]f64{ 2.0, 1.0, 4.0, 3.0, 5.0 };
    expect(covariance_f64(xs[0..5], zs[0..5]) == 2.0);
    expect(variance_f64(zs[0..5]) == 2.5);
    expect(stats_near(pearson_f64(xs[0..5], zs[0..5]), 0.8, 0.000000000001));
    expect(stats_near(pearson_f64(zs[0..5], xs[0..5]), 0.8, 0.000000000001));

    // r(x, x) == 1.
    expect(stats_near(pearson_f64(xs[0..5], xs[0..5]), 1.0, 0.000000000001));

    // Degenerate: a constant sample has no deviation, so r is reported 0.0
    // rather than dividing by zero; short inputs are 0.0 too.
    var flat: [5]f64 = [5]f64{ 1.0, 1.0, 1.0, 1.0, 1.0 };
    expect(pearson_f64(xs[0..5], flat[0..5]) == 0.0);
    expect(pearson_f64(flat[0..5], flat[0..5]) == 0.0);
    expect(pearson_f64(xs[0..1], ys[0..1]) == 0.0);
    expect(pearson_f64(xs[0..0], ys[0..0]) == 0.0);
}

test "a worked example end to end" {
    var a: Allocator = c_allocator();
    // Eight exam scores. Sum 400, so the mean is exactly 50.
    var s: [8]f64 = [8]f64{ 30.0, 40.0, 45.0, 50.0, 50.0, 55.0, 60.0, 70.0 };
    expect(sum_f64(s[0..8]) == 400.0);
    expect(mean_f64(s[0..8]) == 50.0);
    expect(percentile_f64(a, s[0..8], 50.0) == 50.0);   // rank 3.5 -> 50 + 0
    var mm: MinMaxF64 = min_max_f64(s[0..8]);
    expect(mm.min == 30.0);
    expect(mm.max == 70.0);
    expect(mm.range() == 40.0);
    // Deviations -20,-10,-5,0,0,5,10,20; squares 400+100+25+0+0+25+100+400
    // = 1050. Sample variance 1050/7 = 150 exactly; population 1050/8 =
    // 131.25.
    expect(variance_f64(s[0..8]) == 150.0);
    expect(variance_pop_f64(s[0..8]) == 131.25);
    // sqrt(150) = 12.2474487139158904909864203735294569598297374032833...
    expect(stats_near(stddev_f64(s[0..8]), 12.24744871391589, 0.00000000000001));

    // The same scores as integers: same mean, and a median between 50 and 50.
    var si: [8]i64 = [8]i64{ 30, 40, 45, 50, 50, 55, 60, 70 };
    expect(mean_i64(si[0..8]) == 50.0);
    expect(median_i64(a, si[0..8]) == 50.0);
    expect((mode_i64(a, si[0..8]) orelse 0) == 50);     // the only repeat
}
