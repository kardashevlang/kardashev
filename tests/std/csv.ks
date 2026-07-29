// tests/std/csv.ks — std csv module: CsvRow (init/push/len/get/span/clear/
// deinit), CsvReader (init/next/field_count/field/record_count/current/
// deinit), csv_parse_line, csv_needs_quote, csv_emit_field, csv_emit_row and
// csv_unescape_field. Every expectation is a hand-computed RFC 4180 result;
// byte strings are compared with str_eq. CR (13) cannot be written as a
// string escape, so inputs containing one are assembled with StrBuilder.

@import("std");

test "CsvRow: build with push, read back with len/get/span" {
    var a: Allocator = c_allocator();
    var row: CsvRow = CsvRow.init(a);
    expect(row.len() == 0);
    expect(str_eq(row.get(0), ""));             // out of range -> empty
    var none: SpanPair = row.span(0);
    expect(none.off == 0);
    expect(none.len == 0);

    row.push(a, "alpha");
    row.push(a, "");
    row.push(a, "beta");
    expect(row.len() == 3);
    expect(str_eq(row.get(0), "alpha"));
    expect(str_eq(row.get(1), ""));
    expect(str_eq(row.get(2), "beta"));
    expect(str_eq(row.get(3), ""));             // still out of range

    // Fields are packed back to back in one buffer: 5 + 0 + 4 bytes.
    var s0: SpanPair = row.span(0);
    var s1: SpanPair = row.span(1);
    var s2: SpanPair = row.span(2);
    expect(s0.off == 0 and s0.len == 5);
    expect(s1.off == 5 and s1.len == 0);
    expect(s2.off == 5 and s2.len == 4);

    row.clear();
    expect(row.len() == 0);
    row.push(a, "x");
    expect(row.len() == 1);
    expect(str_eq(row.get(0), "x"));
    var after: SpanPair = row.span(0);
    expect(after.off == 0 and after.len == 1);  // clear rewound the buffer
    row.deinit(a);
}

test "CsvRow: push copies its bytes and grows past the initial capacity" {
    var a: Allocator = c_allocator();
    var row: CsvRow = CsvRow.init(a);

    // A mutable field that is overwritten after being pushed.
    var tmp: []u8 = alloc(a, u8, 3);
    tmp[0] = 97;                                // 'a'
    tmp[1] = 98;                                // 'b'
    tmp[2] = 99;                                // 'c'
    row.push(a, tmp);
    tmp[0] = 90;                                // 'Z' — must not reach the row
    free(a, tmp);
    expect(str_eq(row.get(0), "abc"));

    // 12 more 4-byte fields: 52 bytes over 13 spans, past both initial
    // capacities (16 data bytes, 4 spans).
    var i: usize = 0;
    while (i < 12) : (i += 1) {
        row.push(a, "wxyz");
    }
    expect(row.len() == 13);
    expect(str_eq(row.get(0), "abc"));
    var k: usize = 1;
    while (k < 13) : (k += 1) {
        expect(str_eq(row.get(k), "wxyz"));
    }
    var last: SpanPair = row.span(12);
    expect(last.off == 3 + 11 * 4);             // 3 + 44 = 47
    expect(last.len == 4);
    row.deinit(a);
}

test "csv_parse_line: unquoted fields, separator count + 1" {
    var a: Allocator = c_allocator();

    var r3: CsvRow = csv_parse_line(a, "a,bb,ccc");
    expect(r3.len() == 3);
    expect(str_eq(r3.get(0), "a"));
    expect(str_eq(r3.get(1), "bb"));
    expect(str_eq(r3.get(2), "ccc"));
    r3.deinit(a);

    var solo: CsvRow = csv_parse_line(a, "solo");
    expect(solo.len() == 1);
    expect(str_eq(solo.get(0), "solo"));
    solo.deinit(a);

    var empty: CsvRow = csv_parse_line(a, "");  // 0 separators -> 1 field
    expect(empty.len() == 1);
    expect(str_eq(empty.get(0), ""));
    empty.deinit(a);

    var comma: CsvRow = csv_parse_line(a, ","); // 1 separator -> 2 fields
    expect(comma.len() == 2);
    expect(str_eq(comma.get(0), ""));
    expect(str_eq(comma.get(1), ""));
    comma.deinit(a);

    var edges: CsvRow = csv_parse_line(a, ",a,");
    expect(edges.len() == 3);
    expect(str_eq(edges.get(0), ""));
    expect(str_eq(edges.get(1), "a"));
    expect(str_eq(edges.get(2), ""));
    edges.deinit(a);
}

test "csv_parse_line: spaces are data and are never trimmed" {
    var a: Allocator = c_allocator();
    var row: CsvRow = csv_parse_line(a, " a , b ");
    expect(row.len() == 2);
    expect(str_eq(row.get(0), " a "));
    expect(str_eq(row.get(1), " b "));
    expect(row.span(0).len == 3);
    row.deinit(a);

    // A quoted field keeps its interior spaces too, and the space AFTER a
    // closing quote is part of the same field (leniency rule 2).
    var q: CsvRow = csv_parse_line(a, "\" x \" ,y");
    expect(q.len() == 2);
    expect(str_eq(q.get(0), " x  "));           // " x " + the trailing space
    expect(str_eq(q.get(1), "y"));
    q.deinit(a);
}

test "csv_parse_line: quoted fields carry commas and doubled quotes" {
    var a: Allocator = c_allocator();

    var c1: CsvRow = csv_parse_line(a, "\"a,b\",c");
    expect(c1.len() == 2);
    expect(str_eq(c1.get(0), "a,b"));
    expect(str_eq(c1.get(1), "c"));
    c1.deinit(a);

    var c2: CsvRow = csv_parse_line(a, "\"say \"\"hi\"\"\",x");
    expect(c2.len() == 2);
    expect(str_eq(c2.get(0), "say \"hi\""));
    expect(str_eq(c2.get(1), "x"));
    c2.deinit(a);

    var c3: CsvRow = csv_parse_line(a, "\"\",\"\"");   // two quoted empties
    expect(c3.len() == 2);
    expect(str_eq(c3.get(0), ""));
    expect(str_eq(c3.get(1), ""));
    c3.deinit(a);

    var c4: CsvRow = csv_parse_line(a, "\"\"\"\"");    // "" inside quotes
    expect(c4.len() == 1);
    expect(str_eq(c4.get(0), "\""));
    expect(c4.span(0).len == 1);
    c4.deinit(a);

    var c5: CsvRow = csv_parse_line(a, "a,\"\",b");
    expect(c5.len() == 3);
    expect(str_eq(c5.get(1), ""));
    c5.deinit(a);
}

test "csv_parse_line: newlines and CR survive inside quotes" {
    var a: Allocator = c_allocator();

    var lf: CsvRow = csv_parse_line(a, "\"a\nb\",c");
    expect(lf.len() == 2);
    expect(str_eq(lf.get(0), "a\nb"));
    expect(lf.span(0).len == 3);
    expect(str_eq(lf.get(1), "c"));
    lf.deinit(a);

    // "a<CR>b",c  — assembled byte-wise because \r has no string escape.
    var b: StrBuilder = StrBuilder.init(a);
    b.append(a, "\"a");
    b.append_byte(a, 13);
    b.append(a, "b\",c");
    var src: []u8 = b.build(a);
    b.deinit(a);

    var want: StrBuilder = StrBuilder.init(a);
    want.append(a, "a");
    want.append_byte(a, 13);
    want.append(a, "b");
    var wantbytes: []u8 = want.build(a);
    want.deinit(a);

    var cr: CsvRow = csv_parse_line(a, src);
    expect(cr.len() == 2);
    expect(str_eq(cr.get(0), wantbytes));
    expect(str_eq(cr.get(1), "c"));
    cr.deinit(a);
    free(a, src);
    free(a, wantbytes);
}

test "csv_parse_line: the three documented leniency rules" {
    var a: Allocator = c_allocator();

    // 1. an unterminated quoted field runs to the end of the input
    var open: CsvRow = csv_parse_line(a, "\"abc");
    expect(open.len() == 1);
    expect(str_eq(open.get(0), "abc"));
    open.deinit(a);

    // 2. bytes after a closing quote join the same field
    var tail: CsvRow = csv_parse_line(a, "\"ab\"cd,e");
    expect(tail.len() == 2);
    expect(str_eq(tail.get(0), "abcd"));
    expect(str_eq(tail.get(1), "e"));
    tail.deinit(a);

    // 3. a quote inside an unquoted field is ordinary data
    var mid: CsvRow = csv_parse_line(a, "a\"b,c");
    expect(mid.len() == 2);
    expect(str_eq(mid.get(0), "a\"b"));
    mid.deinit(a);

    // backslash is NOT an escape: the field "a\" is the two bytes a and \
    var bs: CsvRow = csv_parse_line(a, "\"a\\\"");
    expect(bs.len() == 1);
    expect(str_eq(bs.get(0), "a\\"));
    expect(bs.span(0).len == 2);
    bs.deinit(a);
}

test "csv_parse_line: stops at the first unquoted terminator" {
    var a: Allocator = c_allocator();
    var row: CsvRow = csv_parse_line(a, "a,b\nc,d");
    expect(row.len() == 2);                     // the second line is ignored
    expect(str_eq(row.get(0), "a"));
    expect(str_eq(row.get(1), "b"));
    row.deinit(a);
}

test "CsvReader: LF records, with and without a trailing newline" {
    var a: Allocator = c_allocator();

    var r: CsvReader = CsvReader.init(a, "a,b\nc,d\n");
    expect(r.record_count() == 0);
    expect(r.next(a));
    expect(r.record_count() == 1);
    expect(r.field_count() == 2);
    expect(str_eq(r.field(0), "a"));
    expect(str_eq(r.field(1), "b"));
    expect(r.next(a));
    expect(str_eq(r.field(0), "c"));
    expect(str_eq(r.field(1), "d"));
    expect(!r.next(a));                         // trailing LF: no extra record
    expect(!r.next(a));                         // stays exhausted
    expect(r.record_count() == 2);
    r.deinit(a);

    var u: CsvReader = CsvReader.init(a, "a,b\nc,d");
    expect(u.next(a));
    expect(u.next(a));
    expect(str_eq(u.field(1), "d"));
    expect(!u.next(a));
    expect(u.record_count() == 2);
    u.deinit(a);

    var none: CsvReader = CsvReader.init(a, "");
    expect(!none.next(a));                      // empty input: no records
    expect(none.record_count() == 0);
    expect(none.field_count() == 0);
    none.deinit(a);
}

test "CsvReader: CRLF, bare CR and bare LF all terminate a record" {
    var a: Allocator = c_allocator();
    // "a,b" CRLF "c,d" CR "e,f" LF
    var b: StrBuilder = StrBuilder.init(a);
    b.append(a, "a,b");
    b.append_byte(a, 13);
    b.append_byte(a, 10);
    b.append(a, "c,d");
    b.append_byte(a, 13);
    b.append(a, "e,f");
    b.append_byte(a, 10);
    var src: []u8 = b.build(a);
    b.deinit(a);

    var r: CsvReader = CsvReader.init(a, src);
    expect(r.next(a));
    expect(r.field_count() == 2);
    expect(str_eq(r.field(0), "a"));
    expect(str_eq(r.field(1), "b"));            // CR is not part of the field
    expect(r.next(a));
    expect(str_eq(r.field(0), "c"));
    expect(str_eq(r.field(1), "d"));
    expect(r.next(a));
    expect(str_eq(r.field(0), "e"));
    expect(str_eq(r.field(1), "f"));
    expect(!r.next(a));
    expect(r.record_count() == 3);
    r.deinit(a);
    free(a, src);
}

test "CsvReader: a blank line is a record of one empty field" {
    var a: Allocator = c_allocator();
    var r: CsvReader = CsvReader.init(a, "a\n\nb\n");
    expect(r.next(a));
    expect(r.field_count() == 1);
    expect(str_eq(r.field(0), "a"));
    expect(r.next(a));
    expect(r.field_count() == 1);
    expect(str_eq(r.field(0), ""));             // the blank line
    expect(r.next(a));
    expect(str_eq(r.field(0), "b"));
    expect(!r.next(a));
    expect(r.record_count() == 3);
    r.deinit(a);
}

test "CsvReader: a quoted newline keeps one record across two lines" {
    var a: Allocator = c_allocator();
    var r: CsvReader = CsvReader.init(a, "id,note\n1,\"line1\nline2\"\n2,ok\n");

    expect(r.next(a));
    expect(r.field_count() == 2);
    expect(str_eq(r.field(0), "id"));
    expect(str_eq(r.field(1), "note"));

    expect(r.next(a));
    expect(r.field_count() == 2);
    expect(str_eq(r.field(0), "1"));
    expect(str_eq(r.field(1), "line1\nline2"));

    expect(r.next(a));
    expect(str_eq(r.field(0), "2"));
    expect(str_eq(r.field(1), "ok"));

    expect(!r.next(a));
    expect(r.record_count() == 3);              // 4 physical lines, 3 records
    r.deinit(a);
}

test "CsvReader: ragged records are accepted; missing fields read empty" {
    var a: Allocator = c_allocator();
    var r: CsvReader = CsvReader.init(a, "a,b,c\nd\ne,f\n");
    expect(r.next(a));
    expect(r.field_count() == 3);
    expect(str_eq(r.field(2), "c"));
    expect(str_eq(r.field(3), ""));             // out of range
    expect(str_eq(r.field(99), ""));
    expect(r.next(a));
    expect(r.field_count() == 1);
    expect(str_eq(r.field(0), "d"));
    expect(str_eq(r.field(1), ""));             // shorter record
    expect(r.next(a));
    expect(r.field_count() == 2);
    expect(str_eq(r.field(1), "f"));
    expect(!r.next(a));
    r.deinit(a);
}

test "csv_needs_quote: comma, quote, CR and LF only" {
    var a: Allocator = c_allocator();
    expect(!csv_needs_quote(""));
    expect(!csv_needs_quote("abc"));
    expect(!csv_needs_quote(" a "));            // spaces do not force quoting
    expect(!csv_needs_quote("a\tb"));           // nor does a tab
    expect(!csv_needs_quote("a\\b"));           // nor a backslash
    expect(csv_needs_quote("a,b"));
    expect(csv_needs_quote("a\"b"));
    expect(csv_needs_quote("\""));
    expect(csv_needs_quote("a\nb"));

    var b: StrBuilder = StrBuilder.init(a);
    b.append(a, "a");
    b.append_byte(a, 13);
    b.append(a, "b");
    var withcr: []u8 = b.build(a);
    b.deinit(a);
    expect(csv_needs_quote(withcr));
    free(a, withcr);
}

test "csv_emit_field: quotes only when required" {
    var a: Allocator = c_allocator();

    var plain: []u8 = csv_emit_field(a, "abc");
    expect(str_eq(plain, "abc"));               // a fresh copy, not quoted
    free(a, plain);

    var blank: []u8 = csv_emit_field(a, "");
    expect(blank.len == 0);                     // the empty field, not ""
    free(a, blank);

    var spaced: []u8 = csv_emit_field(a, " a ");
    expect(str_eq(spaced, " a "));
    free(a, spaced);

    var comma: []u8 = csv_emit_field(a, "a,b");
    expect(str_eq(comma, "\"a,b\""));
    expect(comma.len == 5);
    free(a, comma);

    var quoted: []u8 = csv_emit_field(a, "a\"b");
    expect(str_eq(quoted, "\"a\"\"b\""));       // 3 bytes -> 2 + 3 + 1 = 6
    expect(quoted.len == 6);
    free(a, quoted);

    var onequote: []u8 = csv_emit_field(a, "\"");
    expect(str_eq(onequote, "\"\"\"\""));       // 4 quote bytes
    expect(onequote.len == 4);
    free(a, onequote);

    var nl: []u8 = csv_emit_field(a, "a\nb");
    expect(str_eq(nl, "\"a\nb\""));
    free(a, nl);
}

test "csv_emit_row: comma-joined fields, no line terminator" {
    var a: Allocator = c_allocator();

    var empty: CsvRow = CsvRow.init(a);
    var e: []u8 = csv_emit_row(a, empty);
    expect(e.len == 0);                         // no fields -> empty line
    free(a, e);
    empty.push(a, "");
    var e1: []u8 = csv_emit_row(a, empty);
    expect(e1.len == 0);                        // one empty field -> same line
    free(a, e1);
    empty.deinit(a);

    var row: CsvRow = CsvRow.init(a);
    row.push(a, "a");
    row.push(a, "b");
    var ab: []u8 = csv_emit_row(a, row);
    expect(str_eq(ab, "a,b"));                  // no trailing newline
    free(a, ab);

    row.clear();
    row.push(a, "a,b");
    row.push(a, "c\"d");
    row.push(a, "");
    row.push(a, "plain");
    var hard: []u8 = csv_emit_row(a, row);
    expect(str_eq(hard, "\"a,b\",\"c\"\"d\",,plain"));
    free(a, hard);
    row.deinit(a);
}

test "round trip: csv_parse_line then csv_emit_row" {
    var a: Allocator = c_allocator();

    // a,"b,c","d""e",   -> fields: a | b,c | d"e | (empty)
    var row: CsvRow = csv_parse_line(a, "a,\"b,c\",\"d\"\"e\",");
    expect(row.len() == 4);
    expect(str_eq(row.get(0), "a"));
    expect(str_eq(row.get(1), "b,c"));
    expect(str_eq(row.get(2), "d\"e"));
    expect(str_eq(row.get(3), ""));
    var back: []u8 = csv_emit_row(a, row);
    expect(str_eq(back, "a,\"b,c\",\"d\"\"e\","));
    free(a, back);
    row.deinit(a);

    // Unnecessary quoting in the input is dropped by the re-emit.
    var over: CsvRow = csv_parse_line(a, "\"abc\",\"x\"");
    var tidy: []u8 = csv_emit_row(a, over);
    expect(str_eq(tidy, "abc,x"));
    free(a, tidy);
    over.deinit(a);

    // A quoted newline round-trips through the reader's current() row.
    var r: CsvReader = CsvReader.init(a, "x,\"y\nz\"\n");
    expect(r.next(a));
    var cur: CsvRow = r.current();
    expect(cur.len() == 2);
    expect(str_eq(cur.get(1), "y\nz"));
    var line: []u8 = csv_emit_row(a, cur);
    expect(str_eq(line, "x,\"y\nz\""));
    free(a, line);
    expect(!r.next(a));
    r.deinit(a);                                // cur shares these buffers
}

test "csv_unescape_field inverts csv_emit_field" {
    var a: Allocator = c_allocator();

    // Direct behaviour first.
    var verbatim: []u8 = csv_unescape_field(a, "raw text");
    expect(str_eq(verbatim, "raw text"));
    free(a, verbatim);

    var stripped: []u8 = csv_unescape_field(a, "\"a,b\"");
    expect(str_eq(stripped, "a,b"));
    free(a, stripped);

    var collapsed: []u8 = csv_unescape_field(a, "\"a\"\"b\"");
    expect(str_eq(collapsed, "a\"b"));
    free(a, collapsed);

    var lenient: []u8 = csv_unescape_field(a, "\"ab\"cd");
    expect(str_eq(lenient, "abcd"));            // tail after the close quote
    free(a, lenient);

    var unterminated: []u8 = csv_unescape_field(a, "\"abc");
    expect(str_eq(unterminated, "abc"));
    free(a, unterminated);

    var nothing: []u8 = csv_unescape_field(a, "");
    expect(nothing.len == 0);
    free(a, nothing);

    // emit -> unescape is the identity on every shape of field.
    var t0: []u8 = csv_emit_field(a, "");
    var u0: []u8 = csv_unescape_field(a, t0);
    expect(u0.len == 0);
    free(a, t0);
    free(a, u0);

    var t1: []u8 = csv_emit_field(a, "plain");
    var u1: []u8 = csv_unescape_field(a, t1);
    expect(str_eq(u1, "plain"));
    free(a, t1);
    free(a, u1);

    var t2: []u8 = csv_emit_field(a, "a,b");
    var u2: []u8 = csv_unescape_field(a, t2);
    expect(str_eq(u2, "a,b"));
    free(a, t2);
    free(a, u2);

    var t3: []u8 = csv_emit_field(a, "a\"b");
    var u3: []u8 = csv_unescape_field(a, t3);
    expect(str_eq(u3, "a\"b"));
    free(a, t3);
    free(a, u3);

    var t4: []u8 = csv_emit_field(a, "\"");
    var u4: []u8 = csv_unescape_field(a, t4);
    expect(str_eq(u4, "\""));
    free(a, t4);
    free(a, u4);

    var t5: []u8 = csv_emit_field(a, "a\nb");
    var u5: []u8 = csv_unescape_field(a, t5);
    expect(str_eq(u5, "a\nb"));
    free(a, t5);
    free(a, u5);

    var t6: []u8 = csv_emit_field(a, " sp ");
    var u6: []u8 = csv_unescape_field(a, t6);
    expect(str_eq(u6, " sp "));
    free(a, t6);
    free(a, u6);
}

test "a whole small document: read every field of every record" {
    var a: Allocator = c_allocator();
    var doc: []u8 = "name,qty,note\n\"Widget, large\",2,\"He said \"\"ok\"\"\"\nBolt,10,\nNut,,plain\n";
    var r: CsvReader = CsvReader.init(a, doc);

    expect(r.next(a));
    expect(r.field_count() == 3);
    expect(str_eq(r.field(0), "name"));
    expect(str_eq(r.field(1), "qty"));
    expect(str_eq(r.field(2), "note"));

    expect(r.next(a));
    expect(r.field_count() == 3);
    expect(str_eq(r.field(0), "Widget, large"));
    expect(str_eq(r.field(1), "2"));
    expect(str_eq(r.field(2), "He said \"ok\""));

    expect(r.next(a));
    expect(r.field_count() == 3);
    expect(str_eq(r.field(0), "Bolt"));
    expect(str_eq(r.field(1), "10"));
    expect(str_eq(r.field(2), ""));

    expect(r.next(a));
    expect(r.field_count() == 3);
    expect(str_eq(r.field(0), "Nut"));
    expect(str_eq(r.field(1), ""));
    expect(str_eq(r.field(2), "plain"));

    expect(!r.next(a));
    expect(r.record_count() == 4);

    // Re-emitting the last record reproduces its source line verbatim.
    var last: []u8 = csv_emit_row(a, r.current());
    expect(str_eq(last, "Nut,,plain"));
    free(a, last);
    r.deinit(a);
}

test "parse of an emitted row survives every awkward field" {
    var a: Allocator = c_allocator();
    var row: CsvRow = CsvRow.init(a);
    row.push(a, "");
    row.push(a, " leading and trailing ");
    row.push(a, "comma,inside");
    row.push(a, "quote\"inside");
    row.push(a, "newline\ninside");
    row.push(a, "\"fully quoted\"");
    var line: []u8 = csv_emit_row(a, row);
    // Hand-encoded: only fields 2..5 need quoting.
    expect(str_eq(line, ", leading and trailing ,\"comma,inside\",\"quote\"\"inside\",\"newline\ninside\",\"\"\"fully quoted\"\"\""));

    var back: CsvRow = csv_parse_line(a, line);
    expect(back.len() == 6);
    expect(str_eq(back.get(0), ""));
    expect(str_eq(back.get(1), " leading and trailing "));
    expect(str_eq(back.get(2), "comma,inside"));
    expect(str_eq(back.get(3), "quote\"inside"));
    expect(str_eq(back.get(4), "newline\ninside"));
    expect(str_eq(back.get(5), "\"fully quoted\""));
    back.deinit(a);
    free(a, line);
    row.deinit(a);
}
