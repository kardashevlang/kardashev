// tests/std/heap.ks — the binary MAX-heap module: the `Heap` priority queue
// plus the free functions `heapify`, `heap_sort`, `heap_is_valid` and
// `heap_k_largest`.
//
// Every expectation is hand-computed: heap layouts are simulated by hand
// (sift-up/sift-down are written out in the comments where the exact array
// is pinned), sorted outputs are the mathematical answer, and the
// empty-heap results follow the documented `?i64` convention. Nothing is
// echoed back from the implementation.

@import("std");

test "heap: an empty heap yields null from peek/pop/replace" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init(a);
    expect(h.is_empty());
    expect(h.len() == 0);
    expect(h.capacity() == 4);                          // init's 4 slots

    // -77 is the sentinel: it is only ever produced by `orelse`.
    expect((h.peek_max() orelse 0 - 77) == 0 - 77);
    expect((h.pop_max() orelse 0 - 77) == 0 - 77);

    // replace_max on an empty heap changes nothing and does NOT insert.
    expect((h.replace_max(5) orelse 0 - 77) == 0 - 77);
    expect(h.len() == 0);
    expect(h.is_empty());
    expect((h.peek_max() orelse 0 - 77) == 0 - 77);

    h.deinit(a);
}

test "heap: a single element pushes, peeks and pops" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init(a);
    h.push(a, 42);
    expect(h.len() == 1);
    expect(!h.is_empty());
    expect(h.peek_max().? == 42);
    expect(h.peek_max().? == 42);                       // peek does not consume
    expect(h.len() == 1);
    expect(h.pop_max().? == 42);
    expect(h.is_empty());
    expect((h.pop_max() orelse 0 - 77) == 0 - 77);      // empty again
    h.deinit(a);
}

test "heap: pops come out largest first" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init(a);
    h.push(a, 5);
    h.push(a, 3);
    h.push(a, 8);
    h.push(a, 1);
    h.push(a, 9);
    h.push(a, 2);
    h.push(a, 7);
    expect(h.len() == 7);
    expect(h.peek_max().? == 9);
    expect(h.pop_max().? == 9);
    expect(h.pop_max().? == 8);
    expect(h.pop_max().? == 7);
    expect(h.pop_max().? == 5);
    expect(h.pop_max().? == 3);
    expect(h.pop_max().? == 2);
    expect(h.pop_max().? == 1);
    expect(h.is_empty());
    h.deinit(a);
}

test "heap: duplicates are all kept" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init(a);
    h.push(a, 4);
    h.push(a, 4);
    h.push(a, 7);
    h.push(a, 4);
    h.push(a, 7);
    expect(h.len() == 5);
    expect(h.pop_max().? == 7);
    expect(h.pop_max().? == 7);
    expect(h.len() == 3);
    expect(h.pop_max().? == 4);
    expect(h.pop_max().? == 4);
    expect(h.pop_max().? == 4);
    expect(h.is_empty());
    h.deinit(a);
}

test "heap: the backing buffer doubles (4 -> 8 -> 16)" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init(a);
    expect(h.capacity() == 4);
    // Ascending pushes are the worst case: every one climbs to the root.
    var i: i64 = 1;
    while (i <= 4) : (i += 1) {
        h.push(a, i);
    }
    expect(h.capacity() == 4);          // exactly full, no growth yet
    h.push(a, 5);
    expect(h.capacity() == 8);          // the 5th push doubled it
    i = 6;                              // 5 is already in
    while (i <= 8) : (i += 1) {
        h.push(a, i);
    }
    expect(h.len() == 8);
    expect(h.capacity() == 8);
    h.push(a, 9);
    h.push(a, 10);
    expect(h.len() == 10);
    expect(h.capacity() == 16);
    expect(h.peek_max().? == 10);
    // Everything survived the two copies, in order.
    var want: i64 = 10;
    while (want >= 1) : (want -= 1) {
        expect(h.pop_max().? == want);
    }
    expect(h.is_empty());
    expect(h.capacity() == 16);         // the buffer is never shrunk
    h.deinit(a);
}

test "heap: init_capacity reserves up front; 0 still allocates a slot" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init_capacity(a, 16);
    expect(h.capacity() == 16);
    expect(h.len() == 0);
    var i: i64 = 0;
    while (i < 16) : (i += 1) {
        h.push(a, i * 3);
    }
    expect(h.len() == 16);
    expect(h.capacity() == 16);         // no growth happened
    expect(h.pop_max().? == 45);        // 15 * 3
    h.deinit(a);

    var z: Heap = Heap.init_capacity(a, 0);
    expect(z.capacity() == 1);          // doubling from 0 would never grow
    expect(z.len() == 0);
    z.push(a, 1);
    z.push(a, 2);                       // forces 1 -> 2
    expect(z.capacity() == 2);
    expect(z.pop_max().? == 2);
    expect(z.pop_max().? == 1);
    z.deinit(a);
}

test "heap: interleaved pushes and pops" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init(a);
    h.push(a, 10);                      // [10]
    h.push(a, 4);                       // [10, 4]
    expect(h.pop_max().? == 10);        // [4]
    h.push(a, 15);                      // [15, 4]
    h.push(a, 2);                       // [15, 4, 2]
    expect(h.pop_max().? == 15);        // [4, 2]
    expect(h.peek_max().? == 4);
    h.push(a, 8);                       // [4,2,8] -> sift up -> [8, 2, 4]
    expect(h.peek_max().? == 8);
    expect(h.len() == 3);
    expect(h.pop_max().? == 8);         // [4, 2]
    expect(h.pop_max().? == 4);
    expect(h.pop_max().? == 2);
    expect((h.pop_max() orelse 0 - 77) == 0 - 77);
    h.deinit(a);
}

test "heap: replace_max swaps the root in one sift" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init(a);
    h.push(a, 5);                       // [5]
    h.push(a, 9);                       // [5,9] -> [9, 5]
    h.push(a, 3);                       // [9, 5, 3]
    expect(h.capacity() == 4);

    // Root 9 replaced by 1: [1,5,3] sifts to [5,1,3].
    expect(h.replace_max(1).? == 9);
    expect(h.len() == 3);               // size never changes
    expect(h.peek_max().? == 5);
    expect(h.capacity() == 4);          // and it never reallocates

    // Root 5 replaced by 100: 100 dominates immediately.
    expect(h.replace_max(100).? == 5);
    expect(h.peek_max().? == 100);
    expect(h.len() == 3);

    expect(h.pop_max().? == 100);
    expect(h.pop_max().? == 3);
    expect(h.pop_max().? == 1);
    expect(h.is_empty());
    h.deinit(a);
}

test "heap: clear empties the heap but keeps the buffer" {
    var a: Allocator = c_allocator();
    var h: Heap = Heap.init(a);
    var i: i64 = 1;
    while (i <= 6) : (i += 1) {
        h.push(a, i);
    }
    expect(h.len() == 6);
    expect(h.capacity() == 8);
    h.clear();
    expect(h.len() == 0);
    expect(h.is_empty());
    expect(h.capacity() == 8);                          // buffer retained
    expect((h.peek_max() orelse 0 - 77) == 0 - 77);
    // Still perfectly usable afterwards.
    h.push(a, 20);
    h.push(a, 60);
    h.push(a, 40);
    expect(h.len() == 3);
    expect(h.capacity() == 8);                          // no realloc needed
    expect(h.pop_max().? == 60);
    expect(h.pop_max().? == 40);
    expect(h.pop_max().? == 20);
    h.deinit(a);
}

test "heap: push_slice pushes every element in order" {
    var a: Allocator = c_allocator();
    var src: [8]i64 = [8]i64{ 3, 1, 4, 1, 5, 9, 2, 6 };
    var h: Heap = Heap.init(a);
    h.push_slice(a, src[0..8]);
    expect(h.len() == 8);
    expect(h.pop_max().? == 9);
    expect(h.pop_max().? == 6);
    expect(h.pop_max().? == 5);
    expect(h.pop_max().? == 4);
    expect(h.pop_max().? == 3);
    expect(h.pop_max().? == 2);
    expect(h.pop_max().? == 1);
    expect(h.pop_max().? == 1);
    expect(h.is_empty());
    // The source slice was only read.
    expect(src[0] == 3);
    expect(src[5] == 9);
    expect(src[7] == 6);
    h.deinit(a);
}

test "heap: from_slice copies the input and heapifies in place" {
    var a: Allocator = c_allocator();
    var src: [5]i64 = [5]i64{ 3, 1, 4, 1, 5 };
    var h: Heap = Heap.from_slice(a, src[0..5]);
    expect(h.len() == 5);
    expect(h.capacity() == 5);                  // exactly the input length
    expect(h.peek_max().? == 5);
    expect(heap_is_valid(h.items[0..h.len()]));

    // The caller's array is untouched.
    expect(src[0] == 3);
    expect(src[1] == 1);
    expect(src[2] == 4);
    expect(src[3] == 1);
    expect(src[4] == 5);

    expect(h.pop_max().? == 5);
    expect(h.pop_max().? == 4);
    expect(h.pop_max().? == 3);
    expect(h.pop_max().? == 1);
    expect(h.pop_max().? == 1);
    expect(h.is_empty());
    h.deinit(a);

    // An empty input still yields a usable heap with one reserved slot.
    var e: [1]i64 = [1]i64{ 0 };
    var g: Heap = Heap.from_slice(a, e[0..0]);
    expect(g.len() == 0);
    expect(g.capacity() == 1);
    expect((g.peek_max() orelse 0 - 77) == 0 - 77);
    g.push(a, 6);
    expect(g.pop_max().? == 6);
    g.deinit(a);
}

test "heap: drain_desc empties the heap into a fresh descending slice" {
    var a: Allocator = c_allocator();
    var src: [6]i64 = [6]i64{ 3, 1, 4, 1, 5, 9 };
    var h: Heap = Heap.from_slice(a, src[0..6]);
    var got: []i64 = h.drain_desc(a);
    expect(got.len == 6);
    expect(got[0] == 9);
    expect(got[1] == 5);
    expect(got[2] == 4);
    expect(got[3] == 3);
    expect(got[4] == 1);
    expect(got[5] == 1);
    expect(h.is_empty());
    expect(h.len() == 0);
    expect(h.capacity() == 6);                  // the heap keeps its buffer
    free(a, got);

    // Draining an empty heap yields a zero-length, still-freeable slice.
    var none: []i64 = h.drain_desc(a);
    expect(none.len == 0);
    free(a, none);

    // And the drained heap is reusable.
    h.push(a, 7);
    h.push(a, 11);
    expect(h.pop_max().? == 11);
    h.deinit(a);
}

test "heap: negatives and the i64 extremes" {
    var a: Allocator = c_allocator();
    var mn: i64 = (0 - 9223372036854775807) - 1;        // i64 min
    var mx: i64 = 9223372036854775807;                  // i64 max
    var h: Heap = Heap.init(a);
    h.push(a, mn);
    h.push(a, mx);
    h.push(a, 0);
    h.push(a, 0 - 1);
    expect(h.len() == 4);
    expect(h.peek_max().? == mx);
    expect(h.pop_max().? == mx);
    expect(h.pop_max().? == 0);
    expect(h.pop_max().? == (0 - 1));
    expect(h.pop_max().? == mn);                        // min is a real value,
    expect(h.is_empty());                               // never a "no value"
    h.deinit(a);
}

test "heap: the invariant holds after every push and every pop" {
    var a: Allocator = c_allocator();
    var data: [24]i64 = [24]i64{ 5, 0 - 3, 17, 8, 8, 0, 42, 0 - 17, 3, 3, 91, 12, 0 - 1, 7, 7, 25, 6, 0 - 8, 33, 1, 2, 64, 0 - 64, 19 };
    var h: Heap = Heap.init(a);
    for (data[0..24]) |x| {
        h.push(a, x);
        expect(heap_is_valid(h.items[0..h.len()]));
    }
    expect(h.len() == 24);
    expect(h.peek_max().? == 91);                       // the largest value
    // Pops are non-increasing and the invariant survives each one.
    var prev: i64 = 9223372036854775807;
    var n: usize = 24;
    while (n > 0) : (n -= 1) {
        var v: i64 = h.pop_max().?;
        expect(v <= prev);
        expect(h.len() == n - 1);
        expect(heap_is_valid(h.items[0..h.len()]));
        prev = v;
    }
    expect(prev == (0 - 64));                           // the smallest value
    expect(h.is_empty());
    h.deinit(a);
}

test "heap_is_valid: hand-checked shapes" {
    var e: [1]i64 = [1]i64{ 7 };
    expect(heap_is_valid(e[0..0]));                     // empty
    expect(heap_is_valid(e[0..1]));                     // single

    var ok2: [2]i64 = [2]i64{ 2, 1 };
    expect(heap_is_valid(ok2[0..2]));
    var bad2: [2]i64 = [2]i64{ 1, 2 };
    expect(!heap_is_valid(bad2[0..2]));

    // [9,7,8,3,6,1]: 9>=7,8   7>=3,6   8>=1
    var ok6: [6]i64 = [6]i64{ 9, 7, 8, 3, 6, 1 };
    expect(heap_is_valid(ok6[0..6]));

    var bad_r: [3]i64 = [3]i64{ 5, 3, 9 };              // right child too big
    expect(!heap_is_valid(bad_r[0..3]));
    var bad_l: [3]i64 = [3]i64{ 5, 6, 4 };              // left child too big
    expect(!heap_is_valid(bad_l[0..3]));

    var same: [4]i64 = [4]i64{ 7, 7, 7, 7 };            // equals are allowed
    expect(heap_is_valid(same[0..4]));

    var desc: [7]i64 = [7]i64{ 10, 9, 8, 7, 6, 5, 4 };  // descending is a heap
    expect(heap_is_valid(desc[0..7]));

    // A violation deep in the tree: index 8's parent is index 3 (6 < 9).
    var deep: [9]i64 = [9]i64{ 9, 8, 7, 6, 5, 4, 3, 2, 9 };
    expect(!heap_is_valid(deep[0..9]));

    var neg: [5]i64 = [5]i64{ 0 - 1, 0 - 4, 0 - 2, 0 - 9, 0 - 5 };
    expect(heap_is_valid(neg[0..5]));                   // -1 >= -4,-2 …
}

test "heapify: hand-simulated bottom-up build" {
    // [1,2,3,4,5]: sift(1) swaps 2<->5 -> [1,5,3,4,2];
    //              sift(0) swaps 1<->5 -> [5,1,3,4,2], then 1<->4 -> [5,4,3,1,2].
    var d: [5]i64 = [5]i64{ 1, 2, 3, 4, 5 };
    heapify(d[0..5]);
    expect(d[0] == 5);
    expect(d[1] == 4);
    expect(d[2] == 3);
    expect(d[3] == 1);
    expect(d[4] == 2);
    expect(heap_is_valid(d[0..5]));

    // [4,10,3,5,1]: sift(1) no-op (10 >= 5);
    //               sift(0) swaps 4<->10 -> [10,4,3,5,1], then 4<->5.
    var c: [5]i64 = [5]i64{ 4, 10, 3, 5, 1 };
    heapify(c[0..5]);
    expect(c[0] == 10);
    expect(c[1] == 5);
    expect(c[2] == 3);
    expect(c[3] == 4);
    expect(c[4] == 1);
    expect(heap_is_valid(c[0..5]));

    // Already a heap: every sift breaks immediately, so nothing moves.
    var h6: [6]i64 = [6]i64{ 9, 7, 8, 3, 6, 1 };
    heapify(h6[0..6]);
    expect(h6[0] == 9);
    expect(h6[1] == 7);
    expect(h6[2] == 8);
    expect(h6[3] == 3);
    expect(h6[4] == 6);
    expect(h6[5] == 1);

    // Degenerate sizes are no-ops.
    var one: [1]i64 = [1]i64{ 42 };
    heapify(one[0..0]);
    heapify(one[0..1]);
    expect(one[0] == 42);

    // All-equal input is already a heap and stays put.
    var eq: [4]i64 = [4]i64{ 5, 5, 5, 5 };
    heapify(eq[0..4]);
    expect(heap_is_valid(eq[0..4]));
    expect(eq[0] == 5);
    expect(eq[3] == 5);
}

test "heap_sort: small inputs and degenerate sizes" {
    var one: [1]i64 = [1]i64{ 42 };
    heap_sort(one[0..0]);                       // empty: must not crash
    heap_sort(one[0..1]);                       // single
    expect(one[0] == 42);

    var two: [2]i64 = [2]i64{ 2, 1 };
    heap_sort(two[0..2]);
    expect(two[0] == 1);
    expect(two[1] == 2);

    var five: [5]i64 = [5]i64{ 5, 1, 4, 2, 8 };
    heap_sort(five[0..5]);
    expect(five[0] == 1);
    expect(five[1] == 2);
    expect(five[2] == 4);
    expect(five[3] == 5);
    expect(five[4] == 8);
    expect(is_sorted(i64, five[0..5]));
}

test "heap_sort: negatives, duplicates, already-sorted, reversed" {
    var mix: [6]i64 = [6]i64{ 0 - 3, 7, 0 - 3, 0, 7, 0 - 9 };
    heap_sort(mix[0..6]);
    expect(mix[0] == (0 - 9));
    expect(mix[1] == (0 - 3));
    expect(mix[2] == (0 - 3));
    expect(mix[3] == 0);
    expect(mix[4] == 7);
    expect(mix[5] == 7);
    expect(sum64(mix[0..6]) == (0 - 1));        // -9-3-3+0+7+7 = -1

    var asc: [10]i64 = [10]i64{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    heap_sort(asc[0..10]);
    expect(is_sorted(i64, asc[0..10]));
    expect(asc[0] == 1);
    expect(asc[9] == 10);

    var desc: [10]i64 = [10]i64{ 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 };
    heap_sort(desc[0..10]);
    expect(is_sorted(i64, desc[0..10]));
    expect(desc[0] == 1);
    expect(desc[9] == 10);
    expect(sum64(desc[0..10]) == 55);

    var eq: [6]i64 = [6]i64{ 4, 4, 4, 4, 4, 4 };
    heap_sort(eq[0..6]);
    expect(is_sorted(i64, eq[0..6]));
    expect(sum64(eq[0..6]) == 24);
}

test "heap_sort: 20 scrambled values against the hand-written answer" {
    var d: [20]i64 = [20]i64{ 17, 3, 0 - 8, 42, 5, 5, 0 - 1, 0, 99, 12, 7, 0 - 42, 31, 6, 6, 2, 0 - 5, 88, 1, 23 };
    var want: [20]i64 = [20]i64{ 0 - 42, 0 - 8, 0 - 5, 0 - 1, 0, 1, 2, 3, 5, 5, 6, 6, 7, 12, 17, 23, 31, 42, 88, 99 };
    heap_sort(d[0..20]);
    var i: usize = 0;
    while (i < 20) : (i += 1) {
        expect(d[i] == want[i]);
    }
    expect(is_sorted(i64, d[0..20]));
    expect(sum64(d[0..20]) == 291);             // hand-added total
    expect(min_in(d[0..20]) == (0 - 42));
    expect(max_in(d[0..20]) == 99);
}

test "heap_sort: agrees element-for-element with the std quicksort" {
    var a1: [16]i64 = [16]i64{ 8, 0 - 2, 8, 100, 0, 0 - 100, 3, 3, 55, 0 - 7, 21, 1, 0 - 1, 13, 34, 2 };
    var a2: [16]i64 = [16]i64{ 8, 0 - 2, 8, 100, 0, 0 - 100, 3, 3, 55, 0 - 7, 21, 1, 0 - 1, 13, 34, 2 };
    heap_sort(a1[0..16]);
    sort(i64, a2[0..16]);                       // an independent algorithm
    var i: usize = 0;
    while (i < 16) : (i += 1) {
        expect(a1[i] == a2[i]);
    }
    expect(is_sorted(i64, a1[0..16]));
    expect(a1[0] == (0 - 100));
    expect(a1[15] == 100);
}

test "heap_sort: only the given subslice is touched" {
    var d: [6]i64 = [6]i64{ 5, 4, 3, 2, 1, 99 };
    heap_sort(d[0..5]);
    expect(d[0] == 1);
    expect(d[1] == 2);
    expect(d[2] == 3);
    expect(d[3] == 4);
    expect(d[4] == 5);
    expect(d[5] == 99);                         // the tail is untouched

    // The same holds for a slice that does not start at 0.
    var e: [6]i64 = [6]i64{ 0 - 5, 9, 8, 7, 6, 0 - 4 };
    heap_sort(e[1..5]);
    expect(e[0] == (0 - 5));
    expect(e[1] == 6);
    expect(e[2] == 7);
    expect(e[3] == 8);
    expect(e[4] == 9);
    expect(e[5] == (0 - 4));
}

test "heap_sort: a heapified array sorts to the same answer" {
    var d: [9]i64 = [9]i64{ 4, 0 - 1, 12, 3, 12, 0, 7, 0 - 8, 5 };
    heapify(d[0..9]);
    expect(heap_is_valid(d[0..9]));
    expect(d[0] == 12);                         // heapify puts a max on top
    heap_sort(d[0..9]);                         // sorting an existing heap
    expect(is_sorted(i64, d[0..9]));
    expect(d[0] == (0 - 8));
    expect(d[1] == (0 - 1));
    expect(d[2] == 0);
    expect(d[3] == 3);
    expect(d[4] == 4);
    expect(d[5] == 5);
    expect(d[6] == 7);
    expect(d[7] == 12);
    expect(d[8] == 12);
}

test "heap_k_largest: clamping, ties and an untouched input" {
    var a: Allocator = c_allocator();
    var src: [8]i64 = [8]i64{ 3, 1, 4, 1, 5, 9, 2, 6 };

    var top3: []i64 = heap_k_largest(a, src[0..8], 3);
    expect(top3.len == 3);
    expect(top3[0] == 9);
    expect(top3[1] == 6);
    expect(top3[2] == 5);
    free(a, top3);

    // k == 0 -> an empty but freeable result.
    var none: []i64 = heap_k_largest(a, src[0..8], 0);
    expect(none.len == 0);
    free(a, none);

    // k beyond the length is clamped to the whole (descending) input.
    var all: []i64 = heap_k_largest(a, src[0..8], 100);
    expect(all.len == 8);
    expect(all[0] == 9);
    expect(all[1] == 6);
    expect(all[2] == 5);
    expect(all[3] == 4);
    expect(all[4] == 3);
    expect(all[5] == 2);
    expect(all[6] == 1);
    expect(all[7] == 1);
    free(a, all);

    // The caller's array is never modified.
    expect(src[0] == 3);
    expect(src[1] == 1);
    expect(src[2] == 4);
    expect(src[3] == 1);
    expect(src[4] == 5);
    expect(src[5] == 9);
    expect(src[6] == 2);
    expect(src[7] == 6);

    // Ties: k copies of the repeated maximum.
    var same: [3]i64 = [3]i64{ 5, 5, 5 };
    var two: []i64 = heap_k_largest(a, same[0..3], 2);
    expect(two.len == 2);
    expect(two[0] == 5);
    expect(two[1] == 5);
    free(a, two);

    // An empty input yields an empty result whatever k is.
    var empty: []i64 = heap_k_largest(a, same[0..0], 4);
    expect(empty.len == 0);
    free(a, empty);
}

test "heap: replace_max keeps the k smallest of a stream" {
    // The classic bounded top-k: a max-heap of size k holds the k SMALLEST
    // values seen so far — a new value smaller than the root replaces it.
    var a: Allocator = c_allocator();
    var stream: [10]i64 = [10]i64{ 9, 4, 7, 1, 8, 3, 6, 2, 5, 0 };
    var h: Heap = Heap.init_capacity(a, 4);
    h.push_slice(a, stream[0..4]);              // {9,4,7,1}, max 9
    expect(h.len() == 4);
    expect(h.peek_max().? == 9);

    var i: usize = 4;
    while (i < 10) : (i += 1) {
        var x: i64 = stream[i];
        if (x < h.peek_max().?) {
            expect(h.replace_max(x).? >= x);    // the evicted value was larger
        }
    }
    // 8 evicts 9, 3 evicts 8, 6 evicts 7, 2 evicts 4, 5 is dropped (5 > 3),
    // 0 evicts 3 -> the four smallest values remain.
    expect(h.len() == 4);
    expect(h.capacity() == 4);                  // bounded: never reallocated
    var got: []i64 = h.drain_desc(a);
    expect(got.len == 4);
    expect(got[0] == 3);
    expect(got[1] == 2);
    expect(got[2] == 1);
    expect(got[3] == 0);
    free(a, got);
    h.deinit(a);
}

test "heap_sort: 200 pseudo-random values match the std quicksort" {
    // Rng is deterministic, so this is a fixed input; the expectations are
    // "sorted ascending", "same multiset" and "same answer as an
    // independent sorting algorithm" — none of them read back from heapsort.
    var a: Allocator = c_allocator();
    var xs: []i64 = alloc(a, i64, 200);
    var ys: []i64 = alloc(a, i64, 200);
    var r: Rng = Rng.init(12345);
    var before: i64 = 0;
    var i: usize = 0;
    while (i < 200) : (i += 1) {
        var v: i64 = r.next_i64_in(0 - 1000, 1000);
        xs[i] = v;
        ys[i] = v;
        before += v;
    }
    heap_sort(xs);
    sort(i64, ys);                              // an independent algorithm
    expect(is_sorted(i64, xs));
    expect(sum64(xs) == before);                // multiset preserved
    var j: usize = 0;
    while (j < 200) : (j += 1) {
        expect(xs[j] == ys[j]);
    }
    expect(min_in(xs) == xs[0]);
    expect(max_in(xs) == xs[199]);
    free(a, xs);
    free(a, ys);
}

test "heap: draining a heap is heap_sort reversed" {
    var a: Allocator = c_allocator();
    var src: [12]i64 = [12]i64{ 14, 0 - 6, 33, 2, 2, 0 - 20, 71, 8, 0, 5, 0 - 1, 19 };
    var sorted: [12]i64 = [12]i64{ 14, 0 - 6, 33, 2, 2, 0 - 20, 71, 8, 0, 5, 0 - 1, 19 };
    heap_sort(sorted[0..12]);                   // ascending

    var h: Heap = Heap.from_slice(a, src[0..12]);
    var desc: []i64 = h.drain_desc(a);
    expect(desc.len == 12);
    var i: usize = 0;
    while (i < 12) : (i += 1) {
        expect(desc[i] == sorted[11 - i]);      // descending == reversed
    }
    expect(desc[0] == 71);
    expect(desc[11] == (0 - 20));
    free(a, desc);
    h.deinit(a);
}
