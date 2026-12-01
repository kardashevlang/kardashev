// The native semantic checker operates on one resolved AST. ss_detect
// identifies unsupported constructs before ss_verdict checks declarations,
// constants, functions, struct methods and tests. ss_verdict reports the
// first diagnostic as a code and byte offset in the concatenated source.
// Pass order, name lookup and operand checks follow the Rust checker so
// the first diagnostic agrees even when a program has several errors.

@import("ast.ks");
@import("sema_generics.ks");
@import("sema_errors.ks");
@import("std");

// --- the scalar type codes ----------------------------------------------------

pub const SY_NONE: i64 = 0 - 1;
pub const SY_I32: i64 = 0;
pub const SY_I64: i64 = 1;
pub const SY_BOOL: i64 = 2;
pub const SY_VOID: i64 = 3;
pub const SY_U8: i64 = 4;
pub const SY_USIZE: i64 = 5;
pub const SY_I8: i64 = 6;
pub const SY_I16: i64 = 7;
pub const SY_U16: i64 = 8;
pub const SY_U32: i64 = 9;
pub const SY_U64: i64 = 10;
/// The `Allocator` interface value (`Type::Allocator`, SPEC §16), v0.187:
/// an opaque first-class value — it binds, passes and returns, but it is
/// not numeric and never compares (§3).
pub const SY_ALLOC: i64 = 11;
pub const SY_F64: i64 = 12;

// Every non-scalar type is a code BAND, and a band's OFFSET is an index
// into one of the checker's INTERNED tables — the `StructTable` mirror. So
// `Type::Struct(id)` is `SY_STRUCT_BASE + id` (declaration order, exactly
// the Rust id), and `[]T` / `[N]T` / `*T` are their band base plus the
// dedup-append index of the element / `(element, length)` / pointee. Because
// interning dedups structurally — as `intern_slice` / `intern_array` /
// `intern_ptr` do — TYPE EQUALITY IS CODE EQUALITY, which is the one
// property the whole checker leans on.
//
// v0.187 packed a slice's element into the code arithmetically
// (`SY_SLICE_BASE + elem`); stage 29 admits STRUCT elements, whose codes
// are far larger than the scalar set, so the arithmetic form would collide
// with the neighbouring bands. Interning every composite removes the
// question — and is what the Rust side has always done.
pub const SY_STRUCT_BASE: i64 = 1000000;
pub const SY_SLICE_BASE: i64 = 2000000;
pub const SY_ARR_BASE: i64 = 3000000;
pub const SY_PTR_BASE: i64 = 4000000;

/// `Type::Struct(id)` — the id is the struct's declaration index.
pub fn sy_struct_of(id: i64) i64 {
    return SY_STRUCT_BASE + id;
}

pub fn sy_is_struct(t: i64) bool {
    return t >= SY_STRUCT_BASE and t < SY_SLICE_BASE;
}

pub fn sy_struct_id(t: i64) i64 {
    return t - SY_STRUCT_BASE;
}

pub fn sy_is_slice(t: i64) bool {
    return t >= SY_SLICE_BASE and t < SY_ARR_BASE;
}

pub fn sy_is_arr(t: i64) bool {
    return t >= SY_ARR_BASE and t < SY_PTR_BASE;
}

pub fn sy_is_ptr(t: i64) bool {
    return t >= SY_PTR_BASE and t < SY_OPTIONAL_BASE;
}

/// Aggregate values rejected by the comparison operators (§3).
/// Struct comparisons have their own diagnostic (E0168).
pub fn sy_is_aggregate(t: i64) bool {
    return sy_is_slice(t) or sy_is_arr(t) or sy_is_optional(t) or sy_is_error_union(t);
}

/// Builtin scalar type names.
pub fn sy_from_name(name: []u8) i64 {
    if (str_eq(name, "f64")) { return SY_F64; }
    if (str_eq(name, "i32")) { return SY_I32; }
    if (str_eq(name, "i64")) { return SY_I64; }
    if (str_eq(name, "bool")) { return SY_BOOL; }
    if (str_eq(name, "void")) { return SY_VOID; }
    if (str_eq(name, "u8")) { return SY_U8; }
    if (str_eq(name, "usize")) { return SY_USIZE; }
    if (str_eq(name, "i8")) { return SY_I8; }
    if (str_eq(name, "i16")) { return SY_I16; }
    if (str_eq(name, "u16")) { return SY_U16; }
    if (str_eq(name, "u32")) { return SY_U32; }
    if (str_eq(name, "u64")) { return SY_U64; }
    if (str_eq(name, "Allocator")) { return SY_ALLOC; }
    return SY_NONE;
}

/// `Type::is_int`: the nine integer widths — and nothing else (v0.187: the
/// composite bands and `Allocator` are emphatically not integers).
pub fn sy_is_int(t: i64) bool {
    return t == SY_I8 or t == SY_I16 or t == SY_I32 or t == SY_I64 or t == SY_U8 or t == SY_U16 or t == SY_U32 or t == SY_U64 or t == SY_USIZE;
}

/// Explicit casts accept either an integer or a floating-point value.
pub fn sy_is_numeric(t: i64) bool {
    return sy_is_int(t) or t == SY_F64;
}

/// `Type::is_signed` over the subset ints.
pub fn sy_is_signed(t: i64) bool {
    return t == SY_I8 or t == SY_I16 or t == SY_I32 or t == SY_I64;
}

fn ss_runtime_builtin(name: []u8) bool {
    return str_eq(name, "argc") or str_eq(name, "arg") or str_eq(name, "readFile") or str_eq(name, "readLine") or str_eq(name, "writeFile") or str_eq(name, "appendFile") or str_eq(name, "panic");
}

// --- the semantic subset detector --------------------------------------------

/// The detector's verdict: `found` with the FIRST out-of-subset construct's
/// word + byte position, in a fixed depth-first walk (items in source
/// order; per fn params → return → body; per statement/expression,
/// children in field order — the Rust twin transcribes this exactly).
pub const SsDet = struct {
    src: []u8,
    nodes: []Node,
    found: bool,
    word: []u8,
    pos: usize,
    // The head of the flattened item chain: a type NAME may also spell a
    // struct DECLARED anywhere in the module (Pass 0a interns them all
    // before any signature resolves, so forward references are fine), and
    // the detector has to agree with that — hence the re-scan below rather
    // than a table.
    root: i32,
    in_method: bool,

    fn init(src: []u8, nodes: []Node, root: i32) SsDet {
        return SsDet{ .src = src, .nodes = nodes, .found = false, .word = "", .pos = 0, .root = root, .in_method = false };
    }

    /// Whether `name` spells a struct declared in this module.
    fn d_is_struct_name(self: *SsDet, name: []u8) bool {
        var cur: i32 = self.root;
        while (cur >= 0) {
            var u: usize = @as(usize, cur);
            if (self.nodes[u].kind == ND_STRUCT) {
                if (str_eq(self.dname(cur), name)) { return true; }
            }
            cur = self.nodes[u].next;
        }
        return false;
    }

    fn hit(self: *SsDet, word: []u8, pos: usize) void {
        if (self.found) { return; }
        self.found = true;
        self.word = word;
        self.pos = pos;
    }

    fn dname(self: *SsDet, n: i32) []u8 {
        var u: usize = @as(usize, n);
        return self.src[self.nodes[u].xoff .. self.nodes[u].xoff + self.nodes[u].xlen];
    }

    /// Check a concrete type spelling. Self and @This() name the owning
    /// struct inside its method signatures and bodies.
    fn d_type(self: *SsDet, n: i32) void {
        if (self.found or n < 0) { return; }
        var u: usize = @as(usize, n);
        var composite: i64 = F_ARRPARAM | F_ERRSET | F_APP;
        if ((self.nodes[u].flags & composite) != 0) {
            self.hit("type-form", self.nodes[u].off);
            return;
        }
        if ((self.nodes[u].flags & F_THIS) != 0) {
            if (self.in_method) { return; }
            self.hit("type-name", self.nodes[u].off);
            return;
        }
        var name: []u8 = self.dname(n);
        if (self.in_method and str_eq(name, "Self")) { return; }
        if (sy_from_name(name) == SY_NONE and !self.d_is_struct_name(name)) {
            self.hit("type-name", self.nodes[u].off);
        }
    }

    /// Type-name arguments to builtins resolve as types independently of
    /// local value bindings.
    fn d_targ(self: *SsDet, n: i32) void {
        if (self.found or n < 0) { return; }
        var u: usize = @as(usize, n);
        if (self.nodes[u].kind != ND_IDENT) {
            self.hit("type-name", self.nodes[u].off);
            return;
        }
        var name: []u8 = self.dname(n);
        if (self.in_method and str_eq(name, "Self")) { return; }
        if (sy_from_name(name) == SY_NONE and !self.d_is_struct_name(name)) {
            self.hit("type-name", self.nodes[u].off);
        }
    }

    /// Walk an argument / element chain in order.
    fn d_args(self: *SsDet, head: i32) void {
        var arg: i32 = head;
        while (arg >= 0) {
            self.d_expr(arg);
            if (self.found) { return; }
            arg = self.nodes[@as(usize, arg)].next;
        }
    }

    /// The length of an argument / element chain.
    fn d_count(self: *SsDet, head: i32) i64 {
        var cnt: i64 = 0;
        var arg: i32 = head;
        while (arg >= 0) {
            cnt += 1;
            arg = self.nodes[@as(usize, arg)].next;
        }
        return cnt;
    }

    /// A call. The allocator builtins (`c_allocator` / `alloc` / `free`,
    /// SPEC §16) joined the subset in stage 28. Only `alloc` needs a
    /// bespoke walk: its second argument is a TYPE slot, and sema checks
    /// the allocator and the count BEFORE resolving it — and, when the
    /// argument count is wrong, never resolves it at all (the recovery path
    /// value-checks the first argument and everything from the third on,
    /// deliberately skipping the slot that would hold a type name).
    fn d_call(self: *SsDet, n: i32) void {
        var u: usize = @as(usize, n);
        var a0: i32 = self.nodes[u].a;
        if (!str_eq(self.dname(n), "alloc")) {
            self.d_args(a0);
            return;
        }
        if (self.d_count(a0) != 3) {
            self.d_expr(a0);
            if (self.found or a0 < 0) { return; }
            var a1r: i32 = self.nodes[@as(usize, a0)].next;
            if (a1r < 0) { return; }
            self.d_args(self.nodes[@as(usize, a1r)].next);
            return;
        }
        var a1: i32 = self.nodes[@as(usize, a0)].next;
        var a2: i32 = self.nodes[@as(usize, a1)].next;
        self.d_expr(a0);
        if (self.found) { return; }
        self.d_expr(a2);
        if (self.found) { return; }
        self.d_targ(a1);
    }

    fn d_expr(self: *SsDet, n: i32) void {
        if (self.found or n < 0) { return; }
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_NULL or k == ND_ERRLIT) { return; }
        if (k == ND_TRY or k == ND_UNWRAP) {
            self.d_expr(self.nodes[u].a);
            return;
        }
        if (k == ND_ORELSE or k == ND_CATCH) {
            self.d_expr(self.nodes[u].a);
            self.d_expr(self.nodes[u].b);
            return;
        }
        // A string literal (v0.187) is a `[]u8` value with no children.
        if (k == ND_INT or k == ND_FLOAT or k == ND_BOOL or k == ND_IDENT or k == ND_STR or k == ND_UNREACHABLE) { return; }
        if (k == ND_ADDROF or k == ND_DEREF) {
            self.d_expr(self.nodes[u].a);
            return;
        }
        if (k == ND_MCALL) {
            self.d_expr(self.nodes[u].a);
            self.d_args(self.nodes[u].b);
            return;
        }
        // A field name is a source span; its base is the only child.
        if (k == ND_UNARY or k == ND_COMPTIME or k == ND_FIELD) {
            self.d_expr(self.nodes[u].a);
            return;
        }
        // Indexing checks its BASE before its index, exactly like `Binary`
        // checks lhs before rhs.
        if (k == ND_BIN or k == ND_INDEX) {
            self.d_expr(self.nodes[u].a);
            self.d_expr(self.nodes[u].b);
            return;
        }
        if (k == ND_SLICEX) {
            self.d_expr(self.nodes[u].a);
            if (self.found) { return; }
            self.d_expr(self.nodes[u].b);
            if (self.found) { return; }
            self.d_expr(self.nodes[u].c);
            return;
        }
        if (k == ND_ALIT) {
            self.d_type(self.nodes[u].a);
            if (self.found) { return; }
            self.d_args(self.nodes[u].b);
            return;
        }
        // A struct literal `Name{ .f = e }` (stage 29). The struct NAME is
        // a span, and an unknown one is a diagnostic (E0163) rather than a
        // subset question, so only the field VALUES walk — in source order,
        // exactly as `check_struct_lit` visits them.
        if (k == ND_SLIT) {
            var fi: i32 = self.nodes[u].a;
            while (fi >= 0) {
                self.d_expr(self.nodes[@as(usize, fi)].a);
                if (self.found) { return; }
                fi = self.nodes[@as(usize, fi)].next;
            }
            return;
        }
        if (k == ND_BUILTIN) {
            // Type arguments walk as types; value arguments walk as expressions.
            var name: []u8 = self.dname(n);
            if (!str_eq(name, "as")) {
                if (str_eq(name, "sizeOf") or str_eq(name, "typeName")) {
                    if (self.d_count(self.nodes[u].a) == 1) { self.d_targ(self.nodes[u].a); }
                } else if (ss_runtime_builtin(name)) {
                    self.d_args(self.nodes[u].a);
                } else {
                    self.hit("expr", self.nodes[u].off);
                }
                return;
            }
            var head: i32 = self.nodes[u].a;
            if (self.d_count(head) != 2) { return; }
            self.d_targ(head);
            if (self.found) { return; }
            self.d_expr(self.nodes[@as(usize, head)].next);
            return;
        }
        if (k == ND_CALL) {
            self.d_call(n);
            return;
        }
        // Every remaining expression shape is explicitly unsupported.
        self.hit("expr", self.nodes[u].off);
    }

    /// Walk a place in the same order that its type is resolved.
    fn d_place(self: *SsDet, n: i32) void {
        if (self.found or n < 0) { return; }
        var u: usize = @as(usize, n);
        if (self.nodes[u].kind == ND_IDENT) { return; }
        if (self.nodes[u].kind == ND_DEREF) {
            self.d_expr(self.nodes[u].a);
            return;
        }
        // A FIELD place `s.f = e` (stage 29) resolves its base as a place
        // and then the field against it; the field name is a span.
        if (self.nodes[u].kind == ND_FIELD) {
            self.d_place(self.nodes[u].a);
            return;
        }
        if (self.nodes[u].kind == ND_INDEX) {
            self.d_expr(self.nodes[u].b);
            if (self.found) { return; }
            self.d_place(self.nodes[u].a);
            return;
        }
        self.hit("place", self.nodes[u].off);
    }

    fn d_block(self: *SsDet, n: i32) void {
        if (self.found or n < 0) { return; }
        var s: i32 = self.nodes[@as(usize, n)].a;
        while (s >= 0) {
            self.d_stmt(s);
            if (self.found) { return; }
            s = self.nodes[@as(usize, s)].next;
        }
    }

    fn d_stmt(self: *SsDet, n: i32) void {
        if (self.found or n < 0) { return; }
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_LET) {
            if (self.nodes[u].a >= 0) { self.d_type(self.nodes[u].a); }
            if (self.found) { return; }
            self.d_expr(self.nodes[u].b);
            return;
        }
        if (k == ND_ASSIGN) {
            self.d_expr(self.nodes[u].a);
            return;
        }
        if (k == ND_RETURN) {
            if (self.nodes[u].a >= 0) { self.d_expr(self.nodes[u].a); }
            return;
        }
        if (k == ND_IF) {
            self.d_expr(self.nodes[u].a);
            if (self.found) { return; }
            self.d_block(self.nodes[u].b);
            if (self.found) { return; }
            if (self.nodes[u].c >= 0) { self.d_stmt(self.nodes[u].c); }
            return;
        }
        if (k == ND_WHILE) {
            if ((self.nodes[u].flags & F_LABEL) != 0) {
                self.hit("label", self.nodes[u].off);
                return;
            }
            self.d_expr(self.nodes[u].a);
            if (self.found) { return; }
            if (self.nodes[u].b >= 0) {
                self.d_stmt(self.nodes[u].b);
                if (self.found) { return; }
            }
            self.d_block(self.nodes[u].c);
            return;
        }
        if (k == ND_BREAK or k == ND_CONTINUE) {
            if ((self.nodes[u].flags & F_LABEL) != 0) {
                self.hit("label", self.nodes[u].off);
            }
            return;
        }
        if (k == ND_DEFER or k == ND_ERRDEFER) {
            self.d_stmt(self.nodes[u].a);
            return;
        }
        if (k == ND_BLOCK) {
            self.d_block(n);
            return;
        }
        if (k == ND_PASSIGN) {
            // Sema resolves the target before checking the assigned value.
            var pk: u8 = self.nodes[@as(usize, self.nodes[u].a)].kind;
            if (pk != ND_INDEX and pk != ND_FIELD and pk != ND_DEREF) {
                self.hit("stmt", self.nodes[u].off);
                return;
            }
            self.d_place(self.nodes[u].a);
            if (self.found) { return; }
            self.d_expr(self.nodes[u].b);
            return;
        }
        // Out-of-subset statement FORMS get one word; everything else in a
        // statement slot is an expression statement and walks as one.
        if (k == ND_FOR) {
            if ((self.nodes[u].flags & F_LABEL) != 0) {
                self.hit("label", self.nodes[u].off);
                return;
            }
            self.d_expr(self.nodes[u].a);
            self.d_block(self.nodes[u].b);
            return;
        }
        if (k == ND_SWITCH) {
            self.hit("stmt", self.nodes[u].off);
            return;
        }
        self.d_expr(n);
    }
};

/// Report the first unsupported construct in declaration order. The native
/// compiler passes a resolved item chain with import nodes removed.
pub fn ss_detect(src: []u8, nodes: []Node, root: i32) SsDet {
    var d: SsDet = SsDet.init(src, nodes, root);
    var cur: i32 = root;
    while (cur >= 0) {
        var u: usize = @as(usize, cur);
        var k: u8 = nodes[u].kind;
        if (k == ND_IMPORT) {
            d.hit("import", nodes[u].off);
            return d;
        }
        // Check fields before methods. Self is in scope in methods only.
        if (k == ND_STRUCT) {
            var f: i32 = nodes[u].a;
            while (f >= 0) {
                var fu: usize = @as(usize, f);
                d.d_type(nodes[fu].a);
                if (d.found) { return d; }
                f = nodes[fu].next;
            }
            d.in_method = true;
            var method: i32 = nodes[u].b;
            while (method >= 0) {
                var mu: usize = @as(usize, method);
                var param: i32 = nodes[mu].a;
                while (param >= 0) {
                    var pu: usize = @as(usize, param);
                    if ((nodes[pu].flags & F_COMPTIME) != 0) {
                        d.hit("generic-param", nodes[pu].off);
                        return d;
                    }
                    d.d_type(nodes[pu].a);
                    if (d.found) { return d; }
                    param = nodes[pu].next;
                }
                d.d_type(nodes[mu].b);
                d.d_block(nodes[mu].c);
                if (d.found) { return d; }
                method = nodes[mu].next;
            }
            d.in_method = false;
        }
        if (k == ND_ENUM or k == ND_UNION or k == ND_ERRSET) {
            d.hit("item", nodes[u].off);
            return d;
        }
        if (k == ND_FN) {
            var p: i32 = nodes[u].a;
            while (p >= 0) {
                var pu: usize = @as(usize, p);
                if ((nodes[pu].flags & F_COMPTIME) != 0) {
                    d.hit("generic-param", nodes[pu].off);
                    return d;
                }
                d.d_type(nodes[pu].a);
                if (d.found) { return d; }
                p = nodes[pu].next;
            }
            d.d_type(nodes[u].b);
            if (d.found) { return d; }
            d.d_block(nodes[u].c);
            if (d.found) { return d; }
        }
        if (k == ND_CONST) {
            if (nodes[u].a >= 0) {
                d.d_type(nodes[u].a);
                if (d.found) { return d; }
            }
            d.d_expr(nodes[u].b);
            if (d.found) { return d; }
        }
        if (k == ND_TEST) {
            d.d_block(nodes[u].a);
            if (d.found) { return d; }
        }
        cur = nodes[u].next;
    }
    return d;
}

// --- the checker ---------------------------------------------------------------

/// Mutability classes (`sema::Mut`): only `M_VAR` places assign.
const M_VAR: i64 = 0;
const M_PARAM: i64 = 1;
const M_CONST: i64 = 2;

/// A folded constant (`const_eval::ConstVal`): `kind` 1 = int, 2 = bool,
/// 0 = the evaluation failed (the diagnostic is already recorded).
const EvOut = struct {
    kind: i64,
    val: i64,
};

/// The lookup result: `found`, the binding's type and mutability.
const LkOut = struct {
    found: bool,
    ty: i64,
    m: i64,
};

/// The `check_int_operands` pair (either side `SY_NONE` = poisoned).
const TyPair = struct {
    lt: i64,
    rt: i64,
};

/// The `resolve_index_base` result: whether the base resolved, its type,
/// and whether its ROOT binding is an assignable `var`.
const RbOut = struct {
    ok: bool,
    ty: i64,
    mutable: bool,
};

/// The verdict of `ss_verdict`: `code == 0` is OK, otherwise the FIRST
/// diagnostic's numeric code (110 = E0110, …) at byte `pos`.
pub const SsOut = struct {
    code: i64,
    pos: usize,
};

/// Checker tables are bounded by the parsed AST: each function, constant,
/// local, and parameter has its own node. The scope stack also admits the
/// parameter scope enclosing a function's body.
const Ck = struct {
    wraps: SyWrappedTypes,
    src: []u8,
    nodes: []Node,
    // The first diagnostic (0 = none yet) — set once, never overwritten.
    dcode: i64,
    dpos: usize,
    // Registered functions carry their name span and their signature's AST node.
    fn_noff: []usize,
    fn_nlen: []usize,
    fn_node: []i32,
    fn_count: usize,
    // Folded top-level consts: name span, value kind (1 int / 2 bool),
    // value, and declared-or-inferred type.
    co_noff: []usize,
    co_nlen: []usize,
    co_kind: []i64,
    co_val: []i64,
    co_ty: []i64,
    co_count: usize,
    // The scope stack: a flat binding array (name span, type, mutability)
    // plus per-scope start indexes; lookup scans newest-first, so
    // shadowing and same-scope redefinition behave like the Rust
    // per-scope-HashMap (the latest definition wins).
    sb_noff: []usize,
    sb_nlen: []usize,
    sb_ty: []i64,
    sb_mut: []i64,
    sb_count: usize,
    sc_start: []usize,
    sc_count: usize,
    // The interned composite tables (the `StructTable` mirror). Each
    // column's INDEX is its band's offset: arrays are `(element, length)`
    // pairs, slices their element, pointers their pointee.
    ar_elem: []i64,
    ar_alen: []i64,
    ar_count: usize,
    sl_elem: []i64,
    sl_count: usize,
    pp_pointee: []i64,
    pp_count: usize,
    // Declared structs (`StructTable::defs`), in declaration order — the id
    // IS the `SY_STRUCT_BASE` offset. Fields live in one flat table; each
    // struct owns the half-open range `[st_fstart, st_fstart + st_fcount)`.
    st_noff: []usize,
    st_nlen: []usize,
    st_fstart: []usize,
    st_fcount: []usize,
    st_count: usize,
    fd_noff: []usize,
    fd_nlen: []usize,
    fd_ty: []i64,
    fd_count: usize,
    // Struct methods / associated functions (`struct_funcs`): the owning
    // struct, the name span, the `ND_FN` node, and the two receiver bits.
    mt_owner: []i64,
    mt_noff: []usize,
    mt_nlen: []usize,
    mt_node: []i32,
    mt_ismethod: []bool,
    mt_isptr: []bool,
    mt_count: usize,
    // `Self` inside a struct method's signature and body (`bind_self`):
    // the enclosing struct's type code, or `SY_NONE` outside one.
    self_ty: i64,
    in_test: bool,
    loop_depth: i64,
    ret_ty: i64,

    fn init(a: Allocator, src: []u8, nodes: []Node) Ck {
        return Ck{
            .src = src,
            .nodes = nodes,
            .wraps = SyWrappedTypes.init(a, nodes.len),
            .dcode = 0,
            .dpos = 0,
            .fn_noff = alloc(a, usize, nodes.len),
            .fn_nlen = alloc(a, usize, nodes.len),
            .fn_node = alloc(a, i32, nodes.len),
            .fn_count = 0,
            .co_noff = alloc(a, usize, nodes.len),
            .co_nlen = alloc(a, usize, nodes.len),
            .co_kind = alloc(a, i64, nodes.len),
            .co_val = alloc(a, i64, nodes.len),
            .co_ty = alloc(a, i64, nodes.len),
            .co_count = 0,
            .sb_noff = alloc(a, usize, nodes.len),
            .sb_nlen = alloc(a, usize, nodes.len),
            .sb_ty = alloc(a, i64, nodes.len),
            .sb_mut = alloc(a, i64, nodes.len),
            .sb_count = 0,
            .sc_start = alloc(a, usize, nodes.len + 1),
            .sc_count = 0,
            // One slot per AST node (plus a small constant) is an upper
            // bound for every interned table: a new entry can only come
            // from a distinct type node, `alloc` call, slicing expression
            // or `&place`, each of which IS a node. The `+ 8` covers the
            // handful of types the checker interns without a node of their
            // own (the `[]u8` of a string literal, `*Self` receivers), and
            // keeps the allocation non-empty for a node-less module.
            .ar_elem = alloc(a, i64, nodes.len + 8),
            .ar_alen = alloc(a, i64, nodes.len + 8),
            .ar_count = 0,
            .sl_elem = alloc(a, i64, nodes.len + 8),
            .sl_count = 0,
            .pp_pointee = alloc(a, i64, nodes.len + 8),
            .pp_count = 0,
            .st_noff = alloc(a, usize, nodes.len + 8),
            .st_nlen = alloc(a, usize, nodes.len + 8),
            .st_fstart = alloc(a, usize, nodes.len + 8),
            .st_fcount = alloc(a, usize, nodes.len + 8),
            .st_count = 0,
            .fd_noff = alloc(a, usize, nodes.len + 8),
            .fd_nlen = alloc(a, usize, nodes.len + 8),
            .fd_ty = alloc(a, i64, nodes.len + 8),
            .fd_count = 0,
            .mt_owner = alloc(a, i64, nodes.len + 8),
            .mt_noff = alloc(a, usize, nodes.len + 8),
            .mt_nlen = alloc(a, usize, nodes.len + 8),
            .mt_node = alloc(a, i32, nodes.len + 8),
            .mt_ismethod = alloc(a, bool, nodes.len + 8),
            .mt_isptr = alloc(a, bool, nodes.len + 8),
            .mt_count = 0,
            .self_ty = SY_NONE,
            .in_test = false,
            .loop_depth = 0,
            .ret_ty = SY_VOID,
        };
    }

    fn deinit(self: Ck, a: Allocator) void {
        free(a, self.wraps.inner);
        free(a, self.fn_noff);
        free(a, self.fn_nlen);
        free(a, self.fn_node);
        free(a, self.co_noff);
        free(a, self.co_nlen);
        free(a, self.co_kind);
        free(a, self.co_val);
        free(a, self.co_ty);
        free(a, self.sb_noff);
        free(a, self.sb_nlen);
        free(a, self.sb_ty);
        free(a, self.sb_mut);
        free(a, self.sc_start);
        free(a, self.ar_elem);
        free(a, self.ar_alen);
        free(a, self.sl_elem);
        free(a, self.pp_pointee);
        free(a, self.st_noff);
        free(a, self.st_nlen);
        free(a, self.st_fstart);
        free(a, self.st_fcount);
        free(a, self.fd_noff);
        free(a, self.fd_nlen);
        free(a, self.fd_ty);
        free(a, self.mt_owner);
        free(a, self.mt_noff);
        free(a, self.mt_nlen);
        free(a, self.mt_node);
        free(a, self.mt_ismethod);
        free(a, self.mt_isptr);
    }

    fn failed(self: *Ck) bool {
        return self.dcode != 0;
    }

    /// Record the FIRST diagnostic; later calls are no-ops (the mirror
    /// short-circuits — see the module comment).
    fn fail(self: *Ck, code: i64, pos: usize) void {
        if (self.dcode != 0) { return; }
        self.dcode = code;
        self.dpos = pos;
    }

    fn cname(self: *Ck, n: i32) []u8 {
        var u: usize = @as(usize, n);
        return self.src[self.nodes[u].xoff .. self.nodes[u].xoff + self.nodes[u].xlen];
    }

    // -- the interned composite tables (the `StructTable` mirror) ---------------

    /// `StructTable::intern_array`: the dedup-append of an `(elem, len)`
    /// pair, returning the array TYPE CODE — so two structurally equal
    /// arrays share one code and compare equal, exactly as two `Type::Array`
    /// ids do.
    fn arr_intern(self: *Ck, elem: i64, alen: i64) i64 {
        var i: usize = 0;
        while (i < self.ar_count) : (i += 1) {
            if (self.ar_elem[i] == elem and self.ar_alen[i] == alen) {
                return SY_ARR_BASE + @as(i64, i);
            }
        }
        self.ar_elem[self.ar_count] = elem;
        self.ar_alen[self.ar_count] = alen;
        self.ar_count += 1;
        return SY_ARR_BASE + @as(i64, self.ar_count) - 1;
    }

    /// The element type of an interned array code.
    fn arr_elem_of(self: *Ck, t: i64) i64 {
        return self.ar_elem[@as(usize, t - SY_ARR_BASE)];
    }

    /// The declared length of an interned array code.
    fn arr_len_of(self: *Ck, t: i64) i64 {
        return self.ar_alen[@as(usize, t - SY_ARR_BASE)];
    }

    /// `StructTable::intern_slice`: `[]elem`.
    fn slice_of(self: *Ck, elem: i64) i64 {
        var i: usize = 0;
        while (i < self.sl_count) : (i += 1) {
            if (self.sl_elem[i] == elem) { return SY_SLICE_BASE + @as(i64, i); }
        }
        self.sl_elem[self.sl_count] = elem;
        self.sl_count += 1;
        return SY_SLICE_BASE + @as(i64, self.sl_count) - 1;
    }

    /// The element type of an interned slice code.
    fn slice_elem_of(self: *Ck, t: i64) i64 {
        return self.sl_elem[@as(usize, t - SY_SLICE_BASE)];
    }

    /// `StructTable::intern_ptr`: `*pointee`.
    fn ptr_of(self: *Ck, pointee: i64) i64 {
        var i: usize = 0;
        while (i < self.pp_count) : (i += 1) {
            if (self.pp_pointee[i] == pointee) { return SY_PTR_BASE + @as(i64, i); }
        }
        self.pp_pointee[self.pp_count] = pointee;
        self.pp_count += 1;
        return SY_PTR_BASE + @as(i64, self.pp_count) - 1;
    }

    /// The pointee type of an interned pointer code.
    fn ptr_pointee_of(self: *Ck, t: i64) i64 {
        return self.pp_pointee[@as(usize, t - SY_PTR_BASE)];
    }

    /// `[]u8` — the string type (SPEC §23.1): what a string literal
    /// evaluates to, and what `print` accepts alongside the integers.
    fn is_str(self: *Ck, t: i64) bool {
        return sy_is_slice(t) and self.slice_elem_of(t) == SY_U8;
    }

    // -- the struct table -------------------------------------------------------

    /// `StructTable::id_of`: the declaration index of struct `name`, or -1.
    fn struct_id_of_name(self: *Ck, name: []u8) i64 {
        var i: usize = 0;
        while (i < self.st_count) : (i += 1) {
            if (str_eq(self.src[self.st_noff[i] .. self.st_noff[i] + self.st_nlen[i]], name)) {
                return @as(i64, i);
            }
        }
        return 0 - 1;
    }

    /// The type of field `fname` on struct `sid`, or `SY_NONE` when it has
    /// no such field (`StructInfo::field_type`).
    fn field_ty_of(self: *Ck, sid: i64, fname: []u8) i64 {
        var s: usize = @as(usize, sid);
        var i: usize = self.st_fstart[s];
        var end: usize = i + self.st_fcount[s];
        while (i < end) : (i += 1) {
            if (str_eq(self.src[self.fd_noff[i] .. self.fd_noff[i] + self.fd_nlen[i]], fname)) {
                return self.fd_ty[i];
            }
        }
        return SY_NONE;
    }

    /// The method table index of `name` on struct `sid`, or -1
    /// (`Checker::struct_func`). A duplicate name keeps the LAST
    /// declaration, exactly as the Rust `HashMap::insert` does, so the scan
    /// runs backwards.
    fn method_of(self: *Ck, sid: i64, name: []u8) i64 {
        var i: usize = self.mt_count;
        while (i > 0) : (i -= 1) {
            var j: usize = i - 1;
            if (self.mt_owner[j] == sid) {
                if (str_eq(self.src[self.mt_noff[j] .. self.mt_noff[j] + self.mt_nlen[j]], name)) {
                    return @as(i64, j);
                }
            }
        }
        return 0 - 1;
    }

    /// `resolve_field_type`: a struct FIELD's type resolves to a builtin or
    /// to a struct declared EARLIER in source order — the `declared` set,
    /// which (because interning follows declaration order) is exactly every
    /// id below the owner's. A later or self reference is a forward/cyclic
    /// one, E0160 at the type; an unknown name is E0161 there. `Self` never
    /// resolves in a field type. The composite wrappers apply exactly as in
    /// `resolve_type_opt`.
    fn resolve_field_ty(self: *Ck, tnode: i32, owner_id: i64) i64 {
        var u: usize = @as(usize, tnode);
        var name: []u8 = self.cname(tnode);
        var inner: i64 = sy_from_name(name);
        if (inner == SY_NONE) {
            var sid: i64 = self.struct_id_of_name(name);
            if (sid < 0) {
                self.fail(161, self.nodes[u].off);
                return SY_NONE;
            }
            if (sid >= owner_id) {
                self.fail(160, self.nodes[u].off);
                return SY_NONE;
            }
            inner = sy_struct_of(sid);
        }
        if ((self.nodes[u].flags & F_PTR) != 0) { return self.ptr_of(inner); }
        if ((self.nodes[u].flags & F_SLICE) != 0) { return self.slice_of(inner); }
        if ((self.nodes[u].flags & F_ARRLIT) != 0) {
            return self.arr_intern(inner, self.nodes[u].val);
        }
        if ((self.nodes[u].flags & F_OPT) != 0) { return self.wraps.wrap(SY_OPTIONAL_BASE, inner); }
        if ((self.nodes[u].flags & F_ERR) != 0) { return self.wraps.wrap(SY_ERROR_BASE, inner); }
        return inner;
    }

    /// `resolve_base`: a base type NAME resolves to a builtin, or — new in
    /// stage 29 — to a declared struct. `Self` resolves through the active
    /// binding (`bind_self`), which is how `Self` / `*Self` / `@This()`
    /// work inside a plain struct's methods (SPEC §32.2). `SY_NONE` when
    /// the name names no type.
    fn resolve_base(self: *Ck, name: []u8) i64 {
        if (str_eq(name, "Self")) { return self.self_ty; }
        var t: i64 = sy_from_name(name);
        if (t != SY_NONE) { return t; }
        var sid: i64 = self.struct_id_of_name(name);
        if (sid >= 0) { return sy_struct_of(sid); }
        return SY_NONE;
    }

    /// Resolve a type annotation against the active scope and apply its wrappers.
    fn resolve_ty(self: *Ck, tnode: i32) i64 {
        var u: usize = @as(usize, tnode);
        // `@This()` carries no source bytes — the Rust parser desugars it to
        // the NAME `Self`, so the arena flags it instead (`F_THIS`).
        var base: i64 = SY_NONE;
        if ((self.nodes[u].flags & F_THIS) != 0) {
            base = self.self_ty;
        } else {
            base = self.resolve_base(self.cname(tnode));
        }
        // `resolve_type_opt`'s `None` becomes the caller's fallback; every
        // caller in the subset uses `.unwrap_or(I64)` except the return
        // type, which uses `void` — but the detector guarantees a resolvable
        // spelling, so this is defensive only.
        if (base == SY_NONE) { base = SY_I64; }
        // `wrap_type`, in its own order: pointer, slice, then array.
        if ((self.nodes[u].flags & F_PTR) != 0) { return self.ptr_of(base); }
        if ((self.nodes[u].flags & F_SLICE) != 0) { return self.slice_of(base); }
        if ((self.nodes[u].flags & F_ARRLIT) != 0) {
            return self.arr_intern(base, self.nodes[u].val);
        }
        if ((self.nodes[u].flags & F_OPT) != 0) { return self.wraps.wrap(SY_OPTIONAL_BASE, base); }
        if ((self.nodes[u].flags & F_ERR) != 0) { return self.wraps.wrap(SY_ERROR_BASE, base); }
        return base;
    }

    // -- scopes ----------------------------------------------------------------

    fn push_scope(self: *Ck) void {
        self.sc_start[self.sc_count] = self.sb_count;
        self.sc_count += 1;
    }

    fn pop_scope(self: *Ck) void {
        self.sc_count -= 1;
        self.sb_count = self.sc_start[self.sc_count];
    }

    fn define(self: *Ck, noff: usize, nlen: usize, ty: i64, m: i64) void {
        self.sb_noff[self.sb_count] = noff;
        self.sb_nlen[self.sb_count] = nlen;
        self.sb_ty[self.sb_count] = ty;
        self.sb_mut[self.sb_count] = m;
        self.sb_count += 1;
    }

    /// `Checker::lookup`: innermost scopes first (newest binding wins),
    /// then the top-level consts (as immutable `M_CONST` bindings).
    fn lookup(self: *Ck, name: []u8) LkOut {
        var i: usize = self.sb_count;
        while (i > 0) : (i -= 1) {
            var j: usize = i - 1;
            if (str_eq(self.src[self.sb_noff[j] .. self.sb_noff[j] + self.sb_nlen[j]], name)) {
                return LkOut{ .found = true, .ty = self.sb_ty[j], .m = self.sb_mut[j] };
            }
        }
        var k: usize = 0;
        while (k < self.co_count) : (k += 1) {
            if (str_eq(self.src[self.co_noff[k] .. self.co_noff[k] + self.co_nlen[k]], name)) {
                return LkOut{ .found = true, .ty = self.co_ty[k], .m = M_CONST };
            }
        }
        return LkOut{ .found = false, .ty = SY_NONE, .m = M_CONST };
    }

    fn fn_of(self: *Ck, name: []u8) i32 {
        var i: usize = 0;
        while (i < self.fn_count) : (i += 1) {
            if (str_eq(self.src[self.fn_noff[i] .. self.fn_noff[i] + self.fn_nlen[i]], name)) {
                return self.fn_node[i];
            }
        }
        return 0 - 1;
    }

    // -- the const-eval mirror (const_eval.rs) ---------------------------------
    //
    // Arithmetic wraps as i64 exactly like the Rust `wrapping_*` calls: the
    // kardashev operators lower to C int64 arithmetic, which wraps on every
    // supported target for every value the corpus reaches (the i64::MIN
    // corners are UB-free in Rust and unexercised here). A shift amount is
    // masked `& 63` — `(b as u32).wrapping_shl/shr`'s combined effect.

    fn ev(self: *Ck, n: i32) EvOut {
        var none: EvOut = EvOut{ .kind = 0, .val = 0 };
        if (self.failed() or n < 0) { return none; }
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_INT) {
            return EvOut{ .kind = 1, .val = self.nodes[u].val };
        }
        if (k == ND_BOOL) {
            return EvOut{ .kind = 2, .val = self.nodes[u].val };
        }
        if (k == ND_IDENT) {
            var name: []u8 = self.cname(n);
            var i: usize = 0;
            while (i < self.co_count) : (i += 1) {
                if (str_eq(self.src[self.co_noff[i] .. self.co_noff[i] + self.co_nlen[i]], name)) {
                    if (self.co_kind[i] != 0) {
                        return EvOut{ .kind = self.co_kind[i], .val = self.co_val[i] };
                    }
                }
            }
            self.fail(131, self.nodes[u].off);
            return none;
        }
        if (k == ND_COMPTIME) {
            return self.ev(self.nodes[u].a);
        }
        if (k == ND_UNARY) {
            var v: EvOut = self.ev(self.nodes[u].a);
            if (v.kind == 0) { return none; }
            var op: i64 = self.nodes[u].val;
            if (op == UOP_NEG) {
                if (v.kind == 1) { return EvOut{ .kind = 1, .val = 0 - v.val }; }
                self.fail(132, self.nodes[u].off);
                return none;
            }
            if (op == UOP_NOT) {
                if (v.kind == 2) {
                    if (v.val == 0) { return EvOut{ .kind = 2, .val = 1 }; }
                    return EvOut{ .kind = 2, .val = 0 };
                }
                self.fail(132, self.nodes[u].off);
                return none;
            }
            // UOP_BNOT
            if (v.kind == 1) { return EvOut{ .kind = 1, .val = ~v.val }; }
            self.fail(132, self.nodes[u].off);
            return none;
        }
        if (k == ND_BIN) {
            var l: EvOut = self.ev(self.nodes[u].a);
            if (l.kind == 0) { return none; }
            var r: EvOut = self.ev(self.nodes[u].b);
            if (r.kind == 0) { return none; }
            return self.ev_bin(self.nodes[u].val, l, r, self.nodes[u].off);
        }
        // A call — the only other subset shape — is not a constant; the
        // else arm also defensively covers anything out-of-subset.
        self.fail(130, self.nodes[u].off);
        return none;
    }

    fn ev_bin(self: *Ck, op: i64, l: EvOut, r: EvOut, pos: usize) EvOut {
        var none: EvOut = EvOut{ .kind = 0, .val = 0 };
        if (op == OPC_ADD or op == OPC_SUB or op == OPC_MUL or op == OPC_DIV or op == OPC_REM) {
            if (l.kind != 1 or r.kind != 1) {
                self.fail(132, pos);
                return none;
            }
            if (op == OPC_ADD) { return EvOut{ .kind = 1, .val = l.val + r.val }; }
            if (op == OPC_SUB) { return EvOut{ .kind = 1, .val = l.val - r.val }; }
            if (op == OPC_MUL) { return EvOut{ .kind = 1, .val = l.val * r.val }; }
            if (r.val == 0) {
                // Division / remainder by zero (E0132).
                self.fail(132, pos);
                return none;
            }
            if (op == OPC_DIV) { return EvOut{ .kind = 1, .val = l.val / r.val }; }
            return EvOut{ .kind = 1, .val = l.val % r.val };
        }
        if (op == OPC_EQ or op == OPC_NE) {
            if (l.kind != r.kind) {
                self.fail(132, pos);
                return none;
            }
            var eq: bool = l.val == r.val;
            if (op == OPC_NE) { eq = !eq; }
            if (eq) { return EvOut{ .kind = 2, .val = 1 }; }
            return EvOut{ .kind = 2, .val = 0 };
        }
        if (op == OPC_LT or op == OPC_LE or op == OPC_GT or op == OPC_GE) {
            // Int-int compares directly; bool-bool compares as 0/1 ints
            // (`ConstVal::Bool(a) => a as i64`).
            if (l.kind != r.kind) {
                self.fail(132, pos);
                return none;
            }
            var res: bool = false;
            if (op == OPC_LT) { res = l.val < r.val; }
            if (op == OPC_LE) { res = l.val <= r.val; }
            if (op == OPC_GT) { res = l.val > r.val; }
            if (op == OPC_GE) { res = l.val >= r.val; }
            if (res) { return EvOut{ .kind = 2, .val = 1 }; }
            return EvOut{ .kind = 2, .val = 0 };
        }
        if (op == OPC_AND or op == OPC_OR) {
            if (l.kind != 2 or r.kind != 2) {
                self.fail(132, pos);
                return none;
            }
            var out: bool = false;
            if (op == OPC_AND) { out = (l.val != 0) and (r.val != 0); }
            if (op == OPC_OR) { out = (l.val != 0) or (r.val != 0); }
            if (out) { return EvOut{ .kind = 2, .val = 1 }; }
            return EvOut{ .kind = 2, .val = 0 };
        }
        // Bitwise / shifts.
        if (l.kind != 1 or r.kind != 1) {
            self.fail(132, pos);
            return none;
        }
        if (op == OPC_BAND) { return EvOut{ .kind = 1, .val = l.val & r.val }; }
        if (op == OPC_BOR) { return EvOut{ .kind = 1, .val = l.val | r.val }; }
        if (op == OPC_BXOR) { return EvOut{ .kind = 1, .val = l.val ^ r.val }; }
        var amt: i64 = r.val & 63;
        if (op == OPC_SHL) { return EvOut{ .kind = 1, .val = l.val << amt }; }
        return EvOut{ .kind = 1, .val = l.val >> amt };
    }

    // -- expressions -----------------------------------------------------------

    /// `is_flex_int_literal`: a bare integer literal, or unary `-` over one
    /// (recursively) — adopts the expected integer type at its use site.
    fn is_flex(self: *Ck, n: i32) bool {
        if (n < 0) { return false; }
        var u: usize = @as(usize, n);
        if (self.nodes[u].kind == ND_INT) { return true; }
        if (self.nodes[u].kind == ND_UNARY and self.nodes[u].val == UOP_NEG) {
            return self.is_flex(self.nodes[u].a);
        }
        return false;
    }

    // Widen a payload into its expected wrapper at a coercion site (§11–12).
    fn ck_coerce(self: *Ck, expr: i32, expected: i64) i64 {
        if (expr < 0 or self.failed()) { return SY_NONE; }
        if (!sy_is_optional(expected) and !sy_is_error_union(expected)) {
            return self.ck_expr(expr, expected);
        }
        var k: u8 = self.nodes[@as(usize, expr)].kind;
        if ((k == ND_NULL and sy_is_optional(expected)) or (k == ND_ERRLIT and sy_is_error_union(expected))) {
            return self.ck_expr(expr, expected);
        }
        var inner: i64 = self.wraps.payload(expected);
        var actual: i64 = self.ck_expr(expr, inner);
        if (actual == inner) { return expected; }
        return actual;
    }

    // Only the whole initializer, return value, or expression statement may use try.
    fn ck_value(self: *Ck, expr: i32, expected: i64) i64 {
        var u: usize = @as(usize, expr);
        if (self.nodes[u].kind != ND_TRY) { return self.ck_coerce(expr, expected); }
        if (!sy_is_error_union(self.ret_ty)) {
            self.fail(190, self.nodes[u].off);
            return SY_NONE;
        }
        var operand: i64 = self.ck_expr(self.nodes[u].a, SY_NONE);
        if (!sy_is_error_union(operand)) {
            self.fail(190, self.nodes[u].off);
            return SY_NONE;
        }
        var payload: i64 = self.wraps.payload(operand);
        if (sy_is_optional(expected) or sy_is_error_union(expected)) {
            if (self.wraps.payload(expected) == payload) { return expected; }
        }
        return payload;
    }

    // Check the operand of unwrap, orelse or catch, deriving ?T / !T from
    // the expected result. A handler capture binds the error code in the RHS.
    fn ck_unwrap(self: *Ck, n: i32, expected: i64) i64 {
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        var want: i64 = expected;
        if (expected != SY_NONE) {
            if (k == ND_CATCH) {
                if (!sy_is_error_union(expected)) { want = self.wraps.wrap(SY_ERROR_BASE, expected); }
            } else {
                if (!sy_is_optional(expected)) { want = self.wraps.wrap(SY_OPTIONAL_BASE, expected); }
            }
        }
        var operand: i64 = self.ck_expr(self.nodes[u].a, want);
        if (self.failed()) { return SY_NONE; }
        if (k == ND_CATCH and !sy_is_error_union(operand)) {
            self.fail(192, self.nodes[u].off);
            return SY_NONE;
        }
        if (k != ND_CATCH and !sy_is_optional(operand)) {
            if (k == ND_ORELSE) { self.fail(181, self.nodes[u].off); }
            else { self.fail(182, self.nodes[u].off); }
            return SY_NONE;
        }
        var payload: i64 = self.wraps.payload(operand);
        if (k == ND_UNWRAP) { return payload; }
        var capture: bool = k == ND_CATCH and (self.nodes[u].flags & F_CAP) != 0;
        if (capture) {
            self.push_scope();
            self.define(self.nodes[u].xoff, self.nodes[u].xlen, SY_I32, M_PARAM);
        }
        var rhs: i32 = self.nodes[u].b;
        var other: i64 = self.ck_expr(rhs, payload);
        if (capture) { self.pop_scope(); }
        if (other != SY_NONE and other != payload) { self.fail(110, self.nodes[@as(usize, rhs)].off); }
        return payload;
    }

    /// `check_expr` over the subset; `expected` is a type code or SY_NONE.
    /// SY_NONE out means the expression failed (the diagnostic is set).
    fn ck_expr(self: *Ck, n: i32, expected: i64) i64 {
        if (self.failed() or n < 0) { return SY_NONE; }
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_INT) {
            if (expected != SY_NONE and sy_is_int(expected)) { return expected; }
            return SY_I64;
        }
        if (k == ND_BOOL) { return SY_BOOL; }
        if (k == ND_MCALL) { return self.ck_method_call(n); }
        if (k == ND_DEREF) {
            var t: i64 = self.ck_expr(self.nodes[u].a, SY_NONE);
            if (t == SY_NONE) { return SY_NONE; }
            if (sy_is_ptr(t)) { return self.ptr_pointee_of(t); }
            self.fail(230, self.nodes[u].off);
            return SY_NONE;
        }
        if (k == ND_ADDROF) {
            var place: i32 = self.nodes[u].a;
            if (self.addr_const_root(place)) {
                self.fail(233, self.nodes[@as(usize, place)].off);
                return SY_NONE;
            }
            var t: i64 = self.ck_addressable(place);
            if (t == SY_NONE) { return SY_NONE; }
            return self.ptr_of(t);
        }
        if (k == ND_FLOAT) { return SY_F64; }
        if (k == ND_UNREACHABLE) {
            if (expected == SY_NONE) { return SY_VOID; }
            return expected;
        }
        // A string literal is a `[]u8` slice over static bytes (SPEC
        // §23.1) — it reuses the slice machinery, so `.len`, `s[i]` and
        // `s[lo..hi]` all come for free.
        if (k == ND_STR) { return self.slice_of(SY_U8); }
        if (k == ND_NULL) {
            if (sy_is_optional(expected)) { return expected; }
            self.fail(180, self.nodes[u].off);
            return SY_NONE;
        }
        if (k == ND_ERRLIT) {
            if (sy_is_error_union(expected)) { return expected; }
            self.fail(193, self.nodes[u].off);
            return SY_NONE;
        }
        if (k == ND_TRY) {
            self.fail(191, self.nodes[u].off);
            return SY_NONE;
        }
        if (k == ND_ORELSE or k == ND_UNWRAP or k == ND_CATCH) {
            return self.ck_unwrap(n, expected);
        }
        if (k == ND_IDENT) {
            var lk: LkOut = self.lookup(self.cname(n));
            if (lk.found) { return lk.ty; }
            self.fail(100, self.nodes[u].off);
            return SY_NONE;
        }
        if (k == ND_UNARY) {
            return self.ck_unary(n, expected);
        }
        if (k == ND_BIN) {
            return self.ck_binary(n, expected);
        }
        if (k == ND_CALL) {
            return self.ck_call(n);
        }
        if (k == ND_ALIT) {
            return self.ck_alit(n);
        }
        if (k == ND_SLIT) {
            return self.ck_slit(n);
        }
        if (k == ND_INDEX) {
            return self.ck_index(n);
        }
        if (k == ND_SLICEX) {
            return self.ck_slicex(n);
        }
        if (k == ND_FIELD) {
            return self.ck_field(n);
        }
        if (k == ND_BUILTIN) {
            return self.ck_builtin(n, expected);
        }
        if (k == ND_COMPTIME) {
            // The folded value's kind decides the type, with the integer
            // polymorphism applied to int results.
            var v: EvOut = self.ev(self.nodes[u].a);
            if (v.kind == 0) { return SY_NONE; }
            if (v.kind == 1) {
                if (expected != SY_NONE and sy_is_int(expected)) { return expected; }
                return SY_I64;
            }
            return SY_BOOL;
        }
        return SY_NONE;
    }

    /// The length of an argument / element chain.
    fn chain_len(self: *Ck, head: i32) i64 {
        var cnt: i64 = 0;
        var e: i32 = head;
        while (e >= 0) {
            cnt += 1;
            e = self.nodes[@as(usize, e)].next;
        }
        return cnt;
    }

    /// `check_index_is_int` / `check_slice_bound`: an index and a slice
    /// bound share one rule and one span choice — E0110 at the operand.
    fn ck_int_at(self: *Ck, n: i32) void {
        var t: i64 = self.ck_expr(n, SY_NONE);
        if (t != SY_NONE and !sy_is_int(t)) {
            self.fail(110, self.nodes[@as(usize, n)].off);
        }
    }

    /// `is_addressable_place`: slicing an ARRAY borrows its storage, so the
    /// base must be a place — a name, a field, an element, or a deref.
    fn ck_is_place(self: *Ck, n: i32) bool {
        var k: u8 = self.nodes[@as(usize, n)].kind;
        return k == ND_IDENT or k == ND_FIELD or k == ND_INDEX or k == ND_DEREF;
    }

    // A side-effect-free query, used by assignment and address-of to decide
    // whether a field or element occupies the root binding's own storage.
    fn place_type_query(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_IDENT) {
            var lk: LkOut = self.lookup(self.cname(n));
            return lk.ty;
        }
        if (k != ND_FIELD and k != ND_INDEX and k != ND_DEREF) { return SY_NONE; }
        var base: i64 = self.place_type_query(self.nodes[u].a);
        if (k == ND_DEREF) {
            if (sy_is_ptr(base)) { return self.ptr_pointee_of(base); }
            return SY_NONE;
        }
        if (sy_is_ptr(base)) { base = self.ptr_pointee_of(base); }
        if (k == ND_FIELD and sy_is_struct(base)) {
            return self.field_ty_of(sy_struct_id(base), self.cname(n));
        }
        if (k == ND_INDEX) {
            if (sy_is_arr(base)) { return self.arr_elem_of(base); }
            if (sy_is_slice(base)) { return self.slice_elem_of(base); }
        }
        return SY_NONE;
    }

    fn addr_const_root(self: *Ck, n: i32) bool {
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_IDENT) {
            var lk: LkOut = self.lookup(self.cname(n));
            return lk.found and lk.m == M_CONST;
        }
        if (k == ND_FIELD or k == ND_INDEX) {
            var base: i32 = self.nodes[u].a;
            var t: i64 = self.place_type_query(base);
            if (k == ND_FIELD and sy_is_ptr(t)) { return false; }
            if (k == ND_INDEX and sy_is_slice(t)) { return false; }
            return self.addr_const_root(base);
        }
        return false;
    }

    fn ck_addressable(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_IDENT or k == ND_DEREF) { return self.ck_expr(n, SY_NONE); }
        if (k == ND_FIELD) {
            var bt: i64 = self.ck_addressable(self.nodes[u].a);
            if (bt == SY_NONE) { return SY_NONE; }
            return self.field_type_of(bt, self.cname(n), self.nodes[u].off);
        }
        if (k == ND_INDEX) {
            self.ck_int_at(self.nodes[u].b);
            var bt: i64 = self.ck_addressable(self.nodes[u].a);
            if (bt == SY_NONE) { return SY_NONE; }
            if (sy_is_arr(bt)) { return self.arr_elem_of(bt); }
            if (sy_is_slice(bt)) { return self.slice_elem_of(bt); }
            self.fail(220, self.nodes[u].off);
            return SY_NONE;
        }
        self.fail(231, self.nodes[u].off);
        return SY_NONE;
    }

    /// An array literal `[N]T{ … }` (SPEC §14.1). The element TYPE resolves
    /// first: a genuine array checks its element COUNT (E0221 at the
    /// literal) and then every element against the element type (E0110 at
    /// the element). Anything else — the writable `[]T{ … }` form, whose
    /// type resolves to a SLICE, not an array — checks its elements with no
    /// expectation and yields no type at all, exactly like the Rust
    /// fallback arm (which is why it is not a diagnostic).
    fn ck_alit(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var at: i64 = self.resolve_ty(self.nodes[u].a);
        var e: i32 = self.nodes[u].b;
        if (!sy_is_arr(at)) {
            while (e >= 0) {
                self.ck_expr(e, SY_NONE);
                if (self.failed()) { return SY_NONE; }
                e = self.nodes[@as(usize, e)].next;
            }
            return SY_NONE;
        }
        if (self.chain_len(e) != self.arr_len_of(at)) {
            self.fail(221, self.nodes[u].off);
            return SY_NONE;
        }
        var et: i64 = self.arr_elem_of(at);
        while (e >= 0) {
            var vt: i64 = self.ck_coerce(e, et);
            if (vt != SY_NONE and vt != et) {
                self.fail(110, self.nodes[@as(usize, e)].off);
            }
            if (self.failed()) { return SY_NONE; }
            e = self.nodes[@as(usize, e)].next;
        }
        return at;
    }

    /// Indexing `base[index]` (read, SPEC §14.2 / §15.2): the BASE is
    /// checked first, then the index (an integer); the result is the
    /// element type. A non-array, non-slice base is E0220 at the whole
    /// index expression.
    fn ck_index(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var bt: i64 = self.ck_expr(self.nodes[u].a, SY_NONE);
        self.ck_int_at(self.nodes[u].b);
        if (sy_is_arr(bt)) { return self.arr_elem_of(bt); }
        if (sy_is_slice(bt)) { return self.slice_elem_of(bt); }
        if (bt == SY_NONE) { return SY_NONE; }
        self.fail(220, self.nodes[u].off);
        return SY_NONE;
    }

    /// Slicing `base[lo..hi]` (SPEC §15.2): the base, then both bounds
    /// (integers). An ARRAY base must be an addressable place — the slice
    /// borrows its storage — else E0232 at the slice expression; a slice
    /// base re-slices to its own type; anything else is E0232.
    fn ck_slicex(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var bt: i64 = self.ck_expr(self.nodes[u].a, SY_NONE);
        self.ck_int_at(self.nodes[u].b);
        self.ck_int_at(self.nodes[u].c);
        if (sy_is_arr(bt)) {
            if (!self.ck_is_place(self.nodes[u].a)) {
                self.fail(232, self.nodes[u].off);
            }
            return self.slice_of(self.arr_elem_of(bt));
        }
        if (sy_is_slice(bt)) { return bt; }
        if (bt == SY_NONE) { return SY_NONE; }
        self.fail(232, self.nodes[u].off);
        return SY_NONE;
    }

    /// Array and slice lengths have type usize. Other names resolve as
    /// fields of the base struct or of a pointer's pointee.
    fn ck_field(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var bt: i64 = self.ck_expr(self.nodes[u].a, SY_NONE);
        if (bt == SY_NONE) { return SY_NONE; }
        if (str_eq(self.cname(n), "len") and (sy_is_arr(bt) or sy_is_slice(bt))) {
            return SY_USIZE;
        }
        return self.field_type_of(bt, self.cname(n), self.nodes[u].off);
    }

    /// `field_type_of`: resolve `<base>.field`. A STRUCT base yields the
    /// declared field's type, or E0166 when it has no such field; every
    /// other base is E0165. Both land on the FIELD-ACCESS span — which,
    /// because the parser merges left-to-right, starts at the first byte of
    /// the whole postfix chain's root operand.
    fn field_type_of(self: *Ck, base: i64, fname: []u8, pos: usize) i64 {
        var st: i64 = base;
        if (sy_is_ptr(base)) { st = self.ptr_pointee_of(base); }
        if (sy_is_struct(st)) {
            var ft: i64 = self.field_ty_of(sy_struct_id(st), fname);
            if (ft != SY_NONE) { return ft; }
            self.fail(166, pos);
            return SY_NONE;
        }
        self.fail(165, pos);
        return SY_NONE;
    }

    /// A struct literal `Name{ .f = e, … }` (SPEC §10). An unknown name is
    /// E0163 at the literal (and yields no type); otherwise each
    /// initializer is visited in source order — a repeat or an unknown
    /// field is E0164 at the FIELD-INIT, a bad value is E0110 at the VALUE
    /// — and finally every declared field that no initializer named is
    /// E0164 at the LITERAL. The result is the struct type even when a
    /// field errored, exactly as the Rust arm returns `Some(Struct(id))`.
    fn ck_slit(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var st: i64 = self.resolve_base(self.cname(n));
        if (!sy_is_struct(st)) {
            self.fail(163, self.nodes[u].off);
            return SY_NONE;
        }
        var sid: i64 = sy_struct_id(st);
        var fi: i32 = self.nodes[u].a;
        while (fi >= 0) {
            var fu: usize = @as(usize, fi);
            var fname: []u8 = self.cname(fi);
            var ft: i64 = self.field_ty_of(sid, fname);
            if (ft == SY_NONE) {
                self.fail(164, self.nodes[fu].off);
                return sy_struct_of(sid);
            }
            // A repeat of a field an EARLIER initializer already named.
            var prev: i32 = self.nodes[u].a;
            while (prev >= 0 and prev != fi) {
                if (str_eq(self.cname(prev), fname)) {
                    self.fail(164, self.nodes[fu].off);
                    return sy_struct_of(sid);
                }
                prev = self.nodes[@as(usize, prev)].next;
            }
            var vt: i64 = self.ck_coerce(self.nodes[fu].a, ft);
            if (vt != SY_NONE and vt != ft) {
                self.fail(110, self.nodes[@as(usize, self.nodes[fu].a)].off);
            }
            if (self.failed()) { return sy_struct_of(sid); }
            fi = self.nodes[fu].next;
        }
        // Every declared field must be initialized.
        var s: usize = @as(usize, sid);
        var f: usize = self.st_fstart[s];
        var end: usize = f + self.st_fcount[s];
        while (f < end) : (f += 1) {
            var dname: []u8 = self.src[self.fd_noff[f] .. self.fd_noff[f] + self.fd_nlen[f]];
            var seen: bool = false;
            var q: i32 = self.nodes[u].a;
            while (q >= 0) {
                if (str_eq(self.cname(q), dname)) { seen = true; }
                q = self.nodes[@as(usize, q)].next;
            }
            if (!seen) {
                self.fail(164, self.nodes[u].off);
                return sy_struct_of(sid);
            }
        }
        return sy_struct_of(sid);
    }

    /// Numeric casts resolve their first argument as a type and their second
    /// as a value. Invalid arity is E0320; non-numeric operands are E0321.
    fn ck_as(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var a0: i32 = self.nodes[u].a;
        if (self.chain_len(a0) != 2) {
            self.fail(320, self.nodes[u].off);
            return SY_NONE;
        }
        var a1: i32 = self.nodes[@as(usize, a0)].next;
        var target: i64 = sy_from_name(self.cname(a0));
        if (!sy_is_numeric(target)) {
            self.fail(321, self.nodes[@as(usize, a0)].off);
        }
        var vt: i64 = self.ck_expr(a1, SY_NONE);
        if (vt != SY_NONE and !sy_is_numeric(vt)) {
            self.fail(321, self.nodes[@as(usize, a1)].off);
        }
        return target;
    }

    fn ck_argument(self: *Ck, arg: i32, want: i64, code: i64) void {
        var got: i64 = self.ck_expr(arg, want);
        if (got != SY_NONE and got != want) {
            self.fail(code, self.nodes[@as(usize, arg)].off);
        }
    }

    fn ck_builtin(self: *Ck, n: i32, expected: i64) i64 {
        var u: usize = @as(usize, n);
        var name: []u8 = self.cname(n);
        if (str_eq(name, "as")) { return self.ck_as(n); }
        var argc: i64 = 2;
        if (str_eq(name, "argc")) { argc = 0; }
        if (str_eq(name, "sizeOf") or str_eq(name, "typeName") or str_eq(name, "panic") or str_eq(name, "readLine")) { argc = 1; }
        if (self.arg_count(n) != argc) {
            self.fail(320, self.nodes[u].off);
            return SY_NONE;
        }
        if (str_eq(name, "argc")) { return SY_I64; }
        var arg: i32 = self.nodes[u].a;
        var bytes: i64 = self.slice_of(SY_U8);
        if (str_eq(name, "sizeOf") or str_eq(name, "typeName")) {
            if (self.resolve_base(self.cname(arg)) == SY_NONE) {
                self.fail(321, self.nodes[@as(usize, arg)].off);
            }
            if (str_eq(name, "sizeOf")) { return SY_USIZE; }
            return bytes;
        }
        if (str_eq(name, "panic")) {
            self.ck_argument(arg, bytes, 110);
            if (expected == SY_NONE) { return SY_VOID; }
            return expected;
        }
        var next: i32 = self.nodes[@as(usize, arg)].next;
        if (str_eq(name, "writeFile") or str_eq(name, "appendFile")) {
            self.ck_argument(arg, bytes, 110);
            self.ck_argument(next, bytes, 110);
            return SY_BOOL;
        }
        self.ck_argument(arg, SY_ALLOC, 321);
        if (str_eq(name, "readFile")) { self.ck_argument(next, bytes, 110); }
        if (str_eq(name, "arg")) {
            var index: i64 = self.ck_expr(next, SY_NONE);
            if (index != SY_NONE and !sy_is_int(index)) { self.fail(110, self.nodes[@as(usize, next)].off); }
        }
        return bytes;
    }

    fn ck_unary(self: *Ck, n: i32, expected: i64) i64 {
        var u: usize = @as(usize, n);
        var op: i64 = self.nodes[u].val;
        if (op == UOP_NEG) {
            var t: i64 = self.ck_expr(self.nodes[u].a, expected);
            if (t == SY_NONE) { return SY_NONE; }
            if (sy_is_int(t) and sy_is_signed(t)) { return t; }
            self.fail(110, self.nodes[u].off);
            return SY_NONE;
        }
        if (op == UOP_NOT) {
            var t2: i64 = self.ck_expr(self.nodes[u].a, SY_BOOL);
            if (t2 == SY_NONE) { return SY_NONE; }
            if (t2 == SY_BOOL) { return SY_BOOL; }
            self.fail(110, self.nodes[u].off);
            return SY_NONE;
        }
        // UOP_BNOT: any integer; a flexible literal adopts an integer
        // expectation (`expected.filter(is_int)`).
        var exp3: i64 = SY_NONE;
        if (expected != SY_NONE and sy_is_int(expected)) { exp3 = expected; }
        var t3: i64 = self.ck_expr(self.nodes[u].a, exp3);
        if (t3 == SY_NONE) { return SY_NONE; }
        if (sy_is_int(t3)) { return t3; }
        self.fail(110, self.nodes[u].off);
        return SY_NONE;
    }

    /// `check_int_operands`: both sides share a type; a flexible literal
    /// adopts `expected`, else the OTHER operand's concrete type (checked
    /// first — the anchoring order is observable through which side's
    /// diagnostic comes first), else i64.
    fn ck_operands(self: *Ck, l: i32, r: i32, expected: i64) TyPair {
        if (expected != SY_NONE) {
            var lt0: i64 = self.ck_expr(l, expected);
            var rt0: i64 = self.ck_expr(r, expected);
            return TyPair{ .lt = lt0, .rt = rt0 };
        }
        if (!self.is_flex(l)) {
            var lt1: i64 = self.ck_expr(l, SY_NONE);
            var anchor1: i64 = SY_NONE;
            if (lt1 != SY_NONE and sy_is_int(lt1)) { anchor1 = lt1; }
            var rt1: i64 = self.ck_expr(r, anchor1);
            return TyPair{ .lt = lt1, .rt = rt1 };
        }
        if (!self.is_flex(r)) {
            var rt2: i64 = self.ck_expr(r, SY_NONE);
            var anchor2: i64 = SY_NONE;
            if (rt2 != SY_NONE and sy_is_int(rt2)) { anchor2 = rt2; }
            var lt2: i64 = self.ck_expr(l, anchor2);
            return TyPair{ .lt = lt2, .rt = rt2 };
        }
        var lt3: i64 = self.ck_expr(l, SY_I64);
        var rt3: i64 = self.ck_expr(r, SY_I64);
        return TyPair{ .lt = lt3, .rt = rt3 };
    }

    fn ck_binary(self: *Ck, n: i32, expected: i64) i64 {
        var u: usize = @as(usize, n);
        var op: i64 = self.nodes[u].val;
        var l: i32 = self.nodes[u].a;
        var r: i32 = self.nodes[u].b;
        var lu: usize = @as(usize, l);
        var ru: usize = @as(usize, r);
        if (op == OPC_ADD or op == OPC_SUB or op == OPC_MUL or op == OPC_DIV or op == OPC_REM) {
            var exp: i64 = SY_NONE;
            if (expected != SY_NONE and sy_is_int(expected)) { exp = expected; }
            var p: TyPair = self.ck_operands(l, r, exp);
            if (p.lt == SY_NONE or p.rt == SY_NONE) { return SY_NONE; }
            if (!sy_is_int(p.lt) and !(op != OPC_REM and p.lt == SY_F64)) {
                self.fail(110, self.nodes[lu].off);
                return SY_NONE;
            }
            if (!sy_is_int(p.rt) and !(op != OPC_REM and p.rt == SY_F64)) {
                self.fail(110, self.nodes[ru].off);
                return SY_NONE;
            }
            if (p.lt != p.rt) {
                self.fail(110, self.nodes[u].off);
                return SY_NONE;
            }
            return p.lt;
        }
        if (op == OPC_EQ or op == OPC_NE or op == OPC_LT or op == OPC_LE or op == OPC_GT or op == OPC_GE) {
            var p2: TyPair = self.ck_operands(l, r, SY_NONE);
            if (p2.lt == SY_NONE or p2.rt == SY_NONE) { return SY_NONE; }
            // Struct values never compare: `==`/`!=` is E0168, an ORDERING
            // comparison the general E0110 — both at the operator node.
            if (sy_is_struct(p2.lt) or sy_is_struct(p2.rt)) {
                if (op == OPC_EQ or op == OPC_NE) {
                    self.fail(168, self.nodes[u].off);
                } else {
                    self.fail(110, self.nodes[u].off);
                }
                return SY_NONE;
            }
            if (p2.lt == SY_ALLOC or p2.rt == SY_ALLOC) {
                self.fail(110, self.nodes[u].off);
                return SY_NONE;
            }
            if (sy_is_aggregate(p2.lt) or sy_is_aggregate(p2.rt)) {
                self.fail(110, self.nodes[u].off);
                return SY_NONE;
            }
            if (p2.lt != p2.rt) {
                self.fail(110, self.nodes[u].off);
                return SY_NONE;
            }
            return SY_BOOL;
        }
        if (op == OPC_AND or op == OPC_OR) {
            var lt: i64 = self.ck_expr(l, SY_BOOL);
            var rt: i64 = self.ck_expr(r, SY_BOOL);
            if (lt == SY_NONE or rt == SY_NONE) { return SY_NONE; }
            // Flag-accumulation order: the lhs's diagnostic precedes the
            // rhs's; with the first-diag short-circuit, checking lhs first
            // is the whole mirror.
            var ok: bool = true;
            if (lt != SY_BOOL) {
                self.fail(110, self.nodes[lu].off);
                ok = false;
            }
            if (rt != SY_BOOL) {
                self.fail(110, self.nodes[ru].off);
                ok = false;
            }
            if (ok) { return SY_BOOL; }
            return SY_NONE;
        }
        // Bitwise / shifts: same integer type both sides.
        var exp4: i64 = SY_NONE;
        if (expected != SY_NONE and sy_is_int(expected)) { exp4 = expected; }
        var p3: TyPair = self.ck_operands(l, r, exp4);
        if (p3.lt == SY_NONE or p3.rt == SY_NONE) { return SY_NONE; }
        if (!sy_is_int(p3.lt)) {
            self.fail(110, self.nodes[lu].off);
            return SY_NONE;
        }
        if (!sy_is_int(p3.rt)) {
            self.fail(110, self.nodes[ru].off);
            return SY_NONE;
        }
        if (p3.lt != p3.rt) {
            self.fail(110, self.nodes[u].off);
            return SY_NONE;
        }
        return p3.lt;
    }

    // The method's signature belongs to the callee. Its arguments must be
    // checked with the caller's Self restored (which can be a different struct).
    fn method_type(self: *Ck, owner: i64, type_node: i32) i64 {
        var old: i64 = self.self_ty;
        self.self_ty = sy_struct_of(owner);
        var result: i64 = self.resolve_ty(type_node);
        self.self_ty = old;
        return result;
    }

    fn ck_method_call(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var recv: i32 = self.nodes[u].a;
        var ru: usize = @as(usize, recv);
        var st: i64 = SY_NONE;
        if (self.nodes[ru].kind == ND_IDENT) {
            var name: []u8 = self.cname(recv);
            var local: LkOut = self.lookup(name);
            if (!local.found) {
                // A specialized receiver retains its source spelling for
                // value lookup and carries its static type spelling in y.
                if (self.nodes[ru].ylen != 0) {
                    name = self.src[self.nodes[ru].yoff .. self.nodes[ru].yoff + self.nodes[ru].ylen];
                }
                st = self.resolve_base(name);
            }
        }
        var static_call: bool = sy_is_struct(st);
        var ptr_recv: bool = false;
        if (!static_call) {
            st = self.ck_expr(recv, SY_NONE);
            if (st == SY_NONE) { return SY_NONE; }
            ptr_recv = sy_is_ptr(st);
            if (ptr_recv) { st = self.ptr_pointee_of(st); }
        }
        if (!sy_is_struct(st)) {
            self.fail(170, self.nodes[u].off);
            return SY_NONE;
        }
        var owner: i64 = sy_struct_id(st);
        var idx: i64 = self.method_of(owner, self.cname(n));
        if (idx < 0) {
            self.fail(170, self.nodes[u].off);
            return SY_NONE;
        }
        var row: usize = @as(usize, idx);
        var fu: usize = @as(usize, self.mt_node[row]);
        var param: i32 = self.nodes[fu].a;
        var arg: i32 = self.nodes[u].b;
        if (!static_call) {
            if (!self.mt_ismethod[row]) {
                self.fail(172, self.nodes[u].off);
                return SY_NONE;
            }
            if (self.mt_isptr[row] and !ptr_recv) {
                if (!self.ck_is_place(recv)) { self.fail(231, self.nodes[ru].off); }
                if (self.addr_const_root(recv)) { self.fail(233, self.nodes[ru].off); }
            }
            param = self.nodes[@as(usize, param)].next;
        }
        var np: i64 = self.chain_len(param);
        var na: i64 = self.chain_len(arg);
        if (np != na) {
            if (static_call and self.mt_ismethod[row] and np == na + 1) {
                self.fail(172, self.nodes[u].off);
            } else {
                self.fail(171, self.nodes[u].off);
            }
            return SY_NONE;
        }
        while (arg >= 0 and !self.failed()) {
            var pu: usize = @as(usize, param);
            var expected: i64 = st;
            if (self.mt_ismethod[row] and param == self.nodes[fu].a) {
                if (self.mt_isptr[row]) { expected = self.ptr_of(st); }
            } else {
                expected = self.method_type(owner, self.nodes[pu].a);
            }
            var actual: i64 = self.ck_coerce(arg, expected);
            if (actual != SY_NONE and actual != expected) {
                self.fail(110, self.nodes[@as(usize, arg)].off);
            }
            param = self.nodes[pu].next;
            arg = self.nodes[@as(usize, arg)].next;
        }
        return self.method_type(owner, self.nodes[fu].b);
    }

    fn ck_call(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var callee: []u8 = self.cname(n);
        if (str_eq(callee, "print")) {
            var cnt: i64 = self.arg_count(n);
            if (cnt != 1) {
                self.fail(110, self.nodes[u].off);
                return SY_VOID;
            }
            var t: i64 = self.ck_expr(self.nodes[u].a, SY_NONE);
            if (t != SY_NONE) {
                // print accepts numeric values and byte slices.
                if (!sy_is_numeric(t) and !self.is_str(t)) {
                    self.fail(110, self.nodes[@as(usize, self.nodes[u].a)].off);
                }
            }
            return SY_VOID;
        }
        if (str_eq(callee, "expect")) {
            if (!self.in_test) {
                self.fail(140, self.nodes[u].off);
                return SY_VOID;
            }
            var cnt2: i64 = self.arg_count(n);
            if (cnt2 != 1) {
                self.fail(110, self.nodes[u].off);
                return SY_VOID;
            }
            var t2: i64 = self.ck_expr(self.nodes[u].a, SY_BOOL);
            if (t2 != SY_NONE) {
                if (t2 != SY_BOOL) {
                    self.fail(110, self.nodes[@as(usize, self.nodes[u].a)].off);
                }
            }
            return SY_VOID;
        }
        // -- the allocator builtins (SPEC §16), new in stage 28 ------------
        //
        // Each reports a wrong argument count as E0110 at the CALL and then
        // recovers by value-checking arguments; because only the FIRST
        // diagnostic is reported, the recovery walks can never change the
        // verdict and are not replayed.
        if (str_eq(callee, "c_allocator")) {
            if (self.arg_count(n) != 0) {
                self.fail(110, self.nodes[u].off);
            }
            return SY_ALLOC;
        }
        if (str_eq(callee, "alloc")) {
            var a0: i32 = self.nodes[u].a;
            if (self.arg_count(n) != 3) {
                self.fail(110, self.nodes[u].off);
                return SY_NONE;
            }
            var a1: i32 = self.nodes[@as(usize, a0)].next;
            var a2: i32 = self.nodes[@as(usize, a1)].next;
            // The allocator, then the COUNT (any integer — a bare literal
            // adopts `usize`), and only then the element TYPE name.
            self.ck_alloc_arg(a0);
            var nt: i64 = self.ck_expr(a2, SY_USIZE);
            if (nt != SY_NONE and !sy_is_int(nt)) {
                self.fail(110, self.nodes[@as(usize, a2)].off);
            }
            return self.slice_of(self.resolve_base(self.cname(a1)));
        }
        if (str_eq(callee, "free")) {
            var f0: i32 = self.nodes[u].a;
            if (self.arg_count(n) != 2) {
                self.fail(110, self.nodes[u].off);
                return SY_VOID;
            }
            var f1: i32 = self.nodes[@as(usize, f0)].next;
            self.ck_alloc_arg(f0);
            var st: i64 = self.ck_expr(f1, SY_NONE);
            if (st != SY_NONE and !sy_is_slice(st)) {
                self.fail(242, self.nodes[@as(usize, f1)].off);
            }
            return SY_VOID;
        }
        var fnode: i32 = self.fn_of(callee);
        if (fnode < 0) {
            self.fail(100, self.nodes[u].off);
            return SY_NONE;
        }
        var fu: usize = @as(usize, fnode);
        // Arity against the declared parameter list.
        var pcount: i64 = 0;
        var p: i32 = self.nodes[fu].a;
        while (p >= 0) {
            pcount += 1;
            p = self.nodes[@as(usize, p)].next;
        }
        var acount: i64 = self.arg_count(n);
        var rett: i64 = self.resolve_ty(self.nodes[fu].b);
        if (acount != pcount) {
            self.fail(110, self.nodes[u].off);
            return rett;
        }
        // Each argument against its parameter type, in order.
        var arg: i32 = self.nodes[u].a;
        var pp: i32 = self.nodes[fu].a;
        while (arg >= 0 and pp >= 0) {
            var pt: i64 = self.resolve_ty(self.nodes[@as(usize, pp)].a);
            var at: i64 = self.ck_coerce(arg, pt);
            if (at != SY_NONE and at != pt) {
                self.fail(110, self.nodes[@as(usize, arg)].off);
            }
            if (self.failed()) { return rett; }
            arg = self.nodes[@as(usize, arg)].next;
            pp = self.nodes[@as(usize, pp)].next;
        }
        return rett;
    }

    fn arg_count(self: *Ck, n: i32) i64 {
        return self.chain_len(self.nodes[@as(usize, n)].a);
    }

    /// `check_allocator_arg`: the leading argument of `alloc` / `free` must
    /// be an `Allocator` — E0110 at the argument.
    fn ck_alloc_arg(self: *Ck, n: i32) void {
        var t: i64 = self.ck_expr(n, SY_ALLOC);
        if (t != SY_NONE and t != SY_ALLOC) {
            self.fail(110, self.nodes[@as(usize, n)].off);
        }
    }

    // -- statements ------------------------------------------------------------

    fn ck_cond(self: *Ck, n: i32) void {
        var t: i64 = self.ck_expr(n, SY_BOOL);
        if (t != SY_NONE and t != SY_BOOL) {
            self.fail(110, self.nodes[@as(usize, n)].off);
        }
    }

    fn ck_block(self: *Ck, n: i32) void {
        if (self.failed() or n < 0) { return; }
        self.push_scope();
        var s: i32 = self.nodes[@as(usize, n)].a;
        while (s >= 0) {
            self.ck_stmt(s);
            if (self.failed()) { break; }
            s = self.nodes[@as(usize, s)].next;
        }
        self.pop_scope();
    }

    /// `check_compound_assign_arith`: the rhs is evaluated FIRST (its own
    /// diagnostics surface first), with the place type as the expectation
    /// only when it is an integer.
    fn ck_compound(self: *Ck, place_ty: i64, rhs: i32, stmt_off: usize) void {
        var exp: i64 = SY_NONE;
        if (sy_is_int(place_ty)) { exp = place_ty; }
        var rt: i64 = self.ck_expr(rhs, exp);
        if (self.failed()) { return; }
        if (!sy_is_int(place_ty)) {
            self.fail(110, stmt_off);
            return;
        }
        if (rt == SY_NONE) { return; }
        if (!sy_is_int(rt)) {
            self.fail(110, self.nodes[@as(usize, rhs)].off);
            return;
        }
        if (rt != place_ty) {
            self.fail(110, stmt_off);
        }
    }

    /// `resolve_index_base`: the `(type, mutable)` of an index-assignment
    /// base, where `mutable` is whether its ROOT binding is an assignable
    /// `var` (not a `const` / parameter). The detector admits only a NAME
    /// or a nested `[i]` chain here; each level checks its own index first
    /// and then descends, so an inner index's diagnostic precedes the
    /// root's.
    fn ck_index_base(self: *Ck, n: i32) RbOut {
        var none: RbOut = RbOut{ .ok = false, .ty = SY_NONE, .mutable = false };
        var u: usize = @as(usize, n);
        if (self.nodes[u].kind == ND_IDENT) {
            var lk: LkOut = self.lookup(self.cname(n));
            if (!lk.found) {
                self.fail(100, self.nodes[u].off);
                return none;
            }
            return RbOut{ .ok = true, .ty = lk.ty, .mutable = lk.m == M_VAR };
        }
        // A field on a pointer reaches the pointee's mutable storage.
        if (self.nodes[u].kind == ND_FIELD) {
            var fb: RbOut = self.ck_index_base(self.nodes[u].a);
            if (!fb.ok) { return none; }
            var ft: i64 = self.field_type_of(fb.ty, self.cname(n), self.nodes[u].off);
            if (ft == SY_NONE) { return none; }
            return RbOut{ .ok = true, .ty = ft, .mutable = fb.mutable or sy_is_ptr(fb.ty) };
        }
        if (self.nodes[u].kind != ND_INDEX) {
            self.fail(223, self.nodes[u].off);
            return none;
        }
        // A nested index base (`m[i][j] = e`).
        self.ck_int_at(self.nodes[u].b);
        var inner: RbOut = self.ck_index_base(self.nodes[u].a);
        if (!inner.ok) { return none; }
        if (sy_is_arr(inner.ty)) {
            return RbOut{ .ok = true, .ty = self.arr_elem_of(inner.ty), .mutable = inner.mutable };
        }
        if (sy_is_slice(inner.ty)) {
            return RbOut{ .ok = true, .ty = self.slice_elem_of(inner.ty), .mutable = inner.mutable };
        }
        self.fail(223, self.nodes[u].off);
        return none;
    }

    /// `resolve_place`: the assignable-place resolver behind a
    /// `Stmt::FieldAssign`. A NAME must be an assignable `var` (E0167 at
    /// the identifier — note it still YIELDS the type, so the rhs is
    /// checked against it); a FIELD resolves its base as a place and then
    /// the field against it; an INDEX checks its index FIRST, then the base
    /// chain — an ARRAY element assigns only through a `var` root (E0223 at
    /// the place), while a SLICE element always assigns, a slice being a
    /// mutable VIEW.
    fn ck_place(self: *Ck, n: i32) i64 {
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_DEREF) { return self.ck_expr(n, SY_NONE); }
        if (k == ND_IDENT) {
            var lk: LkOut = self.lookup(self.cname(n));
            if (!lk.found) {
                self.fail(100, self.nodes[u].off);
                return SY_NONE;
            }
            if (lk.m != M_VAR) {
                self.fail(167, self.nodes[u].off);
            }
            return lk.ty;
        }
        if (k == ND_FIELD) {
            var bt: i64 = self.place_type_query(self.nodes[u].a);
            if (!sy_is_ptr(bt)) { bt = self.ck_place(self.nodes[u].a); }
            if (bt == SY_NONE) { return SY_NONE; }
            return self.field_type_of(bt, self.cname(n), self.nodes[u].off);
        }
        self.ck_int_at(self.nodes[u].b);
        var b: RbOut = self.ck_index_base(self.nodes[u].a);
        if (!b.ok) { return SY_NONE; }
        if (sy_is_arr(b.ty)) {
            if (!b.mutable) {
                self.fail(223, self.nodes[u].off);
            }
            return self.arr_elem_of(b.ty);
        }
        if (sy_is_slice(b.ty)) { return self.slice_elem_of(b.ty); }
        self.fail(223, self.nodes[u].off);
        return SY_NONE;
    }

    fn ck_stmt(self: *Ck, n: i32) void {
        if (self.failed() or n < 0) { return; }
        var u: usize = @as(usize, n);
        var k: u8 = self.nodes[u].kind;
        if (k == ND_LET) {
            var bind_ty: i64 = SY_I64;
            if (self.nodes[u].a >= 0) {
                var dt: i64 = self.resolve_ty(self.nodes[u].a);
                var vt: i64 = self.ck_value(self.nodes[u].b, dt);
                if (vt != SY_NONE and dt != vt) {
                    self.fail(110, self.nodes[@as(usize, self.nodes[u].b)].off);
                }
                bind_ty = dt;
            } else {
                // These literals require an annotation to determine their type.
                var value: i32 = self.nodes[u].b;
                var vu: usize = @as(usize, value);
                var vk: u8 = self.nodes[vu].kind;
                if (vk == ND_NULL or vk == ND_ERRLIT or vk == ND_ENUMLIT) {
                    self.fail(260, self.nodes[vu].off);
                    return;
                }
                var vt2: i64 = self.ck_value(value, SY_NONE);
                if (vt2 != SY_NONE) { bind_ty = vt2; }
            }
            if (self.failed()) { return; }
            var m: i64 = M_VAR;
            if ((self.nodes[u].flags & F_CONST) != 0) { m = M_CONST; }
            self.define(self.nodes[u].xoff, self.nodes[u].xlen, bind_ty, m);
            return;
        }
        if (k == ND_ASSIGN) {
            var lk: LkOut = self.lookup(self.cname(n));
            if (!lk.found) {
                self.fail(100, self.nodes[u].off);
                return;
            }
            if (lk.m != M_VAR) {
                self.fail(110, self.nodes[u].off);
                return;
            }
            if (self.nodes[u].val >= 0) {
                self.ck_compound(lk.ty, self.nodes[u].a, self.nodes[u].off);
                return;
            }
            var vt3: i64 = self.ck_coerce(self.nodes[u].a, lk.ty);
            if (vt3 != SY_NONE and vt3 != lk.ty) {
                self.fail(110, self.nodes[@as(usize, self.nodes[u].a)].off);
            }
            return;
        }
        if (k == ND_PASSIGN) {
            // Index-assignment `a[i] = v` (SPEC §14.2 / §15.2). The PLACE
            // resolves first (its own diagnostics surface first); a place
            // that yields no type still checks the value, exactly like the
            // Rust `else` arm. A compound form reports its mismatch at the
            // PLACE's span, a plain one at the VALUE's.
            var pl: i32 = self.nodes[u].a;
            var pt: i64 = self.ck_place(pl);
            if (self.failed()) { return; }
            if (pt == SY_NONE) {
                self.ck_expr(self.nodes[u].b, SY_NONE);
                return;
            }
            if (self.nodes[u].val >= 0) {
                self.ck_compound(pt, self.nodes[u].b, self.nodes[@as(usize, pl)].off);
                return;
            }
            var pv: i64 = self.ck_coerce(self.nodes[u].b, pt);
            if (pv != SY_NONE and pv != pt) {
                self.fail(110, self.nodes[@as(usize, self.nodes[u].b)].off);
            }
            return;
        }
        if (k == ND_RETURN) {
            if (self.nodes[u].a >= 0) {
                if (self.ret_ty == SY_VOID) {
                    self.fail(110, self.nodes[u].off);
                    return;
                }
                var vt4: i64 = self.ck_value(self.nodes[u].a, self.ret_ty);
                if (vt4 != SY_NONE and vt4 != self.ret_ty) {
                    self.fail(110, self.nodes[@as(usize, self.nodes[u].a)].off);
                }
            } else {
                if (self.ret_ty != SY_VOID and !(sy_is_error_union(self.ret_ty) and self.wraps.payload(self.ret_ty) == SY_VOID)) {
                    self.fail(110, self.nodes[u].off);
                }
            }
            return;
        }
        if (k == ND_IF) {
            if ((self.nodes[u].flags & F_CAP) != 0) {
                var cond: i32 = self.nodes[u].a;
                var op_ty: i64 = self.ck_expr(cond, SY_NONE);
                if (self.failed()) { return; }
                if (!sy_is_optional(op_ty)) {
                    self.fail(280, self.nodes[@as(usize, cond)].off);
                    return;
                }
                self.push_scope();
                self.define(self.nodes[u].xoff, self.nodes[u].xlen, self.wraps.payload(op_ty), M_PARAM);
                self.ck_block(self.nodes[u].b);
                self.pop_scope();
            } else {
                self.ck_cond(self.nodes[u].a);
                if (self.failed()) { return; }
                self.ck_block(self.nodes[u].b);
            }
            if (self.failed()) { return; }
            if (self.nodes[u].c >= 0) { self.ck_stmt(self.nodes[u].c); }
            return;
        }
        if (k == ND_WHILE) {
            self.ck_cond(self.nodes[u].a);
            if (self.failed()) { return; }
            // The continue-clause statement checks in the loop's OUTER
            // scope, before the loop depth increments.
            if (self.nodes[u].b >= 0) {
                self.ck_stmt(self.nodes[u].b);
                if (self.failed()) { return; }
            }
            self.loop_depth += 1;
            self.ck_block(self.nodes[u].c);
            self.loop_depth -= 1;
            return;
        }
        if (k == ND_BREAK or k == ND_CONTINUE) {
            if (self.loop_depth == 0) {
                self.fail(120, self.nodes[u].off);
            }
            return;
        }
        if (k == ND_DEFER or k == ND_ERRDEFER) {
            self.ck_stmt(self.nodes[u].a);
            return;
        }
        if (k == ND_BLOCK) {
            self.ck_block(n);
            return;
        }
        // An expression statement (the only remaining subset shape); the
        // result type is discarded, exactly like `Stmt::Expr`.
        if (k == ND_FOR) {
            var it: i32 = self.nodes[u].a;
            var ty: i64 = self.ck_expr(it, SY_NONE);
            if (self.failed()) { return; }
            var elem: i64 = SY_NONE;
            if (sy_is_slice(ty)) { elem = self.slice_elem_of(ty); }
            if (sy_is_arr(ty)) { elem = self.arr_elem_of(ty); }
            if (elem == SY_NONE) {
                self.fail(300, self.nodes[@as(usize, it)].off);
                return;
            }
            self.push_scope();
            self.define(self.nodes[u].xoff, self.nodes[u].xlen, elem, M_PARAM);
            if ((self.nodes[u].flags & F_IDX) != 0) {
                self.define(self.nodes[u].yoff, self.nodes[u].ylen, SY_USIZE, M_PARAM);
            }
            self.loop_depth += 1;
            self.ck_block(self.nodes[u].b);
            self.loop_depth -= 1;
            self.pop_scope();
            return;
        }
        self.ck_value(n, SY_NONE);
    }

    // -- items -----------------------------------------------------------------

    fn pointer_receiver(self: *Ck, param: i32, owner: i64) bool {
        var t: i32 = self.nodes[@as(usize, param)].a;
        var fl: i64 = self.nodes[@as(usize, t)].flags;
        if ((fl & F_PTR) == 0 or (fl & (F_OPT | F_ERR | F_SLICE | F_ARRLIT | F_ARRPARAM)) != 0) {
            return false;
        }
        if ((fl & F_THIS) != 0 or str_eq(self.cname(t), "Self")) { return true; }
        return self.struct_id_of_name(self.cname(t)) == owner;
    }

    fn register_methods(self: *Ck, owner_node: i32) void {
        var owner: i64 = self.struct_id_of_name(self.cname(owner_node));
        var method: i32 = self.nodes[@as(usize, owner_node)].b;
        while (method >= 0) {
            var u: usize = @as(usize, method);
            var row: usize = self.mt_count;
            var first: i32 = self.nodes[u].a;
            var has_self: bool = first >= 0 and str_eq(self.cname(first), "self");
            self.mt_owner[row] = owner;
            self.mt_noff[row] = self.nodes[u].xoff;
            self.mt_nlen[row] = self.nodes[u].xlen;
            self.mt_node[row] = method;
            self.mt_ismethod[row] = has_self;
            self.mt_isptr[row] = has_self and self.pointer_receiver(first, owner);
            self.mt_count += 1;
            method = self.nodes[u].next;
        }
    }

    fn ck_func(self: *Ck, fnode: i32) void {
        var u: usize = @as(usize, fnode);
        self.ret_ty = self.resolve_ty(self.nodes[u].b);
        self.in_test = false;
        self.loop_depth = 0;
        self.push_scope();
        var p: i32 = self.nodes[u].a;
        while (p >= 0) {
            var pu: usize = @as(usize, p);
            var pt: i64 = SY_NONE;
            if (self.self_ty != SY_NONE and p == self.nodes[u].a and str_eq(self.cname(p), "self")) {
                pt = self.self_ty;
                if (self.pointer_receiver(p, sy_struct_id(pt))) { pt = self.ptr_of(self.self_ty); }
            } else {
                pt = self.resolve_ty(self.nodes[pu].a);
            }
            self.define(self.nodes[pu].xoff, self.nodes[pu].xlen, pt, M_PARAM);
            p = self.nodes[pu].next;
        }
        self.ck_block(self.nodes[u].c);
        self.pop_scope();
    }

    fn ck_test(self: *Ck, tnode: i32) void {
        var u: usize = @as(usize, tnode);
        self.ret_ty = SY_VOID;
        self.in_test = true;
        self.loop_depth = 0;
        // `check_test` pushes no parameter scope; the body block owns its
        // own (SPEC §3 / sema).
        self.ck_block(self.nodes[u].a);
        self.in_test = false;
    }
};

/// Whether `name` collides with a builtin (`E0101`, sema pass 1).
fn ss_is_builtin_name(name: []u8) bool {
    return str_eq(name, "print") or str_eq(name, "expect") or str_eq(name, "c_allocator") or str_eq(name, "alloc") or str_eq(name, "free");
}

/// Check an admitted module, returning its first diagnostic or code zero.
pub fn ss_verdict(a: Allocator, src: []u8, nodes: []Node, root: i32) SsOut {
    var ck: Ck = Ck.init(a, src, nodes);

    // Pass 0a — intern every struct NAME first, so a field type, a
    // signature or a local may refer to any struct regardless of
    // declaration order.
    var c0: i32 = root;
    while (c0 >= 0) {
        var z: usize = @as(usize, c0);
        if (nodes[z].kind == ND_STRUCT) {
            if (ck.struct_id_of_name(src[nodes[z].xoff .. nodes[z].xoff + nodes[z].xlen]) < 0) {
                ck.st_noff[ck.st_count] = nodes[z].xoff;
                ck.st_nlen[ck.st_count] = nodes[z].xlen;
                ck.st_fstart[ck.st_count] = 0;
                ck.st_fcount[ck.st_count] = 0;
                ck.st_count += 1;
            }
        }
        c0 = nodes[z].next;
    }

    // Pass 0b — resolve struct FIELD types in declaration order. A field
    // may name a struct declared EARLIER (its id is below this one's); a
    // later or self reference is a forward/cyclic one (E0160), an unknown
    // name is E0161, and a repeated field name is E0162 at the field. An
    // unresolved field type falls back to `i64` so later field access
    // still recognises the name.
    var c1: i32 = root;
    while (c1 >= 0) {
        var y: usize = @as(usize, c1);
        if (nodes[y].kind == ND_STRUCT) {
            var owner: i64 = ck.struct_id_of_name(src[nodes[y].xoff .. nodes[y].xoff + nodes[y].xlen]);
            var os: usize = @as(usize, owner);
            ck.st_fstart[os] = ck.fd_count;
            var f: i32 = nodes[y].a;
            while (f >= 0) {
                var fu: usize = @as(usize, f);
                var fname: []u8 = src[nodes[fu].xoff .. nodes[fu].xoff + nodes[fu].xlen];
                var dup: bool = false;
                var q: usize = ck.st_fstart[os];
                while (q < ck.fd_count) : (q += 1) {
                    if (str_eq(src[ck.fd_noff[q] .. ck.fd_noff[q] + ck.fd_nlen[q]], fname)) { dup = true; }
                }
                if (dup) {
                    ck.fail(162, nodes[fu].off);
                } else {
                    var fty: i64 = ck.resolve_field_ty(nodes[fu].a, owner);
                    if (fty == SY_NONE) { fty = SY_I64; }
                    ck.fd_noff[ck.fd_count] = nodes[fu].xoff;
                    ck.fd_nlen[ck.fd_count] = nodes[fu].xlen;
                    ck.fd_ty[ck.fd_count] = fty;
                    ck.fd_count += 1;
                }
                if (ck.failed()) {
                    var out0: SsOut = SsOut{ .code = ck.dcode, .pos = ck.dpos };
                    ck.deinit(a);
                    return out0;
                }
                f = nodes[fu].next;
            }
            ck.st_fcount[os] = ck.fd_count - ck.st_fstart[os];
        }
        c1 = nodes[y].next;
    }

    // Pass 1 — function items in source order: the builtin-redefinition
    // check, then the signature registration (used by calls and by the
    // Pass-2 `const X = f();` E0311 rule).
    var cur: i32 = root;
    while (cur >= 0) {
        var u: usize = @as(usize, cur);
        if (nodes[u].kind == ND_FN) {
            if (ss_is_builtin_name(src[nodes[u].xoff .. nodes[u].xoff + nodes[u].xlen])) {
                ck.fail(101, nodes[u].off);
                var out1: SsOut = SsOut{ .code = ck.dcode, .pos = ck.dpos };
                ck.deinit(a);
                return out1;
            }
            ck.fn_noff[ck.fn_count] = nodes[u].xoff;
            ck.fn_nlen[ck.fn_count] = nodes[u].xlen;
            ck.fn_node[ck.fn_count] = cur;
            ck.fn_count += 1;
        }
        cur = nodes[u].next;
    }

    // Pass 1b — collect every struct function before checking bodies, so
    // methods and associated functions can be called before declaration.
    cur = root;
    while (cur >= 0) {
        var cu: usize = @as(usize, cur);
        if (nodes[cu].kind == ND_STRUCT) { ck.register_methods(cur); }
        cur = nodes[cu].next;
    }

    // Pass 2 — top-level consts in source order: the E0311 call rule, the
    // const-eval fold, the annotation check, then the record (so a later
    // const — and every body — resolves earlier ones by name).
    cur = root;
    while (cur >= 0) {
        var u2: usize = @as(usize, cur);
        if (nodes[u2].kind == ND_CONST) {
            var v: i32 = nodes[u2].b;
            var vu: usize = @as(usize, v);
            if (nodes[vu].kind == ND_CALL) {
                if (ck.fn_of(ck.cname(v)) >= 0) {
                    // `const X = f();` where `f` is a declared fn: "not a
                    // type-constructor" (E0311). An unknown callee falls
                    // through to const-eval's E0130 instead.
                    ck.fail(311, nodes[vu].off);
                }
            }
            if (!ck.failed()) {
                var have_dt: bool = nodes[u2].a >= 0;
                var dt: i64 = SY_NONE;
                if (have_dt) { dt = ck.resolve_ty(nodes[u2].a); }
                var evd: EvOut = ck.ev(v);
                if (evd.kind != 0) {
                    if (have_dt) {
                        var ok: bool = false;
                        if (evd.kind == 1) { ok = sy_is_int(dt); }
                        if (evd.kind == 2) { ok = dt == SY_BOOL; }
                        if (!ok) {
                            ck.fail(110, nodes[vu].off);
                        }
                    }
                    if (!ck.failed()) {
                        var ty: i64 = dt;
                        if (!have_dt) {
                            ty = SY_I64;
                            if (evd.kind == 2) { ty = SY_BOOL; }
                        }
                        ck.co_noff[ck.co_count] = nodes[u2].xoff;
                        ck.co_nlen[ck.co_count] = nodes[u2].xlen;
                        ck.co_kind[ck.co_count] = evd.kind;
                        ck.co_val[ck.co_count] = evd.val;
                        ck.co_ty[ck.co_count] = ty;
                        ck.co_count += 1;
                    }
                }
            }
            if (ck.failed()) {
                var out2: SsOut = SsOut{ .code = ck.dcode, .pos = ck.dpos };
                ck.deinit(a);
                return out2;
            }
        }
        cur = nodes[u2].next;
    }

    // Pass 3 — fn and test bodies in source order.
    cur = root;
    while (cur >= 0) {
        var u3: usize = @as(usize, cur);
        if (nodes[u3].kind == ND_FN) {
            ck.ck_func(cur);
        }
        if (nodes[u3].kind == ND_STRUCT) {
            ck.self_ty = sy_struct_of(ck.struct_id_of_name(ck.cname(cur)));
            var method: i32 = nodes[u3].b;
            while (method >= 0 and !ck.failed()) {
                ck.ck_func(method);
                method = nodes[@as(usize, method)].next;
            }
            ck.self_ty = SY_NONE;
        }
        if (nodes[u3].kind == ND_TEST) {
            ck.ck_test(cur);
        }
        if (ck.failed()) {
            var out3: SsOut = SsOut{ .code = ck.dcode, .pos = ck.dpos };
            ck.deinit(a);
            return out3;
        }
        cur = nodes[u3].next;
    }

    var out: SsOut = SsOut{ .code = 0, .pos = 0 };
    ck.deinit(a);
    return out;
}
