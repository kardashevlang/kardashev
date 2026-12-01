// Native compiler front end. The host invokes cc on the generated C.
@import("modres.ks");
@import("sema.ks");
@import("emit.ks");
@import("std");

fn kc_usage() i32 {
    print("usage: kardc program|test INPUT STD_PATH OUTPUT [--assume-checked]");
    return 2;
}

// The resolver's byte offsets refer to the root and its imports in one
// concatenated source. The path identifies the compilation root.
fn kc_location(a: Allocator, root: []u8, pos: usize) StrBuilder {
    var line: StrBuilder = StrBuilder.init(a);
    line.append(a, root);
    line.append(a, ": byte ");
    line.append_i64(a, @as(i64, pos));
    line.append(a, ": ");
    return line;
}

fn kc_error(a: Allocator, root: []u8, pos: usize, code: i64, message: []u8) i32 {
    var line: StrBuilder = kc_location(a, root, pos);
    line.append_byte(a, 69); // E
    var number: []u8 = fmt_i64_pad(a, code, 4, true);
    line.append(a, number);
    free(a, number);
    line.append_byte(a, 32);
    line.append(a, message);
    print(line.buf[0..line.count]);
    line.deinit(a);
    return 1;
}

fn kc_resolve_message(code: i64) []u8 {
    if (code == 1) { return "invalid character or string literal"; }
    if (code == 2) { return "invalid integer literal"; }
    if (code == 200) { return "invalid syntax"; }
    if (code == 201) { return "test blocks cannot be marked pub"; }
    if (code == 291) { return "could not read imported file"; }
    if (code == 292) { return "import cycle"; }
    if (code == 293) { return "duplicate top-level name"; }
    return "invalid imported source";
}

fn kc_unsupported(a: Allocator, root: []u8, pos: usize, word: []u8, sema: bool) i32 {
    var line: StrBuilder = kc_location(a, root, pos);
    if (sema) {
        line.append(a, "semantic checker does not support ");
    } else {
        line.append(a, "C emitter does not support ");
    }
    line.append(a, word);
    if (sema) {
        line.append(a, ". Use --assume-checked for previously validated input.");
    }
    print(line.buf[0..line.count]);
    line.deinit(a);
    return 3;
}

pub fn main() i32 {
    var argc: i64 = @argc();
    if (argc != 5 and argc != 6) { return kc_usage(); }
    var a: Allocator = c_allocator();
    var mode: []u8 = @arg(a, 1);
    var test_mode: bool = str_eq(mode, "test");
    if (!test_mode and !str_eq(mode, "program")) { return kc_usage(); }
    var assume_checked: bool = argc == 6;
    if (assume_checked and !str_eq(@arg(a, 5), "--assume-checked")) {
        return kc_usage();
    }
    var input: []u8 = @arg(a, 2);
    var std_path: []u8 = @arg(a, 3);
    var output: []u8 = @arg(a, 4);
    var m: MrOut = mr_resolve(a, input, std_path);
    if (m.kind == MR_ERROR) {
        return kc_error(a, input, m.pos, m.code, kc_resolve_message(m.code));
    }
    if (m.kind == MR_SKIP_STD) {
        return kc_error(a, input, m.pos, 291, "could not read the standard library");
    }

    // Check instantiated bodies and their callers in one module. The
    // emitter still needs the original generic declarations and call sites.
    var g: SgOut = sg_expand(a, m.src, m.nodes, m.root);
    if (g.code != 0) {
        return kc_error(a, input, g.pos, g.code, "invalid generic instantiation");
    }
    var sd: SsDet = SsDet.init(g.src, g.nodes, g.root);
    if (g.skip) {
        sd.hit("generic-param", g.pos);
    } else {
        sd = ss_detect(g.src, g.nodes, g.root);
    }
    if (!sd.found) {
        var v: SsOut = ss_verdict(a, g.src, g.nodes, g.root);
        if (v.code != 0) {
            return kc_error(a, input, v.pos, v.code, "semantic check failed");
        }
    }
    var ed: Det = es_detect_mode(m.src, m.nodes, m.root, !test_mode);
    if (ed.found and str_eq(ed.word, "nomain")) {
        return kc_error(a, input, ed.pos, 150, "program has no fn main");
    }
    if (sd.found and !assume_checked) {
        return kc_unsupported(a, input, sd.pos, sd.word, true);
    }
    if (ed.found) {
        return kc_unsupported(a, input, ed.pos, ed.word, false);
    }

    var c: []u8 = "";
    if (test_mode) {
        c = es_emit_test(a, m.src, m.nodes, m.root);
    } else {
        c = es_emit_program(a, m.src, m.nodes, m.root);
    }
    if (!@writeFile(output, c)) {
        var line: StrBuilder = StrBuilder.init(a);
        line.append(a, output);
        line.append(a, ": cannot write generated C");
        print(line.buf[0..line.count]);
        line.deinit(a);
        return 1;
    }
    return 0;
}
