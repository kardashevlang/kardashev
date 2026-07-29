// tests/std/bigint.ks — std bigint module: the `BigInt` sign-magnitude
// arbitrary-precision integer (from_i64 / from_str / to_str / add / sub / mul /
// divmod_small / cmp / eq / is_zero / signum / clone / abs / negated / to_i64 /
// deinit), the `BigDivMod` result pair and the BIGINT_* constants.
//
// Every expected value is hand-computed or a published constant (2^64, 2^128,
// 2^130, 20!, 21!, 25!, F(50), F(100), (10^20-1)^2, 111111111^2) — never a
// value produced by this implementation. Every allocation is released.
// Run with `kard test tests/std/bigint.ks`.

@import("std");

// Parse a literal the test itself controls: a null here would be a bug in the
// test, so unwrapping (which panics on null) is the right failure mode.
fn big(a: Allocator, s: []u8) BigInt {
    return BigInt.from_str(a, s).?;
}

// Does `x` render exactly as `want`? (Frees the rendered text.)
fn shows(a: Allocator, x: BigInt, want: []u8) bool {
    var s: []u8 = x.to_str(a);
    var r: bool = str_eq(s, want);
    free(a, s);
    return r;
}

// Does `from_str` reject `s`? (Releases the value if it wrongly parsed.)
fn rejects(a: Allocator, s: []u8) bool {
    if (BigInt.from_str(a, s)) |v| {
        v.deinit(a);
        return false;
    }
    return true;
}

test "module constants" {
    expect(BIGINT_BASE == 1000000000);
    expect(BIGINT_LIMB_DIGITS == 9);
    // 10^BIGINT_LIMB_DIGITS == BIGINT_BASE
    expect(ipow(10, 9) == BIGINT_BASE);
    // The divisor cap is the largest |d| with |d| * 10^9 - 1 <= i64 max.
    expect(BIGINT_MAX_SMALL == 9223372036);
    expect(BIGINT_MAX_SMALL * BIGINT_BASE - 1 == 9223372035999999999);
    expect(9223372035999999999 < 9223372036854775807);
}

test "from_i64 and to_str" {
    var a: Allocator = c_allocator();
    var z: BigInt = BigInt.from_i64(a, 0);
    expect(shows(a, z, "0"));
    expect(z.is_zero());
    expect(z.signum() == 0);
    expect(z.n == 1);
    expect(!z.neg);
    z.deinit(a);

    var one: BigInt = BigInt.from_i64(a, 1);
    expect(shows(a, one, "1"));
    expect(one.signum() == 1);
    one.deinit(a);

    var m1: BigInt = BigInt.from_i64(a, 0 - 1);
    expect(shows(a, m1, "-1"));
    expect(m1.signum() == 0 - 1);
    expect(m1.neg);
    m1.deinit(a);

    // one limb short of the radix, then exactly the radix (two limbs)
    var lo: BigInt = BigInt.from_i64(a, 999999999);
    expect(shows(a, lo, "999999999"));
    expect(lo.n == 1);
    lo.deinit(a);

    var base: BigInt = BigInt.from_i64(a, 1000000000);
    expect(shows(a, base, "1000000000"));
    expect(base.n == 2);
    base.deinit(a);

    var b1: BigInt = BigInt.from_i64(a, 1000000001);
    expect(shows(a, b1, "1000000001"));
    b1.deinit(a);

    var neg: BigInt = BigInt.from_i64(a, 0 - 1234567890123456789);
    expect(shows(a, neg, "-1234567890123456789"));
    neg.deinit(a);

    // i64 extremes: max, and min (whose magnitude has no positive i64)
    var mx: BigInt = BigInt.from_i64(a, 9223372036854775807);
    expect(shows(a, mx, "9223372036854775807"));
    expect(mx.n == 3);
    mx.deinit(a);

    var mn: BigInt = BigInt.from_i64(a, (0 - 9223372036854775807) - 1);
    expect(shows(a, mn, "-9223372036854775808"));
    expect(mn.neg);
    mn.deinit(a);
}

test "from_str normalizes and rejects" {
    var a: Allocator = c_allocator();
    // leading zeros dropped, '+' accepted, "-0" canonicalised to "0"
    var x: BigInt = big(a, "007");
    expect(shows(a, x, "7"));
    x.deinit(a);

    var p: BigInt = big(a, "+42");
    expect(shows(a, p, "42"));
    expect(!p.neg);
    p.deinit(a);

    var mz: BigInt = big(a, "-0");
    expect(shows(a, mz, "0"));
    expect(mz.is_zero());
    expect(!mz.neg);            // no "-0": the sign of zero is always false
    expect(mz.signum() == 0);
    mz.deinit(a);

    var mz2: BigInt = big(a, "-0000");
    expect(shows(a, mz2, "0"));
    expect(mz2.is_zero());
    mz2.deinit(a);

    var zpad: BigInt = big(a, "0000000000000000000000000000000000012345");
    expect(shows(a, zpad, "12345"));
    expect(zpad.n == 1);        // leading zero limbs trimmed too
    zpad.deinit(a);

    // a 30-digit value spans four limbs (9 + 9 + 9 + 3 digits)
    var big30: BigInt = big(a, "123456789012345678901234567890");
    expect(shows(a, big30, "123456789012345678901234567890"));
    expect(big30.n == 4);
    big30.deinit(a);

    // exact limb multiples: 9, 18 and 27 digits
    var d9: BigInt = big(a, "987654321");
    expect(d9.n == 1);
    d9.deinit(a);
    var d18: BigInt = big(a, "987654321987654321");
    expect(d18.n == 2);
    d18.deinit(a);
    var d27: BigInt = big(a, "987654321987654321987654321");
    expect(d27.n == 3);
    expect(shows(a, d27, "987654321987654321987654321"));
    d27.deinit(a);

    // rejected inputs allocate nothing
    expect(rejects(a, ""));
    expect(rejects(a, "-"));
    expect(rejects(a, "+"));
    expect(rejects(a, "--5"));
    expect(rejects(a, "+-5"));
    expect(rejects(a, "12a3"));
    expect(rejects(a, " 1"));
    expect(rejects(a, "1 "));
    expect(rejects(a, "1.5"));
    expect(rejects(a, "1e3"));
    expect(rejects(a, "1_000"));
    expect(rejects(a, "0x10"));
    expect(rejects(a, "5-"));
}

test "to_i64 range" {
    var a: Allocator = c_allocator();
    var mx: BigInt = big(a, "9223372036854775807");
    expect((mx.to_i64() orelse 0) == 9223372036854775807);
    mx.deinit(a);

    var over: BigInt = big(a, "9223372036854775808");        // i64 max + 1
    expect((over.to_i64() orelse 424242) == 424242);
    over.deinit(a);

    var mn: BigInt = big(a, "-9223372036854775808");
    expect((mn.to_i64() orelse 0) == (0 - 9223372036854775807) - 1);
    mn.deinit(a);

    var under: BigInt = big(a, "-9223372036854775809");      // i64 min - 1
    expect((under.to_i64() orelse 424242) == 424242);
    under.deinit(a);

    var huge: BigInt = big(a, "18446744073709551616");       // 2^64
    expect((huge.to_i64() orelse 424242) == 424242);
    huge.deinit(a);

    var z: BigInt = BigInt.from_i64(a, 0);
    expect((z.to_i64() orelse 424242) == 0);
    z.deinit(a);

    // round-trip a handful of i64 values through the limb representation
    var vs: [6]i64 = [6]i64{ 0 - 1000000000, 0 - 999999999, 0 - 1, 7, 1000000000, 999999999999999999 };
    var i: usize = 0;
    while (i < vs.len) : (i += 1) {
        var x: BigInt = BigInt.from_i64(a, vs[i]);
        expect((x.to_i64() orelse 424242) == vs[i]);
        x.deinit(a);
    }
}

test "add carries across limbs" {
    var a: Allocator = c_allocator();
    // 999999999 + 1 fills a limb exactly and opens a second one
    var x: BigInt = big(a, "999999999");
    var one: BigInt = BigInt.from_i64(a, 1);
    var s: BigInt = x.add(a, one);
    expect(shows(a, s, "1000000000"));
    expect(s.n == 2);
    x.deinit(a);
    s.deinit(a);

    // 999999999999999999 + 1 carries through two limbs
    var y: BigInt = big(a, "999999999999999999");
    var s2: BigInt = y.add(a, one);
    expect(shows(a, s2, "1000000000000000000"));
    y.deinit(a);
    s2.deinit(a);

    // 20 nines + 1 == 10^20
    var n20: BigInt = big(a, "99999999999999999999");
    var s3: BigInt = n20.add(a, one);
    expect(shows(a, s3, "100000000000000000000"));
    n20.deinit(a);
    s3.deinit(a);

    // 2^63 + 2^63 == 2^64 (both operands are past the i64 range)
    var h: BigInt = big(a, "9223372036854775808");
    var s4: BigInt = h.add(a, h);
    expect(shows(a, s4, "18446744073709551616"));
    h.deinit(a);
    s4.deinit(a);

    // mixed signs: -5 + 3, 5 + -3, -5 + -3, 5 + -5
    var m5: BigInt = BigInt.from_i64(a, 0 - 5);
    var p3: BigInt = BigInt.from_i64(a, 3);
    var m3: BigInt = BigInt.from_i64(a, 0 - 3);
    var p5: BigInt = BigInt.from_i64(a, 5);

    var r1: BigInt = m5.add(a, p3);
    expect(shows(a, r1, "-2"));
    var r2: BigInt = p5.add(a, m3);
    expect(shows(a, r2, "2"));
    var r3: BigInt = m5.add(a, m3);
    expect(shows(a, r3, "-8"));
    var r4: BigInt = p5.add(a, m5);
    expect(shows(a, r4, "0"));
    expect(r4.is_zero());
    expect(!r4.neg);            // cancellation yields canonical zero
    // adding zero is the identity, on both sides
    var r5: BigInt = m5.add(a, r4);
    expect(shows(a, r5, "-5"));
    var r6: BigInt = r4.add(a, m5);
    expect(shows(a, r6, "-5"));

    one.deinit(a);
    m5.deinit(a);
    p3.deinit(a);
    m3.deinit(a);
    p5.deinit(a);
    r1.deinit(a);
    r2.deinit(a);
    r3.deinit(a);
    r4.deinit(a);
    r5.deinit(a);
    r6.deinit(a);
}

test "sub borrows and crosses zero" {
    var a: Allocator = c_allocator();
    var one: BigInt = BigInt.from_i64(a, 1);

    // borrow that shrinks the limb count back to one
    var base: BigInt = big(a, "1000000000");
    var d1: BigInt = base.sub(a, one);
    expect(shows(a, d1, "999999999"));
    expect(d1.n == 1);
    base.deinit(a);
    d1.deinit(a);

    // borrow chain across four limbs: 10^27 - 1 == 27 nines
    var e27: BigInt = big(a, "1000000000000000000000000000");
    var d2: BigInt = e27.sub(a, one);
    expect(shows(a, d2, "999999999999999999999999999"));
    e27.deinit(a);
    d2.deinit(a);

    // 2^64 - 1
    var t64: BigInt = big(a, "18446744073709551616");
    var d3: BigInt = t64.sub(a, one);
    expect(shows(a, d3, "18446744073709551615"));
    d3.deinit(a);

    // crossing zero: 2^64 - (2^64 + 1) == -1, exactly
    var t64p1: BigInt = big(a, "18446744073709551617");
    var d4: BigInt = t64.sub(a, t64p1);
    expect(shows(a, d4, "-1"));
    expect(d4.neg);
    expect(d4.signum() == 0 - 1);
    d4.deinit(a);

    // 0 - 2^64
    var z: BigInt = BigInt.from_i64(a, 0);
    var d5: BigInt = z.sub(a, t64);
    expect(shows(a, d5, "-18446744073709551616"));
    d5.deinit(a);

    // x - x == canonical zero (positive, one limb)
    var d6: BigInt = t64.sub(a, t64);
    expect(d6.is_zero());
    expect(!d6.neg);
    expect(d6.signum() == 0);
    expect(shows(a, d6, "0"));
    d6.deinit(a);

    // small mixed signs: 3-5, -5-3, -5--3, 5--3
    var p3: BigInt = BigInt.from_i64(a, 3);
    var p5: BigInt = BigInt.from_i64(a, 5);
    var m3: BigInt = BigInt.from_i64(a, 0 - 3);
    var m5: BigInt = BigInt.from_i64(a, 0 - 5);
    var s1: BigInt = p3.sub(a, p5);
    expect(shows(a, s1, "-2"));
    var s2: BigInt = m5.sub(a, p3);
    expect(shows(a, s2, "-8"));
    var s3: BigInt = m5.sub(a, m3);
    expect(shows(a, s3, "-2"));
    var s4: BigInt = p5.sub(a, m3);
    expect(shows(a, s4, "8"));

    one.deinit(a);
    t64.deinit(a);
    t64p1.deinit(a);
    z.deinit(a);
    p3.deinit(a);
    p5.deinit(a);
    m3.deinit(a);
    m5.deinit(a);
    s1.deinit(a);
    s2.deinit(a);
    s3.deinit(a);
    s4.deinit(a);
}

test "mul: 2^64, 2^128, 2^130 and a 40-digit product" {
    var a: Allocator = c_allocator();
    // 2^32 squared == 2^64 == 18446744073709551616 (past the i64 range)
    var t32: BigInt = BigInt.from_i64(a, 4294967296);
    var t64: BigInt = t32.mul(a, t32);
    expect(shows(a, t64, "18446744073709551616"));

    // 2^64 squared == 2^128, the 39-digit UUID-space constant
    var t128: BigInt = t64.mul(a, t64);
    expect(shows(a, t128, "340282366920938463463374607431768211456"));

    // 2^128 * 4 == 2^130, 40 digits
    var four: BigInt = BigInt.from_i64(a, 4);
    var t130: BigInt = t128.mul(a, four);
    expect(shows(a, t130, "1361129467683753853853498429727072845824"));

    // (10^20 - 1)^2 == 10^40 - 2*10^20 + 1: a 40-digit product of 20-digit
    // factors (19 nines, an 8, 19 zeros, a 1).
    var n20: BigInt = big(a, "99999999999999999999");
    var sq: BigInt = n20.mul(a, n20);
    expect(shows(a, sq, "9999999999999999999800000000000000000001"));

    // the classic repunit square 111111111^2 == 12345678987654321
    var r9: BigInt = BigInt.from_i64(a, 111111111);
    var r9sq: BigInt = r9.mul(a, r9);
    expect(shows(a, r9sq, "12345678987654321"));

    // signs: (-6)*7, (-6)*(-7), 0 * anything
    var m6: BigInt = BigInt.from_i64(a, 0 - 6);
    var p7: BigInt = BigInt.from_i64(a, 7);
    var m7: BigInt = BigInt.from_i64(a, 0 - 7);
    var q1: BigInt = m6.mul(a, p7);
    expect(shows(a, q1, "-42"));
    var q2: BigInt = m6.mul(a, m7);
    expect(shows(a, q2, "42"));
    var z: BigInt = BigInt.from_i64(a, 0);
    var q3: BigInt = m7.mul(a, z);
    expect(shows(a, q3, "0"));
    expect(q3.is_zero());
    expect(!q3.neg);            // a zero product is canonically positive
    // multiplying by one is the identity even for huge values
    var one: BigInt = BigInt.from_i64(a, 1);
    var q4: BigInt = t130.mul(a, one);
    expect(q4.eq(t130));

    t32.deinit(a);
    t64.deinit(a);
    t128.deinit(a);
    four.deinit(a);
    t130.deinit(a);
    n20.deinit(a);
    sq.deinit(a);
    r9.deinit(a);
    r9sq.deinit(a);
    m6.deinit(a);
    p7.deinit(a);
    m7.deinit(a);
    q1.deinit(a);
    q2.deinit(a);
    z.deinit(a);
    q3.deinit(a);
    one.deinit(a);
    q4.deinit(a);
}

test "factorials 20!, 21! and 25!" {
    var a: Allocator = c_allocator();
    var f: BigInt = BigInt.from_i64(a, 1);
    var k: i64 = 2;
    while (k <= 25) : (k += 1) {
        var m: BigInt = BigInt.from_i64(a, k);
        var p: BigInt = f.mul(a, m);
        f.deinit(a);
        m.deinit(a);
        f = p;
        if (k == 10) {
            expect(shows(a, f, "3628800"));                     // 10!
        }
        if (k == 20) {
            expect(shows(a, f, "2432902008176640000"));         // 20!, the
            expect((f.to_i64() orelse 0) == 2432902008176640000); // largest in i64
        }
        if (k == 21) {
            expect(shows(a, f, "51090942171709440000"));        // 21! = 20! * 21
            expect((f.to_i64() orelse 424242) == 424242);       // past i64
        }
        if (k == 25) {
            expect(shows(a, f, "15511210043330985984000000"));  // 25!
        }
    }
    // 25! / 25 == 24!
    var dm: BigDivMod = f.divmod_small(a, 25);
    expect(dm.r == 0);
    expect(shows(a, dm.q, "620448401733239439360000"));
    dm.q.deinit(a);
    f.deinit(a);
}

test "fibonacci F(100) by repeated addition" {
    var a: Allocator = c_allocator();
    var f0: BigInt = BigInt.from_i64(a, 0);     // F(0)
    var f1: BigInt = BigInt.from_i64(a, 1);     // F(1)
    var i: i64 = 1;
    while (i < 100) : (i += 1) {
        // loop invariant at the top: f0 == F(i-1), f1 == F(i)
        if (i == 10) {
            expect(shows(a, f1, "55"));
        }
        if (i == 50) {
            expect(shows(a, f1, "12586269025"));
        }
        var nx: BigInt = f0.add(a, f1);
        f0.deinit(a);
        f0 = f1;
        f1 = nx;
    }
    expect(shows(a, f1, "354224848179261915075"));      // F(100)
    // F(100) - F(99) == F(98) == 135301852344706746049
    var f98: BigInt = f1.sub(a, f0);
    expect(shows(a, f98, "135301852344706746049"));
    f98.deinit(a);
    f0.deinit(a);
    f1.deinit(a);
}

test "divmod_small exact cases" {
    var a: Allocator = c_allocator();
    var t64: BigInt = big(a, "18446744073709551616");            // 2^64

    var h: BigDivMod = t64.divmod_small(a, 2);
    expect(h.r == 0);
    expect(shows(a, h.q, "9223372036854775808"));                // 2^63
    h.q.deinit(a);

    var t: BigDivMod = t64.divmod_small(a, 10);
    expect(t.r == 6);                                            // 2^64 ends in 6
    expect(shows(a, t.q, "1844674407370955161"));
    t.q.deinit(a);

    // dividing by the radix itself just drops the low limb
    var b: BigDivMod = t64.divmod_small(a, 1000000000);
    expect(b.r == 709551616);
    expect(shows(a, b.q, "18446744073"));
    b.q.deinit(a);

    // divisor one and minus one
    var u: BigDivMod = t64.divmod_small(a, 1);
    expect(u.r == 0);
    expect(u.q.eq(t64));
    u.q.deinit(a);
    var mu: BigDivMod = t64.divmod_small(a, 0 - 1);
    expect(mu.r == 0);
    expect(shows(a, mu.q, "-18446744073709551616"));
    mu.q.deinit(a);

    // dividend smaller than the divisor: quotient 0, remainder the dividend
    var seven: BigInt = BigInt.from_i64(a, 7);
    var s: BigDivMod = seven.divmod_small(a, 9);
    expect(s.r == 7);
    expect(s.q.is_zero());
    expect(shows(a, s.q, "0"));
    s.q.deinit(a);

    // zero dividend
    var z: BigInt = BigInt.from_i64(a, 0);
    var zs: BigDivMod = z.divmod_small(a, 7);
    expect(zs.r == 0);
    expect(zs.q.is_zero());
    expect(!zs.q.neg);
    zs.q.deinit(a);

    // the largest accepted divisor still divides exactly:
    // 9223372036 * 10^9 == 9223372036000000000
    var big1: BigInt = big(a, "9223372036000000000");
    var mm: BigDivMod = big1.divmod_small(a, BIGINT_MAX_SMALL);
    expect(mm.r == 0);
    expect(shows(a, mm.q, "1000000000"));
    mm.q.deinit(a);

    t64.deinit(a);
    seven.deinit(a);
    z.deinit(a);
    big1.deinit(a);
}

test "divmod_small sign conventions match i64 / and %" {
    var a: Allocator = c_allocator();
    // pin the machine semantics first: truncation toward zero, remainder
    // carrying the dividend's sign
    expect(7 / 2 == 3);
    expect(7 % 2 == 1);
    expect((0 - 7) / 2 == 0 - 3);
    expect((0 - 7) % 2 == 0 - 1);
    expect(7 / (0 - 2) == 0 - 3);
    expect(7 % (0 - 2) == 1);
    expect((0 - 7) / (0 - 2) == 3);
    expect((0 - 7) % (0 - 2) == 0 - 1);

    var p7: BigInt = BigInt.from_i64(a, 7);
    var m7: BigInt = BigInt.from_i64(a, 0 - 7);

    var d1: BigDivMod = p7.divmod_small(a, 2);
    expect(shows(a, d1.q, "3"));
    expect(d1.r == 1);
    d1.q.deinit(a);

    var d2: BigDivMod = m7.divmod_small(a, 2);
    expect(shows(a, d2.q, "-3"));
    expect(d2.r == 0 - 1);
    d2.q.deinit(a);

    var d3: BigDivMod = p7.divmod_small(a, 0 - 2);
    expect(shows(a, d3.q, "-3"));
    expect(d3.r == 1);
    d3.q.deinit(a);

    var d4: BigDivMod = m7.divmod_small(a, 0 - 2);
    expect(shows(a, d4.q, "3"));
    expect(d4.r == 0 - 1);
    d4.q.deinit(a);

    // an exact negative division leaves remainder 0 and no "-0" quotient
    var m6: BigInt = BigInt.from_i64(a, 0 - 6);
    var d5: BigDivMod = m6.divmod_small(a, 0 - 6);
    expect(shows(a, d5.q, "1"));
    expect(d5.r == 0);
    d5.q.deinit(a);
    var d6: BigDivMod = m6.divmod_small(a, 7);
    expect(d6.q.is_zero());
    expect(!d6.q.neg);          // the zero quotient is canonically positive
    expect(d6.r == 0 - 6);
    d6.q.deinit(a);

    p7.deinit(a);
    m7.deinit(a);
    m6.deinit(a);
}

test "cmp orders across signs and sizes" {
    var a: Allocator = c_allocator();
    var mbig: BigInt = big(a, "-18446744073709551616");
    var m1: BigInt = BigInt.from_i64(a, 0 - 1);
    var z: BigInt = BigInt.from_i64(a, 0);
    var p1: BigInt = BigInt.from_i64(a, 1);
    var pbig: BigInt = big(a, "18446744073709551616");
    var pbig2: BigInt = big(a, "18446744073709551617");

    expect(mbig.cmp(m1) == 0 - 1);
    expect(m1.cmp(z) == 0 - 1);
    expect(z.cmp(p1) == 0 - 1);
    expect(p1.cmp(pbig) == 0 - 1);
    expect(pbig.cmp(pbig2) == 0 - 1);
    expect(pbig2.cmp(pbig) == 1);
    expect(pbig.cmp(mbig) == 1);
    expect(mbig.cmp(pbig) == 0 - 1);
    expect(z.cmp(z) == 0);
    expect(pbig.cmp(pbig) == 0);
    expect(mbig.cmp(mbig) == 0);
    expect(pbig.eq(pbig));
    expect(!pbig.eq(pbig2));
    // equal magnitudes, opposite signs
    expect(mbig.cmp(pbig) == 0 - 1);
    // -0 never appears, so zero compares equal to itself only
    var mz: BigInt = big(a, "-0");
    expect(mz.cmp(z) == 0);
    expect(mz.eq(z));

    mbig.deinit(a);
    m1.deinit(a);
    z.deinit(a);
    p1.deinit(a);
    pbig.deinit(a);
    pbig2.deinit(a);
    mz.deinit(a);
}

test "clone, abs, negated and independent storage" {
    var a: Allocator = c_allocator();
    var x: BigInt = big(a, "-1361129467683753853853498429727072845824");
    var c: BigInt = x.clone(a);
    expect(c.eq(x));
    expect(c.n == x.n);
    expect(c.neg);
    // the clone owns separate storage: releasing the original leaves it intact
    x.deinit(a);
    expect(shows(a, c, "-1361129467683753853853498429727072845824"));

    var ab: BigInt = c.abs(a);
    expect(shows(a, ab, "1361129467683753853853498429727072845824"));
    expect(ab.signum() == 1);
    var ng: BigInt = ab.negated(a);
    expect(ng.eq(c));
    var ng2: BigInt = ng.negated(a);
    expect(ng2.eq(ab));

    // negating zero stays canonical zero
    var z: BigInt = BigInt.from_i64(a, 0);
    var nz: BigInt = z.negated(a);
    expect(nz.is_zero());
    expect(!nz.neg);
    expect(shows(a, nz, "0"));
    var az: BigInt = z.abs(a);
    expect(az.is_zero());
    expect(!az.neg);

    c.deinit(a);
    ab.deinit(a);
    ng.deinit(a);
    ng2.deinit(a);
    z.deinit(a);
    nz.deinit(a);
    az.deinit(a);
}

test "property: from_str/to_str round-trip, and a - b == -(b - a)" {
    var a: Allocator = c_allocator();
    var table: []u8 = "0 1 -1 8 -9 999999999 1000000000 -1000000000 1000000001 123456789012345678901234567890 18446744073709551616 -18446744073709551616 1361129467683753853853498429727072845824 9223372036854775807 -9223372036854775808";
    var b: BigInt = big(a, "1000000000");
    var it: Splitter = split_init(table, 32);      // ' '
    while (it.next()) {
        var f: []u8 = it.current();
        var x: BigInt = big(a, f);
        expect(shows(a, x, f));                    // canonical text round-trips
        var d1: BigInt = x.sub(a, b);
        var d2: BigInt = b.sub(a, x);
        var nd2: BigInt = d2.negated(a);
        expect(d1.eq(nd2));                        // a - b == -(b - a)
        // and (x - b) + b == x
        var back: BigInt = d1.add(a, b);
        expect(back.eq(x));
        expect(d1.signum() == x.cmp(b));           // sign(x - b) == cmp(x, b)
        x.deinit(a);
        d1.deinit(a);
        d2.deinit(a);
        nd2.deinit(a);
        back.deinit(a);
    }
    b.deinit(a);
}

test "property: commutative, distributive and add/sub inverse" {
    var a: Allocator = c_allocator();
    var vs: [5]i64 = [5]i64{ 0 - 1000000001, 0 - 7, 0, 5, 999999999999 };
    var i: usize = 0;
    while (i < vs.len) : (i += 1) {
        var j: usize = 0;
        while (j < vs.len) : (j += 1) {
            var x: BigInt = BigInt.from_i64(a, vs[i]);
            var y: BigInt = BigInt.from_i64(a, vs[j]);
            var xy: BigInt = x.add(a, y);
            var yx: BigInt = y.add(a, x);
            expect(xy.eq(yx));                                  // a + b == b + a
            expect((xy.to_i64() orelse 424242) == vs[i] + vs[j]);
            var mxy: BigInt = x.mul(a, y);
            var myx: BigInt = y.mul(a, x);
            expect(mxy.eq(myx));                                // a * b == b * a
            var back: BigInt = xy.sub(a, y);
            expect(back.eq(x));                                 // (a + b) - b == a
            // sign of the product, and of the difference
            expect(mxy.signum() == @as(i32, sign(vs[i]) * sign(vs[j])));
            var d: BigInt = x.sub(a, y);
            expect(d.signum() == @as(i32, sign(vs[i] - vs[j])));
            var k: usize = 0;
            while (k < vs.len) : (k += 1) {
                var z: BigInt = BigInt.from_i64(a, vs[k]);
                var lhs: BigInt = xy.mul(a, z);                 // (a + b) * c
                var p1: BigInt = x.mul(a, z);
                var p2: BigInt = y.mul(a, z);
                var rhs: BigInt = p1.add(a, p2);                // a*c + b*c
                expect(lhs.eq(rhs));
                z.deinit(a);
                lhs.deinit(a);
                p1.deinit(a);
                p2.deinit(a);
                rhs.deinit(a);
            }
            x.deinit(a);
            y.deinit(a);
            xy.deinit(a);
            yx.deinit(a);
            mxy.deinit(a);
            myx.deinit(a);
            back.deinit(a);
            d.deinit(a);
        }
    }
}

test "property: divmod_small reconstructs the dividend" {
    var a: Allocator = c_allocator();
    var pos: BigInt = big(a, "1361129467683753853853498429727072845824");
    var neg: BigInt = pos.negated(a);
    var ds: [7]i64 = [7]i64{ 1, 2, 7, 10, 999999999, 1000000007, 9223372036 };
    var i: usize = 0;
    while (i < ds.len) : (i += 1) {
        var j: i64 = 0;
        while (j < 4) : (j += 1) {
            var d: i64 = ds[i];
            if (j % 2 == 1) {
                d = 0 - d;
            }
            var src: BigInt = pos;      // a shared view: never released here
            if (j >= 2) {
                src = neg;
            }
            var dm: BigDivMod = src.divmod_small(a, d);
            var dv: BigInt = BigInt.from_i64(a, d);
            var qd: BigInt = dm.q.mul(a, dv);
            var rr: BigInt = BigInt.from_i64(a, dm.r);
            var back: BigInt = qd.add(a, rr);
            expect(back.eq(src));                       // q * d + r == n
            expect(iabs64(dm.r) < iabs64(d));           // |r| < |d|
            if (dm.r != 0) {
                expect((dm.r < 0) == src.neg);          // r takes n's sign
            }
            dm.q.deinit(a);
            dv.deinit(a);
            qd.deinit(a);
            rr.deinit(a);
            back.deinit(a);
        }
    }
    pos.deinit(a);
    neg.deinit(a);
}
