// tests/std/utf8.ks — std utf8 module: strict RFC 3629 validation and code
// point handling over []u8 (v0.187 std wave 3). Exercises every public item:
// Utf8Cp, utf8_decode_at, utf8_first_invalid, utf8_is_valid, utf8_len,
// utf8_encoded_len, utf8_encode_into, utf8_encode, utf8_is_boundary,
// utf8_next_boundary, utf8_prev_boundary, utf8_cp_offset, utf8_sub_cp —
// including every rejection the standard requires (overlongs, surrogates,
// values above U+10FFFF, truncated and mis-continued sequences).

@import("std");

test "utf8_decode_at over ASCII" {
    var s: []u8 = "Az~";
    var c: Utf8Cp = utf8_decode_at(s, 0);
    expect(c.ok and c.cp == 65 and c.size == 1);        // 'A'
    c = utf8_decode_at(s, 1);
    expect(c.ok and c.cp == 122 and c.size == 1);       // 'z'
    c = utf8_decode_at(s, 2);
    expect(c.ok and c.cp == 126 and c.size == 1);       // '~'
    // At or past the end: size 0, so a scan can tell "no byte" from
    // "bad byte" (which reports size 1).
    c = utf8_decode_at(s, 3);
    expect(!c.ok and c.size == 0);
    c = utf8_decode_at(s, 99);
    expect(!c.ok and c.size == 0);
    c = utf8_decode_at("", 0);
    expect(!c.ok and c.size == 0);
    // Each of the 128 ASCII bytes decodes to itself in exactly one byte.
    var buf: [1]u8 = [1]u8{0};
    var ok: bool = true;
    var i: usize = 0;
    while (i < 128) : (i += 1) {
        buf[0] = @as(u8, i);
        var d: Utf8Cp = utf8_decode_at(buf[0..1], 0);
        if (!d.ok or d.size != 1 or d.cp != @as(u32, i)) {
            ok = false;
        }
    }
    expect(ok);
    // ...and every byte 128..255 ALONE is invalid: 80..BF and F5..FF can
    // never lead, and C2..F4 need continuation bytes that are not there.
    var none: bool = true;
    i = 128;
    while (i < 256) : (i += 1) {
        buf[0] = @as(u8, i);
        if (utf8_decode_at(buf[0..1], 0).ok) {
            none = false;
        }
    }
    expect(none);
}

test "utf8_decode_at boundary sequences of each length" {
    // The first/last sequence of every length, from the Unicode Table 3-7
    // rows (also Kuhn's UTF-8 stress test 2.1-2.3).
    var first2: [2]u8 = [2]u8{ 194, 128 };                  // C2 80
    expect(utf8_decode_at(first2[0..2], 0).cp == 128);       // U+0080
    expect(utf8_decode_at(first2[0..2], 0).size == 2);
    var last2: [2]u8 = [2]u8{ 223, 191 };                   // DF BF
    expect(utf8_decode_at(last2[0..2], 0).cp == 2047);        // U+07FF
    expect(utf8_decode_at(last2[0..2], 0).size == 2);
    var first3: [3]u8 = [3]u8{ 224, 160, 128 };             // E0 A0 80
    expect(utf8_decode_at(first3[0..3], 0).cp == 2048);       // U+0800
    expect(utf8_decode_at(first3[0..3], 0).size == 3);
    var last3: [3]u8 = [3]u8{ 239, 191, 191 };              // EF BF BF
    expect(utf8_decode_at(last3[0..3], 0).cp == 65535);       // U+FFFF
    expect(utf8_decode_at(last3[0..3], 0).size == 3);
    var first4: [4]u8 = [4]u8{ 240, 144, 128, 128 };        // F0 90 80 80
    expect(utf8_decode_at(first4[0..4], 0).cp == 65536);      // U+10000
    expect(utf8_decode_at(first4[0..4], 0).size == 4);
    var last4: [4]u8 = [4]u8{ 244, 143, 191, 191 };         // F4 8F BF BF
    expect(utf8_decode_at(last4[0..4], 0).cp == 1114111);     // U+10FFFF
    expect(utf8_decode_at(last4[0..4], 0).size == 4);
    // The two code points bracketing the surrogate hole, and U+FFFD.
    var d7ff: [3]u8 = [3]u8{ 237, 159, 191 };               // ED 9F BF
    expect(utf8_decode_at(d7ff[0..3], 0).cp == 55295);        // U+D7FF
    var e000: [3]u8 = [3]u8{ 238, 128, 128 };               // EE 80 80
    expect(utf8_decode_at(e000[0..3], 0).cp == 57344);        // U+E000
    var fffd: [3]u8 = [3]u8{ 239, 191, 189 };               // EF BF BD
    expect(utf8_decode_at(fffd[0..3], 0).cp == 65533);        // U+FFFD
}

test "utf8_decode_at rejects overlong encodings" {
    // Kuhn 4.1 — '/' (U+002F) spelled in 2, 3 and 4 bytes.
    var o2: [2]u8 = [2]u8{ 192, 175 };                      // C0 AF
    expect(!utf8_decode_at(o2[0..2], 0).ok);
    expect(utf8_decode_at(o2[0..2], 0).size == 1);           // resync by 1
    expect(!utf8_is_valid(o2[0..2]));
    var o3: [3]u8 = [3]u8{ 224, 128, 175 };                 // E0 80 AF
    expect(!utf8_decode_at(o3[0..3], 0).ok);
    var o4: [4]u8 = [4]u8{ 240, 128, 128, 175 };            // F0 80 80 AF
    expect(!utf8_decode_at(o4[0..4], 0).ok);
    // Kuhn 4.2 — the MAXIMUM overlong form of each length.
    var m2: [2]u8 = [2]u8{ 193, 191 };                      // C1 BF  (U+007F)
    expect(!utf8_decode_at(m2[0..2], 0).ok);
    var m3: [3]u8 = [3]u8{ 224, 159, 191 };                 // E0 9F BF (U+07FF)
    expect(!utf8_decode_at(m3[0..3], 0).ok);
    var m4: [4]u8 = [4]u8{ 240, 143, 191, 191 };            // F0 8F BF BF (U+FFFF)
    expect(!utf8_decode_at(m4[0..4], 0).ok);
    // Kuhn 4.3 — overlong NUL.
    var z2: [2]u8 = [2]u8{ 192, 128 };                      // C0 80
    expect(!utf8_decode_at(z2[0..2], 0).ok);
    var z3: [3]u8 = [3]u8{ 224, 128, 128 };                 // E0 80 80
    expect(!utf8_decode_at(z3[0..3], 0).ok);
    var z4: [4]u8 = [4]u8{ 240, 128, 128, 128 };            // F0 80 80 80
    expect(!utf8_decode_at(z4[0..4], 0).ok);
    // The SHORTEST spelling of each of those code points is accepted.
    expect(utf8_decode_at("/", 0).cp == 47);
    var nul: [1]u8 = [1]u8{0};
    expect(utf8_decode_at(nul[0..1], 0).ok);
    expect(utf8_decode_at(nul[0..1], 0).cp == 0);
    var del: [1]u8 = [1]u8{127};
    expect(utf8_decode_at(del[0..1], 0).cp == 127);
    var ok2: [2]u8 = [2]u8{ 223, 191 };
    expect(utf8_decode_at(ok2[0..2], 0).cp == 2047);
    var ok3: [3]u8 = [3]u8{ 239, 191, 191 };
    expect(utf8_decode_at(ok3[0..3], 0).cp == 65535);
}

test "utf8_decode_at rejects surrogates U+D800..U+DFFF" {
    // Kuhn 5.1 — the single UTF-16 surrogates, which UTF-8 must not encode.
    var d800: [3]u8 = [3]u8{ 237, 160, 128 };               // ED A0 80
    expect(!utf8_decode_at(d800[0..3], 0).ok);
    expect(!utf8_is_valid(d800[0..3]));
    var dbff: [3]u8 = [3]u8{ 237, 175, 191 };               // ED AF BF (U+DBFF)
    expect(!utf8_decode_at(dbff[0..3], 0).ok);
    var dc00: [3]u8 = [3]u8{ 237, 176, 128 };               // ED B0 80 (U+DC00)
    expect(!utf8_decode_at(dc00[0..3], 0).ok);
    var dfff: [3]u8 = [3]u8{ 237, 191, 191 };               // ED BF BF (U+DFFF)
    expect(!utf8_decode_at(dfff[0..3], 0).ok);
    // Kuhn 5.2 — a "paired" surrogate sequence (CESU-8) is invalid too, at
    // its very first byte.
    var pair: [6]u8 = [6]u8{ 237, 160, 128, 237, 176, 128 };
    expect(!utf8_is_valid(pair[0..6]));
    expect(utf8_first_invalid(pair[0..6]) == 0);
    expect(utf8_len(pair[0..6]) == 0 - 1);
    // The neighbours of the hole stay valid: only ED 80..9F leads survive.
    var d7ff: [3]u8 = [3]u8{ 237, 159, 191 };               // ED 9F BF
    expect(utf8_decode_at(d7ff[0..3], 0).ok);
    var e000: [3]u8 = [3]u8{ 238, 128, 128 };               // EE 80 80
    expect(utf8_decode_at(e000[0..3], 0).ok);
}

test "utf8_decode_at rejects values above U+10FFFF and impossible bytes" {
    var over: [4]u8 = [4]u8{ 244, 144, 128, 128 };          // F4 90 80 80
    expect(!utf8_decode_at(over[0..4], 0).ok);               // U+110000
    var f5: [4]u8 = [4]u8{ 245, 128, 128, 128 };            // F5 80 80 80
    expect(!utf8_decode_at(f5[0..4], 0).ok);
    var f7: [4]u8 = [4]u8{ 247, 191, 191, 191 };            // F7 BF BF BF
    expect(!utf8_decode_at(f7[0..4], 0).ok);                 // U+1FFFFF
    // Kuhn 3.5 / 5-and-6-byte forms: F8..FD were never valid UTF-8, and
    // FE/FF cannot appear in UTF-8 at all.
    var five: [5]u8 = [5]u8{ 248, 136, 128, 128, 128 };     // F8 88 80 80 80
    expect(!utf8_decode_at(five[0..5], 0).ok);
    var six: [6]u8 = [6]u8{ 252, 132, 128, 128, 128, 128 }; // FC 84 80 80 80 80
    expect(!utf8_decode_at(six[0..6], 0).ok);
    var fe: [1]u8 = [1]u8{254};
    expect(!utf8_decode_at(fe[0..1], 0).ok);
    var ff: [1]u8 = [1]u8{255};
    expect(!utf8_decode_at(ff[0..1], 0).ok);
    // Lone continuation bytes never lead a sequence.
    var cont: [4]u8 = [4]u8{ 128, 191, 133, 160 };
    expect(!utf8_decode_at(cont[0..4], 0).ok);
    expect(!utf8_decode_at(cont[0..4], 1).ok);
    expect(!utf8_decode_at(cont[0..4], 2).ok);
    expect(!utf8_decode_at(cont[0..4], 3).ok);
    expect(utf8_len(cont[0..4]) == 0 - 1);
    // The last accepted code point is exactly U+10FFFF.
    var last: [4]u8 = [4]u8{ 244, 143, 191, 191 };          // F4 8F BF BF
    expect(utf8_decode_at(last[0..4], 0).ok);
}

test "utf8_decode_at rejects truncated and mis-continued sequences" {
    // Truncation is judged against the SLICE, not the backing array: the
    // euro sign's third byte is present in `eur` but outside eur[0..2].
    var eur: [3]u8 = [3]u8{ 226, 130, 172 };                // E2 82 AC
    expect(utf8_decode_at(eur[0..3], 0).ok);
    expect(!utf8_decode_at(eur[0..2], 0).ok);
    expect(!utf8_decode_at(eur[0..1], 0).ok);
    var emoji: [4]u8 = [4]u8{ 240, 159, 152, 128 };         // F0 9F 98 80
    expect(utf8_decode_at(emoji[0..4], 0).ok);
    expect(!utf8_decode_at(emoji[0..3], 0).ok);
    expect(!utf8_decode_at(emoji[0..2], 0).ok);
    expect(!utf8_decode_at(emoji[0..1], 0).ok);
    // A non-continuation where a continuation is required.
    var bad2: [2]u8 = [2]u8{ 195, 40 };                     // C3 '('
    expect(!utf8_decode_at(bad2[0..2], 0).ok);
    var bad3: [3]u8 = [3]u8{ 226, 40, 161 };                // E2 '(' A1
    expect(!utf8_decode_at(bad3[0..3], 0).ok);
    var bad3b: [3]u8 = [3]u8{ 226, 130, 40 };               // E2 82 '('
    expect(!utf8_decode_at(bad3b[0..3], 0).ok);
    var bad4: [4]u8 = [4]u8{ 240, 40, 140, 40 };            // F0 '(' 8C '('
    expect(!utf8_decode_at(bad4[0..4], 0).ok);
    var bad4b: [4]u8 = [4]u8{ 240, 159, 152, 40 };          // F0 9F 98 '('
    expect(!utf8_decode_at(bad4b[0..4], 0).ok);
}

test "utf8_is_valid and utf8_first_invalid" {
    expect(utf8_is_valid(""));
    expect(utf8_first_invalid("") == 0 - 1);
    expect(utf8_is_valid("hello, world"));
    expect(utf8_first_invalid("hello, world") == 0 - 1);
    // 'A', 'B', then the surrogate ED A0 80, then 'C'.
    var s: [6]u8 = [6]u8{ 65, 66, 237, 160, 128, 67 };
    expect(!utf8_is_valid(s[0..6]));
    expect(utf8_first_invalid(s[0..6]) == 2);       // the sequence's FIRST byte
    // Cutting the bad sequence out leaves valid text on both sides.
    expect(utf8_is_valid(s[0..2]));
    expect(utf8_is_valid(s[5..6]));
    // A valid string stays valid when a multi-byte sequence sits at the end.
    var t: [3]u8 = [3]u8{ 65, 195, 169 };           // "A" + U+00E9
    expect(utf8_is_valid(t[0..3]));
    expect(!utf8_is_valid(t[0..2]));                // ...truncated: invalid
    expect(utf8_first_invalid(t[0..2]) == 1);
}

test "utf8_len counts code points" {
    expect(utf8_len("") == 0);
    expect(utf8_len("hello") == 5);
    expect(utf8_len("0123456789") == 10);
    // "A" + U+00E9 (2 bytes) + U+20AC (3) + U+1F600 (4) = 10 bytes, 4 points.
    var m: [10]u8 = [10]u8{ 65, 195, 169, 226, 130, 172, 240, 159, 152, 128 };
    expect(m.len == 10);
    expect(utf8_len(m[0..10]) == 4);
    expect(utf8_len(m[0..1]) == 1);
    expect(utf8_len(m[0..3]) == 2);
    expect(utf8_len(m[0..6]) == 3);
    // Invalid input reports -1, not a partial count.
    expect(utf8_len(m[0..9]) == 0 - 1);             // emoji cut short
    var bad: [3]u8 = [3]u8{ 65, 255, 66 };
    expect(utf8_len(bad[0..3]) == 0 - 1);
    // For valid input the count never exceeds the byte length, and equals it
    // exactly for ASCII.
    expect(utf8_len("ascii") == @as(i64, 5));
}

test "utf8_encoded_len covers the whole code space" {
    expect(utf8_encoded_len(0) == 1);
    expect(utf8_encoded_len(65) == 1);
    expect(utf8_encoded_len(127) == 1);             // U+007F
    expect(utf8_encoded_len(128) == 2);             // U+0080
    expect(utf8_encoded_len(2047) == 2);            // U+07FF
    expect(utf8_encoded_len(2048) == 3);            // U+0800
    expect(utf8_encoded_len(55295) == 3);           // U+D7FF
    expect(utf8_encoded_len(55296) == 0);           // U+D800: surrogate
    expect(utf8_encoded_len(56320) == 0);           // U+DC00: surrogate
    expect(utf8_encoded_len(57343) == 0);           // U+DFFF: surrogate
    expect(utf8_encoded_len(57344) == 3);           // U+E000
    expect(utf8_encoded_len(65535) == 3);           // U+FFFF
    expect(utf8_encoded_len(65536) == 4);           // U+10000
    expect(utf8_encoded_len(1114111) == 4);         // U+10FFFF
    expect(utf8_encoded_len(1114112) == 0);         // U+110000: out of range
    expect(utf8_encoded_len(2097151) == 0);         // U+1FFFFF
    expect(utf8_encoded_len(4294967295) == 0);
}

test "utf8_encode produces the standard byte sequences" {
    var a: Allocator = c_allocator();
    var s: []u8 = utf8_encode(a, 65);
    expect(str_eq(s, "A"));
    free(a, s);
    s = utf8_encode(a, 0);                          // U+0000 is a single NUL
    expect(s.len == 1 and s[0] == 0);
    free(a, s);
    s = utf8_encode(a, 127);
    expect(s.len == 1 and s[0] == 127);
    free(a, s);
    s = utf8_encode(a, 128);                        // U+0080 -> C2 80
    expect(s.len == 2 and s[0] == 194 and s[1] == 128);
    free(a, s);
    s = utf8_encode(a, 233);                        // U+00E9 -> C3 A9
    expect(s.len == 2 and s[0] == 195 and s[1] == 169);
    free(a, s);
    s = utf8_encode(a, 2047);                       // U+07FF -> DF BF
    expect(s.len == 2 and s[0] == 223 and s[1] == 191);
    free(a, s);
    s = utf8_encode(a, 2048);                       // U+0800 -> E0 A0 80
    expect(s.len == 3 and s[0] == 224 and s[1] == 160 and s[2] == 128);
    free(a, s);
    s = utf8_encode(a, 8364);                       // U+20AC -> E2 82 AC
    expect(s.len == 3 and s[0] == 226 and s[1] == 130 and s[2] == 172);
    free(a, s);
    s = utf8_encode(a, 65533);                      // U+FFFD -> EF BF BD
    expect(s.len == 3 and s[0] == 239 and s[1] == 191 and s[2] == 189);
    free(a, s);
    s = utf8_encode(a, 65536);                      // U+10000 -> F0 90 80 80
    expect(s.len == 4 and s[0] == 240 and s[1] == 144);
    expect(s[2] == 128 and s[3] == 128);
    free(a, s);
    s = utf8_encode(a, 128512);                     // U+1F600 -> F0 9F 98 80
    expect(s.len == 4 and s[0] == 240 and s[1] == 159);
    expect(s[2] == 152 and s[3] == 128);
    free(a, s);
    s = utf8_encode(a, 1114111);                    // U+10FFFF -> F4 8F BF BF
    expect(s.len == 4 and s[0] == 244 and s[1] == 143);
    expect(s[2] == 191 and s[3] == 191);
    free(a, s);
    // Unencodable code points give an empty (still freeable) slice.
    s = utf8_encode(a, 55296);                      // U+D800
    expect(s.len == 0);
    free(a, s);
    s = utf8_encode(a, 57343);                      // U+DFFF
    expect(s.len == 0);
    free(a, s);
    s = utf8_encode(a, 1114112);                    // U+110000
    expect(s.len == 0);
    free(a, s);
}

test "utf8_encode_into writes in place and refuses short buffers" {
    var buf: [4]u8 = [4]u8{ 9, 9, 9, 9 };
    expect(utf8_encode_into(buf[0..4], 65) == 1);
    expect(buf[0] == 65);
    expect(buf[1] == 9);                            // the tail is untouched
    expect(utf8_encode_into(buf[0..4], 233) == 2);  // U+00E9 -> C3 A9
    expect(buf[0] == 195 and buf[1] == 169);
    expect(buf[2] == 9);
    expect(utf8_encode_into(buf[0..4], 8364) == 3); // U+20AC -> E2 82 AC
    expect(buf[0] == 226 and buf[1] == 130 and buf[2] == 172);
    expect(buf[3] == 9);
    expect(utf8_encode_into(buf[0..4], 128512) == 4);
    expect(buf[0] == 240 and buf[1] == 159 and buf[2] == 152 and buf[3] == 128);
    // A destination shorter than the encoding writes NOTHING.
    buf[0] = 7;
    buf[1] = 7;
    expect(utf8_encode_into(buf[0..2], 8364) == 0);
    expect(buf[0] == 7 and buf[1] == 7);
    expect(utf8_encode_into(buf[0..0], 65) == 0);
    expect(utf8_encode_into(buf[0..3], 128512) == 0);
    expect(buf[0] == 7);
    // Unencodable code points write nothing either.
    expect(utf8_encode_into(buf[0..4], 55296) == 0);
    expect(utf8_encode_into(buf[0..4], 1114112) == 0);
    expect(buf[0] == 7);
}

test "encode/decode round-trip across the code space" {
    var buf: [4]u8 = [4]u8{ 0, 0, 0, 0 };
    var ok: bool = true;
    var seen1: i64 = 0;
    var seen2: i64 = 0;
    var seen3: i64 = 0;
    var seen4: i64 = 0;
    var holes: i64 = 0;
    var cp: u32 = 0;
    while (cp <= 1114111) : (cp += 337) {
        var n: usize = utf8_encoded_len(cp);
        if (n == 0) {
            // Below U+110000 the ONLY hole is the surrogate block.
            if (cp < 55296 or cp > 57343) {
                ok = false;
            }
            holes += 1;
        } else {
            if (n == 1) {
                seen1 += 1;
            }
            if (n == 2) {
                seen2 += 1;
            }
            if (n == 3) {
                seen3 += 1;
            }
            if (n == 4) {
                seen4 += 1;
            }
            var w: usize = utf8_encode_into(buf[0..4], cp);
            if (w != n) {
                ok = false;
            }
            var c: Utf8Cp = utf8_decode_at(buf[0..w], 0);
            if (!c.ok or c.cp != cp or c.size != n) {
                ok = false;
            }
            if (!utf8_is_valid(buf[0..w])) {
                ok = false;
            }
            if (utf8_len(buf[0..w]) != 1) {
                ok = false;
            }
            // A truncated copy of a multi-byte sequence must be rejected.
            if (w > 1 and utf8_decode_at(buf[0..w - 1], 0).ok) {
                ok = false;
            }
        }
    }
    expect(ok);
    // Every length class and the surrogate hole were actually visited
    // (0, 337, ... 1114107 — 3306 code points, stride 337).
    expect(seen1 > 0 and seen2 > 0 and seen3 > 0 and seen4 > 0);
    expect(holes > 0);
}

test "boundary helpers on a mixed string" {
    // "A" + U+00E9 + U+20AC + U+1F600: starts at bytes 0, 1, 3, 6; end 10.
    var m: [10]u8 = [10]u8{ 65, 195, 169, 226, 130, 172, 240, 159, 152, 128 };
    var t: []u8 = m[0..10];
    expect(utf8_is_boundary(t, 0));
    expect(utf8_is_boundary(t, 1));
    expect(!utf8_is_boundary(t, 2));
    expect(utf8_is_boundary(t, 3));
    expect(!utf8_is_boundary(t, 4));
    expect(!utf8_is_boundary(t, 5));
    expect(utf8_is_boundary(t, 6));
    expect(!utf8_is_boundary(t, 7));
    expect(!utf8_is_boundary(t, 8));
    expect(!utf8_is_boundary(t, 9));
    expect(utf8_is_boundary(t, 10));                // one past the end
    expect(!utf8_is_boundary(t, 11));               // out of range
    expect(utf8_is_boundary("", 0));
    // next_boundary: strictly after i, landing on a lead byte or s.len.
    expect(utf8_next_boundary(t, 0) == 1);
    expect(utf8_next_boundary(t, 1) == 3);
    expect(utf8_next_boundary(t, 2) == 3);          // from inside a sequence
    expect(utf8_next_boundary(t, 3) == 6);
    expect(utf8_next_boundary(t, 4) == 6);
    expect(utf8_next_boundary(t, 5) == 6);
    expect(utf8_next_boundary(t, 6) == 10);
    expect(utf8_next_boundary(t, 9) == 10);
    expect(utf8_next_boundary(t, 10) == 10);        // clamped at the end
    expect(utf8_next_boundary(t, 99) == 10);
    expect(utf8_next_boundary("", 0) == 0);
    // prev_boundary: strictly before i, clamped at 0.
    expect(utf8_prev_boundary(t, 10) == 6);
    expect(utf8_prev_boundary(t, 9) == 6);
    expect(utf8_prev_boundary(t, 7) == 6);
    expect(utf8_prev_boundary(t, 6) == 3);
    expect(utf8_prev_boundary(t, 5) == 3);
    expect(utf8_prev_boundary(t, 4) == 3);
    expect(utf8_prev_boundary(t, 3) == 1);
    expect(utf8_prev_boundary(t, 2) == 1);
    expect(utf8_prev_boundary(t, 1) == 0);
    expect(utf8_prev_boundary(t, 0) == 0);
    expect(utf8_prev_boundary(t, 99) == 6);         // past the end == the end
    expect(utf8_prev_boundary("", 0) == 0);
    // Walking the string in either direction visits every code point start.
    var steps: i64 = 0;
    var i: usize = 0;
    while (i < t.len) {
        expect(utf8_is_boundary(t, i));
        i = utf8_next_boundary(t, i);
        steps += 1;
    }
    expect(steps == 4);
    steps = 0;
    var j: usize = t.len;
    while (j > 0) {
        j = utf8_prev_boundary(t, j);
        expect(utf8_is_boundary(t, j));
        steps += 1;
    }
    expect(steps == 4);
    // On ASCII every byte index is a boundary.
    expect(utf8_next_boundary("abc", 0) == 1);
    expect(utf8_next_boundary("abc", 1) == 2);
    expect(utf8_prev_boundary("abc", 3) == 2);
    expect(utf8_is_boundary("abc", 2));
}

test "utf8_cp_offset maps code point index to byte offset" {
    var m: [10]u8 = [10]u8{ 65, 195, 169, 226, 130, 172, 240, 159, 152, 128 };
    var t: []u8 = m[0..10];
    expect(utf8_cp_offset(t, 0) == 0);
    expect(utf8_cp_offset(t, 1) == 1);
    expect(utf8_cp_offset(t, 2) == 3);
    expect(utf8_cp_offset(t, 3) == 6);
    expect(utf8_cp_offset(t, 4) == 10);             // one past the last point
    expect(utf8_cp_offset(t, 5) == 0 - 1);          // beyond the end
    expect(utf8_cp_offset(t, 99) == 0 - 1);
    expect(utf8_cp_offset("", 0) == 0);
    expect(utf8_cp_offset("", 1) == 0 - 1);
    expect(utf8_cp_offset("abc", 0) == 0);
    expect(utf8_cp_offset("abc", 2) == 2);
    expect(utf8_cp_offset("abc", 3) == 3);
    expect(utf8_cp_offset("abc", 4) == 0 - 1);
    // Invalid bytes stop the walk where they are.
    var bad: [3]u8 = [3]u8{ 65, 255, 66 };
    expect(utf8_cp_offset(bad[0..3], 0) == 0);
    expect(utf8_cp_offset(bad[0..3], 1) == 1);      // reaching point 1 is fine
    expect(utf8_cp_offset(bad[0..3], 2) == 0 - 1);  // decoding it is not
    // Consistency with the decoder: offsets land on boundaries.
    expect(utf8_is_boundary(t, @as(usize, utf8_cp_offset(t, 2))));
    expect(utf8_decode_at(t, @as(usize, utf8_cp_offset(t, 3))).cp == 128512);
}

test "utf8_sub_cp slices by code point" {
    var a: Allocator = c_allocator();
    var m: [10]u8 = [10]u8{ 65, 195, 169, 226, 130, 172, 240, 159, 152, 128 };
    var t: []u8 = m[0..10];
    var s: []u8 = utf8_sub_cp(a, t, 0, 4);          // the whole string
    expect(str_eq(s, t));
    free(a, s);
    s = utf8_sub_cp(a, t, 0, 1);                    // "A"
    expect(str_eq(s, "A"));
    free(a, s);
    s = utf8_sub_cp(a, t, 1, 3);                    // U+00E9 U+20AC
    expect(s.len == 5);
    expect(s[0] == 195 and s[1] == 169);
    expect(s[2] == 226 and s[3] == 130 and s[4] == 172);
    expect(utf8_len(s) == 2);
    free(a, s);
    s = utf8_sub_cp(a, t, 3, 4);                    // the 4-byte emoji alone
    expect(s.len == 4);
    expect(s[0] == 240 and s[1] == 159 and s[2] == 152 and s[3] == 128);
    expect(utf8_decode_at(s, 0).cp == 128512);
    free(a, s);
    // Both ends clamp to the code point count.
    s = utf8_sub_cp(a, t, 2, 99);                   // U+20AC + emoji
    expect(s.len == 7);
    expect(utf8_len(s) == 2);
    free(a, s);
    s = utf8_sub_cp(a, t, 99, 100);
    expect(s.len == 0);
    free(a, s);
    // Empty and reversed ranges yield an empty (freeable) slice.
    s = utf8_sub_cp(a, t, 2, 2);
    expect(s.len == 0);
    free(a, s);
    s = utf8_sub_cp(a, t, 3, 1);
    expect(s.len == 0);
    free(a, s);
    s = utf8_sub_cp(a, "", 0, 0);
    expect(s.len == 0);
    free(a, s);
    // Invalid input yields an empty slice, never a split sequence.
    var bad: [3]u8 = [3]u8{ 65, 255, 66 };
    s = utf8_sub_cp(a, bad[0..3], 0, 1);
    expect(s.len == 0);
    free(a, s);
    // On ASCII the code point range is the byte range.
    s = utf8_sub_cp(a, "hello, world", 7, 12);
    expect(str_eq(s, "world"));
    free(a, s);
    s = utf8_sub_cp(a, "hello", 0, 5);
    expect(str_eq(s, "hello"));
    free(a, s);
    // Every slice of a valid string is itself valid, and the pieces
    // reassemble into the whole.
    var k: usize = 0;
    var total: usize = 0;
    var ok: bool = true;
    while (k < 4) : (k += 1) {
        var piece: []u8 = utf8_sub_cp(a, t, k, k + 1);
        if (!utf8_is_valid(piece) or utf8_len(piece) != 1) {
            ok = false;
        }
        if (utf8_decode_at(piece, 0).cp != utf8_decode_at(t, @as(usize, utf8_cp_offset(t, k))).cp) {
            ok = false;
        }
        total += piece.len;
        free(a, piece);
    }
    expect(ok);
    expect(total == 10);
}

test "scanning text with invalid bytes never stalls" {
    // 'A', a lone continuation byte, U+00E9, a bare 3-byte lead, 'B', 'C'.
    var s: [7]u8 = [7]u8{ 65, 128, 195, 169, 226, 66, 67 };
    var t: []u8 = s[0..7];
    expect(!utf8_is_valid(t));
    expect(utf8_first_invalid(t) == 1);
    expect(utf8_len(t) == 0 - 1);
    var good: i64 = 0;
    var bad: i64 = 0;
    var i: usize = 0;
    while (i < t.len) {
        var c: Utf8Cp = utf8_decode_at(t, i);
        if (c.ok) {
            good += 1;
        } else {
            bad += 1;
            expect(c.size == 1);                    // always makes progress
        }
        i += c.size;
    }
    expect(good == 4);                              // A, U+00E9, B, C
    expect(bad == 2);                               // 0x80 and the bare 0xE2
    expect(i == 7);                                 // consumed exactly
}

test "utf8 over real text (Kuhn's kosme)" {
    var a: Allocator = c_allocator();
    // κόσμε — the greeting from Markus Kuhn's UTF-8 decoder stress test, in
    // its classic spelling: κ U+03BA = CE BA, ό U+1F79 = E1 BD B9,
    // σ U+03C3 = CF 83, μ U+03BC = CE BC, ε U+03B5 = CE B5 — 11 bytes,
    // 5 code points (that ό is the 3-byte "oxia" form).
    var raw: [11]u8 = [11]u8{ 206, 186, 225, 189, 185, 207, 131, 206, 188, 206, 181 };
    var k: []u8 = raw[0..11];
    expect(k.len == 11);
    expect(utf8_is_valid(k));
    expect(utf8_len(k) == 5);
    expect(utf8_decode_at(k, 0).cp == 954);         // U+03BA
    expect(utf8_decode_at(k, 0).size == 2);
    expect(utf8_decode_at(k, 2).cp == 8057);        // U+1F79
    expect(utf8_decode_at(k, 2).size == 3);
    expect(utf8_decode_at(k, 5).cp == 963);         // U+03C3
    expect(utf8_decode_at(k, 7).cp == 956);         // U+03BC
    expect(utf8_decode_at(k, 9).cp == 949);         // U+03B5
    expect(utf8_cp_offset(k, 1) == 2);
    expect(utf8_cp_offset(k, 5) == 11);
    var s: []u8 = utf8_sub_cp(a, k, 1, 2);
    expect(s.len == 3);
    expect(s[0] == 225 and s[1] == 189 and s[2] == 185);
    free(a, s);
    s = utf8_sub_cp(a, k, 2, 5);
    expect(utf8_len(s) == 3);
    expect(s.len == 6);
    free(a, s);
    // The same word with the modern "tonos" ό U+03CC = CF 8C — which is how
    // the source literal below spells it: 10 bytes, still 5 code points.
    var lit: []u8 = "κόσμε";
    expect(lit.len == 10);
    expect(lit[0] == 206 and lit[1] == 186);        // κ U+03BA
    expect(lit[2] == 207 and lit[3] == 140);        // ό U+03CC
    expect(lit[4] == 207 and lit[5] == 131);        // σ U+03C3
    expect(lit[6] == 206 and lit[7] == 188);        // μ U+03BC
    expect(lit[8] == 206 and lit[9] == 181);        // ε U+03B5
    expect(utf8_is_valid(lit));
    expect(utf8_len(lit) == 5);
    expect(utf8_decode_at(lit, 2).cp == 972);       // U+03CC, 2 bytes
    expect(utf8_decode_at(lit, 2).size == 2);
    expect(!str_eq(k, lit));                        // the accents differ...
    var p1: []u8 = utf8_sub_cp(a, k, 2, 5);
    var p2: []u8 = utf8_sub_cp(a, lit, 2, 5);
    expect(str_eq(p1, p2));                         // ...but "σμε" does not
    expect(p1.len == 6);
    free(a, p2);
    free(a, p1);
    // Re-encoding each decoded code point rebuilds the original bytes.
    var b: StrBuilder = StrBuilder.init(a);
    var i: usize = 0;
    while (i < k.len) {
        var c: Utf8Cp = utf8_decode_at(k, i);
        var one: []u8 = utf8_encode(a, c.cp);
        b.append(a, one);
        free(a, one);
        i += c.size;
    }
    var rebuilt: []u8 = b.build(a);
    expect(str_eq(rebuilt, k));
    free(a, rebuilt);
    b.deinit(a);
}
