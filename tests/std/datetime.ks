// tests/std/datetime.ks — std datetime module: proleptic-Gregorian civil date
// arithmetic on i64 (is_leap_year, days_in_month/year, is_valid_date,
// days_from_civil / civil_from_days, day_of_week, day_of_year,
// date_diff_days, date_cmp, iso_weekday / iso_week_of_year / iso_week_year,
// weekday_name / month_name, fmt_iso_date, parse_iso_date, add_days /
// add_months / add_years and the CivilDate / ParsedDate structs).
//
// Every expected value is hand-computed from independent anchors — the epoch
// (1970-01-01, a Thursday), the 146097-day 400-year cycle, the Unix seconds
// of 1900-01-01 (-2208988800 -> day -25567) and of 0001-01-01
// (-62135596800 -> day -719162, a Monday) — never read back out of this
// implementation. Pre-1970 and pre-year-1 dates are covered throughout.
// Run with `kard test tests/std/datetime.ks`.

@import("std");

test "is_leap_year: divisible by 4, except centuries, except 400s" {
    expect(is_leap_year(2024));
    expect(is_leap_year(2020));
    expect(is_leap_year(1996));
    expect(!is_leap_year(2023));
    expect(!is_leap_year(2025));
    expect(!is_leap_year(2100));         // century, not a multiple of 400
    expect(!is_leap_year(1900));
    expect(!is_leap_year(1800));
    expect(!is_leap_year(1700));
    expect(is_leap_year(1600));          // multiple of 400
    expect(is_leap_year(2000));
    expect(is_leap_year(2400));
    // Proleptic / astronomical years: 0 is 1 BC, -1 is 2 BC.
    expect(is_leap_year(0));             // 0 % 400 == 0
    expect(is_leap_year(0 - 4));
    expect(is_leap_year(0 - 400));
    expect(!is_leap_year(0 - 100));
    expect(!is_leap_year(0 - 1));
    expect(!is_leap_year(0 - 300));
}

test "days_in_month: the twelve lengths, February, out-of-range months" {
    expect(days_in_month(2023, 1) == 31);
    expect(days_in_month(2023, 2) == 28);
    expect(days_in_month(2023, 3) == 31);
    expect(days_in_month(2023, 4) == 30);
    expect(days_in_month(2023, 5) == 31);
    expect(days_in_month(2023, 6) == 30);
    expect(days_in_month(2023, 7) == 31);
    expect(days_in_month(2023, 8) == 31);
    expect(days_in_month(2023, 9) == 30);
    expect(days_in_month(2023, 10) == 31);
    expect(days_in_month(2023, 11) == 30);
    expect(days_in_month(2023, 12) == 31);
    expect(days_in_month(2024, 2) == 29);        // leap
    expect(days_in_month(1900, 2) == 28);        // century, not leap
    expect(days_in_month(2000, 2) == 29);        // multiple of 400
    expect(days_in_month(0, 2) == 29);           // year 0 is leap
    expect(days_in_month(0 - 1, 2) == 28);
    expect(days_in_month(2023, 0) == 0);         // out of range -> 0
    expect(days_in_month(2023, 13) == 0);
    expect(days_in_month(2023, 0 - 1) == 0);
    // The twelve lengths sum to the year length.
    var total: i64 = 0;
    var m: i64 = 1;
    while (m <= 12) : (m += 1) {
        total += days_in_month(2023, m);
    }
    expect(total == 365);
    var total_leap: i64 = 0;
    var m2: i64 = 1;
    while (m2 <= 12) : (m2 += 1) {
        total_leap += days_in_month(2024, m2);
    }
    expect(total_leap == 366);
}

test "days_in_year and is_valid_date" {
    expect(days_in_year(2023) == 365);
    expect(days_in_year(2024) == 366);
    expect(days_in_year(1900) == 365);
    expect(days_in_year(2000) == 366);
    expect(days_in_year(0) == 366);
    expect(days_in_year(0 - 1) == 365);

    expect(is_valid_date(1970, 1, 1));
    expect(is_valid_date(2024, 2, 29));
    expect(!is_valid_date(2023, 2, 29));
    expect(is_valid_date(2023, 2, 28));
    expect(!is_valid_date(2023, 4, 31));
    expect(is_valid_date(2023, 4, 30));
    expect(!is_valid_date(2023, 1, 0));
    expect(!is_valid_date(2023, 1, 32));
    expect(!is_valid_date(2023, 0, 15));
    expect(!is_valid_date(2023, 13, 15));
    expect(!is_valid_date(2023, 1, 0 - 5));
    expect(is_valid_date(0, 2, 29));             // year 0 is leap
    expect(!is_valid_date(0 - 1, 2, 29));
    expect(is_valid_date(0 - 44, 3, 15));
}

test "days_from_civil: epoch neighbourhood" {
    expect(days_from_civil(1970, 1, 1) == 0);
    expect(days_from_civil(1970, 1, 2) == 1);
    expect(days_from_civil(1970, 1, 31) == 30);
    expect(days_from_civil(1970, 2, 1) == 31);
    expect(days_from_civil(1970, 3, 1) == 59);   // 31 + 28
    expect(days_from_civil(1970, 12, 31) == 364);
    expect(days_from_civil(1971, 1, 1) == 365);
    expect(days_from_civil(1969, 12, 31) == 0 - 1);
    expect(days_from_civil(1969, 12, 1) == 0 - 31);
    expect(days_from_civil(1969, 1, 1) == 0 - 365);
    // Apollo 11 landed on 1969-07-20: 164 days remain to 1969-12-31.
    expect(days_from_civil(1969, 7, 20) == 0 - 165);
}

test "days_from_civil: independently anchored far dates" {
    // 2000-01-01: 30 years * 365 + 7 leap days (1972..1996).
    expect(days_from_civil(2000, 1, 1) == 10957);
    // + 31 (January) + 29 (February 2000 is leap).
    expect(days_from_civil(2000, 3, 1) == 11017);
    expect(days_from_civil(2001, 1, 1) == 11323);        // 2000 has 366 days
    // 2024-01-01: 54 years * 365 + 13 leap days (1972..2020).
    expect(days_from_civil(2024, 1, 1) == 19723);
    expect(days_from_civil(2024, 2, 29) == 19782);       // + 31 + 28
    expect(days_from_civil(2024, 12, 31) == 20088);      // + 365 (leap year)
    // 2026-01-01: 56 years * 365 + 14 leap days (1972..2024).
    expect(days_from_civil(2026, 1, 1) == 20454);
    // 1900-01-01 is Unix -2208988800 s == -25567 days exactly.
    expect(days_from_civil(1900, 1, 1) == 0 - 25567);
    // 1600-01-01 == 2000-01-01 minus one 400-year cycle of 146097 days.
    expect(days_from_civil(1600, 1, 1) == 0 - 135140);
    expect(days_from_civil(1570, 1, 1) == 0 - 146097);
    // 0000-01-01 == 1600-01-01 minus four 400-year cycles.
    expect(days_from_civil(0, 1, 1) == 0 - 719528);
    // 0000-03-01 == the algorithm's own shift constant, +60 days (year 0 is leap).
    expect(days_from_civil(0, 3, 1) == 0 - 719468);
    // 0001-01-01 is Unix -62135596800 s == -719162 days (0000 has 366 days).
    expect(days_from_civil(1, 1, 1) == 0 - 719162);
    expect(days_from_civil(0 - 1, 12, 31) == 0 - 719529);
}

test "days_from_civil: 400-year cycle is exactly 146097 days" {
    expect(days_from_civil(2400, 1, 1) - days_from_civil(2000, 1, 1) == 146097);
    expect(days_from_civil(2000, 1, 1) - days_from_civil(1600, 1, 1) == 146097);
    expect(days_from_civil(400, 6, 15) - days_from_civil(0, 6, 15) == 146097);
    expect(days_from_civil(0, 6, 15) - days_from_civil(0 - 400, 6, 15) == 146097);
    expect(days_from_civil(0 - 400, 2, 29) - days_from_civil(0 - 800, 2, 29) == 146097);
    // A 4-year span with one leap day is 1461 days; a 100-year span 36524.
    expect(days_from_civil(2004, 1, 1) - days_from_civil(2000, 1, 1) == 1461);
    expect(days_from_civil(2000, 1, 1) - days_from_civil(1900, 1, 1) == 36524);
    // A day past the month end simply continues into the next month.
    expect(days_from_civil(2024, 1, 32) == days_from_civil(2024, 2, 1));
    expect(days_from_civil(2023, 2, 29) == days_from_civil(2023, 3, 1));
}

test "days_from_civil advances by exactly one day, across leap boundaries" {
    // Walk 1899-12-01 .. 1901-01-31 day by day (crossing the non-leap
    // century 1900); each step must be exactly +1. The span is 30 days left
    // in December 1899, plus 365 days of 1900, plus 31 days of January 1901
    // == 426 steps.
    var prev: i64 = days_from_civil(1899, 12, 1);
    var y: i64 = 1899;
    var m: i64 = 12;
    var d: i64 = 1;
    var steps: i64 = 0;
    while (steps < 426) : (steps += 1) {
        d += 1;
        if (d > days_in_month(y, m)) {
            d = 1;
            m += 1;
            if (m > 12) {
                m = 1;
                y += 1;
            }
        }
        var cur: i64 = days_from_civil(y, m, d);
        expect(cur == prev + 1);
        prev = cur;
    }
    expect(y == 1901);
    expect(m == 1);
    expect(d == 31);
    // 1900 was not a leap year: 1900-02-28 is followed by 1900-03-01.
    expect(days_from_civil(1900, 3, 1) - days_from_civil(1900, 2, 28) == 1);
    // 2024 was: 2024-02-28 is followed by 2024-02-29.
    expect(days_from_civil(2024, 2, 29) - days_from_civil(2024, 2, 28) == 1);
}

test "civil_from_days: named days, including before the epoch" {
    var a: CivilDate = civil_from_days(0);
    expect(a.y == 1970);
    expect(a.m == 1);
    expect(a.d == 1);
    var b: CivilDate = civil_from_days(0 - 1);
    expect(b.y == 1969);
    expect(b.m == 12);
    expect(b.d == 31);
    var c: CivilDate = civil_from_days(59);
    expect(c.y == 1970);
    expect(c.m == 3);
    expect(c.d == 1);
    var e: CivilDate = civil_from_days(11017);
    expect(e.y == 2000);
    expect(e.m == 3);
    expect(e.d == 1);
    var f: CivilDate = civil_from_days(19782);
    expect(f.y == 2024);
    expect(f.m == 2);
    expect(f.d == 29);
    var g: CivilDate = civil_from_days(0 - 25567);
    expect(g.y == 1900);
    expect(g.m == 1);
    expect(g.d == 1);
    var h: CivilDate = civil_from_days(0 - 719468);
    expect(h.y == 0);
    expect(h.m == 3);
    expect(h.d == 1);
    var i: CivilDate = civil_from_days(0 - 719528);
    expect(i.y == 0);
    expect(i.m == 1);
    expect(i.d == 1);
    var j: CivilDate = civil_from_days(0 - 719162);
    expect(j.y == 1);
    expect(j.m == 1);
    expect(j.d == 1);
    var k: CivilDate = civil_from_days(0 - 719529);
    expect(k.y == 0 - 1);
    expect(k.m == 12);
    expect(k.d == 31);
    var l: CivilDate = civil_from_days(0 - 146097);
    expect(l.y == 1570);
    expect(l.m == 1);
    expect(l.d == 1);
}

test "civil_from_days / days_from_civil round-trip over 1600 years" {
    // Every 1163rd day from -300000 (year ~1148) to +300000 (year ~2791):
    // the pair must be an exact inverse, the field ranges must hold, and the
    // day must be a real calendar day.
    var z: i64 = 0 - 300000;
    while (z <= 300000) : (z += 1163) {
        var c: CivilDate = civil_from_days(z);
        expect(c.m >= 1 and c.m <= 12);
        expect(c.d >= 1);
        expect(c.d <= days_in_month(c.y, c.m));
        expect(is_valid_date(c.y, c.m, c.d));
        expect(days_from_civil(c.y, c.m, c.d) == z);
    }
    // A dense sweep across the year-0 / year-1 boundary and the epoch.
    var w: i64 = 0 - 719560;
    while (w <= 0 - 719120) : (w += 1) {
        var q: CivilDate = civil_from_days(w);
        expect(days_from_civil(q.y, q.m, q.d) == w);
    }
    var u: i64 = 0 - 400;
    while (u <= 400) : (u += 1) {
        var p: CivilDate = civil_from_days(u);
        expect(days_from_civil(p.y, p.m, p.d) == u);
    }
}

test "day_of_week: 0 = Sunday, anchored on known weekdays" {
    expect(day_of_week(1970, 1, 1) == 4);            // Thursday (the epoch)
    expect(day_of_week(1970, 1, 2) == 5);            // Friday
    expect(day_of_week(1970, 1, 3) == 6);            // Saturday
    expect(day_of_week(1970, 1, 4) == 0);            // Sunday
    expect(day_of_week(1969, 12, 31) == 3);          // Wednesday
    expect(day_of_week(1969, 7, 20) == 0);           // Apollo 11: a Sunday
    expect(day_of_week(2000, 1, 1) == 6);            // Saturday
    expect(day_of_week(2000, 3, 1) == 3);            // Wednesday
    expect(day_of_week(1900, 1, 1) == 1);            // Monday
    expect(day_of_week(2024, 1, 1) == 1);            // Monday
    expect(day_of_week(2024, 2, 29) == 4);           // Thursday
    expect(day_of_week(2026, 1, 1) == 4);            // Thursday
    expect(day_of_week(1, 1, 1) == 1);               // Monday (Rata Die day 1)
    expect(day_of_week(0, 1, 1) == 6);               // Saturday (366 days earlier)
    // The weekday cycles with period 7 in both directions, always in 0..6.
    var z: i64 = 0 - 30;
    while (z <= 30) : (z += 1) {
        var c: CivilDate = civil_from_days(z);
        var w: i64 = day_of_week(c.y, c.m, c.d);
        expect(w >= 0 and w <= 6);
        expect(w == mod_floor(z + 4, 7));
        var c7: CivilDate = civil_from_days(z + 7);
        expect(day_of_week(c7.y, c7.m, c7.d) == w);
    }
    // 400 Gregorian years are a whole number of weeks (146097 = 7 * 20871).
    expect(day_of_week(2400, 5, 17) == day_of_week(2000, 5, 17));
}

test "day_of_year" {
    expect(day_of_year(1970, 1, 1) == 1);
    expect(day_of_year(1970, 2, 1) == 32);
    expect(day_of_year(1970, 12, 31) == 365);
    expect(day_of_year(2024, 12, 31) == 366);        // leap year
    expect(day_of_year(2024, 2, 29) == 60);
    expect(day_of_year(2024, 3, 1) == 61);
    expect(day_of_year(2023, 3, 1) == 60);           // common year
    expect(day_of_year(1900, 3, 1) == 60);           // 1900 is not leap
    expect(day_of_year(2000, 3, 1) == 61);           // 2000 is leap
    // 2026-07-29: 31+28+31+30+31+30 = 181 days through June, + 29.
    expect(day_of_year(2026, 7, 29) == 210);
    expect(day_of_year(0, 12, 31) == 366);           // year 0 is leap
    expect(day_of_year(0 - 1, 12, 31) == 365);
    // The last day of the year always equals the year length.
    var y: i64 = 1996;
    while (y <= 2005) : (y += 1) {
        expect(day_of_year(y, 12, 31) == days_in_year(y));
        expect(day_of_year(y, 1, 1) == 1);
    }
}

test "date_diff_days: signed distance from the first date to the second" {
    expect(date_diff_days(1970, 1, 1, 1970, 1, 2) == 1);
    expect(date_diff_days(1970, 1, 2, 1970, 1, 1) == 0 - 1);
    expect(date_diff_days(1970, 1, 1, 1970, 1, 1) == 0);
    expect(date_diff_days(1970, 1, 1, 2000, 1, 1) == 10957);
    expect(date_diff_days(2000, 1, 1, 1970, 1, 1) == 0 - 10957);
    expect(date_diff_days(1969, 12, 31, 1970, 1, 1) == 1);
    expect(date_diff_days(2024, 2, 1, 2024, 3, 1) == 29);      // leap February
    expect(date_diff_days(2023, 2, 1, 2023, 3, 1) == 28);
    expect(date_diff_days(2023, 1, 1, 2024, 1, 1) == 365);
    expect(date_diff_days(2024, 1, 1, 2025, 1, 1) == 366);
    expect(date_diff_days(0, 1, 1, 1970, 1, 1) == 719528);
    expect(date_diff_days(0 - 44, 3, 15, 0 - 44, 3, 15) == 0);
    // It is exactly the shift add_days needs.
    var n: i64 = date_diff_days(1899, 5, 6, 2031, 11, 2);
    var c: CivilDate = add_days(1899, 5, 6, n);
    expect(c.y == 2031);
    expect(c.m == 11);
    expect(c.d == 2);
}

test "add_days: forward, backward and across every kind of boundary" {
    var a: CivilDate = add_days(2024, 2, 28, 1);
    expect(a.y == 2024 and a.m == 2 and a.d == 29);
    var b: CivilDate = add_days(2024, 2, 28, 2);
    expect(b.y == 2024 and b.m == 3 and b.d == 1);
    var c: CivilDate = add_days(2023, 2, 28, 1);          // no leap day
    expect(c.y == 2023 and c.m == 3 and c.d == 1);
    var d: CivilDate = add_days(2024, 12, 31, 1);
    expect(d.y == 2025 and d.m == 1 and d.d == 1);
    var e: CivilDate = add_days(1970, 1, 1, 0 - 1);
    expect(e.y == 1969 and e.m == 12 and e.d == 31);
    var f: CivilDate = add_days(1970, 1, 1, 0);
    expect(f.y == 1970 and f.m == 1 and f.d == 1);
    var g: CivilDate = add_days(2000, 1, 1, 146097);      // one full cycle
    expect(g.y == 2400 and g.m == 1 and g.d == 1);
    var h: CivilDate = add_days(2000, 1, 1, 0 - 146097);
    expect(h.y == 1600 and h.m == 1 and h.d == 1);
    var i: CivilDate = add_days(1, 1, 1, 0 - 1);          // into year 0
    expect(i.y == 0 and i.m == 12 and i.d == 31);
    var j: CivilDate = add_days(0, 1, 1, 0 - 1);          // into year -1
    expect(j.y == 0 - 1 and j.m == 12 and j.d == 31);
    var k: CivilDate = add_days(0, 2, 28, 1);             // year 0 is leap
    expect(k.y == 0 and k.m == 2 and k.d == 29);
    var l: CivilDate = add_days(1900, 2, 28, 1);          // 1900 is not
    expect(l.y == 1900 and l.m == 3 and l.d == 1);
    // Adding then subtracting the same span is the identity.
    var m: CivilDate = add_days(1871, 9, 3, 55555);
    var n: CivilDate = add_days(m.y, m.m, m.d, 0 - 55555);
    expect(n.y == 1871 and n.m == 9 and n.d == 3);
}

test "add_months: day clamped to the end of the target month" {
    var a: CivilDate = add_months(2023, 1, 31, 1);
    expect(a.y == 2023 and a.m == 2 and a.d == 28);       // clamped
    var b: CivilDate = add_months(2024, 1, 31, 1);
    expect(b.y == 2024 and b.m == 2 and b.d == 29);       // leap February
    var c: CivilDate = add_months(2024, 1, 31, 2);
    expect(c.y == 2024 and c.m == 3 and c.d == 31);       // no clamping needed
    var d: CivilDate = add_months(2024, 5, 31, 1);
    expect(d.y == 2024 and d.m == 6 and d.d == 30);       // June has 30 days
    var e: CivilDate = add_months(2024, 12, 15, 1);
    expect(e.y == 2025 and e.m == 1 and e.d == 15);       // year rolls over
    var f: CivilDate = add_months(2024, 1, 15, 0 - 1);
    expect(f.y == 2023 and f.m == 12 and f.d == 15);      // and back
    var g: CivilDate = add_months(2024, 3, 31, 0 - 1);
    expect(g.y == 2024 and g.m == 2 and g.d == 29);
    var h: CivilDate = add_months(2024, 2, 29, 12);
    expect(h.y == 2025 and h.m == 2 and h.d == 28);
    var i: CivilDate = add_months(2024, 6, 15, 0);
    expect(i.y == 2024 and i.m == 6 and i.d == 15);
    var j: CivilDate = add_months(1970, 1, 1, 0 - 1);
    expect(j.y == 1969 and j.m == 12 and j.d == 1);
    var k: CivilDate = add_months(0, 1, 31, 0 - 1);       // into year -1
    expect(k.y == 0 - 1 and k.m == 12 and k.d == 31);
    var l: CivilDate = add_months(0, 1, 15, 0 - 14);      // 14 months back
    expect(l.y == 0 - 2 and l.m == 11 and l.d == 15);
    var m: CivilDate = add_months(2024, 1, 15, 24);
    expect(m.y == 2026 and m.m == 1 and m.d == 15);
    // Twelve single-month steps from any January 15 land on the next one.
    var cur: CivilDate = CivilDate{ .y = 2023, .m = 1, .d = 15 };
    var s: i64 = 0;
    while (s < 12) : (s += 1) {
        cur = add_months(cur.y, cur.m, cur.d, 1);
    }
    expect(cur.y == 2024 and cur.m == 1 and cur.d == 15);
}

test "add_years: February 29 clamps into common years" {
    var a: CivilDate = add_years(2024, 2, 29, 1);
    expect(a.y == 2025 and a.m == 2 and a.d == 28);
    var b: CivilDate = add_years(2024, 2, 29, 4);
    expect(b.y == 2028 and b.m == 2 and b.d == 29);
    var c: CivilDate = add_years(2024, 7, 4, 0 - 1);
    expect(c.y == 2023 and c.m == 7 and c.d == 4);
    var d: CivilDate = add_years(2000, 1, 1, 0 - 100);
    expect(d.y == 1900 and d.m == 1 and d.d == 1);
    var e: CivilDate = add_years(1900, 2, 28, 0);
    expect(e.y == 1900 and e.m == 2 and e.d == 28);
    var f: CivilDate = add_years(2000, 2, 29, 0 - 100);   // 1900 is not leap
    expect(f.y == 1900 and f.m == 2 and f.d == 28);
    var g: CivilDate = add_years(1, 3, 15, 0 - 2);        // into year -1
    expect(g.y == 0 - 1 and g.m == 3 and g.d == 15);
}

test "date_cmp: chronological ordering" {
    expect(date_cmp(1970, 1, 1, 1970, 1, 1) == 0);
    expect(date_cmp(1970, 1, 1, 1970, 1, 2) == 0 - 1);
    expect(date_cmp(1970, 1, 2, 1970, 1, 1) == 1);
    expect(date_cmp(1970, 1, 31, 1970, 2, 1) == 0 - 1);
    expect(date_cmp(1969, 12, 31, 1970, 1, 1) == 0 - 1);
    expect(date_cmp(2024, 6, 1, 1970, 1, 1) == 1);
    expect(date_cmp(0 - 44, 3, 15, 0 - 43, 1, 1) == 0 - 1);   // -44 is earlier
    expect(date_cmp(0, 1, 1, 0 - 1, 12, 31) == 1);
    // Agrees with the sign of the day distance.
    expect(date_cmp(1899, 5, 6, 2031, 11, 2) == sign(date_diff_days(2031, 11, 2, 1899, 5, 6)));
    expect(date_cmp(2031, 11, 2, 1899, 5, 6) == sign(date_diff_days(1899, 5, 6, 2031, 11, 2)));
}

test "iso_weekday and the ISO week numbering" {
    // Monday 1 .. Sunday 7.
    expect(iso_weekday(1970, 1, 1) == 4);            // Thursday
    expect(iso_weekday(1970, 1, 4) == 7);            // Sunday
    expect(iso_weekday(1970, 1, 5) == 1);            // Monday
    expect(iso_weekday(2024, 1, 1) == 1);            // Monday
    expect(iso_weekday(1969, 7, 20) == 7);           // Sunday
    // 1970-01-01 was a Thursday, so it is 1970-W01.
    expect(iso_week_of_year(1970, 1, 1) == 1);
    expect(iso_week_year(1970, 1, 1) == 1970);
    // 2021-01-01 was a Friday: it belongs to 2020-W53 (2020 started on a
    // Wednesday and was leap, so it has 53 ISO weeks).
    expect(iso_week_of_year(2021, 1, 1) == 53);
    expect(iso_week_year(2021, 1, 1) == 2020);
    expect(iso_week_of_year(2020, 12, 31) == 53);    // Thursday, still W53
    expect(iso_week_year(2020, 12, 31) == 2020);
    // 2019-12-30 was a Monday and 2019 has only 52 ISO weeks: 2020-W01.
    expect(iso_week_of_year(2019, 12, 30) == 1);
    expect(iso_week_year(2019, 12, 30) == 2020);
    // 2000-01-01 was a Saturday: the tail of 1999-W52.
    expect(iso_week_of_year(2000, 1, 1) == 52);
    expect(iso_week_year(2000, 1, 1) == 1999);
    // 2016-01-01 was a Friday and 2015 started on a Thursday (53 weeks).
    expect(iso_week_of_year(2016, 1, 1) == 53);
    expect(iso_week_year(2016, 1, 1) == 2015);
    // 2024-01-01 was a Monday: week 1 starts exactly on January 1, so
    // February 29 (day 60) falls in week 9.
    expect(iso_week_of_year(2024, 1, 1) == 1);
    expect(iso_week_year(2024, 1, 1) == 2024);
    expect(iso_week_of_year(2024, 2, 29) == 9);
    expect(iso_week_year(2024, 2, 29) == 2024);
    // 2026-01-01 is a Thursday (week 1), and 2026-07-29 is a Wednesday of
    // week 31 (day 210: (210 - 3 + 10) / 7 == 31).
    expect(iso_week_of_year(2026, 1, 1) == 1);
    expect(iso_week_of_year(2026, 7, 29) == 31);
    expect(iso_week_year(2026, 7, 29) == 2026);
    // Structural: every day of 2020 and of 2023 lands in a week of 1..53,
    // the week number never decreases within a Monday-to-Sunday block, and
    // all seven days of one ISO week share a week number and year.
    var z: i64 = days_from_civil(2019, 12, 30);      // a Monday
    var wk: i64 = iso_week_of_year(2019, 12, 30);
    var wy: i64 = iso_week_year(2019, 12, 30);
    var k: i64 = 0;
    while (k < 7) : (k += 1) {
        var c: CivilDate = civil_from_days(z + k);
        expect(iso_weekday(c.y, c.m, c.d) == k + 1);
        expect(iso_week_of_year(c.y, c.m, c.d) == wk);
        expect(iso_week_year(c.y, c.m, c.d) == wy);
    }
    var t: i64 = days_from_civil(2023, 1, 1);
    while (t <= days_from_civil(2023, 12, 31)) : (t += 1) {
        var d: CivilDate = civil_from_days(t);
        var w: i64 = iso_week_of_year(d.y, d.m, d.d);
        expect(w >= 1 and w <= 53);
        var yy: i64 = iso_week_year(d.y, d.m, d.d);
        expect(yy >= 2022 and yy <= 2024);
    }
}

test "weekday_name and month_name" {
    expect(str_eq(weekday_name(0), "Sunday"));
    expect(str_eq(weekday_name(1), "Monday"));
    expect(str_eq(weekday_name(2), "Tuesday"));
    expect(str_eq(weekday_name(3), "Wednesday"));
    expect(str_eq(weekday_name(4), "Thursday"));
    expect(str_eq(weekday_name(5), "Friday"));
    expect(str_eq(weekday_name(6), "Saturday"));
    expect(str_eq(weekday_name(7), ""));
    expect(str_eq(weekday_name(0 - 1), ""));
    expect(str_eq(weekday_name(day_of_week(1970, 1, 1)), "Thursday"));
    expect(str_eq(weekday_name(day_of_week(1969, 7, 20)), "Sunday"));

    expect(str_eq(month_name(1), "January"));
    expect(str_eq(month_name(2), "February"));
    expect(str_eq(month_name(3), "March"));
    expect(str_eq(month_name(4), "April"));
    expect(str_eq(month_name(5), "May"));
    expect(str_eq(month_name(6), "June"));
    expect(str_eq(month_name(7), "July"));
    expect(str_eq(month_name(8), "August"));
    expect(str_eq(month_name(9), "September"));
    expect(str_eq(month_name(10), "October"));
    expect(str_eq(month_name(11), "November"));
    expect(str_eq(month_name(12), "December"));
    expect(str_eq(month_name(0), ""));
    expect(str_eq(month_name(13), ""));
}

test "fmt_iso_date: zero padding, expanded and negative years" {
    var a: Allocator = c_allocator();
    var s1: []u8 = fmt_iso_date(a, 1970, 1, 1);
    expect(str_eq(s1, "1970-01-01"));
    expect(s1.len == 10);
    free(a, s1);
    var s2: []u8 = fmt_iso_date(a, 2024, 2, 29);
    expect(str_eq(s2, "2024-02-29"));
    free(a, s2);
    var s3: []u8 = fmt_iso_date(a, 2024, 12, 31);
    expect(str_eq(s3, "2024-12-31"));
    free(a, s3);
    var s4: []u8 = fmt_iso_date(a, 1, 1, 1);
    expect(str_eq(s4, "0001-01-01"));
    free(a, s4);
    var s5: []u8 = fmt_iso_date(a, 0, 1, 1);
    expect(str_eq(s5, "0000-01-01"));
    free(a, s5);
    var s6: []u8 = fmt_iso_date(a, 0 - 44, 3, 15);
    expect(str_eq(s6, "-0044-03-15"));
    expect(s6.len == 11);
    free(a, s6);
    var s7: []u8 = fmt_iso_date(a, 0 - 1, 12, 31);
    expect(str_eq(s7, "-0001-12-31"));
    free(a, s7);
    var s8: []u8 = fmt_iso_date(a, 10000, 1, 1);         // years keep extra digits
    expect(str_eq(s8, "10000-01-01"));
    free(a, s8);
    var s9: []u8 = fmt_iso_date(a, 0 - 12345, 6, 7);
    expect(str_eq(s9, "-12345-06-07"));
    free(a, s9);
    var s10: []u8 = fmt_iso_date(a, 999, 10, 9);
    expect(str_eq(s10, "0999-10-09"));
    free(a, s10);
    var s11: []u8 = fmt_iso_date(a, 2024, 13, 40);       // rendered, not validated
    expect(str_eq(s11, "2024-13-40"));
    free(a, s11);
}

test "parse_iso_date: accepts exactly ISO YYYY-MM-DD" {
    var p1: ParsedDate = parse_iso_date("1970-01-01");
    expect(p1.ok);
    expect(p1.date.y == 1970);
    expect(p1.date.m == 1);
    expect(p1.date.d == 1);
    expect(p1.date.to_days() == 0);
    var p2: ParsedDate = parse_iso_date("2024-02-29");
    expect(p2.ok);
    expect(p2.date.y == 2024 and p2.date.m == 2 and p2.date.d == 29);
    var p3: ParsedDate = parse_iso_date("0001-01-01");
    expect(p3.ok);
    expect(p3.date.y == 1 and p3.date.m == 1 and p3.date.d == 1);
    var p4: ParsedDate = parse_iso_date("0000-01-01");   // year 0 exists
    expect(p4.ok);
    expect(p4.date.y == 0);
    var p5: ParsedDate = parse_iso_date("-0044-03-15");  // expanded negative year
    expect(p5.ok);
    expect(p5.date.y == 0 - 44 and p5.date.m == 3 and p5.date.d == 15);
    var p6: ParsedDate = parse_iso_date("9999-12-31");
    expect(p6.ok);
    expect(p6.date.y == 9999 and p6.date.m == 12 and p6.date.d == 31);
    var p7: ParsedDate = parse_iso_date("2000-02-29");   // 2000 is leap
    expect(p7.ok);
}

test "parse_iso_date: rejects malformed text and impossible dates" {
    // Malformed syntax.
    var bad1: ParsedDate = parse_iso_date("");
    expect(!bad1.ok);
    expect(bad1.date.y == 1970 and bad1.date.m == 1 and bad1.date.d == 1);
    expect(!parse_iso_date("1970-1-1").ok);              // fields not padded
    expect(!parse_iso_date("1970/01/01").ok);            // wrong separators
    expect(!parse_iso_date("19700101").ok);
    expect(!parse_iso_date("1970-01-01 ").ok);           // trailing space
    expect(!parse_iso_date(" 1970-01-01").ok);           // leading space
    expect(!parse_iso_date("1970-01-01x").ok);           // trailing text
    expect(!parse_iso_date("1970-01-0").ok);             // too short
    expect(!parse_iso_date("abcd-01-01").ok);
    expect(!parse_iso_date("197a-01-01").ok);
    expect(!parse_iso_date("1970-0a-01").ok);
    expect(!parse_iso_date("1970-01-0a").ok);
    expect(!parse_iso_date("+1970-01-01").ok);           // '+' is not accepted
    expect(!parse_iso_date("-0000-01-01").ok);           // no negative zero year
    expect(!parse_iso_date("--970-01-01").ok);
    // Syntactically fine, calendrically impossible.
    expect(!parse_iso_date("2023-02-29").ok);            // 2023 is not leap
    expect(!parse_iso_date("1900-02-29").ok);            // nor is 1900
    expect(!parse_iso_date("2023-04-31").ok);
    expect(!parse_iso_date("2023-13-01").ok);
    expect(!parse_iso_date("2023-00-10").ok);
    expect(!parse_iso_date("2023-01-00").ok);
    expect(!parse_iso_date("2023-01-32").ok);
    // A rejected parse still yields the documented epoch placeholder.
    var bad2: ParsedDate = parse_iso_date("2023-02-29");
    expect(bad2.date.y == 1970 and bad2.date.m == 1 and bad2.date.d == 1);
}

test "fmt_iso_date and parse_iso_date round-trip" {
    var a: Allocator = c_allocator();
    // Every 379th day over ~1600 years of 4-digit years.
    var z: i64 = 0 - 300000;
    while (z <= 300000) : (z += 379) {
        var c: CivilDate = civil_from_days(z);
        var s: []u8 = fmt_iso_date(a, c.y, c.m, c.d);
        expect(s.len == 10);
        var p: ParsedDate = parse_iso_date(s);
        expect(p.ok);
        expect(p.date.y == c.y);
        expect(p.date.m == c.m);
        expect(p.date.d == c.d);
        expect(p.date.to_days() == z);
        free(a, s);
    }
    // Negative years use the expanded form and round-trip too.
    var n: i64 = 0;
    while (n < 40) : (n += 1) {
        var y: i64 = 0 - (1 + n * 7);
        var c2: CivilDate = CivilDate{ .y = y, .m = 3, .d = 15 };
        var s2: []u8 = fmt_iso_date(a, c2.y, c2.m, c2.d);
        var p2: ParsedDate = parse_iso_date(s2);
        expect(p2.ok);
        expect(p2.date.y == y);
        expect(p2.date.m == 3);
        expect(p2.date.d == 15);
        free(a, s2);
    }
}

test "CivilDate methods mirror the free functions" {
    var a: Allocator = c_allocator();
    var c: CivilDate = CivilDate{ .y = 2024, .m = 2, .d = 29 };
    expect(c.to_days() == 19782);
    expect(c.valid());
    expect(c.weekday() == 4);                    // Thursday
    expect(c.yday() == 60);
    expect(str_eq(weekday_name(c.weekday()), "Thursday"));

    var d: CivilDate = c.plus_days(1);
    expect(d.y == 2024 and d.m == 3 and d.d == 1);
    var e: CivilDate = c.plus_days(0 - 1);
    expect(e.y == 2024 and e.m == 2 and e.d == 28);
    var f: CivilDate = c.plus_days(0 - 19782);   // back to the epoch
    expect(f.y == 1970 and f.m == 1 and f.d == 1);
    expect(f.to_days() == 0);

    // from_days / civil_from_days are the same construction.
    var g: CivilDate = CivilDate.from_days(0 - 719162);
    expect(g.y == 1 and g.m == 1 and g.d == 1);
    expect(g.weekday() == 1);                    // Monday
    expect(g.eq(civil_from_days(0 - 719162)));

    // Invalid field combinations are detectable, not fatal.
    var bad: CivilDate = CivilDate{ .y = 2023, .m = 2, .d = 30 };
    expect(!bad.valid());
    var bad2: CivilDate = CivilDate{ .y = 2023, .m = 13, .d = 1 };
    expect(!bad2.valid());

    // cmp / eq.
    expect(c.cmp(d) == 0 - 1);
    expect(d.cmp(c) == 1);
    expect(c.cmp(c) == 0);
    expect(c.eq(CivilDate{ .y = 2024, .m = 2, .d = 29 }));
    expect(!c.eq(d));
    var old: CivilDate = CivilDate{ .y = 0 - 44, .m = 3, .d = 15 };
    expect(old.cmp(c) == 0 - 1);
    expect(old.to_days() < 0);

    // fmt allocates ISO text.
    var s: []u8 = c.fmt(a);
    expect(str_eq(s, "2024-02-29"));
    free(a, s);
    var s2: []u8 = old.fmt(a);
    expect(str_eq(s2, "-0044-03-15"));
    free(a, s2);
}

test "cross-function consistency over a long walk" {
    // Walk 3000 consecutive days from 1899-01-01 (crossing 1900 and 1970)
    // and check every relation the module promises simultaneously.
    var start: i64 = days_from_civil(1899, 1, 1);
    var k: i64 = 0;
    while (k < 3000) : (k += 1) {
        var z: i64 = start + k;
        var c: CivilDate = civil_from_days(z);
        expect(is_valid_date(c.y, c.m, c.d));
        expect(days_from_civil(c.y, c.m, c.d) == z);
        expect(c.to_days() == z);
        // Successor by day count == successor by add_days.
        var n1: CivilDate = civil_from_days(z + 1);
        var n2: CivilDate = add_days(c.y, c.m, c.d, 1);
        expect(n1.eq(n2));
        expect(c.cmp(n1) == 0 - 1);
        expect(date_diff_days(c.y, c.m, c.d, n1.y, n1.m, n1.d) == 1);
        // Weekday advances by one modulo 7.
        expect(n1.weekday() == mod_floor(c.weekday() + 1, 7));
        // day_of_year is within the year and resets at January 1.
        var doy: i64 = day_of_year(c.y, c.m, c.d);
        expect(doy >= 1 and doy <= days_in_year(c.y));
        if (c.m == 1 and c.d == 1) {
            expect(doy == 1);
        }
        // The month never runs past its length.
        expect(c.d <= days_in_month(c.y, c.m));
    }
}
