// Specialize type-parameter templates for semantic checking (§17, §25, §42).
// The emitter keeps the original module. All diagnostic spans in this copy
// still refer to the input; only the names of instances are synthesized.
@import("emit.ks");

pub const SgOut = struct {
    src: []u8,
    nodes: []Node,
    root: i32,
    code: i64,
    pos: usize,
    skip: bool,
};

const SgName = struct {
    off: usize,
    len: usize,
};

const SgTemplate = struct {
    node: i32,
    parameter_count: usize,
    struct_body: i32,
    has_value_params: bool,
};

const SgAlias = struct {
    node: i32,
    ty: SgName,
};

const SgInstance = struct {
    template_id: i32,
    args: []SgName,
    name: SgName,
    parent: i32,
    decl: i32,
    linked: bool,
};

fn sg_name(n: Node) SgName {
    return SgName{ .off = n.xoff, .len = n.xlen };
}

const Sg = struct {
    allocator: Allocator,
    src: []u8,
    input: []Node,
    text: StrBuilder,
    nodes: []Node,
    node_count: usize,
    templates: []SgTemplate,
    template_count: usize,
    aliases: []SgAlias,
    alias_count: usize,
    type_names: []SgName,
    type_count: usize,
    instances: []SgInstance,
    instance_count: usize,
    active_instance: i32,
    owner_name: SgName,
    items: Chain,
    code: i64,
    pos: usize,
    skip: bool,

    fn init(a: Allocator, src: []u8, input: []Node, items: usize) Self {
        var text: StrBuilder = StrBuilder.init(a);
        text.append(a, src);
        return Self{
            .allocator = a,
            .src = src,
            .input = input,
            .text = text,
            .nodes = alloc(a, Node, input.len + 1),
            .node_count = 0,
            .templates = alloc(a, SgTemplate, items),
            .template_count = 0,
            .aliases = alloc(a, SgAlias, items),
            .alias_count = 0,
            .type_names = alloc(a, SgName, items),
            .type_count = 0,
            .instances = alloc(a, SgInstance, 8),
            .instance_count = 0,
            .active_instance = -1,
            .owner_name = SgName{ .off = 0, .len = 0 },
            .items = Chain.init(),
            .code = 0,
            .pos = 0,
            .skip = false,
        };
    }

    fn err(self: *Self, code: i64, pos: usize) void {
        if (self.code == 0 and !self.skip) {
            self.code = code;
            self.pos = pos;
        }
    }

    fn unsupported(self: *Self, pos: usize) void {
        if (self.code == 0 and !self.skip) {
            self.skip = true;
            self.pos = pos;
        }
    }

    fn bytes(self: *Self, n: SgName) []u8 {
        return self.text.buf[n.off..n.off + n.len];
    }

    fn same(self: *Self, l: SgName, r: SgName) bool {
        return l.len == r.len and (l.off == r.off or str_eq(self.bytes(l), self.bytes(r)));
    }

    fn original(self: *Self, n: i32) Node {
        return self.input[@as(usize, n)];
    }

    fn push(self: *Self, node: Node) i32 {
        if (self.node_count == self.nodes.len) {
            var grown: []Node = alloc(self.allocator, Node, self.node_count * 2);
            var i: usize = 0;
            while (i < self.node_count) : (i += 1) {
                grown[i] = self.nodes[i];
            }
            free(self.allocator, self.nodes);
            self.nodes = grown;
        }
        var id: usize = self.node_count;
        self.nodes[id] = node;
        self.node_count += 1;
        return @as(i32, id);
    }

    fn register_fn(self: *Self, id: i32) void {
        var f: Node = self.original(id);
        var ctor: bool = es_ty_is_type_kw(self.src, self.input, f.b);
        var count: usize = 0;
        var value: bool = false;
        var p: i32 = f.a;
        while (p >= 0) {
            var param: Node = self.original(p);
            if ((param.flags & F_COMPTIME) != 0) {
                count += 1;
                if (!es_ty_is_type_kw(self.src, self.input, param.a)) {
                    if (ctor) {
                        self.err(310, f.off);
                        return;
                    }
                    var pt: Node = self.original(param.a);
                    if (pt.flags != 0 or !et_is_int(et_from_name(self.bytes(sg_name(pt))))) {
                        self.err(250, param.off);
                        return;
                    }
                    value = true;
                }
            } else if (ctor) {
                self.err(310, f.off);
                return;
            }
            p = param.next;
        }
        var struct_body: i32 = -1;
        if (ctor) {
            if (count == 0) {
                self.err(310, f.off);
                return;
            }
            var block: Node = self.original(f.c);
            var r: i32 = block.a;
            if (r < 0 or self.original(r).kind != ND_RETURN or self.original(r).next >= 0) {
                self.err(310, block.off);
                return;
            }
            struct_body = self.original(r).a;
            if (struct_body < 0 or self.original(struct_body).kind != ND_STRUCTTYPE) {
                self.err(310, block.off);
                return;
            }
        }
        if (count > 0) {
            if (str_eq(self.bytes(sg_name(f)), "print")
                or str_eq(self.bytes(sg_name(f)), "expect")
                or str_eq(self.bytes(sg_name(f)), "alloc")
                or str_eq(self.bytes(sg_name(f)), "free")
                or str_eq(self.bytes(sg_name(f)), "c_allocator")) {
                self.err(101, f.off);
                return;
            }
            self.templates[self.template_count] = SgTemplate{
                .node = id,
                .parameter_count = count,
                .struct_body = struct_body,
                .has_value_params = value,
            };
            self.template_count += 1;
        }
    }

    fn template(self: *Self, name: SgName) i32 {
        var i: usize = 0;
        while (i < self.template_count) : (i += 1) {
            if (self.same(name, sg_name(self.original(self.templates[i].node)))) {
                return @as(i32, i);
            }
        }
        return -1;
    }

    fn constructor(self: *Self, name: SgName) i32 {
        var id: i32 = self.template(name);
        if (id >= 0 and self.templates[@as(usize, id)].struct_body >= 0) {
            return id;
        }
        return -1;
    }

    fn alias_of(self: *Self, name: SgName) i32 {
        var i: usize = 0;
        while (i < self.alias_count) : (i += 1) {
            if (self.same(name, sg_name(self.original(self.aliases[i].node)))) {
                return @as(i32, i);
            }
        }
        return -1;
    }

    fn substituted(self: *Self, name: SgName) SgName {
        if (self.owner_name.len > 0 and str_eq(self.bytes(name), "Self")) {
            return self.owner_name;
        }
        if (self.active_instance >= 0) {
            var inst: SgInstance = self.instances[@as(usize, self.active_instance)];
            var p: i32 = self.original(self.templates[@as(usize, inst.template_id)].node).a;
            var i: usize = 0;
            while (p >= 0) {
                var param: Node = self.original(p);
                if ((param.flags & F_COMPTIME) != 0) {
                    if (self.same(name, sg_name(param))) {
                        return inst.args[i];
                    }
                    i += 1;
                }
                p = param.next;
            }
        }
        return name;
    }

    fn concrete(self: *Self, name: SgName) SgName {
        var actual: SgName = self.substituted(name);
        var alias: i32 = self.alias_of(actual);
        if (alias >= 0) {
            return self.aliases[@as(usize, alias)].ty;
        }
        return actual;
    }

    fn known(self: *Self, name: SgName) bool {
        if (name.off >= self.src.len or et_from_name(self.bytes(name)) != ET_NONE) {
            return true;
        }
        var i: usize = 0;
        while (i < self.type_count) : (i += 1) {
            if (self.same(name, self.type_names[i])) {
                return true;
            }
        }
        return false;
    }

    fn intern(self: *Self, template_id: i32, args: []SgName, pos: usize) SgName {
        var i: usize = 0;
        while (i < self.instance_count) : (i += 1) {
            var prev: SgInstance = self.instances[i];
            if (prev.template_id == template_id) {
                var j: usize = 0;
                while (j < args.len and self.same(args[j], prev.args[j])) {
                    j += 1;
                }
                if (j == args.len) {
                    free(self.allocator, args);
                    return prev.name;
                }
            }
        }
        // Recursion on the same arguments reuses the existing instance. Treat
        // polymorphically recursive expansion as an unsupported template.
        var ancestor: i32 = self.active_instance;
        while (ancestor >= 0) {
            var prior: SgInstance = self.instances[@as(usize, ancestor)];
            if (prior.template_id == template_id) {
                self.unsupported(pos);
                free(self.allocator, args);
                return prior.name;
            }
            ancestor = prior.parent;
        }
        if (self.instance_count == self.instances.len) {
            var grown: []SgInstance = alloc(self.allocator, SgInstance, self.instance_count * 2);
            var k: usize = 0;
            while (k < self.instance_count) : (k += 1) {
                grown[k] = self.instances[k];
            }
            free(self.allocator, self.instances);
            self.instances = grown;
        }
        var off: usize = self.text.count;
        self.text.append(self.allocator, "$instance");
        self.text.append_i64(self.allocator, @as(i64, self.instance_count));
        var name: SgName = SgName{ .off = off, .len = self.text.count - off };
        self.instances[self.instance_count] = SgInstance{
            .template_id = template_id,
            .args = args,
            .name = name,
            .parent = self.active_instance,
            .decl = -1,
            .linked = false,
        };
        self.instance_count += 1;
        return name;
    }

    // Both type-position and expression-position applications use the
    // same instance registry. Function type arguments are bare names.
    fn apply(self: *Self, template_id: i32, head: i32, pos: usize) SgName {
        var t: SgTemplate = self.templates[@as(usize, template_id)];
        var none: SgName = SgName{ .off = 0, .len = 0 };
        var args: []SgName = alloc(self.allocator, SgName, t.parameter_count);
        var n: i32 = head;
        var i: usize = 0;
        while (i < t.parameter_count) : (i += 1) {
            if (n < 0) {
                if (t.struct_body >= 0) {
                    self.err(311, pos);
                } else {
                    self.err(252, pos);
                }
                free(self.allocator, args);
                return none;
            }
            var arg: Node = self.original(n);
            if (t.has_value_params) {
                self.unsupported(arg.off);
                free(self.allocator, args);
                return none;
            }
            var valid: bool = arg.kind == ND_IDENT or arg.kind == ND_TYPE;
            var resolved: SgName = self.concrete(sg_name(arg));
            // The parser accepts only base types and nested applications in
            // this position. Never erase a wrapper from an incoming type.
            if (arg.kind == ND_TYPE and (arg.flags & ~(F_APP | F_THIS)) != 0) {
                self.unsupported(arg.off);
                free(self.allocator, args);
                return none;
            }
            if (arg.kind == ND_TYPE and (arg.flags & F_THIS) != 0) {
                resolved = self.owner_name;
            }
            if (t.struct_body >= 0 and (arg.kind == ND_CALL or (arg.flags & F_APP) != 0)) {
                var sub: i32 = self.constructor(sg_name(arg));
                if (sub < 0) {
                    self.err(312, arg.off);
                    free(self.allocator, args);
                    return none;
                }
                resolved = self.apply(sub, arg.a, arg.off);
                valid = true;
            }
            if (!valid or !self.known(resolved)) {
                if (t.struct_body >= 0) {
                    self.err(311, arg.off);
                } else {
                    self.err(251, arg.off);
                }
                free(self.allocator, args);
                return none;
            }
            args[i] = resolved;
            n = arg.next;
        }
        if (t.struct_body >= 0 and n >= 0) {
            self.err(311, pos);
            free(self.allocator, args);
            return none;
        }
        return self.intern(template_id, args, pos);
    }

    fn copies(self: *Self, head: i32) i32 {
        var out: Chain = Chain.init();
        var n: i32 = head;
        while (n >= 0 and self.code == 0 and !self.skip) {
            var id: i32 = self.copy_one(n);
            if (id >= 0) {
                out.add(self.nodes, id);
            }
            n = self.original(n).next;
        }
        return out.head;
    }

    fn ident(self: *Self, basis: Node, name: SgName) i32 {
        var node: Node = basis;
        node.kind = ND_IDENT;
        node.a = -1;
        node.b = -1;
        node.c = -1;
        node.next = -1;
        node.xoff = name.off;
        node.xlen = name.len;
        return self.push(node);
    }

    fn copy_one(self: *Self, id: i32) i32 {
        var node: Node = self.original(id);
        node.next = -1;
        var name: SgName = sg_name(node);
        if (node.kind == ND_STRUCTTYPE) {
            self.err(310, node.off);
            return -1;
        }
        if (node.kind == ND_TYPE or node.kind == ND_SLIT) {
            var actual: SgName = self.concrete(name);
            if ((node.flags & F_APP) != 0) {
                var ctor: i32 = self.constructor(name);
                if (ctor < 0) {
                    self.err(312, node.off);
                    return -1;
                }
                actual = self.apply(ctor, node.a, node.off);
                node.flags = node.flags & ~F_APP;
                node.a = -1;
            }
            node.xoff = actual.off;
            node.xlen = actual.len;
        }
        if (node.kind == ND_MCALL) {
            var recv: Node = self.original(node.a);
            var receiver_ctor: i32 = -1;
            if (recv.kind == ND_CALL) { receiver_ctor = self.constructor(sg_name(recv)); }
            if (recv.kind == ND_IDENT) {
                // Keep the value spelling. Only if it is unbound does the
                // checker consult the concrete type name for a static call.
                var static_name: SgName = self.concrete(sg_name(recv));
                if (!self.same(static_name, sg_name(recv))) {
                    recv.yoff = static_name.off;
                    recv.ylen = static_name.len;
                }
                node.a = self.ident(recv, sg_name(recv));
            } else if (receiver_ctor >= 0) {
                var rname: SgName = self.apply(receiver_ctor, recv.a, recv.off);
                node.a = self.ident(recv, rname);
            } else {
                node.a = self.copy_one(node.a);
            }
            node.b = self.copies(node.b);
            return self.push(node);
        }
        if (node.kind == ND_CALL) {
            var template_id: i32 = self.template(name);
            if (template_id >= 0) {
                var t: SgTemplate = self.templates[@as(usize, template_id)];
                if (t.struct_body >= 0) {
                    self.err(312, node.off);
                    return -1;
                }
                var fn_name: SgName = self.apply(template_id, node.a, node.off);
                if (self.code != 0 or self.skip) {
                    return -1;
                }
                node.xoff = fn_name.off;
                node.xlen = fn_name.len;
                var j: usize = 0;
                while (j < t.parameter_count) : (j += 1) {
                    node.a = self.original(node.a).next;
                }
            }
        }
        // These arguments denote types in the expression grammar.
        var slot: i64 = -1;
        if (node.kind == ND_BUILTIN
            and (str_eq(self.bytes(name), "as")
            or str_eq(self.bytes(name), "typeName")
            or str_eq(self.bytes(name), "sizeOf")
            or str_eq(self.bytes(name), "enumFromInt"))) {
            slot = 0;
        }
        if (node.kind == ND_CALL and str_eq(self.bytes(name), "alloc")) {
            slot = 1;
        }
        if (slot >= 0) {
            var out: Chain = Chain.init();
            var x: i32 = node.a;
            var ix: i64 = 0;
            while (x >= 0 and self.code == 0 and !self.skip) : (ix += 1) {
                var raw: Node = self.original(x);
                var got: i32 = -1;
                if (ix == slot and raw.kind == ND_IDENT) {
                    var ty: SgName = self.substituted(sg_name(raw));
                    if (slot == 1 and self.alias_of(ty) >= 0) {
                        self.err(241, raw.off);
                    }
                    got = self.ident(raw, self.concrete(ty));
                } else {
                    got = self.copy_one(x);
                }
                if (got >= 0) {
                    out.add(self.nodes, got);
                }
                x = raw.next;
            }
            node.a = out.head;
            return self.push(node);
        }
        if (node.kind == ND_STRUCT) {
            var old: SgName = self.owner_name;
            // Plain struct fields resolve before constructors and aliases
            // are registered (Rust sema pass 0b). Only fields inside an
            // instantiated constructor use generic type resolution.
            var field: i32 = node.a;
            while (field >= 0) {
                var ty: Node = self.original(self.original(field).a);
                if (self.alias_of(sg_name(ty)) >= 0 or self.constructor(sg_name(ty)) >= 0) {
                    self.err(161, ty.off);
                    return -1;
                }
                field = self.original(field).next;
            }
            node.a = self.copies(node.a);
            self.owner_name = name;
            node.b = self.copies(node.b);
            self.owner_name = old;
            return self.push(node);
        }
        node.a = self.copies(node.a);
        node.b = self.copies(node.b);
        node.c = self.copies(node.c);
        return self.push(node);
    }

    fn materialize(self: *Self, index: usize) void {
        self.active_instance = @as(i32, index);
        var inst: SgInstance = self.instances[index];
        var t: SgTemplate = self.templates[@as(usize, inst.template_id)];
        var node: Node = self.original(t.node);
        node.next = -1;
        node.xoff = inst.name.off;
        node.xlen = inst.name.len;
        if (t.struct_body >= 0) {
            var st: Node = self.original(t.struct_body);
            node.kind = ND_STRUCT;
            node.c = -1;
            self.owner_name = inst.name;
            node.a = self.copies(st.a);
            node.b = self.copies(st.b);
            self.owner_name = SgName{ .off = 0, .len = 0 };
        } else {
            var params: Chain = Chain.init();
            var p: i32 = node.a;
            while (p >= 0 and self.code == 0 and !self.skip) {
                var param: Node = self.original(p);
                if ((param.flags & F_COMPTIME) == 0) {
                    var cp: i32 = self.copy_one(p);
                    params.add(self.nodes, cp);
                }
                p = param.next;
            }
            node.a = params.head;
            node.b = self.copies(node.b);
            node.c = self.copies(node.c);
        }
        var decl: i32 = self.push(node);
        self.instances[index].decl = decl;
        self.active_instance = -1;
    }

    fn ready(self: *Self, index: usize) bool {
        var item: Node = self.nodes[@as(usize, self.instances[index].decl)];
        if (item.kind != ND_STRUCT) {
            return true;
        }
        var f: i32 = item.a;
        while (f >= 0) {
            var field: Node = self.nodes[@as(usize, f)];
            var ty: Node = self.nodes[@as(usize, field.a)];
            if (ty.xoff >= self.src.len) {
                var j: usize = 0;
                while (j < self.instance_count) : (j += 1) {
                    if (self.instances[j].name.off == ty.xoff and !self.instances[j].linked) {
                        return false;
                    }
                }
            }
            f = field.next;
        }
        return true;
    }

    fn expand(self: *Self, root: i32) void {
        var n: i32 = root;
        while (n >= 0 and self.code == 0) {
            var decl: Node = self.original(n);
            if (decl.kind == ND_FN) {
                self.register_fn(n);
            }
            if (decl.kind == ND_STRUCT or decl.kind == ND_ENUM or decl.kind == ND_UNION) {
                self.type_names[self.type_count] = sg_name(decl);
                self.type_count += 1;
            }
            n = decl.next;
        }
        // Resolve aliases in source order before checking function signatures.
        n = root;
        while (n >= 0 and self.code == 0 and !self.skip) {
            var item: Node = self.original(n);
            if (item.kind == ND_CONST and self.original(item.b).kind == ND_CALL) {
                var call: Node = self.original(item.b);
                var ctor: i32 = self.constructor(sg_name(call));
                if (ctor >= 0) {
                    var name: SgName = self.apply(ctor, call.a, call.off);
                    self.aliases[self.alias_count] = SgAlias{ .node = n, .ty = name };
                    self.alias_count += 1;
                }
            }
            n = item.next;
        }
        n = root;
        while (n >= 0 and self.code == 0 and !self.skip) {
            var original: Node = self.original(n);
            var is_template: bool = original.kind == ND_FN and self.template(sg_name(original)) >= 0;
            var is_alias: bool = original.kind == ND_CONST and self.alias_of(sg_name(original)) >= 0;
            if (!is_template and !is_alias) {
                var id: i32 = self.copy_one(n);
                if (id >= 0) {
                    self.items.add(self.nodes, id);
                }
            }
            n = original.next;
        }
        var i: usize = 0;
        while (i < self.instance_count and self.code == 0 and !self.skip) : (i += 1) {
            self.materialize(i);
        }
        // Plain struct checking requires field dependencies to precede owners.
        var left: usize = self.instance_count;
        while (left > 0 and self.code == 0 and !self.skip) {
            var prev: usize = left;
            i = 0;
            while (i < self.instance_count) : (i += 1) {
                if (!self.instances[i].linked and self.ready(i)) {
                    self.items.add(self.nodes, self.instances[i].decl);
                    self.instances[i].linked = true;
                    left -= 1;
                }
            }
            if (prev == left) {
                self.unsupported(self.original(self.templates[@as(usize, self.instances[0].template_id)].node).off);
            }
        }
    }
};

pub fn sg_expand(a: Allocator, src: []u8, nodes: []Node, root: i32) SgOut {
    var items: usize = 0;
    var n: i32 = root;
    var needed: bool = false;
    while (n >= 0) : (n = nodes[@as(usize, n)].next) {
        items += 1;
        var item: Node = nodes[@as(usize, n)];
        if (item.kind == ND_FN) {
            if (es_ty_is_type_kw(src, nodes, item.b)) {
                needed = true;
            }
            var p: i32 = item.a;
            while (p >= 0 and !needed) : (p = nodes[@as(usize, p)].next) {
                if ((nodes[@as(usize, p)].flags & F_COMPTIME) != 0) {
                    needed = true;
                }
            }
        }
    }
    // Even without declarations, an application of an unknown constructor
    // or a struct type used as a value must produce its language diagnostic.
    var probe: usize = 0;
    while (probe < nodes.len and !needed) : (probe += 1) {
        var candidate: Node = nodes[probe];
        needed = candidate.kind == ND_STRUCTTYPE or candidate.kind == ND_TYPE and (candidate.flags & F_APP) != 0;
    }
    if (!needed) {
        return SgOut{ .src = src, .nodes = nodes, .root = root, .code = 0, .pos = 0, .skip = false };
    }
    var sg: Sg = Sg.init(a, src, nodes, items);
    sg.expand(root);
    var i: usize = 0;
    while (i < sg.instance_count) : (i += 1) {
        free(a, sg.instances[i].args);
    }
    free(a, sg.instances);
    free(a, sg.templates);
    free(a, sg.aliases);
    free(a, sg.type_names);
    return SgOut{
        .src = sg.text.buf[0..sg.text.count],
        .nodes = sg.nodes[0..sg.node_count],
        .root = sg.items.head,
        .code = sg.code,
        .pos = sg.pos,
        .skip = sg.skip,
    };
}
