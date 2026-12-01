// sema_suite.ks — in-language tests for the self-hosted stage-29 sema
// mirror (v0.188, `selfhost/sema.ks`): the subset detector's verdicts +
// first-hit positions, and the checker's first-diagnostic codes + byte
// positions, over hand-laid single-file sources. Stage 28 added the
// aggregate data surface — strings, slices, arrays, indexing, slicing,
// `.len`, `@as` and the allocator builtins; stage 29 added plain structs.
//
// Run: kard test tests/selfhost/sema_suite.ks (driven from
// `crates/kardc/tests/selfhost_sema.rs` so it is part of `cargo test`).
// The differential corpus compares these verdicts against the REAL Rust
// `sema::check` statistically; this suite pins the corners by hand.

@import("../../selfhost/lexer.ks");
@import("../../selfhost/ast.ks");
@import("../../selfhost/parser.ks");
@import("../../selfhost/sema.ks");
@import("std");

// Lex + parse `src` with the self-hosted toolchain (suite sources must be
// lexically and syntactically valid).
fn sh_parse(a: Allocator, src: []u8) Parser {
    var toks: ArrayList(Token) = ArrayList(Token).init(a);
    var lx: Lexer = Lexer.init(src);
    var t: Token = lx.next();
    while (t.kind != TK_EOF and t.kind != TK_ERROR) {
        toks.push(a, t);
        t = lx.next();
    }
    toks.push(a, Token{ .kind = TK_EOF, .off = src.len, .len = 0 });
    var p: Parser = Parser.init(a, src, toks.items[0..toks.count]);
    var items: i32 = p.parse_module(a) catch 0 - 1;
    if (items < 0) {
        p.root = 0 - 1;
    }
    return p;
}

/// The detector verdict for `src`.
fn sh_detect(a: Allocator, src: []u8) SsDet {
    var p: Parser = sh_parse(a, src);
    return ss_detect(src, p.nodes, p.root);
}

/// The checker verdict for an in-subset `src` (code 0 = OK).
fn sh_check(a: Allocator, src: []u8) SsOut {
    var p: Parser = sh_parse(a, src);
    return ss_verdict(a, src, p.nodes, p.root);
}

test "large modules retain every binding and discard locals when a deep scope closes" {
    var a: Allocator = c_allocator();
    var src: StrBuilder = StrBuilder.init(a);
    var i: i64 = 0;
    while (i < 1025) : (i += 1) {
        src.append(a, "fn f");
        src.append_i64(a, i);
        src.append(a, "() void {} const c");
        src.append_i64(a, i);
        src.append(a, " = 0;\n");
    }
    src.append(a, "fn main() void { f1024(); print(c1024);\n");
    i = 0;
    while (i < 8193) : (i += 1) {
        src.append(a, "var x");
        src.append_i64(a, i);
        src.append(a, " = 0;\n");
    }
    src.append(a, "print(x8192);\n");
    i = 0;
    while (i < 256) : (i += 1) { src.append(a, "{"); }
    src.append(a, "{ var inner = 1; } print(");
    var error_pos: usize = src.count;
    src.append(a, "inner);");
    i = 0;
    while (i < 256) : (i += 1) { src.append(a, "}"); }
    src.append(a, "}");

    // The late function, constant and local are all visible. Only the
    // reference to the local whose innermost brace has closed is invalid.
    var v: SsOut = sh_check(a, src.buf[0..src.count]);
    expect(v.code == 100);
    expect(v.pos == error_pos);
    src.deinit(a);
}

test "detector: the scalar core is in-subset" {
    var a: Allocator = c_allocator();
    var d: SsDet = sh_detect(a, "const N: i64 = 2 + 3;\nfn f(x: u16) u16 { return x; }\npub fn main() void {\n    var i: i64 = 0;\n    while (i < N) : (i += 1) {\n        defer print(i);\n        if (i == 1) { continue; }\n    }\n}\ntest \"t\" { expect(true); }");
    expect(!d.found);
}

test "methods resolve Self in the callee and check arguments in the caller" {
    var a: Allocator = c_allocator();
    var src: []u8 = "const A = struct { n: i64, fn init(n: i64) Self { return Self{ .n = n }; } fn get(self: Self) i64 { return self.n; } fn inc(self: *Self, b: B) void { self.n += b.n; } }; const B = struct { n: i64, fn apply(self: Self, p: *A) i64 { p.inc(Self{ .n = self.n }); return p.get(); } }; fn f() i64 { var x = A.init(0); return B.apply(B{ .n = 4 }, &x); }";
    var det: SsDet = sh_detect(a, src);
    expect(!det.found);
    var good: SsOut = sh_check(a, src);
    expect(good.code == 0);
}

test "auto-borrow on a const receiver diagnoses its first byte" {
    var a: Allocator = c_allocator();
    var src: []u8 = "const S = struct { fn touch(self: *Self) void {} }; fn f() void { const x = S{}; x.touch(); }";
    var bad: SsOut = sh_check(a, src);
    expect(bad.code == 233);
    expect(bad.pos == 81);
}

test "detector: first-hit words and positions" {
    var a: Allocator = c_allocator();
    var d1: SsDet = sh_detect(a, "pub fn main() void { var x: f64 = 1.5; }");
    expect(!d1.found);
    var d2: SsDet = sh_detect(a, "pub fn main() void { var s: ?i64 = 5; }");
    expect(!d2.found);
    // An out-of-subset statement form.
    var d3: SsDet = sh_detect(a, "pub fn main() void { switch (1) { else => { print(0); } } }");
    expect(str_eq(d3.word, "stmt"));
    expect(d3.pos == 21);
    // An assignment place must be a NAME, a FIELD chain or an `[i]` chain
    // (stage 29 added the field form); any other root — a call here — is
    // `place` at that expression.
    var d4: SsDet = sh_detect(a, "pub fn main() void { f()[0] = 1; }");
    expect(str_eq(d4.word, "place"));
    expect(d4.pos == 21);
    // A labeled loop.
    var d5: SsDet = sh_detect(a, "pub fn main() void { l: while (true) { break :l; } }");
    expect(str_eq(d5.word, "label"));
    // A comptime parameter.
    var d6: SsDet = sh_detect(a, "fn g(comptime T: type, x: i64) i64 { return x; }\npub fn main() void { print(g(i64, 1)); }");
    expect(str_eq(d6.word, "generic-param"));
    expect(d6.pos == 5);
    // Unknown builtins are reported at the call.
    var d7: SsDet = sh_detect(a, "pub fn main() void { print(@unknown(i64)); }");
    expect(str_eq(d7.word, "expr"));
    expect(d7.pos == 27);
    // A TYPE-NAME argument (`@as`'s first, `alloc`'s second) is resolved as
    // a type, never walked as a value: an out-of-subset spelling is
    // `type-name` at the argument.
    var d8: SsDet = sh_detect(a, "pub fn main() void { var n: i64 = 1; print(@as(Unresolved, n)); }");
    expect(str_eq(d8.word, "type-name"));
    expect(d8.pos == 47);
}

test "detector: the aggregate data surface is in-subset (stage 28)" {
    var a: Allocator = c_allocator();
    var d: SsDet = sh_detect(a, "pub fn main() void {\n    var al: Allocator = c_allocator();\n    var xs: []i64 = alloc(al, i64, 2);\n    xs[0] = 7;\n    xs[1] = @as(i64, xs.len);\n    var fixed: [3]u8 = [3]u8{ 1, 2, 3 };\n    var view: []u8 = fixed[0..2];\n    print(view.len);\n    print(\"hi\");\n    free(al, xs);\n}");
    expect(!d.found);
}

test "checker: the aggregate data surface checks clean" {
    var a: Allocator = c_allocator();
    var v: SsOut = sh_check(a, "pub fn main() void {\n    var al: Allocator = c_allocator();\n    var xs: []i64 = alloc(al, i64, 2);\n    xs[0] = 7;\n    xs[1] = @as(i64, xs.len);\n    var fixed: [3]u8 = [3]u8{ 1, 2, 3 };\n    var view: []u8 = fixed[0..2];\n    print(view.len);\n    print(\"hi\");\n    free(al, xs);\n}");
    expect(v.code == 0);
}

test "checker: aggregate diagnostics — E0220 / E0221 / E0223 / E0232 / E0242" {
    var a: Allocator = c_allocator();
    // Indexing a non-array, non-slice: E0220 at the INDEX expression (its
    // span starts at the base).
    var v1: SsOut = sh_check(a, "pub fn main() void { var n: i64 = 1; print(n[0]); }");
    expect(v1.code == 220);
    expect(v1.pos == 43);
    // An array literal with the wrong element count: E0221 at the literal.
    var v2: SsOut = sh_check(a, "pub fn main() void { var xs: [2]i64 = [2]i64{ 1 }; }");
    expect(v2.code == 221);
    expect(v2.pos == 38);
    // Assigning to an element of a `const` array: E0223 at the place. (A
    // SLICE element assigns regardless — a slice is a mutable view.)
    var v3: SsOut = sh_check(a, "pub fn main() void { const xs: [2]i64 = [2]i64{ 1, 2 }; xs[0] = 5; }");
    expect(v3.code == 223);
    expect(v3.pos == 56);
    // Slicing an array that is not an addressable place: E0232 at the
    // slice expression (its span starts at the base literal).
    var v4: SsOut = sh_check(a, "pub fn main() void { var v: []i64 = [2]i64{ 1, 2 }[0..1]; }");
    expect(v4.code == 232);
    expect(v4.pos == 36);
    // `free` of a non-slice: E0242 at the second argument.
    var v5: SsOut = sh_check(a, "pub fn main() void { var al: Allocator = c_allocator(); free(al, 1); }");
    expect(v5.code == 242);
    expect(v5.pos == 65);
}

test "checker: `.len`, `@as` and array-element types" {
    var a: Allocator = c_allocator();
    // `.len` is the only field an aggregate has; anything else is E0165 at
    // the field access.
    var v1: SsOut = sh_check(a, "pub fn main() void { var s: []u8 = \"ab\"; print(s.foo); }");
    expect(v1.code == 165);
    expect(v1.pos == 47);
    // A non-numeric `@as` target is E0321 at the type argument.
    var v2: SsOut = sh_check(a, "pub fn main() void { print(@as(bool, 1)); }");
    expect(v2.code == 321);
    expect(v2.pos == 31);
    // An array element of the wrong type is E0110 at the ELEMENT.
    var v3: SsOut = sh_check(a, "pub fn main() void { var xs: [2]bool = [2]bool{ true, 3 }; }");
    expect(v3.code == 110);
    expect(v3.pos == 54);
    // A string prints; a bare array does not (E0110 at the argument).
    var v4: SsOut = sh_check(a, "pub fn main() void { print(\"hi\"); }");
    expect(v4.code == 0);
    var v5: SsOut = sh_check(a, "pub fn main() void { var xs: [2]i64 = [2]i64{ 1, 2 }; print(xs); }");
    expect(v5.code == 110);
    expect(v5.pos == 60);
}

test "checker: a clean scalar program is OK" {
    var a: Allocator = c_allocator();
    var v: SsOut = sh_check(a, "const K: i64 = 40 + 2;\nfn add(x: i64, y: i64) i64 { return x + y; }\npub fn main() void {\n    var t: i64 = add(K, 8);\n    print(t);\n}");
    expect(v.code == 0);
}

test "checker: pass order — builtin redefinition wins over a later const error" {
    var a: Allocator = c_allocator();
    // The const error (E0131) is EARLIER in the source, but pass 1 (fns)
    // runs before pass 2 (consts): E0101 at the fn item.
    var v: SsOut = sh_check(a, "const X: i64 = MISSING;\nfn print(x: i64) void {}\npub fn main() void {}");
    expect(v.code == 101);
    expect(v.pos == 24);
}

test "checker: const diagnostics — E0311 / E0130 / E0131 / E0132 / E0110" {
    var a: Allocator = c_allocator();
    // A call to a DECLARED fn in a const initializer is E0311 at the call.
    var v1: SsOut = sh_check(a, "fn f() i64 { return 1; }\nconst X = f();\npub fn main() void { print(X); }");
    expect(v1.code == 311);
    expect(v1.pos == 35);
    // A call to an UNKNOWN callee falls through to const-eval's E0130.
    var v2: SsOut = sh_check(a, "const X = g();\npub fn main() void { print(X); }");
    expect(v2.code == 130);
    expect(v2.pos == 10);
    // A forward const reference is E0131 at the identifier.
    var v3: SsOut = sh_check(a, "const A: i64 = B;\nconst B: i64 = 2;\npub fn main() void {}");
    expect(v3.code == 131);
    expect(v3.pos == 15);
    // A const type error is E0132 at the operator node.
    var v4: SsOut = sh_check(a, "const X = 1 + true;\npub fn main() void {}");
    expect(v4.code == 132);
    // An annotated const whose folded kind mismatches is E0110 at the value.
    var v5: SsOut = sh_check(a, "const B: bool = 3;\npub fn main() void {}");
    expect(v5.code == 110);
    expect(v5.pos == 16);
}

test "checker: body spans — operand vs operator vs statement" {
    var a: Allocator = c_allocator();
    // An unknown name in a call argument: E0100 at the identifier.
    var v1: SsOut = sh_check(a, "pub fn main() void { print(zzz); }");
    expect(v1.code == 100);
    expect(v1.pos == 27);
    // Assigning to a const: E0110 at the STATEMENT.
    var v2: SsOut = sh_check(a, "pub fn main() void { const c: i64 = 1; c = 2; }");
    expect(v2.code == 110);
    expect(v2.pos == 39);
    // A same-type mismatch: E0110 at the OPERATOR node (its span start is
    // the lhs's start).
    var v3: SsOut = sh_check(a, "pub fn main() void { var a: u8 = 1; var b: i64 = 2; print(a + b); }");
    expect(v3.code == 110);
    expect(v3.pos == 58);
    // `and` reports the lhs operand first.
    var v4: SsOut = sh_check(a, "pub fn main() void { if (1 and true) { print(1); } }");
    expect(v4.code == 110);
    expect(v4.pos == 25);
}

test "checker: literal anchoring order — a flexible lhs checks the rhs first" {
    var a: Allocator = c_allocator();
    // `5 < missing`: the lhs is a flexible literal, so the CONCRETE rhs
    // anchors — and is checked first: E0100 at `missing`.
    var v: SsOut = sh_check(a, "pub fn main() void { if (5 < missing) { print(1); } }");
    expect(v.code == 100);
    expect(v.pos == 29);
}

test "checker: loop / test gates — E0120 and E0140" {
    var a: Allocator = c_allocator();
    var v1: SsOut = sh_check(a, "pub fn main() void { break; }");
    expect(v1.code == 120);
    expect(v1.pos == 21);
    var v2: SsOut = sh_check(a, "pub fn main() void { expect(true); }");
    expect(v2.code == 140);
    expect(v2.pos == 21);
    // Inside a test block, `expect` is fine and a bad argument is E0110
    // at the argument.
    var v3: SsOut = sh_check(a, "test \"t\" { expect(7); }");
    expect(v3.code == 110);
    expect(v3.pos == 18);
}

test "checker: scope death and shadowing" {
    var a: Allocator = c_allocator();
    // A block-scoped name dies with its block: E0100 at the later use.
    var v1: SsOut = sh_check(a, "pub fn main() void { { var t: i64 = 5; print(t); } print(t); }");
    expect(v1.code == 100);
    expect(v1.pos == 57);
    // Shadowing a const with a var makes the name assignable.
    var v2: SsOut = sh_check(a, "const K: i64 = 7;\npub fn main() void { var K: i64 = 9; K = 1; print(K); }");
    expect(v2.code == 0);
}

test "checker: calls — arity at the call, argument type at the argument" {
    var a: Allocator = c_allocator();
    var v1: SsOut = sh_check(a, "fn f(a: i64) i64 { return a; }\npub fn main() void { print(f(1, 2)); }");
    expect(v1.code == 110);
    expect(v1.pos == 58);
    var v2: SsOut = sh_check(a, "fn f(a: bool) void {}\npub fn main() void { f(5); }");
    expect(v2.code == 110);
    expect(v2.pos == 45);
    var v3: SsOut = sh_check(a, "pub fn main() void { nothere(); }");
    expect(v3.code == 100);
    expect(v3.pos == 21);
}

test "detector: plain structs are in-subset (stage 29)" {
    var a: Allocator = c_allocator();
    var d: SsDet = sh_detect(a, "const P = struct { x: i64, y: i64 };\nconst L = struct { a: P, tag: []u8 };\nfn dx(l: L) i64 { return l.a.x; }\npub fn main() void {\n    var p: P = P{ .x = 1, .y = 2 };\n    var l: L = L{ .a = p, .tag = \"s\" };\n    l.a.x = 3;\n    print(dx(l) + l.tag.len);\n}");
    expect(!d.found);
    var d2: SsDet = sh_detect(a, "const P = struct {\n    x: i64,\n\n    fn get(self: P) i64 { return self.x; }\n};\npub fn main() void {}");
    expect(!d2.found);
}

test "checker: struct declaration diagnostics — E0160 / E0161 / E0162" {
    var a: Allocator = c_allocator();
    // A field naming a struct declared LATER is a forward reference.
    var v1: SsOut = sh_check(a, "const A = struct { b: B };\nconst B = struct { n: i64 };\npub fn main() void {}");
    expect(v1.code == 160);
    expect(v1.pos == 22);
    // An unknown field type.
    var v2: SsOut = sh_check(a, "const A = struct { n: Nope };\npub fn main() void {}");
    expect(v2.code == 161);
    expect(v2.pos == 22);
    // A repeated field name, reported at the SECOND field.
    var v3: SsOut = sh_check(a, "const A = struct { n: i64, n: i64 };\npub fn main() void {}");
    expect(v3.code == 162);
    expect(v3.pos == 27);
}

test "checker: struct literal diagnostics — E0163 / E0164" {
    var a: Allocator = c_allocator();
    var v1: SsOut = sh_check(a, "pub fn main() void { var p = Nope{ .x = 1 }; }");
    expect(v1.code == 163);
    expect(v1.pos == 29);
    // A field initialized twice: E0164 at the SECOND initializer.
    var v2: SsOut = sh_check(a, "const P = struct { x: i64 };\npub fn main() void { var p: P = P{ .x = 1, .x = 2 }; }");
    expect(v2.code == 164);
    expect(v2.pos == 72);
    // A field never initialized: E0164 at the LITERAL.
    var v3: SsOut = sh_check(a, "const P = struct { x: i64, y: i64 };\npub fn main() void { var p: P = P{ .x = 1 }; }");
    expect(v3.code == 164);
    expect(v3.pos == 69);
}

test "checker: fields — E0166 / E0167 / E0168" {
    var a: Allocator = c_allocator();
    // A field the struct does not declare. The access span starts at the
    // ROOT of the postfix chain, not at the field name.
    var v1: SsOut = sh_check(a, "const P = struct { x: i64 };\npub fn main() void { var p: P = P{ .x = 1 }; print(p.z); }");
    expect(v1.code == 166);
    expect(v1.pos == 80);
    // Assigning a field through a `const` binding.
    var v2: SsOut = sh_check(a, "const P = struct { x: i64 };\npub fn main() void { const p: P = P{ .x = 1 }; p.x = 2; }");
    expect(v2.code == 167);
    expect(v2.pos == 76);
    // Struct values never compare.
    var v3: SsOut = sh_check(a, "const P = struct { x: i64 };\npub fn main() void { var p: P = P{ .x = 1 }; if (p == p) { print(1); } }");
    expect(v3.code == 168);
    expect(v3.pos == 78);
}
