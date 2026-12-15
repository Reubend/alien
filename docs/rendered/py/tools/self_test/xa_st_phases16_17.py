# [Alien pure view (python) | 49 fns, 0 structs | 27 effectful]
# effects: sys-exec=6
from __future__ import annotations
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Execute a compiled binary with `ALIEN_GC_STATS=1 ALIEN_PROFILE_JSON=1` and parse `GC_COLLECTIONS=` and `ALLOC_BYTES=`.
# !caps: !exec
def xat_run_env_stats(bin, args, label):
    cmd = append(
        [
            "/bin/sh",
            "-c",
            "bin=\"$1\"; shift; ALIEN_GC_STATS=1 ALIEN_PROFILE_JSON=1 exec \"$bin\" \"$@\"",
            "_",
            bin
        ],
        args
    )
    res = sys_exec(cmd, "")
    rc = head(res)
    out = head(tail(res))
    err = nth(2, res)
    if (not al_num_eq(rc, 0)):
        return ((label + " exited rc=" + str(rc) + " out=" + xat_trunc(out, 160) + " err=" + xat_trunc(err, 160)), 0, -1, out, err)
    else:
        return (None, xat_extract_int_after(err, "GC_COLLECTIONS="), xat_extract_int_after(err, "ALLOC_BYTES="), out, err)

# Return the Phase 16A fixture exercising dual `$u` unboxed i64, overflow traps, shrink-wrapping, 29-sym `case`, HAMT symbol inline, and GPR LICM.
def xat_p15a_src():
    return string_join(
        [
            "(struct p15box (a i64) (b i64) (lbl str))",
            "(def- p15-add-i64 ((a i64) (b i64)) -> i64 (fx+ a b))",
            "(def- p15-need-i64 ((x i64)) -> i64",
            "  (if (fx= x -999999) 0 (fx+ x 1)))",
            "(def- p15-u-loop ((i i64) (n i64) (acc i64)) -> i64",
            "  (if (fx>= i n) acc (p15-u-loop (fx+ i 1) n (p15-add-i64 acc i))))",
            "(def- p15-sw-leaf (x y)",
            "  (if (pairp x)",
            "    (if (fx< y 10) (car x) y)",
            "    (if (null x) -1 (if (fx= y 0) 99 y))))",
            "(def- p15-sw-shad-param (pairp v)",
            "  (if (pairp v) 10 20))",
            "(def- p15-sw-shad-let (x)",
            "  (let ((pairp (lambda (v) (eq v 77))))",
            "    (if (pairp x) 111 222)))",
            "(def- p15-symcase (s)",
            "  (case s",
            "    (car 1) (cdr 2) (cond 3) (cons 4) (<= 5) (>= 6)",
            "    (quote 7) (if 8) (let 9) (let* 10) (and 11) (or 12)",
            "    (case 13) (lambda 14) (progn 15) (setq 16) (while 17)",
            "    (def 18) (def- 19) (defun 20) (struct 21) (data 22)",
            "    (match 23) (vec 24) (map 25) (list 26) (null 27)",
            "    (not 28) (eq 29) (else 999)))",
            "(def- p15-symcase-all (xs acc)",
            "  (if (null xs) (reverse acc)",
            "    (p15-symcase-all (cdr xs) (cons (p15-symcase (car xs)) acc))))",
            "(def- p15-hamt-fill ((i i64) (n i64) (m map)) -> map",
            "  (if (fx>= i n) m (p15-hamt-fill (fx+ i 1) n (put m (sym (cat \"hk-\" (str i))) (fx+ (fx* i 3) 1)))))",
            "(def- p15-hamt-chk ((i i64) (n i64) (m map)) -> bool",
            "  (if (fx>= i n) t",
            "    (let ((k (sym (cat \"hk-\" (str i)))))",
            "      (if (and (has m k) (fx= (get m k) (fx+ (fx* i 3) 1)))",
            "        (p15-hamt-chk (fx+ i 1) n m)",
            "        nil))))",
            "(def- p15-hamt-dyn ((m map) k)",
            "  (list (has m k) (get m k)))",
            "(def- p15-licm-loop ((i i64) (n i64) (v vec) (bx p15box) (s str) (iv i64-vec) (acc i64)) -> i64",
            "  (if (fx>= i n) acc",
            "    (p15-licm-loop (fx+ i 1) n v bx s iv",
            "      (fx+ acc (fx+ (vec-len v) (fx+ (len s) (fx+ (i64-vec-len iv) (fx+ (p15box-a bx) (p15box-b bx)))))))))",
            "(def p15a-run () !try",
            "  (let* ((u-sum (p15-u-loop 0 200 0))",
            "         (u-ok (p15-need-i64 41))",
            "         (big (+ 4611686018427387904 4611686018427387904))",
            "         (tbig1 (xa-try (lambda () (p15-need-i64 big))))",
            "         (tbig2 (xa-try (lambda () (funcall p15-need-i64 big))))",
            "         (ok-big1 (and (vecp tbig1) (and (eq (at tbig1 0) 'err) (fx>= (string-find (at tbig1 1) \"i64 overflow\" 0) 0))))",
            "         (ok-big2 (and (vecp tbig2) (and (eq (at tbig2 0) 'err) (fx>= (string-find (at tbig2 1) \"i64 overflow\" 0) 0))))",
            "         (sw-res (list (p15-sw-leaf '(7 8) 3) (p15-sw-leaf '(7 8) 20) (p15-sw-leaf nil 0) (p15-sw-leaf 5 0) (p15-sw-leaf 5 4)))",
            "         (sw-shad (list (p15-sw-shad-param (lambda (z) (fx= z 5)) 5)",
            "                        (p15-sw-shad-param (lambda (z) (fx= z 5)) 6)",
            "                        (p15-sw-shad-let '(1 2))",
            "                        (p15-sw-shad-let 77)))",
            "         (kws '(car cdr cond cons <= >= quote if let let* and or case lambda progn setq while def def- defun struct data match vec map list null not eq))",
            "         (sc-hits (p15-symcase-all kws nil))",
            "         (sc-miss (p15-symcase-all (list 42 \"car\" '(car) nil t 'unknown 'foo 'c 'ca 'carx 'con 'consx '>=x) nil))",
            "         (msmall (put (put (put (put (put (map) 'alpha 10) 'beta 20) 'gamma 30) 'delta 40) 'epsilon 50))",
            "         (mmix (put (put (put msmall \"strk\" 91) 42 92) nil 93))",
            "         (mbig (p15-hamt-fill 0 128 (map)))",
            "         (hamt-res (list (has msmall 'alpha) (get msmall 'alpha) (has msmall 'zeta) (get msmall 'zeta)",
            "                         (p15-hamt-dyn mmix 'beta) (p15-hamt-dyn mmix \"strk\")",
            "                         (p15-hamt-dyn mmix 42) (p15-hamt-dyn mmix nil) (p15-hamt-dyn mmix 'nope)",
            "                         (p15-hamt-chk 0 128 mbig) (has mbig 'hk-999) (get mbig 'hk-127)))",
            "         (licm-s (p15-licm-loop 0 500 (vec 1 2 3 4 5) (make-p15box 10 15 \"tag\") \"abcdefg\" (i64-vec-make 3 1) 0)))",
            "    (list u-sum u-ok ok-big1 ok-big2 sw-res sw-shad sc-hits sc-miss hamt-res licm-s)))"
        ],
        "\n"
    )

# Return expected output for `p15a-run`.
def xat_p15a_exp():
    return ("(19900 42 t t (7 20 -1 99 4) (10 20 222 111)" + " (1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29)" + " (999 999 999 999 999 999 999 999 999 999 999 999 999)" + " (t 10 nil nil (t 20) (t 91) (t 92) (t 93) (nil nil) t nil 382)" + " 20000)")

# Return the Phase 16B fixture testing cross-call `$f64` ABI, `p15rf` GC64K churn, scalar replacement (cons/vec/struct/data + L2R order), and f64 cmp.
def xat_p15b_src():
    return string_join(
        [
            "(struct p15sra-st (x i64) (y i64))",
            "(struct p15sra-fst (x f64) (y f64))",
            "(struct p15rf (a f64) (b f64))",
            "(data p15sra-adt (PSNone) (PSPair (a i64) (b i64)))",
            "(def- p15-f64-k ((x f64) (y f64) (z f64) (n i64)) -> f64",
            "  (if (fx<= n 0) (f64+ x (f64* y z))",
            "    (p15-f64-k (f64+ x (f64/ (f64 1) (f64 8))) (f64+ y (f64/ (f64 1) (f64 4))) z (fx- n 1))))",
            "(def- p15-f64-loop ((i i64) (n i64) (acc f64)) -> f64",
            "  (if (fx>= i n) acc",
            "    (p15-f64-loop (fx+ i 1) n (p15-f64-k acc (f64/ (f64 1) (f64 2)) (f64/ (f64 1) (f64 2)) 3))))",
            "(def- p15-rf-vec-read ((v vec) (x any) (k f64)) -> f64",
            "  (let ((s1 (vec-ref v 0))",
            "        (s2 (at x 1)))",
            "    (if (vecp (car (at v 2)))",
            "      (f64+ k (f64+ (p15rf-a s1) (f64+ (p15rf-b s1) (f64+ (p15rf-a s2) (p15rf-b s2)))))",
            "      (f64 -1))))",
            "(def- p15-rf-dot ((s1 p15rf) (s2 p15rf)) -> f64",
            "  (f64+ (f64* (p15rf-a s1) (p15rf-a s2)) (f64* (p15rf-b s1) (p15rf-b s2))))",
            "(def- p15-rf-keep ((v vec) (s p15rf) (x any)) -> f64",
            "  (f64+ (p15rf-a s) (f64+ (p15rf-b (vec-ref v 0)) (p15rf-a (at x 1)))))",
            "(def- p15-rf-churn ((i i64) (n i64) (acc f64)) -> f64",
            "  (if (fx>= i n) acc",
            "    (let* ((s1 (make-p15rf (f64 1) (f64 2)))",
            "           (s2 (make-p15rf (f64 3) (f64 4)))",
            "           (trash (cons (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3)) (list 'gc-churn (str i))))",
            "           (holder (vec s1 s2 trash)))",
            "      (p15-rf-churn (fx+ i 1) n",
            "        (f64+ acc (f64+ (p15-rf-vec-read holder holder (f64 0))",
            "                        (f64+ (p15-rf-dot (vec-ref holder 0) (at holder 1))",
            "                              (p15-rf-keep holder s1 holder))))))))",
            "(def- p15-sra-cons ((a i64) (b i64)) -> i64",
            "  (let ((p (cons (fx+ a 1) (fx+ b 2)))) (fx+ (car p) (cdr p))))",
            "(def- p15-sra-vec ((a i64) (b i64)) -> i64",
            "  (let ((v (vec a b (fx+ a b)))) (fx+ (vec-ref v 2) (fx+ (vec-ref v 1) (vec-ref v 0)))))",
            "(def- p15-sra-struct ((a i64) (b i64)) -> i64",
            "  (let ((s (make-p15sra-st (fx* a 2) (fx* b 3)))",
            "        (fs (make-p15sra-fst (f64 a) (f64 b))))",
            "    (fx+ (fx+ (p15sra-st-y s) (p15sra-st-x s)) (f64->int (f64+ (p15sra-fst-x fs) (p15sra-fst-y fs))))))",
            "(def- p15-sra-data ((a i64) (b i64)) -> i64",
            "  (let ((d (PSPair (fx+ a 5) (fx+ b 7))))",
            "    (fx+ (pspair-b d) (pspair-a d))))",
            "(def- p15-sra-drain2 () !actors",
            "  (let* ((a (recv)) (b (recv))) (fx+ (fx* a 10) b)))",
            "(def- p15-sra-drain3 () !actors",
            "  (let* ((a (recv)) (b (recv)) (c (recv))) (fx+ (fx* (fx+ (fx* a 10) b) 10) c)))",
            "(def- p15-sra-order () (!actors !try)",
            "  (let* ((me (self))",
            "         (pc (cons (progn (send me 1) 10)",
            "                   (progn (send me 2) 20)))",
            "         (lc (p15-sra-drain2))",
            "         (vc (+ (cdr pc) (car pc)))",
            "         (pv (vec (progn (send me 1) 100)",
            "                  (progn (send me 2) 200)",
            "                  (progn (send me 3) 300)))",
            "         (lv (p15-sra-drain3))",
            "         (vv (+ (vec-ref pv 2) (+ (vec-ref pv 1) (vec-ref pv 0))))",
            "         (ps (make-p15sra-st (progn (send me 1) 7)",
            "                             (progn (send me 2) 8)))",
            "         (ls (p15-sra-drain2))",
            "         (vs (+ (p15sra-st-y ps) (p15sra-st-x ps)))",
            "         (pd (PSPair (progn (send me 1) 9)",
            "                     (progn (send me 2) 11)))",
            "         (ld (p15-sra-drain2))",
            "         (vd (+ (pspair-b pd) (pspair-a pd)))",
            "         (tverr (xa-try (lambda () (let ((v (vec (error \"e-first\") (error \"e-second\")))) (vec-ref v 1))))))",
            "    (list lc vc lv vv ls vs ld vd",
            "          (and (vecp tverr) (and (eq (at tverr 0) 'err) (fx>= (string-find (at tverr 1) \"e-first\" 0) 0))))))",
            "(def- p15-sra-loop ((i i64) (n i64) (acc i64)) -> i64",
            "  (if (fx>= i n) acc",
            "    (p15-sra-loop (fx+ i 1) n",
            "      (fx+ acc (fx+ (p15-sra-cons i 1) (fx+ (p15-sra-vec i 2) (fx+ (p15-sra-struct i 3) (p15-sra-data i 4))))))))",
            "(def- p15-f64-le-trap ((x f64) (p vec)) -> f64",
            "  (if (<= (f64+ x x) x) (f64+ x (f64 1)) (f64 (vec-len p))))",
            "(def- p15-f64-cmp-ok ((x f64) (p vec)) -> f64",
            "  (if (< (f64+ x x) x) (f64+ x (f64 1)) (if (> x (f64 0)) (f64 (vec-len p)) (f64 -1))))",
            "(def- p15-f64-xmm-clob ((x f64) (y f64)) -> f64",
            "  (f64+ x (if (f64< x y) (f64 1) (f64 2))))",
            "(def- p15-f64-parlet ((x f64) (y f64)) -> f64",
            "  (let ((w (let ((a x)) a)))",
            "    (if (< (let ((b w)) b) y) (f64+ w (f64 1)) (f64+ w (f64 2)))))",
            "(def p15b-f64-only ()",
            "  (f64->int (p15-f64-loop 0 3000 (f64 0))))",
            "(def p15-g64-k (x y z n)",
            "  (if (fx<= n 0) (f64+ x (f64* y z))",
            "    (p15-g64-k (f64+ x (f64/ (f64 1) (f64 8))) (f64+ y (f64/ (f64 1) (f64 4))) z (fx- n 1))))",
            "(def p15-g64-loop (i n acc)",
            "  (if (fx>= i n) acc",
            "    (p15-g64-loop (fx+ i 1) n (p15-g64-k acc (f64/ (f64 1) (f64 2)) (f64/ (f64 1) (f64 2)) 3))))",
            "(def p15b-f64-boxed ()",
            "  (f64->int (p15-g64-loop 0 3000 (f64 0))))",
            "(def p15b-run () (!actors !try)",
            "  (let ((tle (xa-try (lambda () (p15-f64-le-trap (f64 -3) (vec 1 2 3))))))",
            "    (list (f64->int (p15-f64-loop 0 3000 (f64 0)))",
            "          (p15-sra-loop 0 20 0)",
            "          (p15-sra-order)",
            "          (f64->int (p15-rf-churn 0 1200 (f64 0)))",
            "          (list (and (vecp tle) (and (eq (at tle 0) 'err) (fx>= (string-find (at tle 1) \"Expected integer\" 0) 0)))",
            "                (f64->int (p15-f64-cmp-ok (f64 -3) (vec 1 2 3)))",
            "                (f64->int (p15-f64-cmp-ok (f64 2) (vec 1 2 3 4)))",
            "                (f64->int (p15-f64-xmm-clob (f64 3) (f64 5)))",
            "                (f64->int (p15-f64-xmm-clob (f64 7) (f64 2)))",
            "                (f64->int (p15-f64-parlet (f64 3) (f64 5)))",
            "                (f64->int (p15-f64-parlet (f64 7) (f64 2)))))))"
        ],
        "\n"
    )

# Return the Phase 16C bounds-check elimination fixture (vec/i64-vec/f64-vec/u8-vec/str, rebinding, `requires` OOB, and shadowed let-len guards).
def xat_p15c_src():
    return string_join(
        [
            "(def- p15-bce-vec ((v vec) (i i64) (acc i64)) -> i64",
            "  (if (and (fx>= i 0) (fx< i (vec-len v)))",
            "    (p15-bce-vec v (fx+ i 1) (fx+ acc (vec-ref v i)))",
            "    acc))",
            "(def- p15-bce-i64v ((v i64-vec) (i i64) (n i64) (acc i64)) -> i64",
            "  (if (and (fx>= i 0) (fx< i n))",
            "    (if (fx<= n (i64-vec-len v))",
            "      (p15-bce-i64v v (fx+ i 1) n (fx+ acc (i64-vec-ref v i)))",
            "      acc)",
            "    acc))",
            "(def- p15-bce-f64v ((v f64-vec) (i i64) (acc f64)) -> f64",
            "  (if (and (fx>= i 0) (fx< i (f64-vec-len v)))",
            "    (p15-bce-f64v v (fx+ i 1) (f64+ acc (f64-vec-ref v i)))",
            "    acc))",
            "(def- p15-bce-u8v ((v u8-vec) (i i64) (acc i64)) -> i64",
            "  (if (and (fx>= i 0) (fx< i (u8-vec-len v)))",
            "    (p15-bce-u8v v (fx+ i 1) (fx+ acc (u8-vec-ref v i)))",
            "    acc))",
            "(def- p15-bce-str ((s str) (i i64) (acc i64)) -> i64",
            "  (if (and (fx>= i 0) (fx< i (len s)))",
            "    (p15-bce-str s (fx+ i 1) (fx+ acc (at s i)))",
            "    acc))",
            "(def- p15-bce-rebind ((v vec) (k i64))",
            "  (let ((i k))",
            "    (if (and (fx>= i 0) (fx< i (vec-len v)))",
            "      (let ((i 99)) (vec-ref v i))",
            "      0)))",
            "(def- p15-bce-req-oob ((v vec) (i i64))",
            "  (requires (and (fx>= i 0) (fx< i (vec-len v))))",
            "  (vec-ref v i))",
            "(def- p15-bce-let-shad ((v i64-vec) (i i64)) -> i64",
            "  (let ((n (i64-vec-len v)) (v (i64-vec-make 1 42)))",
            "    (if (and (fx>= i 0) (fx< i n)) (i64-vec-ref v i) 0)))",
            "(def- p15-bce-let-shad-f64 ((v f64-vec) (i i64)) -> f64",
            "  (let ((n (f64-vec-len v)) (v (f64-vec-from-list (list (f64 42)))))",
            "    (if (and (fx>= i 0) (fx< i n)) (f64-vec-ref v i) (f64 0))))",
            "(def p15c-run () !try",
            "  (let* ((v (vec 10 20 30 40))",
            "         (iv (i64-vec-from-list '(1 2 3 4 5)))",
            "         (fv (f64-vec-from-list (list (f64 1) (f64 2) (f64 3) (f64 4))))",
            "         (uv (u8-vec-from-list '(10 20 30 40 50)))",
            "         (iv10 (i64-vec-make 10 7))",
            "         (fv10 (f64-vec-from-list (list (f64 1) (f64 2) (f64 3) (f64 4) (f64 5) (f64 6) (f64 7) (f64 8) (f64 9) (f64 10))))",
            "         (tmut (xa-try (lambda () (p15-bce-rebind v 1))))",
            "         (treq (xa-try (lambda () (p15-bce-req-oob v 10))))",
            "         (tlsh (xa-try (lambda () (p15-bce-let-shad iv10 5))))",
            "         (tlshf (xa-try (lambda () (p15-bce-let-shad-f64 fv10 5))))",
            "         (ok-mut (and (vecp tmut) (and (eq (at tmut 0) 'err) (fx>= (string-find (at tmut 1) \"out of bounds\" 0) 0))))",
            "         (ok-req (and (vecp treq) (and (eq (at treq 0) 'err) (fx>= (string-find (at treq 1) \"out of bounds\" 0) 0))))",
            "         (ok-lsh (and (vecp tlsh) (and (eq (at tlsh 0) 'err) (fx>= (string-find (at tlsh 1) \"out of bounds\" 0) 0))))",
            "         (ok-lshf (and (vecp tlshf) (and (eq (at tlshf 0) 'err) (fx>= (string-find (at tlshf 1) \"out of bounds\" 0) 0)))))",
            "    (list (p15-bce-vec v 0 0)",
            "          (p15-bce-i64v iv 0 5 0)",
            "          (f64->int (p15-bce-f64v fv 0 (f64 0)))",
            "          (p15-bce-u8v uv 0 0)",
            "          (p15-bce-str \"ABC\" 0 0)",
            "          ok-mut ok-req ok-lsh ok-lshf)))"
        ],
        "\n"
    )

# Return the Phase 16D 8/32-wide AVX2 packed-vector fixture (`f32-vec`, `i32-vec`, `u8-vec` math, wrap, poly ops, HAMT, FBIP, traps, and actors).
def xat_p15d_src():
    return string_join([
        "(def- p15-rep ((i i64) (n i64) (base i64) (acc list)) -> list",
        "  (if (fx>= i n) (reverse acc) (p15-rep (fx+ i 1) n base (cons (fx+ base i) acc))))",
        "(def- p15-rep-f64 ((i i64) (n i64) (acc list)) -> list",
        "  (if (fx>= i n) (reverse acc) (p15-rep-f64 (fx+ i 1) n (cons (f64 (fxmod i 4)) acc))))",
        "(def- p15-chk-i32-all ((v i32-vec) (i i64) (n i64) (want i64)) -> bool",
        "  (if (fx>= i n) t (if (fx= (i32-vec-ref v i) want) (p15-chk-i32-all v (fx+ i 1) n want) nil)))",
        "(def- p15-fbip-f32 ((v f32-vec) (i i64) (n i64)) -> f32-vec",
        "  (if (fx>= i n) v (p15-fbip-f32 (f32-vec-set v (fxand i 7) (f64 (fx+ (fxand i 7) 1))) (fx+ i 1) n)))",
        "(def- p15-fbip-i32 ((v i32-vec) (i i64) (n i64)) -> i32-vec",
        "  (if (fx>= i n) v (p15-fbip-i32 (i32-vec-set v (fxand i 7) (fx* i 3)) (fx+ i 1) n)))",
        "(def- p15-fbip-u8 ((v u8-vec) (i i64) (n i64)) -> u8-vec",
        "  (if (fx>= i n) v (p15-fbip-u8 (u8-vec-set v (fxand i 7) (fxand (fx* i 7) 255)) (fx+ i 1) n)))",
        "(def- p15-gc-churn ((i i64) (acc list)) -> i64",
        "  (if (fx>= i 1500) (len acc) (p15-gc-churn (fx+ i 1) (cons (vec i 1 2 3) acc))))",
        "(def- p15-is-err (r)",
        "  (and (vecp r) (eq (at r 0) 'err)))",
        "(def- p15-actor-worker (parent) !actors",
        "  (let ((fv (f32-vec-from-list (list (f64 \"0.5\") (f64 \"1.5\") (f64 2))))",
        "        (iv (i32-vec-from-list '(10 -20 30)))",
        "        (bv (u8-vec-from-list '(5 10 250))))",
        "    (send parent (list fv iv bv))))",
        "(def p15d-run () (!try !actors)",
        "  (let* ((fv0 (f32-vec-make 0 (f64 1)))",
        "         (iv0 (i32-vec-make 0 1))",
        "         (bv0 (u8-vec-make 0 1))",
        "         (preds-ok (and (and (f32-vecp fv0) (and (i32-vecp iv0) (u8-vecp bv0)))",
        "                        (and (not (f32-vecp iv0)) (and (not (i32-vecp bv0)) (not (u8-vecp fv0))))))",
        "         (fv17a (f32-vec-from-list (p15-rep-f64 0 17 nil)))",
        "         (fv17b (f32-vec-make 17 (f64 2)))",
        "         (fv-add (f32-vec-add fv17a fv17b))",
        "         (fv-sc (f32-vec-scale fv17b (f64 \"0.5\")))",
        "         (fv-dot (f64->int (f32-vec-dot fv17a fv17b)))",
        "         (fv-sum (f64->int (f32-vec-sum fv-add)))",
        "         (fv-sc-sum (f64->int (f32-vec-sum fv-sc)))",
        "         (fv33 (f32-vec-make 33 (f64 \"1.5\")))",
        "         (fv33-dot (f64->int (f32-vec-dot fv33 fv33)))",
        "         (iv-max (i32-vec-make 33 2147483647))",
        "         (iv-one (i32-vec-make 33 1))",
        "         (iv-wadd (i32-vec-add iv-max iv-one))",
        "         (iv-min (i32-vec-from-list '(-2147483648 10 -20 5)))",
        "         (iv-neg (i32-vec-from-list '(-1 20 -30 -5)))",
        "         (iv-wneg (i32-vec-add iv-min iv-neg))",
        "         (iv-65k (i32-vec-make 33 65536))",
        "         (iv-1..33 (i32-vec-from-list (p15-rep 0 33 1 nil)))",
        "         (iv-ok (and (p15-chk-i32-all iv-wadd 0 33 -2147483648)",
        "                     (and (fx= (i32-vec-ref iv-wneg 0) 2147483647)",
        "                          (and (fx= (i32-vec-ref iv-wneg 1) 30)",
        "                               (and (fx= (i32-vec-dot iv-65k iv-65k) 141733920768)",
        "                                    (and (fx= (i32-vec-sum (i32-vec-from-list '(2147483647 2147483647))) 4294967294)",
        "                                         (fx= (i32-vec-dot iv-1..33 iv-one) 561)))))))",
        "         (uv65 (u8-vec-from-list (p15-rep 0 65 10 nil)))",
        "         (uv-ok (and (fx= (u8-vec-find uv65 10 0) 0)",
        "                     (and (fx= (u8-vec-find uv65 25 0) 15)",
        "                          (and (fx= (u8-vec-find uv65 41 0) 31)",
        "                               (and (fx= (u8-vec-find uv65 42 0) 32)",
        "                                    (and (fx= (u8-vec-find uv65 74 0) 64)",
        "                                         (and (fx= (u8-vec-find uv65 10 1) -1)",
        "                                              (and (fx= (u8-vec-find uv65 255 0) -1)",
        "                                                   (and (fx= (u8-vec-find uv65 74 65) -1)",
        "                                                        (and (fx= (u8-vec-find bv0 1 0) -1)",
        "                                                             (fx= (u8-vec-sum uv65) 2730)))))))))))",
        "         (fv4 (f32-vec-from-list (list (f64 1) (f64 2) (f64 3) (f64 4))))",
        "         (iv4 (i32-vec-from-list '(1 2 3 4)))",
        "         (bv4 (u8-vec-from-list '(1 2 3 4)))",
        "         (poly-ok (and (and (fx= (len fv4) 4) (and (fx= (len iv4) 4) (fx= (len bv4) 4)))",
        "                       (and (and (fx= (f64->int (at fv4 2)) 3) (and (fx= (at iv4 2) 3) (fx= (at bv4 2) 3)))",
        "                            (let ((fv4b (put fv4 1 (f64 9))) (iv4b (put iv4 1 9)) (bv4b (put bv4 1 9)))",
        "                              (and (fx= (f64->int (at fv4 1)) 2)",
        "                                   (and (fx= (f64->int (at fv4b 1)) 9)",
        "                                        (and (fx= (at iv4 1) 2) (and (fx= (at iv4b 1) 9)",
        "                                             (and (fx= (at bv4 1) 2) (fx= (at bv4b 1) 9))))))))))",
        "         (fv4-2 (f32-vec-from-list (list (f64 1) (f64 2) (f64 3) (f64 4))))",
        "         (iv4-2 (i32-vec-from-list '(1 2 3 4)))",
        "         (bv4-2 (u8-vec-from-list '(1 2 3 4)))",
        "         (hm (put (put (put (map) fv4 'fk) iv4 'ik) bv4 'bk))",
        "         (eq-hm-sexp-ok (and (and (equal fv4 fv4-2) (and (equal iv4 iv4-2) (equal bv4 bv4-2)))",
        "                             (and (and (not (equal fv4 iv4)) (and (not (equal iv4 bv4)) (not (equal fv4 bv4))))",
        "                                  (and (and (has hm fv4-2) (and (has hm iv4-2) (and (has hm bv4-2) (not (has hm fv17a)))))",
        "                                       (and (and (eq (get hm fv4-2) 'fk) (and (eq (get hm iv4-2) 'ik) (eq (get hm bv4-2) 'bk)))",
        "                                            (and (equal (format-sexp fv4) \"#<f32-vec:4>\")",
        "                                                 (and (equal (format-sexp iv4) \"#<i32-vec:4>\")",
        "                                                      (equal (format-sexp bv4) \"#<u8-vec:4>\"))))))))",
        "         (_ch (p15-gc-churn 0 nil))",
        "         (fb-f (p15-fbip-f32 (f32-vec-make 8 (f64 0)) 0 24))",
        "         (fb-i (p15-fbip-i32 (i32-vec-make 8 0) 0 24))",
        "         (fb-u (p15-fbip-u8 (u8-vec-make 8 0) 0 24))",
        "         (fb-cow-src (f32-vec-make 4 (f64 5)))",
        "         (fb-cow-new (f32-vec-set fb-cow-src 0 (f64 9)))",
        "         (fbip-ok (and (fx= _ch 1500)",
        "                       (and (fx= (f64->int (f32-vec-sum fb-f)) 36)",
        "                            (and (fx= (i32-vec-ref fb-i 7) 69)",
        "                                 (and (fx= (u8-vec-ref fb-u 7) 161)",
        "                                      (and (fx= (f64->int (f32-vec-ref fb-cow-src 0)) 5)",
        "                                           (fx= (f64->int (f32-vec-ref fb-cow-new 0)) 9)))))))",
        "         (traps-ok (and (fx= (f64->int (f32-vec-ref fv4 -1)) 4)",
        "                        (and (p15-is-err (xa-try (lambda () (f32-vec-ref fv4 4))))",
        "                             (and (p15-is-err (xa-try (lambda () (f32-vec-ref fv4 -5))))",
        "                                  (and (p15-is-err (xa-try (lambda () (f32-vec-set fv4 4 (f64 1)))))",
        "                                       (and (p15-is-err (xa-try (lambda () (f32-vec-add fv4 fv17a))))",
        "                                            (and (p15-is-err (xa-try (lambda () (f32-vec-make 2 \"bad\"))))",
        "                                                 (and (p15-is-err (xa-try (lambda () (i32-vec-ref iv4 4))))",
        "                                                      (and (p15-is-err (xa-try (lambda () (i32-vec-make 2 2147483648))))",
        "                                                           (and (p15-is-err (xa-try (lambda () (i32-vec-set iv4 0 -2147483649))))",
        "                                                                (and (p15-is-err (xa-try (lambda () (u8-vec-make 2 256))))",
        "                                                                     (and (p15-is-err (xa-try (lambda () (u8-vec-set bv4 0 -1))))",
        "                                                                          (and (p15-is-err (xa-try (lambda () (u8-vec-find bv4 1 5))))",
        "                                                                               (p15-is-err (xa-try (lambda () (u8-vec-find bv4 256 0)))))))))))))))))",
        "         (_pid (spawn p15-actor-worker (list (self))))",
        "         (amsg (recv))",
        "         (rfv (nth 0 amsg))",
        "         (riv (nth 1 amsg))",
        "         (rbv (nth 2 amsg))",
        "         (actor-ok (and (equal rfv (f32-vec-from-list (list (f64 \"0.5\") (f64 \"1.5\") (f64 2))))",
        "                        (and (equal riv (i32-vec-from-list '(10 -20 30)))",
        "                             (and (equal rbv (u8-vec-from-list '(5 10 250)))",
        "                                  (and (fx= (f64->int (f32-vec-sum rfv)) 4)",
        "                                       (and (fx= (i32-vec-dot riv riv) 1400)",
        "                                            (fx= (u8-vec-find rbv 250 0) 2))))))))",
        "    (list preds-ok fv-dot fv-sum fv-sc-sum fv33-dot iv-ok uv-ok poly-ok eq-hm-sexp-ok fbip-ok traps-ok actor-ok)))"
    ], "\n")

# Phase 16A: verify env-var telemetry (`ALIEN_GC_STATS`/`ALIEN_PROFILE_JSON`) and -O1/-O2/GC64K parity for `xat-p15a-src`.
# !caps: (!io !fs !exec)
def xat_check_p15a(comp, td):
    t_lp = xat_put_file(
        td,
        "p15_telem.aln",
        "(defun xa-cli-main () !io (let ((xs (list 10 20 30))) (print (len xs)) 0))\n"
    )
    t_bp = xat_path_join(td, "p15_telem_elf")
    tce = xat_compile_elf(comp, "xa-compile-air-m4b-elf-o2", t_lp, t_bp, "Phase15A telem")
    if (not (tce is None)):
        return (tce, 0)
    else:
        eb = xat_first_err(
            [
                xat_check_ldd_static(t_bp, "Phase15A telem ELF64"),
                xat_check_objdump_elf(t_bp, "Phase15A telem ELF64")
            ]
        )
        if (not (eb is None)):
            return (eb, 0)
        else:
            er, _gc, _ab, out, err = xat_run_env_stats(t_bp, None, "Phase15A telem run")
            if (not (er is None)):
                return (er, 0)
            else:
                miss = xat_check_all_tokens(err, ["GC_COLLECTIONS=", "ALLOC_BYTES=", "{\"profile\":"])
                if (not (miss is None)):
                    return (("Phase15A env telemetry " + miss + " in stderr: " + xat_trunc(err, 220)), 0)
                elif (not al_equal(xat_trim(out), "3")):
                    return (("Phase15A telem stdout expected 3 got " + xat_trim(out)), 0)
                else:
                    return xat_p14_check_parity(
                        comp,
                        td,
                        "p15a_opts",
                        xat_p15a_src(),
                        "p15a-run",
                        xat_p15a_exp(),
                        True,
                        "Phase15A"
                    )

# Phase 16B: verify `$f64` ABI + SRA parity and assert the typed `p15b-f64-only` loop allocates >10x less than its
# untyped boxed twin `p15b-f64-boxed` at both -O1 and -O2 (AIR applies the unboxed `f64` internal ABI at -O1 too).
# !caps: (!io !fs !exec)
def xat_check_p15b(comp, td):
    exp = "(3000 2050 (12 30 123 600 12 15 12 20 t) 32400 (t -2 4 4 9 4 9))"
    ep, gc = xat_p14_check_parity(comp, td, "p15b_f64_sra", xat_p15b_src(), "p15b-run", exp, True, "Phase15B")
    if (not (ep is None)):
        return (ep, 0)
    elif (gc <= 0):
        return (("Phase15B GC64K expected >0 minor GCs for p15rf churn, got " + str(gc)), 0)
    else:
        bp1 = xat_path_join(td, "p15b_f64_sra_o1_elf")
        bp2 = xat_path_join(td, "p15b_f64_sra_o2_elf")
        e1, _g1, ab1, o1, _er1 = xat_run_env_stats(bp1, ["--call", "p15b-f64-only"], "Phase15B -O1 f64abi alloc")
        if (not (e1 is None)):
            return (e1, 0)
        else:
            e2, _g2, ab2, o2, _er2 = xat_run_env_stats(bp2, ["--call", "p15b-f64-only"], "Phase15B -O2 f64abi alloc")
            if (not (e2 is None)):
                return (e2, 0)
            else:
                e3, _g3, abb, ob, _er3 = xat_run_env_stats(bp2, ["--call", "p15b-f64-boxed"], "Phase15B -O2 boxed f64 alloc")
                if (not (e3 is None)):
                    return (e3, 0)
                elif (not (al_equal(xat_trim(o1), "3000") and
                    al_equal(xat_trim(o2), "3000") and
                    al_equal(xat_trim(ob), "3000"))):
                    return (("Phase15B $f64 ABI result mismatch: O1=" + xat_trim(o1) + " O2=" + xat_trim(o2) + " boxed=" + xat_trim(ob) + " (expected 3000)"), 0)
                elif ((abb < 50000) or (al_wrap((ab1 * 10)) >= abb) or (al_wrap((ab2 * 10)) >= abb)):
                    return (("Phase15B $f64 ABI alloc check failed: O1 ALLOC_BYTES=" + str(ab1) + " O2 ALLOC_BYTES=" + str(ab2) + " vs boxed ALLOC_BYTES=" + str(abb)), 0)
                else:
                    return (None, gc)

# Phase 16D TCP check: verify `f32-vec`, `i32-vec`, and `u8-vec` values survive 2-process TCP actor serialization round-trips.
# !caps: (!io !fs !exec !actors)
def xat_check_p15d_tcp(comp, td):
    base = (25000 + (sys_time_ns() % 3499))
    p1_s = str(base)
    p2_s = str((base + 1))
    n1_lp = xat_put_file(
        td,
        "p15d_n1.aln",
        ("(defun run-n1 () (!net !actors) (progn (node-listen 1 " + p1_s + ") " + "(let* ((msg (recv)) (rpid (nth 0 msg)) (rport (nth 1 msg)) (pay (nth 2 msg)) " + "(rfv (nth 0 pay)) (riv (nth 1 pay)) (rbv (nth 2 pay)) " + "(ok (and (equal rfv (f32-vec-from-list (list (f64 \"0.5\") (f64 \"1.5\") (f64 2)))) " + "(and (equal riv (i32-vec-from-list '(10 -20 30))) " + "(and (equal rbv (u8-vec-from-list '(5 10 250))) " + "(and (fx= (f64->int (f32-vec-sum rfv)) 4) " + "(and (fx= (i32-vec-dot riv riv) 1400) " + "(fx= (u8-vec-find rbv 250 0) 2)))))))) " + "(node-connect 2 \"127.0.0.1\" rport) " + "(send rpid (list 'tcp-pvec-ok ok (f64->int (f32-vec-sum rfv)) (i32-vec-dot riv riv) (u8-vec-find rbv 250 0) pay)) " + "(recv))))\n")
    )
    n2_lp = xat_put_file(
        td,
        "p15d_n2.aln",
        ("(defun run-n2 () (!net !actors) (progn (node-listen 2 " + p2_s + ") " + "(node-connect 1 \"127.0.0.1\" " + p1_s + ") " + "(let* ((rm (make-pid 1 1)) " + "(pay (list (f32-vec-from-list (list (f64 \"0.5\") (f64 \"1.5\") (f64 2))) " + "(i32-vec-from-list '(10 -20 30)) " + "(u8-vec-from-list '(5 10 250))))) " + "(send rm (list (self) " + p2_s + " pay)) " + "(let* ((ans (recv)) (rpay (nth 5 ans)) " + "(back-ok (and (equal (nth 0 rpay) (nth 0 pay)) " + "(and (equal (nth 1 rpay) (nth 1 pay)) (equal (nth 2 rpay) (nth 2 pay)))))) " + "(send rm 'bye) (list (nth 0 ans) (nth 1 ans) (nth 2 ans) (nth 3 ans) (nth 4 ans) back-ok)))))\n")
    )
    n2_bp = xat_path_join(td, "p15d_n2_elf")
    return al_or(
        xat_compile_elf(comp, "xa-compile-air-m4b-elf-packed", n2_lp, n2_bp, "Phase15D tcp n2"),
        lambda: xat_tcp_pair_run(comp, n1_lp, n2_bp, "(tcp-pvec-ok t 4 1400 2 t)", "Phase15D")
    )

# Helper string list for the Phase 15E fixture: optimizer helpers, trap funcs, CSE/LICM building blocks.
# local
def xat_p15e_src_a():
    return [
        "(def- t_add ((a i64) (b i64)) -> i64 (fx+ a b))",
        "(def- t_mul2 ((a i64)) -> i64 (t_add a a))",
        "(def- t_div0 ((x i64)) (/ 1 x))",
        "(def- t_rec_err ((n i64)) (if (fx<= n 0) (error \"rec-base-trap\") (t_rec_err (fx- n 1))))",
        "(def- p15e-dce-ok ((x i64)) -> i64",
        "  (let ((_u (t_add x 10)))",
        "    (let* ((_u1 (t_add x 3)) (_u2 (t_mul2 x)))",
        "      (fx+ x 5))))",
        "(def p15e-trap-div0 () (let ((_d (t_div0 0))) 42))",
        "(def p15e-trap-div0-ls () (let* ((_d (t_div0 0))) 42))",
        "(def p15e-trap-rec () (let ((_r (t_rec_err 3))) 42))",
        "(def p15e-trap-rec-ls () (let* ((a 1) (_r (t_rec_err 3))) (fx+ a 41)))",
        "(def- mkp (x) (cons x 1))",
        "(def- p15e-cse-ok ((x i64) (v vec) (m map))",
        "  (let ((c0 (t_add x 5)) (l0 (vec-len v)) (g0 (map-get m 'k)))",
        "    (let* ((a (t_add x 5))",
        "           (b (t_add x 5))",
        "           (l1 (vec-len v))",
        "           (l2 (vec-len v))",
        "           (g1 (map-get m 'k))",
        "           (g2 (map-get m 'k)))",
        "      (list c0 a b (t_add x 5) l0 l1 l2 (vec-len v) g0 g1 g2 (map-get m 'k)))))",
        "(def- p15e-cse-eq ()",
        "  (let ((a (mkp 7)) (b (mkp 7)))",
        "    (let ((c (cons 1 2)) (d (cons 1 2)))",
        "      (let* ((e (mkp 7)) (f (mkp 7)) (g (cons 1 2)) (h (cons 1 2)))",
        "        (list (eq a b) (eq c d) (eq e f) (eq g h)",
        "              (car a) (car b) (car c) (car d) (car e) (car f) (car g) (car h))))))",
        "(def- p15e-cse-shad ((x i64))",
        "  (let ((t0 (t_add x 1)))",
        "    (let ((r-arg (let ((x 100)) (t_add x 1)))",
        "          (r-tmp (let ((t0 999)) (list t0 (t_add x 1))))",
        "          (r-fn  (let ((t_add (lambda (a b) (fx* a b)))) (t_add x 1))))",
        "      (let* ((t1 (t_add x 2))",
        "             (s-arg (let* ((x 200)) (t_add x 2)))",
        "             (s-tmp (let* ((t1 888)) (list t1 (t_add x 2))))",
        "             (s-fn  (let* ((t_add (lambda (a b) (fx- a b)))) (t_add x 2))))",
        "        (list t0 r-arg r-tmp r-fn (t_add x 1) t1 s-arg s-tmp s-fn (t_add x 2))))))",
        "(def- p15e-cse-shad-read ((v vec))",
        "  (let ((t0 (vec-len v)))",
        "    (list t0",
        "          (let ((v (vec 1 2 3 4 5))) (vec-len v))",
        "          (let ((t0 999)) (list t0 (vec-len v)))",
        "          (let ((vec-len (lambda (z) 777))) (vec-len v))",
        "          (vec-len v))))",
        "(def- p15e-licm-loop ((i i64) (n i64) (a i64) (b i64) (v vec) (m map) (acc i64)) -> i64",
        "  (if (fx>= i n) acc",
        "    (p15e-licm-loop (fx+ i 1) n a b v m",
        "      (fx+ acc (fx+ (t_add a b) (fx+ (vec-ref v 0) (map-get m 'k)))))))",
        "(def- zloop (i n v)",
        "  (if (>= i n) 99",
        "    (let ((x (vec-ref v 10)))",
        "      (zloop (fx+ i 1) n v))))",
        "(def- zloop-typed ((i i64) (n i64) (v vec)) -> i64",
        "  (if (fx>= i n) 99",
        "    (let ((x (vec-ref v 10)))",
        "      (zloop-typed (fx+ i 1) n v))))",
        "(def- bloop (i n v)",
        "  (if (>= i n) 0",
        "    (progn (error \"first-trap\") (vec-ref v 10))))",
        "(def- bloop-typed ((i i64) (n i64) (v vec)) -> i64",
        "  (if (fx>= i n) 0",
        "    (progn (error \"first-trap\") (vec-ref v 10))))",
        "(def p15e-trap-bloop () (bloop 0 1 (vec 1)))",
        "(def p15e-trap-bloop-typed () (bloop-typed 0 1 (vec 1)))",
        "(def- p15e-bce-ip-eq ((v i64-vec) (i i64) (n i64) (acc i64)) -> i64",
        "  (if (fx>= i n) acc (p15e-bce-ip-eq v (fx+ i 1) n (fx+ acc (i64-vec-ref v i)))))",
        "(def- p15e-bce-ip-le ((v i64-vec) (i i64) (n i64) (acc i64)) -> i64",
        "  (if (fx>= i n) acc (p15e-bce-ip-le v (fx+ i 1) n (fx+ acc (i64-vec-ref v i)))))",
        "(def- p15e-bce-fixlen ((v vec)) -> i64",
        "  (let ((n (vec-len v))) (if (fx= n 3) (vec-ref v 2) 0)))",
        "(def- p15e-bce-off ((s str) (i i64)) -> i64",
        "  (let ((n (len s))) (if (and (fx>= i 0) (fx< (fx+ i 1) n)) (byte s (fx+ i 1)) 0)))",
        "(def- p15e-bce-off-loop ((s str) (i i64) (n i64) (acc i64)) -> i64",
        "  (if (and (fx>= i 0) (fx< (fx+ i 1) n)) (p15e-bce-off-loop s (fx+ i 1) n (fx+ acc (byte s (fx+ i 1)))) acc))",
        "(def- ref-at ((v i64-vec) (i i64 (and (>= i 0) (< i (len v))))) (i64-vec-ref v i))",
        "(def- ref-sum-rec ((v i64-vec) (i i64 (>= i 0)) (n i64 (and (>= n 0) (<= n (len v)))) (acc i64)) -> i64",
        "  (if (< i n) (ref-sum-rec v (+ i 1) n (+ acc (i64-vec-ref v i))) acc))",
        "(def- ref-sum ((v i64-vec) (n i64 (and (>= n 0) (<= n (len v))))) -> i64",
        "  (ref-sum-rec v 0 n 0))",
        "(def bad-ref ((v i64-vec) (i i64 (and (>= i 0) (< i (len v))))) (i64-vec-ref v i))",
        "(def p15e-bad-ref () (bad-ref (i64-vec-make 4 7) 999))",
        "(def bad-wrap ((v i64-vec) (i i64))",
        "  (if (and (fx>= i 0) (fx< (fx+ i 1) (i64-vec-len v))) (i64-vec-ref v (fx+ i 1)) -1))",
        "(def p15e-bad-wrap () (bad-wrap (i64-vec-make 4 7) 1152921504606846975))",
        "(def- p15e-f1 ((i i64) (n i64) (v vec)) -> i64 (if (fx< i n) (vec-ref v i) 0))",
        "(def- p15e-f2 ((i i64) (n i64) (v vec)) -> i64 (p15e-f1 i n v))",
        "(def- p15e-f3 ((i i64) (n i64) (v vec)) -> i64 (p15e-f2 i n v))",
        "(def- p15e-f4 ((i i64) (n i64) (v vec)) -> i64 (p15e-f3 i n v))",
        "(def- p15e-f5 ((i i64) (n i64) (v vec)) -> i64 (p15e-f4 i n v))",
        "(def p15e-bad-f1 () (p15e-f5 -2 999999 (vec 42)))",
        "(def p15e-bad-f1-hi () (p15e-f5 5 999999 (vec 42)))"
    ]

# Driver string list for the Phase 15E fixture: shadowing/BCE helpers and the p15e-run entrypoint.
# local
def xat_p15e_src_b():
    return [
        "(def- p15e-sum-pre ((i i64) (n i64) (s vec) (acc i64)) -> i64",
        "  (if (fx>= i n) acc (p15e-sum-pre (fx+ i 1) n s (fx+ acc (vec-ref s i)))))",
        "(def p15e-bad-f2-let ()",
        "  (let ((s (vec 1 2 3 4 5)))",
        "    (let ((n (vec-len s)) (s (vec 99)))",
        "      (p15e-sum-pre 0 n s 0))))",
        "(def p15e-bad-f2-letstar ()",
        "  (let* ((s (vec 1 2 3 4 5)) (n (vec-len s)) (s (vec 99)))",
        "    (p15e-sum-pre 0 n s 0)))",
        "(def p15e-bad-f3 ()",
        "  (let ((k (f64->int (f64* (f64 500000000) (f64 10000000000)))))",
        "    (let ((_ (fx+ k 1))) 42)))",
        "(def- p15e-mkb (x) -> bool (p15e-hide (cons x 1)))",
        "(def- p15e-f4-cse ()",
        "  (let ((a (p15e-mkb 42)))",
        "    (eq a (p15e-mkb 42))))",
        "(def- p15e-lp-mkb ((n i64) x acc)",
        "  (if (fx<= n 0) acc (p15e-lp-mkb (fx- n 1) x (cons (p15e-mkb x) acc))))",
        "(def- p15e-lp-mkb-u ((n i64) x acc)",
        "  (let ((p (p15e-mkb x)))",
        "    (if (fx<= n 0) acc (p15e-lp-mkb-u (fx- n 1) x (cons p acc)))))",
        "(def- p15e-tot-i64 ((n i64)) -> i64 (fx+ n 1))",
        "(def- p15e-lp-guard ((n i64) bad (acc i64)) -> i64",
        "  (if (fx<= n 0) acc (p15e-lp-guard (fx- n 1) bad (fx+ acc (p15e-tot-i64 bad)))))",
        "(def- p15e-at-any (v) (let ((a (at v 0))) (eq a (at v 0))))",
        "(def- p15e-lp-at-any ((n i64) v acc)",
        "  (let ((a (at v 0)))",
        "    (if (fx<= n 0) acc (p15e-lp-at-any (fx- n 1) v (cons a acc)))))",
        "(def- p15e-hide (x) x)",
        "(def- p15e-mkv ((n i64)) -> vec (vec n))",
        "(def- p15e-f6 ((i i64) (v vec) (n i64)) -> i64",
        "  (let ((_w (p15e-mkv (p15e-hide \"bad\"))))",
        "    (let ((x (vec-ref v i)))",
        "      (if (fx<= n 0) x (p15e-f6 i v (fx- n 1))))))",
        "(def- p15e-f6b ((i i64) (v vec) (n i64) bad) -> i64",
        "  (let ((_w (p15e-mkv bad)))",
        "    (let ((x (vec-ref v i)))",
        "      (if (fx<= n 0) x (p15e-f6b i v (fx- n 1) bad)))))",
        "(def p15e-bad-f6 () (p15e-f6 0 (vec) 5))",
        "(def p15e-bad-f6b () (p15e-f6b 0 (vec) 5 \"bad\"))",
        "(def p15e-cond-dead () (cond (t 42) (unbound_after_t 99)))",
        "(def p15e-case-dead () (case 1 (else 42) (2 unbound_after_else)))",
        ("(def p15e-ind1031 () (let ((g vec)) (len (g " + xat_p19_nums(0, 1031, None) + "))))"),
        ("(def p15e-ind1031-tail () (let ((g vec)) (g " + xat_p19_nums(0, 1031, None) + ")))"),
        "(def p15e-run ()",
        "  (let* ((v (vec 10 20 30))",
        "         (v2 (vec 10 20))",
        "         (m (put (put (map) 'k 5) 'z 9))",
        "         (iv (i64-vec-from-list '(1 2 3 4 5)))",
        "         (n-iv (len iv))",
        "         (bce-ip-1 (p15e-bce-ip-eq iv 0 n-iv 0))",
        "         (bce-ip-2 (let ((k 3)) (if (and (fx>= k 0) (fx<= k (len iv))) (p15e-bce-ip-le iv 0 k 0) -1)))",
        "         (r-mkb (p15e-lp-mkb 2 42 nil))",
        "         (r-mkb-u (p15e-lp-mkb-u 2 42 nil))",
        "         (r-at (p15e-lp-at-any 2 (f32-vec-from-list (list (f64/ (f64 3) (f64 2)))) nil)))",
        "    (list (p15e-dce-ok 7)",
        "          (p15e-cse-ok 10 v m)",
        "          (p15e-cse-eq)",
        "          (p15e-cse-shad 5)",
        "          (p15e-cse-shad-read v2)",
        "          (p15e-licm-loop 0 100 3 4 v m 0)",
        "          (p15e-licm-loop 0 0 3 4 v m 0)",
        "          (zloop 5 5 (vec 1))",
        "          (zloop-typed 5 5 (vec 1))",
        "          bce-ip-1",
        "          bce-ip-2",
        "          (p15e-bce-fixlen v)",
        "          (p15e-bce-fixlen v2)",
        "          (p15e-bce-off \"ABC\" 0)",
        "          (p15e-bce-off \"ABC\" 2)",
        "          (p15e-bce-off-loop \"ABC\" 0 (len \"ABC\") 0)",
        "          (ref-at iv 4)",
        "          (ref-sum iv 4)",
        "          (p15e-f5 0 1 (vec 42))",
        "          (p15e-f4-cse)",
        "          (eq (car r-mkb) (cadr r-mkb))",
        "          (p15e-lp-mkb 0 42 nil)",
        "          (eq (car r-mkb-u) (cadr r-mkb-u))",
        "          (p15e-lp-guard 0 \"bad\" 77)",
        "          (p15e-at-any (f32-vec-from-list (list (f64/ (f64 3) (f64 2)))))",
        "          (eq (car r-at) (cadr r-at))",
        "          (p15e-cond-dead)",
        "          (p15e-case-dead)",
        "          (p15e-ind1031)",
        "          (len (p15e-ind1031-tail)))))"
    ]

# Return the Phase 16E F5 fixture ensuring CSE/LICM never merge freshly boxed reads from raw `f64` structs or packed float vectors.
def xat_p15e_f5_src():
    return string_join(
        [
            "(struct P15ePt (x f64) (y f64))",
            "(def- p15e-vec-raw ((v vec)) (let ((a (vec-ref v 1))) (eq a (vec-ref v 1))))",
            "(def- p15e-lp-vec-raw ((n i64) (v vec) acc)",
            "  (let ((a (vec-ref v 1)))",
            "    (if (fx<= n 0) acc (p15e-lp-vec-raw (fx- n 1) v (cons a acc)))))",
            "(def- p15e-at-any2 (v) (let ((a (at v 0))) (eq a (at v 0))))",
            "(def- p15e-at-f64v ((v f64-vec)) (let ((a (at v 0))) (eq a (at v 0))))",
            "(def- p15e-lp-at-f64v ((n i64) (v f64-vec) acc)",
            "  (let ((a (at v 0)))",
            "    (if (fx<= n 0) acc (p15e-lp-at-f64v (fx- n 1) v (cons a acc)))))",
            "(def p15e-f5-run ()",
            "  (let ((pt (make-P15ePt (f64/ (f64 3) (f64 2)) (f64/ (f64 5) (f64 2))))",
            "        (f3 (f32-vec-from-list (list (f64/ (f64 3) (f64 2)))))",
            "        (f6 (f64-vec-from-list (list (f64/ (f64 3) (f64 2))))))",
            "    (let ((r (p15e-lp-vec-raw 2 pt nil))",
            "          (r6 (p15e-lp-at-f64v 2 f6 nil)))",
            "      (list (p15e-vec-raw pt) (eq (car r) (cadr r)) (p15e-at-any2 f3) (p15e-at-f64v f6) (eq (car r6) (cadr r6))))))"
        ],
        "\n"
    )

# Return the Phase 16E optimizer soundness fixture (DCE/CSE/LICM trap preservation, allocation identity, shadowing, interproc BCE, 1031-arg indirect calls).
def xat_p15e_src():
    return string_join(append(xat_p15e_src_a(), xat_p15e_src_b()), "\n")

# Return expected output for `p15e-run`.
def xat_p15e_exp():
    return ("(12 (15 15 15 15 3 3 3 3 5 5 5 5) (nil nil nil nil 7 7 1 1 7 7 1 1)" + " (6 101 (999 6) 5 6 7 202 (888 7) 3 7) (2 5 (999 2) 777 2)" + " 2200 0 99 99 15 6 30 0 66 0 133 5 10" + " 42 nil nil nil nil 77 nil nil 42 42 1031 1031)")

# Phase 16E: verify optimizer soundness across -O1/-O2/--check-contracts/GC64K, trap preservation, and dead-branch pre-codegen rejects.
# !caps: (!io !fs !exec)
def xat_check_p15e(cli_bin, comp, td):
    exp = xat_p15e_exp()
    lp = xat_path_join(td, "p15e_opt_reg.aln")
    bp1 = xat_path_join(td, "p15e_opt_reg_o1_elf")
    bp2 = xat_path_join(td, "p15e_opt_reg_o2_elf")
    bp_chk = xat_path_join(td, "p15e_opt_reg_chk_elf")
    lam1032 = ("(def f () (if nil (lambda (" + xat_gen_prefixed_loop("p", 0, 1032, None) + ") 1) 42))\n")
    return xat_bind_err(ep(_gc), xat_p14_check_parity(
        comp,
        td,
        "p15e_opt_reg",
        xat_p15e_src(),
        "p15e-run",
        exp,
        True,
        "Phase15E-opt-reg"
    ), xat_bind_err(
        ef5(_gcf5),
        xat_p14_check_parity(
            comp,
            td,
            "p15e_f5_raw",
            xat_p15e_f5_src(),
            "p15e-f5-run",
            "(nil nil nil nil nil)",
            True,
            "Phase15E-F5-raw"
        ),
        al_or(
            xat_expect_ok_tokens(
                [cli_bin, "--compiler", comp, "--file", lp, "-O2", "--check-contracts", "--bin", bp_chk],
                ["Built"],
                "Phase15E build -O2 --check-contracts"
            ),
            lambda: al_or(
                xat_checks(
                    xat_call_ok(bp_chk, "p15e-run", exp, "Phase15E -O2 --check-contracts"),
                    xat_cmd_call_ok(
                        bp_chk,
                        "--gc-size",
                        "65536",
                        "p15e-run",
                        exp,
                        "Phase15E -O2 --check-contracts GC64K"
                    ),
                    _fail(bp1("--call", "p15e-trap-div0"), ("Division by zero")(), "Phase15E-trap-div0 -O1"),
                    _fail(bp2("--call", "p15e-trap-div0"), ("Division by zero")(), "Phase15E-trap-div0 -O2"),
                    _fail(bp1("--call", "p15e-trap-div0-ls"), ("Division by zero")(), "Phase15E-trap-div0-ls -O1"),
                    _fail(bp2("--call", "p15e-trap-div0-ls"), ("Division by zero")(), "Phase15E-trap-div0-ls -O2"),
                    _fail(bp1("--call", "p15e-trap-rec"), "rec-base-trap"(), "Phase15E-trap-rec -O1"),
                    _fail(bp2("--call", "p15e-trap-rec"), "rec-base-trap"(), "Phase15E-trap-rec -O2"),
                    _fail(bp1("--call", "p15e-trap-rec-ls"), "rec-base-trap"(), "Phase15E-trap-rec-ls -O1"),
                    _fail(bp2("--call", "p15e-trap-rec-ls"), "rec-base-trap"(), "Phase15E-trap-rec-ls -O2"),
                    _fail(bp1("--call", "p15e-trap-bloop"), "first-trap"(), "Phase15E-trap-bloop -O1"),
                    _fail(bp2("--call", "p15e-trap-bloop"), "first-trap"(), "Phase15E-trap-bloop -O2"),
                    _fail(bp1("--call", "p15e-trap-bloop-typed"), "first-trap"(), "Phase15E-trap-bloop-typed -O1"),
                    _fail(bp2("--call", "p15e-trap-bloop-typed"), "first-trap"(), "Phase15E-trap-bloop-typed -O2"),
                    _fail(bp1("--call", "p15e-bad-ref"), ("Index out of bounds")(), "Phase15E-bad-ref -O1"),
                    _fail(bp2("--call", "p15e-bad-ref"), ("Index out of bounds")(), "Phase15E-bad-ref -O2"),
                    _fail(
                        bp_chk("--call", "p15e-bad-ref"),
                        ("Contract violation")(),
                        "Phase15E-bad-ref -O2 --check-contracts"
                    ),
                    _fail(bp1("--call", "p15e-bad-wrap"), ("Index out of bounds")(), "Phase15E-bad-wrap -O1"),
                    _fail(bp2("--call", "p15e-bad-wrap"), ("Index out of bounds")(), "Phase15E-bad-wrap -O2"),
                    _fail(bp1("--call", "p15e-bad-f1"), ("Index out of bounds")(), "Phase15E-bad-f1 -O1"),
                    _fail(bp2("--call", "p15e-bad-f1"), ("Index out of bounds")(), "Phase15E-bad-f1 -O2"),
                    _fail(bp1("--call", "p15e-bad-f1-hi"), ("Index out of bounds")(), "Phase15E-bad-f1-hi -O1"),
                    _fail(bp2("--call", "p15e-bad-f1-hi"), ("Index out of bounds")(), "Phase15E-bad-f1-hi -O2"),
                    _fail(bp1("--call", "p15e-bad-f2-let"), ("Index out of bounds")(), "Phase15E-bad-f2-let -O1"),
                    _fail(bp2("--call", "p15e-bad-f2-let"), ("Index out of bounds")(), "Phase15E-bad-f2-let -O2"),
                    _fail(
                        bp1("--call", "p15e-bad-f2-letstar"),
                        ("Index out of bounds")(),
                        "Phase15E-bad-f2-letstar -O1"
                    ),
                    _fail(
                        bp2("--call", "p15e-bad-f2-letstar"),
                        ("Index out of bounds")(),
                        "Phase15E-bad-f2-letstar -O2"
                    ),
                    _fail(bp1("--call", "p15e-bad-f3"), ("Expected integer")(), "Phase15E-bad-f3 -O1"),
                    _fail(bp2("--call", "p15e-bad-f3"), ("Expected integer")(), "Phase15E-bad-f3 -O2"),
                    _fail(bp1("--call", "p15e-bad-f6"), ("Type error: expected i64")(), "Phase15E-bad-f6 -O1"),
                    _fail(bp2("--call", "p15e-bad-f6"), ("Type error: expected i64")(), "Phase15E-bad-f6 -O2"),
                    _fail(bp1("--call", "p15e-bad-f6b"), ("Type error: expected i64")(), "Phase15E-bad-f6b -O1"),
                    _fail(bp2("--call", "p15e-bad-f6b"), ("Type error: expected i64")(), "Phase15E-bad-f6b -O2")
                ),
                lambda: xat_check_cli_rejects_loop(
                    cli_bin,
                    comp,
                    td,
                    [
                        [
                            "p15e_rej_ub_o1",
                            "(def f () (if nil totally_unbound_xyz 42))\n",
                            ["-O1"],
                            ["Unbound variable", "totally_unbound_xyz"],
                            "Phase15E-rej-dead-unbound -O1"
                        ],
                        [
                            "p15e_rej_ub_o2",
                            "(def f () (if nil totally_unbound_xyz 42))\n",
                            ["-O2"],
                            ["Unbound variable", "totally_unbound_xyz"],
                            "Phase15E-rej-dead-unbound -O2"
                        ],
                        [
                            "p15e_rej_ar_o1",
                            "(def f () (if nil (car 1 2) 42))\n",
                            ["-O1"],
                            ["Arity mismatch", "car"],
                            "Phase15E-rej-dead-arity -O1"
                        ],
                        [
                            "p15e_rej_ar_o2",
                            "(def f () (if nil (car 1 2) 42))\n",
                            ["-O2"],
                            ["Arity mismatch", "car"],
                            "Phase15E-rej-dead-arity -O2"
                        ],
                        [
                            "p15e_rej_ty_o1",
                            "(def g ((n i64)) -> i64 n)\n(def f () (if nil (f64+ \"bad\" 1) 42))\n",
                            ["-O1"],
                            ["Type error", "f64+"],
                            "Phase15E-rej-dead-type -O1"
                        ],
                        [
                            "p15e_rej_ty_o2",
                            "(def g ((n i64)) -> i64 n)\n(def f () (if nil (f64+ \"bad\" 1) 42))\n",
                            ["-O2"],
                            ["Type error", "f64+"],
                            "Phase15E-rej-dead-type -O2"
                        ],
                        [
                            "p15e_rej_ty2_o1",
                            "(def f () -> f64 (if nil (f64+ \"bad\" (f64 1)) (f64 42)))\n",
                            ["-O1"],
                            ["Type error", "f64+"],
                            "Phase15E-rej-dead-type-ret -O1"
                        ],
                        [
                            "p15e_rej_ty2_o2",
                            "(def f () -> f64 (if nil (f64+ \"bad\" (f64 1)) (f64 42)))\n",
                            ["-O2"],
                            ["Type error", "f64+"],
                            "Phase15E-rej-dead-type-ret -O2"
                        ],
                        [
                            "p15e_rej_lp_o1",
                            "(def f () (if (= 1 2) (xa-std-lparen 1) 42))\n",
                            ["-O1"],
                            ["Arity mismatch", "xa-std-lparen"],
                            "Phase15E-rej-dead-lparen1 -O1"
                        ],
                        [
                            "p15e_rej_lp_o2",
                            "(def f () (if (= 1 2) (xa-std-lparen 1) 42))\n",
                            ["-O2"],
                            ["Arity mismatch", "xa-std-lparen"],
                            "Phase15E-rej-dead-lparen1 -O2"
                        ],
                        [
                            "p15e_rej_lam1032_o1",
                            lam1032,
                            ["-O1"],
                            ["Too many function parameters (max 1030)"],
                            "Phase15E-rej-dead-lam1032 -O1"
                        ],
                        [
                            "p15e_rej_lam1032_o2",
                            lam1032,
                            ["-O2"],
                            ["Too many function parameters (max 1030)"],
                            "Phase15E-rej-dead-lam1032 -O2"
                        ]
                    ]
                )
            )
        )
    ))

# Phase 16: run Sprint 1-2 compiler optimizations (16A-16C), AVX2 packed vectors + TCP (16D), and DCE/CSE/LICM/BCE soundness (16E).
# !caps: (!io !fs !exec !actors)
def xat_run_phase16(cfg, td):
    t0 = sys_time_ns()
    comp = cfg.get("compiler")
    cli_bin = cfg.get("cli")
    return xat_bind_err(
        e15a(gc_a),
        xat_check_p15a(comp, td),
        xat_bind_err(
            e15b(gc_b),
            xat_check_p15b(comp, td),
            xat_bind_err(
                e15c(gc_c),
                xat_p14_check_parity(
                    comp,
                    td,
                    "p15c_bce",
                    xat_p15c_src(),
                    "p15c-run",
                    "(100 15 10 150 198 t t t t)",
                    True,
                    "Phase15C-BCE"
                ),
                xat_bind_err(
                    e15d(gc_d),
                    xat_p14_check_parity(
                        comp,
                        td,
                        "p15d_pvec",
                        xat_p15d_src(),
                        "p15d-run",
                        "(t 48 58 17 74 t t t t t t t)",
                        True,
                        "Phase15D-packed-vecs"
                    ),
                    (("Phase15D GC64K expected >0 minor GCs for packed vec FBIP/CoW test, got " + str(gc_d)) if (gc_d <= 0) else al_or(
                        xat_check_p15d_tcp(comp, td),
                        lambda: al_or(
                            xat_check_p15e(cli_bin, comp, td),
                            lambda: xat_pass(
                                t0,
                                "Phase 16",
                                ("env-telem+dual-$u+shrink-wrap+29sym-case+HAMT-sym-inline+GPR-LICM+" + "$f64-cross-call+p15rf-GC64K+SRA(cons/vec/struct/data+L2R)+BCE(let-shad/interproc/refinement/wrap)+DCE/CSE/LICM-soundness+O2-precheck+AVX2(f32/i32/u8-vec+tcp-pvec) " + "-O1==-O2==GC64K(" + str(gc_a) + "," + str(gc_b) + "," + str(gc_c) + "," + str(gc_d) + ") OK")
                            )
                        )
                    ))
                )
            )
        )
    )

# Return the Phase 17A explicit uniqueness (`!`) fixture exercising all 7 `!` container types and an in-place FBIP benchmark.
def xat_p16a_pos_src():
    return string_join(
        [
            "(def- p16-upd-vec ((v !vec) (i i64)) -> !vec (put v i (+ (at v i) 1)))",
            "(def- p16-upd-map ((m !map) (k sym)) -> !map (put m k (+ (get m k) 1)))",
            "(def- p16-upd-i64v ((v !i64-vec) (i i64)) -> !i64-vec (put v i (+ (at v i) 1)))",
            "(def- p16-upd-f64v ((v !f64-vec) (i i64)) -> !f64-vec (put v i (f64+ (at v i) (f64 1))))",
            "(def- p16-upd-f32v ((v !f32-vec) (i i64)) -> !f32-vec (put v i (f64+ (at v i) (f64 1))))",
            "(def- p16-upd-i32v ((v !i32-vec) (i i64)) -> !i32-vec (put v i (+ (at v i) 1)))",
            "(def- p16-upd-u8v ((v !u8-vec) (i i64)) -> !u8-vec (put v i (+ (at v i) 1)))",
            "(def- p16-u-loop-i64v ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
            "  (if (fx>= i n) v",
            "    (let (((v2 !i64-vec) (put v (fxand i 63) (fx+ (at v (fxand i 63)) 1))))",
            "      (p16-u-loop-i64v v2 (fx+ i 1) n))))",
            "(def- p16-u-loop-u8v ((v !u8-vec) (i i64) (n i64)) -> !u8-vec",
            "  (if (fx>= i n) v",
            "    (p16-u-loop-u8v (u8-vec-set v (fxand i 63) (fxand (fx+ (u8-vec-ref v (fxand i 63)) 1) 255)) (fx+ i 1) n)))",
            "(def p16a-fbip-bench ()",
            "  (let* (((v !i64-vec) (i64-vec-make 64 0))",
            "         ((v2 !i64-vec) (p16-u-loop-i64v v 0 512))",
            "         ((u !u8-vec) (u8-vec-make 64 0))",
            "         ((u2 !u8-vec) (p16-u-loop-u8v u 0 512)))",
            "    (fx+ (i64-vec-sum v2) (u8-vec-sum u2))))",
            "(def p16a-run ()",
            "  (let* (((v !vec) (vec 10 20 30))",
            "         ((v2 !vec) (p16-upd-vec v 1))",
            "         ((m !map) (put (map) 'c 41))",
            "         ((m2 !map) (p16-upd-map m 'c))",
            "         ((iv !i64-vec) (i64-vec-make 4 5))",
            "         ((iv2 !i64-vec) (p16-upd-i64v iv 2))",
            "         ((fv !f64-vec) (f64-vec-from-list (list (f64 1) (f64 2))))",
            "         ((fv2 !f64-vec) (p16-upd-f64v fv 1))",
            "         ((f32v !f32-vec) (f32-vec-make 4 (f64 3)))",
            "         ((f32v2 !f32-vec) (p16-upd-f32v f32v 0))",
            "         ((i32v !i32-vec) (i32-vec-make 4 7))",
            "         ((i32v2 !i32-vec) (p16-upd-i32v i32v 3))",
            "         ((uv !u8-vec) (u8-vec-make 4 9))",
            "         ((uv2 !u8-vec) (p16-upd-u8v uv 1)))",
            "    (list (at v2 1) (get m2 'c) (at iv2 2) (f64->int (at fv2 1))",
            "          (f64->int (at f32v2 0)) (at i32v2 3) (at uv2 1)",
            "          (p16a-fbip-bench))))"
        ],
        "\n"
    )

# Phase 17A: verify `!` uniqueness parity, low FBIP `ALLOC_BYTES` (<32 KiB over 1024 updates), and 10 static uniqueness error rejects.
# !caps: (!io !fs !exec)
def xat_check_p16a(cli_bin, comp, td):
    return xat_bind_err(
        ep(gc),
        xat_p14_check_parity(
            comp,
            td,
            "p16a_uniq",
            xat_p16a_pos_src(),
            "p16a-run",
            "(21 42 6 3 4 8 10 1024)",
            True,
            "Phase16A-uniq"
        ),
        (
            lambda bp2:
                xat_bind_err(
                    es(_g, _ab, out, _err),
                    xat_run_env_stats(bp2, ["--call", "p16a-fbip-bench"], "Phase16A FBIP alloc"),
                    (("Phase16A expected low FBIP ALLOC_BYTES (< 32768) across 1024 updates, got " + str(_ab)) if ((_ab < 0) or (_ab >= 32768)) else al_or(
                        xat_check_cli_rejects_loop(
                            cli_bin,
                            comp,
                            td,
                            [
                                [
                                    "p16a_rej_alias",
                                    "(def f ((v !vec)) (vec v v))\n",
                                    None,
                                    ["Uniqueness error", "aliased/double use"],
                                    "Phase16A-rej-double-use"
                                ],
                                [
                                    "p16a_rej_uac",
                                    "(def f ((v !vec)) (let ((w (put v 0 9))) (at v 0)))\n",
                                    None,
                                    ["Uniqueness error", "use after consume"],
                                    "Phase16A-rej-use-after-consume"
                                ],
                                [
                                    "p16a_rej_cap",
                                    "(def f ((v !vec)) (lambda () (at v 0)))\n",
                                    None,
                                    ["Uniqueness error", "cannot capture unique variable"],
                                    "Phase16A-rej-closure-capture"
                                ],
                                [
                                    "p16a_rej_branch",
                                    "(def f ((v !vec) c) (let ((w (if c (put v 0 1) 0))) (put v 0 2)))\n",
                                    None,
                                    ["Uniqueness error"],
                                    "Phase16A-rej-branch-consume"
                                ],
                                [
                                    "p16a_rej_shared",
                                    "(def tk ((v !vec)) -> i64 (at v 0))\n(def f () (let ((s (vec 1 2))) (tk s)))\n",
                                    None,
                                    ["Uniqueness error", "non-unique value"],
                                    "Phase16A-rej-shared-arg"
                                ],
                                [
                                    "p16a_rej_badt",
                                    "(def f ((x !i64)) x)\n",
                                    None,
                                    ["Uniqueness annotation !"],
                                    "Phase16A-rej-invalid-type"
                                ],
                                [
                                    "p16a_rej_or",
                                    "(def f ((v !vec)) (let ((w (or v nil))) (put v 0 999)))\n",
                                    None,
                                    ["Uniqueness error"],
                                    "Phase16A-rej-or-borrow"
                                ],
                                [
                                    "p16a_rej_funcall",
                                    "(def mut-u ((v !vec)) -> !vec (put v 0 999))\n(def f () (let ((s (vec 1 2)) (g mut-u)) (funcall g s)))\n",
                                    None,
                                    ["Uniqueness error"],
                                    "Phase16A-rej-funcall"
                                ],
                                [
                                    "p16a_rej_apply",
                                    "(def mut-u ((v !vec)) -> !vec (put v 0 999))\n(def f () (apply mut-u (list (vec 1 2))))\n",
                                    None,
                                    ["Uniqueness error"],
                                    "Phase16A-rej-apply"
                                ],
                                [
                                    "p16a_rej_lam",
                                    "(def f () (lambda ((v !vec)) (at v 0)))\n",
                                    None,
                                    ["not supported in lambda/bind"],
                                    "Phase16A-rej-lambda-uniq"
                                ]
                            ]
                        ),
                        lambda: xat_check_p16a_mac(cli_bin, comp, td)
                    ))
                )
        )(xat_path_join(td, "p16a_uniq_o2_elf"))
    )

# Return the Phase 17A macro fixture: a module macro builds, from quoted lists (the flac_frame shape), a loop over
# the module's hand-written `-> !i64-vec` helper; resolved at its expansion site, the helper updates in place.
def xat_p16a_mac_src():
    return string_join(
        [
            "(module p16m",
            "  (export p16m-bench)",
            "  (def- p16m-bump ((v !i64-vec) (i i64)) -> !i64-vec (put v i (fx+ (at v i) 1)))",
            "  (def- p16m-arms () -> (list any)",
            "    (list '((fx>= i n) v) '(t (p16m-loop (p16m-bump v (fxand i 63)) (fx+ i 1) n))))",
            "  (defmacro p16m-def-loop ()",
            "    (list 'def- 'p16m-loop '((v !i64-vec) (i i64) (n i64)) '-> '!i64-vec (cons 'cond (p16m-arms))))",
            "  (p16m-def-loop)",
            "  (def p16m-bench () -> i64 (i64-vec-sum (p16m-loop (i64-vec-make 64 0) 0 1024))))",
            "(import p16m :as pm)",
            "(def p16m-run () -> i64 (pm/p16m-bench))"
        ],
        "\n"
    )

# Phase 17A macro check: -O1/-O2 parity of the macro fixture, low ALLOC_BYTES (< 32 KiB over its 1024 in-place
# updates) and the static rejection of a macro-generated second use of a consumed unique vector.
# !caps: (!io !fs !exec)
def xat_check_p16a_mac(cli_bin, comp, td):
    return xat_bind_err(
        ep(gc),
        xat_p14_check_parity(
            comp,
            td,
            "p16a_mac",
            xat_p16a_mac_src(),
            "p16m-run",
            "1024",
            True,
            "Phase16A-macro-uniq"
        ),
        xat_bind_err(
            es(_g, ab, out, _err),
            xat_run_env_stats(xat_path_join(td, "p16a_mac_o2_elf"), ["--call", "p16m-run"], "Phase16A macro FBIP alloc"),
            (
                ("Phase16A expected low macro-generated FBIP ALLOC_BYTES (< 32768) across 1024 updates, got " + str(ab))
                if ((ab < 0) or (ab >= 32768))
                else xat_check_cli_rejects_loop(
                    cli_bin,
                    comp,
                    td,
                    [
                        [
                            "p16a_rej_mac",
                            ("(module p16r (export run)\n" + "  (def- bump ((v !i64-vec) (i i64)) -> !i64-vec (put v i (fx+ (at v i) 1)))\n" + "  (defmacro gen () (list 'def- 'twice '((v !i64-vec)) '-> '!i64-vec '(let ((w (bump v 0))) (bump v 1))))\n" + "  (gen)\n" + "  (def run () -> i64 (i64-vec-ref (twice (i64-vec-make 4 0)) 0)))\n"),
                            None,
                            ["Uniqueness error", "aliased/double use"],
                            "Phase16A-rej-macro-double-use"
                        ]
                    ]
                )
            )
        )
    )

# Return the Phase 17B `with-arena` fixture (200-iter bump reset, 280-round GC64K evacuation, depth 64/65, catch-return 1709/1710, weak-sym intern).
def xat_p16b_pure_src():
    return string_join(
        [
            "(def- p16-mktrash ((n i64) (acc list)) -> list",
            "  (if (fx<= n 0) acc (p16-mktrash (fx- n 1) (cons (list n \"tr\" (vec n (fx+ n 1))) acc))))",
            "(def- p16-scalar-loop ((i i64) (n i64) (acc i64)) -> i64",
            "  (if (fx>= i n) acc",
            "    (let ((s (with-arena (let ((xs (p16-mktrash 40 nil))) (car (car xs))))))",
            "      (p16-scalar-loop (fx+ i 1) n (fx+ acc s)))))",
            "(def- p16-evac-round ((i i64) (outer-v vec) (outer-c list))",
            "  (with-arena",
            "    (let* ((_trash (p16-mktrash 25 nil))",
            "           (al (list i 'evac (cat \"s-\" (str i)) outer-c))",
            "           (am (put (put (map) 'k outer-v) 'n al)))",
            "      (list (vec (car outer-c) al) am))))",
            "(def- p16-evac-loop ((i i64) (n i64) (outer-v vec) (outer-c list) (last nil))",
            "  (if (fx>= i n) last",
            "    (p16-evac-loop (fx+ i 1) n outer-v outer-c (p16-evac-round i outer-v outer-c))))",
            "(def- p16-adepth ((d i64)) -> i64",
            "  (if (fx<= d 0) 11 (with-arena (fx+ 1 (p16-adepth (fx- d 1))))))",
            "(def- p16-crec ((n i64)) -> i64",
            "  (if (fx<= n 0) 7 (catch-return (fx+ 1 (p16-crec (fx- n 1))))))",
            "(def- p16-catch-unwind ()",
            "  (let* ((v (catch-return (with-arena (with-arena (let ((xs (list 1 2 3))) (return-val (fx+ 90 (car xs))))))))",
            "         (post (with-arena (let ((zs (p16-mktrash 15 nil))) (car (car zs))))))",
            "    (list v post)))",
            "(def- p16-wsym-fill ((i i64) (n i64)) -> i64",
            "  (if (fx>= i n) i",
            "    (let ((_s (sym (cat \"wsym_ar_\" (str i)))))",
            "      (p16-wsym-fill (fx+ i 1) n))))",
            "(def- p16-wsym-sts-fill ((i i64) (n i64)) -> i64",
            "  (if (fx>= i n) i",
            "    (let ((_s (string-to-symbol (cat \"wsym_sts_\" (str i)))))",
            "      (p16-wsym-sts-fill (fx+ i 1) n))))",
            "(def- p16-wsym-churn ((i i64) (n i64) (acc i64)) -> i64",
            "  (if (fx>= i n) acc",
            "    (let ((_t (with-arena (p16-mktrash 20 nil)))",
            "          (h (cons (vec i (fx+ i 1) (cat \"gc-\" (str i))) (list 'c (str i)))))",
            "      (p16-wsym-churn (fx+ i 1) n (fx+ acc (len (car h)))))))",
            "(def- p16-wsym-chk ((i i64) (n i64) (pfx str)) -> bool",
            "  (if (fx>= i n) t",
            "    (let* ((k (cat pfx (str i)))",
            "           (s1 (sym k))",
            "           (s2 (string-to-symbol k)))",
            "      (if (and (symbolp s1) (and (eq s1 s2) (equal (str s1) k)))",
            "        (p16-wsym-chk (fx+ i 1) n pfx)",
            "        nil))))",
            "(def- p16-mklist ((n i64) (acc list)) -> list",
            "  (if (fx<= n 0) acc (p16-mklist (fx- n 1) (cons n acc))))",
            "(def p16b-grow-nested ()",
            "  (let ((x (with-arena (with-arena (car (p16-mklist 8000 nil))))))",
            "    (fx+ x (car (p16-mklist 6250 nil)))))",
            "(def p16b-bump-200 () (p16-scalar-loop 0 200 0))",
            "(def p16b-catch-ok () (p16-crec 1709))",
            "(def p16b-catch-trap () (p16-crec 1710))",
            "(def p16b-arena-64 () (p16-adepth 64))",
            "(def p16b-arena-65 () (p16-adepth 65))",
            "(def p16b-wsym-arena ()",
            "  (let* ((sret (with-arena",
            "                 (let ((_n1 (p16-wsym-fill 0 64))",
            "                       (_n2 (p16-wsym-sts-fill 0 16)))",
            "                   (string-to-symbol (cat \"wsym_ret_\" (str 7))))))",
            "         (_ch (p16-wsym-churn 0 400 0))",
            "         (ok0 (eq (sym \"wsym_ar_0\") (sym \"wsym_ar_0\")))",
            "         (s63 (str (sym \"wsym_ar_63\")))",
            "         (ok-ar (p16-wsym-chk 0 64 \"wsym_ar_\"))",
            "         (ok-sts (p16-wsym-chk 0 16 \"wsym_sts_\"))",
            "         (ok-ret (and (symbolp sret) (and (eq sret (sym \"wsym_ret_7\")) (equal (str sret) \"wsym_ret_7\")))))",
            "    (list ok0 s63 (and ok-ar (and ok-sts (and ok-ret (fx> _ch 0)))))))",
            "(def p16b-run ()",
            "  (let* ((outer-c (cons 777 (list 'outer \"keep\")))",
            "         (outer-v (vec outer-c 888))",
            "         (ev (p16-evac-loop 0 280 outer-v outer-c nil))",
            "         (ev-ok (and (equal (at (car ev) 0) 777)",
            "                     (and (equal (nth 2 (at (car ev) 1)) \"s-279\")",
            "                          (and (equal (nth 3 (at (car ev) 1)) outer-c)",
            "                               (equal (get (cadr ev) 'k) outer-v))))))",
            "    (list (p16b-bump-200) ev-ok (p16-adepth 64) (p16-catch-unwind))))"
        ],
        "\n"
    )

# Return the Phase 17B sandbox fixture checking `with-arena` depth/memory limits and `match` or-expansion/AST-budget traps inside `xa-jit-sandbox`.
def xat_p16b_jit_src():
    return string_join(
        [
            "(def p16b-mk-or10 (d v)",
            "  (if (fx<= d 0) v",
            "    (let ((s (sym (cat \"v\" (str d)))))",
            "      (list 'match v",
            "            (list (list 'or (list 'list 1 s) (list 'list 2 s) (list 'list 3 s) (list 'list 4 s))",
            "                  (p16b-mk-or10 (fx- d 1) s))",
            "            '(_ -1)))))",
            "(def p16b-mk-big-match (i acc)",
            "  (if (fx<= i 0) acc",
            "    (p16b-mk-big-match (fx- i 1)",
            "      (cons (list (list 'list i '(list a b c d e)) '(+ a b c d e)) acc))))",
            "(def p16b-jit-sb () !jit",
            "  (let* ((sb1 (xa-jit-sandbox '((def f (x) (with-arena (let ((xs (list x (+ x 1) (+ x 2)))) (car (reverse xs))))))",
            "                              \"f\" (list 10) \"none\" 1048576 100000))",
            "         (sb2 (xa-jit-sandbox '((def f (x) (with-arena (list x (vec 'a x) (put (map) 'k x)))))",
            "                              \"f\" (list 5) \"none\" 1048576 100000))",
            "         (sb65 (xa-jit-sandbox '((def g (d) (if (<= d 0) 1 (with-arena (+ 1 (g (- d 1)))))) (def f (x) (g 65)))",
            "                               \"f\" (list 0) \"none\" 1048576 100000))",
            "         (sb-mem (xa-jit-sandbox '((def lp (i acc) (if (>= i 500) acc (lp (+ i 1) (+ acc (with-arena (let ((v (i64-vec-make 64 1))) (at v 0))))))) (def f (x) (lp 0 0)))",
            "                                 \"f\" (list 0) \"none\" 16384 500000))",
            "         (sb-or10 (xa-jit-sandbox (list (list 'def 'f '(x) (p16b-mk-or10 10 'x)))",
            "                                  \"f\" (list '(1 (2 (3 (4 (1 (2 (3 (4 (1 (2 77))))))))))) \"none\" 1048576 100000))",
            "         (sb-ast (xa-jit-sandbox (list (list 'def 'f '(x) (cons 'match (cons 'x (p16b-mk-big-match 380 '((_ 0)))))))",
            "                                 \"f\" (list 1) \"none\" 1048576 100000))",
            "         (sb-or-exp (xa-jit-sandbox '((def f (x) (match x ((list (or 1 2) (or 1 2) (or 1 2) (or 1 2) (or 1 2) (or 1 2) (or 1 2) (or 1 2) (or 1 2) (or 1 2) (or 1 2) (or 1 2)) 1) (_ 0))))",
            "                                    \"f\" (list '(1 1 1 1 1 1 1 1 1 1 1 1)) \"none\" 1048576 100000)))",
            "    (and (equal sb1 (vec 'ok 12))",
            "         (and (and (vecp sb2) (and (eq (at sb2 0) 'ok) (equal (car (at sb2 1)) 5)))",
            "              (and (and (vecp sb65) (and (eq (at sb65 0) 'err) (fx>= (string-find (at sb65 1) \"with-arena nesting depth\" 0) 0)))",
            "                   (and (and (vecp sb-mem) (and (eq (at sb-mem 0) 'err) (and (stringp (at sb-mem 1)) (and (fx>= (string-find (at sb-mem 1) \"memory\" 0) 0) (fx>= (string-find (at sb-mem 1) \"limit\" 0) 0)))))",
            "                        (and (equal sb-or10 (vec 'ok 77))",
            "                             (and (and (vecp sb-ast) (and (eq (at sb-ast 0) 'err) (and (stringp (at sb-ast 1)) (fx>= (string-find (at sb-ast 1) \"Sandbox error\" 0) 0))))",
            "                                  (and (vecp sb-or-exp) (and (eq (at sb-or-exp 0) 'err) (and (stringp (at sb-or-exp 1)) (fx>= (string-find (at sb-or-exp 1) \"or-expansion limit exceeded\" 0) 0))))))))))))"
        ],
        "\n"
    )

# Phase 17B arena region growth: once a nested `with-arena` has grown the GC64K nursery and both scopes have exited,
# later allocation must collect again (the outermost exit shrinks the nursery back); nil or an error string.
# !caps: !exec
def xat_p16b_grow_chk(bp, label):
    return xat_bind_err(
        e(gc, _ab, out, _err),
        xat_run_env_stats(bp, ["--gc-size", "65536", "--call", "p16b-grow-nested"], label),
        ((label + " expected 2 with >0 GCs after the nested scopes exit, got out=" + xat_trim(out) + " gc=" + str(gc)) if ((not al_equal(xat_trim(out), "2")) or (gc <= 0)) else None)
    )

# Phase 17B: verify `with-arena` parity, 0-GC bump reset, depth/catch-return traps, weak-symbol survival, and sandbox limits.
# !caps: (!io !fs !exec)
def xat_check_p16b(comp, td):
    exp_pure = "(200 t 75 (91 1))"
    sb_lp = xat_put_file(td, "p16b_sb.aln", xat_p16b_jit_src())
    return xat_bind_err(
        ep(_gc),
        xat_p14_check_parity(
            comp,
            td,
            "p16b_arena",
            xat_p16b_pure_src(),
            "p16b-run",
            exp_pure,
            True,
            "Phase16B-arena"
        ),
        (
            lambda bp1, bp2:
                xat_bind_err(
                    eb(gc_b_2, ab_b, out_b, _eb),
                    xat_run_env_stats(bp2, ["--gc-size", "65536", "--call", "p16b-bump-200"], "Phase16B bump-reset"),
                    (("Phase16B bump-reset expected 200, 0 GCs, tiny ALLOC_BYTES (<16384), got out=" + xat_trim(out_b) + " gc=" + str(gc_b_2) + " alloc=" + str(ab_b)) if ((not al_equal(xat_trim(out_b), "200")) or (not al_num_eq(gc_b_2, 0)) or (ab_b >= 16384)) else xat_checks(
                        xat_p16b_grow_chk(bp1, "Phase16B arena grow-shrink -O1"),
                        xat_p16b_grow_chk(bp2, "Phase16B arena grow-shrink -O2"),
                        xat_cmd_call_ok(comp, "--jit-aln", sb_lp, "p16b-jit-sb", "t", "Phase16B xa-jit-sandbox with-arena"),
                        _exact(
                            comp("--gc-size", "65536", "--jit-aln", sb_lp, "--call", "p16b-jit-sb"),
                            "t",
                            "Phase16B xa-jit-sandbox with-arena GC64K"
                        ),
                        xat_call_ok(bp1, "p16b-arena-64", "75", "Phase16B arena depth 64 -O1"),
                        xat_call_ok(bp2, "p16b-arena-64", "75", "Phase16B arena depth 64 -O2"),
                        _fail(
                            bp1("--call", "p16b-arena-65"),
                            ("with-arena nesting depth exceeded")(),
                            "Phase16B arena depth 65 trap -O1"
                        ),
                        _fail(
                            bp2("--call", "p16b-arena-65"),
                            ("with-arena nesting depth exceeded")(),
                            "Phase16B arena depth 65 trap -O2"
                        ),
                        xat_call_ok(bp1, "p16b-catch-ok", "1716", "Phase16B catch depth 1709 -O1"),
                        xat_call_ok(bp2, "p16b-catch-ok", "1716", "Phase16B catch depth 1709 -O2"),
                        _fail(
                            bp1("--call", "p16b-catch-trap"),
                            ("Catch-return nesting depth exceeded")(),
                            "Phase16B catch depth 1710 trap -O1"
                        ),
                        _fail(
                            bp2("--call", "p16b-catch-trap"),
                            ("Catch-return nesting depth exceeded")(),
                            "Phase16B catch depth 1710 trap -O2"
                        ),
                        xat_call_ok(bp1, "p16b-wsym-arena", "(t \"wsym_ar_63\" t)", "Phase16B arena wsym -O1"),
                        xat_call_ok(bp2, "p16b-wsym-arena", "(t \"wsym_ar_63\" t)", "Phase16B arena wsym -O2"),
                        xat_cmd_call_ok(
                            bp1,
                            "--gc-size",
                            "65536",
                            "p16b-wsym-arena",
                            "(t \"wsym_ar_63\" t)",
                            "Phase16B arena wsym -O1 GC64K"
                        ),
                        xat_cmd_call_ok(
                            bp2,
                            "--gc-size",
                            "65536",
                            "p16b-wsym-arena",
                            "(t \"wsym_ar_63\" t)",
                            "Phase16B arena wsym -O2 GC64K"
                        )
                    ))
                )
        )(xat_path_join(td, "p16b_arena_o1_elf"), xat_path_join(td, "p16b_arena_o2_elf"))
    )

# Phase 17C XAO check: verify cross-module capability propagation and `!dyn` enforcement in `alien-link`.
# !caps: (!fs !exec)
def xat_check_p16c_xao(linker_bin, comp, td):
    if ((linker_bin is None) or al_equal(linker_bin, "") or (xat_stat_exists(linker_bin) is None)):
        return None
    else:
        xd = xat_path_join(td, "p16c_xao")
        c1 = xat_path_join(xd, "c1.aln")
        c2_bad = xat_path_join(xd, "c2_bad.aln")
        c2_ok = xat_path_join(xd, "c2_ok.aln")
        d1 = xat_path_join(xd, "d1.aln")
        d2 = xat_path_join(xd, "d2.aln")
        d3_bad = xat_path_join(xd, "d3_bad.aln")
        bad_man = xat_path_join(xd, "bad.manifest")
        ok_man = xat_path_join(xd, "ok.manifest")
        dyn_man = xat_path_join(xd, "dyn.manifest")
        dbad_man = xat_path_join(xd, "dbad.manifest")
        bad_elf = xat_path_join(xd, "bad_elf")
        ok_elf = xat_path_join(xd, "ok_elf")
        dyn_elf = xat_path_join(xd, "dyn_elf")
        dbad_elf = xat_path_join(xd, "dbad_elf")
        cd1 = xat_path_join(xd, "c1")
        cd2 = xat_path_join(xd, "c2")
        cd3 = xat_path_join(xd, "c3")
        cd4 = xat_path_join(xd, "c4")
        sys_mkdir(xd)
        write_file(c1, "(export log-x)\n(def log-x (x) !io (print x) (+ x 41))\n")
        write_file(c2_bad, "(def main-c () (log-x 1))\n")
        write_file(
            c2_ok,
            "(def apply1 (f x) (funcall f x))\n(def main-c () !io (apply1 (lambda (n) (+ n 1)) (log-x 0)))\n"
        )
        write_file(d1, "(def mk-log () (!io !dyn) (lambda (x) (print x) x))\n")
        write_file(
            d2,
            "(def apply-dyn (f x) !dyn (funcall f x))\n(def main-d () (!io !dyn) (apply-dyn (mk-log) 77))\n"
        )
        write_file(d3_bad, "(def apply-p (f x) (funcall f x))\n")
        write_file(bad_man, (c1 + "\n" + c2_bad + "\n"))
        write_file(ok_man, (c1 + "\n" + c2_ok + "\n"))
        write_file(dyn_man, (d1 + "\n" + d2 + "\n"))
        write_file(dbad_man, (d1 + "\n" + d3_bad + "\n"))
        return al_or(
            xat_expect_fail_tokens(
                [
                    linker_bin,
                    "--manifest",
                    bad_man,
                    "--out-elf",
                    bad_elf,
                    "--compiler",
                    comp,
                    "--cache-dir",
                    cd1,
                    "--workers",
                    "1"
                ],
                ["Capability error"],
                "Phase16C-xao-bad"
            ),
            lambda: xat_bind_ok(
                ok(out, _err),
                xat_exec_check(
                    [
                        linker_bin,
                        "--manifest",
                        ok_man,
                        "--out-elf",
                        ok_elf,
                        "--compiler",
                        comp,
                        "--cache-dir",
                        cd2,
                        "--workers",
                        "1"
                    ],
                    "",
                    "Phase16C-xao-ok-link"
                ),
                al_or(
                    xat_expect_ok_tokens([ok_elf, "--call", "main-c"], ["0", "42"], "Phase16C-xao-ok-run"),
                    lambda: xat_bind_ok(
                        okd(outd, _errd),
                        xat_exec_check(
                            [
                                linker_bin,
                                "--manifest",
                                dyn_man,
                                "--out-elf",
                                dyn_elf,
                                "--compiler",
                                comp,
                                "--cache-dir",
                                cd3,
                                "--workers",
                                "1"
                            ],
                            "",
                            "Phase16C-xao-dyn-link"
                        ),
                        al_or(
                            xat_expect_ok_tokens([dyn_elf, "--call", "main-d"], ["77"], "Phase16C-xao-dyn-run"),
                            lambda: xat_expect_fail_tokens(
                                [
                                    linker_bin,
                                    "--manifest",
                                    dbad_man,
                                    "--out-elf",
                                    dbad_elf,
                                    "--compiler",
                                    comp,
                                    "--cache-dir",
                                    cd4,
                                    "--workers",
                                    "1"
                                ],
                                ["Link error"],
                                "Phase16C-xao-dyn-pure-ind"
                            )
                        )
                    )
                )
            )
        )

# Phase 17C XAO typed-effect check (Wave-T7 L-1): a top-level effectful function passed to another unit's typed-effect
# `(fn ... !e)` parameter, or used as a cross-unit `spawn` target, is charged to its caller and links without !dyn like a
# whole-program build; a pure caller still fails to compile, and an unsearchable --cache-dir is a clean diagnostic.
# !caps: (!fs !exec)
def xat_check_p16c_xao_targ(linker_bin, comp, td):
    if ((linker_bin is None) or al_equal(linker_bin, "") or (xat_stat_exists(linker_bin) is None)):
        return None
    else:
        xd = xat_path_join(td, "p16c_xao_targ")
        ua = xat_path_join(xd, "ua.aln")
        ub = xat_path_join(xd, "ub.aln")
        uc = xat_path_join(xd, "uc.aln")
        up = xat_path_join(xd, "up.aln")
        us = xat_path_join(xd, "us.aln")
        ok_man = xat_path_join(xd, "ok.manifest")
        pure_man = xat_path_join(xd, "pure.manifest")
        sp_man = xat_path_join(xd, "spawn.manifest")
        np = xat_path_join(xd, "noperm")
        sys_mkdir(xd)
        write_file(ua, "(def (apply-it !e) ((f (fn () i64 !e))) -> i64 !e (f))\n")
        write_file(
            ub,
            ("(def io-th () -> i64 !io (progn (print \"IO-TH-RAN\") 7))\n" + "(def wk (parent) (!io !actors) (progn (print \"WK-RAN\") (send parent 5)))\n")
        )
        write_file(
            uc,
            ("(def io-th2 () -> i64 !io (progn (print \"IO-TH2-RAN\") 8))\n" + "(def main-t () -> i64 !io (+ (apply-it io-th) (apply-it io-th2)))\n")
        )
        write_file(up, "(def main-p () -> i64 (apply-it io-th))\n")
        write_file(
            us,
            ("(def wk2 (parent) (!io !actors) (progn (print \"WK2-RAN\") (send parent 6)))\n" + "(def main-s () (!io !actors) (let ((a (spawn wk (list (self)))) (va (recv-match (x x))) (b (spawn wk2 (list (self)))) (vb (recv-match (y y)))) (+ va vb)))\n")
        )
        write_file(ok_man, (ua + "\n" + ub + "\n" + uc + "\n"))
        write_file(pure_man, (ua + "\n" + ub + "\n" + up + "\n"))
        write_file(sp_man, (ub + "\n" + us + "\n"))
        link = (lambda man, elf, cdir: [
            linker_bin,
            "--manifest",
            man,
            "--out-elf",
            elf,
            "--compiler",
            comp,
            "--cache-dir",
            cdir,
            "--workers",
            "1"
        ])
        ok_elf = xat_path_join(xd, "ok_elf")
        sp_elf = xat_path_join(xd, "sp_elf")
        e1 = xat_expect_ok_tokens(
            link(ok_man, ok_elf, xat_path_join(xd, "c1")),
            ["Built"],
            "Phase16C-xao-targ-link"
        )
        e2 = (
            e1
            if al_truthy(e1)
            else xat_expect_ok_tokens(
                [ok_elf, "--call", "main-t"],
                ["IO-TH-RAN", "IO-TH2-RAN", "15"],
                "Phase16C-xao-targ-run"
            )
        )
        e3 = (
            e2
            if al_truthy(e2)
            else xat_expect_fail_tokens(
                link(pure_man, xat_path_join(xd, "pure_elf"), xat_path_join(xd, "c2")),
                ["Capability error", "requires !io"],
                "Phase16C-xao-targ-pure-rej"
            )
        )
        e4 = (
            e3
            if al_truthy(e3)
            else xat_expect_ok_tokens(
                link(sp_man, sp_elf, xat_path_join(xd, "c3")),
                ["Built"],
                "Phase16C-xao-spawn-link"
            )
        )
        return al_or(
            (
                e4
                if al_truthy(e4)
                else xat_expect_ok_tokens(
                    [sp_elf, "--call", "main-s"],
                    ["WK-RAN", "WK2-RAN", "11"],
                    "Phase16C-xao-spawn-run"
                )
            ),
            lambda: (sys_mkdir(np), sys_exec(["/bin/chmod", "000", np], ""), (
                lambda probe:
                    (
                        lambda res:
                            (
                                lambda comb:
                                    (sys_exec(["/bin/chmod", "700", np], ""), (None if (res is None) else ("Phase16C-xao-noperm-cache: link into an unsearchable --cache-dir succeeded" if al_num_eq(head(res), 0) else (("Phase16C-xao-noperm-cache: expected a clean cache-access diagnostic, got: " + xat_trunc(comb, 200)) if ((string_find(comb, "Cannot access XAO cache directory", 0) < 0) or
                                        (string_find(comb, "Backtrace", 0) >= 0)) else None))))[-1]
                            )(("" if (res is None) else (head(tail(res)) + nth(2, res))))
                    )((
                            None
                            if al_num_eq(head(probe), 0)
                            else sys_exec(link(ok_man, xat_path_join(xd, "np_elf"), np), "")
                        ))
            )(sys_exec(["/bin/sh", "-c", "ls -- \"$1\" >/dev/null 2>&1", "_", np], "")))[-1]
        )

# Phase 17C: verify pure-by-default `!caps`/`!dyn` builds, 23 static capability/purity/escape rejects, and cross-module XAO capability checks.
# !caps: (!fs !exec)
def xat_check_p16c(cli_bin, comp, linker_bin, td):
    f_in = xat_put_file(td, "p16c_in.txt", "hello-caps")
    lp_pos = xat_put_file(
        td,
        "p16c_pos.aln",
        string_join(
            [
                "(def- p16c-add ((a i64) (b i64)) -> i64 (+ a b))",
                "(def- p16c-my-map (f xs) (if (null xs) nil (cons (funcall f (car xs)) (p16c-my-map f (cdr xs)))))",
                "(def- p16c-log ((s str)) !io (print s))",
                ("(def- p16c-rd () -> str (!io !fs-ro) (let ((txt (read-file \"" + f_in + "\"))) (print (len txt)) txt))"),
                "(def- p16c-act () -> i64 !actors (let ((_p (spawn (lambda (par) (send par 42)) (list (self))))) (recv)))",
                "(def p16c-run () (!io !fs-ro !actors) (p16c-log \"hi\") (list (p16c-add 20 22) (p16c-my-map (lambda (x) (+ x 1)) '(10 20)) (p16c-rd) (p16c-act)))"
            ],
            "\n"
        )
    )
    bp_pos = xat_path_join(td, "p16c_pos_elf")
    lp_dyn = xat_put_file(
        td,
        "p16c_dyn.aln",
        string_join(
            [
                "(def- p16c-dyn-map (f xs) !dyn (if (null xs) nil (cons (funcall f (car xs)) (p16c-dyn-map f (cdr xs)))))",
                "(def p16c-dyn-run () (!io !dyn) (p16c-dyn-map (lambda (x) (print x) (+ x 1)) '(5 6)))"
            ],
            "\n"
        )
    )
    bp_dyn = xat_path_join(td, "p16c_dyn_elf")
    eb = xat_exec_check(
        [cli_bin, "--compiler", comp, "--file", lp_pos, "--caps", "io,fs-ro,actors", "-O2", "--bin", bp_pos],
        "",
        "Phase16C build pos"
    )
    return xat_bind_ok(ok(_out, _err), eb, al_or(
        xat_expect_ok_tokens(
            [bp_pos, "--call", "p16c-run"],
            ["hi", "10", "(42 (11 21) \"hello-caps\" 42)"],
            "Phase16C run pos"
        ),
        lambda: xat_bind_ok(
            okd(outd, _errd),
            xat_exec_check(
                [cli_bin, "--compiler", comp, "--file", lp_dyn, "--caps", "io", "-O2", "--bin", bp_dyn],
                "",
                "Phase16C build dyn"
            ),
            al_or(
                xat_call_ok(bp_dyn, "p16c-dyn-run", "5\n6\n(6 7)", "Phase16C run dyn"),
                lambda: al_or(
                    xat_check_cli_rejects_loop(
                        cli_bin,
                        comp,
                        td,
                        [
                            [
                                "p16c_rej_unann_bi",
                                "(def f () (print 1))\n",
                                None,
                                ["Capability error", "pure by default"],
                                "Phase16C-rej-unann-builtin"
                            ],
                            [
                                "p16c_rej_unann_call",
                                "(def h (x) !io (print x))\n(def f (x) (h x))\n",
                                None,
                                ["Capability error", "!io"],
                                "Phase16C-rej-unann-helper"
                            ],
                            [
                                "p16c_rej_bang_pure",
                                "(def f (x) !pure x)\n",
                                None,
                                ["Capability error", "!pure is removed"],
                                "Phase16C-rej-bang-pure"
                            ],
                            [
                                "p16c_rej_none",
                                "(def f () !io 1)\n",
                                ["--caps", "none"],
                                ["Capability error", "declared !io", "--caps"],
                                "Phase16C-rej-caps-none"
                            ],
                            ["p16c_rej_defvar", "(defvar pg 0)\n(def f () 1)\n", None, ["Pure error"], "Phase16C-rej-defvar"],
                            [
                                "p16c_rej_setq",
                                "(def f () (let ((x 1)) (setq x 2) x))\n",
                                None,
                                ["Pure error"],
                                "Phase16C-rej-setq"
                            ],
                            ["p16c_rej_while", "(def f () (while t 1))\n", None, ["Pure error"], "Phase16C-rej-while"],
                            [
                                "p16c_rej_esc_bi",
                                "(def my-map (f xs) !dyn (if (null xs) nil (cons (funcall f (car xs)) (my-map f (cdr xs)))))\n(def run () !io (my-map print '(1 2)))\n",
                                None,
                                ["Capability error", "cannot escape", "!dyn"],
                                "Phase16C-rej-escape-builtin"
                            ],
                            [
                                "p16c_rej_esc_lam",
                                "(def my-map (f xs) !dyn (if (null xs) nil (cons (funcall f (car xs)) (my-map f (cdr xs)))))\n(def run () !io (my-map (lambda (x) (print x) x) '(1 2)))\n",
                                None,
                                ["Capability error", "cannot escape", "!dyn"],
                                "Phase16C-rej-escape-lambda"
                            ],
                            [
                                "p16c_rej_missing_dyn",
                                "(def my-map (f xs) (if (null xs) nil (cons (funcall f (car xs)) (my-map f (cdr xs)))))\n(def run () (!io !dyn) (my-map (lambda (x) (print x) x) '(1 2)))\n",
                                None,
                                ["Capability error", "dynamic closure call requires !dyn"],
                                "Phase16C-rej-missing-dyn"
                            ],
                            [
                                "p16c_rej_pmap_lam",
                                "(def run () (!actors !io) (pmap (lambda (x) (print x) x) '(1 2)))\n",
                                None,
                                ["Capability error", "pmap worker function must be pure"],
                                "Phase16C-rej-pmap-impure-lam"
                            ],
                            [
                                "p16c_rej_pmap_fn",
                                "(def log-v (x) !io (print x) x)\n(def run () (!actors !io) (pmap log-v '(1 2)))\n",
                                None,
                                ["Capability error", "pmap target", "must be pure"],
                                "Phase16C-rej-pmap-impure-fn"
                            ],
                            [
                                "p16c_rej_dyn_call",
                                "(def dyn-call (f x) !dyn (funcall f x))\n(def pure-fn (f x) (dyn-call f x))\n",
                                None,
                                ["Capability error", "!dyn"],
                                "Phase16C-rej-dyn-call"
                            ],
                            [
                                "p16c_rej_dyn_esc",
                                "(def dyn-call (f x) !dyn (funcall f x))\n(def pure-esc () dyn-call)\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-dyn-esc"
                            ],
                            [
                                "p16c_rej_dyn_lam",
                                "(def dyn-call (f x) !dyn (funcall f x))\n(def pure-lam () (lambda (f x) (dyn-call f x)))\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-dyn-lam"
                            ],
                            [
                                "p16c_rej_pmap_ind",
                                "(def mk () (!io !dyn) (lambda (x) (print x) x))\n(def run-w1 (fs) (!actors !dyn) (pmap (lambda (f) (funcall f 1)) fs))\n(def main () (!io !actors !dyn) (run-w1 (list (mk))))\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-pmap-ind"
                            ],
                            [
                                "p16c_rej_pmap_dyn",
                                "(def dyn-call (f x) !dyn (funcall f x))\n(def run-w2 (fs) !actors (pmap (lambda (f) (dyn-call f 1)) fs))\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-pmap-dyn"
                            ],
                            [
                                "p16c_rej_top_ind",
                                "(def mk () (!io !dyn) (lambda (x) (print x)))\n(def id (x) x)\n((id (mk)) 42)\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-top-ind"
                            ],
                            [
                                "p16c_rej_pmap_funcall",
                                "(def mk () (!io !dyn) (lambda () (print 42)))\n(def run-s (fs) !actors (pmap funcall fs))\n(def main () (!io !actors !dyn) (run-s (list (mk))))\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-pmap-funcall"
                            ],
                            [
                                "p16c_rej_fc_funcall",
                                "(def pure-c (f x) (funcall funcall f x))\n(def main () (!io !dyn) (pure-c (lambda (v) (print v) v) 42))\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-fc-funcall"
                            ],
                            [
                                "p16c_rej_fc_pmap",
                                "(def run-fp (xs) (!actors !io !dyn) (funcall pmap (lambda (x) (print x) x) xs))\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-fc-pmap"
                            ],
                            [
                                "p16c_rej_esc_pmap",
                                "(def run-ep (xs) (!actors !io !dyn) (let ((p pmap)) (funcall p (lambda (x) (print x) x) xs)))\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-esc-pmap"
                            ],
                            [
                                "p16c_rej_fc_spawn",
                                "(def mk () (!io !dyn) (lambda () (print 1)))\n(def run-fs (f) !actors (funcall spawn f nil))\n(def main () (!io !actors !dyn) (run-fs (mk)))\n",
                                None,
                                ["Capability error"],
                                "Phase16C-rej-fc-spawn"
                            ]
                        ]
                    ),
                    lambda: al_or(
                        xat_check_p16c_xao(linker_bin, comp, td),
                        lambda: xat_check_p16c_xao_targ(linker_bin, comp, td)
                    )
                )
            )
        )
    ))

# Phase 17D: verify selective `recv-match` (`:when` guards, `:after 0`/25ms real wait, FIFO preservation, ADT patterns) under `--caps actors`.
# !caps: (!io !fs !exec)
def xat_check_p16d(cli_bin, comp, td):
    bp1 = xat_path_join(td, "p16d_o1_elf")
    bp2 = xat_path_join(td, "p16d_o2_elf")
    lp = xat_put_file(
        td,
        "p16d_recvmatch.aln",
        string_join(
            [
                "(data p16msg (Ping (id i64) (tag str)) (Stop))",
                "(def p16d-run () !actors",
                "  (send (self) (list 'num 5))",
                "  (send (self) (list 'other \"skip\"))",
                "  (send (self) (list 'num 25))",
                "  (let* ((r1 (recv-match",
                "               ((list 'num n) :when (> n 10) (list 'hit n))",
                "               ((:after 100) 'timeout)))",
                "         (r2 (recv))",
                "         (r3 (recv))",
                "         (r4 (recv-match ((list 'num n) n) ((:after 0) 'timed0)))",
                "         (r5 (recv-match ((list 'num n) n) ((:after 25) 'timed25)))",
                "         (_p0 (send (self) (Stop)))",
                "         (_p1 (send (self) (Ping 3 \"lo\")))",
                "         (_p2 (send (self) (Ping 42 \"hi\")))",
                "         (a1 (recv-match",
                "               ((Ping id tag) :when (> id 10) (list id tag))",
                "               ((:after 100) 'atmo)))",
                "         (a2 (recv))",
                "         (a3 (recv)))",
                "    (list r1 r2 r3 r4 r5 a1 (stop-p a2) (list (ping-id a3) (ping-tag a3)))))"
            ],
            "\n"
        )
    )
    exp = "((hit 25) (num 5) (other \"skip\") timed0 timed25 (42 \"hi\") t (3 \"lo\"))"
    return al_or(
        xat_checks(
            _ok(
                cli_bin("--compiler", comp, "--file", lp, "--caps", "actors", "--bin", bp1),
                "Built"(),
                "Phase16D build -O1"
            ),
            _ok(
                cli_bin("--compiler", comp, "--file", lp, "--caps", "actors", "-O2", "--bin", bp2),
                "Built"(),
                "Phase16D build -O2"
            )
        ),
        lambda: (
            lambda t0:
                (
                    lambda er:
                        (
                            lambda dt_ms:
                                (er if (not (er is None)) else (("Phase16D :after 25 across 3 runs completed too fast (" + str(dt_ms) + " ms < 45 ms)") if (dt_ms < 45) else None))
                        )(al_div((sys_time_ns() - t0), 1000000))
                )(xat_first_err(
                        [
                            xat_call_ok(bp1, "p16d-run", exp, "Phase16D -O1"),
                            xat_call_ok(bp2, "p16d-run", exp, "Phase16D -O2"),
                            xat_cmd_call_ok(bp2, "--gc-size", "65536", "p16d-run", exp, "Phase16D -O2 GC64K")
                        ]
                    ))
        )(sys_time_ns())
    )

# Phase 17A XAO check: verify cross-module `!` uniqueness enforcement (plain, string-typed, mixed-case) in `alien-link`.
# !caps: (!fs !exec)
def xat_check_p16a_xao(linker_bin, comp, td):
    xd = xat_path_join(td, "p16a_xao")
    u1 = xat_path_join(xd, "u1.aln")
    u2_bad = xat_path_join(xd, "u2_bad.aln")
    u2_ok = xat_path_join(xd, "u2_ok.aln")
    bad_man = xat_path_join(xd, "bad.manifest")
    ok_man = xat_path_join(xd, "ok.manifest")
    bad_elf = xat_path_join(xd, "bad_elf")
    ok_elf = xat_path_join(xd, "ok_elf")
    c1 = xat_path_join(xd, "c1")
    c2 = xat_path_join(xd, "c2")
    sys_mkdir(xd)
    write_file(
        u1,
        "(export pub-u)\n(defun mut-xao ((v !vec)) -> !vec (vec-set v 0 99))\n(defun mut-str ((v \"!vec\")) -> !vec (vec-set v 0 88))\n(defun MutCase ((v !vec)) -> !vec (vec-set v 0 77))\n(defun pub-u () (list (mut-xao (vec 1 2)) (mut-str (vec 1 2)) (MutCase (vec 1 2))))\n"
    )
    write_file(
        u2_bad,
        "(defun main-u () -> i64 (let ((s (vec 1 2))) (let ((a s)) (mut-xao s) (vec-ref a 0))))\n"
    )
    write_file(u2_ok, "(defun main-u () -> i64 (vec-ref (mut-xao (vec 1 2)) 0))\n")
    write_file(bad_man, (u1 + "\n" + u2_bad + "\n"))
    write_file(ok_man, (u1 + "\n" + u2_ok + "\n"))
    u2_bad2 = xat_put_file(
        xd,
        "u2_bad2.aln",
        "(defun main-u () -> i64 (let ((s (vec 1 2))) (let ((a s)) (mut-str s) (vec-ref a 0))))\n"
    )
    bad2_man = xat_put_file(xd, "bad2.manifest", (u1 + "\n" + u2_bad2 + "\n"))
    bad2_elf = xat_path_join(xd, "bad2_elf")
    c3 = xat_path_join(xd, "c3")
    u2_bad3 = xat_put_file(
        xd,
        "u2_bad3.aln",
        "(defun main-u () -> i64 (let ((s (vec 1 2))) (MutCase s) (MutCase s) 0))\n"
    )
    bad3_man = xat_put_file(xd, "bad3.manifest", (u1 + "\n" + u2_bad3 + "\n"))
    bad3_elf = xat_path_join(xd, "bad3_elf")
    c4 = xat_path_join(xd, "c4")
    return al_or(
        xat_checks(
            _fail(
                linker_bin("--manifest", bad_man, "--out-elf", bad_elf, "--compiler", comp, "--cache-dir", c1, "--workers", "1"),
                ("Uniqueness error")(),
                "Phase16A-xao-bad"
            ),
            _fail(
                linker_bin("--manifest", bad2_man, "--out-elf", bad2_elf, "--compiler", comp, "--cache-dir", c3, "--workers", "1"),
                ("Uniqueness error")(),
                "Phase16A-xao-bad-str-export"
            ),
            _fail(
                linker_bin("--manifest", bad3_man, "--out-elf", bad3_elf, "--compiler", comp, "--cache-dir", c4, "--workers", "1"),
                ("Uniqueness error")(),
                "Phase16A-xao-bad-mixedcase"
            )
        ),
        lambda: xat_bind_ok(
            ok(out, _err),
            xat_exec_check(
                [
                    linker_bin,
                    "--manifest",
                    ok_man,
                    "--out-elf",
                    ok_elf,
                    "--compiler",
                    comp,
                    "--cache-dir",
                    c2,
                    "--workers",
                    "1"
                ],
                "",
                "Phase16A-xao-ok-link"
            ),
            xat_call_ok(ok_elf, "main-u", "99", "Phase16A-xao-ok-run")
        )
    )

# Write each `(file . source)` unit under `cd`, returning the manifest text (one absolute path per line).
# !caps: !fs
def xat_p17ovr_write(cd, units, acc):
    if (units is None):
        return acc
    else:
        fp = xat_put_file(cd, head(head(units)), tail(head(units)))
        return xat_p17ovr_write(cd, tail(units), (acc + fp + "\n"))

# Link one multi-unit case under `xd/<tag>` with `alien-link`: a `fail-p` case must fail with `want` in its output,
# any other case must link and print exactly `want` from `main`.
# !caps: (!fs !exec)
def xat_p17ovr_case(linker_bin, comp, xd, tag, units, fail_p, want):
    cd = xat_path_join(xd, tag)
    _d = sys_mkdir(cd)
    man = xat_put_file(cd, "manifest", xat_p17ovr_write(cd, units, ""))
    elf = xat_path_join(cd, "bin")
    argv = [
        linker_bin,
        "--manifest",
        man,
        "--out-elf",
        elf,
        "--compiler",
        comp,
        "--cache-dir",
        xat_path_join(cd, "cache"),
        "--workers",
        "1"
    ]
    label = ("Phase17A-xao-" + tag)
    if al_truthy(fail_p):
        return xat_expect_fail_tokens(argv, [want], label)
    else:
        return xat_bind_ok(
            ok(out, _err),
            xat_exec_check(argv, "", (label + "-link")),
            xat_call_ok(elf, "main", want, (label + "-run"))
        )

# Builds one multi-unit program through the CLI route (`alien --aln-manifest M --xao-cache D --run main`, which
# drives alien-link), expecting the build to fail with `want` (fail-p) or the run to print output containing it.
# !caps: (!fs !exec)
def xat_o4r9_cli_xao_case(cli_bin, comp, linker_bin, xd, tag, units, fail_p, want):
    cd = xat_path_join(xd, tag)
    _d = sys_mkdir(cd)
    man = xat_put_file(cd, "manifest", xat_p17ovr_write(cd, units, ""))
    argv = [
        cli_bin,
        "--aln-manifest",
        man,
        "--xao-cache",
        xat_path_join(cd, "xc"),
        "--compiler",
        comp,
        "--xao-linker",
        linker_bin,
        "--run",
        "main"
    ]
    label = ("Phase17A-cli-xao-" + tag)
    if al_truthy(fail_p):
        return xat_expect_fail_tokens(argv, [want], label)
    else:
        return xat_bind_ok(
            ok(out, _err),
            xat_exec_check(argv, "", label),
            (None if al_truthy(xat_contains(out, want)) else (label + " expected output containing '" + want + "', got: " + xat_trunc(out, 200)))
        )

# XAO shape preservation: module expansion (with or without a defmacro prelude) and type-alias expansion keep
# malformed parameter specs, typed let binders, field specs and dotted return types verbatim, so alien-link and
# `alien --xao-cache` reject them with the whole-program diagnostics instead of linking or crashing.
# !caps: (!fs !exec)
def xat_check_o4r9_xao(cli_bin, comp, linker_bin, td):
    xd = xat_path_join(td, "o4r9_xao")
    mac = "(defmacro twice (x) `(* 2 ,x))\n"
    sys_mkdir(xd)
    return xat_first_err(
        [
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-mm-param-no-type", [
                cons(
                    "u1.aln",
                    (mac + "(module m (export f) (def f ((x)) x))\n(import m)\n(def main () (twice (f 1)))\n")
                )
            ], True, "Invalid parameter specification"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-mm-param-dotted", [
                cons(
                    "u1.aln",
                    (mac + "(module m (export f) (def f ((x i64 . 3)) x))\n(import m)\n(def main () (twice (f 1)))\n")
                )
            ], True, "Malformed expression: improper argument list"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-mod-param-extra", [
                cons(
                    "u1.aln",
                    "(module m (export f) (def f ((x i64 (> x 0) 99)) x))\n(import m)\n(def main () (f 1))\n"
                )
            ], True, "Invalid parameter specification"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-mm-let-binder", [
                cons(
                    "u1.aln",
                    (mac + "(module m (export g) (def g (y) (let (((x) y)) x)))\n(import m)\n(def main () (twice (g 1)))\n")
                )
            ], True, "Invalid typed binding in let/let*"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-alias-param-extra", [
                cons("u1.aln", "(type myint i64)\n(def f ((x myint (> x 0) 99)) x)\n"),
                cons("u2.aln", "(def main () (f 1))\n")
            ], True, "Invalid parameter specification"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-alias-struct-extra", [
                cons("u1.aln", "(type myint i64)\n(struct s (a myint) (f i64 99))\n"),
                cons("u2.aln", "(def main () 1)\n")
            ], True, "Struct error: invalid field specification in s"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-mod-ret-dotted", [cons("u1.aln", "(module m (export f) (def f () -> (i64 . 1) 1))\n(import m)\n(def main () (f))\n")], True, "Type error: invalid type expression (i64 . 1)"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-ret-dotted", [cons("u1.aln", "(def f () -> (i64 . 1) 1)\n"), cons("u2.aln", "(def main () (f))\n")], True, "Type error: invalid type expression (i64 . 1)"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-mm-data-dotted", [
                cons(
                    "u1.aln",
                    (mac + "(module m (export dd V) (data dd (V (f i64 . 2))))\n(import m)\n(def main () (twice 1))\n")
                )
            ], True, "Data error: invalid field specification in m/dd/m/v"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-mac-struct-dotted", [cons("u1.aln", (mac + "(struct s (f . i64))\n(def main () (twice 1))\n"))], True, "Struct error: malformed field list in s"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-mm-ok", [
                cons(
                    "u1.aln",
                    (mac + "(module m (export f) (def f ((x i64 (> x 0))) -> i64 x))\n(import m)\n(def main () (twice (f 21)))\n")
                )
            ], None, "42"),
            xat_p17ovr_case(linker_bin, comp, xd, "o4r9-alias-ok", [
                cons(
                    "u1.aln",
                    "(type myint i64)\n(struct s (a myint) (b i64))\n(def f ((x myint (> x 0))) -> myint (let (((y myint) x)) y))\n"
                ),
                cons("u2.aln", "(def main () (+ (f 2) (s-b (make-s 1 40))))\n")
            ], None, "42"),
            xat_o4r9_cli_xao_case(cli_bin, comp, linker_bin, xd, "o4r9-cli-mm-param-no-type", [
                cons(
                    "u1.aln",
                    (mac + "(module m (export f) (def f ((x)) x))\n(import m)\n(def main () (twice (f 1)))\n")
                )
            ], True, "Invalid parameter specification"),
            xat_o4r9_cli_xao_case(cli_bin, comp, linker_bin, xd, "o4r9-cli-mod-ret-dotted", [cons("u1.aln", "(module m (export f) (def f () -> (i64 . 1) 1))\n(import m)\n(def main () (f))\n")], True, "Type error: invalid type expression (i64 . 1)"),
            xat_o4r9_cli_xao_case(cli_bin, comp, linker_bin, xd, "o4r9-cli-alias-let-binder", [cons("u1.aln", "(type myint i64)\n(def g (y) (let (((x myint 7) y)) x))\n(def main () (g 1))\n")], True, "Invalid typed binding in let/let*"),
            xat_o4r9_cli_xao_case(cli_bin, comp, linker_bin, xd, "o4r9-cli-mm-ok", [
                cons(
                    "u1.aln",
                    (mac + "(module m (export f) (def f ((x i64 (> x 0))) -> i64 x))\n(import m)\n(def main () (twice (f 21)))\n")
                )
            ], None, "42")
        ]
    )

# Phase 17A XAO stdlib-override and transitive-alias checks: a sibling's user `vec-get-or`/`map-get-or`/`get-or`
# (typed or not) is never borrowed like the builtin (U4), and a `!T` alias from a third unit expands in stubs (U7).
# !caps: (!fs !exec)
def xat_check_p17a_xao_ovr(linker_bin, comp, td):
    xd = xat_path_join(td, "p17a_xao_ovr")
    sys_mkdir(xd)
    return xat_first_err(
        [
            xat_p17ovr_case(linker_bin, comp, xd, "u4-vec", [
                cons(
                    "ov.aln",
                    "(def vec-get-or ((v (vec i64)) (idx i64) (d i64)) -> (pair (vec i64) i64) (cons v idx))\n"
                ),
                cons(
                    "caller.aln",
                    "(def leak ((v (!vec i64))) -> (list i64)\n  (let* ((p (vec-get-or v 0 0)) (a (vec-set v 0 99))) (list (vec-ref (car p) 0) (vec-ref a 0))))\n(def main () (leak (vec 1 2 3)))\n"
                )
            ], True, "Uniqueness error"),
            xat_p17ovr_case(linker_bin, comp, xd, "u4-map", [
                cons(
                    "ov.aln",
                    "(def map-get-or ((m (map str i64)) (k str) (d i64)) -> (pair (map str i64) i64) (cons m d))\n"
                ),
                cons(
                    "caller.aln",
                    "(def leak ((m (!map str i64))) -> (list i64)\n  (let* ((p (map-get-or m \"k\" 0)) (a (map-put m \"k\" 99))) (list (map-get (car p) \"k\") (map-get a \"k\"))))\n(def main () (leak (map \"k\" 1)))\n"
                )
            ], True, "Uniqueness error"),
            xat_p17ovr_case(linker_bin, comp, xd, "u4-get", [
                cons(
                    "ov.aln",
                    "(def get-or ((v (vec i64)) (idx i64) (d i64)) -> (pair (vec i64) i64) (cons v idx))\n"
                ),
                cons(
                    "caller.aln",
                    "(def leak ((v (!vec i64))) -> (list i64)\n  (let* ((p (get-or v 0 0)) (a (vec-set v 0 99))) (list (vec-ref (car p) 0) (vec-ref a 0))))\n(def main () (leak (vec 1 2 3)))\n"
                )
            ], True, "Uniqueness error"),
            xat_p17ovr_case(linker_bin, comp, xd, "u4-untyped", [
                cons("ov.aln", "(def vec-get-or (v idx d) (cons v idx))\n"),
                cons(
                    "caller.aln",
                    "(def leak ((v (!vec i64))) -> list\n  (let* ((p (vec-get-or v 0 0)) (a (vec-set v 0 99))) (list p (vec-ref a 0))))\n(def main () (leak (vec 1 2 3)))\n"
                )
            ], True, "Uniqueness error"),
            xat_p17ovr_case(linker_bin, comp, xd, "u4-shared-ok", [
                cons(
                    "ov.aln",
                    "(def vec-get-or ((v (vec i64)) (idx i64) (d i64)) -> (pair (vec i64) i64) (cons v idx))\n"
                ),
                cons(
                    "caller.aln",
                    "(def use-shared ((v (vec i64))) -> (list i64)\n  (let* ((p (vec-get-or v 0 0)) (a (vec-set v 0 99))) (list (vec-ref (car p) 0) (vec-ref a 0) (cdr p))))\n(def main () (use-shared (vec 1 2 3)))\n"
                )
            ], None, "(1 99 0)"),
            xat_p17ovr_case(linker_bin, comp, xd, "u4-builtin-ok", [
                cons("lib.aln", "(def helper ((x i64)) -> i64 (+ x 1))\n"),
                cons(
                    "main.aln",
                    "(def rd ((v (!vec i64))) -> (list i64)\n  (let* ((x (vec-get-or v 0 0)) (m (map-get-or (map \"k\" 5) \"k\" 0)) (a (vec-set v 0 (helper x)))) (list x m (vec-ref a 0))))\n(def main () (rd (vec 1 2 3)))\n"
                )
            ], None, "(1 5 2)"),
            xat_p17ovr_case(linker_bin, comp, xd, "u7-alias", [
                cons("u_types.aln", "(type U (!vec i64))\n"),
                cons("u_ops.aln", "(def mut-u ((v U) (x i64)) -> U (vec-set v 0 x))\n"),
                cons(
                    "u_main.aln",
                    "(def main ()\n  (let* (((v (!vec i64)) (vec 1 2 3)) ((a (!vec i64)) (mut-u v 99))) (vec-ref a 0)))\n"
                )
            ], None, "99"),
            xat_p17ovr_case(linker_bin, comp, xd, "u7-generic-alias", [
                cons("g_types.aln", "(type (UV a) (!vec a))\n"),
                cons("g_ops.aln", "(def mut-uv ((v (UV i64)) (x i64)) -> (UV i64) (vec-set v 0 x))\n"),
                cons(
                    "g_main.aln",
                    "(def main () (let* (((v (!vec i64)) (vec 1 2 3)) (a (mut-uv v 77))) (vec-ref a 0)))\n"
                )
            ], None, "77")
        ]
    )

# Phase 17A XAO interface phase-2 checks (N-01/N-02): struct/data metas see cross-unit `type` aliases and struct names
# (raw f64/i64 layout and single-field arity match the defining unit's compile), sibling stubs may name the caller's
# own struct or alias, and stub types are checked statically exactly as in a whole-program compile.
# !caps: (!fs !exec)
def xat_check_p17a_xao_xif2(linker_bin, comp, td):
    xd = xat_path_join(td, "p17a_xao_xif2")
    rd = "(def ok-err (th) !try (let ((r (xa-try th))) (if (and (vecp r) (eq (at r 0) 'ok)) (list 'ok (at r 1)) (list 'err (at r 1)))))\n(def dyn-id (x) x)\n"
    sys_mkdir(xd)
    return xat_first_err([
        xat_p17ovr_case(linker_bin, comp, xd, "n01-f64", [
            cons("u1.aln", "(type Real f64)\n"),
            cons("u2.aln", "(struct Pt (x Real) (y Real))\n(def make-real-pt () -> Pt (make-pt 1.5 2.5))\n"),
            cons(
                "u3.aln",
                (rd + "(def read-pt ((p Pt)) (match p ((Pt a b) (list a b))))\n(def main () !try (list (ok-err (lambda () (read-pt (make-real-pt)))) (ok-err (lambda () (read-pt (dyn-id (vec '__struct_pt \"F\" \"S\")))))))\n")
            )
        ], None, "((ok (1.5 2.5)) (err \"Runtime type error\\n\"))"),
        xat_p17ovr_case(linker_bin, comp, xd, "n01-i64", [
            cons("u1.aln", "(type Num i64)\n"),
            cons("u2.aln", "(struct Pair2 (x Num) (y Num))\n(def make-num-pair () -> Pair2 (make-pair2 1 2))\n"),
            cons(
                "u3.aln",
                (rd + "(def read-p ((p Pair2)) (match p ((Pair2 a b) (list a b))))\n(def main () !try (list (ok-err (lambda () (read-p (make-num-pair)))) (ok-err (lambda () (read-p (dyn-id (vec '__struct_pair2 \"F\" \"S\")))))))\n")
            )
        ], None, "((ok (1 2)) (err \"Runtime type error\\n\"))"),
        xat_p17ovr_case(linker_bin, comp, xd, "n01-one-field", [
            cons("u1.aln", "(type Score i64)\n"),
            cons("u2.aln", "(struct Wrap (x Score))\n(def make-w () -> Wrap (make-wrap 7))\n"),
            cons(
                "u3.aln",
                "(def read-w ((w Wrap)) (match w ((Wrap a) (+ a 1))))\n(def main () (read-w (make-w)))\n"
            )
        ], None, "8"),
        xat_p17ovr_case(linker_bin, comp, xd, "n01-one-field-struct", [
            cons("u1.aln", "(struct Pt (x f64) (y f64))\n"),
            cons("u2.aln", "(struct Hold (p Pt))\n(def mk-h () -> Hold (make-hold (make-pt 1.5 2.5)))\n"),
            cons("u3.aln", "(def rd ((h Hold)) (match h ((Hold p) (pt-y p))))\n(def main () (rd (mk-h)))\n")
        ], None, "2.5"),
        xat_p17ovr_case(linker_bin, comp, xd, "n02-self-struct", [
            cons("u1.aln", "(def get-i ((b (Box i64))) -> i64 (box-val b))\n"),
            cons("u2.aln", "(struct (Box a) (val a))\n(def main () -> i64 (get-i \"nope\"))\n")
        ], True, "argument to get-i expected struct:box, got str"),
        xat_p17ovr_case(linker_bin, comp, xd, "n02-self-alias", [
            cons("u1.aln", "(def get-s ((s Score)) -> Score (+ s 1))\n"),
            cons("u2.aln", "(type Score i64)\n(def main () -> i64 (get-s 41))\n")
        ], None, "42"),
        xat_p17ovr_case(linker_bin, comp, xd, "n02-generic-struct", [
            cons("u1.aln", "(struct (Box a) (val a))\n"),
            cons("u2.aln", "(def get-i ((b (Box i64))) -> i64 (box-val b))\n"),
            cons("u3.aln", "(def main () -> i64 (get-i \"nope\"))\n")
        ], True, "argument to get-i expected struct:box, got str"),
        xat_p17ovr_case(linker_bin, comp, xd, "n02-param-alias", [
            cons("u1.aln", "(type (MyFn a) (fn (a) a))\n"),
            cons("u2.aln", "(def call-f ((f (MyFn i64))) -> i64 (funcall f 1))\n"),
            cons("u3.aln", "(def main () -> i64 (call-f 42))\n")
        ], True, "argument to call-f expected fn, got i64"),
        xat_p17ovr_case(linker_bin, comp, xd, "n02-ret-alias", [
            cons("u1.aln", "(type (MyL a) (list a))\n"),
            cons("u2.aln", "(def mk () -> (MyL i64) (list 1))\n"),
            cons("u3.aln", "(def main () -> str (car (mk)))\n")
        ], True, "return expected str, got i64"),
        xat_p17ovr_case(linker_bin, comp, xd, "n02-zero-arity-alias", [
            cons("u1.aln", "(type Score i64)\n"),
            cons("u2.aln", "(def inc-score ((s Score)) -> Score (+ s 1))\n"),
            cons("u3.aln", "(def main () -> i64 (inc-score 41))\n")
        ], None, "42"),
        xat_p17ovr_case(linker_bin, comp, xd, "br04-fn-alias-f64", [
            cons("u1.aln", "(type Real f64)\n"),
            cons(
                "u2.aln",
                "(def real (x) x)\n(struct Pt (x Real) (y Real))\n(def mk-pt-dyn (a b) (make-pt a b))\n"
            ),
            cons(
                "u3.aln",
                (rd + "(def rd-pt ((p Pt)) (match p ((Pt a b) (list a b))))\n(def main () !try (list (ok-err (lambda () (rd-pt (make-pt 1.5 2.5)))) (ok-err (lambda () (rd-pt (dyn-id (vec '__struct_pt \"FORGED\" \"BAD\")))))))\n")
            )
        ], None, "((ok (1.5 2.5)) (err \"Runtime type error\\n\"))"),
        xat_p17ovr_case(linker_bin, comp, xd, "br04-fn-alias-one-field", [
            cons("u1.aln", "(type Score i64)\n"),
            cons("u2.aln", "(def score (x) x)\n(struct Wrap (x Score))\n(def mk-w () -> Wrap (make-wrap 42))\n"),
            cons("u3.aln", "(def main () -> i64 (match (mk-w) ((Wrap x) x)))\n")
        ], None, "42"),
        xat_p17ovr_case(linker_bin, comp, xd, "br01-gen-stub-any", [
            cons("u1.aln", "(def (id a) ((x a)) -> a x)\n"),
            cons(
                "u2.aln",
                "(def dyn-box () -> any 42)\n(def take-str ((s str)) -> i64 (string-length s))\n(def main () -> i64 (let ((v (id (dyn-box)))) (if (stringp v) (take-str v) 0)))\n"
            )
        ], None, "0"),
        xat_p17ovr_case(linker_bin, comp, xd, "br02-ret-refinement", [
            cons("u1.aln", "(def my-ok (x) (> x 0))\n(def f ((x i64)) -> (i64 (my-ok x)) (+ x 1))\n"),
            cons("u2.aln", "(def main () -> i64 (f 41))\n")
        ], None, "42"),
        xat_p17ovr_case(linker_bin, comp, xd, "ar04-reserved-private", [
            cons("u1.aln", "(def main () (pvec-len (pvec-push (pvec-empty) 1)))\n"),
            cons("u2.aln", "(def xa-pvec-len (pv) 1000)\n")
        ], True, "Reserved internal name: xa-pvec-len"),
        xat_p17ovr_case(linker_bin, comp, xd, "r3-reserved-data-parse", [
            cons("u1.aln", "(data Fake (xa-std-parse-lisp-try (x any)))\n"),
            cons("u2.aln", "(def main () !try (xa-std-parse-lisp-try \"(+ 1 2)\"))\n")
        ], True, "Reserved internal name: xa-std-parse-lisp-try"),
        xat_p17ovr_case(linker_bin, comp, xd, "r3-reserved-struct-pred", [
            cons("u1.aln", "(struct xa-pvec-ok (v i64))\n"),
            cons("u2.aln", "(def main () (xa-pvec-ok-p (pvec-empty)))\n")
        ], True, "Reserved internal name: xa-pvec-ok-p"),
        xat_p17ovr_case(linker_bin, comp, xd, "r3-reserved-struct-acc", [
            cons("u1.aln", "(struct xa-pvec (len i64) (ref i64))\n"),
            cons("u2.aln", "(def main () (xa-pvec-len (pvec-empty)))\n")
        ], True, "Reserved internal name: xa-pvec-len"),
        (
            lambda src:
                (
                    lambda trail:
                        (
                            lambda pt_unit:
                                (
                                    lambda pt_bad_arity:
                                        (
                                            lambda pt_bad_len1:
                                                (
                                                    lambda pt_bad_len3:
                                                        xat_checks(
                                                            _fail(
                                                                comp("--call", "xa-xao-iface-with", "--aln-file-arg", src, "--aln-file-arg", trail, "--raw"),
                                                                ("Malformed XAO extforms")(),
                                                                "Phase17A-xao-br06-trailing-extforms"
                                                            ),
                                                            _fail(
                                                                comp("--call", "xa-xao-expand-unit", "--aln-file-arg", pt_unit, "--aln-file-arg", pt_bad_arity, "--arg", "0", "--raw"),
                                                                ("Malformed XAO macro prelude type header")(),
                                                                "Phase17A-xao-r3-pre-types-nonnum-arity"
                                                            ),
                                                            _fail(
                                                                comp("--call", "xa-xao-expand-unit", "--aln-file-arg", pt_unit, "--aln-file-arg", pt_bad_len1, "--arg", "0", "--raw"),
                                                                ("Malformed XAO macro prelude type headers")(),
                                                                "Phase17A-xao-r3-pre-types-len1"
                                                            ),
                                                            _fail(
                                                                comp("--call", "xa-xao-expand-unit", "--aln-file-arg", pt_unit, "--aln-file-arg", pt_bad_len3, "--arg", "0", "--raw"),
                                                                ("Malformed XAO macro prelude type headers")(),
                                                                "Phase17A-xao-r3-pre-types-len3"
                                                            )
                                                        )
                                                )(xat_put_file(xd, "r3_pt_bad_len3.aln", "(xao-pre-types ((\"real\" 0)) extra)\n"))
                                        )(xat_put_file(xd, "r3_pt_bad_len1.aln", "(xao-pre-types)\n"))
                                )(xat_put_file(xd, "r3_pt_bad_arity.aln", "(xao-pre-types ((\"real\" \"not-a-num\")))\n"))
                        )(xat_put_file(xd, "r3_pt_unit.aln", "(def main () 42)\n"))
                )(xat_put_file(
                        xd,
                        "br06_items.aln",
                        "((xif-meta (__xa_type_meta \"real\" 0 nil f64)))\n(trailing-junk 1 2 3)\n"
                    ))
        )(xat_put_file(xd, "br06_src.aln", "(type Real f64)\n(struct Pt (x Real))\n"))
    ])

# Phase 17A XAO single-field checks for units the refinement pass rewrites (a sibling alias, a sibling refined alias,
# the unit's own refinement): a sibling-typed field stays one field and grouped `defstruct` lists are still unwrapped.
# !caps: (!fs !exec)
def xat_check_p17a_xao_ref_fields(linker_bin, comp, td):
    xd = xat_path_join(td, "p17a_xao_ref_fields")
    u2 = xat_put_file(td, "p17a_ref_iface_u2.aln", "(struct Wrap (x Score))\n")
    its = xat_put_file(td, "p17a_ref_iface_items.aln", "((xif-meta (__xa_type_meta \"score\" 0 nil i64)))\n")
    sys_mkdir(xd)
    return xat_first_err(
        [
            xat_checks(
                _ok(
                    comp("--call", "xa-xao-iface-with", "--aln-file-arg", u2, "--aln-file-arg", its, "--raw"),
                    ("(__xa_struct_meta \"wrap\" 1 (1) 0 (i64) nil)")("S make-wrap 1 (def make-wrap ((x i64)) -> wrap nil)"),
                    "Phase17A-xao-ref-iface-one-field"
                )
            ),
            xat_p17ovr_case(linker_bin, comp, xd, "ref-foreign-fields", [
                cons(
                    "u1.aln",
                    "(type Score i64)\n(struct Pt (x f64) (y f64))\n(data Sh (Circ (r i64)) (Sq (s i64)))\n(type Scs (vec i64))\n"
                ),
                cons(
                    "u2.aln",
                    ("(struct H1 (p Pt))\n(struct H2 (s Sh))\n(defstruct H3 (x Score))\n(struct (H4 a) (x Score))\n(struct H5 (xs Scs))\n" + "(def mk1 () -> H1 (make-h1 (make-pt 1.5 2.5)))\n(def mk2 () -> H2 (make-h2 (Circ 3)))\n(def mk3 () -> H3 (make-h3 4))\n" + "(def mk4 () -> (H4 i64) (make-h4 5))\n(def mk5 () -> H5 (make-h5 (vec 1 2)))\n")
                ),
                cons(
                    "u3.aln",
                    "(def main () (list (pt-y (h1-p (mk1))) (match (h2-s (mk2)) ((Circ r) r) ((Sq s) s)) (h3-x (mk3)) (h4-x (mk4)) (len (h5-xs (mk5)))))\n"
                )
            ], None, "(2.5 3 4 5 2)"),
            xat_p17ovr_case(linker_bin, comp, xd, "ref-foreign-refined", [
                cons("u1.aln", "(type Pos (i64 p (> p 0)))\n(type Ps (vec (i64 p (> p 0))))\n"),
                cons(
                    "u2.aln",
                    "(struct W (x Pos))\n(struct H (xs Ps))\n(def mk-w () -> W (make-w 5))\n(def mk-h () -> H (make-h (vec 1 2)))\n"
                ),
                cons("u3.aln", "(def main () (list (w-x (mk-w)) (len (h-xs (mk-h)))))\n")
            ], None, "(5 2)"),
            xat_p17ovr_case(linker_bin, comp, xd, "ref-local-foreign-struct", [
                cons("u1.aln", "(struct Pt (x f64) (y f64))\n"),
                cons(
                    "u2.aln",
                    "(struct Hold (p Pt))\n(def pos ((x (i64 q (> q 0)))) -> i64 x)\n(def mk-h () -> Hold (make-hold (make-pt 1.5 2.5)))\n"
                ),
                cons("u3.aln", "(def main () (pt-y (hold-p (mk-h))))\n")
            ], None, "2.5"),
            xat_p17ovr_case(linker_bin, comp, xd, "ref-grouped", [
                cons("u1.aln", "(type Score i64)\n"),
                cons(
                    "u2.aln",
                    "(defstruct R ((a Score) (b Score)))\n(defstruct P (x y))\n(def mk-r () -> R (make-r 1 2))\n(def mk-p () -> P (make-p 3 4))\n"
                ),
                cons("u3.aln", "(def main () (list (r-a (mk-r)) (r-b (mk-r)) (p-x (mk-p)) (p-y (mk-p))))\n")
            ], None, "(1 2 3 4)")
        ]
    )

# Check the installed macro definitions without embedding copies or relying on a later type error.
# !caps: (!fs !exec)
def xat_check_p17_macro_validation(cli_bin, comp, libd, td):
    dup_r = xat_put_file(
        td,
        "p17_let_result_dup.aln",
        "(import macros)\n(def main () (let-result (Ok oK) () 42))\n"
    )
    dup_o = xat_put_file(
        td,
        "p17_let_some_dup.aln",
        "(import macros)\n(def main () (let-some (Some sOmE) () 42))\n"
    )
    bad_type = xat_put_file(
        td,
        "p17_newtype_bad_bang.aln",
        "(import macros)\n(newtype Bad !nil)\n(def main () 42)\n"
    )
    num_type = xat_put_file(
        td,
        "p17_newtype_numeric_bang.aln",
        "(import macros)\n(newtype Bad !123)\n(def main () 42)\n"
    )
    good_type = xat_put_file(
        td,
        "p17_newtype_valid_bang.aln",
        "(import macros)\n(newtype Good !vec)\n(def main () 42)\n"
    )
    return xat_checks(
        _fail(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--file", dup_r, "--macroexpand"),
            ("let-result: constructor pair must be distinct")(),
            "Phase17 let-result duplicate constructors"
        ),
        _fail(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--file", dup_o, "--macroexpand"),
            ("let-some: constructor pair must be distinct")(),
            "Phase17 let-some duplicate constructors"
        ),
        _fail(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--file", bad_type, "--macroexpand"),
            ("newtype: invalid base type")(),
            "Phase17 newtype invalid !base type"
        ),
        _fail(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--file", num_type, "--macroexpand"),
            ("newtype: invalid base type")(),
            "Phase17 newtype numeric !base type"
        ),
        _ok(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--file", good_type, "--macroexpand"),
            "!vec"(),
            "Phase17 newtype valid !base type"
        )
    )

# The old result_io locals already avoided this capture at runtime. Check the generated bindings too so
# dropping the explicit gensyms fails even if the runtime output remains correct.
# !caps: (!fs !exec)
def xat_check_p17_result_io_hygiene(cli_bin, comp, libd, td):
    src = xat_put_file(
        td,
        "p17_result_io_hygiene.aln",
        ("(import result)\n(import result_io)\n" + "(def main ((rio-path str) (rio-data str) (rio-stdin str) (rio-argv (list str))) (!fs !exec !try)\n" + "  (let ((rio-res \"outer\"))\n" + "    (list (ok-p (try-write-file rio-data rio-path))\n" + "          (ok-val (try-read-file rio-data))\n" + "          (ok-val (try-mmap-file rio-data))\n" + "          (ok-val (try-sys-exec rio-argv rio-stdin))\n" + "          rio-res)))\n")
    )
    dst = xat_path_join(td, "p17_result_io_data")
    bin = xat_path_join(td, "p17_result_io_hygiene.elf")
    argv = [cli_bin, "--compiler", comp, "--lib-dir", libd, "--file", src]
    expanded = sys_exec(append(argv, ["--macroexpand"]), "")
    out = head(tail(expanded))
    if (not al_num_eq(head(expanded), 0)):
        return ("Phase17 result_io --macroexpand failed: " + nth(2, expanded))
    elif al_truthy(xat_check_all_tokens(
        out,
        [
            "_rio-path str)",
            "_rio-data str)",
            "_rio-argv (list str))",
            "_rio-stdin str)",
            "_rio-res (result/result"
        ]
    )):
        return "Phase17 result_io --macroexpand missing gensymed macro-local bindings"
    elif ((string_find(out, "((rio-path str) rio-data)", 0) >= 0) or
        (string_find(out, "((rio-data str) rio-path)", 0) >= 0) or
        (string_find(out, "((rio-res (result/result", 0) >= 0) or
        (string_find(out, "((rio-argv (list str)) rio-argv)", 0) >= 0) or
        (string_find(out, "((rio-stdin str) rio-stdin)", 0) >= 0)):
        return "Phase17 result_io --macroexpand emitted an ordinary macro-local binding"
    else:
        return al_or(
            xat_expect_ok_tokens(append(argv, ["--bin", bin]), None, "Phase17 build result_io hygiene fixture"),
            lambda: xat_expect_ok_exact(
                [bin, "--call", "main", "--args", format_sexp(["payload", dst, "stdin", ["/bin/cat"]])],
                "(t \"payload\" \"payload\" (0 \"stdin\" \"\") \"outer\")",
                "Phase17 result_io caller names and swapped args"
            )
        )

# Phase 17 standard-library checks: let-ok in a Wave-2 typed module (N-11), (import result_io) under restricted
# --caps (N-12), and lib/result.aln immune to user pvec-len / try-parse-lisp overrides (N-13).
# !caps: (!fs !exec)
def xat_check_p17_neon_lib(cfg, cli_bin, comp, td):
    dir = cfg.get("dir")
    libd = ("lib" if al_equal(dir, "src") else xat_path_join(dir, "../lib"))
    lok = xat_put_file(
        td,
        "p17_letok_typed.aln",
        ("(import result)\n(import macros)\n(def mk-l ((x i64)) -> (list i64) (list x))\n" + "(def main () (list (let-ok ((x (cons 'ok 42))) (cons 'ok (+ x 1))) (let-ok ((y (vec 'err \"e\"))) y)))\n")
    )
    rio = xat_put_file(
        td,
        "p17_result_io_caps.aln",
        ("(import result)\n(import result_io)\n" + "(def main () !try (list (err-p (try-result (lambda () (/ 1 0)))) (ok-val (try-result (lambda () 7)))))\n")
    )
    rhj = xat_put_file(
        td,
        "p17_result_hijack.aln",
        ("(import result)\n(def pvec-len (pv) 1000)\n(def try-parse-lisp (s) (vec 'ok 'hijacked))\n" + "(def main () !try (let ((pv (pvec-push (pvec-empty) 42))) " + "(list (none-p (pvec-get-opt pv 5)) (option-unwrap-or (pvec-get-opt pv 0) 0) " + "(ok-val (parse-lisp-result \"(+ 1 2)\")) (pvec-len pv))))\n")
    )
    rio_bad = xat_put_file(
        td,
        "p17_result_io_caps_bad.aln",
        ("(import result)\n(import result_io)\n" + "(def main () (!fs-ro !try) (err-p (try-read-file \"/nonexistent/alien-p17\")))\n")
    )
    rio_ty = xat_put_file(
        td,
        "p17_result_io_types.aln",
        "(import result)\n(import result_io)\n(def main () (!fs-ro !try) (try-read-file 12345))\n"
    )
    return xat_checks(
        _ok(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--file", lok, "--run", "main"),
            ("((ok . 43) #(err \"e\"))")(),
            "Phase17 N-11 let-ok in a typed module"
        ),
        _ok(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--caps", "try", "--file", rio, "--run", "main"),
            ("(t 7)")(),
            "Phase17 N-12 (import result_io) under --caps try"
        ),
        _ok(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--caps", "fs-ro,try", "--file", rio, "--run", "main"),
            ("(t 7)")(),
            "Phase17 N-12 (import result_io) under --caps fs-ro,try"
        ),
        _ok(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--caps", "fs-ro,try", "--file", rio_bad, "--run", "main"),
            "t"(),
            "Phase17 N-12 try-read-file under --caps fs-ro,try"
        ),
        _fail(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--caps", "try", "--file", rio_bad, "--run", "main"),
            ("Capability error")(),
            "Phase17 N-12 try-read-file still needs fs-ro at the call site"
        ),
        _ok(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--file", rhj, "--run", "main"),
            ("(t 42 ((+ 1 2)) 1000)")(),
            "Phase17 N-13 lib/result immune to user pvec-len/try-parse-lisp"
        ),
        _fail(
            cli_bin("--compiler", comp, "--lib-dir", libd, "--file", rio_ty, "--run", "main"),
            ("let binding expected str, got i64")(),
            "Phase17 N-12 result_io macros keep static argument types"
        ),
        xat_check_p17_macro_validation(cli_bin, comp, libd, td),
        xat_check_p17_result_io_hygiene(cli_bin, comp, libd, td)
    )

# Helper string list for the Phase 17E fixture: iota/sum/fib helpers, pmap/pmap-vec/pfold and par-let bodies.
# local
def xat_p16e_src_a():
    return [
        "(def- p16e-iota ((lo i64) (hi i64) (acc list)) -> list",
        "  (if (fx<= hi lo) acc (p16e-iota lo (fx- hi 1) (cons (fx- hi 1) acc))))",
        "(def- p16e-sum-list ((xs list) (acc i64)) -> i64",
        "  (if (null xs) acc (p16e-sum-list (cdr xs) (+ acc (car xs)))))",
        "(def- p16e-sum-vec ((v vec) (i i64) (n i64) (acc i64)) -> i64",
        "  (if (fx>= i n) acc (p16e-sum-vec v (fx+ i 1) n (+ acc (at v i)))))",
        "(def- p16e-rep-f64 ((n i64) (x f64) (acc list)) -> list",
        "  (if (fx<= n 0) acc (p16e-rep-f64 (fx- n 1) x (cons x acc))))",
        "(def- p16e-fib-seq ((n i64)) -> i64",
        "  (if (fx< n 2) n (fx+ (p16e-fib-seq (fx- n 1)) (p16e-fib-seq (fx- n 2)))))",
        "(def- p16e-fib-par ((n i64) (d i64)) -> i64",
        "  (if (or (fx<= d 0) (fx< n 2))",
        "    (p16e-fib-seq n)",
        "    (par-let ((a (p16e-fib-par (fx- n 1) (fx- d 1)))",
        "              (b (p16e-fib-par (fx- n 2) (fx- d 1))))",
        "      (fx+ a b))))",
        "(def- p16e-spawn-futures ((i i64) (n i64) (acc list)) -> list",
        "  (if (fx>= i n) acc",
        "    (p16e-spawn-futures (fx+ i 1) n (cons (future (+ i 0)) acc))))",
        "(def- p16e-sum-futures ((fs list) (acc i64)) -> i64",
        "  (if (null fs) acc (p16e-sum-futures (cdr fs) (+ acc (force (car fs))))))",
        "(def- p16e-fbip-axpy ((a f64) (x f64-vec) (y !f64-vec)) -> !f64-vec",
        "  (f64-vec-axpy a x y))",
        "(def- p16e-test-pmap () !actors",
        "  (let ((p100 (pmap (lambda (x) (+ x 1)) (p16e-iota 0 100 nil)))",
        "        (p140 (pmap (lambda (x) (* x 2)) (p16e-iota 0 140 nil))))",
        "    (list (fx= (len p100) 100) (fx= (p16e-sum-list p100 0) 5050)",
        "          (fx= (len p140) 140) (fx= (p16e-sum-list p140 0) 19460))))",
        "(def- p16e-test-pmap-vec ()",
        "  (let* ((pv8 (pmap-vec (lambda (x) (+ x 10)) (vec 1 2 3 4 5 6 7 8)))",
        "         (v200 (apply vec (p16e-iota 0 200 nil)))",
        "         (pv200 (pmap-vec (lambda (x) (+ x 1)) v200)))",
        "    (list (fx= (len pv8) 8) (fx= (p16e-sum-vec pv8 0 8 0) 116)",
        "          (fx= (len pv200) 200) (fx= (p16e-sum-vec pv200 0 200 0) 20100))))",
        "(def- p16e-test-pfold ()",
        "  (let ((pf-v (pfold (lambda (k) (* k 2)) (lambda (a b) (+ a b)) 0 (vec 1 2 3 4 5 6 7 8)))",
        "        (pf-i64 (pfold (lambda (k) (+ k 1)) (lambda (a b) (+ a b)) 0 (i64-vec-from-list '(1 2 3 4 5 6 7 8))))",
        "        (pf-f64 (f64->int (pfold (lambda (k) (f64* k (f64 2))) (lambda (a b) (f64+ a b)) (f64 0)",
        "                                 (f64-vec-from-list (list (f64 1) (f64 2) (f64 3) (f64 4) (f64 5) (f64 6) (f64 7) (f64 8))))))",
        "        (pf-f32 (f64->int (pfold (lambda (k) k) (lambda (a b) (f64+ a b)) (f64 0)",
        "                                 (f32-vec-from-list (list (f64 1) (f64 2) (f64 3) (f64 4) (f64 5) (f64 6) (f64 7) (f64 8))))))",
        "        (pf-i32 (pfold (lambda (k) (+ k 10)) (lambda (a b) (+ a b)) 0 (i32-vec-from-list '(1 2 3 4 5 6 7 8))))",
        "        (pf-u8 (pfold (lambda (k) k) (lambda (a b) (+ a b)) 0 (u8-vec-from-list '(1 2 3 4 5 6 7 8))))",
        "        (pf-lst (pfold (lambda (k) (* k k)) (lambda (a b) (+ a b)) 0 '(1 2 3 4 5 6 7 8))))",
        "    (list pf-v pf-i64 pf-f64 pf-f32 pf-i32 pf-u8 pf-lst)))",
        "(def- p16e-test-par-let ()",
        "  (let ((pl0 (par-let () 77))",
        "        (pl1 (par-let ((a 41)) (+ a 1)))",
        "        (pl2 (par-let ((a 10) (b 32)) (+ a b)))",
        "        (pl14 (par-let ((a0 1) (a1 2) (a2 3) (a3 4) (a4 5) (a5 6) (a6 7)",
        "                        (a7 8) (a8 9) (a9 10) (a10 11) (a11 12) (a12 13) (a13 14))",
        "                (+ (+ (+ a0 a1) (+ a2 a3))",
        "                   (+ (+ (+ a4 a5) (+ a6 a7))",
        "                      (+ (+ (+ a8 a9) (+ a10 a11)) (+ a12 a13))))))",
        "        (fib20 (p16e-fib-par 20 2))",
        "        (gc4k (par-let ((xs (p16e-iota 0 4000 nil))",
        "                        (ys (p16e-iota 4000 8000 nil)))",
        "                (and (fx= (len xs) 4000)",
        "                     (and (fx= (len ys) 4000)",
        "                          (and (fx= (car xs) 0) (fx= (car ys) 4000))))))",
        "        (uniq-pl (par-let (((v !vec) (vec 10 20 30))",
        "                           ((m !map) (put (map) 'k 99)))",
        "                   (let ((v2 (vec-set v 1 55))",
        "                         (m2 (put m 'k2 101)))",
        "                     (+ (at v2 1) (+ (get m2 'k) (get m2 'k2))))))",
        "        (shad-pl (let ((vec (lambda (x y) (+ x y)))",
        "                       (vec-ref (lambda (a b) (* a b))))",
        "                   (par-let ((a 3) (b 4))",
        "                     (list (funcall vec a b) (funcall vec-ref a b))))))",
        "    (list pl0 pl1 pl2 pl14 fib20 gc4k uniq-pl shad-pl)))"
    ]

# Driver string list for the Phase 17E fixture: futures/arena/traps/AVX2 helpers and the p16e-run entrypoint.
# local
def xat_p16e_src_b():
    return [
        "(def- p16e-test-futures ()",
        "  (let* ((lazy-ok (let ((f (future (/ 1 0)))) 42))",
        "         (fs (future (+ 20 22)))",
        "         (fl (future (list 1 2 3)))",
        "         (ring280 (p16e-sum-futures (p16e-spawn-futures 0 280 nil) 0))",
        "         (fnest1 (future (pmap-vec (lambda (x) (+ x 1)) (vec 1 2 3 4 5 6))))",
        "         (fnest2 (future (pfold (lambda (x) (* x 2)) (lambda (a b) (+ a b)) 0 '(1 2 3 4 5 6)))))",
        "    (list lazy-ok (futurep fs) (futurep 42) (force fs) (force fs)",
        "          (force fl) (force fl) ring280",
        "          (p16e-sum-vec (force fnest1) 0 6 0) (force fnest2))))",
        "(def- p16e-test-arena-pmap () !actors",
        "  (let ((res (with-arena",
        "               (pmap (lambda (x)",
        "                       (with-arena",
        "                         (let ((xs (list x (+ x 1) (+ x 2))))",
        "                           (+ (car xs) (cadr (cdr xs))))))",
        "                     (p16e-iota 0 20 nil)))))",
        "    (list (len res) (p16e-sum-list res 0))))",
        "(def- p16e-err-has (r tok)",
        "  (and (vecp r) (and (eq (at r 0) 'err) (and (stringp (at r 1)) (fx>= (string-find (at r 1) tok 0) 0)))))",
        "(def- p16e-test-traps () (!actors !try)",
        "  (let ((t0 (xa-try (lambda () (par-let ((a (/ 1 0)) (b (error \"later-err\"))) (+ a b)))))",
        "        (t1 (xa-try (lambda () (par-let ((a 1) (b (error \"br1-boom\")) (c (error \"br2-boom\"))) (+ a (+ b c))))))",
        "        (tp (xa-try (lambda () (pmap (lambda (i)",
        "                                       (if (fx= i 3) (error \"pmap-i3\")",
        "                                         (if (fx= i 9) (error \"pmap-i9\") i)))",
        "                                     (p16e-iota 0 16 nil)))))",
        "        (ok-pl (par-let ((x 10) (y 20)) (+ x y)))",
        "        (ok-pm (pmap (lambda (x) (+ x 1)) '(1 2 3 4 5 6))))",
        "    (list (p16e-err-has t0 \"Division by zero\")",
        "          (p16e-err-has t1 \"br1-boom\")",
        "          (p16e-err-has tp \"pmap-i3\")",
        "          ok-pl ok-pm)))",
        "(def- p16e-test-avx2-par ()",
        "  (let* ((fx (f64-vec-from-list (p16e-rep-f64 20000 (f64 2) nil)))",
        "         (fy (f64-vec-scale fx (f64 3)))",
        "         (fadd (f64-vec-add fx fy))",
        "         (fmul (f64-vec-mul fx fy))",
        "         (faxpy (f64-vec-axpy (f64 4) fx fy))",
        "         (fdot (f64-vec-dot fx fy))",
        "         (fsum (f64-vec-sum faxpy))",
        "         (fbip (let (((y !f64-vec) (f64-vec-scale fx (f64 3))))",
        "                 (f64->int (f64-vec-sum (p16e-fbip-axpy (f64 2) fx y)))))",
        "         (i64s (i64-vec-sum (i64-vec-make 20000 3)))",
        "         (i64big (= (i64-vec-sum (i64-vec-make 20000 1000000000000000)) 20000000000000000000))",
        "         (f32a (f32-vec-make 40000 (f64 2)))",
        "         (f32b (f32-vec-scale f32a (f64 3)))",
        "         (f32c (f32-vec-add f32a f32b))",
        "         (f32s (f64->int (f32-vec-sum f32c)))",
        "         (f32d (f64->int (f32-vec-dot f32a f32b)))",
        "         (i32a (i32-vec-make 40000 3))",
        "         (i32b (i32-vec-make 40000 4))",
        "         (i32c (i32-vec-add i32a i32b))",
        "         (i32s (i32-vec-sum i32c))",
        "         (i32d (i32-vec-dot i32a i32b))",
        "         (i32d-2l (= (i32-vec-dot (i32-vec-make 9 1073741824) (i32-vec-make 9 1073741824)) 10376293541461622784))",
        "         (i32d-pneg (= (i32-vec-dot (i32-vec-make 40000 2147483647) (i32-vec-make 40000 -2147483648)) -184467440651196170240000))",
        "         (f32odd (f32-vec-make 32769 (f64 2)))",
        "         (f32odd-ok (and (= (f64->int (f32-vec-sum f32odd)) 65538)",
        "                         (= (f64->int (f32-vec-dot f32odd f32odd)) 131076)))",
        "         (f32big (f32-vec-sum (f32-vec-make 40000 (f64 \"1e35\"))))",
        "         (f32big-ok (and (f64> f32big (f64 \"3.9e39\")) (f64< f32big (f64 \"4.1e39\"))))",
        "         (u8s (u8-vec-sum (u8-vec-make 140000 3))))",
        "    (list (f64->int (f64-vec-sum fy))",
        "          (f64->int (f64-vec-sum fadd))",
        "          (f64->int (f64-vec-sum fmul))",
        "          (f64->int fsum)",
        "          (f64->int fdot)",
        "          fbip i64s i64big f32s f32d i32s i32d i32d-2l i32d-pneg f32odd-ok f32big-ok u8s)))",
        "(def p16e-run () (!actors !try)",
        "  (list (p16e-test-pmap)",
        "        (p16e-test-pmap-vec)",
        "        (p16e-test-pfold)",
        "        (p16e-test-par-let)",
        "        (p16e-test-futures)",
        "        (p16e-test-arena-pmap)",
        "        (p16e-test-traps)",
        "        (p16e-test-avx2-par)))"
    ]

# Return the Phase 17E pure-concurrency fixture (`pmap`, `pmap-vec`, `pfold`, `par-let`, lazy `future`/`force`, nested arena, traps, parallel AVX2).
def xat_p16e_src():
    return string_join(append(xat_p16e_src_a(), xat_p16e_src_b()), "\n")

# Return the Phase 17E sandbox fixture verifying lazy `future`, `with-arena` futures, and FBIP/`pfold` fuel metering inside `xa-jit-sandbox`.
def xat_p16e_jit_src():
    return string_join(
        [
            "(def p16e-jit-sb () !jit",
            "  (let ((sb-lazy (xa-jit-sandbox '((def f () (let ((x (future (/ 1 0)))) 42)))",
            "                                 \"f\" nil \"none\" 1048576 100000))",
            "        (sb-arena (xa-jit-sandbox '((def f () (let ((fut (with-arena (future (list 1 2 3))))) (force fut))))",
            "                                  \"f\" nil \"none\" 1048576 100000))",
            "        (sb-fbip-fuel (xa-jit-sandbox",
            "                        '((def lp (n a x (y !f64-vec))",
            "                            (if (<= n 0) 0 (lp (- n 1) a x (f64-vec-axpy a x y))))",
            "                          (def mk (n acc) (if (<= n 0) acc (mk (- n 1) (cons (f64 1) acc))))",
            "                          (def f ()",
            "                            (let ((x (f64-vec-from-list (mk 1600 nil)))",
            "                                  ((y !f64-vec) (f64-vec-from-list (mk 1600 nil))))",
            "                              (lp 500 (f64 1) x y))))",
            "                        \"f\" nil \"none\" 4194304 20000))",
            "        (sb-pfold-fuel (xa-jit-sandbox",
            "                         '((def f ()",
            "                             (let ((v (u8-vec-make 50000 1)))",
            "                               (pfold not eq nil v))))",
            "                         \"f\" nil \"none\" 1048576 2000)))",
            "    (and (equal sb-lazy (vec 'ok 42))",
            "         (equal sb-arena (vec 'ok '(1 2 3)))",
            "         (eq (at sb-fbip-fuel 0) 'err)",
            "         (eq (at sb-pfold-fuel 0) 'err))))"
        ],
        "\n"
    )

# Generate a 180-function program with shared string/BigInt literals to exercise parallel multi-worker compiler codegen.
def xat_p16e_mk_180_defuns(i: int, n: int, acc: list[Any]) -> list[Any]:
    if (i >= n):
        return reverse(
            cons(
                "(def p16e-parcg-main () (list (+ (f0 1) (+ (f59 1) (+ (f119 1) (f178 1)))) (eq (s0) (s178)) (eq (b0) (b178))))",
                cons("(def b178 () 100000000000000000000)", cons("(def s178 () \"shared-parcg-lit\")", acc))
            )
        )
    else:
        acc1 = (
            cons("(def b0 () 100000000000000000000)", cons("(def s0 () \"shared-parcg-lit\")", acc))
            if al_num_eq(i, 0)
            else acc
        )
        return xat_p16e_mk_180_defuns(al_wrap((i + 1)), n, cons(("(def f" + str(i) + " ((x i64)) -> i64 (+ x " + str(i) + "))"), acc1))

# Return 17 static capability, internal-op, and uniqueness/borrow rejection cases for pure concurrency forms at a given `-O` level.
def xat_p16e_reject_cases_at(opt_flag, opt_lbl):
    return [
        [
            ("p16e_rej_pmapvec_io_" + opt_lbl),
            "(def h (x) !io (print x) x)\n(def f () (pmap-vec h (vec 1 2)))\n",
            [opt_flag],
            ["Capability error"],
            ("Phase16E-rej-pmap-vec-" + opt_lbl)
        ],
        [
            ("p16e_rej_pfold_w_" + opt_lbl),
            "(def h (x) !io (print x) x)\n(def f () (pfold h (lambda (a b) (+ a b)) 0 '(1 2 3 4)))\n",
            [opt_flag],
            ["Capability error"],
            ("Phase16E-rej-pfold-worker-" + opt_lbl)
        ],
        [
            ("p16e_rej_pfold_c_" + opt_lbl),
            "(def c (a b) !io (print a) (+ a b))\n(def f () (pfold (lambda (x) x) c 0 '(1 2 3 4)))\n",
            [opt_flag],
            ["Capability error"],
            ("Phase16E-rej-pfold-combine-" + opt_lbl)
        ],
        [
            ("p16e_rej_parlet1_" + opt_lbl),
            "(def f () !io (par-let ((a (progn (print 1) 2))) a))\n",
            [opt_flag],
            ["Capability error"],
            ("Phase16E-rej-par-let-n1-" + opt_lbl)
        ],
        [
            ("p16e_rej_parlet2_" + opt_lbl),
            "(def f () !io (par-let ((a (progn (print 1) 2)) (b 3)) (+ a b)))\n",
            [opt_flag],
            ["Capability error"],
            ("Phase16E-rej-par-let-n2-" + opt_lbl)
        ],
        [
            ("p16e_rej_future_" + opt_lbl),
            "(def f () !io (future (progn (print 1) 2)))\n",
            [opt_flag],
            ["Capability error"],
            ("Phase16E-rej-future-" + opt_lbl)
        ],
        [
            ("p16e_rej_esc_pmapvec_" + opt_lbl),
            "(def f () pmap-vec)\n",
            [opt_flag],
            ["Capability error"],
            ("Phase16E-rej-esc-pmap-vec-" + opt_lbl)
        ],
        [
            ("p16e_rej_esc_pfold_" + opt_lbl),
            "(def f () pfold)\n",
            [opt_flag],
            ["Capability error"],
            ("Phase16E-rej-esc-pfold-" + opt_lbl)
        ],
        [
            ("p16e_rej_int_pvec_" + opt_lbl),
            "(def f () (__xa_par_vec 1))\n",
            [opt_flag],
            ["Forbidden internal"],
            ("Phase16E-rej-int-pvec-" + opt_lbl)
        ],
        [
            ("p16e_rej_int_pref_" + opt_lbl),
            "(def f () (__xa_par_ref (vec 1) 0))\n",
            [opt_flag],
            ["Forbidden internal"],
            ("Phase16E-rej-int-pref-" + opt_lbl)
        ],
        [
            ("p16e_rej_int_prun_" + opt_lbl),
            "(def f () (__xa_par_run (vec)))\n",
            [opt_flag],
            ["Forbidden internal"],
            ("Phase16E-rej-int-prun-" + opt_lbl)
        ],
        [
            ("p16e_rej_int_fut_" + opt_lbl),
            "(def f () (__xa_future (lambda () 1)))\n",
            [opt_flag],
            ["Forbidden internal"],
            ("Phase16E-rej-int-fut-" + opt_lbl)
        ],
        [
            ("p16e_rej_parlet_nonu_" + opt_lbl),
            "(def f () (let ((s (vec 1 2))) (par-let (((v !vec) s)) (at v 0))))\n",
            [opt_flag],
            ["Uniqueness error"],
            ("Phase16E-rej-parlet-nonuniq-" + opt_lbl)
        ],
        [
            ("p16e_rej_parlet_capu_" + opt_lbl),
            "(def f ((v !vec)) (par-let ((a (funcall (lambda () (at v 0)))) (b 1)) (+ a b)))\n",
            [opt_flag],
            ["Uniqueness error: cannot capture unique variable in closure: v"],
            ("Phase16E-rej-parlet-capuniq-" + opt_lbl)
        ],
        [
            ("p16e_rej_parlet_mutu_" + opt_lbl),
            "(def f ((v !vec)) (par-let ((a (vec-set v 0 9)) (b 1)) (+ (at a 0) b)))\n",
            [opt_flag],
            ["Borrow error: par-let branch 1 cannot consume or update the outer unique variable v"],
            ("Phase16E-rej-parlet-mutuniq-" + opt_lbl)
        ],
        [
            ("p16e_rej_parlet_stou_" + opt_lbl),
            "(def f ((v !vec)) (par-let ((a (len (list v))) (b 1)) (+ a b)))\n",
            [opt_flag],
            ["cannot consume or update the outer unique variable"],
            ("Phase16E-rej-parlet-storeuniq-" + opt_lbl)
        ],
        [
            ("p16e_rej_parlet_dup_" + opt_lbl),
            "(def f () (par-let ((x 1) (x 2)) x))\n",
            [opt_flag],
            ["Duplicate binding"],
            ("Phase16E-rej-parlet-dup-" + opt_lbl)
        ]
    ]

# Return 4 `--acr` rejection cases at a given `-O` level: the ACR runtime accepts read-only `par-let` borrows but still
# rejects a branch returning (B1), updating or storing (B2) an outer `!T`, and a closure capturing it.
def xat_p16e_acr_reject_cases_at(opt_flag, opt_lbl):
    return [
        [
            ("p16e_acr_rej_ret_" + opt_lbl),
            "(def f ((v !vec)) (par-let ((a v) (b (len v))) (+ (len a) b)))\n",
            ["--acr", opt_flag],
            ["Borrow error: par-let branch 1 cannot return the borrowed variable v"],
            ("Phase16E-acr-rej-parlet-ret-" + opt_lbl)
        ],
        [
            ("p16e_acr_rej_mutu_" + opt_lbl),
            "(def f ((v !vec)) (par-let ((a (vec-set v 0 9)) (b 1)) (+ (at a 0) b)))\n",
            ["--acr", opt_flag],
            ["Borrow error: par-let branch 1 cannot consume or update the outer unique variable v"],
            ("Phase16E-acr-rej-parlet-mutuniq-" + opt_lbl)
        ],
        [
            ("p16e_acr_rej_stou_" + opt_lbl),
            "(def f ((v !vec)) (par-let ((a (len (list v))) (b 1)) (+ a b)))\n",
            ["--acr", opt_flag],
            ["cannot consume or update the outer unique variable"],
            ("Phase16E-acr-rej-parlet-storeuniq-" + opt_lbl)
        ],
        [
            ("p16e_acr_rej_capu_" + opt_lbl),
            "(def f ((v !vec)) (par-let ((a (funcall (lambda () (at v 0)))) (b 1)) (+ a b)))\n",
            ["--acr", opt_flag],
            ["Uniqueness error: cannot capture unique variable in closure: v"],
            ("Phase16E-acr-rej-parlet-capuniq-" + opt_lbl)
        ]
    ]

# Phase 17E: verify pure-concurrency parity, sandbox futures/fuel, module `par-let` hygiene, 180-defun parallel codegen, and 42 rejects.
# !caps: (!io !fs !exec)
def xat_check_p16e(cli_bin, comp, td):
    exp_conc = ("((t t t t) (t t t t) (72 44 72 36 116 36 204) " + "(77 42 42 105 6765 t 255 (7 12)) " + "(42 t nil 42 42 (1 2 3) (1 2 3) 39060 27 42) " + "(20 420) (t t t 30 (2 3 4 5 6 7)) " + "(120000 160000 240000 280000 240000 200000 60000 t 320000 480000 280000 480000 t t t t 420000))")
    sb_lp = xat_put_file(td, "p16e_sb.aln", xat_p16e_jit_src())
    return xat_bind_err(
        ep(_gc),
        xat_p14_check_parity(
            comp,
            td,
            "p16e_conc",
            xat_p16e_src(),
            "p16e-run",
            exp_conc,
            True,
            "Phase16E-conc"
        ),
        al_or(
            xat_first_err(
                [
                    xat_cmd_call_ok(
                        comp,
                        "--jit-aln",
                        sb_lp,
                        "p16e-jit-sb",
                        "t",
                        "Phase16E xa-jit-sandbox future/with-arena"
                    ),
                    xat_expect_ok_exact(
                        [comp, "--gc-size", "65536", "--jit-aln", sb_lp, "--call", "p16e-jit-sb"],
                        "t",
                        "Phase16E xa-jit-sandbox future/with-arena GC64K"
                    )
                ]
            ),
            lambda: (
                lambda hyg_src, cg_src:
                    xat_bind_err(
                        eh(_gh),
                        xat_p14_check_parity(
                            comp,
                            td,
                            "p16e_hyg",
                            hyg_src,
                            "p16e-hyg-run",
                            "3",
                            True,
                            "Phase16E-comp2-hygiene"
                        ),
                        (
                            lambda cg_lp:
                                (
                                    lambda cg_b1:
                                        (
                                            lambda cg_b2:
                                                al_or(
                                                    xat_first_err(
                                                        [
                                                            xat_compile_elf(comp, "xa-compile-air-m4b-elf-packed", cg_lp, cg_b1, "Phase16E-par-cg-180 -O1"),
                                                            xat_compile_elf(comp, "xa-compile-air-m4b-elf-o2", cg_lp, cg_b2, "Phase16E-par-cg-180 -O2"),
                                                            xat_check_ldd_static(cg_b1, "Phase16E-par-cg-180 -O1 ELF64"),
                                                            xat_check_ldd_static(cg_b2, "Phase16E-par-cg-180 -O2 ELF64"),
                                                            xat_call_ok(cg_b1, "p16e-parcg-main", "(360 t t)", "Phase16E-par-cg-180 -O1 run"),
                                                            xat_call_ok(cg_b2, "p16e-parcg-main", "(360 t t)", "Phase16E-par-cg-180 -O2 run"),
                                                            xat_cmd_call_ok(
                                                                cg_b1,
                                                                "--gc-size",
                                                                "65536",
                                                                "p16e-parcg-main",
                                                                "(360 t t)",
                                                                "Phase16E-par-cg-180 -O1 GC64K"
                                                            ),
                                                            xat_cmd_call_ok(
                                                                cg_b2,
                                                                "--gc-size",
                                                                "65536",
                                                                "p16e-parcg-main",
                                                                "(360 t t)",
                                                                "Phase16E-par-cg-180 -O2 GC64K"
                                                            )
                                                        ]
                                                    ),
                                                    lambda: xat_check_cli_rejects_loop(
                                                        cli_bin,
                                                        comp,
                                                        td,
                                                        append(
                                                            xat_p16e_reject_cases_at("-O1", "o1"),
                                                            append(
                                                                xat_p16e_reject_cases_at("-O2", "o2"),
                                                                append(xat_p16e_acr_reject_cases_at("-O1", "o1"), xat_p16e_acr_reject_cases_at("-O2", "o2"))
                                                            )
                                                        )
                                                    )
                                                )
                                        )(xat_path_join(td, "p16e_180_o2_elf"))
                                )(xat_path_join(td, "p16e_180_o1_elf"))
                        )(xat_put_file(td, "p16e_180.aln", cg_src))
                    )
            )(("(module M\n" + "  (export main)\n" + "  (def vec (a b) !io (print \"x\") a)\n" + "  (def vec-ref (a b) !io (print \"y\") b)\n" + "  (def main () (par-let ((x 1) (y 2)) (+ x y))))\n" + "(import M :only (main))\n" + "(def p16e-hyg-run () (main))\n"), (string_join(xat_p16e_mk_180_defuns(0, 179, None), "\n") + "\n"))
        )
    )

# Phase 17: run explicit uniqueness (17A), `with-arena` (17B), pure-by-default/`!caps`/`!dyn` (17C), `recv-match` (17D), and pure concurrency (17E).
# !caps: (!io !fs !exec)
def xat_run_phase17(cfg, td):
    t0 = sys_time_ns()
    comp = cfg.get("compiler")
    cli_bin = cfg.get("cli")
    linker_bin = cfg.get("linker")
    return al_or(
        xat_first_err(
            [
                xat_check_p16a(cli_bin, comp, td),
                xat_check_p16a_xao(linker_bin, comp, td),
                xat_check_p17a_xao_ovr(linker_bin, comp, td),
                xat_check_p17a_xao_xif2(linker_bin, comp, td),
                xat_check_p17a_xao_ref_fields(linker_bin, comp, td),
                xat_check_p17_neon_lib(cfg, cli_bin, comp, td),
                xat_check_p16b(comp, td),
                xat_check_o4r9_xao(cli_bin, comp, linker_bin, td),
                xat_check_p16c(cli_bin, comp, linker_bin, td),
                xat_check_p16d(cli_bin, comp, td),
                xat_check_p16e(cli_bin, comp, td),
                xat_t21c_ret_guards(cfg)
            ]
        ),
        lambda: xat_pass(
            t0,
            "Phase 17",
            ("!unique(7 types+FBIP+10 rejects+macro-gen FBIP/reject+xao+xao-stdlib-override/transitive-alias)+xao-iface-phase2(N-01/N-02, refined-unit sibling-typed fields)+lib(let-ok typed/result_io caps/result hijack)+with-arena(200-iter reset/GC64K-evac/depth64-65/wsym-intern/unwind/catch1709-1710/sandbox(mem/or10/ast))+" + "pure-by-default/!caps/!dyn/xao2(pos+dyn+18 rejects)+recv-match(:when/after0-25/FIFO/ADT/--caps actors)+" + "pure-conc(pmap-zc/pmap-vec/pfold/par-let/fut/avx2-par/par-cg)+xao-shape-preservation(module/macro/alias params+binders+fields, dotted ret; cli --xao-cache) OK")
        )
    )

# Return the Phase 18A generics fixture testing parameterized `(Option a)`, `(Result ok err)`, `(Box a)`, and nested generic `match`.
def xat_p17a_src():
    return string_join(
        [
            "(data (Option a) (None) (Some (val a)))",
            "(data (Result ok err) (Ok (val ok)) (Err (msg err)))",
            "(struct (Box a) (val a))",
            "(def- p17-unwrap-opt-res ((x (Option (Result i64 str)))) -> i64",
            "  (match x",
            "    (None 0)",
            "    ((Some r) (match r ((Ok n) n) ((Err _e) -1)))))",
            "(def- p17-box-dbl ((b (Box f64))) -> (Box f64)",
            "  (box-with-val b (f64* (box-val b) (f64 2))))",
            "(def p17a-run ()",
            "  (let* ((o0 (None))",
            "         (o1 (Some (Ok 42)))",
            "         (o2 (Some (Err \"oops\")))",
            "         (b0 (make-box (f64 \"3.5\")))",
            "         (b1 (p17-box-dbl b0))",
            "         (b2 (make-box \"hi\")))",
            "    (list (p17-unwrap-opt-res o0)",
            "          (p17-unwrap-opt-res o1)",
            "          (p17-unwrap-opt-res o2)",
            "          (f64->int (box-val b0))",
            "          (f64->int (box-val b1))",
            "          (box-val b2))))"
        ],
        "\n"
    )

