// [Alien pure view (rust) | 258 fns, 0 structs | 42 effectful]
// effects: sys-exec=10, spawn=1
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub type XalStrList = Vec<String>;

pub type XalIntList = Vec<i64>;

pub type XalVecList = Vec<Vec<Val>>;

pub type XalIntMap = HashMap<String, i64>;

pub type XalStrSet = HashMap<String, bool>;

pub type XalVecMap = HashMap<String, Vec<Val>>;

pub type XalIdxIntMap = HashMap<i64, i64>;

pub type XalIdxSet = HashMap<i64, bool>;

pub type XalIdxStrMap = HashMap<i64, String>;

pub type XalIdxVecMap = HashMap<i64, Vec<Val>>;

pub type XalUniqStrSet = HashMap<String, bool>;

pub type XalUniqIntMap = HashMap<String, i64>;

pub type XalUniqVecMap = HashMap<String, Vec<Val>>;

pub type XalUniqAnyMap = HashMap<String, Val>;

pub type XalOwnerMaskMap = HashMap<String, (i64, i64)>;

pub type XalUniqOwnerMaskMap = HashMap<String, (i64, i64)>;

pub type XalStrPair = (String, String);

pub type XalStrIntPair = (String, i64);

pub type XalIntStrPair = (i64, String);

pub type XalIntPair = (i64, i64);

pub type XalIdxObjPair = (i64, Vec<Val>);

pub type XalStrAnyPair = (String, Val);

pub type XalStrV256 = Vec<Vec<String>>;

/// Evaluate a `(values v err)` producer and keep only its err slot (nil on success), flattening check pyramids.
// macro
pub fn xal_err_of(form: Val) -> Val {
    vec![sym("bind"), vec![sym("_v#"), sym("e#")], form, sym("e#")]
}

/// Self-test binder: bind each `(var arg)` to the first value of `(producer arg)` in order, returning err-msg as soon
/// as a producer reports an error in its second value; body runs only after every producer succeeded.
// macro
pub fn xal_st_let_ok(producer: Val, err_msg: Val, bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        vec![sym("progn"), unquote_splicing(body)]
    } else {
        vec![sym("bind"), vec![head(head(bnds)), sym("e#")], vec![producer, head(tail(head(bnds)))], vec![sym("if"), sym("e#"), err_msg, vec![sym("xal-st-let-ok"), producer, err_msg, tail(bnds), unquote_splicing(body)]]]
    }
}

/// Bind the next whitespace-separated token bounds of the line slice [p0, end) to each `(start end)` pair in order,
/// evaluating fail when a token is missing or an extra token follows; s and end must be plain variables.
// macro
pub fn xal_with_toks(s: Val, p0: Val, end: Val, bnds: Val, fail: Val, body: Val) -> Val {
    if bnds.is_none() {
        vec![sym("if"), vec![sym("fx<"), vec![sym("xal-skip-ws-l"), s, p0, end], end], fail, vec![sym("progn"), unquote_splicing(body)]]
    } else {
        vec![sym("bind"), vec![head(head(bnds)), head(tail(head(bnds)))], vec![sym("xal-next-tok"), s, p0, end], vec![sym("if"), vec![sym("fx<"), head(head(bnds)), 0], fail, vec![sym("xal-with-toks"), s, head(tail(head(bnds))), end, tail(bnds), fail, unquote_splicing(body)]]]
    }
}

/// Flat multi-value binder: `(xal-binds (((v ...) expr) ...) body...)` nests one `bind` per clause, in order.
// macro
pub fn xal_binds(bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        vec![sym("progn"), unquote_splicing(body)]
    } else {
        vec![sym("bind"), head(head(bnds)), head(tail(head(bnds))), vec![sym("xal-binds"), tail(bnds), unquote_splicing(body)]]
    }
}

/// Flat sequential binder for error-propagating pipelines. Each clause is `(var expr)` (sequential let, typed
/// `((var T) expr)` allowed), `(bind (v ...) expr)` (multi-value), `(bind-ok (v ... err) expr)` (multi-value whose
/// last value aborts the chain when non-nil), `(fail-if expr)` (abort with expr's value when non-nil) or
/// `(fail-when test err)` (abort with err when test holds); an abort evaluates `(,@on-err err)`.
// macro
pub fn xal_let_chain(on_err: Val, bnds: Val, body: Val) -> Val {
    if bnds.is_none() {
        vec![sym("progn"), unquote_splicing(body)]
    } else {
        let b = head(bnds);
        let rest = tail(bnds);
        if al_eq(head(b), sym("bind-ok")) {
            let ev = head(reverse(nth(1, b)));
            vec![sym("bind"), nth(1, b), nth(2, b), vec![sym("if"), ev, vec![unquote_splicing(on_err), ev], vec![sym("xal-let-chain"), on_err, rest, unquote_splicing(body)]]]
        } else if al_eq(head(b), sym("bind")) {
            vec![sym("bind"), nth(1, b), nth(2, b), vec![sym("xal-let-chain"), on_err, rest, unquote_splicing(body)]]
        } else if al_eq(head(b), sym("fail-if")) {
            vec![sym("let"), vec![vec![sym("e#"), nth(1, b)]], vec![sym("if"), sym("e#"), vec![unquote_splicing(on_err), sym("e#")], vec![sym("xal-let-chain"), on_err, rest, unquote_splicing(body)]]]
        } else if al_eq(head(b), sym("fail-when")) {
            vec![sym("if"), nth(1, b), vec![unquote_splicing(on_err), nth(2, b)], vec![sym("xal-let-chain"), on_err, rest, unquote_splicing(body)]]
        } else {
            vec![sym("let"), vec![b], vec![sym("xal-let-chain"), on_err, rest, unquote_splicing(body)]]
        }
    }
}

/// Return the smaller of two fixnum integers.
pub fn xal_min2(a: i64, b: i64) -> i64 {
    if (a < b) {
        a
    } else {
        b
    }
}

/// Tail-recursive accumulator helper counting elements in a list.
pub fn xal_list_len_acc<A>(xs: Vec<A>, acc: i64) -> i64 {
    if xs.is_none() {
        acc
    } else {
        xal_list_len_acc(tail(xs), al_wrap((acc + 1)))
    }
}

/// Compute list length in O(1) stack space.
pub fn xal_list_len<A>(xs: Vec<A>) -> i64 {
    xal_list_len_acc(xs, 0)
}

/// Reverse-append a list onto an accumulator in O(n) tail-recursive steps.
pub fn xal_rev_append<A>(xs: Vec<A>, acc: Vec<A>) -> Vec<A> {
    if xs.is_none() {
        acc
    } else {
        xal_rev_append(tail(xs), cons(head(xs), acc))
    }
}

/// Compute the byte padding needed to round offset n up to a multiple of align.
pub fn xal_align_pad(n: i64, align: i64) -> i64 {
    let rem = al_mod(n, align);
    if (rem == 0) {
        0
    } else {
        al_wrap((align - rem))
    }
}

/// Round a byte offset or size up to the next 4 KiB ELF page boundary.
pub fn xal_page_align_4096(n: i64) -> i64 {
    (al_wrap((n + 4095)) & -4096)
}

/// Slice bytes [p0, p1) from a binary string, returning empty string when p0 >= p1.
pub fn xal_slice_opt(s: String, p0: i64, p1: i64) -> String {
    if (p0 >= p1) {
        ""
    } else {
        (&s[p0..p1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Repeat a byte chunk cnt times via exponentiation-by-squaring for fast padding generation.
pub fn xal_repeat_chunk(chunk: String, cnt: i64, acc: XalStrList) -> String {
    if (cnt <= 0) {
        bytes_concat(acc)
    } else {
        let nacc = (if ((cnt & 1) == 1) { cons(chunk, acc) } else { acc });
        let nh = (cnt >> 1);
        if (nh <= 0) {
            bytes_concat(nacc)
        } else {
            xal_repeat_chunk(concat(chunk, chunk), nh, nacc)
        }
    }
}

/// Allocate a zero-filled binary string of n bytes using 8-byte word chunks plus tail bytes.
pub fn xal_zeros(n: i64) -> String {
    if (n <= 0) {
        ""
    } else {
        let q = (n >> 3);
        let r = (n & 7);
        let qstr = (if (q > 0) { xal_repeat_chunk(bytes_u64(0), q, None) } else { "" });
        let rstr = (if (r > 0) { xal_repeat_chunk(bytes_byte(0), r, None) } else { "" });
        if (q == 0) {
            rstr
        } else if (r == 0) {
            qstr
        } else {
            concat(qstr, rstr)
        }
    }
}

/// Generate n bytes of x86-64 single-byte NOP (0x90) instructions for .text alignment padding.
pub fn xal_nops(n: i64) -> String {
    if (n <= 0) {
        ""
    } else {
        xal_repeat_chunk(bytes_byte(144), n, None)
    }
}

/// Generate n bytes of 4-byte AArch64 NOP (0xD503201F) instructions for .text alignment padding.
pub fn xal_a64_nops(n: i64) -> String {
    if (n <= 0) {
        ""
    } else if (!((n & 3) == 0)) {
        panic!("{}", "AArch64 NOP padding must be a multiple of 4");
    } else {
        xal_repeat_chunk(bytes_u32(3573751839), (n >> 2), None)
    }
}

/// Tail-recursively convert a list of byte values into a binary string.
pub fn xal_bytes_of_loop(bs: XalIntList, acc: XalStrList) -> String {
    if bs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xal_bytes_of_loop(tail(bs), cons(bytes_byte(head(bs)), acc))
    }
}

/// Pack a list of unsigned byte integers into a binary string.
pub fn xal_bytes_of(bs: XalIntList) -> String {
    xal_bytes_of_loop(bs, None)
}

/// Sign-extend a 32-bit unsigned integer into a signed fixnum.
pub fn xal_u32_to_i32(u: i64) -> i64 {
    if (u >= 2147483648) {
        al_wrap((u - 4294967296))
    } else {
        u
    }
}

/// Bounds-check a binary slice [pos, pos+rlen) against buffer length and the 256 MiB section cap.
pub fn xal_check_range(buf: String, pos: i64, rlen: i64, what: String) -> Val {
    let n = buf.len();
    if ((pos < 0) || (pos > n) || (rlen < 0) || (rlen > 268435456) || (rlen > al_wrap((n - pos)))) {
        panic!("{}", concat("Truncated or malformed binary ", what));
    } else {
        None
    }
}

/// Validate that a decoded XAO7 section length is non-negative and within the 256 MiB cap.
pub fn xal_check_sec_len(v: i64, what: String) -> i64 {
    if ((v < 0) || (v > 268435456)) {
        panic!("{}", concat("Invalid or oversized section length: ", what));
    } else {
        v
    }
}

/// Bounds-check and read a little-endian u32 from a binary buffer at pos.
pub fn xal_read_u32_at(buf: String, pos: i64) -> i64 {
    xal_check_range(buf, pos, 4, "u32");
    bytes_u32_at(buf, pos)
}

/// Bounds-check and read a little-endian u64 from a binary buffer at pos (returns BigInt for values >= 2^60).
pub fn xal_read_u64_at(buf: String, pos: i64) -> Val {
    xal_check_range(buf, pos, 8, "u64");
    bytes_u64_at(buf, pos)
}

/// Bounds-check and extract a binary slice of length rlen starting at pos.
pub fn xal_read_slice_at(buf: String, pos: i64, rlen: i64, what: String) -> String {
    xal_check_range(buf, pos, rlen, what);
    xal_slice_opt(buf, pos, al_wrap((pos + rlen)))
}

/// Decode a length-prefixed string and its next offset, checking both fields against one buffer length.
// local
fn xal_read_str_at(buf: String, pos: i64) -> Val {
    let n = buf.len();
    if ((pos < 0) || (pos > al_wrap((n - 4)))) {
        panic!("{}", "Truncated or malformed binary u32");
    } else {
        let slen = bytes_u32_at(buf, pos);
        let s0 = al_wrap((pos + 4));
        if ((slen > 268435456) || (slen > al_wrap((n - s0)))) {
            panic!("{}", "Truncated or malformed binary string");
        } else {
            let s1 = al_wrap((s0 + slen));
            (if (slen == 0) {
                ""
            } else {
                (&buf[s0..s1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }, s1)
        }
    }
}

/// 2-level 256-way vector (O(1) lookup, <= 2KB stack for any size!)
/// Split up to remaining elements off the front of a list for 256-way vector chunking.
pub fn xal_split_prefix<A>(xs: Vec<A>, remaining: i64, acc: Vec<A>) -> Val {
    if (xs.is_none() || (remaining <= 0)) {
        (reverse(acc), xs)
    } else {
        xal_split_prefix(tail(xs), al_wrap((remaining - 1)), cons(head(xs), acc))
    }
}

/// Partition a flat list into 256-element vector blocks to build a bounded-stack 2-level vector.
pub fn xal_v256_chunks<A>(xs: Vec<A>, acc: Vec<Vec<A>>) -> Vec<Vec<A>> {
    if xs.is_none() {
        apply(vec, reverse(acc))
    } else {
        let (blk, rem) = xal_split_prefix(xs, 256, None);
        xal_v256_chunks(rem, cons(apply(vec, blk), acc))
    }
}

/// Convert a list into a 2-level 256-way vector for O(1) indexed relocation lookup.
pub fn xal_list_to_v256<A>(xs: Vec<A>) -> Vec<Vec<A>> {
    if xs.is_none() {
        vec![]
    } else {
        xal_v256_chunks(xs, None)
    }
}

/// Bounds-checked O(1) lookup into a 2-level 256-way vector by flat index.
pub fn xal_v256_ref<A>(v: Vec<Vec<A>>, idx: i64) -> A {
    let hi = (idx >> 8);
    let lo = (idx & 255);
    if ((idx < 0) || (hi >= v.len())) {
        panic!("{}", "Relocation symbol index out of bounds");
    } else {
        let blk = al_at(v, hi);
        if (lo >= blk.len()) {
            panic!("{}", "Relocation symbol index out of bounds");
        } else {
            al_at(blk, lo)
        }
    }
}

/// String comparison & 100% tail-recursive natural bottom-up merge sort
/// Compare bytes from the first nonmatching word or the remaining short suffix.
pub fn xal_str_cmp_byte_loop(a: String, b: String, i: i64, lim: i64) -> i64 {
    if (i >= lim) {
        0
    } else {
        let ca = al_at(a, i);
        let cb = al_at(b, i);
        if (ca == cb) {
            xal_str_cmp_byte_loop(a, b, al_wrap((i + 1)), lim)
        } else if (ca < cb) {
            -1
        } else {
            1
        }
    }
}

/// Skip equal four-byte chunks of shared prefixes without changing byte order on a mismatch.
pub fn xal_str_cmp_loop(a: String, b: String, i: i64, lim: i64) -> i64 {
    if ((al_wrap((i + 4)) <= lim) && (bytes_u32_at(a, i) == bytes_u32_at(b, i))) {
        xal_str_cmp_loop(a, b, al_wrap((i + 4)), lim)
    } else {
        xal_str_cmp_byte_loop(a, b, i, lim)
    }
}

/// Return true if string a is lexicographically less than string b.
pub fn xal_str_lt_(a: String, b: String) -> bool {
    let la = a.len();
    let lb = b.len();
    let lim = (if (la < lb) { la } else { lb });
    let c = xal_str_cmp_loop(a, b, 0, lim);
    if (c == 0) {
        (la < lb)
    } else {
        (c < 0)
    }
}

/// Merge two sorted lists of (string . value) pairs in ascending car order.
pub fn xal_merge_str_car<V>(a: Vec<(String, V)>, b: Vec<(String, V)>, acc: Vec<(String, V)>) -> Vec<(String, V)> {
    if a.is_none() {
        xal_rev_append(acc, b)
    } else if b.is_none() {
        xal_rev_append(acc, a)
    } else if al_truthy(&(xal_str_lt_(caar(b), caar(a)))) {
        xal_merge_str_car(a, tail(b), cons(head(b), acc))
    } else {
        xal_merge_str_car(tail(a), b, cons(head(a), acc))
    }
}

/// Pairwise-merge adjacent sorted runs of (string . value) pairs.
pub fn xal_merge_str_pass<V>(runs: Vec<Vec<(String, V)>>, acc: Vec<Vec<(String, V)>>) -> Vec<Vec<(String, V)>> {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xal_merge_str_pass(tail(tail(runs)), cons(xal_merge_str_car(head(runs), head(tail(runs)), None), acc))
    }
}

/// Extract ascending natural runs from a list of (string . value) pairs for bottom-up merge sort.
pub fn xal_runs_str_car<V>(xs: Vec<(String, V)>, cur_rev: Vec<(String, V)>, runs: Vec<Vec<(String, V)>>) -> Vec<Vec<(String, V)>> {
    if xs.is_none() {
        reverse((if cur_rev.is_none() { runs } else { cons(reverse(cur_rev), runs) }))
    } else {
        let x = head(xs);
        if (cur_rev.is_none() || (!(al_truthy(&(xal_str_lt_(head(x), caar(cur_rev))))))) {
            xal_runs_str_car(tail(xs), cons(x, cur_rev), runs)
        } else {
            xal_runs_str_car(tail(xs), vec![x], cons(reverse(cur_rev), runs))
        }
    }
}

/// Repeatedly merge sorted (string . value) runs until a single sorted list remains.
pub fn xal_msort_str_runs<V>(runs: Vec<Vec<(String, V)>>) -> Vec<(String, V)> {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xal_msort_str_runs(xal_merge_str_pass(runs, None))
    }
}

/// Tail-recursively sort an association list by ascending string key for deterministic output.
pub fn xal_sort_by_car_str<V>(xs: Vec<(String, V)>) -> Vec<(String, V)> {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xal_msort_str_runs(xal_runs_str_car(xs, None, None))
    }
}

/// Merge two sorted lists of strings in ascending lexicographical order.
pub fn xal_merge_str_list(a: XalStrList, b: XalStrList, acc: XalStrList) -> XalStrList {
    if a.is_none() {
        xal_rev_append(acc, b)
    } else if b.is_none() {
        xal_rev_append(acc, a)
    } else if al_truthy(&(xal_str_lt_(head(b), head(a)))) {
        xal_merge_str_list(a, tail(b), cons(head(b), acc))
    } else {
        xal_merge_str_list(tail(a), b, cons(head(a), acc))
    }
}

/// Pairwise-merge adjacent sorted runs of strings.
pub fn xal_merge_str_list_pass(runs: Vec<XalStrList>, acc: Vec<XalStrList>) -> Vec<XalStrList> {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xal_merge_str_list_pass(tail(tail(runs)), cons(xal_merge_str_list(head(runs), head(tail(runs)), None), acc))
    }
}

/// Extract ascending natural runs from a string list for bottom-up merge sort.
pub fn xal_runs_str_list(xs: XalStrList, cur_rev: XalStrList, runs: Vec<XalStrList>) -> Vec<XalStrList> {
    if xs.is_none() {
        reverse((if cur_rev.is_none() { runs } else { cons(reverse(cur_rev), runs) }))
    } else {
        let x = head(xs);
        if (cur_rev.is_none() || (!(al_truthy(&(xal_str_lt_(x, head(cur_rev))))))) {
            xal_runs_str_list(tail(xs), cons(x, cur_rev), runs)
        } else {
            xal_runs_str_list(tail(xs), vec![x], cons(reverse(cur_rev), runs))
        }
    }
}

/// Repeatedly merge sorted string runs until one sorted list remains.
pub fn xal_msort_str_list_runs(runs: Vec<XalStrList>) -> XalStrList {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xal_msort_str_list_runs(xal_merge_str_list_pass(runs, None))
    }
}

/// Tail-recursively sort a list of strings lexicographically for canonical cache/table hashing.
pub fn xal_sort_str_list(xs: XalStrList) -> XalStrList {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xal_msort_str_list_runs(xal_runs_str_list(xs, None, None))
    }
}

/// Merge two sorted lists of (fixnum . value) pairs in ascending car order.
pub fn xal_merge_fx_car<V>(a: Vec<(i64, V)>, b: Vec<(i64, V)>, acc: Vec<(i64, V)>) -> Vec<(i64, V)> {
    if a.is_none() {
        xal_rev_append(acc, b)
    } else if b.is_none() {
        xal_rev_append(acc, a)
    } else if (caar(b) < caar(a)) {
        xal_merge_fx_car(a, tail(b), cons(head(b), acc))
    } else {
        xal_merge_fx_car(tail(a), b, cons(head(a), acc))
    }
}

/// Pairwise-merge adjacent sorted runs of (fixnum . value) pairs.
pub fn xal_merge_fx_pass<V>(runs: Vec<Vec<(i64, V)>>, acc: Vec<Vec<(i64, V)>>) -> Vec<Vec<(i64, V)>> {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xal_merge_fx_pass(tail(tail(runs)), cons(xal_merge_fx_car(head(runs), head(tail(runs)), None), acc))
    }
}

/// Extract ascending natural runs from a list of (fixnum . value) pairs.
pub fn xal_runs_fx_car<V>(xs: Vec<(i64, V)>, cur_rev: Vec<(i64, V)>, runs: Vec<Vec<(i64, V)>>) -> Vec<Vec<(i64, V)>> {
    if xs.is_none() {
        reverse((if cur_rev.is_none() { runs } else { cons(reverse(cur_rev), runs) }))
    } else {
        let x = head(xs);
        if (cur_rev.is_none() || (head(x) >= caar(cur_rev))) {
            xal_runs_fx_car(tail(xs), cons(x, cur_rev), runs)
        } else {
            xal_runs_fx_car(tail(xs), vec![x], cons(reverse(cur_rev), runs))
        }
    }
}

/// Repeatedly merge sorted (fixnum . value) runs until one sorted list remains.
pub fn xal_msort_fx_runs<V>(runs: Vec<Vec<(i64, V)>>) -> Vec<(i64, V)> {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xal_msort_fx_runs(xal_merge_fx_pass(runs, None))
    }
}

/// Sort relocation or offset pairs in ascending fixnum order for single-pass binary patching.
pub fn xal_sort_by_car_fx<V>(xs: Vec<(i64, V)>) -> Vec<(i64, V)> {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xal_msort_fx_runs(xal_runs_fx_car(xs, None, None))
    }
}

/// Sort job vectors descending by slot `slot` (for LPT scheduling)
/// Merge two descending-sorted lists of vectors keyed by fixnum element at slot.
pub fn xal_merge_vdesc(a: XalVecList, b: XalVecList, slot: i64, acc: XalVecList) -> XalVecList {
    if a.is_none() {
        xal_rev_append(acc, b)
    } else if b.is_none() {
        xal_rev_append(acc, a)
    } else if (al_at(head(b), slot) > al_at(head(a), slot)) {
        xal_merge_vdesc(a, tail(b), slot, cons(head(b), acc))
    } else {
        xal_merge_vdesc(tail(a), b, slot, cons(head(a), acc))
    }
}

/// Pairwise-merge adjacent descending-sorted vector runs by slot.
pub fn xal_merge_vdesc_pass(runs: Vec<XalVecList>, slot: i64, acc: Vec<XalVecList>) -> Vec<XalVecList> {
    if runs.is_none() {
        reverse(acc)
    } else if tail(runs).is_none() {
        reverse(cons(head(runs), acc))
    } else {
        xal_merge_vdesc_pass(tail(tail(runs)), slot, cons(xal_merge_vdesc(head(runs), head(tail(runs)), slot, None), acc))
    }
}

/// Extract descending natural runs of job vectors by slot for Longest-Processing-Time scheduling.
pub fn xal_runs_vdesc(xs: XalVecList, slot: i64, cur_rev: XalVecList, runs: Vec<XalVecList>) -> Vec<XalVecList> {
    if xs.is_none() {
        reverse((if cur_rev.is_none() { runs } else { cons(reverse(cur_rev), runs) }))
    } else {
        let x = head(xs);
        if (cur_rev.is_none() || (al_at(x, slot) <= al_at(head(cur_rev), slot))) {
            xal_runs_vdesc(tail(xs), slot, cons(x, cur_rev), runs)
        } else {
            xal_runs_vdesc(tail(xs), slot, vec![x], cons(reverse(cur_rev), runs))
        }
    }
}

/// Repeatedly merge descending vector runs until a single sorted list remains.
pub fn xal_msort_vdesc_runs(runs: Vec<XalVecList>, slot: i64) -> XalVecList {
    if runs.is_none() {
        None
    } else if tail(runs).is_none() {
        head(runs)
    } else {
        xal_msort_vdesc_runs(xal_merge_vdesc_pass(runs, slot, None), slot)
    }
}

/// Sort parallel compile job vectors descending by estimated cost (size) for LPT load balancing.
pub fn xal_sort_vdesc(xs: XalVecList, slot: i64) -> XalVecList {
    if (xs.is_none() || tail(xs).is_none()) {
        xs
    } else {
        xal_msort_vdesc_runs(xal_runs_vdesc(xs, slot, None, None), slot)
    }
}

/// Path Helpers
/// Scan backward from index i to find the last occurrence of byte b, or -1 if absent.
pub fn xal_rfind_byte(s: String, b: i64, i: i64) -> i64 {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == b) {
        i
    } else {
        xal_rfind_byte(s, b, al_wrap((i - 1)))
    }
}

/// Return the parent directory portion of a POSIX path.
pub fn xal_path_dirname(p: String) -> String {
    let n = p.len();
    let idx = xal_rfind_byte(p, 47, al_wrap((n - 1)));
    if (idx < 0) {
        "."
    } else if (idx == 0) {
        "/"
    } else {
        (&p[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Return the final filename component of a POSIX path.
pub fn xal_path_basename(p: String) -> String {
    let n = p.len();
    let idx = xal_rfind_byte(p, 47, al_wrap((n - 1)));
    if (idx < 0) {
        p
    } else {
        (&p[al_wrap((idx + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Join two path components with a single slash, omitting empty or '.' prefixes.
pub fn xal_path_join(a: String, b: String) -> String {
    let la = a.len();
    if ((la == 0) || (a == ".")) {
        b
    } else if (al_at(a, al_wrap((la - 1))) == 47) {
        concat(a, b)
    } else {
        concat(a, "/", b)
    }
}

/// Strip the trailing '.ext' suffix from a filename when a dot appears after index 0.
pub fn xal_strip_ext(name: String) -> String {
    let n = name.len();
    let idx = xal_rfind_byte(name, 46, al_wrap((n - 1)));
    if (idx > 0) {
        (&name[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        name
    }
}

/// Check whether a byte is safe for sanitized cache filenames (alphanumeric, '_', '-', '.').
pub fn xal_is_stem_ok(c: i64) -> bool {
    (
        ((c >= 48) && (c <= 57)) ||
        (
            ((c >= 65) && (c <= 90)) ||
            (((c >= 97) && (c <= 122)) || ((c == 95) || ((c == 45) || (c == 46))))
        )
    )
}

/// Collapse runs of unsafe path characters into single underscores to form a safe cache stem.
pub fn xal_safe_stem_loop(s: String, i: i64, n: i64, in_bad: bool, acc: XalStrList) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let c = al_at(s, i);
        if al_truthy(&(xal_is_stem_ok(c))) {
            xal_safe_stem_loop(s, al_wrap((i + 1)), n, None, cons(bytes_byte(c), acc))
        } else if al_truthy(&(in_bad)) {
            xal_safe_stem_loop(s, al_wrap((i + 1)), n, true, acc)
        } else {
            xal_safe_stem_loop(s, al_wrap((i + 1)), n, true, cons("_", acc))
        }
    }
}

/// Sanitize a source filename stem for cache artifact naming, using fallback if empty.
pub fn xal_safe_stem(raw: String, fallback: String) -> String {
    let res = xal_safe_stem_loop(raw, 0, raw.len(), None, None);
    if (res.len() == 0) {
        fallback
    } else {
        res
    }
}

/// Create each missing directory prefix along dir using sys-mkdir.
// !caps: !fs-rw
pub fn xal_mkdir_p_loop(dir: String, pos: i64, n: i64) -> bool {
    if (pos >= n) {
        sys_mkdir(dir)
    } else {
        let sl = string_find(dir, "/", pos);
        if (sl < 0) {
            sys_mkdir(dir)
        } else {
            if (sl > 0) {
                sys_mkdir((&dir[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            }
            xal_mkdir_p_loop(dir, al_wrap((sl + 1)), n)
        }
    }
}

/// Ensure a directory and all its parents exist on disk.
// !caps: !fs
pub fn xal_mkdir_p(dir: String) -> bool {
    if ((dir == "") || (dir == ".") || (dir == "/")) {
        true
    } else {
        let st = sys_stat(dir);
        if (al_truthy(&(st)) && al_truthy(&(nth(3, st)))) {
            true
        } else {
            xal_mkdir_p_loop(dir, 1, dir.len())
        }
    }
}

/// Write bytes to a timestamped temp file beside path and atomically rename into place.
// !caps: (!io !fs)
pub fn xal_atomic_write_ts(data: String, path: String, mode: i64, tag: String, ts: String) -> bool {
    let dir = xal_path_dirname(path);
    let base = xal_path_basename(path);
    let tmp = xal_path_join(dir, concat(".tmp_", tag, "_", ts, "_", base));
    xal_mkdir_p(dir);
    bytes_write_file(data, tmp, mode);
    if al_truthy(&(sys_rename(tmp, path))) {
        true
    } else {
        sys_unlink(tmp);
        None
    }
}

/// Atomically write a file using the current nanosecond clock to disambiguate temp names.
// !caps: (!io !fs)
pub fn xal_atomic_write(data: String, path: String, mode: i64, tag: String) -> bool {
    xal_atomic_write_ts(data, path, mode, tag, sys_time_ns().to_string())
}

/// Construct the domain-separated HMAC-SHA256 input binding an artifact's basename and exact bytes.
pub fn xal_mac_msg(path: String, data: String) -> String {
    let base = xal_path_basename(path);
    bytes_concat(vec!["alien-xao-cache-v1\n", base.len().to_string(), ":", base, "\n", data])
}

/// Derive the sidecar HMAC-SHA256 tag path ('<path>.mac') for a cached artifact.
pub fn xal_mac_path(path: String) -> String {
    concat(path, ".mac")
}

/// sys-lstat under xa-try: the stat record, nil when the path is missing, or 'err when the probe itself traps
/// (EACCES, ENOTDIR, ELOOP, ENAMETOOLONG), so native path walkers fail closed instead of dying with a raw LispError.
// !caps: (!fs-ro !try)
pub fn xal_lstat_or_err(p: String) -> Val {
    let r = xa_try(
        (|| {
            sys_lstat(p)
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        sym("err")
    }
}

/// sys-stat under xa-try that reports an inaccessible path (EACCES, ENOTDIR, ELOOP) like a missing one (nil).
// !caps: (!fs-ro !try)
pub fn xal_stat_quiet(p: String) -> Val {
    let r = xa_try(
        (|| {
            sys_stat(p)
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        None
    }
}

/// sys-lstat under xa-try that reports an inaccessible path like a missing one (nil).
// !caps: (!fs-ro !try)
pub fn xal_lstat_quiet(p: String) -> Val {
    let r = xal_lstat_or_err(p);
    if al_eq(r, sym("err")) {
        None
    } else {
        r
    }
}

/// sys-readlink under xa-try, returning nil when the link cannot be read.
// !caps: (!fs-ro !try)
pub fn xal_readlink_quiet(p: String) -> Val {
    let r = xa_try(
        (|| {
            sys_readlink(p)
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        al_at(r, 1)
    } else {
        None
    }
}

/// Test whether a stat record represents a regular file (S_IFREG), excluding directories, FIFOs, sockets, and devices.
pub fn xal_reg_stat_p(st: Val) -> bool {
    ((!st.is_none()) && ((nth(2, st) & 61440) == 32768))
}

/// Read a regular file under xa-try, returning nil if missing, non-regular (dir/FIFO/device), or unreadable.
// !caps: (!fs-ro !try)
pub fn xal_read_regular(path: String) -> Val {
    let st = xal_stat_quiet(path);
    if (!al_truthy(&(xal_reg_stat_p(st)))) {
        None
    } else {
        xal_read_input(path)
    }
}

/// Return data only when mac is the 32-byte HMAC-SHA256 tag of exactly these bytes under key; else nil.
// local
fn xal_mac_verified(key: String, path: String, data: Val, mac: Val) -> Val {
    if (al_truthy(&(data)) &&
        al_truthy(&(mac)) &&
        (mac.len() == 32) &&
        (mac == hmac_sha256(key, xal_mac_msg(path, data)))) {
        data
    } else {
        None
    }
}

/// Returns the file bytes only if a valid tag for exactly these bytes exists; else nil.
// !caps: (!fs-ro !try)
pub fn xal_read_authentic(key: String, path: String) -> Val {
    xal_mac_verified(key, path, xal_read_regular(path), xal_read_regular(xal_mac_path(path)))
}

/// Verify an artifact's 32-byte HMAC-SHA256 sidecar without !try, returning its bytes or nil on mismatch.
// !caps: !fs-ro
pub fn xal_read_authentic_notry(key: String, path: String) -> Val {
    xal_mac_verified(key, path, xal_read_input_notry(path), xal_read_input_notry(xal_mac_path(path)))
}

/// Return true if a cached file exists and passes HMAC-SHA256 authentication under key.
// !caps: (!fs-ro !try)
pub fn xal_authentic_p(key: String, path: String) -> bool {
    (!((xal_read_authentic(key, path)).is_none()))
}

/// Keep the authenticated object bytes for decoding after the entire plan has passed validation.
// !caps: (!fs-ro !try)
pub fn xal_read_plan_objects(key: String, paths: XalStrList, acc: XalStrList) -> Val {
    if paths.is_none() {
        (reverse(acc), true)
    } else {
        let raw = xal_read_authentic(key, head(paths));
        if raw.is_none() {
            (None, None)
        } else {
            xal_read_plan_objects(key, tail(paths), cons(raw, acc))
        }
    }
}

/// Actor worker authenticating plan .xao2 object files in parallel until receiving nil shutdown (catching I/O traps cleanly).
// !caps: (!fs-ro !actors !try)
pub fn xal_plan_obj_worker(parent: Val, key: Val) -> Val {
    let cont = {
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            None => {
                None
            }
            job => {
                let r = xa_try(
                    (|| {
                        xal_read_authentic_notry(key, tail(job))
                    })
                );
                let raw = (if al_eq(al_at(r, 0), sym("ok")) { al_at(r, 1) } else { None });
                send(parent, vec![sym("ok"), self_(), head(job), raw]);
                true
            }
        }
    };
    if al_truthy(&(cont)) {
        xal_plan_obj_worker(parent, key)
    } else {
        None
    }
}

/// Spawn n actor workers for parallel plan-object HMAC authentication.
// !caps: (!fs-ro !actors !try)
pub fn xal_spawn_plan_workers(parent: Val, key: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xal_spawn_plan_workers(parent, key, al_wrap((n - 1)), cons(spawn(xal_plan_obj_worker, vec![parent, key]), acc))
    }
}

/// Coordinator loop feeding indexed plan object paths to workers and collecting authenticated byte buffers.
// !caps: !actors
pub fn xal_plan_pool_loop(rem_jobs: Val, pending: Val, res_map: Val) -> Val {
    if (pending <= 0) {
        res_map
    } else {
        let msg = {
            let __xar_msg = recv(); // recv-match
            if (is_vec(__xar_msg) && __xar_msg.len() == 4 && (__xar_msg[0] == sym("ok"))) {
                let wpid = __xar_msg[1];
                let idx = __xar_msg[2];
                let raw = __xar_msg[3];
                vec![wpid, idx, raw]
            } else {
                None
            }
        };
        let wpid = al_at(msg, 0);
        let idx = al_at(msg, 1);
        let raw = al_at(msg, 2);
        let nmap = map_put(res_map, idx, raw);
        if rem_jobs.is_none() {
            send(wpid, None);
            xal_plan_pool_loop(None, al_wrap((pending - 1)), nmap)
        } else {
            send(wpid, head(rem_jobs));
            xal_plan_pool_loop(tail(rem_jobs), pending, nmap)
        }
    }
}

/// Build indexed `(idx . path)` jobs for parallel plan-object authentication.
pub fn xal_mk_idx_path_jobs(paths: Val, idx: Val, acc: Val) -> Val {
    if paths.is_none() {
        reverse(acc)
    } else {
        xal_mk_idx_path_jobs(tail(paths), al_wrap((idx + 1)), cons(cons(idx, head(paths)), acc))
    }
}

/// Reassemble indexed plan-object byte buffers in exact order, returning `(values nil nil)` if any failed auth.
pub fn xal_collect_plan_raws(res_map: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        (reverse(acc), true)
    } else {
        let raw = res_map.get(i);
        if raw.is_none() {
            (None, None)
        } else {
            xal_collect_plan_raws(res_map, al_wrap((i + 1)), n, cons(raw, acc))
        }
    }
}

/// Authenticate every plan object. Only dispatch actors when count and byte volume justify copying results.
// local
// !caps: (!fs-ro !actors !try)
fn xal_read_plan_objects_par(key: String, paths: XalStrList, workers: i64, parallel_work: bool) -> Val {
    let n = xal_list_len(paths);
    if ((!al_truthy(&(parallel_work))) || (workers <= 1) || (n < 16)) {
        xal_read_plan_objects(key, paths, None)
    } else {
        let jobs = xal_mk_idx_path_jobs(paths, 0, None);
        let nw = xal_min2(workers, n);
        let pids = xal_spawn_plan_workers(self_(), key, nw, None);
        let (rem, pend) = xal_dispatch_init(pids, jobs, 0);
        let res_map = xal_plan_pool_loop(rem, pend, HashMap::new());
        xal_collect_plan_raws(res_map, 0, n, None)
    }
}

/// Atomically write a cached artifact and its mode-0600 HMAC-SHA256 sidecar tag.
// !caps: (!io !fs)
pub fn xal_atomic_write_auth_ts(key: String, data: String, path: String, mode: i64, tag: String, ts: String) -> bool {
    if al_truthy(&(xal_atomic_write_ts(data, path, mode, tag, ts))) {
        xal_atomic_write_ts(hmac_sha256(key, xal_mac_msg(path, data)), xal_mac_path(path), 384, concat(tag, "m"), ts)
    } else {
        None
    }
}

/// Atomically write an authenticated cache artifact and sidecar tag using a fresh timestamp.
// !caps: (!io !fs)
pub fn xal_atomic_write_auth(key: String, data: String, path: String, mode: i64, tag: String) -> bool {
    xal_atomic_write_auth_ts(key, data, path, mode, tag, sys_time_ns().to_string())
}

/// Return a POSIX shell snippet setting $me to effective UID via /proc/self/status with /usr/bin/id fallback.
pub fn xal_sh_me_script() -> String {
    "me=; if [ -r /proc/self/status ]; then while IFS= read -r _sl; do case $_sl in Uid:*) set -- $_sl; me=$3; break;; esac; done < /proc/self/status; fi; [ -n \"$me\" ] || me=$(/usr/bin/id -u); "
}

/// Keep BSD detection and the narrowly allowed, root-owned Apple path aliases in one shell fragment.
// local
fn xal_bsd_host_script() -> String {
    concat("xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; ", "os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; [ \"$(/usr/bin/stat -f %u -- \"$1\")\" = 0 ] || return 1; case $(/usr/bin/readlink \"$1\") in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; for _pv in /private \"/private$1\"; do [ -d \"$_pv\" ] && [ ! -L \"$_pv\" ] && [ \"$(/usr/bin/stat -f %u -- \"$_pv\")\" = 0 ] || return 1; done; }; ")
}

/// Translate the linker's three stat formats and absolute utility paths without changing the GNU invocations.
// local
fn xal_bsd_stat_script() -> String {
    concat("st() { _fmt=$1; shift; if ! xp_bsd; then /usr/bin/stat -c \"$_fmt\" -- \"$@\"; return; fi; case $_fmt in '%u %a') _fmt='%u @%Mp%Lp';; '%u %a %h') _fmt='%u @%Mp%Lp %l';; '%u %a %h %F') _fmt='%u @%Mp%Lp %l %HT';; *) return 1;; esac; _raw=$(LC_ALL=C /usr/bin/stat -f \"$_fmt\" -- \"$@\") || return 1; printf '%s\\n' \"$_raw\" | /usr/bin/sed -e 's/ @0*\\([0-7]\\)/ \\1/' -e 's/ Regular File$/ regular file/'; }; ", "_mkdir() { if xp_bsd; then /bin/mkdir -p -- \"$1\"; else /usr/bin/mkdir -p -- \"$1\"; fi; }; ", "_key_cat() { if xp_bsd; then /bin/cat -- \"$1\"; else /usr/bin/cat -- \"$1\"; fi; }; ", "_mktemp() { if xp_bsd; then /usr/bin/mktemp \"$@\"; elif [ $# -eq 1 ]; then /usr/bin/mktemp -- \"$1\"; else /usr/bin/mktemp -d -- \"$2\"; fi; }; ")
}

/// Resolve missing paths and symlink chains on BSD while retaining GNU realpath's batched Linux path.
// local
fn xal_bsd_realpath_script() -> String {
    concat("_rp_one() ( _todo=$1; _cur=; _hops=0; _nl=$(printf '\\n.'); _nl=${_nl%.}; case $_todo in '') return 1;; /*) ;; *) _cwd=$(pwd -P && printf .) || return 1; _todo=${_cwd%\"$_nl.\"}/$_todo;; esac; ", "while [ -n \"$_todo\" ]; do case $_todo in *\"$_nl\"*) return 1;; esac; _s=${_todo%%/*}; case $_todo in */*) _todo=${_todo#*/};; *) _todo=;; esac; case $_s in ''|.) continue;; ..) _cur=${_cur%/*}; continue;; esac; _next=$_cur/$_s; ", "if [ -L \"$_next\" ]; then _hops=$((_hops+1)); [ \"$_hops\" -le 40 ] || return 1; _link=$(/usr/bin/readlink \"$_next\" && printf .) || return 1; _link=${_link%\"$_nl.\"}; case $_link in '') return 1;; /*) _cur=;; esac; _todo=$_link/$_todo; else _cur=$_next; fi; done; printf '%s\\n' \"${_cur:-/}\"; ); _rp_m() { if ! xp_bsd; then /usr/bin/realpath -m -- \"$@\"; return; fi; for _path do _rp_one \"$_path\" || return 1; done; }; ")
}

/// Select the BSD directory-service checks only on macOS, rejecting ambiguous, nested or shared primary groups.
// local
fn xal_bsd_pgsafe_script() -> String {
    concat("pg_bsd() ( unset IFS; set -f; g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; case $gn in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; case $n in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; [ -n \"$g\" ] && [ \"$(/usr/bin/stat -f %g -- \"$1\")\" = \"$g\" ] && [ $((0$2 & 002)) -eq 0 ] || return 1; ", "record=$(/usr/bin/dscl . -read /Groups/\"$gn\") || return 1; printf '%s\\n' \"$record\" | /usr/bin/awk -v g=\"$g\" -v n=\"$n\" '/^[^[:space:]]/ { attr=$1 } /^PrimaryGroupID:/ { gids++; if (NF != 2 || $2 != g) bad=1 } /^GroupMembership:/ { members++; if (NF > 2 || (NF == 2 && $2 != n)) bad=1 } /^(GroupMembers|NestedGroups):/ { if (NF > 1) bad=1 } /^[[:space:]]/ && attr ~ /^(PrimaryGroupID|GroupMembership|GroupMembers|NestedGroups):$/ { bad=1 } END { exit (bad || gids != 1 || members > 1) }' || return 1; ", "members=$(/usr/bin/dscl /Search -read /Groups/\"$gn\" GroupMembership NestedGroups 2>&1) || return 1; printf '%s\\n' \"$members\" | /usr/bin/awk -v n=\"$n\" '$0 == \"GroupMembership:\" || $0 == \"GroupMembership: \" n || $0 == \"No such key: GroupMembership\" { m++; next } $0 == \"NestedGroups:\" || $0 == \"No such key: NestedGroups\" { nested++; next } { bad=1 } END { exit (bad || m != 1 || nested > 1) }' || return 1; ", "for node in . /Search; do for kind in Groups Users; do hits=$(/usr/bin/dscl \"$node\" -search /\"$kind\" PrimaryGroupID \"$g\" 2>&1 && printf .) || return 1; want=$gn; [ \"$kind\" = Groups ] || want=$n; ", "printf '%s\\n' \"$hits\" | /usr/bin/awk -v n=\"$want\" -v g=\"$g\" 'NR == 1 && (\"n\" $1) == (\"n\" n) && $0 ~ /^[^[:blank:]]+[[:blank:]]+PrimaryGroupID = \\($/ { next } NR == 2 && $0 ~ /^[[:blank:]]+[0-9]+$/ && (\"g\" $1) == (\"g\" g) { next } NR == 3 && $0 == \")\" { next } NR == 4 && $0 == \".\" { next } { bad=1 } END { exit (bad || NR != 4) }' || return 1; done; done; ); pg_safe() { if xp_bsd; then pg_bsd \"$@\"; else pgsafe \"$@\"; fi; }; ")
}

/// Return the POSIX shell definition of chk_pfx(), which fails when any prefix of a (logical-$PWD-expanded) path is a symlink.
pub fn xal_chk_pfx_script() -> String {
    "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; "
}

/// Return the POSIX shell definitions of pgdecide() and pgsafe() (single source of truth audited by xat-pg-fixtures-script).
pub fn xal_pgsafe_defs_script() -> String {
    concat("pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; ", "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; ", "")
}

/// Return the POSIX shell guard validating ancestor ownership and non-world/group-writable permissions (with UPG check) using one batched stat call.
pub fn xal_check_ancestors_script() -> Val {
    concat(xal_pgsafe_defs_script(), xal_bsd_pgsafe_script(), "set --; parent=$directory; while :; do if [ -e \"$parent\" ]; then set -- \"$@\" \"$parent\"; fi; [ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; ", "if [ $# -gt 0 ]; then _st=$(st '%u %a' \"$@\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; for _p do _ln=${_st%%\"$_nl\"*}; _st=${_st#*\"$_nl\"}; owner=${_ln%% *}; mode=${_ln#* }; [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; [ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pg_safe \"$_p\" \"$mode\"; done; fi; ")
}

/// Return the shell script that verifies/generates the per-user 0600 XAO HMAC key outside the cache directory.
pub fn xal_cache_secret_script() -> String {
    concat("set -eu; PATH=/usr/bin:/bin; umask 077; ", xal_bsd_host_script(), xal_bsd_stat_script(), xal_bsd_realpath_script(), xal_sh_me_script(), "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; kd=${kf%/*}; kd=${kd:-/}; else kd=${XDG_CONFIG_HOME:-${HOME:?HOME not set}/.config}/alien; kf=$kd/xao-cache.key; fi; case $kf in /*) ;; *) exit 1;; esac; while [ \"${kd%/}\" != \"$kd\" ] && [ \"$kd\" != / ]; do kd=${kd%/}; done; [ ! -L \"$kd\" ]; directory=$(_rp_m \"$kd\"); ", xal_check_ancestors_script(), "if [ -z \"${ALIEN_XAO_KEY_FILE:-}\" ] && [ ! -d \"$directory\" ]; then _mkdir \"$directory\"; fi; kd=$directory; kf=$kd/${kf##*/}; [ -d \"$kd\" ] && [ ! -L \"$kd\" ]; ", "if [ ! -e \"$kf\" ] && [ ! -L \"$kf\" ]; then t=$(_mktemp \"$kd/.key.XXXXXX\"); head -c 32 /dev/urandom | od -An -v -tx1 | tr -d ' \\n' > \"$t\"; { mv -n -- \"$t\" \"$kf\" || true; }; rm -f -- \"$t\"; fi; [ -f \"$kf\" ] && [ ! -L \"$kf\" ]; ", "_ks=$(st '%u %a %h' \"$kd\" \"$kf\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; _l1=${_ks%%\"$_nl\"*}; _l2=${_ks#*\"$_nl\"}; set -- $_l1; [ \"$1\" = \"$me\" ]; [ $((0$2 & 022)) -eq 0 ]; set -- $_l2; [ \"$1\" = \"$me\" ]; [ $((0$2 & 077)) -eq 0 ]; [ \"$3\" = 1 ]; k=$(_key_cat \"$kf\"); [ ${#k} -ge 32 ]; printf '%s\\0%s' \"$kf\" \"$k\"")
}

/// Returns (values secret-or-nil key-path-or-nil err-or-nil)
/// Establish or load the private per-user HMAC cache key and return both the secret and its file path.
// !caps: !exec
pub fn xal_resolve_cache_secret_with_path() -> Val {
    let res = sys_exec(vec!["/bin/sh", "-c", xal_cache_secret_script()], "");
    let out = head(tail(res));
    let nul = (if (head(res) == 0) { bytes_find_byte(out, 0, 0) } else { -1 });
    if ((head(res) == 0) && (nul > 0) && (al_wrap((out.len() - al_wrap((nul + 1)))) >= 32)) {
        ((&out[al_wrap((nul + 1))..out.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), (&out[0..nul] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None)
    } else {
        (None, None, concat("Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory): ", xal_tail_str(nth(2, res), 300)))
    }
}

/// Verify output ancestor permissions and create a private 0700 staging directory beside the final ELF path.
// !caps: (!fs !exec)
pub fn xal_output_staging(path: String) -> Val {
    let dir = xal_path_dirname(path);
    let check = concat("set -eu; umask 077; ", xal_bsd_host_script(), xal_bsd_stat_script(), xal_bsd_realpath_script(), "directory=$(_rp_m \"$1\"); ", xal_sh_me_script(), xal_check_ancestors_script(), "[ -d \"$directory\" ] || _mkdir \"$directory\"; _mktemp -d \"$directory/.alien-xao.XXXXXXXX\"");
    let res = sys_exec(vec!["/bin/sh", "-c", check, "_", dir], "");
    let out = head(tail(res));
    if ((!(head(res) == 0)) || (out.len() < 2)) {
        (None, "Cannot stage XAO output under an untrusted or inaccessible directory")
    } else {
        ((&out[0..al_wrap((out.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None)
    }
}

/// Remove an empty staging directory via /bin/rmdir (falling back to /bin/rm -rf if files remain).
// !caps: !exec
pub fn xal_rm_empty_stage(dir: Val) -> Val {
    if (al_truthy(&(dir)) && (dir.len() > 0)) {
        let r = sys_exec(vec!["/bin/rmdir", "--", dir], "");
        if (head(r) == 0) {
            None
        } else {
            xal_rm_temp_dir(dir)
        }
    } else {
        None
    }
}

/// Write the ELF64 bytes (mode 0755) into an existing trusted staging dir, rename them beside it and drop the stage.
// local
// !caps: (!fs !exec !try)
fn xal_publish_from_staging(data: String, path: String, staging: String) -> bool {
    let file = xal_path_join(staging, "elf");
    let destination = xal_path_join(xal_path_dirname(staging), xal_path_basename(path));
    let written = xa_try(
        (|| {
            bytes_write_file(data, file, 493)
        })
    );
    let published = (if al_eq(al_at(written, 0), sym("ok")) { sys_rename(file, destination) } else { None });
    xal_rm_empty_stage(staging);
    published
}

/// Write the linked ELF64 executable (mode 0755) into a trusted staging dir and atomically rename it into place.
// !caps: (!fs !exec !try)
pub fn xal_publish_elf(data: String, path: String) -> bool {
    let (staging, err) = xal_output_staging(path);
    if al_truthy(&(err)) {
        None
    } else {
        xal_publish_from_staging(data, path, staging)
    }
}

/// Publish a linked ELF64 binary using preflight-verified private dir (zero forks) or pre-created staging dir.
// !caps: (!fs !exec !try)
pub fn xal_publish_elf_with_stage(data: Val, path: Val, stage_info: Val) -> Val {
    if stage_info.is_none() {
        xal_publish_elf(data, path)
    } else if al_eq(al_at(stage_info, 0), sym("priv")) {
        let odir = al_at(stage_info, 1);
        let ts = al_at(stage_info, 2);
        let base = xal_path_basename(path);
        let dest = xal_path_join(odir, base);
        let tmp = xal_path_join(odir, concat(".tmp_elf_", ts, "_", (&xal_hash16(base)[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */)));
        let written = xa_try(
            (|| {
                bytes_write_file(data, tmp, 493)
            })
        );
        if (al_eq(al_at(written, 0), sym("ok")) && al_truthy(&(sys_rename(tmp, dest)))) {
            true
        } else {
            sys_unlink(tmp);
            None
        }
    } else {
        xal_publish_from_staging(data, path, al_at(stage_info, 1))
    }
}

/// Map a 4-bit nibble (0..15) to its lowercase hexadecimal digit string.
pub fn xal_hex_ch(n: i64) -> String {
    match n {
        0 => {
            "0"
        }
        1 => {
            "1"
        }
        2 => {
            "2"
        }
        3 => {
            "3"
        }
        4 => {
            "4"
        }
        5 => {
            "5"
        }
        6 => {
            "6"
        }
        7 => {
            "7"
        }
        8 => {
            "8"
        }
        9 => {
            "9"
        }
        10 => {
            "a"
        }
        11 => {
            "b"
        }
        12 => {
            "c"
        }
        13 => {
            "d"
        }
        14 => {
            "e"
        }
        _ => {
            "f"
        }
    }
}

/// Pack one byte's two lowercase hex digits into a little-endian 16-bit word.
// local
fn xal_hex_pair_word(b: i64) -> i64 {
    let digits = "0123456789abcdef";
    let hi = al_at(digits, (b >> 4));
    let lo = al_at(digits, (b & 15));
    (hi | al_wrap((lo << 8)))
}

/// Encode pairs of digest bytes with a single string allocation per four hex digits.
// local
fn xal_digest_hex_loop(d: String, i: i64, n: i64, acc: XalStrList) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let a = xal_hex_pair_word(al_at(d, i));
        let b = xal_hex_pair_word(al_at(d, al_wrap((i + 1))));
        let four = bytes_u32((a | al_wrap((b << 16))));
        xal_digest_hex_loop(d, al_wrap((i + 2)), n, cons(four, acc))
    }
}

/// Compute the full 64-character lowercase SHA-256 hex digest of a byte string.
pub fn xal_hash16(s: String) -> String {
    xal_digest_hex_loop(sha256(s), 0, 32, None)
}

/// Return the 8-hex-char prefix of a string's SHA-256 digest for compact artifact naming.
pub fn xal_hash8(s: String) -> String {
    xal_digest_hex_loop(sha256(s), 0, 4, None)
}

/// SHA-256 over an unambiguous (u64 length-prefixed) encoding of the parts.
pub fn xal_hash16_multi_loop(xs: XalStrList, acc: XalStrList) -> String {
    if xs.is_none() {
        xal_hash16(bytes_concat(reverse(acc)))
    } else {
        xal_hash16_multi_loop(tail(xs), cons(head(xs), cons(bytes_u64(head(xs).len()), acc)))
    }
}

/// Compute a length-prefixed SHA-256 content identity over a list of byte strings.
pub fn xal_hash16_multi(xs: XalStrList) -> String {
    xal_hash16_multi_loop(xs, None)
}

/// Hash a string with SHA-256 and return its lowercase hex digest.
pub fn xal_sha256_hex(s: String) -> String {
    xal_hash16(s)
}

/// Encode a list of strings with '<len>:<bytes>\n' framing for unambiguous multi-part hashing.
pub fn xal_frame_parts_loop(xs: XalStrList, acc: XalStrList) -> String {
    if xs.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let x = head(xs);
        xal_frame_parts_loop(tail(xs), cons("\n", cons(x, cons(":", cons(x.len().to_string(), acc)))))
    }
}

/// Compute an unambiguous SHA-256 hex digest over framed multi-part inputs.
pub fn xal_sha256_multi_hex(xs: XalStrList) -> String {
    xal_sha256_hex(xal_frame_parts_loop(xs, None))
}

/// Decode one ASCII hex digit byte to 0..15, or -1 if invalid.
pub fn xal_hex_nib(c: i64) -> i64 {
    if ((c >= 48) && (c <= 57)) {
        al_wrap((c - 48))
    } else if ((c >= 97) && (c <= 102)) {
        al_wrap((c - 87))
    } else if ((c >= 65) && (c <= 70)) {
        al_wrap((c - 55))
    } else {
        -1
    }
}

/// Decode the remaining (<8 hex chars) byte pairs at the end of a hex-encoded XAO1 section.
pub fn xal_hex_dec_tail(s: String, i: i64, end: i64, acc: XalStrList) -> Val {
    if (i >= end) {
        (bytes_concat(reverse(acc)), None)
    } else {
        let hi = xal_hex_nib(al_at(s, i));
        let lo = xal_hex_nib(al_at(s, al_wrap((i + 1))));
        if ((hi < 0) || (lo < 0)) {
            (None, "Invalid hex digit")
        } else {
            xal_hex_dec_tail(s, al_wrap((i + 2)), end, cons(bytes_byte((al_wrap((hi << 4)) | lo)), acc))
        }
    }
}

/// Fast-path decode 8 hex digits (4 bytes) per iteration into little-endian u32 chunks.
pub fn xal_hex_dec_u32(s: String, i: i64, lim: i64, end: i64, acc: XalStrList) -> Val {
    if (i > lim) {
        xal_hex_dec_tail(s, i, end, acc)
    } else {
        let n0 = xal_hex_nib(al_at(s, i));
        let n1 = xal_hex_nib(al_at(s, al_wrap((i + 1))));
        let n2 = xal_hex_nib(al_at(s, al_wrap((i + 2))));
        let n3 = xal_hex_nib(al_at(s, al_wrap((i + 3))));
        let n4 = xal_hex_nib(al_at(s, al_wrap((i + 4))));
        let n5 = xal_hex_nib(al_at(s, al_wrap((i + 5))));
        let n6 = xal_hex_nib(al_at(s, al_wrap((i + 6))));
        let n7 = xal_hex_nib(al_at(s, al_wrap((i + 7))));
        if ((((n0 | n1) | (n2 | n3)) | ((n4 | n5) | (n6 | n7))) < 0) {
            (None, "Invalid hex digit")
        } else {
            let b0 = (al_wrap((n0 << 4)) | n1);
            let b1 = (al_wrap((n2 << 4)) | n3);
            let b2 = (al_wrap((n4 << 4)) | n5);
            let b3 = (al_wrap((n6 << 4)) | n7);
            let w = (b0 | (al_wrap((b1 << 8)) | (al_wrap((b2 << 16)) | al_wrap((b3 << 24)))));
            xal_hex_dec_u32(s, al_wrap((i + 8)), lim, end, cons(bytes_u32(w), acc))
        }
    }
}

/// Decode an even-length hex slice [start, end) into raw section bytes.
pub fn xal_hex_decode(s: String, start: i64, end: i64) -> Val {
    let len_2 = al_wrap((end - start));
    if (len_2 == 0) {
        ("", None)
    } else if (!((len_2 & 1) == 0)) {
        (None, "Odd-length hex string")
    } else {
        xal_hex_dec_u32(s, start, al_wrap((end - 8)), end, None)
    }
}

/// Tail-recursively encode raw section bytes into lowercase hexadecimal.
pub fn xal_hex_enc_loop(s: String, i: i64, n: i64, acc: XalStrList) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        let b = al_at(s, i);
        xal_hex_enc_loop(s, al_wrap((i + 1)), n, cons(xal_hex_ch((b & 15)), cons(xal_hex_ch((b >> 4)), acc)))
    }
}

/// Encode a binary string into lowercase hexadecimal for XAO1 ASCII serialization.
pub fn xal_hex_encode(s: String) -> String {
    xal_hex_enc_loop(s, 0, s.len(), None)
}

/// Parse unsigned decimal digits within a slice, guarding against fixnum overflow.
pub fn xal_parse_int_digits(s: String, i: i64, end: i64, acc: i64) -> Val {
    if (i >= end) {
        (acc, true)
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            if (acc > 100000000000000) {
                (0, None)
            } else {
                xal_parse_int_digits(s, al_wrap((i + 1)), end, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
            }
        } else {
            (0, None)
        }
    }
}

/// Parse an optional-sign decimal integer directly from a string slice without allocating substrings.
pub fn xal_parse_int_slice(s: String, start: i64, end: i64) -> Val {
    if (start >= end) {
        (0, None)
    } else if (al_at(s, start) == 45) {
        if (al_wrap((start + 1)) == end) {
            (0, None)
        } else {
            let (v, ok) = xal_parse_int_digits(s, al_wrap((start + 1)), end, 0);
            if al_truthy(&(ok)) {
                (al_wrap((0 - v)), true)
            } else {
                (0, None)
            }
        }
    } else {
        xal_parse_int_digits(s, start, end, 0)
    }
}

/// Parse an unsigned non-negative decimal integer from a string slice (rejecting '-' including '-0').
pub fn xal_parse_uint_slice(s: String, start: i64, end: i64) -> Val {
    if (start >= end) {
        (0, None)
    } else {
        xal_parse_int_digits(s, start, end, 0)
    }
}

/// Check that every byte in [i, end) is an ASCII decimal digit.
pub fn xal_all_digits_slice(s: String, i: i64, end: i64) -> bool {
    if (i >= end) {
        true
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xal_all_digits_slice(s, al_wrap((i + 1)), end)
        } else {
            None
        }
    }
}

/// Test whether slice [start, end) syntactically represents an optional-sign decimal integer.
pub fn xal_is_int_slice(s: String, start: i64, end: i64) -> bool {
    if (start >= end) {
        None
    } else if (al_at(s, start) == 45) {
        if (al_wrap((start + 1)) < end) {
            xal_all_digits_slice(s, al_wrap((start + 1)), end)
        } else {
            None
        }
    } else {
        xal_all_digits_slice(s, start, end)
    }
}

/// Parse unsigned decimal digits up to the signed 61-bit fixnum maximum for capability/uniqueness masks.
pub fn xal_parse_u60_digits(s: String, i: i64, end: i64, acc: i64) -> Val {
    if (i >= end) {
        (acc, true)
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            let d = al_wrap((c - 48));
            if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                (0, None)
            } else {
                xal_parse_u60_digits(s, al_wrap((i + 1)), end, al_wrap((al_wrap((acc * 10)) + d)))
            }
        } else {
            (0, None)
        }
    }
}

/// Parse a non-negative 60-bit mask integer directly from a string slice.
pub fn xal_parse_u60_slice(s: String, start: i64, end: i64) -> Val {
    if (start >= end) {
        (0, None)
    } else {
        xal_parse_u60_digits(s, start, end, 0)
    }
}

/// Detect whether obj-id uses the per-unit local symbol prefix ('o..._') separating private symbols from globals.
pub fn xal_obj_has_local_pfx(obj_id: String) -> bool {
    let n = obj_id.len();
    (
        (n >= 3) &&
        (
            (!(obj_id == "_runtime")) &&
            ((al_at(obj_id, 0) == 111) && (al_at(obj_id, al_wrap((n - 1))) == 95))
        )
    )
}

/// Check whether a symbol name ends with '_body' (used to identify internal tail-entry labels).
pub fn xal_body_suffix_p(sym_2: String) -> bool {
    let n = sym_2.len();
    (if (n >= 5) { string_eq_at(sym_2, al_wrap((n - 5)), "_body") } else { None })
}

/// Every compiler-emitted public function has a corresponding closure.
/// Older XAO1 compilers also emitted tail entries under xfn:*_body.
pub fn xal_body_name_closures(defs: Vec<XalStrIntPair>, acc: XalStrSet) -> XalStrSet {
    if defs.is_none() {
        acc
    } else {
        let sym_2 = head(head(defs));
        xal_body_name_closures(tail(defs), if (al_truthy(&(string_eq_at(sym_2, 0, "xclo:"))) && al_truthy(&(xal_body_suffix_p(sym_2)))) {
            map_put(acc, sym_2, true)
        } else {
            acc
        })
    }
}

/// Test whether a symbol belongs exclusively to this object unit via its obj-id prefix.
pub fn xal_is_private_sym(sym_2: String, obj_id: String, has_pfx: bool) -> bool {
    (if al_truthy(&(has_pfx)) { string_eq_at(sym_2, 0, obj_id) } else { None })
}

/// Identify unit-private .text labels (xbody:* and unexported xfn:*_body tail entries).
pub fn xal_is_private_text_sym(sym_2: String, body_closures: XalStrSet) -> bool {
    al_or(
        string_eq_at(sym_2, 0, "xbody:"),
        || if al_truthy(&(string_eq_at(sym_2, 0, "xfn:"))) {
            if al_truthy(&(xal_body_suffix_p(sym_2))) {
                (!(body_closures.contains_key(concat("xclo:", xal_slice_opt(sym_2, 4, sym_2.len())))))
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Split defs into (global-defs-bin, updated-loc-map) where loc-map[sym] = 0x80000000 | (sec<<29) | off
pub fn xal_split_defs_loop(defs: Vec<XalStrIntPair>, obj_id: String, has_pfx: bool, sec: i64, sec_len: i64, loc_map: XalIntMap, body_closures: Val, gacc: XalStrList) -> Vec<Val> {
    if defs.is_none() {
        vec![(if gacc.is_none() { "" } else { bytes_concat(reverse(gacc)) }), loc_map]
    } else {
        let d = head(defs);
        let sym_2 = head(d);
        let off = tail(d);
        if ((off < 0) ||
            (off > sec_len) ||
            (off >= 536870912) ||
            (((sec == 1) || (sec == 2)) && (sec_len == 0))) {
            panic!("{}", concat("Object ", obj_id, ": def ", sym_2, " offset ", off.to_string(), " out of range"));
        } else if (al_truthy(&(xal_is_private_sym(sym_2, obj_id, has_pfx))) ||
            ((sec == 0) && al_truthy(&(xal_is_private_text_sym(sym_2, body_closures))))) {
            let code = (2147483648 | (al_wrap((sec << 29)) | off));
            xal_split_defs_loop(tail(defs), obj_id, has_pfx, sec, sec_len, map_put(loc_map, sym_2, code), body_closures, gacc)
        } else {
            xal_split_defs_loop(tail(defs), obj_id, has_pfx, sec, sec_len, loc_map, body_closures, cons(sym_2, cons(bytes_u32(sym_2.len()), cons(bytes_u32(off), gacc))))
        }
    }
}

/// Partition section definitions into packed global defs binary and a local target-code map.
pub fn xal_split_defs(defs: Vec<XalStrIntPair>, obj_id: String, has_pfx: bool, sec: i64, sec_len: i64, loc_map: XalIntMap, body_closures: Val) -> Val {
    let r = xal_split_defs_loop(defs, obj_id, has_pfx, sec, sec_len, loc_map, body_closures, None);
    (al_at(r, 0), al_at(r, 1))
}

/// Split cdata defs into (other-global-defs-bin, xclo-defs-bin, updated-loc-map, local-xclo-map)
pub fn xal_split_cdata_defs_loop(defs: Vec<XalStrIntPair>, obj_id: String, has_pfx: bool, clen: i64, loc_map: XalIntMap, xclo_map: XalIntMap, gacc: XalStrList, xacc: XalStrList) -> Vec<Val> {
    if defs.is_none() {
        vec![
            (if gacc.is_none() { "" } else { bytes_concat(reverse(gacc)) }),
            (if xacc.is_none() { "" } else { bytes_concat(reverse(xacc)) }),
            loc_map,
            xclo_map
        ]
    } else {
        let d = head(defs);
        let sym_2 = head(d);
        let off = tail(d);
        if ((off < 0) || (off > clen) || (off >= 536870912) || (clen == 0)) {
            panic!("{}", concat("Object ", obj_id, ": CDATA_DEF ", sym_2, " offset ", off.to_string(), " out of range"));
        } else if al_truthy(&(xal_is_private_sym(sym_2, obj_id, has_pfx))) {
            let code = (2147483648 | (1610612736 | off));
            xal_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, map_put(loc_map, sym_2, code), xclo_map, gacc, xacc)
        } else if ((sym_2.len() >= 5) && al_truthy(&(string_eq_at(sym_2, 0, "xclo:")))) {
            xal_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, loc_map, map_put(xclo_map, sym_2, off), gacc, cons(sym_2, cons(bytes_u32(sym_2.len()), cons(bytes_u32(off), xacc))))
        } else {
            xal_split_cdata_defs_loop(tail(defs), obj_id, has_pfx, clen, loc_map, xclo_map, cons(sym_2, cons(bytes_u32(sym_2.len()), cons(bytes_u32(off), gacc))), xacc)
        }
    }
}

/// Partition .cdata defs into global defs, deferred xclo:* closure defs, and unit-local offset maps.
pub fn xal_split_cdata_defs(defs: Vec<XalStrIntPair>, meta: Vec<Val>, loc_map: XalIntMap) -> Val {
    let r = xal_split_cdata_defs_loop(defs, al_at(meta, 0), al_at(meta, 1), al_at(meta, 2), loc_map, HashMap::new(), None, None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
}

/// Resolve relocations against local target codes or intern external symbol names into dense indices.
pub fn xal_intern_rels_loop(rels: Vec<XalIntStrPair>, loc_map: XalIntMap, smap: XalIntMap, srev: XalStrList, cnt: i64, out: Vec<XalIntPair>) -> Vec<Val> {
    if rels.is_none() {
        vec![reverse(out), smap, srev, cnt]
    } else {
        let r = head(rels);
        let off = head(r);
        let sym_2 = tail(r);
        let lv = loc_map.get(sym_2);
        if al_truthy(&(lv)) {
            xal_intern_rels_loop(tail(rels), loc_map, smap, srev, cnt, cons(cons(off, lv), out))
        } else {
            let sv = smap.get(sym_2);
            if al_truthy(&(sv)) {
                xal_intern_rels_loop(tail(rels), loc_map, smap, srev, cnt, cons(cons(off, sv), out))
            } else {
                xal_intern_rels_loop(tail(rels), loc_map, map_put(smap, sym_2, cnt), cons(sym_2, srev), al_wrap((cnt + 1)), cons(cons(off, cnt), out))
            }
        }
    }
}

/// Intern a section's relocations into local target codes and external symbol table indices.
pub fn xal_intern_rels(rels: Vec<XalIntStrPair>, loc_map: XalIntMap, smap: XalIntMap, srev: XalStrList, cnt: i64) -> Val {
    let r = xal_intern_rels_loop(rels, loc_map, smap, srev, cnt, None);
    (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3))
}

/// Serialize sorted (offset . target_code) relocation pairs into packed 8-byte binary records.
pub fn xal_pack_rel_pairs_loop(rps: Vec<XalIntPair>, acc: XalStrList) -> String {
    if rps.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let p = head(rps);
        xal_pack_rel_pairs_loop(tail(rps), cons(bytes_u32(tail(p)), cons(bytes_u32(head(p)), acc)))
    }
}

/// Sort x86-64 relocations by offset and pack them into the XAO7 binary relocation table.
pub fn xal_pack_rel_pairs(rps: Vec<XalIntPair>) -> String {
    if rps.is_none() {
        ""
    } else {
        xal_pack_rel_pairs_loop(xal_sort_by_car_fx(rps), None)
    }
}

/// Pair each AArch64 relocation with its low 29-bit byte offset so sorting ignores the 3-bit kind tag.
pub fn xal_tag_off29<V>(rps: Vec<(i64, V)>, acc: Vec<(i64, (i64, V))>) -> Vec<(i64, (i64, V))> {
    if rps.is_none() {
        reverse(acc)
    } else {
        let p = head(rps);
        xal_tag_off29(tail(rps), cons(cons((head(p) & 536870911), p), acc))
    }
}

/// Strip temporary 29-bit sort keys after ordering AArch64 relocations by byte offset.
pub fn xal_untag_rel_pairs<V>(tagged: Vec<(i64, V)>, acc: Vec<V>) -> Vec<V> {
    if tagged.is_none() {
        reverse(acc)
    } else {
        xal_untag_rel_pairs(tail(tagged), cons(tail(head(tagged)), acc))
    }
}

/// Sort AArch64 relocations by low-29-bit offset and pack them into the XAO7 relocation table.
pub fn xal_pack_rel_pairs_a64(rps: Vec<XalIntPair>) -> String {
    if rps.is_none() {
        ""
    } else {
        xal_pack_rel_pairs_loop(xal_untag_rel_pairs(xal_sort_by_car_fx(xal_tag_off29(rps, None)), None), None)
    }
}

/// Serialize interned external symbol names into u32-length-prefixed binary records.
pub fn xal_pack_syms_loop(syms: XalStrList, acc: XalStrList) -> String {
    if syms.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let s = head(syms);
        xal_pack_syms_loop(tail(syms), cons(s, cons(bytes_u32(s.len()), acc)))
    }
}

/// Parse an '@cdata+<off>' reference into a validated .cdata byte offset (or nil if sym is not an @cdata+ token).
pub fn xal_parse_cdata_ref(sym_2: String, clen: i64, need: i64) -> Val {
    if ((sym_2.len() >= 7) && al_truthy(&(string_eq_at(sym_2, 0, "@cdata+")))) {
        let (off, ok) = xal_parse_int_slice(sym_2, 7, sym_2.len());
        if (al_truthy(&(ok)) && (off >= 0) && (al_wrap((off + need)) <= clen)) {
            off
        } else {
            panic!("{}", concat("Malformed @cdata offset: ", sym_2));
        }
    } else {
        None
    }
}

/// Pack EXPORT entries, replacing local xclo/cstr symbols (and @cdata+<off> refs) with validated direct .cdata offsets.
pub fn xal_pack_exports_loop(exps: XalVecList, loc_map: XalIntMap, xclo_map: XalIntMap, clen: i64, acc: XalStrList) -> String {
    if exps.is_none() {
        bytes_concat(reverse(acc))
    } else {
        let e = head(exps);
        let fn_ = al_at(e, 0);
        let clo = al_at(e, 1);
        let cstr = al_at(e, 2);
        let ar = al_at(e, 3);
        let a0 = cons(fn_, cons(bytes_u32(fn_.len()), acc));
        let xoff0 = xal_parse_cdata_ref(clo, clen, 16);
        let xoff = (if xoff0.is_none() { xclo_map.get(clo) } else { xoff0 });
        let a1 = (if xoff.is_none() { cons(clo, cons(bytes_u32(clo.len()), cons(bytes_u32(4294967295), a0))) } else { (if ((xoff >= 0) && (al_wrap((xoff + 16)) <= clen)) { cons(bytes_u32(xoff), a0) } else { panic!("{}", concat("Malformed EXPORT local closure offset: ", clo)) }) });
        let coff0 = xal_parse_cdata_ref(cstr, clen, 8);
        let lv = (if coff0.is_none() { loc_map.get(cstr) } else { None });
        if (!coff0.is_none()) {
            xal_pack_exports_loop(tail(exps), loc_map, xclo_map, clen, cons(bytes_u32(ar), cons(bytes_u32(coff0), a1)))
        } else if (al_truthy(&(lv)) && (((lv >> 29) & 3) == 3)) {
            let coff = (lv & 536870911);
            if ((coff >= 0) && (al_wrap((coff + 8)) <= clen)) {
                xal_pack_exports_loop(tail(exps), loc_map, xclo_map, clen, cons(bytes_u32(ar), cons(bytes_u32(coff), a1)))
            } else {
                panic!("{}", concat("Malformed EXPORT local cstring offset: ", cstr));
            }
        } else {
            xal_pack_exports_loop(tail(exps), loc_map, xclo_map, clen, cons(bytes_u32(ar), cons(cstr, cons(bytes_u32(cstr.len()), cons(bytes_u32(4294967295), a1)))))
        }
    }
}

/// Check whether a .text definition list defines '_start', identifying the runtime object.
pub fn xal_has_start_def(defs: Vec<XalStrIntPair>) -> bool {
    if defs.is_none() {
        None
    } else if (caar(defs) == "_start") {
        true
    } else {
        xal_has_start_def(tail(defs))
    }
}

/// Serialize a sorted string->u64 map into packed binary [u32 slen, name, u64 val] entries.
pub fn xal_pack_u64_map_loop(keys: XalStrList, mp: XalIntMap, acc: XalStrList) -> String {
    if keys.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let k = head(keys);
        xal_pack_u64_map_loop(tail(keys), mp, cons(bytes_u64(al_map_get_or(mp, k, 0)), cons(k, cons(bytes_u32(k.len()), acc))))
    }
}

/// Deterministically pack a uniqueness or capability bitmask map into canonical XAO7 binary form.
pub fn xal_pack_u64_map(mp: XalIntMap) -> String {
    let keys = map_keys(mp);
    if keys.is_none() {
        ""
    } else {
        xal_pack_u64_map_loop(xal_sort_str_list(keys), mp, None)
    }
}

/// Tail-recursively unpack [u32 slen, name, u64 val] entries into a HAMT map.
pub fn xal_unpack_u64_map_loop(bin: String, pos: i64, n: i64, mp: XalIntMap) -> XalIntMap {
    if (pos >= n) {
        mp
    } else {
        let (nm, p1) = xal_read_str_at(bin, pos);
        let val = xal_read_u64_at(bin, p1);
        xal_unpack_u64_map_loop(bin, al_wrap((p1 + 8)), n, map_put(mp, nm, val))
    }
}

/// Unpack a binary uniqueness or capability bitmask table from an XAO7 object.
pub fn xal_unpack_u64_map(bin: String) -> XalIntMap {
    if (bin.len() == 0) {
        HashMap::new()
    } else {
        xal_unpack_u64_map_loop(bin, 0, bin.len(), HashMap::new())
    }
}

/// Build a lookup map from every .cdata label to its local byte offset for compact XAO7 BTBL packing.
pub fn xal_build_cdata_off_map(defs: Vec<XalStrIntPair>, mp: XalIntMap) -> XalIntMap {
    if defs.is_none() {
        mp
    } else {
        let d = head(defs);
        xal_build_cdata_off_map(tail(defs), map_put(mp, head(d), tail(d)))
    }
}

/// Pack one BTBL closure or cstring field as a direct .cdata u32 offset (rejecting out-of-bounds local defs) or external symbol name.
pub fn xal_pack_btbl_field(sym_2: String, cmap: XalIntMap, clen: i64, need: i64, acc: XalStrList) -> XalStrList {
    if ((sym_2.len() >= 7) && al_truthy(&(string_eq_at(sym_2, 0, "@cdata+")))) {
        let (off, ok) = xal_parse_int_slice(sym_2, 7, sym_2.len());
        if (al_truthy(&(ok)) && (off >= 0) && (al_wrap((off + need)) <= clen)) {
            cons(bytes_u32(off), acc)
        } else {
            panic!("{}", concat("Malformed BTBL @cdata offset: ", sym_2));
        }
    } else {
        let off = cmap.get(sym_2);
        if (!off.is_none()) {
            if ((off >= 0) && (al_wrap((off + need)) <= clen)) {
                cons(bytes_u32(off), acc)
            } else {
                panic!("{}", concat("Malformed BTBL local .cdata offset: ", sym_2));
            }
        } else {
            cons(sym_2, cons(bytes_u32(sym_2.len()), cons(bytes_u32(4294967295), acc)))
        }
    }
}

/// Pack BTBL (clo . cstr) pairs into compact XAO7 binary records.
pub fn xal_pack_btbl_loop(btbl: Vec<XalStrPair>, cmap: XalIntMap, clen: i64, acc: XalStrList) -> String {
    if btbl.is_none() {
        if acc.is_none() {
            ""
        } else {
            bytes_concat(reverse(acc))
        }
    } else {
        let e = head(btbl);
        let __th_1 = acc;
        let __th_2 = xal_pack_btbl_field(head(e), cmap, clen, 16, __th_1);
        let __th_3 = xal_pack_btbl_field(tail(e), cmap, clen, 1, __th_2);
        xal_pack_btbl_loop(tail(btbl), cmap, clen, __th_3)
    }
}

/// Assemble the 25-slot packed XaoObject vector from raw parsed sections, pre-resolving local relocs, exports, and BTBL.
pub fn xal_build_obj_full(obj_id: String, init_sym: Val, is_rt: bool, text_b: String, text_defs: Vec<XalStrIntPair>, text_rel32: Vec<XalIntStrPair>, gdata_b: String, gdata_defs: Vec<XalStrIntPair>, mdata_b: String, mdata_defs: Vec<XalStrIntPair>, cdata_b: String, cdata_defs: Vec<XalStrIntPair>, cdata_rel64: Vec<XalIntStrPair>, exports: XalVecList, is_a64: bool, btbl: Vec<XalStrPair>, user_text_end: Val) -> Vec<Val> {
    let rt = if al_truthy(&(is_rt)) {
        is_rt
    } else {
        if (obj_id == "_runtime") {
            true
        } else {
            if (obj_id == "rt") {
                true
            } else {
                (if (obj_id == "runtime") { true } else { xal_has_start_def(text_defs) })
            }
        }
    };
    let has_pfx = (if (!al_truthy(&(rt))) { xal_obj_has_local_pfx(obj_id) } else { None });
    let clen = cdata_b.len();
    let cmap = if btbl.is_none() {
        HashMap::new()
    } else {
        xal_build_cdata_off_map(cdata_defs, HashMap::new())
    };
    xal_binds((td_bin(lm1)(xal_split_defs(text_defs, obj_id, has_pfx, 0, text_b.len(), HashMap::new(), xal_body_name_closures(cdata_defs, HashMap::new()))))(
        gd_bin(lm2)(xal_split_defs(gdata_defs, obj_id, has_pfx, 1, gdata_b.len(), lm1, None)),
        md_bin(lm3)(xal_split_defs(mdata_defs, obj_id, has_pfx, 2, mdata_b.len(), lm2, None)),
        (cd_bin(xc_bin, lm4, xclo_map))(xal_split_cdata_defs(cdata_defs, vec![obj_id, has_pfx, clen], lm3)),
        (tr_idx(smap1, srev1, cnt1))(xal_intern_rels(text_rel32, lm4, HashMap::new(), None, 0)),
        (cr_idx(_smap2, srev2, _cnt2))(xal_intern_rels(cdata_rel64, lm4, smap1, srev1, cnt1))
    ), vec![
        obj_id,
        init_sym,
        rt,
        text_b,
        gdata_b,
        mdata_b,
        cdata_b,
        td_bin,
        gd_bin,
        md_bin,
        cd_bin,
        (if al_truthy(&(is_a64)) { xal_pack_rel_pairs_a64(tr_idx) } else { xal_pack_rel_pairs(tr_idx) }),
        xal_pack_rel_pairs(cr_idx),
        (if srev2.is_none() { "" } else { xal_pack_syms_loop(reverse(srev2), None) }),
        (if exports.is_none() { "" } else { xal_pack_exports_loop(exports, lm4, xclo_map, clen, None) }),
        xc_bin,
        "",
        "",
        "",
        "",
        None,
        None,
        (if al_truthy(&(is_a64)) { true } else { None }),
        (if btbl.is_none() { "" } else { xal_pack_btbl_loop(btbl, cmap, clen, None) }),
        user_text_end,
        "",
        ""
    ])
}

/// Assemble a 25-slot packed XaoObject vector with no BTBL or user-text-end metadata.
pub fn xal_build_obj_arch(obj_id: String, init_sym: Val, is_rt: bool, text_b: String, text_defs: Vec<XalStrIntPair>, text_rel32: Vec<XalIntStrPair>, gdata_b: String, gdata_defs: Vec<XalStrIntPair>, mdata_b: String, mdata_defs: Vec<XalStrIntPair>, cdata_b: String, cdata_defs: Vec<XalStrIntPair>, cdata_rel64: Vec<XalIntStrPair>, exports: XalVecList, is_a64: bool) -> Vec<Val> {
    xal_build_obj_full(obj_id, init_sym, is_rt, text_b, text_defs, text_rel32, gdata_b, gdata_defs, mdata_b, mdata_defs, cdata_b, cdata_defs, cdata_rel64, exports, is_a64, None, None)
}

/// Assemble an x86-64 XaoObject vector from raw parsed XAO1 sections.
pub fn xal_build_obj(obj_id: String, init_sym: Val, is_rt: bool, text_b: String, text_defs: Vec<XalStrIntPair>, text_rel32: Vec<XalIntStrPair>, gdata_b: String, gdata_defs: Vec<XalStrIntPair>, mdata_b: String, mdata_defs: Vec<XalStrIntPair>, cdata_b: String, cdata_defs: Vec<XalStrIntPair>, cdata_rel64: Vec<XalIntStrPair>, exports: XalVecList) -> Vec<Val> {
    xal_build_obj_full(obj_id, init_sym, is_rt, text_b, text_defs, text_rel32, gdata_b, gdata_defs, mdata_b, mdata_defs, cdata_b, cdata_defs, cdata_rel64, exports, None, None, None)
}

/// XAO7 wire section names in header order (the section bytes follow the 92-byte header in the same order).
// local
fn xal_xao7_sec_names() -> XalStrList {
    vec![
        "obj_id",
        "init_sym",
        "text",
        "gdata",
        "mdata",
        "cdata",
        "text_defs",
        "gdata_defs",
        "mdata_defs",
        "cdata_defs",
        "text_rel32",
        "cdata_rel64",
        "rel_syms",
        "exports",
        "xclo_defs",
        "uexp",
        "uchk",
        "cexp",
        "cchk",
        "btbl"
    ]
}

/// Collect slots [i, end) of v in order in front of tail.
// local
fn xal_vec_slots(v: Vec<Val>, i: i64, end: i64, tail_2: Val) -> Vec<Val> {
    if (i >= end) {
        tail_2
    } else {
        xal_vec_slots(v, i, al_wrap((end - 1)), cons(al_at(v, al_wrap((end - 1))), tail_2))
    }
}

/// Prepend the u32 length word of every section (in reverse order) to acc.
// local
fn xal_u32_lens_rev(xs: XalStrList, acc: XalStrList) -> XalStrList {
    if xs.is_none() {
        acc
    } else {
        xal_u32_lens_rev(tail(xs), cons(bytes_u32(head(xs).len()), acc))
    }
}

/// XAO2 (wire magic "XAO7" with pre-resolved local relocs, local export clo/cstr offsets, lazy xclo defs, !unique & effect cap tables, arch flag, BTBL & user_text_end)
pub fn xal_encode_xao2(obj: Vec<Val>) -> String {
    let init_sym = al_at(obj, 1);
    let is_a64 = al_vec_get_or(obj, 22, None);
    let flags = ((if al_truthy(&(al_at(obj, 2))) { 1 } else { 0 }) | ((if al_truthy(&(init_sym)) { 2 } else { 0 }) | ((if al_truthy(&(al_at(obj, 20))) { 4 } else { 0 }) | ((if al_truthy(&(al_at(obj, 21))) { 8 } else { 0 }) | (if al_truthy(&(is_a64)) { 16 } else { 0 })))));
    let secs = cons(
        al_at(obj, 0),
        cons(
            (if al_truthy(&(init_sym)) { init_sym } else { "" }),
            xal_vec_slots(obj, 3, 20, vec![xal_obj_btbl(obj)])
        )
    );
    let ute = (if (obj.len() > 24) { al_at(obj, 24) } else { None });
    let ute_u32 = (if ute.is_none() { 4294967295 } else { ute });
    let be = xal_t18c_obj_bexp(obj);
    let bc = xal_t18c_obj_bchk(obj);
    let is8 = ((be.len() > 0) || (bc.len() > 0));
    let secs8 = (if al_truthy(&(is8)) { xal_rev_append(reverse(secs), vec![be, bc]) } else { secs });
    bytes_concat(
        cons(
            (if al_truthy(&(is8)) { "XAO8" } else { "XAO7" }),
            cons(
                bytes_u32(flags),
                xal_rev_append(xal_u32_lens_rev(secs8, None), cons(bytes_u32(ute_u32), secs8))
            )
        )
    )
}

/// Return the next packed BTBL/EXPORT field offset, or -1 for truncated or out-of-bounds data.
pub fn xal_btbl_field_end(bin: String, pos: i64, n: i64, clen: i64, need: i64) -> i64 {
    let p1 = al_wrap((pos + 4));
    if (p1 > n) {
        -1
    } else {
        let off = bytes_u32_at(bin, pos);
        if (off == 4294967295) {
            let p2 = al_wrap((p1 + 4));
            if (p2 > n) {
                -1
            } else {
                let slen = bytes_u32_at(bin, p1);
                if ((slen > 268435456) || (slen > al_wrap((n - p2)))) {
                    -1
                } else {
                    al_wrap((p2 + slen))
                }
            }
        } else if (al_wrap((off + need)) <= clen) {
            p1
        } else {
            -1
        }
    }
}

/// Validate packed BTBL framing and local .cdata bounds before exposing an XAO7 payload.
pub fn xal_validate_btbl_bin(bin: String, pos: i64, n: i64, clen: i64) -> bool {
    if (pos == n) {
        true
    } else if (al_wrap((pos + 8)) > n) {
        None
    } else {
        let clo = bytes_u32_at(bin, pos);
        let name = bytes_u32_at(bin, al_wrap((pos + 4)));
        if ((!(clo == 4294967295)) && (!(name == 4294967295))) {
            if (al_wrap((clo + 16)) <= clen) {
                (if (name < clen) { xal_validate_btbl_bin(bin, al_wrap((pos + 8)), n, clen) } else { None })
            } else {
                None
            }
        } else {
            let p1 = xal_btbl_field_end(bin, pos, n, clen, 16);
            if (p1 < 0) {
                None
            } else {
                let p2 = xal_btbl_field_end(bin, p1, n, clen, 1);
                (if (p2 >= 0) { xal_validate_btbl_bin(bin, p2, n, clen) } else { None })
            }
        }
    }
}

/// Accept only CAP_CHECKED masks built from defined capability bits (0..9 = 1023) plus optional verified
/// effect-poly closure bit 16, which is meaningless without a non-zero capability mask. BigInt-safe range
/// guards run first so a forged 64-bit word can never reach `fxand`.
pub fn xal_cchk_mask_valid_p(v: Val) -> bool {
    (
        (v >= 0) &&
        ((v <= 131071) && (((v & 66559) == v) && (((v & 65536) == 0) || ((v & 1023) > 0))))
    )
}

/// Walk a packed CAP_CHECKED section ([u32 slen, name, u64 cmask]*) rejecting bad framing, a non-zero mask
/// high word, and any mask bit the linker never validated, so a stale or forged .xao2 cannot smuggle one in.
pub fn xal_validate_cchk_bin(bin: String, pos: i64, end: i64) -> bool {
    if (pos >= end) {
        (pos == end)
    } else if (al_wrap((pos + 4)) > end) {
        None
    } else {
        let slen = bytes_u32_at(bin, pos);
        if ((slen > 268435456) || (slen > al_wrap((end - al_wrap((pos + 4)))))) {
            None
        } else {
            let vpos = al_wrap((al_wrap((pos + 4)) + slen));
            let npos = al_wrap((vpos + 8));
            if (npos > end) {
                None
            } else {
                if (bytes_u32_at(bin, al_wrap((vpos + 4))) == 0) {
                    if al_truthy(&(xal_cchk_mask_valid_p(bytes_u32_at(bin, vpos)))) {
                        xal_validate_cchk_bin(bin, npos, end)
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Bound-check each u32 section length of the XAO7 header from hpos, returning the 21 section start offsets
/// p0..p20 (p20 is the end of the last section) as a vector.
// local
fn xal_xao7_bounds(raw: String, names: XalStrList, hpos: i64, pos: i64, acc: XalIntList) -> Vec<Val> {
    if names.is_none() {
        apply(vec, reverse(cons(pos, acc)))
    } else {
        xal_xao7_bounds(raw, tail(names), al_wrap((hpos + 4)), al_wrap((pos + xal_check_sec_len(bytes_u32_at(raw, hpos), head(names)))), cons(pos, acc))
    }
}

/// Slice XAO7 sections [i, end) out of raw by their start offsets pv, in order, in front of tail.
// local
fn xal_xao7_slices(raw: String, pv: Vec<Val>, i: i64, end: i64, tail_2: Val) -> Vec<Val> {
    if (i >= end) {
        tail_2
    } else {
        xal_xao7_slices(raw, pv, i, al_wrap((end - 1)), cons(xal_slice_opt(raw, al_at(pv, al_wrap((end - 1))), al_at(pv, end)), tail_2))
    }
}

/// Validate packed `[u32 off, u32 slen, sym]*` definition table framing and optional max-offset bound (`max-off < 0` skips).
// local
fn xal_validate_defs_bin(bin: String, pos: i64, end: i64, max_off: i64) -> bool {
    if (pos >= end) {
        (pos == end)
    } else if (al_wrap((pos + 8)) > end) {
        None
    } else {
        let off = bytes_u32_at(bin, pos);
        let slen = bytes_u32_at(bin, al_wrap((pos + 4)));
        if (((max_off >= 0) && (off > max_off)) ||
            (slen > 268435456) ||
            (slen > al_wrap((end - al_wrap((pos + 8)))))) {
            None
        } else {
            xal_validate_defs_bin(bin, al_wrap((al_wrap((pos + 8)) + slen)), end, max_off)
        }
    }
}

/// Validate packed `[u32 slen, sym]*` string table framing (`rel_syms`), returning entry count or -1 if malformed.
// local
fn xal_count_syms_bin(bin: String, pos: i64, end: i64, cnt: i64) -> i64 {
    if (pos >= end) {
        if (pos == end) {
            cnt
        } else {
            -1
        }
    } else if (al_wrap((pos + 4)) > end) {
        -1
    } else {
        let slen = bytes_u32_at(bin, pos);
        if ((slen > 268435456) || (slen > al_wrap((end - al_wrap((pos + 4)))))) {
            -1
        } else {
            xal_count_syms_bin(bin, al_wrap((al_wrap((pos + 4)) + slen)), end, al_wrap((cnt + 1)))
        }
    }
}

/// Validate packed EXPORT records (`[u32 fnlen, fn, clo-field, cstr-field, u32 arity]*`) and local .cdata bounds.
// local
fn xal_validate_exports_bin(bin: String, pos: i64, end: i64, clen: i64) -> bool {
    if (pos >= end) {
        (pos == end)
    } else if (al_wrap((pos + 4)) > end) {
        None
    } else {
        let fnlen = bytes_u32_at(bin, pos);
        if ((fnlen > 268435456) || (fnlen > al_wrap((end - al_wrap((pos + 4)))))) {
            None
        } else {
            let p1 = al_wrap((al_wrap((pos + 4)) + fnlen));
            let p2 = xal_btbl_field_end(bin, p1, end, clen, 16);
            if (p2 < 0) {
                None
            } else {
                let p3 = xal_btbl_field_end(bin, p2, end, clen, 8);
                if (p3 >= 0) {
                    if (al_wrap((p3 + 4)) <= end) {
                        xal_validate_exports_bin(bin, al_wrap((p3 + 4)), end, clen)
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Validate packed relocation records (`[u32 off, u32 tc]*`): patch site bounds, local section bounds, and ext sym index.
// local
fn xal_validate_rels_bin(bin: String, pos: i64, end: i64, sec_lens: Vec<i64>, nsyms: i64, is_text: bool, is_a64: bool) -> bool {
    if (pos >= end) {
        (pos == end)
    } else if (al_wrap((pos + 8)) > end) {
        None
    } else {
        let raw_off = bytes_u32_at(bin, pos);
        let tc = bytes_u32_at(bin, al_wrap((pos + 4)));
        let site_ok = (if (al_truthy(&(is_text)) && al_truthy(&(is_a64))) { {
            let kind = (raw_off >> 29);
            let off = (raw_off & 536870911);
            let sz = (if (kind >= 2) { 8 } else { 4 });
            (
                (kind <= 3) &&
                (((kind == 3) || ((off & 3) == 0)) && (al_wrap((off + sz)) <= al_at(sec_lens, 0)))
            )
        } } else { (if al_truthy(&(is_text)) { (al_wrap((raw_off + 4)) <= al_at(sec_lens, 0)) } else { (al_wrap((raw_off + 8)) <= al_at(sec_lens, 3)) }) });
        let tgt_ok = if (tc >= 2147483648) {
            ((tc & 536870911) <= al_at(sec_lens, ((tc >> 29) & 3)))
        } else {
            (tc < nsyms)
        };
        if al_truthy(&(site_ok)) {
            if al_truthy(&(tgt_ok)) {
                xal_validate_rels_bin(bin, al_wrap((pos + 8)), end, sec_lens, nsyms, is_text, is_a64)
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Validate packed `[u32 slen, name, u64 val]*` metadata table framing (`uexp`, `uchk`, `cexp`).
// local
fn xal_validate_u64_tbl_bin(bin: String, pos: i64, end: i64) -> bool {
    if (pos >= end) {
        (pos == end)
    } else if (al_wrap((pos + 4)) > end) {
        None
    } else {
        let slen = bytes_u32_at(bin, pos);
        if ((slen > 268435456) || (al_wrap((slen + 8)) > al_wrap((end - al_wrap((pos + 4)))))) {
            None
        } else {
            xal_validate_u64_tbl_bin(bin, al_wrap((al_wrap((pos + 12)) + slen)), end)
        }
    }
}

/// Validate XAO7 / XAO8 magic, section lengths, user_text_end, and alignment, and slice a cached binary into a 27-slot
/// XaoObject. An `XAO8` object (Wave-T18) carries two more sections, the borrow masks `bexp` / `bchk` (slots 25 and
/// 26); an `XAO7` object decodes with both empty.
pub fn xal_decode_xao2(raw: String) -> Val {
    let n = raw.len();
    let is8 = xal_t18c_xao8_p(raw);
    let hdr = (if al_truthy(&(is8)) { 100 } else { 92 });
    let last = (if al_truthy(&(is8)) { 22 } else { 20 });
    if ((n < hdr) || (!(al_truthy(&(is8)) || al_truthy(&(string_eq_at(raw, 0, "XAO7")))))) {
        panic!("{}", "Invalid XAO7 magic or truncated header");
    } else {
        let flags = bytes_u32_at(raw, 4);
        let is_a64 = (!((flags & 16) == 0));
        let pv = xal_xao7_bounds(raw, (if al_truthy(&(is8)) { xal_t18c_xao8_sec_names() } else { xal_xao7_sec_names() }), 8, hdr, None);
        let l_id = al_wrap((al_at(pv, 1) - al_at(pv, 0)));
        let l_tb = al_wrap((al_at(pv, 3) - al_at(pv, 2)));
        let l_gb = al_wrap((al_at(pv, 4) - al_at(pv, 3)));
        let l_mb = al_wrap((al_at(pv, 5) - al_at(pv, 4)));
        let l_cb = al_wrap((al_at(pv, 6) - al_at(pv, 5)));
        let l_tr = al_wrap((al_at(pv, 11) - al_at(pv, 10)));
        let l_cr = al_wrap((al_at(pv, 12) - al_at(pv, 11)));
        let ute_raw = bytes_u32_at(raw, al_wrap((hdr - 4)));
        let ute = (if (ute_raw == 4294967295) { None } else { ute_raw });
        let nsyms = if (al_at(pv, last) == n) {
            xal_count_syms_bin(raw, al_at(pv, 12), al_at(pv, 13), 0)
        } else {
            -1
        };
        let sec_lens = vec![l_tb, l_gb, l_mb, l_cb];
        if (!((flags & -32) == 0)) {
            panic!("{}", "Malformed XAO7 flags");
        } else if (l_id == 0) {
            panic!("{}", "Malformed XAO7 empty obj_id");
        } else if (al_truthy(&(is_a64)) && (!((l_tb & 3) == 0))) {
            panic!("{}", "Malformed XAO7 AArch64 .text length (not a multiple of 4)");
        } else if ((!((l_tr & 7) == 0)) || (!((l_cr & 7) == 0))) {
            panic!("{}", "Malformed XAO7 relocation table length");
        } else if (!(al_at(pv, last) == n)) {
            panic!("{}", "Corrupted XAO7 payload length mismatch");
        } else if ((!ute.is_none()) &&
            ((ute < 0) || (ute > l_tb) || (al_truthy(&(is_a64)) && (!((ute & 3) == 0))))) {
            panic!("{}", "Malformed XAO7 user_text_end");
        } else if (!((nsyms >= 0) &&
            al_truthy(&(xal_validate_defs_bin(raw, al_at(pv, 6), al_at(pv, 7), l_tb))) &&
            al_truthy(&(xal_validate_defs_bin(raw, al_at(pv, 7), al_at(pv, 8), l_gb))) &&
            al_truthy(&(xal_validate_defs_bin(raw, al_at(pv, 8), al_at(pv, 9), l_mb))) &&
            al_truthy(&(xal_validate_defs_bin(raw, al_at(pv, 9), al_at(pv, 10), l_cb))) &&
            al_truthy(&(xal_validate_rels_bin(raw, al_at(pv, 10), al_at(pv, 11), sec_lens, nsyms, true, is_a64))) &&
            al_truthy(&(xal_validate_rels_bin(raw, al_at(pv, 11), al_at(pv, 12), sec_lens, nsyms, None, is_a64))) &&
            al_truthy(&(xal_validate_exports_bin(raw, al_at(pv, 13), al_at(pv, 14), l_cb))) &&
            al_truthy(&(if (al_at(pv, 14) == al_at(pv, 15)) {
                true
            } else {
                if (l_cb >= 16) {
                    xal_validate_defs_bin(raw, al_at(pv, 14), al_at(pv, 15), al_wrap((l_cb - 16)))
                } else {
                    None
                }
            })) &&
            al_truthy(&(xal_validate_u64_tbl_bin(raw, al_at(pv, 15), al_at(pv, 16)))) &&
            al_truthy(&(xal_validate_u64_tbl_bin(raw, al_at(pv, 16), al_at(pv, 17)))) &&
            al_truthy(&(xal_validate_u64_tbl_bin(raw, al_at(pv, 17), al_at(pv, 18)))))) {
            panic!("{}", "Malformed XAO7 packed symbol or metadata table");
        } else if (!(al_truthy(&(xal_validate_cchk_bin(raw, al_at(pv, 18), al_at(pv, 19)))))) {
            panic!("{}", "Malformed XAO7 cchk section");
        } else if (!(al_truthy(&(xal_validate_btbl_bin(raw, al_at(pv, 19), al_at(pv, 20), l_cb))))) {
            panic!("{}", "Malformed XAO7 btbl section");
        } else if (al_truthy(&(is8)) && (!(al_truthy(&(xal_t18c_bor_secs_ok(raw, pv)))))) {
            panic!("{}", "Malformed XAO8 borrow-mask section");
        } else {
            (apply(vec, cons(
                xal_slice_opt(raw, al_at(pv, 0), al_at(pv, 1)),
                cons(
                    (if ((flags & 2) == 0) { None } else { xal_slice_opt(raw, al_at(pv, 1), al_at(pv, 2)) }),
                    cons(
                        (!((flags & 1) == 0)),
                        xal_xao7_slices(raw, pv, 2, 19, vec![
                            (!((flags & 4) == 0)),
                            (!((flags & 8) == 0)),
                            is_a64,
                            xal_slice_opt(raw, al_at(pv, 19), al_at(pv, 20)),
                            ute,
                            (if al_truthy(&(is8)) { xal_slice_opt(raw, al_at(pv, 20), al_at(pv, 21)) } else { "" }),
                            (if al_truthy(&(is8)) { xal_slice_opt(raw, al_at(pv, 21), al_at(pv, 22)) } else { "" })
                        ])
                    )
                )
            )), None)
        }
    }
}

/// Decode an XAO7 binary payload, converting decoder errors into `(values nil err)` instead of raising.
// !caps: !try
pub fn xal_decode_xao2_safe(raw: String) -> Val {
    let r = xa_try(
        (|| {
            let (o, e) = xal_decode_xao2(raw);
            cons(o, e)
        })
    );
    if al_eq(al_at(r, 0), sym("ok")) {
        (head(al_at(r, 1)), tail(al_at(r, 1)))
    } else {
        (None, (al_at(r, 1)).to_string())
    }
}

/// Authenticate a cached .xao2 file via HMAC-SHA256 and decode its XAO7 payload.
// !caps: (!fs-ro !try)
pub fn xal_load_xao2_file(key: String, path: String) -> Val {
    let raw = xal_read_authentic(key, path);
    if raw.is_none() {
        (None, concat("Missing or unauthenticated XAO2 cache file: ", path))
    } else {
        xal_decode_xao2_safe(raw)
    }
}

/// XAO1 ASCII Serializer (canonical format matching xa_xao_builder)
/// Unpack length-prefixed external relocation symbol strings into a 2-level 256-way vector.
pub fn xal_unpack_syms_v256_loop(bin: String, pos: i64, n: i64, acc: XalStrList) -> XalStrV256 {
    if (pos >= n) {
        xal_list_to_v256(reverse(acc))
    } else {
        let (s, npos) = xal_read_str_at(bin, pos);
        xal_unpack_syms_v256_loop(bin, npos, n, cons(s, acc))
    }
}

/// Build an O(1) 256-way symbol lookup vector from an XAO7 object's rel-syms binary.
pub fn xal_unpack_syms_v256(bin: String) -> XalStrV256 {
    xal_unpack_syms_v256_loop(bin, 0, bin.len(), None)
}

/// XAO1 name escaping (see xa-xao-esc in src/xa_comp_mod_xao.aln): \\ \s \t \n \r for backslash/space/TAB/LF/CR, \e for "".
/// Map a special byte (backslash, space, tab, LF, CR) to its XAO1 ASCII escape sequence.
pub fn xal_esc_rep(c: i64) -> Val {
    if (c == 92) {
        "\\\\"
    } else if (c == 32) {
        "\\s"
    } else if (c == 9) {
        "\\t"
    } else if (c == 10) {
        "\\n"
    } else if (c == 13) {
        "\\r"
    } else {
        None
    }
}

/// Tail-recursively escape special characters in a symbol name for XAO1 ASCII serialization.
pub fn xal_esc_loop(s: String, i: i64, n: i64, start: i64, acc: XalStrList) -> String {
    if (i >= n) {
        bytes_concat(reverse(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    } else {
        let r = xal_esc_rep(al_at(s, i));
        if r.is_none() {
            xal_esc_loop(s, al_wrap((i + 1)), n, start, acc)
        } else {
            xal_esc_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), cons(r, cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    }
}

/// Escape an arbitrary symbol name into a single whitespace-free XAO1 ASCII token (empty -> \e).
pub fn xal_esc(s: String) -> String {
    if (s.len() == 0) {
        "\\e"
    } else {
        xal_esc_loop(s, 0, s.len(), 0, None)
    }
}

/// Reverse of xal-esc on text[a,b): returns the name, or nil when the token holds a malformed escape.
pub fn xal_unesc_loop(s: String, i: i64, b: i64, start: i64, acc: XalStrList) -> Val {
    if (i >= b) {
        bytes_concat(reverse(cons((&s[start..b] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
    } else if (!(al_at(s, i) == 92)) {
        xal_unesc_loop(s, al_wrap((i + 1)), b, start, acc)
    } else if (al_wrap((i + 1)) >= b) {
        None
    } else {
        let c = al_at(s, al_wrap((i + 1)));
        let rep = (if (c == 92) { "\\" } else { (if (c == 115) { " " } else { (if (c == 116) { "\t" } else { (if (c == 110) { "\n" } else { (if (c == 114) { "\r" } else { None }) }) }) }) });
        if rep.is_none() {
            None
        } else {
            xal_unesc_loop(s, al_wrap((i + 2)), b, al_wrap((i + 2)), cons(rep, cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    }
}

/// Unescape an XAO1 symbol token slice (decoding \e to empty string), returning nil on malformed escapes.
pub fn xal_unesc_slice(s: String, a: i64, b: i64) -> Val {
    if ((al_wrap((b - a)) == 2) && (al_at(s, a) == 92) && (al_at(s, al_wrap((a + 1))) == 101)) {
        ""
    } else {
        xal_unesc_loop(s, a, b, a, None)
    }
}

/// Serialize packed binary section definitions into XAO1 '<TAG> <sym> <off>' lines.
pub fn xal_ser_defs_loop(tag: String, bin: String, pos: i64, n: i64, acc: XalStrList) -> XalStrList {
    if (pos >= n) {
        acc
    } else {
        let off = xal_read_u32_at(bin, pos);
        let slen = xal_read_u32_at(bin, al_wrap((pos + 4)));
        let s0 = al_wrap((pos + 8));
        let sym_2 = xal_read_slice_at(bin, s0, slen, "def sym");
        let s1 = al_wrap((s0 + slen));
        let ln = bytes_concat(vec![tag, " ", xal_esc(sym_2), " ", off.to_string(), "\n"]);
        xal_ser_defs_loop(tag, bin, s1, n, cons(ln, acc))
    }
}

/// Serialize packed x86-64 relocations into XAO1 '<TAG> <off> <sym>' lines.
pub fn xal_ser_rels_loop(tag: String, bin: String, pos: i64, n: i64, sv256: XalStrV256, acc: XalStrList) -> XalStrList {
    if (pos >= n) {
        acc
    } else {
        let off = xal_read_u32_at(bin, pos);
        let idx = xal_read_u32_at(bin, al_wrap((pos + 4)));
        let sym_2 = xal_v256_ref(sv256, idx);
        let ln = bytes_concat(vec![tag, " ", off.to_string(), " ", xal_esc(sym_2), "\n"]);
        xal_ser_rels_loop(tag, bin, al_wrap((pos + 8)), n, sv256, cons(ln, acc))
    }
}

/// Read an EXPORT closure/cstring field as either an external symbol name or '@cdata+<off>'.
pub fn xal_read_exp_field_str(bin: String, pos: i64) -> Val {
    let off = xal_read_u32_at(bin, pos);
    if (off == 4294967295) {
        xal_read_str_at(bin, al_wrap((pos + 4)))
    } else {
        (concat("@cdata+", off.to_string()), al_wrap((pos + 4)))
    }
}

/// Serialize packed binary EXPORT records into XAO1 ASCII lines.
pub fn xal_ser_exports_loop(bin: String, pos: i64, n: i64, acc: XalStrList) -> XalStrList {
    if (pos >= n) {
        acc
    } else {
        xal_binds((fn_(p1)(xal_read_str_at(bin, pos)))(
            clo(p2)(xal_read_exp_field_str(bin, p1)),
            cstr(p3)(xal_read_exp_field_str(bin, p2))
        ), {
            let ar = xal_u32_to_i32(xal_read_u32_at(bin, p3));
            let ln = bytes_concat(vec!["EXPORT ", xal_esc(fn_), " ", xal_esc(clo), " ", xal_esc(cstr), " ", ar.to_string(), "\n"]);
            xal_ser_exports_loop(bin, al_wrap((p3 + 4)), n, cons(ln, acc))
        })
    }
}

/// Serialize packed binary BTBL records into XAO1 'BTBL <clo> <cstr>' lines.
pub fn xal_ser_btbl_loop(bin: String, pos: i64, n: i64, acc: XalStrList) -> XalStrList {
    if (pos >= n) {
        acc
    } else {
        let (clo, p1) = xal_read_exp_field_str(bin, pos);
        let (cstr, p2) = xal_read_exp_field_str(bin, p1);
        let ln = bytes_concat(vec!["BTBL ", xal_esc(clo), " ", xal_esc(cstr), "\n"]);
        xal_ser_btbl_loop(bin, p2, n, cons(ln, acc))
    }
}

/// Serialize packed uniqueness/capability u64 mask tables into XAO1 ASCII lines.
pub fn xal_ser_uniq_lines_loop(tag: String, bin: String, pos: i64, n: i64, acc: XalStrList) -> XalStrList {
    if (pos >= n) {
        acc
    } else {
        let (nm, p1) = xal_read_str_at(bin, pos);
        let um = xal_read_u64_at(bin, p1);
        let ln = bytes_concat(vec![tag, " ", xal_esc(nm), " ", um.to_string(), "\n"]);
        xal_ser_uniq_lines_loop(tag, bin, al_wrap((p1 + 8)), n, cons(ln, acc))
    }
}

/// Map an AArch64 3-bit relocation kind (0..3) to its XAO1 directive name.
pub fn xal_a64_rel_tag(kind: i64) -> String {
    match kind {
        0 => {
            "TEXT_REL_A64_CALL26"
        }
        1 => {
            "TEXT_REL_A64_JUMP26"
        }
        2 => {
            "TEXT_REL_A64_ADR21"
        }
        3 => {
            "TEXT_REL_A64_ABS64"
        }
        _ => {
            panic!("{}", "Invalid AArch64 relocation kind");
        }
    }
}

/// Serialize packed AArch64 relocations (unpacking kind and 29-bit offset) into XAO1 ASCII lines.
pub fn xal_ser_a64_rels_loop(bin: String, pos: i64, n: i64, sv256: XalStrV256, acc: XalStrList) -> XalStrList {
    if (pos >= n) {
        acc
    } else {
        let raw_off = xal_read_u32_at(bin, pos);
        let kind = ((raw_off >> 29) & 7);
        let off = (raw_off & 536870911);
        let idx = xal_read_u32_at(bin, al_wrap((pos + 4)));
        let sym_2 = xal_v256_ref(sv256, idx);
        let tag = xal_a64_rel_tag(kind);
        let ln = bytes_concat(vec![tag, " ", off.to_string(), " ", xal_esc(sym_2), "\n"]);
        xal_ser_a64_rels_loop(bin, al_wrap((pos + 8)), n, sv256, cons(ln, acc))
    }
}

/// Serialize an in-memory XaoObject back into canonical XAO1 ASCII format.
pub fn xal_serialize_xao1(obj: Vec<Val>) -> String {
    let obj_id = al_at(obj, 0);
    let init_sym = al_at(obj, 1);
    let tb = al_at(obj, 3);
    let gb = al_at(obj, 4);
    let mb = al_at(obj, 5);
    let cb = al_at(obj, 6);
    let td = al_at(obj, 7);
    let gd = al_at(obj, 8);
    let md = al_at(obj, 9);
    let cd = al_at(obj, 10);
    let tr = al_at(obj, 11);
    let cr = al_at(obj, 12);
    let sv = xal_unpack_syms_v256(al_at(obj, 13));
    let ex = al_at(obj, 14);
    let xc = al_at(obj, 15);
    let ue = al_at(obj, 16);
    let uc = al_at(obj, 17);
    let ce = al_at(obj, 18);
    let cc = al_at(obj, 19);
    let ee = al_at(obj, 20);
    let pi = al_at(obj, 21);
    let is_a64 = al_vec_get_or(obj, 22, None);
    let bt = xal_obj_btbl(obj);
    let ute = (if (obj.len() > 24) { al_at(obj, 24) } else { None });
    let a0 = vec![concat("XAO1 ", obj_id, "\n")];
    let a0a = (if al_truthy(&(is_a64)) { cons("ARCH aarch64\n", a0) } else { a0 });
    let a1 = cons(concat("INIT ", (if al_truthy(&(init_sym)) { init_sym } else { "NONE" }), "\n"), a0a);
    let a2 = cons(concat("TEXT_LEN ", tb.len().to_string(), "\n"), a1);
    let a3 = cons(concat("TEXT_HEX ", xal_hex_encode(tb), "\n"), a2);
    let a4 = xal_ser_defs_loop("TEXT_DEF", td, 0, td.len(), a3);
    let a5 = if al_truthy(&(is_a64)) {
        xal_ser_a64_rels_loop(tr, 0, tr.len(), sv, a4)
    } else {
        xal_ser_rels_loop("TEXT_REL32", tr, 0, tr.len(), sv, a4)
    };
    let a6 = cons(concat("GDATA_LEN ", gb.len().to_string(), "\n"), a5);
    let a7 = cons(concat("GDATA_HEX ", xal_hex_encode(gb), "\n"), a6);
    let a8 = xal_ser_defs_loop("GDATA_DEF", gd, 0, gd.len(), a7);
    let a9 = if ((mb.len() > 0) || (md.len() > 0)) {
        {
            let __th_1 = a8;
            let __th_2 = cons(concat("MDATA_LEN ", mb.len().to_string(), "\n"), __th_1);
            let __th_3 = cons(concat("MDATA_HEX ", xal_hex_encode(mb), "\n"), __th_2);
            xal_ser_defs_loop("MDATA_DEF", md, 0, md.len(), __th_3)
        }
    } else {
        a8
    };
    let a10 = cons(concat("CDATA_LEN ", cb.len().to_string(), "\n"), a9);
    let a11 = cons(concat("CDATA_HEX ", xal_hex_encode(cb), "\n"), a10);
    let a12 = xal_ser_defs_loop("CDATA_DEF", cd, 0, cd.len(), a11);
    let a12b = xal_ser_defs_loop("CDATA_DEF", xc, 0, xc.len(), a12);
    let a13 = xal_ser_rels_loop("CDATA_REL64", cr, 0, cr.len(), sv, a12b);
    let a14 = xal_ser_exports_loop(ex, 0, ex.len(), a13);
    let a14b = xal_ser_btbl_loop(bt, 0, bt.len(), a14);
    let a14t = (if ute.is_none() { a14b } else { cons(concat("USER_TEXT_END ", ute.to_string(), "\n"), a14b) });
    let a14u = xal_ser_uniq_lines_loop("UNIQ_EXPORT", ue, 0, ue.len(), a14t);
    let a14c0 = xal_ser_uniq_lines_loop("UNIQ_CHECKED", uc, 0, uc.len(), a14u);
    let a14bx = xal_ser_uniq_lines_loop("UNIQ_BORROW", xal_t18c_obj_bexp(obj), 0, xal_t18c_obj_bexp(obj).len(), a14c0);
    let a14c = xal_ser_uniq_lines_loop("UNIQ_BORROW_CHECKED", xal_t18c_obj_bchk(obj), 0, xal_t18c_obj_bchk(obj).len(), a14bx);
    let a14ce = xal_ser_uniq_lines_loop("CAP_EXPORT", ce, 0, ce.len(), a14c);
    let a14cc = xal_ser_uniq_lines_loop("CAP_CHECKED", cc, 0, cc.len(), a14ce);
    let a14ee = (if al_truthy(&(ee)) { cons("EFF_ESCAPE 1\n", a14cc) } else { a14cc });
    let __th_1 = (if al_truthy(&(pi)) { cons("PURE_IND_CALL 1\n", a14ee) } else { a14ee });
    let __th_2 = cons("END\n", __th_1);
    let __th_3 = reverse(__th_2);
    bytes_concat(__th_3)
}

/// XAO1 ASCII Parser (zero-line-copy fast path using string-find)
/// Check whether a byte is horizontal/CR line whitespace inside an XAO1 line (space, tab, CR).
pub fn xal_is_line_ws(c: i64) -> bool {
    ((c == 32) || ((c == 9) || (c == 13)))
}

/// Advance past leading horizontal whitespace within an XAO1 line slice.
pub fn xal_skip_ws_l(s: String, i: i64, end: i64) -> i64 {
    if ((i < end) && al_truthy(&(xal_is_line_ws(al_at(s, i))))) {
        xal_skip_ws_l(s, al_wrap((i + 1)), end)
    } else {
        i
    }
}

/// Retreat past trailing horizontal whitespace within an XAO1 line slice.
pub fn xal_trim_ws_r(s: String, start: i64, i: i64) -> i64 {
    if ((i > start) && al_truthy(&(xal_is_line_ws(al_at(s, al_wrap((i - 1))))))) {
        xal_trim_ws_r(s, start, al_wrap((i - 1)))
    } else {
        i
    }
}

/// Scan forward to the next whitespace byte or line end to delimit an XAO1 token.
pub fn xal_scan_nonws(s: String, i: i64, end: i64) -> i64 {
    if ((i < end) && (!(al_truthy(&(xal_is_line_ws(al_at(s, i))))))) {
        xal_scan_nonws(s, al_wrap((i + 1)), end)
    } else {
        i
    }
}

/// Return the [start, end) bounds of the next whitespace-separated token in an XAO1 line.
pub fn xal_next_tok(s: String, i: i64, end: i64) -> Val {
    let t0 = xal_skip_ws_l(s, i, end);
    if (t0 >= end) {
        (-1, -1)
    } else {
        (t0, xal_scan_nonws(s, t0, end))
    }
}

/// Parse '<sym> <offset>' arguments from an XAO1 *_DEF directive.
pub fn xal_parse_def_args(s: String, p0: i64, end: i64) -> Val {
    xal_with_toks(s, p0, end, a0(a1)(b0(b1)), (None, 0, None), {
        let (off, ok) = xal_parse_int_slice(s, b0, b1);
        let nm = xal_unesc_slice(s, a0, a1);
        if (al_truthy(&(ok)) && al_truthy(&(nm))) {
            (nm, off, true)
        } else {
            (None, 0, None)
        }
    })
}

/// Parse '<offset> <sym>' arguments from an XAO1 *_REL* directive.
pub fn xal_parse_rel_args(s: String, p0: i64, end: i64) -> Val {
    xal_with_toks(s, p0, end, a0(a1)(b0(b1)), (0, None, None), {
        let (off, ok) = xal_parse_int_slice(s, a0, a1);
        let nm = xal_unesc_slice(s, b0, b1);
        if (al_truthy(&(ok)) && al_truthy(&(nm))) {
            (off, nm, true)
        } else {
            (0, None, None)
        }
    })
}

/// Parse '<fn> <clo> <cstr> <arity>' arguments from an XAO1 EXPORT directive.
pub fn xal_parse_exp_args(s: String, p0: i64, end: i64) -> Val {
    xal_with_toks(s, p0, end, a0(a1)(b0(b1), c0(c1), d0(d1)), (None, None), {
        let (ar, ok) = xal_parse_int_slice(s, d0, d1);
        let n1 = xal_unesc_slice(s, a0, a1);
        let n2 = xal_unesc_slice(s, b0, b1);
        let n3 = xal_unesc_slice(s, c0, c1);
        if (al_truthy(&(ok)) && (ar >= 0) && al_truthy(&(n1)) && al_truthy(&(n2)) && al_truthy(&(n3))) {
            (vec![n1, n2, n3, ar], true)
        } else {
            (None, None)
        }
    })
}

/// Parse '<clo> <cstr>' arguments from an XAO1 BTBL directive.
pub fn xal_parse_btbl_args(s: String, p0: i64, end: i64) -> Val {
    xal_with_toks(s, p0, end, a0(a1)(b0(b1)), (None, None), {
        let n1 = xal_unesc_slice(s, a0, a1);
        let n2 = xal_unesc_slice(s, b0, b1);
        if (al_truthy(&(n1)) && al_truthy(&(n2))) {
            (cons(n1, n2), true)
        } else {
            (None, None)
        }
    })
}

/// Validate '@cdata+<off>' and local CDATA_DEF symbol refs in parsed XAO1 EXPORT or BTBL entries against .cdata length.
pub fn xal_check_btbl_field_bounds(sym_2: String, cmap: XalIntMap, clen: i64, need: i64, obj_id: String, tag: String) -> Val {
    if ((sym_2.len() >= 7) && al_truthy(&(string_eq_at(sym_2, 0, "@cdata+")))) {
        let (off, ok) = xal_parse_int_slice(sym_2, 7, sym_2.len());
        if (al_truthy(&(ok)) && (off >= 0) && (al_wrap((off + need)) <= clen)) {
            None
        } else {
            concat("Object ", obj_id, ": ", tag, " @cdata offset out of range: ", sym_2)
        }
    } else {
        let off = cmap.get(sym_2);
        if ((!off.is_none()) && ((off < 0) || (al_wrap((off + need)) > clen))) {
            concat("Object ", obj_id, ": ", tag, " local symbol offset out of range: ", sym_2)
        } else {
            None
        }
    }
}

/// Validate all parsed XAO1 EXPORT entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
pub fn xal_check_exports_bounds(exps: XalVecList, cmap: XalIntMap, clen: i64, obj_id: String) -> Val {
    if exps.is_none() {
        None
    } else {
        let e = head(exps);
        let e1 = xal_check_btbl_field_bounds(al_at(e, 1), cmap, clen, 16, obj_id, "EXPORT");
        if al_truthy(&(e1)) {
            e1
        } else {
            let e2 = xal_check_btbl_field_bounds(al_at(e, 2), cmap, clen, 8, obj_id, "EXPORT");
            if al_truthy(&(e2)) {
                e2
            } else {
                xal_check_exports_bounds(tail(exps), cmap, clen, obj_id)
            }
        }
    }
}

/// Validate all parsed XAO1 BTBL entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
pub fn xal_check_btbl_bounds(btbl: Vec<XalStrPair>, cmap: XalIntMap, clen: i64, obj_id: String) -> Val {
    if btbl.is_none() {
        None
    } else {
        let e = head(btbl);
        let e1 = xal_check_btbl_field_bounds(head(e), cmap, clen, 16, obj_id, "BTBL");
        if al_truthy(&(e1)) {
            e1
        } else {
            let e2 = xal_check_btbl_field_bounds(tail(e), cmap, clen, 1, obj_id, "BTBL");
            if al_truthy(&(e2)) {
                e2
            } else {
                xal_check_btbl_bounds(tail(btbl), cmap, clen, obj_id)
            }
        }
    }
}

/// Parse '<name> <u60-mask>' arguments from XAO1 UNIQ_* or CAP_* directives.
pub fn xal_parse_uniq_args(s: String, p0: i64, end: i64) -> Val {
    xal_with_toks(s, p0, end, a0(a1)(b0(b1)), (None, 0, None), {
        let (um, ok) = xal_parse_u60_slice(s, b0, b1);
        let nm = xal_unesc_slice(s, a0, a1);
        if (al_truthy(&(ok)) && al_truthy(&(nm))) {
            (nm, um, true)
        } else {
            (None, 0, None)
        }
    })
}

/// Parse a strict 0/1 boolean flag argument from EFF_ESCAPE or PURE_IND_CALL directives.
pub fn xal_parse_flag_arg(s: String, p0: i64, end: i64) -> Val {
    xal_with_toks(s, p0, end, a0(a1)(), (None, None), {
        let (v, ok) = xal_parse_int_slice(s, a0, a1);
        if (al_truthy(&(ok)) && ((v == 0) || (v == 1))) {
            ((v == 1), true)
        } else {
            (None, None)
        }
    })
}

/// Parse state vec (30 slots):
///  0:obj-id 1:init-sym 2:tlen 3:tb 4:tdefs 5:trels
///  6:glen 7:gb 8:gdefs 9:mlen 10:mb 11:mdefs
/// 12:clen 13:cb 14:cdefs 15:crels 16:exps 17:uexp-map 18:uchk-map
/// 19:cexp-map 20:cchk-map 21:eff-escape 22:pure-ind-call
/// 23:is-a64 24:saw-a64-rel 25:saw-x64-rel 26:seen-arch
/// 27:btbl 28:user-text-end 29:seen-ute
/// Verify every section definition offset is within [0, sec-len] and below the 29-bit local-reloc limit.
pub fn xal_check_defs_bounds(defs: Vec<XalStrIntPair>, sec_len: i64, disallow_empty: bool, kind: String, obj_id: String) -> Val {
    if defs.is_none() {
        None
    } else {
        let d = head(defs);
        let sym_2 = head(d);
        let off = tail(d);
        if ((off < 0) ||
            (off > sec_len) ||
            (off >= 536870912) ||
            (al_truthy(&(disallow_empty)) && (sec_len == 0))) {
            concat("Object ", obj_id, ": ", kind, " ", sym_2, " offset ", off.to_string(), " out of range")
        } else {
            xal_check_defs_bounds(tail(defs), sec_len, disallow_empty, kind, obj_id)
        }
    }
}

/// Verify every parsed XAO1 text/cdata relocation offset lies within the section bounds (preventing 32-bit wraparound).
pub fn xal_check_rels_bounds(rels: Vec<XalIntStrPair>, sec_len: i64, is_a64: bool, is_cdata: bool, obj_id: String) -> Val {
    if rels.is_none() {
        None
    } else {
        let r = head(rels);
        let raw = head(r);
        let kind = (if (al_truthy(&(is_a64)) && (!al_truthy(&(is_cdata)))) { (raw >> 29) } else { 0 });
        let off = (if (al_truthy(&(is_a64)) && (!al_truthy(&(is_cdata)))) { (raw & 536870911) } else { raw });
        let need = (if al_truthy(&(is_cdata)) { 8 } else { (if (al_truthy(&(is_a64)) && (kind >= 2)) { 8 } else { 4 }) });
        let tag = (if al_truthy(&(is_cdata)) { "CDATA_REL64" } else { (if al_truthy(&(is_a64)) { "TEXT_REL_A64" } else { "TEXT_REL32" }) });
        if ((off < 0) || (al_wrap((off + need)) > sec_len)) {
            concat("Object ", obj_id, ": ", tag, " offset out of range")
        } else {
            xal_check_rels_bounds(tail(rels), sec_len, is_a64, is_cdata, obj_id)
        }
    }
}

/// Validate section sizes, arch/reloc consistency, and def/reloc bounds, then build the packed XaoObject.
pub fn xal_xao1_finish(st: Vec<Val>, saw_end: bool) -> Val {
    let obj_id = al_at(st, 0);
    let init_sym = al_at(st, 1);
    let tlen = al_at(st, 2);
    let tb = al_at(st, 3);
    let glen = al_at(st, 6);
    let gb = al_at(st, 7);
    let mlen = al_at(st, 9);
    let mb = al_at(st, 10);
    let clen = al_at(st, 12);
    let cb = al_at(st, 13);
    let is_a64 = al_at(st, 23);
    let saw_a64_rel = al_at(st, 24);
    let saw_x64_rel = al_at(st, 25);
    let tdefs = reverse(al_at(st, 4));
    let trels = reverse(al_at(st, 5));
    let gdefs = reverse(al_at(st, 8));
    let mdefs = reverse(al_at(st, 11));
    let cdefs = reverse(al_at(st, 14));
    let crels = reverse(al_at(st, 15));
    let exps = reverse(al_at(st, 16));
    let btbl = reverse(al_at(st, 27));
    let ute = al_at(st, 28);
    let def_err = if al_truthy(&(obj_id)) {
        {
            let cmap = if (exps.is_none() && btbl.is_none()) {
                HashMap::new()
            } else {
                xal_build_cdata_off_map(cdefs, HashMap::new())
            };
            al_or(
                xal_check_defs_bounds(tdefs, tb.len(), None, "TEXT_DEF", obj_id),
                || al_or(
                    xal_check_defs_bounds(gdefs, gb.len(), true, "GDATA_DEF", obj_id),
                    || al_or(
                        xal_check_defs_bounds(mdefs, mb.len(), true, "MDATA_DEF", obj_id),
                        || al_or(
                            xal_check_defs_bounds(cdefs, cb.len(), true, "CDATA_DEF", obj_id),
                            || al_or(
                                xal_check_exports_bounds(exps, cmap, cb.len(), obj_id),
                                || al_or(
                                    xal_check_btbl_bounds(btbl, cmap, cb.len(), obj_id),
                                    || al_or(
                                        xal_check_rels_bounds(trels, tb.len(), is_a64, None, obj_id),
                                        || xal_check_rels_bounds(crels, cb.len(), is_a64, true, obj_id)
                                    )
                                )
                            )
                        )
                    )
                )
            )
        }
    } else {
        None
    };
    if obj_id.is_none() {
        (None, "Missing XAO1 header")
    } else if saw_end.is_none() {
        (None, concat("Object ", obj_id, ": missing END directive"))
    } else if ((tb.len() > 268435456) ||
        (gb.len() > 268435456) ||
        (mb.len() > 268435456) ||
        (cb.len() > 268435456)) {
        (None, concat("Object ", obj_id, ": section exceeds 256 MiB limit"))
    } else if ((tlen >= 0) && (!(tb.len() == tlen))) {
        (None, concat("Object ", obj_id, ": TEXT_LEN mismatch"))
    } else if (al_truthy(&(is_a64)) && (!((tb.len() & 3) == 0))) {
        (None, concat("Object ", obj_id, ": malformed AArch64 .text length (not a multiple of 4)"))
    } else if ((!ute.is_none()) &&
        ((ute < 0) || (ute > tb.len()) || (al_truthy(&(is_a64)) && (!((ute & 3) == 0))))) {
        (None, concat("Object ", obj_id, ": malformed USER_TEXT_END"))
    } else if (al_truthy(&(is_a64)) && al_truthy(&(saw_x64_rel))) {
        (None, concat("Object ", obj_id, ": TEXT_REL32 not valid in ARCH aarch64 object"))
    } else if ((!al_truthy(&(is_a64))) && al_truthy(&(saw_a64_rel))) {
        (None, concat("Object ", obj_id, ": AArch64 text relocations require ARCH aarch64"))
    } else if ((glen >= 0) && (!(gb.len() == glen))) {
        (None, concat("Object ", obj_id, ": GDATA_LEN mismatch"))
    } else if ((mlen >= 0) && (!(mb.len() == mlen))) {
        (None, concat("Object ", obj_id, ": MDATA_LEN mismatch"))
    } else if ((clen >= 0) && (!(cb.len() == clen))) {
        (None, concat("Object ", obj_id, ": CDATA_LEN mismatch"))
    } else if al_truthy(&(def_err)) {
        (None, def_err)
    } else {
        let obj0 = xal_build_obj_full(obj_id, init_sym, None, tb, tdefs, trels, gb, gdefs, mb, mdefs, cb, cdefs, crels, exps, is_a64, btbl, ute);
        let obj1 = map_put(map_put(map_put(map_put(map_put(map_put(obj0, 16, xal_pack_u64_map(al_at(st, 17))), 17, xal_pack_u64_map(al_at(st, 18))), 18, xal_pack_u64_map(al_at(st, 19))), 19, xal_pack_u64_map(al_at(st, 20))), 20, al_at(st, 21)), 21, al_at(st, 22));
        (map_put(map_put(obj1, 25, xal_pack_u64_map(al_at(st, 30))), 26, xal_pack_u64_map(al_at(st, 31))), None)
    }
}

/// Check that a parsed XAO1 *_LEN value succeeded and lies within [0, 256 MiB].
pub fn xal_xao1_sec_len_ok(v: i64, ok: bool) -> bool {
    (if al_truthy(&(ok)) { ((v >= 0) && (v <= 268435456)) } else { None })
}

/// Parse and alignment-check an AArch64 relocation line, packing (kind<<29 | off) into parse state.
pub fn xal_parse_a64_rel_line(text: String, r0: i64, l1: i64, lineno: i64, st: Vec<Val>, kind: i64, tag: String) -> Val {
    let (off, sym_2, ok) = xal_parse_rel_args(text, r0, l1);
    if (al_truthy(&(ok)) && (off >= 0) && (off < 536870912) && ((kind == 3) || ((off & 3) == 0))) {
        let packed = (al_wrap((kind << 29)) | off);
        let st1 = map_put(st, 5, cons(cons(packed, sym_2), al_at(st, 5)));
        (map_put(st1, 24, true), None, None)
    } else {
        (None, None, concat("Line ", lineno.to_string(), ": malformed ", tag))
    }
}

/// Reject the current XAO1 line with the standard "Line N: <msg>" parser diagnostic.
// local
fn xal_xao1_bad(lineno: i64, msg: String) -> Val {
    (None, None, concat("Line ", lineno.to_string(), ": ", msg))
}

/// Parse a `<TAG> sym off` definition line, consing (sym . off) onto parse-state list slot.
// local
fn xal_xao1_def_line(text: String, r0: i64, l1: i64, lineno: i64, st: Vec<Val>, slot: i64, tag: String) -> Val {
    let (sym_2, off, ok) = xal_parse_def_args(text, r0, l1);
    if al_truthy(&(ok)) {
        (map_put(st, slot, cons(cons(sym_2, off), al_at(st, slot))), None, None)
    } else {
        xal_xao1_bad(lineno, concat("malformed ", tag))
    }
}

/// Parse a `<TAG> off sym` x86-64 relocation line (offset within 256 MiB), consing (off . sym) onto slot.
// local
fn xal_xao1_rel_line(text: String, r0: i64, l1: i64, lineno: i64, st: Vec<Val>, slot: i64, tag: String) -> Val {
    let (off, sym_2, ok) = xal_parse_rel_args(text, r0, l1);
    if (al_truthy(&(ok)) && (off >= 0) && (off <= 268435456)) {
        (map_put(st, slot, cons(cons(off, sym_2), al_at(st, slot))), None, None)
    } else {
        xal_xao1_bad(lineno, concat("malformed ", tag))
    }
}

/// Parse a `<TAG> name mask` !unique/capability line into the map at slot; zero masks are dropped when skip-zero.
// local
fn xal_xao1_mask_line(text: String, r0: i64, l1: i64, lineno: i64, st: Vec<Val>, slot: i64, tag: String, skip_zero: bool, cap_chk: bool) -> Val {
    let (nm, m, ok) = xal_parse_uniq_args(text, r0, l1);
    if (!(al_truthy(&(ok)) && ((!al_truthy(&(cap_chk))) || al_truthy(&(xal_cchk_mask_valid_p(m)))))) {
        xal_xao1_bad(lineno, concat("malformed ", tag))
    } else if (al_truthy(&(skip_zero)) && (!(m > 0))) {
        (st, None, None)
    } else {
        (map_put(st, slot, map_put(al_at(st, slot), string_downcase(nm), m)), None, None)
    }
}

/// Parse a `<TAG> 0|1` boolean flag line into slot.
// local
fn xal_xao1_flag_line(text: String, r0: i64, l1: i64, lineno: i64, st: Vec<Val>, slot: i64, tag: String) -> Val {
    let (flg, ok) = xal_parse_flag_arg(text, r0, l1);
    if al_truthy(&(ok)) {
        (map_put(st, slot, flg), None, None)
    } else {
        xal_xao1_bad(lineno, concat("malformed ", tag))
    }
}

/// Parse a `<SEC>_LEN n` declared section length (0..256 MiB) into slot.
// local
fn xal_xao1_len_line(text: String, r0: i64, l1: i64, lineno: i64, st: Vec<Val>, slot: i64, tag: String) -> Val {
    let (v, ok) = xal_parse_int_slice(text, r0, l1);
    if al_truthy(&(xal_xao1_sec_len_ok(v, ok))) {
        (map_put(st, slot, v), None, None)
    } else {
        xal_xao1_bad(lineno, concat("bad ", tag))
    }
}

/// Decode a `<SEC>_HEX bytes` section payload (at most 256 MiB of bytes) into slot.
// local
fn xal_xao1_hex_line(text: String, r0: i64, l1: i64, lineno: i64, st: Vec<Val>, slot: i64, tag: String) -> Val {
    if (al_wrap((l1 - r0)) > 536870912) {
        xal_xao1_bad(lineno, concat(tag, " exceeds 256 MiB limit"))
    } else {
        let (b, err) = xal_hex_decode(text, r0, l1);
        if al_truthy(&(err)) {
            xal_xao1_bad(lineno, err)
        } else {
            (map_put(st, slot, b), None, None)
        }
    }
}

/// Read the single value token after a one-shot directive, as (values a0 a1 err-msg); err-msg is nil on success.
// local
fn xal_xao1_one_tok(text: String, r0: i64, l1: i64, tag: String) -> Val {
    let (a0, a1) = xal_next_tok(text, r0, l1);
    if (a0 < 0) {
        (a0, a1, concat("missing ", tag, " value"))
    } else if (xal_skip_ws_l(text, a1, l1) >= l1) {
        (a0, a1, None)
    } else {
        (a0, a1, concat("malformed ", tag))
    }
}

/// Dispatch and parse a single non-empty XAO1 directive line into the 30-slot parser state vector.
pub fn xal_xao1_line(text: String, l0: i64, l1: i64, lineno: i64, st: Vec<Val>) -> Val {
    let (k0, k1) = xal_next_tok(text, l0, l1);
    let tag = (&text[k0..k1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    let r0 = xal_skip_ws_l(text, k1, l1);
    if (tag == "TEXT_REL32") {
        let (st2, done, err) = xal_xao1_rel_line(text, r0, l1, lineno, st, 5, tag);
        ((if al_truthy(&(err)) { None } else { map_put(st2, 25, true) }), done, err)
    } else if (tag == "TEXT_REL_A64_CALL26") {
        xal_parse_a64_rel_line(text, r0, l1, lineno, st, 0, tag)
    } else if (tag == "TEXT_REL_A64_JUMP26") {
        xal_parse_a64_rel_line(text, r0, l1, lineno, st, 1, tag)
    } else if (tag == "TEXT_REL_A64_ADR21") {
        xal_parse_a64_rel_line(text, r0, l1, lineno, st, 2, tag)
    } else if (tag == "TEXT_REL_A64_ABS64") {
        xal_parse_a64_rel_line(text, r0, l1, lineno, st, 3, tag)
    } else if (tag == "ARCH") {
        if al_truthy(&(al_at(st, 26))) {
            xal_xao1_bad(lineno, "Duplicate ARCH directive in XAO1")
        } else {
            let (a0, a1, terr) = xal_xao1_one_tok(text, r0, l1, tag);
            let arch = if al_truthy(&(terr)) {
                ""
            } else {
                (&text[a0..a1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            };
            let st1 = map_put(st, 26, true);
            if al_truthy(&(terr)) {
                xal_xao1_bad(lineno, terr)
            } else if (arch == "aarch64") {
                (map_put(st1, 23, true), None, None)
            } else if (arch == "x86_64") {
                (map_put(st1, 23, None), None, None)
            } else {
                xal_xao1_bad(lineno, concat("unknown ARCH ", arch))
            }
        }
    } else if (tag == "TEXT_DEF") {
        xal_xao1_def_line(text, r0, l1, lineno, st, 4, tag)
    } else if (tag == "CDATA_DEF") {
        xal_xao1_def_line(text, r0, l1, lineno, st, 14, tag)
    } else if (tag == "CDATA_REL64") {
        xal_xao1_rel_line(text, r0, l1, lineno, st, 15, tag)
    } else if (tag == "GDATA_DEF") {
        xal_xao1_def_line(text, r0, l1, lineno, st, 8, tag)
    } else if (tag == "MDATA_DEF") {
        xal_xao1_def_line(text, r0, l1, lineno, st, 11, tag)
    } else if (tag == "EXPORT") {
        let (exp, ok) = xal_parse_exp_args(text, r0, l1);
        if al_truthy(&(ok)) {
            (map_put(st, 16, cons(exp, al_at(st, 16))), None, None)
        } else {
            xal_xao1_bad(lineno, "malformed EXPORT")
        }
    } else if (tag == "BTBL") {
        let (bt, ok) = xal_parse_btbl_args(text, r0, l1);
        if al_truthy(&(ok)) {
            (map_put(st, 27, cons(bt, al_at(st, 27))), None, None)
        } else {
            xal_xao1_bad(lineno, "malformed BTBL")
        }
    } else if (tag == "USER_TEXT_END") {
        if al_truthy(&(al_at(st, 29))) {
            xal_xao1_bad(lineno, "Duplicate USER_TEXT_END directive in XAO1")
        } else {
            let (a0, a1, terr) = xal_xao1_one_tok(text, r0, l1, tag);
            if al_truthy(&(terr)) {
                xal_xao1_bad(lineno, terr)
            } else {
                let (v, ok) = xal_parse_int_slice(text, a0, a1);
                if al_truthy(&(xal_xao1_sec_len_ok(v, ok))) {
                    (map_put(map_put(st, 28, v), 29, true), None, None)
                } else {
                    xal_xao1_bad(lineno, "bad USER_TEXT_END")
                }
            }
        }
    } else if (tag == "UNIQ_EXPORT") {
        xal_xao1_mask_line(text, r0, l1, lineno, st, 17, tag, true, None)
    } else if (tag == "UNIQ_CHECKED") {
        xal_xao1_mask_line(text, r0, l1, lineno, st, 18, tag, None, None)
    } else if (tag == "UNIQ_BORROW") {
        xal_xao1_mask_line(text, r0, l1, lineno, st, 30, tag, true, None)
    } else if (tag == "UNIQ_BORROW_CHECKED") {
        xal_xao1_mask_line(text, r0, l1, lineno, st, 31, tag, None, None)
    } else if (tag == "CAP_EXPORT") {
        xal_xao1_mask_line(text, r0, l1, lineno, st, 19, tag, true, None)
    } else if (tag == "CAP_CHECKED") {
        xal_xao1_mask_line(text, r0, l1, lineno, st, 20, tag, None, true)
    } else if (tag == "EFF_ESCAPE") {
        xal_xao1_flag_line(text, r0, l1, lineno, st, 21, tag)
    } else if (tag == "PURE_IND_CALL") {
        xal_xao1_flag_line(text, r0, l1, lineno, st, 22, tag)
    } else if (tag == "END") {
        (st, true, None)
    } else if (tag == "XAO1") {
        if (!((al_at(st, 0)).is_none())) {
            xal_xao1_bad(lineno, "Duplicate XAO1 directive")
        } else if (r0 >= l1) {
            xal_xao1_bad(lineno, "XAO1 missing obj_id")
        } else {
            (map_put(st, 0, (&text[r0..l1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), None, None)
        }
    } else if (tag == "INIT") {
        let v = if (r0 >= l1) {
            ""
        } else {
            (&text[r0..l1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        };
        (map_put(st, 1, (if ((v == "") || (v == "NONE")) { None } else { v })), None, None)
    } else if (tag == "TEXT_LEN") {
        xal_xao1_len_line(text, r0, l1, lineno, st, 2, tag)
    } else if (tag == "TEXT_HEX") {
        xal_xao1_hex_line(text, r0, l1, lineno, st, 3, tag)
    } else if (tag == "GDATA_LEN") {
        xal_xao1_len_line(text, r0, l1, lineno, st, 6, tag)
    } else if (tag == "GDATA_HEX") {
        xal_xao1_hex_line(text, r0, l1, lineno, st, 7, tag)
    } else if (tag == "MDATA_LEN") {
        xal_xao1_len_line(text, r0, l1, lineno, st, 9, tag)
    } else if (tag == "MDATA_HEX") {
        xal_xao1_hex_line(text, r0, l1, lineno, st, 10, tag)
    } else if (tag == "CDATA_LEN") {
        xal_xao1_len_line(text, r0, l1, lineno, st, 12, tag)
    } else if (tag == "CDATA_HEX") {
        xal_xao1_hex_line(text, r0, l1, lineno, st, 13, tag)
    } else {
        xal_xao1_bad(lineno, concat("unknown XAO1 directive ", tag))
    }
}

/// Stream through XAO1 text line by line without copying lines until END or EOF.
pub fn xal_parse_xao1_loop(text: String, pos: i64, n: i64, lineno: i64, st: Vec<Val>) -> Val {
    if (pos >= n) {
        xal_xao1_finish(st, None)
    } else {
        let nl = bytes_find_byte(text, pos, 10);
        let raw_end = (if (nl < 0) { n } else { nl });
        let nxt = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
        let l0 = xal_skip_ws_l(text, pos, raw_end);
        let l1 = xal_trim_ws_r(text, l0, raw_end);
        if (l0 >= l1) {
            xal_parse_xao1_loop(text, nxt, n, al_wrap((lineno + 1)), st)
        } else {
            let (st2, done, err) = xal_xao1_line(text, l0, l1, lineno, st);
            if al_truthy(&(err)) {
                (None, err)
            } else if al_truthy(&(done)) {
                xal_xao1_finish(st2, true)
            } else {
                xal_parse_xao1_loop(text, nxt, n, al_wrap((lineno + 1)), st2)
            }
        }
    }
}

/// Parse XAO1 ASCII compiler output inside a temporary arena into a packed XaoObject.
pub fn xal_parse_xao1(text: String) -> Val {
    let r = {
        let (obj, err) = xal_parse_xao1_loop(text, 0, text.len(), 1, vec![
        None,
        None,
        -1,
        "",
        None,
        None,
        -1,
        "",
        None,
        -1,
        "",
        None,
        -1,
        "",
        None,
        None,
        None,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        None,
        HashMap::new(),
        HashMap::new()
    ]);
        vec![obj, err]
    };
    (al_at(r, 0), al_at(r, 1))
}

/// Check whether raw bytes start with a valid 64-bit ARM64 Mach-O MH_OBJECT header (0xFEEDFACF, CPU_TYPE_ARM64).
pub fn xal_macho_arm64_valid_p(bs: String) -> bool {
    (
        stringp(bs) &&
        (
            (bs.len() >= 32) &&
            (
                (al_at(bs, 0) == 207) &&
                (
                    (al_at(bs, 1) == 250) &&
                    (
                        (al_at(bs, 2) == 237) &&
                        (
                            (al_at(bs, 3) == 254) &&
                            (
                                (al_at(bs, 4) == 12) &&
                                (
                                    (al_at(bs, 5) == 0) &&
                                    (
                                        (al_at(bs, 6) == 0) &&
                                        (
                                            (al_at(bs, 7) == 1) &&
                                            (
                                                (al_at(bs, 12) == 1) &&
                                                ((al_at(bs, 13) == 0) && ((al_at(bs, 14) == 0) && (al_at(bs, 15) == 0)))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Read a little-endian unsigned 32-bit integer at byte offset `off` inside `bs`.
// local
fn xal_u32_le(bs: String, off: i64) -> i64 {
    (al_at(bs, off) | (al_wrap((al_at(bs, al_wrap((off + 1))) << 8)) | (al_wrap((al_at(bs, al_wrap((off + 2))) << 16)) | al_wrap((al_at(bs, al_wrap((off + 3))) << 24)))))
}

/// Encode a 32-bit unsigned integer `v` as 4 little-endian raw bytes.
// local
fn xal_put_u32_le(v: i64) -> String {
    bytes_concat(
        vec![
            bytes_byte((v & 255)),
            bytes_byte(((v >> 8) & 255)),
            bytes_byte(((v >> 16) & 255)),
            bytes_byte(((v >> 24) & 255))
        ]
    )
}

/// Scan Mach-O 64-bit load commands to locate `LC_SYMTAB` (cmd == 2); returns `(vec symoff nsyms stroff strsize)` or nil.
// local
fn xal_macho_find_symtab(bs: String, off: i64, rem: i64, n: i64) -> Val {
    if ((rem <= 0) || (al_wrap((off + 8)) > n)) {
        None
    } else {
        let cmd = xal_u32_le(bs, off);
        let csz = xal_u32_le(bs, al_wrap((off + 4)));
        if (csz < 8) {
            None
        } else if ((cmd == 2) && (csz >= 24) && (al_wrap((off + 24)) <= n)) {
            vec![
                xal_u32_le(bs, al_wrap((off + 8))),
                xal_u32_le(bs, al_wrap((off + 12))),
                xal_u32_le(bs, al_wrap((off + 16))),
                xal_u32_le(bs, al_wrap((off + 20)))
            ]
        } else {
            xal_macho_find_symtab(bs, al_wrap((off + csz)), al_wrap((rem - 1)), n)
        }
    }
}

/// Extract all external defined (`N_SECT | N_EXT`, non-stab, non-private-ext) symbol names from a Mach-O 64-bit symtab,
/// deduplicating `strx` offsets and bounding total extracted bytes to O(N) so hostile overlapping strtab bombs cannot OOM.
// local
fn xal_macho_collect_ext_syms(bs: String, symoff: i64, i: i64, nsyms: i64, stroff: i64, strlim: i64, n: i64, seen: HashMap<i64, bool>, rem: i64, acc: XalStrList) -> XalStrList {
    if ((i >= nsyms) || (rem <= 0)) {
        acc
    } else {
        let eoff = al_wrap((symoff + al_wrap((i * 16))));
        if (al_wrap((eoff + 16)) > n) {
            acc
        } else {
            let strx = xal_u32_le(bs, eoff);
            let ntype = al_at(bs, al_wrap((eoff + 4)));
            if ((ntype == 15) &&
                (strx > 0) &&
                (!seen.contains_key(strx)) &&
                (al_wrap((stroff + strx)) < strlim)) {
                let s0 = al_wrap((stroff + strx));
                let nul = bytes_find_byte_in(bs, s0, strlim, 0);
                let s1 = (if (nul >= s0) { nul } else { strlim });
                let slen = al_wrap((s1 - s0));
                if ((slen <= 0) || (slen > rem)) {
                    xal_macho_collect_ext_syms(bs, symoff, al_wrap((i + 1)), nsyms, stroff, strlim, n, map_put(seen, strx, true), (if (slen > rem) { 0 } else { rem }), acc)
                } else {
                    xal_macho_collect_ext_syms(bs, symoff, al_wrap((i + 1)), nsyms, stroff, strlim, n, map_put(seen, strx, true), al_wrap((rem - slen)), cons((&bs[s0..s1] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
                }
            } else {
                xal_macho_collect_ext_syms(bs, symoff, al_wrap((i + 1)), nsyms, stroff, strlim, n, seen, rem, acc)
            }
        }
    }
}

/// Tail-recursively deduplicate adjacent repeats from an already-sorted string list.
// local
fn xal_dedup_sorted_strs(xs: XalStrList, prev: Val, acc: XalStrList) -> XalStrList {
    if xs.is_none() {
        reverse(acc)
    } else {
        let x = head(xs);
        if (stringp(prev) && (x == prev)) {
            xal_dedup_sorted_strs(tail(xs), prev, acc)
        } else {
            xal_dedup_sorted_strs(tail(xs), x, cons(x, acc))
        }
    }
}

/// Extract sorted, deduplicated external defined symbol names from a Mach-O 64-bit object file in O(N log N).
// local
fn xal_macho_ext_syms(bs: String) -> XalStrList {
    let n = bs.len();
    let ncmds = (if (n >= 32) { xal_u32_le(bs, 16) } else { 0 });
    let st = xal_macho_find_symtab(bs, 32, ncmds, n);
    if st.is_none() {
        None
    } else {
        let stroff = al_at(st, 2);
        let strsize = al_at(st, 3);
        let strlim = if ((stroff < 0) || (stroff > n)) {
            n
        } else {
            {
                let e = al_wrap((stroff + strsize));
                if (e < n) {
                    e
                } else {
                    n
                }
            }
        };
        xal_dedup_sorted_strs(xal_sort_str_list(xal_macho_collect_ext_syms(bs, al_at(st, 0), 0, al_at(st, 1), stroff, strlim, n, HashMap::new(), al_wrap((al_wrap((n * 2)) + 65536)), None)), None, None)
    }
}

/// Right-pad ASCII string `s` with spaces to exact width `w` for deterministic BSD `ar` headers.
// local
fn xal_ar_pad_right(s: String, w: i64) -> String {
    let n = s.len();
    if (n >= w) {
        (&s[0..w] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        xal_ar_pad_right(concat(s, " "), w)
    }
}

/// Encode one BSD `ar` member header + payload (with even-byte padding).
// local
fn xal_ar_member(name: String, mode: String, payload: String) -> String {
    let sz = payload.len();
    let hdr = bytes_concat(
        vec![
            xal_ar_pad_right(name, 16),
            xal_ar_pad_right("0", 12),
            xal_ar_pad_right("0", 6),
            xal_ar_pad_right("0", 6),
            xal_ar_pad_right(mode, 8),
            xal_ar_pad_right(sz.to_string(), 10),
            "`\n"
        ]
    );
    let pad = (if ((sz & 1) == 1) { "\n" } else { "" });
    bytes_concat(vec![hdr, payload, pad])
}

/// Build `(ranlib-entries-rev . strtab-parts-rev . strtab-len)` for sorted external symbols pointing at `member-off`.
// local
fn xal_symdef_build_loop(syms: XalStrList, member_off: i64, strx: i64, rl_acc: XalStrList, st_acc: XalStrList) -> Val {
    if syms.is_none() {
        (bytes_concat(reverse(rl_acc)), bytes_concat(reverse(st_acc)), strx)
    } else {
        let s = head(syms);
        let entry = bytes_concat(vec![xal_put_u32_le(strx), xal_put_u32_le(member_off)]);
        let s_nul = concat(s, bytes_byte(0));
        xal_symdef_build_loop(tail(syms), member_off, al_wrap((strx + s_nul.len())), cons(entry, rl_acc), cons(s_nul, st_acc))
    }
}

/// Return `k` zero bytes for 8-byte alignment padding in BSD `__.SYMDEF SORTED` tables and `#1/N` names.
// local
fn xal_nul_pad(k: i64, acc: XalStrList) -> String {
    if (k <= 0) {
        bytes_concat(acc)
    } else {
        xal_nul_pad(al_wrap((k - 1)), cons(bytes_byte(0), acc))
    }
}

/// Pack a single Mach-O arm64 `.o` object into a real Apple/BSD `ar` archive with a `__.SYMDEF SORTED` TOC
/// and 8-byte aligned 64-bit Mach-O member payload (matching `llvm-ar --format=darwin` and Apple `ld64`).
// local
fn xal_bsd_ar_pack(obj_name: String, obj_bytes: String) -> String {
    let syms = xal_macho_ext_syms(obj_bytes);
    let nsyms = syms.len();
    let rl_bytes = al_wrap((nsyms * 8));
    let st_raw_len = xal_symdef_strtab_len(syms, 0);
    let st_pad = (al_wrap((8 - (st_raw_len & 7))) & 7);
    let st_len = al_wrap((st_raw_len + st_pad));
    let toc_body_len = al_wrap((20 + al_wrap((4 + al_wrap((rl_bytes + al_wrap((4 + st_len))))))));
    let obj_off = al_wrap((68 + toc_body_len));
    let name_len = obj_name.len();
    let name_min = al_wrap((name_len + 1));
    let ext_name_len = al_wrap((name_min + (al_wrap((4 - (name_min & 7))) & 7)));
    let ext_name_bytes = concat(obj_name, xal_nul_pad(al_wrap((ext_name_len - name_len)), None));
    let (rl_blob, st_blob, _sl) = xal_symdef_build_loop(syms, obj_off, 0, None, None);
    let toc_name = concat("__.SYMDEF SORTED", xal_nul_pad(4, None));
    let toc_body = bytes_concat(
        vec![
            toc_name,
            xal_put_u32_le(rl_bytes),
            rl_blob,
            xal_put_u32_le(st_len),
            st_blob,
            xal_nul_pad(st_pad, None)
        ]
    );
    let m1 = xal_ar_member("#1/20", "0", toc_body);
    let m2 = xal_ar_member(concat("#1/", ext_name_len.to_string()), "100644", concat(ext_name_bytes, obj_bytes));
    bytes_concat(vec!["!<arch>\n", m1, m2])
}

/// Sum exact NUL-terminated string table bytes across `syms`.
// local
fn xal_symdef_strtab_len(syms: XalStrList, acc: i64) -> i64 {
    if syms.is_none() {
        acc
    } else {
        xal_symdef_strtab_len(tail(syms), al_wrap((acc + al_wrap((head(syms).len() + 1)))))
    }
}

/// Extract `(mod-names . import-names)` from top-level parsed forms of one source file.
// local
fn xal_macho_scan_forms(forms: Val, mods: XalStrList, imps: XalStrList) -> (XalStrList, XalStrList) {
    if (!pairp(forms)) {
        cons(reverse(mods), reverse(imps))
    } else {
        let f = head(forms);
        if (pairp(f) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if ((hn == "module") && symbolp(head(tail(f)))) {
                let mn = string_downcase(head(tail(f)).to_string());
                let sub_res = xal_macho_scan_forms(tail(tail(f)), None, None);
                xal_macho_scan_forms(tail(forms), cons(mn, mods), append(tail(sub_res), imps))
            } else if ((hn == "import") && symbolp(head(tail(f)))) {
                xal_macho_scan_forms(tail(forms), mods, cons(string_downcase(head(tail(f)).to_string()), imps))
            } else {
                xal_macho_scan_forms(tail(forms), mods, imps)
            }
        } else {
            xal_macho_scan_forms(tail(forms), mods, imps)
        }
    }
}

/// Parse one source string and return `(mod-names . import-names)` for Mach-O dependency ordering.
// local
fn xal_macho_file_meta(src: String) -> (XalStrList, XalStrList) {
    let pr = try_parse_lisp(src);
    if al_eq(al_at(pr, 0), sym("ok")) {
        xal_macho_scan_forms(al_at(pr, 1), None, None)
    } else {
        cons(None, None)
    }
}

/// Return true when `xs` is a proper list containing only strings.
// local
fn xal_macho_str_list_p(xs: Val) -> bool {
    if xs.is_none() {
        true
    } else if (pairp(xs) && stringp(head(xs))) {
        xal_macho_str_list_p(tail(xs))
    } else {
        None
    }
}

/// Read a cached per-module metadata entry `(mod-names . import-names)` from `cache-dir`, or nil on miss/corruption.
// local
// !caps: (!fs-ro !try)
fn xal_macho_read_meta_cache(path: String, mkey: String) -> Val {
    let raw = xal_read_input(path);
    if (raw.is_none() ||
        (raw.len() < 74) ||
        (!((&raw[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "ALNMM1\n")) ||
        (!(al_at(raw, 71) == 10))) {
        None
    } else {
        let csum = (&raw[7..71] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let payload = (&raw[72..raw.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let want = xal_sha256_hex(concat("ALNMM1-SUM\n", mkey, "\n", payload));
        if (!(want == csum)) {
            None
        } else {
            let pr = try_parse_lisp(payload);
            if (al_eq(al_at(pr, 0), sym("ok")) &&
                pairp(al_at(pr, 1)) &&
                (tail(al_at(pr, 1))).is_none() &&
                pairp(head(al_at(pr, 1)))) {
                let rec = head(al_at(pr, 1));
                if (al_truthy(&(xal_macho_str_list_p(head(rec)))) && al_truthy(&(xal_macho_str_list_p(tail(rec))))) {
                    rec
                } else {
                    None
                }
            } else {
                None
            }
        }
    }
}

/// Atomically write a key-bound per-module metadata cache entry inside `cache-dir` (mode 0600).
// local
// !caps: (!io !fs !try)
fn xal_macho_write_meta_cache(path: String, mkey: String, meta: (XalStrList, XalStrList)) -> Val {
    let payload = format_sexp(meta);
    let csum = xal_sha256_hex(concat("ALNMM1-SUM\n", mkey, "\n", payload));
    let body = concat("ALNMM1\n", csum, "\n", payload);
    let tmp = concat(path, ".tmp.", sys_time_ns().to_string());
    let wr = xa_try(
        (|| {
            (if al_truthy(&(bytes_write_file(body, tmp, 384))) { sys_rename(tmp, path) } else { None })
        })
    );
    if (al_eq(al_at(wr, 0), sym("ok")) && al_truthy(&(al_at(wr, 1)))) {
        None
    } else {
        xa_try(
            (|| {
                sys_unlink(tmp)
            })
        );
        None
    }
}

/// Load or parse per-module metadata for every manifest entry, counting genuine parse cache hits and misses.
// local
// !caps: (!io !fs !try)
fn xal_macho_load_metas_loop(idx: i64, n: i64, fvec: Vec<Val>, src_map: Val, comp_key: String, cache_dir: String, metas_acc: Vec<Val>, mod_owner: HashMap<String, i64>, hits: i64, misses: i64) -> Val {
    if (idx >= n) {
        (apply(vec, reverse(metas_acc)), mod_owner, hits, misses)
    } else {
        let fs = al_at(fvec, idx);
        let fpath = al_at(fs, 1);
        let fhash = al_at(fs, 4);
        let mkey = xal_hash16_multi(vec!["macho-meta-v1", comp_key, fhash]);
        let mpath = xal_path_join(cache_dir, concat("mmeta_", mkey, ".meta"));
        let hit = xal_macho_read_meta_cache(mpath, mkey);
        if (!hit.is_none()) {
            xal_macho_load_metas_loop(al_wrap((idx + 1)), n, fvec, src_map, comp_key, cache_dir, cons(hit, metas_acc), xal_macho_reg_mods(head(hit), idx, mod_owner), al_wrap((hits + 1)), misses)
        } else {
            let cached = (if al_truthy(&(src_map)) { src_map.get(idx) } else { None });
            let src = if al_truthy(&(cached)) {
                cached
            } else {
                al_or(xal_read_matching_source(fpath, fhash), || al_or(xal_read_input(fpath), || ""))
            };
            let meta = xal_macho_file_meta(src);
            xal_macho_write_meta_cache(mpath, mkey, meta);
            xal_macho_load_metas_loop(al_wrap((idx + 1)), n, fvec, src_map, comp_key, cache_dir, cons(meta, metas_acc), xal_macho_reg_mods(head(meta), idx, mod_owner), hits, al_wrap((misses + 1)))
        }
    }
}

/// Record every module name in `mnames` as provided by manifest index `idx` inside `mod-owner`.
// local
fn xal_macho_reg_mods(mnames: XalStrList, idx: i64, mod_owner: HashMap<String, i64>) -> HashMap<String, i64> {
    if mnames.is_none() {
        mod_owner
    } else {
        xal_macho_reg_mods(tail(mnames), idx, map_put(mod_owner, head(mnames), idx))
    }
}

/// Resolve import names of index `idx` to manifest dependency indices (order-independent across the whole manifest).
// local
fn xal_macho_imp_idxs(imps: XalStrList, self_idx: i64, mod_owner: HashMap<String, i64>, acc: Vec<i64>) -> Vec<i64> {
    if imps.is_none() {
        reverse(acc)
    } else {
        let owner = mod_owner.get(head(imps));
        if ((!owner.is_none()) && (!(owner == self_idx))) {
            xal_macho_imp_idxs(tail(imps), self_idx, mod_owner, cons(owner, acc))
        } else {
            xal_macho_imp_idxs(tail(imps), self_idx, mod_owner, acc)
        }
    }
}

/// Iterative DFS post-order topological sort over all manifest indices so dependencies always precede importers.
// local
fn xal_macho_topo_dfs(stack: Vec<Val>, metas: Vec<Val>, mod_owner: HashMap<String, i64>, visiting: HashMap<i64, bool>, visited: HashMap<i64, bool>, order_rev: Vec<i64>) -> (HashMap<i64, bool>, Vec<i64>) {
    if stack.is_none() {
        cons(visited, order_rev)
    } else {
        let fr = head(stack);
        let rem = tail(stack);
        let tag = head(fr);
        let idx = tail(fr);
        if al_eq(tag, sym("done")) {
            xal_macho_topo_dfs(rem, metas, mod_owner, map_del(visiting, idx), map_put(visited, idx, true), cons(idx, order_rev))
        } else if (visited.contains_key(idx) || visiting.contains_key(idx)) {
            xal_macho_topo_dfs(rem, metas, mod_owner, visiting, visited, order_rev)
        } else {
            let deps = xal_macho_imp_idxs(tail(al_at(metas, idx)), idx, mod_owner, None);
            let st1 = cons(cons(sym("done"), idx), rem);
            let st2 = xal_macho_push_visit(deps, st1);
            xal_macho_topo_dfs(st2, metas, mod_owner, map_put(visiting, idx, true), visited, order_rev)
        }
    }
}

/// Push `(cons 'visit idx)` frames onto the DFS stack in reverse so dependencies visit in source order.
// local
fn xal_macho_push_visit(idxs: Vec<i64>, stack: Vec<Val>) -> Vec<Val> {
    if idxs.is_none() {
        stack
    } else {
        xal_macho_push_visit(tail(idxs), cons(cons(sym("visit"), head(idxs)), stack))
    }
}

/// Compute a complete topological ordering of manifest indices `0..n-1`.
// local
fn xal_macho_topo_all(i: i64, n: i64, metas: Vec<Val>, mod_owner: HashMap<String, i64>, visited: HashMap<i64, bool>, order_rev: Vec<i64>) -> Vec<i64> {
    if (i >= n) {
        reverse(order_rev)
    } else if visited.contains_key(i) {
        xal_macho_topo_all(al_wrap((i + 1)), n, metas, mod_owner, visited, order_rev)
    } else {
        let res = xal_macho_topo_dfs(vec![cons(sym("visit"), i)], metas, mod_owner, HashMap::new(), visited, order_rev);
        xal_macho_topo_all(al_wrap((i + 1)), n, metas, mod_owner, head(res), tail(res))
    }
}

/// Map a list of manifest indices `idxs` to their source paths or hashes from `fstats` vector `fvec`.
// local
fn xal_macho_idx_field(idxs: Vec<i64>, fvec: Vec<Val>, slot: i64, acc: XalStrList) -> XalStrList {
    if idxs.is_none() {
        reverse(acc)
    } else {
        xal_macho_idx_field(tail(idxs), fvec, slot, cons(al_at(al_at(fvec, head(idxs)), slot), acc))
    }
}

/// Push repeated `flag val` pairs onto `acc` in original list order.
// local
fn xal_dbg_push_kv_loop(flag: String, xs: XalStrList, acc: XalStrList) -> XalStrList {
    if xs.is_none() {
        reverse(acc)
    } else {
        xal_dbg_push_kv_loop(flag, tail(xs), cons(head(xs), cons(flag, acc)))
    }
}

/// Push repeated `--debug-map OLD=NEW` pairs onto `acc` preserving exact CLI order.
// local
fn xal_dbg_push_map_loop(ps: Vec<XalStrPair>, acc: XalStrList) -> XalStrList {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xal_dbg_push_map_loop(tail(ps), cons(concat(head(p), "=", tail(p)), cons("--debug-map", acc)))
    }
}

/// Build `xa-compile-air-obj-cli` `-g` flags (`--debug-comp-dir`, `--debug-src`, `--debug-map`), or nil when `-g` is off.
pub fn xal_dbg_obj_cli_flags(tc_mode: String, cwd: String, dbg_srcs: XalStrList) -> XalStrList {
    if (!al_truthy(&(xal_dbg_mode_p(tc_mode)))) {
        None
    } else {
        let pmaps = xal_dbg_extract_maps(tc_mode, 0, None);
        let s_flags = xal_dbg_push_kv_loop("--debug-src", dbg_srcs, None);
        let m_flags = xal_dbg_push_map_loop(pmaps, None);
        append(vec!["--debug-comp-dir", cwd], append(s_flags, m_flags))
    }
}

/// Build `xa-compile-air-obj-cli` argv for whole-program Mach-O arm64 compilation, forwarding all supported flags.
// local
fn xal_macho_obj_argv(comp_bin: String, tc_mode: String, in_flag: String, in_val: String, out_obj: String, cwd: String, dbg_srcs: XalStrList) -> XalStrList {
    let b0 = vec![
        comp_bin,
        "--call",
        "xa-compile-air-obj-cli",
        "--",
        "--target",
        "aarch64-apple-darwin",
        "--out-obj",
        out_obj
    ];
    let b1 = if al_truthy(&(xal_o2_mode_p(tc_mode))) {
        append(b0, vec!["-O2"])
    } else {
        append(b0, vec!["-O1"])
    };
    let b2 = (if (string_find(tc_mode, "strict", 0) >= 0) { append(b1, vec!["--strict-types"]) } else { (if (string_find(tc_mode, "notc", 0) >= 0) { append(b1, vec!["--no-typecheck"]) } else { b1 }) });
    let b3 = (if (string_find(tc_mode, "verify-ir", 0) >= 0) { append(b2, vec!["--verify-ir"]) } else { b2 });
    let b4 = if (string_find(tc_mode, "+fp-contract=fast", 0) >= 0) {
        append(b3, vec!["--fp-contract=fast"])
    } else {
        b3
    };
    let lse = xal_a64_lse_dd_flag(tc_mode);
    let dp = xal_a64_dp_dd_flag(tc_mode);
    let b5 = (if al_truthy(&(lse)) { append(b4, vec![lse]) } else { b4 });
    let b6 = (if al_truthy(&(dp)) { append(b5, vec![dp]) } else { b5 });
    let dflags = xal_dbg_obj_cli_flags(tc_mode, cwd, dbg_srcs);
    let b7 = (if al_truthy(&(dflags)) { append(b6, dflags) } else { b6 });
    append(b7, vec![in_flag, in_val])
}

/// Join manifest file paths with trailing newlines for temporary ordered compilation manifests.
// local
fn xal_macho_man_lines(ps: XalStrList, acc: XalStrList) -> XalStrList {
    if ps.is_none() {
        reverse(acc)
    } else {
        xal_macho_man_lines(tail(ps), cons(concat(head(ps), "\n"), acc))
    }
}

/// Encode a list of strings as a JSON array of quoted strings.
// local
fn xal_macho_json_arr(xs: XalStrList, acc: XalStrList) -> String {
    if xs.is_none() {
        concat("[", bytes_concat(reverse(acc)), "]")
    } else {
        xal_macho_json_arr(tail(xs), cons(concat((if acc.is_none() { "" } else { ", " }), xal_json_str(head(xs))), acc))
    }
}

/// Derive a safe executable output path for `.darwin-link.json` that never overwrites a `.a` archive.
// local
fn xal_macho_exe_out_path(out_path: String) -> String {
    let n = out_path.len();
    if ((n > 2) &&
        ((&out_path[al_wrap((n - 2))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ".a")) {
        (&out_path[0..al_wrap((n - 2))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        concat(out_path, ".out")
    }
}

/// Build deterministic JSON link plan describing the cached Mach-O `.o` object, BSD archive, and Apple `clang` command.
// local
fn xal_macho_link_plan_json(out_path: String, obj_path: String, parse_hits: i64, parse_misses: i64, obj_hit: bool, dbg_p: bool) -> String {
    let exe_out = xal_macho_exe_out_path(out_path);
    let cmd = vec!["clang", "-arch", "arm64", "-Wl,-dead_strip", obj_path, "-o", exe_out];
    bytes_concat(
        vec![
            "{\n",
            "  \"target\": \"aarch64-apple-darwin\",\n",
            "  \"archive\": ",
            xal_json_str(out_path),
            ",\n",
            "  \"object\": ",
            xal_json_str(obj_path),
            ",\n",
            "  \"exe_out\": ",
            xal_json_str(exe_out),
            ",\n",
            "  \"link_cmd\": ",
            xal_macho_json_arr(cmd, None),
            ",\n",
            "  \"mod_parse_hits\": ",
            parse_hits.to_string(),
            ",\n",
            "  \"mod_parse_misses\": ",
            parse_misses.to_string(),
            ",\n",
            "  \"obj_hit\": ",
            (if al_truthy(&(obj_hit)) { "true" } else { "false" }),
            ",\n",
            "  \"debug\": ",
            (if al_truthy(&(dbg_p)) { "true" } else { "false" }),
            "\n",
            "}\n"
        ]
    )
}

/// True when running natively on macOS (`uname -s` == "Darwin") so `clang -arch arm64 -Wl,-dead_strip` can link directly.
// local
// !caps: (!exec !try)
fn xal_host_darwin_p() -> bool {
    let r = xa_try(
        (|| {
            sys_exec(vec!["/usr/bin/uname", "-s"], "")
        })
    );
    (
        al_eq(al_at(r, 0), sym("ok")) &&
        ((head(al_at(r, 1)) == 0) && (string_find(head(tail(al_at(r, 1))), "Darwin", 0) >= 0))
    )
}

/// Unlink every file path in `paths`, ignoring missing files.
// local
// !caps: (!fs !try)
fn xal_macho_unlink_list(paths: XalStrList) -> Val {
    if paths.is_none() {
        None
    } else {
        xa_try(
            (|| {
                sys_unlink(head(paths))
            })
        );
        xal_macho_unlink_list(tail(paths))
    }
}

/// Write scanned `src-map` snapshots (or hash-verified reads) into private `stage-dir` so live source edits cannot poison the Mach-O cache.
// local
// !caps: (!fs !try)
fn xal_macho_stage_srcs(idxs: Vec<i64>, fvec: Vec<Val>, src_map: Val, stage_dir: String, out_i: i64, acc: XalStrList) -> Val {
    if idxs.is_none() {
        (reverse(acc), None)
    } else {
        let midx = head(idxs);
        let fs = al_at(fvec, midx);
        let p = al_at(fs, 1);
        let fhash = al_at(fs, 4);
        let cached = (if al_truthy(&(src_map)) { src_map.get(midx) } else { None });
        let src = (if al_truthy(&(cached)) { cached } else { xal_read_matching_source(p, fhash) });
        if (!stringp(src)) {
            (reverse(acc), concat("Source changed or unreadable during Mach-O staging: ", p))
        } else {
            let stem = xal_safe_stem(xal_strip_ext(xal_path_basename(p)), "mod");
            let sp = xal_path_join(stage_dir, concat("u", out_i.to_string(), "_", stem, ".aln"));
            if al_truthy(&(bytes_write_file(src, sp, 384))) {
                xal_macho_stage_srcs(tail(idxs), fvec, src_map, stage_dir, al_wrap((out_i + 1)), cons(sp, acc))
            } else {
                (reverse(acc), concat("Cannot write staged Mach-O source snapshot: ", sp))
            }
        }
    }
}

/// Compile or reuse the cached Mach-O arm64 `.o` object using the verified private compiler snapshot
/// and private staged copies of the scanned `src-map` bytes (eliminating mid-build TOCTOU).
// local
// !caps: (!io !fs !exec !try)
fn xal_macho_ensure_obj(topo_idxs: Vec<i64>, fvec: Vec<Val>, ordered_hashes: XalStrList, src_map: Val, compiler: Vec<Val>, tc_mode: String, cache_dir: String) -> Val {
    let comp_key = al_at(compiler, 1);
    let dbg_p = xal_dbg_mode_p(tc_mode);
    let cwd = (if al_truthy(&(dbg_p)) { xal_dbg_cwd() } else { "" });
    let abs_paths = if al_truthy(&(dbg_p)) {
        xal_dbg_abs_paths(cwd, xal_macho_idx_field(topo_idxs, fvec, 1, None), None)
    } else {
        None
    };
    let dbg_srcs = (if al_truthy(&(dbg_p)) { reverse(abs_paths) } else { None });
    let okey = if al_truthy(&(dbg_p)) {
        xal_hash16_multi(cons(
            "macho-obj-dbg-v1",
            cons(
                comp_key,
                cons("aarch64-apple-darwin", cons(tc_mode, cons(cwd, append(abs_paths, ordered_hashes))))
            )
        ))
    } else {
        xal_hash16_multi(cons("macho-obj-v2", cons(comp_key, cons("aarch64-apple-darwin", cons(tc_mode, ordered_hashes)))))
    };
    let obj_path = xal_path_join(cache_dir, concat("macho_", okey, ".o"));
    let sha_path = xal_path_join(cache_dir, concat("macho_", okey, ".sha256"));
    let c_obj = xal_read_input(obj_path);
    let c_sha = xal_read_input(sha_path);
    let hit_p = if stringp(c_obj) {
        if stringp(c_sha) {
            if al_truthy(&(xal_macho_arm64_valid_p(c_obj))) {
                (xal_sha256_hex(concat("MACHO-OBJ-V2\n", okey, "\n", c_obj)) == c_sha)
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    if al_truthy(&(hit_p)) {
        (obj_path, c_obj, true, None)
    } else {
        let snap0 = al_at(compiler, 0);
        let comp_bytes = al_vec_get_or(compiler, 7, None);
        let comp_bin = (if (stringp(snap0) && (snap0.len() > 0)) { snap0 } else { (if stringp(comp_bytes) { xal_ensure_cached_compiler_snap(cache_dir, comp_key, comp_bytes) } else { None }) });
        if comp_bin.is_none() {
            (None, None, None, "Cannot materialize private compiler snapshot for Mach-O build")
        } else {
            let tmp_tag = sys_time_ns().to_string();
            let stage_dir = concat(obj_path, ".src.", tmp_tag);
            if (!al_truthy(&(sys_mkdir(stage_dir)))) {
                (None, None, None, concat("Cannot create private Mach-O source staging directory: ", stage_dir))
            } else {
                let (staged_paths, serr) = xal_macho_stage_srcs(topo_idxs, fvec, src_map, stage_dir, 0, None);
                if al_truthy(&(serr)) {
                    xal_macho_unlink_list(staged_paths);
                    xal_rm_empty_stage(stage_dir);
                    (None, None, None, serr)
                } else {
                    let tmp_obj = concat(obj_path, ".tmp.", tmp_tag);
                    let single_p = (pairp(staged_paths) && tail(staged_paths).is_none());
                    let tmp_man = (if al_truthy(&(single_p)) { None } else { concat(obj_path, ".man.", tmp_tag) });
                    let _wm = if al_truthy(&(tmp_man)) {
                        bytes_write_file(bytes_concat(xal_macho_man_lines(staged_paths, None)), tmp_man, 384)
                    } else {
                        None
                    };
                    let argv = xal_macho_obj_argv(comp_bin, tc_mode, (if al_truthy(&(tmp_man)) { "--aln-manifest" } else { "--file" }), (if al_truthy(&(tmp_man)) { tmp_man } else { head(staged_paths) }), tmp_obj, cwd, dbg_srcs);
                    let ex = sys_exec(argv, "");
                    if al_truthy(&(tmp_man)) {
                        sys_unlink(tmp_man);
                    }
                    xal_macho_unlink_list(staged_paths);
                    xal_rm_empty_stage(stage_dir);
                    if (!(head(ex) == 0)) {
                        sys_unlink(tmp_obj);
                        (None, None, None, concat("Mach-O arm64 compile failed: ", nth(2, ex), head(tail(ex))))
                    } else {
                        let bs = xal_read_input(tmp_obj);
                        if (!al_truthy(&(xal_macho_arm64_valid_p(bs)))) {
                            sys_unlink(tmp_obj);
                            (None, None, None, "Invalid Mach-O arm64 object emitted")
                        } else {
                            let dig = xal_sha256_hex(concat("MACHO-OBJ-V2\n", okey, "\n", bs));
                            let tmp_sha = concat(sha_path, ".tmp.", tmp_tag);
                            let ch_ok = (head(sys_exec(vec!["/bin/chmod", "0600", tmp_obj], "")) == 0);
                            let pub_ok = if al_truthy(&(ch_ok)) {
                                if al_truthy(&(bytes_write_file(dig, tmp_sha, 384))) {
                                    (if al_truthy(&(sys_rename(tmp_obj, obj_path))) { sys_rename(tmp_sha, sha_path) } else { None })
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            if al_truthy(&(pub_ok)) {
                                (obj_path, bs, None, None)
                            } else {
                                xa_try(
                                    (|| {
                                        sys_unlink(tmp_obj)
                                    })
                                );
                                xa_try(
                                    (|| {
                                        sys_unlink(tmp_sha)
                                    })
                                );
                                (None, None, None, concat("Cannot publish cached Mach-O object: ", obj_path))
                            }
                        }
                    }
                }
            }
        }
    }
}

/// Human-readable label for a link-plan sidecar path based on its target suffix.
// local
fn xal_plan_label(plan_p: String) -> String {
    if (string_find(plan_p, ".win64-link.json", 0) >= 0) {
        "Win64 link plan"
    } else if (string_find(plan_p, ".ios-link.json", 0) >= 0) {
        "iOS link plan"
    } else {
        "Darwin link plan"
    }
}

/// Validate link-plan sidecar path against symlinks, directories, cache aliasing, and input aliasing.
// local
// !caps: (!fs-ro !exec !try)
fn xal_macho_plan_safe_err(plan_p: String, cache_dir: String, key_path: Val, staging_dir: Val, compiler_label: String, manifest_path: String, user_paths: XalStrList) -> Val {
    let lbl = xal_plan_label(plan_p);
    if al_truthy(&(xal_lstat_symlink_p(plan_p))) {
        concat("Refusing symlinked ", lbl, " output: ", plan_p)
    } else if al_truthy(&({
        let st = xal_lstat_or_err(plan_p);
        (if pairp(st) { nth(3, st) } else { None })
    })) {
        concat(lbl, " output is a directory: ", plan_p)
    } else {
        let (calias, cerr) = xal_output_cache_alias(plan_p, cache_dir, key_path, None, staging_dir);
        if al_truthy(&(cerr)) {
            cerr
        } else if al_truthy(&(calias)) {
            calias
        } else {
            let (ialias, ierr) = xal_output_input_alias(plan_p, cons(compiler_label, cons(manifest_path, user_paths)));
            if al_truthy(&(ierr)) {
                ierr
            } else if al_truthy(&(ialias)) {
                concat(lbl, " output aliases a build input: ", ialias)
            } else {
                None
            }
        }
    }
}

/// Publish archive `out-path` and sidecar `plan-p` (each by rename) from a private mode-0700 staging directory, or
/// from temp names inside the preflight-verified private output directory ('priv, zero forks, like xal-publish-elf-with-stage).
// local
// !caps: (!io !fs !exec !try)
fn xal_macho_publish_pair(out_path: String, ar_bytes: String, plan_p: String, plan_json: String, stage_info: Val) -> Val {
    let lbl = xal_plan_label(plan_p);
    let have_stage = (if al_truthy(&(stage_info)) { al_eq(al_at(stage_info, 0), sym("stage")) } else { None });
    let priv_ = (if al_truthy(&(stage_info)) { al_eq(al_at(stage_info, 0), sym("priv")) } else { None });
    let st_res = (if al_truthy(&(have_stage)) { cons(al_at(stage_info, 1), None) } else { (if al_truthy(&(priv_)) { cons(al_at(stage_info, 1), None) } else { {
        let (d, e) = xal_output_staging(out_path);
        cons(d, e)
    } }) });
    let staging = head(st_res);
    let serr = tail(st_res);
    if al_truthy(&(serr)) {
        serr
    } else {
        let odir = (if al_truthy(&(priv_)) { staging } else { xal_path_dirname(staging) });
        let ts = sys_time_ns().to_string();
        let ar_tmp = if al_truthy(&(priv_)) {
            xal_path_join(odir, concat(".tmp_mar_", ts, "_", (&xal_hash16(out_path)[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
        } else {
            xal_path_join(staging, "archive.a")
        };
        let pl_tmp = if al_truthy(&(priv_)) {
            xal_path_join(odir, concat(".tmp_mpl_", ts, "_", (&xal_hash16(plan_p)[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
        } else {
            xal_path_join(staging, "plan.json")
        };
        let ar_dst = xal_path_join(odir, xal_path_basename(out_path));
        let pl_dst = xal_path_join(odir, xal_path_basename(plan_p));
        let w_ar = xa_try(
            (|| {
                bytes_write_file(ar_bytes, ar_tmp, 420)
            })
        );
        let w_pl = if (al_eq(al_at(w_ar, 0), sym("ok")) && al_truthy(&(al_at(w_ar, 1)))) {
            xa_try(
                (|| {
                    bytes_write_file(plan_json, pl_tmp, 420)
                })
            )
        } else {
            vec![sym("err"), None]
        };
        let err = (if (!(al_eq(al_at(w_ar, 0), sym("ok")) && al_truthy(&(al_at(w_ar, 1))))) { concat("Cannot write archive: ", out_path) } else { (if (!(al_eq(al_at(w_pl, 0), sym("ok")) && al_truthy(&(al_at(w_pl, 1))))) { concat("Cannot write ", lbl, ": ", plan_p) } else { (if (!(al_truthy(&(sys_rename(ar_tmp, ar_dst))))) { concat("Cannot publish archive: ", out_path) } else { (if (!(al_truthy(&(sys_rename(pl_tmp, pl_dst))))) { concat("Cannot publish ", lbl, ": ", plan_p) } else { None }) }) }) });
        if al_truthy(&(err)) {
            xa_try(
                (|| {
                    sys_unlink(ar_tmp)
                })
            );
            xa_try(
                (|| {
                    sys_unlink(pl_tmp)
                })
            );
        }
        if (al_truthy(&(have_stage)) || al_truthy(&(priv_))) {
            None;
        } else {
            xal_rm_empty_stage(staging);
        }
        err
    }
}

/// True when `p` is an absolute path to a regular executable file accessible via `sys-stat`.
// local
// !caps: (!fs-ro !try)
fn xal_darwin_exec_file_p(p: String) -> bool {
    if stringp(p) {
        if (p.len() > 0) {
            if (al_at(p, 0) == 47) {
                {
                    let st = xal_stat_quiet(p);
                    (pairp(st) && (((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 73) == 0))))
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Locate `dsymutil` via absolute executable `$DSYMUTIL`, `/usr/bin/dsymutil`, `/opt/llvm/bin/dsymutil`, or `PATH`, returning `""` if absent.
// local
// !caps: (!fs-ro !exec !try)
fn xal_darwin_find_dsymutil() -> String {
    let ev = xal_getenv("DSYMUTIL");
    if (stringp(ev) && al_truthy(&(xal_darwin_exec_file_p(ev)))) {
        ev
    } else if al_truthy(&(xal_darwin_exec_file_p("/usr/bin/dsymutil"))) {
        "/usr/bin/dsymutil"
    } else if al_truthy(&(xal_darwin_exec_file_p("/opt/llvm/bin/dsymutil"))) {
        "/opt/llvm/bin/dsymutil"
    } else {
        let r = sys_exec(vec!["/bin/sh", "-c", "command -v dsymutil 2>/dev/null || true"], "");
        let o0 = (if (head(r) == 0) { head(tail(r)) } else { "" });
        let n = o0.len();
        let o = if ((n > 1) && (al_at(o0, al_wrap((n - 1))) == 10)) {
            (&o0[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            o0
        };
        if al_truthy(&(xal_darwin_exec_file_p(o))) {
            o
        } else {
            ""
        }
    }
}

/// Run `dsymutil` inside the private staging dir, verify success, then publish `<out>` and `<out>.dSYM` safely.
// local
// !caps: (!fs !exec !try)
fn xal_darwin_finish_dsym(dsymutil: String, staged_exe: String, staged_dsym: String, staged_obj: String, out_dst: String) -> Val {
    let dsym_dst = concat(out_dst, ".dSYM");
    let dx = sys_exec(vec![dsymutil, "-o", staged_dsym, staged_exe], "");
    xa_try(
        (|| {
            sys_unlink(staged_obj)
        })
    );
    if (!(head(dx) == 0)) {
        concat("dsymutil failed: ", nth(2, dx), head(tail(dx)))
    } else if xal_stat_quiet(staged_dsym).is_none() {
        concat("dsymutil did not produce expected bundle: ", dsym_dst)
    } else if al_truthy(&(xal_lstat_symlink_p(out_dst))) {
        concat("Refusing symlinked Darwin output: ", out_dst)
    } else if al_truthy(&({
        let ost = xal_lstat_or_err(out_dst);
        (if pairp(ost) { nth(3, ost) } else { None })
    })) {
        concat("Darwin output is a directory: ", out_dst)
    } else if al_truthy(&(xal_lstat_symlink_p(dsym_dst))) {
        concat("Refusing symlinked dSYM output: ", dsym_dst)
    } else {
        if pairp(xal_lstat_or_err(dsym_dst)) {
            xal_rm_temp_dir(dsym_dst);
        }
        if (!(al_truthy(&(sys_rename(staged_dsym, dsym_dst))))) {
            concat("Cannot publish dSYM bundle: ", dsym_dst)
        } else if (!(al_truthy(&(sys_rename(staged_exe, out_dst))))) {
            xal_rm_temp_dir(dsym_dst);
            concat("Cannot publish Darwin executable: ", out_dst)
        } else {
            None
        }
    }
}

/// Link a cached `-g` Mach-O arm64 `.o` on macOS inside a private `mkdtemp` staging dir and publish `<out>` + `<out>.dSYM`.
// local
// !caps: (!io !fs !exec !try)
fn xal_darwin_link_dbg(out_path: String, obj_bytes: String, stage_info: Val) -> Val {
    let dsym_out = concat(out_path, ".dSYM");
    let base = xal_path_basename(out_path);
    let dsymutil = xal_darwin_find_dsymutil();
    if ((base == "") || (base == ".") || (base == "..")) {
        concat("Invalid Darwin output path: ", out_path)
    } else if al_truthy(&(xal_lstat_symlink_p(out_path))) {
        concat("Refusing symlinked Darwin output: ", out_path)
    } else if al_truthy(&(xal_lstat_symlink_p(dsym_out))) {
        concat("Refusing symlinked dSYM output: ", dsym_out)
    } else if (dsymutil == "") {
        "-g direct Darwin linking requires 'dsymutil' to generate <out>.dSYM (install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)"
    } else {
        let have_stage = (if al_truthy(&(stage_info)) { al_eq(al_at(stage_info, 0), sym("stage")) } else { None });
        let st_res = if al_truthy(&(have_stage)) {
            cons(al_at(stage_info, 1), None)
        } else {
            {
                let (d, e) = xal_output_staging(out_path);
                cons(d, e)
            }
        };
        let staging = head(st_res);
        let serr = tail(st_res);
        if al_truthy(&(serr)) {
            serr
        } else {
            let odir = xal_path_dirname(staging);
            let ts = sys_time_ns().to_string();
            let staged_obj = xal_path_join(staging, concat(".tmp_mobj_", ts, ".o"));
            let staged_exe = xal_path_join(staging, base);
            let staged_dsym = xal_path_join(staging, concat(base, ".dSYM"));
            let out_dst = xal_path_join(odir, base);
            let w_obj = xa_try(
                (|| {
                    bytes_write_file(obj_bytes, staged_obj, 384)
                })
            );
            let err = if (!(al_eq(al_at(w_obj, 0), sym("ok")) && al_truthy(&(al_at(w_obj, 1))))) {
                concat("Cannot stage Mach-O -g object for Darwin link: ", staged_obj)
            } else {
                {
                    let lx = sys_exec(vec!["clang", "-arch", "arm64", "-Wl,-dead_strip", staged_obj, "-o", staged_exe], "");
                    if (!(head(lx) == 0)) {
                        concat("clang arm64 link failed: ", nth(2, lx), head(tail(lx)))
                    } else {
                        xal_darwin_finish_dsym(dsymutil, staged_exe, staged_dsym, staged_obj, out_dst)
                    }
                }
            };
            if al_truthy(&(err)) {
                xal_rm_temp_dir(staging);
            } else if al_truthy(&(have_stage)) {
                None;
            } else {
                xal_rm_empty_stage(staging);
            }
            err
        }
    }
}

/// Link a cached non-debug Mach-O arm64 `.o` on macOS into a private staging dir and atomically rename to `out-path`.
// local
// !caps: (!io !fs !exec !try)
fn xal_darwin_link_plain(out_path: String, obj_path: String, stage_info: Val) -> Val {
    let base = xal_path_basename(out_path);
    if ((base == "") || (base == ".") || (base == "..")) {
        concat("Invalid Darwin output path: ", out_path)
    } else if al_truthy(&(xal_lstat_symlink_p(out_path))) {
        concat("Refusing symlinked Darwin output: ", out_path)
    } else {
        let have_stage = (if al_truthy(&(stage_info)) { al_eq(al_at(stage_info, 0), sym("stage")) } else { None });
        let st_res = if al_truthy(&(have_stage)) {
            cons(al_at(stage_info, 1), None)
        } else {
            {
                let (d, e) = xal_output_staging(out_path);
                cons(d, e)
            }
        };
        let staging = head(st_res);
        let serr = tail(st_res);
        if al_truthy(&(serr)) {
            serr
        } else {
            let odir = xal_path_dirname(staging);
            let staged_exe = xal_path_join(staging, base);
            let out_dst = xal_path_join(odir, base);
            let lx = sys_exec(vec!["clang", "-arch", "arm64", "-Wl,-dead_strip", obj_path, "-o", staged_exe], "");
            let err = (if (!(head(lx) == 0)) { concat("clang arm64 link failed: ", nth(2, lx)) } else { (if al_truthy(&(xal_lstat_symlink_p(out_dst))) { concat("Refusing symlinked Darwin output: ", out_dst) } else { (if (!(al_truthy(&(sys_rename(staged_exe, out_dst))))) { concat("Cannot publish Darwin executable: ", out_dst) } else { None }) }) });
            if al_truthy(&(err)) {
                xal_rm_temp_dir(staging);
            } else if al_truthy(&(have_stage)) {
                None;
            } else {
                xal_rm_empty_stage(staging);
            }
            err
        }
    }
}

/// Incremental Mach-O frontend + object cache builder for `--target aarch64-apple-darwin`.
/// Caches per-module metadata/parse results + whole-program Mach-O `.o` object, and emits a valid
/// Apple/BSD `__.SYMDEF SORTED` `.a` archive + `.darwin-link.json` (or links directly on macOS).
// !caps: (!io !fs !exec !actors !try)
pub fn xal_build_macho_manifest(manifest_path: String, out_path: String, compiler: Vec<Val>, cache_dir: String, wb_pair: XalIntPair, t_tot0: i64) -> Val {
    let nw = (if (head(wb_pair) <= 0) { xal_default_workers() } else { head(wb_pair) });
    let comp_key = al_at(compiler, 1);
    let compiler_label = al_at(compiler, 2);
    let key_path = al_vec_get_or(compiler, 5, None);
    let staging_dir = al_vec_get_or(compiler, 6, None);
    let stage_info = al_vec_get_or(compiler, 8, None);
    let pre_upaths = al_vec_get_or(compiler, 9, None);
    let tc_mode = al_vec_get_or(compiler, 10, "");
    let dbg_p = xal_dbg_mode_p(tc_mode);
    let acr_m = xal_acr_mode_of(tc_mode);
    let t_scan0 = sys_time_ns();
    if (!(acr_m == "")) {
        xal_fail_staged(
            stage_info,
            "--acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link"
        )
    } else {
        let (user_paths, merr) = (if al_truthy(&(pre_upaths)) { (pre_upaths, None) } else { xal_read_manifest(manifest_path) });
        if al_truthy(&(merr)) {
            xal_fail_staged(stage_info, merr)
        } else {
            let is_ar_out = (
                (out_path.len() >= 2) &&
                ((&out_path[al_wrap((out_path.len() - 2))..out_path.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ".a")
            );
            let use_darwin_ld = (if al_truthy(&(xal_host_darwin_p())) { (!al_truthy(&(is_ar_out))) } else { None });
            let plan_p = concat(out_path, ".darwin-link.json");
            let plan_err = if al_truthy(&(use_darwin_ld)) {
                None
            } else {
                xal_macho_plan_safe_err(plan_p, cache_dir, key_path, staging_dir, compiler_label, manifest_path, user_paths)
            };
            if al_truthy(&(plan_err)) {
                xal_fail_staged(stage_info, plan_err)
            } else {
                let (fstats, src_map, ferr) = xal_hash_all_sources_with_srcs(user_paths, nw);
                if al_truthy(&(ferr)) {
                    xal_fail_staged(stage_info, ferr)
                } else {
                    let fvec = apply(vec, fstats);
                    let n_user = fvec.len();
                    let (metas, mod_owner, parse_hits, parse_misses) = xal_macho_load_metas_loop(0, n_user, fvec, src_map, comp_key, cache_dir, None, HashMap::new(), 0, 0);
                    let scan_ns = al_wrap((sys_time_ns() - t_scan0));
                    let t_comp0 = sys_time_ns();
                    let topo_idxs = xal_macho_topo_all(0, n_user, metas, mod_owner, HashMap::new(), None);
                    let ord_hashes = xal_macho_idx_field(topo_idxs, fvec, 4, None);
                    let (obj_path, obj_bytes, obj_hit, oerr) = xal_macho_ensure_obj(topo_idxs, fvec, ord_hashes, src_map, compiler, tc_mode, cache_dir);
                    if al_truthy(&(oerr)) {
                        xal_fail_staged(stage_info, oerr)
                    } else {
                        let comp_ns = al_wrap((sys_time_ns() - t_comp0));
                        let t_lnk0 = sys_time_ns();
                        let link_err = (if (al_truthy(&(use_darwin_ld)) && al_truthy(&(dbg_p))) { xal_darwin_link_dbg(out_path, obj_bytes, stage_info) } else { (if al_truthy(&(use_darwin_ld)) { xal_darwin_link_plain(out_path, obj_path, stage_info) } else { {
                            let ar_bytes = xal_bsd_ar_pack("app.o", obj_bytes);
                            let plan_json = xal_macho_link_plan_json(out_path, obj_path, parse_hits, parse_misses, obj_hit, dbg_p);
                            xal_macho_publish_pair(out_path, ar_bytes, plan_p, plan_json, stage_info)
                        } }) });
                        if al_truthy(&(link_err)) {
                            xal_fail_staged(stage_info, link_err)
                        } else {
                            let lnk_ns = al_wrap((sys_time_ns() - t_lnk0));
                            let tot_ns = al_wrap((sys_time_ns() - t_tot0));
                            let out_bs = al_or(xal_read_input(out_path), || "");
                            let out_sz = out_bs.len();
                            xal_cleanup_stage_info(stage_info);
                            (vec![
                                out_path,
                                manifest_path,
                                compiler_label,
                                cache_dir,
                                n_user,
                                n_user,
                                None,
                                parse_hits,
                                parse_misses,
                                parse_hits,
                                parse_misses,
                                obj_hit,
                                None,
                                al_wrap(al_div(al_wrap((scan_ns + 50000)), 100000)),
                                al_wrap(al_div(al_wrap((comp_ns + 50000)), 100000)),
                                0,
                                al_wrap(al_div(al_wrap((lnk_ns + 50000)), 100000)),
                                al_wrap(al_div(al_wrap((tot_ns + 50000)), 100000)),
                                out_sz,
                                obj_bytes.len(),
                                0,
                                0,
                                0,
                                0,
                                0,
                                "aarch64-apple-darwin",
                                (if al_truthy(&(use_darwin_ld)) { "" } else { plan_p })
                            ], None)
                        }
                    }
                }
            }
        }
    }
}

