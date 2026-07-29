//SPEC: §23.1+§10 `[]u8` is an ordinary method return type — a method returns a stored string, a bare literal, or a sub-slice of `self`
//OUT: Grace
//OUT: human
//OUT: Gra
//OUT: 5

const Person = struct {
    name: []u8,

    fn who(self: Person) []u8 {
        return self.name;          // the stored view, returned by value
    }

    fn species(self: Person) []u8 {
        return "human";            // a literal, straight out of a method
    }

    fn prefix(self: Person, n: usize) []u8 {
        return self.name[0..n];    // a sub-slice of the receiver's string
    }
};

pub fn main() void {
    var p: Person = Person{ .name = "Grace" };
    print(p.who());        // Grace
    print(p.species());    // human
    print(p.prefix(3));    // Gra
    print(p.who().len);    // 5 — slice ops chain off the returned string
}
