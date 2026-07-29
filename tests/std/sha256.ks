// tests/std/sha256.ks — std sha256 module: the streaming `Sha256` hasher,
// `sha256` / `sha256_into` / `sha256_hex`, and HMAC-SHA-256
// (`hmac_sha256`, `hmac_sha256_into`, `hmac_sha256_hex`, `hmac_sha256_verify`).
//
// Every pinned digest is a PUBLISHED value, transcribed by hand:
//   - "", "abc", the 448-bit "abcdbcde…nopq" and 896-bit "abcdefghbcdefghi…"
//     messages and the 1,000,000-'a' message are the FIPS 180-4 / NIST CSRC
//     byte-oriented SHA-256 examples;
//   - the "a" / "message digest" / alphabet / alphanumeric / 80-digit /
//     "quick brown fox" digests are the long-standing public SHA-256 test
//     corpus values;
//   - the HMAC vectors are RFC 4231 test cases 1-7 (keys and data quoted in
//     the RFC's own hex spelling where they are not printable ASCII).
// Nothing here was produced by running this implementation.

@import("std");

test "sha256 FIPS 180-4 sample messages" {
    var a: Allocator = c_allocator();

    // The empty message.
    var d0: []u8 = sha256_hex(a, "");
    expect(str_eq(d0, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"));
    free(a, d0);

    // One-block message sample: "abc" (24 bits).
    var d1: []u8 = sha256_hex(a, "abc");
    expect(str_eq(d1, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"));
    free(a, d1);

    // Two-block message sample: 448 bits — 56 bytes, so the length no longer
    // fits beside the padding and a second block is required.
    var d2: []u8 = sha256_hex(a, "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq");
    expect(str_eq(d2, "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"));
    free(a, d2);

    // 896 bits — 112 bytes, exactly two full blocks of message.
    var d3: []u8 = sha256_hex(a, "abcdefghbcdefghicdefghijdefghijkefghijklfghijklmghijklmnhijklmnoijklmnopjklmnopqklmnopqrlmnopqrsmnopqrstnopqrstu");
    expect(str_eq(d3, "cf5b16a778af8380036ce59e7b0492370b249b11e8f07a51afac45037afee9d1"));
    free(a, d3);
}

test "sha256 published corpus vectors" {
    var a: Allocator = c_allocator();

    var d1: []u8 = sha256_hex(a, "a");
    expect(str_eq(d1, "ca978112ca1bbdcafac231b39a23dc4da786eff8147c4e72b9807785afee48bb"));
    free(a, d1);

    var d2: []u8 = sha256_hex(a, "message digest");
    expect(str_eq(d2, "f7846f55cf23e14eebeab5b4e1550cad5b509e3348fbc4efa3a1413d393cb650"));
    free(a, d2);

    var d3: []u8 = sha256_hex(a, "abcdefghijklmnopqrstuvwxyz");
    expect(str_eq(d3, "71c480df93d6ae2f1efad1447c66c9525e316218cf51fc8d9ed832f2daf18b73"));
    free(a, d3);

    // 62 bytes: past 55, so this one-block message still needs a second
    // block for its padding.
    var d4: []u8 = sha256_hex(a, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
    expect(str_eq(d4, "db4bfcbd4da0cd85a60c3c37d3fbd8805c77f15fc6b1fdfe614ee0a7c8fdb4c0"));
    free(a, d4);

    // 80 bytes: one full block plus a 16-byte remainder.
    var d5: []u8 = sha256_hex(a, "12345678901234567890123456789012345678901234567890123456789012345678901234567890");
    expect(str_eq(d5, "f371bc4a311f2b009eef952dd83ca80e2b60026c8e935592d0f9c308453c813e"));
    free(a, d5);

    // 43 and 44 bytes — one byte apart, wholly different digests.
    var d6: []u8 = sha256_hex(a, "The quick brown fox jumps over the lazy dog");
    expect(str_eq(d6, "d7a8fbb307d7809469ca9abcb0082e4f8d5651e46d3cdb762d02d0bf37c9e592"));
    free(a, d6);

    var d7: []u8 = sha256_hex(a, "The quick brown fox jumps over the lazy dog.");
    expect(str_eq(d7, "ef537f25c895bfa782526529a9b63d97aa631564d5d789c2b765448c8635fb6c"));
    free(a, d7);
}

test "sha256 returns 32 raw big-endian bytes" {
    var a: Allocator = c_allocator();
    var d: []u8 = sha256(a, "abc");
    expect(d.len == 32);
    expect(d.len == SHA256_DIGEST_LEN);
    // ba 78 16 bf … f2 00 15 ad
    expect(d[0] == 186);
    expect(d[1] == 120);
    expect(d[2] == 22);
    expect(d[3] == 191);
    expect(d[28] == 242);
    expect(d[29] == 0);
    expect(d[30] == 21);
    expect(d[31] == 173);
    // the raw digest and its hex spelling agree
    var want: []u8 = hex_decode(a, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    expect(str_eq(d, want));
    free(a, want);
    free(a, d);
}

test "sha256 module constants" {
    expect(SHA256_DIGEST_LEN == 32);
    expect(SHA256_BLOCK_LEN == 64);
    expect(SHA256_HEX_LEN == 64);
    var a: Allocator = c_allocator();
    var h: []u8 = sha256_hex(a, "abc");
    expect(h.len == SHA256_HEX_LEN);
    free(a, h);
}

test "sha256_into writes into a caller slice" {
    var a: Allocator = c_allocator();
    var out: []u8 = alloc(a, u8, 40);
    fill(u8, out, 255);
    sha256_into("abc", out);
    var want: []u8 = hex_decode(a, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    expect(str_eq(out[0..32], want));
    // the tail past the digest is untouched
    expect(out[32] == 255);
    expect(out[39] == 255);
    free(a, want);
    free(a, out);

    // a short slice receives the leading bytes of the digest (truncation)
    var small: []u8 = alloc(a, u8, 4);
    sha256_into("abc", small);
    expect(small[0] == 186);
    expect(small[1] == 120);
    expect(small[2] == 22);
    expect(small[3] == 191);
    free(a, small);
}

test "Sha256 streaming equals one-shot" {
    var a: Allocator = c_allocator();

    // split at an arbitrary point, with empty updates mixed in
    var h1: Sha256 = Sha256.init();
    h1.update("ab");
    h1.update("");
    h1.update("c");
    var d1: []u8 = alloc(a, u8, 32);
    h1.finish(d1);
    var w1: []u8 = hex_decode(a, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    expect(str_eq(d1, w1));
    free(a, w1);
    free(a, d1);

    // no bytes fed at all -> the empty digest
    var h0: Sha256 = Sha256.init();
    var d0: []u8 = alloc(a, u8, 32);
    h0.finish(d0);
    var w0: []u8 = hex_decode(a, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    expect(str_eq(d0, w0));
    expect(h0.byte_len() == 0);
    free(a, w0);
    free(a, d0);

    // byte-at-a-time over a message that crosses two block boundaries
    var msg: []u8 = "abcdefghbcdefghicdefghijdefghijkefghijklfghijklmghijklmnhijklmnoijklmnopjklmnopqklmnopqrlmnopqrsmnopqrstnopqrstu";
    var h2: Sha256 = Sha256.init();
    var i: usize = 0;
    while (i < msg.len) : (i += 1) {
        h2.update(msg[i .. i + 1]);
    }
    expect(h2.byte_len() == 112);
    var d2: []u8 = alloc(a, u8, 32);
    h2.finish(d2);
    var w2: []u8 = hex_decode(a, "cf5b16a778af8380036ce59e7b0492370b249b11e8f07a51afac45037afee9d1");
    expect(str_eq(d2, w2));
    free(a, w2);
    free(a, d2);
}

test "Sha256 chunking is invariant around the block boundary" {
    // Property (no pinned digests): for messages of every length from 50 to
    // 70 bytes — spanning the 55/56 padding boundary and the 64-byte block
    // boundary — hashing in two pieces at every split point equals the
    // one-shot digest.
    var a: Allocator = c_allocator();
    var src: []u8 = alloc(a, u8, 70);
    var k: usize = 0;
    while (k < src.len) : (k += 1) {
        src[k] = @as(u8, 48 + k % 10);
    }
    var one: []u8 = alloc(a, u8, 32);
    var two: []u8 = alloc(a, u8, 32);
    var n: usize = 50;
    while (n <= 70) : (n += 1) {
        var msg: []u8 = src[0..n];
        sha256_into(msg, one);
        var cut: usize = 0;
        while (cut <= n) : (cut += 1) {
            var h: Sha256 = Sha256.init();
            h.update(msg[0..cut]);
            h.update(msg[cut..n]);
            h.finish(two);
            expect(str_eq(one, two));
        }
    }
    free(a, two);
    free(a, one);
    free(a, src);
}

test "Sha256 finish is non-destructive and the hasher is a value" {
    var a: Allocator = c_allocator();
    var d: []u8 = alloc(a, u8, 32);
    var e: []u8 = alloc(a, u8, 32);

    var h: Sha256 = Sha256.init();
    h.update("ab");
    // a copy snapshots the state: extending the copy leaves `h` alone
    var branch: Sha256 = h;
    branch.update("c");
    branch.finish(d);
    var abc: []u8 = hex_decode(a, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    expect(str_eq(d, abc));

    // finishing twice gives the same digest, and `h` is still at "ab"
    h.finish(d);
    h.finish(e);
    expect(str_eq(d, e));
    expect(h.byte_len() == 2);
    // continuing after a finish covers everything fed so far
    h.update("c");
    h.finish(e);
    expect(str_eq(e, abc));
    expect(h.byte_len() == 3);

    // reset returns the hasher to the empty message
    h.reset();
    expect(h.byte_len() == 0);
    h.finish(e);
    var empty: []u8 = hex_decode(a, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    expect(str_eq(e, empty));

    free(a, empty);
    free(a, abc);
    free(a, e);
    free(a, d);
}

test "sha256 of one million 'a' bytes" {
    // FIPS 180-4 / NIST byte-oriented example: 1,000,000 repetitions of 'a'.
    // 1000000 is an exact multiple of 64, so the padding forms a whole extra
    // block from an empty buffer.
    var a: Allocator = c_allocator();
    var msg: []u8 = alloc(a, u8, 1000000);
    fill(u8, msg, 97);
    var d: []u8 = sha256_hex(a, msg);
    expect(str_eq(d, "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0"));
    free(a, d);
    free(a, msg);
}

test "sha256 is order- and bit-sensitive" {
    var a: Allocator = c_allocator();
    var x: []u8 = sha256_hex(a, "abc");
    var y: []u8 = sha256_hex(a, "acb");
    var z: []u8 = sha256_hex(a, "abd");
    expect(!str_eq(x, y));
    expect(!str_eq(x, z));
    expect(!str_eq(y, z));
    free(a, z);
    free(a, y);
    free(a, x);
}

test "hmac_sha256 RFC 4231 test case 1" {
    // Key = 0x0b x20, Data = "Hi There"
    var a: Allocator = c_allocator();
    var key: []u8 = alloc(a, u8, 20);
    fill(u8, key, 11);
    var mac: []u8 = hmac_sha256_hex(a, key, "Hi There");
    expect(str_eq(mac, "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7"));
    free(a, mac);
    free(a, key);
}

test "hmac_sha256 RFC 4231 test case 2" {
    // Key = "Jefe", Data = "what do ya want for nothing?"
    var a: Allocator = c_allocator();
    var mac: []u8 = hmac_sha256_hex(a, "Jefe", "what do ya want for nothing?");
    expect(str_eq(mac, "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843"));
    free(a, mac);
}

test "hmac_sha256 RFC 4231 test cases 3 and 4" {
    var a: Allocator = c_allocator();

    // Case 3: Key = 0xaa x20, Data = 0xdd x50
    var k3: []u8 = alloc(a, u8, 20);
    fill(u8, k3, 170);
    var d3: []u8 = alloc(a, u8, 50);
    fill(u8, d3, 221);
    var m3: []u8 = hmac_sha256_hex(a, k3, d3);
    expect(str_eq(m3, "773ea91e36800e46854db8ebd09181a72959098b3ef8c122d9635514ced565fe"));
    free(a, m3);
    free(a, d3);
    free(a, k3);

    // Case 4: Key = 0x0102…19 (25 bytes), Data = 0xcd x50
    var k4: []u8 = hex_decode(a, "0102030405060708090a0b0c0d0e0f10111213141516171819");
    expect(k4.len == 25);
    var d4: []u8 = alloc(a, u8, 50);
    fill(u8, d4, 205);
    var m4: []u8 = hmac_sha256_hex(a, k4, d4);
    expect(str_eq(m4, "82558a389a443c0ea4cc819899f2083a85f0faa3e578f8077a2e3ff46729665b"));
    free(a, m4);
    free(a, d4);
    free(a, k4);
}

test "hmac_sha256 RFC 4231 test case 5 (truncated to 128 bits)" {
    // Key = 0x0c x20, Data = "Test With Truncation"
    var a: Allocator = c_allocator();
    var key: []u8 = alloc(a, u8, 20);
    fill(u8, key, 12);
    var tag: []u8 = alloc(a, u8, 16);
    hmac_sha256_into(key, "Test With Truncation", tag);
    var hex: []u8 = hex_encode(a, tag);
    expect(str_eq(hex, "a3b6167473100ee06e0c796c2955552b"));
    // the truncated tag verifies too
    expect(hmac_sha256_verify(key, "Test With Truncation", tag));
    free(a, hex);
    free(a, tag);
    free(a, key);
}

test "hmac_sha256 RFC 4231 test cases 6 and 7 (key longer than a block)" {
    var a: Allocator = c_allocator();
    var key: []u8 = alloc(a, u8, 131);
    fill(u8, key, 170);

    var m6: []u8 = hmac_sha256_hex(a, key, "Test Using Larger Than Block-Size Key - Hash Key First");
    expect(str_eq(m6, "60e431591ee0b67f0d8a26aacbf5b77f8e0bc6213728c5140546040f0ee37f54"));
    free(a, m6);

    var m7: []u8 = hmac_sha256_hex(a, key, "This is a test using a larger than block-size key and a larger than block-size data. The key needs to be hashed before being used by the HMAC algorithm.");
    expect(str_eq(m7, "9b09ffa71b942fcb27635fbcd5b0e944bfdc63644f0713938a7f51535c3a35e2"));
    free(a, m7);

    // An over-long key is replaced by its own digest: hashing the key first
    // and passing the 32-byte result gives the same MAC.
    var kd: []u8 = sha256(a, key);
    var m8: []u8 = hmac_sha256_hex(a, kd, "Test Using Larger Than Block-Size Key - Hash Key First");
    expect(str_eq(m8, "60e431591ee0b67f0d8a26aacbf5b77f8e0bc6213728c5140546040f0ee37f54"));
    free(a, m8);
    free(a, kd);
    free(a, key);
}

test "hmac_sha256 raw bytes, key padding, and independence from sha256" {
    var a: Allocator = c_allocator();

    var mac: []u8 = hmac_sha256(a, "Jefe", "what do ya want for nothing?");
    expect(mac.len == 32);
    var want: []u8 = hex_decode(a, "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843");
    expect(str_eq(mac, want));
    free(a, want);
    free(a, mac);

    // A short key is zero-padded to a block, so "Jefe" and "Jefe" + zeros are
    // the same key (documented RFC 2104 behaviour).
    var padded: []u8 = alloc(a, u8, 64);
    fill(u8, padded, 0);
    padded[0] = 74;     // 'J'
    padded[1] = 101;    // 'e'
    padded[2] = 102;    // 'f'
    padded[3] = 101;    // 'e'
    var m2: []u8 = hmac_sha256_hex(a, padded, "what do ya want for nothing?");
    expect(str_eq(m2, "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843"));
    free(a, m2);
    free(a, padded);

    // A MAC is not the plain digest of key || message.
    var plain: []u8 = sha256_hex(a, "Jefewhat do ya want for nothing?");
    expect(!str_eq(plain, "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843"));
    free(a, plain);

    // Empty key and empty message are accepted (RFC 2104 imposes no minimum).
    var m3: []u8 = hmac_sha256(a, "", "");
    expect(m3.len == 32);
    free(a, m3);
}

test "hmac_sha256_verify accepts the real tag and rejects everything else" {
    var a: Allocator = c_allocator();
    var key: []u8 = alloc(a, u8, 20);
    fill(u8, key, 11);

    var tag: []u8 = hmac_sha256(a, key, "Hi There");
    expect(hmac_sha256_verify(key, "Hi There", tag));

    // every single-byte corruption of the tag is rejected
    var i: usize = 0;
    while (i < tag.len) : (i += 1) {
        var saved: u8 = tag[i];
        tag[i] = saved ^ 1;
        expect(!hmac_sha256_verify(key, "Hi There", tag));
        tag[i] = saved;
    }
    expect(hmac_sha256_verify(key, "Hi There", tag));

    // wrong message, wrong key
    expect(!hmac_sha256_verify(key, "Hi there", tag));
    expect(!hmac_sha256_verify("", "Hi There", tag));

    // a prefix of the tag verifies as a truncated MAC; an empty or over-long
    // tag never does
    expect(hmac_sha256_verify(key, "Hi There", tag[0..16]));
    expect(hmac_sha256_verify(key, "Hi There", tag[0..1]));
    expect(!hmac_sha256_verify(key, "Hi There", tag[0..0]));
    var long: []u8 = alloc(a, u8, 33);
    fill(u8, long, 0);
    copy_into(u8, long, tag);
    expect(!hmac_sha256_verify(key, "Hi There", long));
    free(a, long);

    free(a, tag);
    free(a, key);
}
