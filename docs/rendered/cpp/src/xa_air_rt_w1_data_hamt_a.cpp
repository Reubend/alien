// [Alien pure view (cpp) | 29 fns, 0 structs | 0 effectful]

#include <any>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <variant>
#include <vector>

// Alien C++20 lightweight runtime declarations
struct AlSym {
  std::string name;
  bool operator==(const AlSym&) const = default;
};
template <> struct std::hash<AlSym> {
  std::size_t operator()(const AlSym& s) const noexcept { return std::hash<std::string>{}(s.name); }
};

struct AlVal {
  enum class Kind : uint8_t { Nil, Bool, Int, F64, Str, Sym, Other } kind = Kind::Nil;
  int64_t iv = 0;
  double fv = 0.0;
  std::string sv{};
  std::any ov{};
  AlVal() = default;
  AlVal(std::nullptr_t) : kind(Kind::Nil) {}
  AlVal(bool b) : kind(b ? Kind::Bool : Kind::Nil), iv(b ? 1 : 0) {}
  template <typename T, std::enable_if_t<std::is_integral_v<std::decay_t<T>> && !std::is_same_v<std::decay_t<T>, bool>, int> = 0>
  AlVal(T x) : kind(Kind::Int), iv(static_cast<int64_t>(x)) {}
  template <typename T, std::enable_if_t<std::is_floating_point_v<std::decay_t<T>>, int> = 0>
  AlVal(T x) : kind(Kind::F64), fv(static_cast<double>(x)) {}
  AlVal(std::string s) : kind(Kind::Str), sv(std::move(s)) {}
  AlVal(const char* s) : kind(s ? Kind::Str : Kind::Nil), sv(s ? s : "") {}
  AlVal(const AlVal&) = default;
  AlVal(AlVal&&) = default;
  AlVal& operator=(const AlVal&) = default;
  AlVal& operator=(AlVal&&) = default;
  template <typename T, std::enable_if_t<
    !std::is_same_v<std::decay_t<T>, AlVal> &&
    !std::is_same_v<std::decay_t<T>, std::nullptr_t> &&
    !std::is_same_v<std::decay_t<T>, bool> &&
    !std::is_integral_v<std::decay_t<T>> &&
    !std::is_floating_point_v<std::decay_t<T>> &&
    !std::is_same_v<std::decay_t<T>, std::string> &&
    !std::is_same_v<std::decay_t<T>, const char*> &&
    !std::is_same_v<std::decay_t<T>, char*>, int> = 0>
  AlVal(T&& x) : kind(Kind::Other) {
    if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) {
      kind = Kind::Sym; sv = x.name;
    } else if constexpr (requires { x.has_value(); *x; }) {
      if (x.has_value()) *this = AlVal(*x);
      else kind = Kind::Nil;
    } else if constexpr (std::is_copy_constructible_v<std::decay_t<T>>) { ov = std::forward<T>(x); }
    else { (void)x; }
  }
  bool is_null() const { return kind == Kind::Nil; }
  bool is_int() const { return kind == Kind::Int; }
  bool is_f64() const { return kind == Kind::F64; }
  bool is_str() const { return kind == Kind::Str; }
  bool is_sym() const { return kind == Kind::Sym; }
  explicit operator bool() const { return !is_null(); }
  operator int64_t() const { return kind == Kind::Int ? iv : (kind == Kind::F64 ? static_cast<int64_t>(fv) : 0); }
  explicit operator double() const { return kind == Kind::F64 ? fv : (kind == Kind::Int ? static_cast<double>(iv) : 0.0); }
  operator std::string() const { return sv; }
  operator AlSym() const { return AlSym{sv}; }
  template <typename T> operator std::vector<T>() const { if (const auto* p = std::any_cast<std::vector<T>>(&ov)) return *p; return {}; }
  template <typename K, typename V> operator std::unordered_map<K, V>() const { if (const auto* p = std::any_cast<std::unordered_map<K, V>>(&ov)) return *p; return {}; }
  template <typename A, typename B> operator std::pair<A, B>() const { if (const auto* p = std::any_cast<std::pair<A, B>>(&ov)) return *p; return {}; }
  template <typename... Ts> operator std::tuple<Ts...>() const { if (const auto* p = std::any_cast<std::tuple<Ts...>>(&ov)) return *p; return {}; }
  template <typename T> const T* try_as() const { return std::any_cast<T>(&ov); }
  template <typename... Args> AlVal operator()(Args&&...) const { return {}; }
  AlVal operator-() const {
    if (kind == Kind::Int) return AlVal(static_cast<int64_t>(0ULL - static_cast<uint64_t>(iv)));
    if (kind == Kind::F64) return AlVal(-fv);
    return {};
  }
  AlVal operator~() const { return kind == Kind::Int ? AlVal(~iv) : AlVal{}; }
  bool operator!() const { return is_null(); }
  template <typename T> static constexpr bool is_mix_v = std::is_arithmetic_v<std::decay_t<T>> || std::is_same_v<std::decay_t<T>, std::nullptr_t> || std::is_same_v<std::decay_t<T>, std::string> || std::is_same_v<std::decay_t<T>, const char*>;
  template <typename A, typename B> static constexpr bool is_mixed_pair_v = (std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>) || (is_mix_v<A> && std::is_same_v<std::decay_t<B>, AlVal>);
  friend AlVal operator+(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) + static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv + b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator-(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) - static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv - b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator*(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) * static_cast<uint64_t>(b.iv)));
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv * b.fv);
    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error("Alien arithmetic: cannot mix int and f64 (Alien raises a type error)");
    return {};
  }
  friend AlVal operator/(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv / b.fv);
    return {};
  }
  friend AlVal operator%(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator<<(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator>>(const AlVal&, const AlVal&) { return {}; }
  friend AlVal operator&(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv & b.iv) : AlVal{}; }
  friend AlVal operator|(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv | b.iv) : AlVal{}; }
  friend AlVal operator^(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv ^ b.iv) : AlVal{}; }
  friend bool operator==(const AlVal& a, const AlVal& b) {
    if (a.kind != b.kind) return false;
    switch (a.kind) {
      case Kind::Nil: return true;
      case Kind::Bool:
      case Kind::Int: return a.iv == b.iv;
      case Kind::F64: return a.fv == b.fv;
      case Kind::Str:
      case Kind::Sym: return a.sv == b.sv;
      default: return false;
    }
  }
  friend bool operator<(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv < b.iv;
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv < b.fv;
    return false;
  }
  friend bool operator<=(const AlVal& a, const AlVal& b) {
    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv <= b.iv;
    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv <= b.fv;
    return false;
  }
  friend bool operator>(const AlVal& a, const AlVal& b) { return b < a; }
  friend bool operator>=(const AlVal& a, const AlVal& b) { return b <= a; }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator+(const A& a, const B& b) { return AlVal(a) + AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator-(const A& a, const B& b) { return AlVal(a) - AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator*(const A& a, const B& b) { return AlVal(a) * AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator/(const A& a, const B& b) { return AlVal(a) / AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator%(const A& a, const B& b) { return AlVal(a) % AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator&(const A& a, const B& b) { return AlVal(a) & AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator|(const A& a, const B& b) { return AlVal(a) | AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator^(const A& a, const B& b) { return AlVal(a) ^ AlVal(b); }
  template <typename A, typename B, std::enable_if_t<std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>, int> = 0> friend bool operator==(const A& a, const B& b) { return a == AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<(const A& a, const B& b) { return AlVal(a) < AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<=(const A& a, const B& b) { return AlVal(a) <= AlVal(b); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>(const A& a, const B& b) { return AlVal(b) < AlVal(a); }
  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>=(const A& a, const B& b) { return AlVal(b) <= AlVal(a); }
};
template <> struct std::hash<AlVal> {
  std::size_t operator()(const AlVal& v) const noexcept {
    return std::hash<int64_t>{}(v.iv) ^ std::hash<std::string>{}(v.sv);
  }
};

struct AlPair {
  AlVal head;
  AlVal tail;
  template <typename A, typename B>
  operator std::pair<A, B>() const { return {static_cast<A>(head), static_cast<B>(tail)}; }
};

inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }
template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }
template <typename T> using al_list_decay_t = std::conditional_t<std::is_same_v<std::decay_t<T>, const char*>, std::string, std::decay_t<T>>;
template <typename... Args> struct al_list_elem { using type = void; };
template <typename T, typename... Rest> struct al_list_elem<T, Rest...> { using type = std::conditional_t<(std::is_same_v<al_list_decay_t<T>, al_list_decay_t<Rest>> && ...), al_list_decay_t<T>, void>; };
template <typename... Args> inline auto al_list(Args&&... xs) {  // same-typed elements build a real vector
  using E = typename al_list_elem<Args...>::type;
  if constexpr (std::is_void_v<E>) { ((void)xs, ...); return AlVal{}; }
  else return std::vector<E>{E(std::forward<Args>(xs))...};
}
template <typename H, typename T> inline auto al_cons(H&& h, const T& t) {
  using DT = std::decay_t<T>;
  if constexpr (requires { t.begin(); t.end(); t.size(); typename DT::value_type; requires !std::is_same_v<DT, std::string>; }) {
    using E = typename DT::value_type;
    if constexpr (std::is_constructible_v<E, H>) {
      DT r; r.reserve(t.size() + 1); r.push_back(E(std::forward<H>(h))); r.insert(r.end(), t.begin(), t.end()); return r;
    } else if constexpr (requires { h.has_value(); *h; requires std::is_constructible_v<E, decltype(*h)>; }) {
      DT r; r.reserve(t.size() + 1); r.push_back(h.has_value() ? E(*h) : E{}); r.insert(r.end(), t.begin(), t.end()); return r;
    } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }
  } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }
}
template <typename C> inline auto al_tail(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.first; xs.second; }) return xs.second;
  else if constexpr (requires { xs.tail; }) return xs.tail;
  else if constexpr (requires { xs.begin(); xs.end(); xs.empty(); } && !std::is_same_v<D, std::string>) {
    if (xs.empty()) return D{};
    auto it = xs.begin(); ++it;
    return D(it, xs.end());
  } else { (void)xs; return AlVal{}; }
}
template <typename T> inline int64_t al_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);
  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);
  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));
  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;
  else { (void)x; return 0; }
}
template <typename C, typename I> inline auto al_at(const C& c, const I& idx) {
  using D = std::decay_t<C>;
  const int64_t raw = al_int(idx);
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, std::string_view>) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t k = raw < 0 ? raw + n : raw;
    if (k < 0 || k >= n) throw std::out_of_range("al_at");
    return static_cast<int64_t>(static_cast<unsigned char>(c[static_cast<std::size_t>(k)]));
  } else if constexpr (requires { c.size(); c[std::size_t{0}]; typename D::value_type; }) {
    const int64_t n = static_cast<int64_t>(c.size());
    const int64_t k = raw < 0 ? raw + n : raw;
    if (k < 0 || k >= n) throw std::out_of_range("al_at");
    return c[static_cast<std::size_t>(k)];
  } else { (void)c; (void)raw; return AlVal{}; }
}
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}

[[nodiscard]] AlVal xa_air_rt_w1d_with_x64_arm(auto rform, auto x86_stmts);
[[nodiscard]] AlVal xa_air_rt_w1d_eq_bytes_raw_portable();

/// Typed Alien-S unsigned lexicographic byte comparator (`rt_w1d_cmp_bytes`, 4-i64 flattened slice ABI, noguard).
/// Compares 8 bytes per step (little-endian words: the lowest differing byte is the first difference), then
/// one overlapping word ending at `lim` (ranked by its first differing byte); shorter slices use the byte loop; `tie`
/// (the length order) is computed first so the lengths are dead in the loops. Every `at`/`load-u64`
/// is checked, and the bounds facts (`lim <= len`, loop conditions, `i >= 0`) let the expander drop all checks.
[[nodiscard]] AlVal xa_air_rt_w1d_cmp_bytes_routine() {
  return xa_air_rt_s_expand(
    sexp(
      al_sym("def"),
      al_sym("rt_w1d_cmp_bytes"),
      sexp(
        sexp(al_sym("a"), sexp(al_sym("slice"), al_sym("u8"))),
        sexp(al_sym("b"), sexp(al_sym("slice"), al_sym("u8")))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("la"), al_sym("i64"), sexp(al_sym("len"), al_sym("a"))),
          sexp(al_sym("lb"), al_sym("i64"), sexp(al_sym("len"), al_sym("b"))),
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
              al_sym("la"),
              al_sym("lb")
            )
          ),
          sexp(
            al_sym("tie"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("la"), al_sym("lb")),
              int64_t{-1},
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("la"), al_sym("lb")),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("lim"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("lim"), int64_t{8}))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("last")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load-u64"), al_sym("a"), al_sym("i")),
                  sexp(al_sym("load-u64"), al_sym("b"), al_sym("i"))
                ),
                sexp(al_sym("break"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("i"), al_sym("last")),
              sexp(al_sym("set!"), al_sym("i"), al_sym("last"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("load-u64"), al_sym("a"), al_sym("i"))),
                sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("load-u64"), al_sym("b"), al_sym("i"))),
                sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("bit-xor"), al_sym("wa"), al_sym("wb")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("x"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("low7"), al_sym("i64"), int64_t{9187201950435737471LL}),
                    sexp(
                      al_sym("y"),
                      al_sym("i64"),
                      sexp(
                        al_sym("bit-and"),
                        sexp(
                          al_sym("bit-or"),
                          sexp(al_sym("+"), sexp(al_sym("bit-and"), al_sym("x"), al_sym("low7")), al_sym("low7")),
                          al_sym("x")
                        ),
                        sexp(al_sym("bit-xor"), al_sym("low7"), int64_t{-1})
                      )
                    ),
                    sexp(
                      al_sym("f"),
                      al_sym("i64"),
                      sexp(al_sym("bit-and"), al_sym("y"), sexp(al_sym("-"), int64_t{0}, al_sym("y")))
                    ),
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("shl"), al_sym("f"), int64_t{1}), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("return"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("u<"),
                        sexp(al_sym("bit-and"), al_sym("wa"), al_sym("m")),
                        sexp(al_sym("bit-and"), al_sym("wb"), al_sym("m"))
                      ),
                      int64_t{-1},
                      int64_t{1}
                    )
                  )
                )
              )
            ),
            sexp(al_sym("return"), al_sym("tie"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("lim"), int64_t{4}),
            sexp(
              al_sym("="),
              sexp(al_sym("load-u32"), al_sym("a"), int64_t{0}),
              sexp(al_sym("load-u32"), al_sym("b"), int64_t{0})
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), int64_t{4})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("lim")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ca"), al_sym("i64"), sexp(al_sym("at"), al_sym("a"), al_sym("i"))),
              sexp(al_sym("cb"), al_sym("i64"), sexp(al_sym("at"), al_sym("b"), al_sym("i")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ca"), al_sym("cb")),
              sexp(
                al_sym("return"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("ca"), al_sym("cb")),
                  int64_t{-1},
                  int64_t{1}
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("return"), al_sym("tie"))
      )
    )
  );
}

/// Typed Alien-S raw byte-slice equality leaf (`rt_w1d_eq_bytes_raw`, 4-i64 flattened slice ABI, noguard).
/// Equal lengths of 8+ bytes compare 8-byte words, finishing with one overlapping word ending at `n`;
/// shorter slices use the checked byte loop. `n = (len a) = (len b)` and the loop conditions prove every access.
/// On x86-64 it tail-calls the 16-byte SSE2 compare rt_w1x_eq_bytes (same result, same read range).
[[nodiscard]] AlVal xa_air_rt_w1d_eq_bytes_raw_routine() {
  return xa_air_rt_w1d_with_x64_arm(
    xa_air_rt_w1d_eq_bytes_raw_portable(),
    sexp(
      sexp(
        al_sym("tailcall"),
        "rt_w1x_eq_bytes",
        al_sym("xa-s-base-a"),
        al_sym("xa-s-len-a"),
        al_sym("xa-s-base-b"),
        al_sym("xa-s-len-b")
      )
    )
  );
}

/// Wraps a `(routine name params -> rets (attrs ...) stmts...)` form's statements as the portable arm of an
/// `(impl ...)` whose x86-64 arm is `x86-stmts`.
[[nodiscard]] AlVal xa_air_rt_w1d_with_x64_arm(auto rform, auto x86_stmts) {
  return al_append(al_list(
    al_nth(int64_t{0}, rform),
    al_nth(int64_t{1}, rform),
    al_nth(int64_t{2}, rform),
    al_nth(int64_t{3}, rform),
    al_nth(int64_t{4}, rform),
    al_nth(int64_t{5}, rform)
  ), al_list(
    al_list(
      al_sym("impl"),
      al_cons(al_sym("x86-64"), x86_stmts),
      al_cons(al_sym("portable"), al_tail(al_tail(al_tail(al_tail(al_tail(al_tail(rform)))))))
    )
  ));
}

/// The typed Alien-S portable body of `rt_w1d_eq_bytes_raw` (see xa-air-rt-w1d-eq-bytes-raw-routine).
[[nodiscard]] AlVal xa_air_rt_w1d_eq_bytes_raw_portable() {
  return xa_air_rt_s_expand(
    sexp(
      al_sym("def"),
      al_sym("rt_w1d_eq_bytes_raw"),
      sexp(
        sexp(al_sym("a"), sexp(al_sym("slice"), al_sym("u8"))),
        sexp(al_sym("b"), sexp(al_sym("slice"), al_sym("u8")))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("len"), al_sym("a"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), sexp(al_sym("len"), al_sym("b"))),
          sexp(al_sym("return"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), int64_t{8}),
          sexp(
            al_sym("let*"),
            sexp(sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), int64_t{8}))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("last")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load-u64"), al_sym("a"), al_sym("i")),
                  sexp(al_sym("load-u64"), al_sym("b"), al_sym("i"))
                ),
                sexp(al_sym("return"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
            ),
            sexp(
              al_sym("return"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("="),
                  sexp(al_sym("load-u64"), al_sym("a"), al_sym("last")),
                  sexp(al_sym("load-u64"), al_sym("b"), al_sym("last"))
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), int64_t{4}),
          sexp(
            al_sym("return"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("="),
                  sexp(al_sym("load-u32"), al_sym("a"), int64_t{0}),
                  sexp(al_sym("load-u32"), al_sym("b"), int64_t{0})
                ),
                sexp(
                  al_sym("="),
                  sexp(al_sym("load-u32"), al_sym("a"), sexp(al_sym("-"), al_sym("n"), int64_t{4})),
                  sexp(al_sym("load-u32"), al_sym("b"), sexp(al_sym("-"), al_sym("n"), int64_t{4}))
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("n"), int64_t{2}),
          sexp(
            al_sym("return"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("="),
                  sexp(al_sym("load-u16"), al_sym("a"), int64_t{0}),
                  sexp(al_sym("load-u16"), al_sym("b"), int64_t{0})
                ),
                sexp(
                  al_sym("="),
                  sexp(al_sym("load-u16"), al_sym("a"), sexp(al_sym("-"), al_sym("n"), int64_t{2})),
                  sexp(al_sym("load-u16"), al_sym("b"), sexp(al_sym("-"), al_sym("n"), int64_t{2}))
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("="), al_sym("n"), int64_t{1}),
          sexp(
            al_sym("return"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("="),
                sexp(al_sym("at"), al_sym("a"), int64_t{0}),
                sexp(al_sym("at"), al_sym("b"), int64_t{0})
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("return"), int64_t{1})
      )
    )
  );
}

/// Part 1 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hash_hnode` .. `rt_w1d_hash_cost` (7 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hash_hnode",
      sexp(sexp(al_sym("hn"), al_sym("val")), sexp(al_sym("d"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_sb_try_charge",
              sexp(al_sym("tc-load"), al_sym("base")),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                        ),
                        int64_t{0}
                      ),
                      int64_t{8}
                    ),
                    int64_t{16}
                  ),
                  int64_t{3}
                ),
                int64_t{1}
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
            )
          ),
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
          ),
          sexp(
            al_sym("nslots"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
              int64_t{3}
            )
          ),
          sexp(al_sym("acc"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_hash_take",
              sexp(al_sym("+"), al_sym("nslots"), int64_t{1})
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("nslots")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ep"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("ek"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("ep"), int64_t{8})
                  ),
                  sexp(
                    al_sym("ev"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("ep"), int64_t{16})
                  ),
                  sexp(
                    al_sym("hk"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1d_hash_d", al_sym("ek"), al_sym("d"))
                  ),
                  sexp(
                    al_sym("hv"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1d_hash_d", al_sym("ev"), al_sym("d"))
                  ),
                  sexp(
                    al_sym("p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("*"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("*"), al_sym("hk"), int64_t{1099511628211LL}),
                        al_sym("hv")
                      ),
                      int64_t{1099511628211LL}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("acc"), sexp(al_sym("+"), al_sym("acc"), al_sym("p")))
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("+"),
                  al_sym("acc"),
                  sexp(al_sym("call"), "rt_w1d_hash_hnode", al_sym("el"), al_sym("d"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hash_bytes_sb",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_sb_try_charge",
            sexp(al_sym("tc-load"), al_sym("base")),
            sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("slen"), int64_t{6}), int64_t{1})
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(al_sym("tailcall"), "rt_w1d_hash_bytes_raw", al_sym("base"), al_sym("slen"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hash_bytes_raw",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sn"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
              int64_t{-1800455987208640293LL}
            )
          ),
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("base")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("slen"), int64_t{16}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0}),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("bp"),
                        sexp(al_sym("-"), al_sym("slen"), int64_t{8})
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
                      ),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          al_sym("bp"),
                          sexp(al_sym("-"), al_sym("slen"), int64_t{4})
                        )
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("bp"), int64_t{0})
                      ),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("bp"),
                              sexp(al_sym("shr"), al_sym("slen"), int64_t{1})
                            )
                          ),
                          int64_t{8}
                        ),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("bp"),
                              sexp(al_sym("-"), al_sym("slen"), int64_t{1})
                            )
                          ),
                          int64_t{16}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed")))
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("sn")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("sn"))
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("h"), al_sym("i64"), al_sym("sn")),
            sexp(al_sym("p"), al_sym("ptr"), al_sym("bp")),
            sexp(al_sym("rem"), al_sym("i64"), al_sym("slen"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{16}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("a"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
                    al_sym("seed")
                  )
                ),
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8}),
                    al_sym("h")
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("h"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                  sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                )
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{16}))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("p"), al_sym("rem"))),
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{-16}),
                  al_sym("h")
                )
              ),
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{-8}),
                  al_sym("sn")
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hash_bytes",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("slen"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_w1d_hash_bytes_sb", al_sym("base"), al_sym("slen"))
      ),
      sexp(al_sym("tailcall"), "rt_w1d_hash_bytes_raw", al_sym("base"), al_sym("slen"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_mix_i64",
      sexp(sexp(al_sym("v"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("seed"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
              int64_t{0}
            )
          ),
          sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("v"), al_sym("seed"))),
          sexp(
            al_sym("y"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
              int64_t{-4658895280553007687LL}
            )
          ),
          sexp(
            al_sym("z"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
              int64_t{-7723592293110705685LL}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hash_seed",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hash_take",
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{63416}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("b"), al_sym("n")),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tc")),
              int64_t{63416},
              int64_t{-1}
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("tc")),
          int64_t{63416},
          sexp(al_sym("-"), al_sym("b"), al_sym("n"))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hash_cost",
      sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("d"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("if"), sexp(al_sym("<="), al_sym("d"), int64_t{0}), int64_t{0}, int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{6})),
                  int64_t{16}
                ),
                int64_t{6}
              ),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
            sexp(al_sym(">"), al_sym("d"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                )
              ),
              sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("n"), int64_t{32}),
                      al_sym("n"),
                      int64_t{32}
                    ),
                    int64_t{1}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{152})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8}),
                      int64_t{3}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("n"), int64_t{32}),
                      al_sym("n"),
                      int64_t{32}
                    ),
                    int64_t{1}
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Piece 1 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hash_d_piece_1() {
  return sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
      sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{3})),
          int64_t{16}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("slen"), int64_t{9}), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_w1d_hash_take",
                sexp(al_sym("shr"), al_sym("slen"), int64_t{9})
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hash_bytes",
          sexp(al_sym("+"), al_sym("os"), int64_t{16}),
          al_sym("slen")
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_mix_i64",
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{4})),
          int64_t{8}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
        sexp(al_sym("=="), al_sym("tg"), int64_t{7})
      ),
      sexp(al_sym("tailcall"), "rt_w1d_mix_i64", al_sym("w"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("bp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{6}))
          ),
          sexp(
            al_sym("sign"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{8})
          ),
          sexp(
            al_sym("nl"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{16})
          ),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), int64_t{-3750763034362895579LL}, al_sym("sign")),
              int64_t{1099511628211LL}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("nl"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w1d_hash_take", sexp(al_sym("shr"), al_sym("nl"), int64_t{7})),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("h"),
          sexp(
            al_sym("*"),
            sexp(al_sym("xor"), al_sym("h"), al_sym("nl")),
            int64_t{1099511628211LL}
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("nl")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("limb"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("bp"), al_sym("i"), int64_t{4}, int64_t{24})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("h"), al_sym("limb")),
                int64_t{1099511628211LL}
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), al_sym("h"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("d"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_hash_take", int64_t{1}), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("pp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1}))
            ),
            sexp(
              al_sym("a"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8})
            ),
            sexp(
              al_sym("b"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16})
            ),
            sexp(
              al_sym("h1"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1d_hash_d",
                al_sym("a"),
                sexp(al_sym("-"), al_sym("d"), int64_t{1})
              )
            ),
            sexp(
              al_sym("h2"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1d_hash_d",
                al_sym("b"),
                sexp(al_sym("-"), al_sym("d"), int64_t{1})
              )
            ),
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("h1"), int64_t{-7046029254386353131LL}),
                int64_t{1099511628211LL}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("h2"), al_sym("m")),
              int64_t{1099511628211LL}
            )
          )
        )
      )
    )
  );
}

/// Piece 2 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hash_d_piece_2() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("op"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
          ),
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
          ),
          sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bits"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("shl"), al_sym("bits"), int64_t{1}), int64_t{0}),
              sexp(al_sym("set!"), al_sym("bits"), int64_t{0})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_mix_i64", al_sym("bits"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{72}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_mix_i64",
            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
          sexp(al_sym("tailcall"), "rt_w1d_mix_i64", int64_t{45061})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bstr"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("op"), int64_t{8})
              ),
              sexp(
                al_sym("off"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
              ),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
              ),
              sexp(
                al_sym("bos"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("slen"), int64_t{9}), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_hash_take",
                    sexp(al_sym("shr"), al_sym("slen"), int64_t{9})
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_hash_bytes",
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("bos"), int64_t{16}), al_sym("off")),
              al_sym("slen")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("d"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_hash_take", int64_t{1}), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                ),
                sexp(
                  al_sym("root"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("op"), int64_t{16})
                ),
                sexp(
                  al_sym("base_h"),
                  al_sym("i64"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("cnt"), int64_t{1099511628211LL}),
                    int64_t{-7046029254386353131LL}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("root")), int64_t{7}),
                sexp(al_sym("ret"), al_sym("base_h"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eh"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_hash_hnode",
                      al_sym("root"),
                      sexp(al_sym("-"), al_sym("d"), int64_t{1})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base"))),
                      int64_t{63416}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), al_sym("base_h"))
                ),
                sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("base_h"), al_sym("eh")))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("d"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                ),
                sexp(
                  al_sym("lim"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("n"), int64_t{32}),
                    al_sym("n"),
                    int64_t{32}
                  )
                ),
                sexp(
                  al_sym("h"),
                  al_sym("i64"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), int64_t{-3750763034362895579LL}, al_sym("n")),
                    int64_t{1099511628211LL}
                  )
                ),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_w1d_hash_take", sexp(al_sym("+"), al_sym("lim"), int64_t{1})),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("lim")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("eh"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_hash_d",
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{5})
                          ),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{16}
                        ),
                        sexp(al_sym("-"), al_sym("d"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("h"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("h"), al_sym("eh")),
                      int64_t{1099511628211LL}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              ),
              sexp(al_sym("ret"), al_sym("h"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{56})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
              ),
              sexp(
                al_sym("lim"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("n"), int64_t{32}),
                  al_sym("n"),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("xor"), int64_t{-3750763034362895579LL}, al_sym("sub")),
                  int64_t{1099511628211LL}
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("h"), al_sym("n")),
                int64_t{1099511628211LL}
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("lim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i64"), al_sym("op"), al_sym("i"), int64_t{8}, int64_t{16})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                    sexp(al_sym("=="), sexp(al_sym("shl"), al_sym("v"), int64_t{1}), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("v"), int64_t{0})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), al_sym("h"), al_sym("v")),
                    int64_t{1099511628211LL}
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(al_sym("ret"), al_sym("h"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{248})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
              ),
              sexp(
                al_sym("lim"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("n"), int64_t{32}),
                  al_sym("n"),
                  int64_t{32}
                )
              ),
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("xor"), int64_t{-3750763034362895579LL}, al_sym("sub")),
                  int64_t{1099511628211LL}
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("h"), al_sym("n")),
                int64_t{1099511628211LL}
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("lim")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ev"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
                  sexp(
                    al_sym("set!"),
                    al_sym("ev"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("loadx"), al_sym("i8"), al_sym("op"), al_sym("i"), int64_t{1}, int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                    sexp(
                      al_sym("set!"),
                      al_sym("ev"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("op"), al_sym("i"), int64_t{4}, int64_t{16})
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("set!"),
                        al_sym("ev"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i32"), al_sym("op"), al_sym("i"), int64_t{4}, int64_t{16})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("shl"), al_sym("ev"), int64_t{33}), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("ev"), int64_t{0})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), al_sym("h"), al_sym("ev")),
                    int64_t{1099511628211LL}
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(al_sym("ret"), al_sym("h"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{152})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("d"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("op_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8}),
                    int64_t{3}
                  )
                ),
                sexp(
                  al_sym("lim"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("n"), int64_t{32}),
                    al_sym("n"),
                    int64_t{32}
                  )
                ),
                sexp(
                  al_sym("h"),
                  al_sym("i64"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), int64_t{-3750763034362895579LL}, al_sym("n")),
                    int64_t{1099511628211LL}
                  )
                ),
                sexp(al_sym("i"), al_sym("i64"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_w1d_hash_take", sexp(al_sym("+"), al_sym("lim"), int64_t{1})),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{-3750763034362895579LL})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("lim"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("s0h"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_hash_d",
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("op_i")),
                          int64_t{8}
                        ),
                        sexp(al_sym("-"), al_sym("d"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("h"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("h"), al_sym("s0h")),
                      int64_t{1099511628211LL}
                    )
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("lim")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("op_i")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{8}
                      )
                    ),
                    sexp(al_sym("eh"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("bits"), al_sym("i64"), al_sym("rv"))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("shl"), al_sym("bits"), int64_t{1}), int64_t{0}),
                        sexp(al_sym("set!"), al_sym("bits"), int64_t{0})
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("eh"),
                        sexp(al_sym("call"), "rt_w1d_mix_i64", al_sym("bits"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("rv"), int64_t{3}), int64_t{3}),
                        al_sym("rv")
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("eh"),
                        sexp(al_sym("call"), "rt_w1d_mix_i64", sexp(al_sym("shl"), al_sym("rv"), int64_t{3}))
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("sign"),
                            al_sym("i64"),
                            sexp(al_sym("if"), sexp(al_sym(">"), al_sym("rv"), int64_t{0}), int64_t{1}, int64_t{-1})
                          ),
                          sexp(
                            al_sym("mag"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">"), al_sym("rv"), int64_t{0}),
                              al_sym("rv"),
                              sexp(al_sym("-"), int64_t{0}, al_sym("rv"))
                            )
                          ),
                          sexp(
                            al_sym("l0"),
                            al_sym("i64"),
                            sexp(al_sym("and"), al_sym("mag"), int64_t{4294967295LL})
                          ),
                          sexp(al_sym("l1"), al_sym("i64"), sexp(al_sym("shr"), al_sym("mag"), int64_t{32})),
                          sexp(
                            al_sym("bh0"),
                            al_sym("i64"),
                            sexp(
                              al_sym("*"),
                              sexp(al_sym("xor"), int64_t{-3750763034362895579LL}, al_sym("sign")),
                              int64_t{1099511628211LL}
                            )
                          ),
                          sexp(
                            al_sym("bh1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("*"),
                              sexp(al_sym("xor"), al_sym("bh0"), int64_t{2}),
                              int64_t{1099511628211LL}
                            )
                          ),
                          sexp(
                            al_sym("bh2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("*"),
                              sexp(al_sym("xor"), al_sym("bh1"), al_sym("l0")),
                              int64_t{1099511628211LL}
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("eh"),
                          sexp(
                            al_sym("*"),
                            sexp(al_sym("xor"), al_sym("bh2"), al_sym("l1")),
                            int64_t{1099511628211LL}
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("h"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("h"), al_sym("eh")),
                      int64_t{1099511628211LL}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              ),
              sexp(al_sym("ret"), al_sym("h"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{96})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_eb_nothash")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_mix_i64", al_sym("sub"))
      )
    ),
    sexp(al_sym("tailcall"), "rt_w1d_mix_i64", al_sym("w"))
  );
}

/// Rebuilds the oversized `rt_w1d_hash_d` routine form from inline quoted heads and same-shard
/// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hash_d_form() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_w1d_hash_d",
        sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("d"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cost"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_hash_cost",
                  sexp(al_sym("val->i64"), al_sym("x")),
                  al_sym("d")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("cost"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_sb_try_charge",
                    sexp(al_sym("tc-load"), al_sym("base")),
                    al_sym("cost")
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        )
      ),
      al_list(xa_air_rt_w1d_concat(al_list(xa_air_rt_w1d_hash_d_piece_1(), xa_air_rt_w1d_hash_d_piece_2())))
    )
  );
}

/// Part 2 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_sb_fuel_chk` .. `rt_w1d_hnode_replace_slow` (9 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sb_fuel_chk",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
                int64_t{0}
              ),
              int64_t{2}
            ),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_sandbox_fuel_err")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_val_hash",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{13})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
            sexp(al_sym("=="), al_sym("tg"), int64_t{7})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("seed"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed"))),
              sexp(
                al_sym("y"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("xor"), al_sym("v"), sexp(al_sym("shr"), al_sym("v"), int64_t{30})),
                  int64_t{-4658895280553007687LL}
                )
              ),
              sexp(
                al_sym("z"),
                al_sym("i64"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                  int64_t{-7723592293110705685LL}
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{2}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("h"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_hash_bytes",
                      sexp(al_sym("+"), al_sym("os"), int64_t{16}),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_w1d_sb_fuel_chk"),
                sexp(al_sym("ret"), al_sym("h"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_hash_bytes",
              sexp(al_sym("+"), al_sym("os"), int64_t{16}),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_mix_i64",
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{4})),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base"))),
          int64_t{63416},
          int64_t{262144}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_hash_d", al_sym("x"), int64_t{16})
            )
          ),
          sexp(al_sym("call-void"), "rt_w1d_sb_fuel_chk"),
          sexp(al_sym("ret"), al_sym("h"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_alloc_slow",
      sexp(sexp(al_sym("cnt"), al_sym("i64")), sexp(al_sym("root"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24})),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6312}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("cnt")),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("root")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_alloc",
      sexp(sexp(al_sym("cnt"), al_sym("i64")), sexp(al_sym("root"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6312}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("cnt")),
              sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("root")),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_map_alloc_slow", al_sym("cnt"), al_sym("root"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_mk1_slow",
      sexp(sexp(al_sym("bmap"), al_sym("i64")), sexp(al_sym("s0"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24})),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6376}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("bmap")),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("s0")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_mk1",
      sexp(sexp(al_sym("bmap"), al_sym("i64")), sexp(al_sym("s0"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6376}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("bmap")),
              sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("s0")),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_hnode_mk1_slow", al_sym("bmap"), al_sym("s0"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_mk2_slow",
      sexp(
        sexp(al_sym("bmap"), al_sym("i64")),
        sexp(al_sym("s0"), al_sym("val")),
        sexp(al_sym("s1"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8424}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("bmap")),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("s0")),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{24}, al_sym("s1")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_mk2",
      sexp(
        sexp(al_sym("bmap"), al_sym("i64")),
        sexp(al_sym("s0"), al_sym("val")),
        sexp(al_sym("s1"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{32}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8424}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("bmap")),
              sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("s0")),
              sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{24}, al_sym("s1")),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hnode_mk2_slow",
          al_sym("bmap"),
          al_sym("s0"),
          al_sym("s1")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_replace_slow",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("newel"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                ),
                int64_t{0}
              ),
              int64_t{8}
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(
            al_sym("src"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          sexp(al_sym("i64->ptr"), al_sym("src")),
          al_sym("totb")
        ),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          al_sym("idx"),
          int64_t{8},
          int64_t{16},
          al_sym("newel")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    )
  );
}

/// Part 3 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_replace` .. `rt_w1d_hnode_insert_slow` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_replace",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("newel"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("src"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("src")), int64_t{0}),
              int64_t{8}
            )
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("totb"), int64_t{64}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("end64"), al_sym("i64"), sexp(al_sym("-"), al_sym("nxt"), int64_t{64}))),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("i64->ptr"), al_sym("end64")),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{64})
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("i64->ptr"), al_sym("end64")),
                    int64_t{16},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{48})
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("i64->ptr"), al_sym("end64")),
                    int64_t{32},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("i64->ptr"), al_sym("end64")),
                    int64_t{48},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("dp")), al_sym("end64")),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{16},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{32},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{32}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{48},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{48}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{64}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("totb"), int64_t{32}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{16},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{32}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{32})
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{16})
                      )
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{16})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                al_sym("idx"),
                int64_t{8},
                int64_t{16},
                al_sym("newel")
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hnode_replace_slow",
          al_sym("hn"),
          al_sym("idx"),
          al_sym("newel")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_replace_kv_slow",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("npr"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hnode_replace",
          al_sym("hn"),
          al_sym("idx"),
          al_sym("npr")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_replace_kv",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("hn"))),
                int64_t{-5}
              ),
              int64_t{8}
            )
          ),
          sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("totb"), int64_t{24}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u>"),
            sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("need")),
            sexp(al_sym("hl-get"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_hnode_replace_kv_slow",
            al_sym("hn"),
            al_sym("idx"),
            al_sym("k"),
            al_sym("v")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("need"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}))
              ),
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("totb"), int64_t{64}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("end64"), al_sym("i64"), sexp(al_sym("-"), al_sym("nxt"), int64_t{64}))),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("i64->ptr"), al_sym("end64")),
                  int64_t{0},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("sp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{64})
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("i64->ptr"), al_sym("end64")),
                  int64_t{16},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("sp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{48})
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("i64->ptr"), al_sym("end64")),
                  int64_t{32},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("sp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{32})
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("i64->ptr"), al_sym("end64")),
                  int64_t{48},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("sp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("dp")), al_sym("end64")),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{16},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{32},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{32}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{48},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{48}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{64})),
                  sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{64}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("totb"), int64_t{32}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{16},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{32}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{16})
                    )
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{16})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
              al_sym("idx"),
              int64_t{8},
              int64_t{16},
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("i64->val"),
              sexp(al_sym("or"), sexp(al_sym("+"), al_sym("cur"), int64_t{24}), int64_t{5})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_insert_slow",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("newel"), al_sym("val")),
        sexp(al_sym("nbmap"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("old_totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                ),
                int64_t{0}
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("nslots"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("old_totb"), int64_t{16}), int64_t{3})
          ),
          sexp(
            al_sym("new_totb"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("old_totb"), int64_t{8})
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("new_totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(
            al_sym("src"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("new_totb"), int64_t{8}), int64_t{232})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nbmap")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("idx"), int64_t{0}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), int64_t{16})),
            sexp(al_sym("shl"), al_sym("idx"), int64_t{3})
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          al_sym("pp"),
          al_sym("idx"),
          int64_t{8},
          int64_t{16},
          al_sym("newel")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tail"), al_sym("i64"), sexp(al_sym("-"), al_sym("nslots"), al_sym("idx")))),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tail"), int64_t{0}),
            sexp(
              al_sym("memcpy"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("p"),
                  sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("src"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                )
              ),
              sexp(al_sym("shl"), al_sym("tail"), int64_t{3})
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    )
  );
}

/// Part 4 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_insert` .. `rt_w1d_hnode_insert_kv` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_insert",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("newel"), al_sym("val")),
        sexp(al_sym("nbmap"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("new_totb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("hn"))),
                  int64_t{-5}
                ),
                int64_t{8}
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u>"),
            sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("new_totb")),
            sexp(al_sym("hl-get"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_hnode_insert_slow",
            al_sym("hn"),
            al_sym("idx"),
            al_sym("newel"),
            al_sym("nbmap")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
            sexp(al_sym("pre_b"), al_sym("i64"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
          ),
          sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("new_totb"))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("new_totb"), int64_t{8}), int64_t{232})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("nbmap")),
          sexp(
            al_sym("store"),
            al_sym("val"),
            al_sym("dp"),
            sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")),
            al_sym("newel")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("pre_b"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("pre_b"), int64_t{32}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("cd"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
                    sexp(al_sym("cs"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16})),
                    sexp(al_sym("rem"), al_sym("i64"), al_sym("pre_b"))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("cd"),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cs"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("cd"),
                      int64_t{16},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cs"),
                        int64_t{16}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
                    sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("pre_b"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    al_sym("pre_b"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      al_sym("pre_b")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("pre_b"), int64_t{16}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      int64_t{16},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      al_sym("pre_b"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("pre_b")
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    int64_t{16},
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tail_b"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("new_totb"), int64_t{24}), al_sym("pre_b"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("tail_b"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("tail_b"), int64_t{32}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("cd"),
                        al_sym("ptr"),
                        sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
                      ),
                      sexp(
                        al_sym("cs"),
                        al_sym("ptr"),
                        sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
                      ),
                      sexp(al_sym("rem"), al_sym("i64"), al_sym("tail_b"))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cd"),
                        int64_t{0},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cs"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cd"),
                        int64_t{16},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cs"),
                          int64_t{16}
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
                      sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
                      sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      sexp(al_sym("-"), al_sym("new_totb"), int64_t{32}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("new_totb"), int64_t{40})
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      sexp(al_sym("-"), al_sym("new_totb"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("new_totb"), int64_t{24})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("tail_b"), int64_t{16}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("cd"),
                          al_sym("ptr"),
                          sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
                        ),
                        sexp(
                          al_sym("cs"),
                          al_sym("ptr"),
                          sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cd"),
                        int64_t{0},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cs"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cd"),
                        sexp(al_sym("-"), al_sym("tail_b"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cs"),
                          sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("sp"),
                        sexp(al_sym("+"), int64_t{16}, al_sym("pre_b"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_insert_kv_slow",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("nbmap"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("npr"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hnode_insert",
          al_sym("hn"),
          al_sym("idx"),
          al_sym("npr"),
          al_sym("nbmap")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_insert_kv",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("nbmap"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("need"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("hn"))),
                  int64_t{-5}
                ),
                int64_t{8}
              ),
              int64_t{32}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u>"),
            sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("need")),
            sexp(al_sym("hl-get"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_hnode_insert_kv_slow",
            al_sym("hn"),
            al_sym("idx"),
            al_sym("nbmap"),
            al_sym("k"),
            al_sym("v")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
          ),
          sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("need"))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("nbmap")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("hn_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{24})),
              sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hn_p"))),
              sexp(al_sym("new_totb"), al_sym("i64"), sexp(al_sym("-"), al_sym("need"), int64_t{24})),
              sexp(al_sym("pre_b"), al_sym("i64"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("new_totb"), int64_t{8}), int64_t{232})
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              al_sym("dp"),
              sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")),
              sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("pre_b"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("pre_b"), int64_t{32}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("cd"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
                      sexp(al_sym("cs"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16})),
                      sexp(al_sym("rem"), al_sym("i64"), al_sym("pre_b"))
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cd"),
                        int64_t{0},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cs"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cd"),
                        int64_t{16},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cs"),
                          int64_t{16}
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
                      sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
                      sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      sexp(al_sym("-"), al_sym("pre_b"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      al_sym("pre_b"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("pre_b")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("pre_b"), int64_t{16}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        int64_t{16},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        al_sym("pre_b"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          al_sym("pre_b")
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{16},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tail_b"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("new_totb"), int64_t{24}), al_sym("pre_b"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("tail_b"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("tail_b"), int64_t{32}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("cd"),
                          al_sym("ptr"),
                          sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
                        ),
                        sexp(
                          al_sym("cs"),
                          al_sym("ptr"),
                          sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
                        ),
                        sexp(al_sym("rem"), al_sym("i64"), al_sym("tail_b"))
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym(">"), al_sym("rem"), int64_t{32}),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cd"),
                          int64_t{0},
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("cs"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cd"),
                          int64_t{16},
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("cs"),
                            int64_t{16}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
                        sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32})),
                        sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{32}))
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        sexp(al_sym("-"), al_sym("new_totb"), int64_t{32}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          sexp(al_sym("-"), al_sym("new_totb"), int64_t{40})
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        sexp(al_sym("-"), al_sym("new_totb"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          sexp(al_sym("-"), al_sym("new_totb"), int64_t{24})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("tail_b"), int64_t{16}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("cd"),
                            al_sym("ptr"),
                            sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
                          ),
                          sexp(
                            al_sym("cs"),
                            al_sym("ptr"),
                            sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
                          )
                        ),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cd"),
                          int64_t{0},
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("cs"),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cd"),
                          sexp(al_sym("-"), al_sym("tail_b"), int64_t{16}),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("cs"),
                            sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("dp"),
                        sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("sp"),
                          sexp(al_sym("+"), int64_t{16}, al_sym("pre_b"))
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("hn_p"), int64_t{5}))
            )
          )
        )
      )
    )
  );
}

/// Part 5 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_remove_slow` .. `rt_w1d_map_str_leaf_slow` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_remove_slow",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("nbmap"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("old_totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                ),
                int64_t{0}
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("nslots"),
            al_sym("i64"),
            sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("old_totb"), int64_t{16}), int64_t{3})
          ),
          sexp(
            al_sym("new_totb"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("old_totb"), int64_t{8})
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("new_totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(
            al_sym("src"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("new_totb"), int64_t{8}), int64_t{232})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nbmap")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("idx"), int64_t{0}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), int64_t{16})),
            sexp(al_sym("shl"), al_sym("idx"), int64_t{3})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tail"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("-"), al_sym("nslots"), al_sym("idx")), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tail"), int64_t{0}),
            sexp(
              al_sym("memcpy"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("p"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("src"),
                  sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                )
              ),
              sexp(al_sym("shl"), al_sym("tail"), int64_t{3})
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_remove",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("nbmap"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("src"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
          ),
          sexp(
            al_sym("old_totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("src")), int64_t{0}),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("new_totb"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("old_totb"), int64_t{8})
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
          sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("new_totb")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src"))),
                sexp(al_sym("pre_b"), al_sym("i64"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("new_totb"), int64_t{8}), int64_t{232})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("nbmap")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("pre_b"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("pre_b"), int64_t{64}),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16}),
                    sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16}),
                    al_sym("pre_b")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("pre_b"), int64_t{16}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("dpre"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
                        sexp(al_sym("spre"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16})),
                        sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("-"), al_sym("pre_b"), int64_t{16})),
                        sexp(al_sym("off"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dpre"),
                        al_sym("end"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("spre"),
                          al_sym("end")
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("off"), al_sym("end")),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("dpre"),
                          al_sym("off"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("spre"),
                            al_sym("off")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{16}))
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{16},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tail_b"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("new_totb"), int64_t{16}), al_sym("pre_b"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("tail_b"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("tail_b"), int64_t{64}),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b"))),
                      sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b"))),
                      al_sym("tail_b")
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("tail_b"), int64_t{16}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("dtail"),
                            al_sym("ptr"),
                            sexp(al_sym("ptr+"), al_sym("dp"), sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")))
                          ),
                          sexp(
                            al_sym("stail"),
                            al_sym("ptr"),
                            sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("+"), int64_t{24}, al_sym("pre_b")))
                          ),
                          sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("-"), al_sym("tail_b"), int64_t{16})),
                          sexp(al_sym("off"), al_sym("i64"), int64_t{0})
                        ),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("dtail"),
                          al_sym("end"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("stail"),
                            al_sym("end")
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("off"), al_sym("end")),
                          sexp(
                            al_sym("vstore"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("dtail"),
                            al_sym("off"),
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("stail"),
                              al_sym("off")
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{16}))
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("dp"),
                        sexp(al_sym("+"), int64_t{16}, al_sym("pre_b")),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("sp"),
                          sexp(al_sym("+"), int64_t{24}, al_sym("pre_b"))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hnode_remove_slow",
          al_sym("hn"),
          al_sym("idx"),
          al_sym("nbmap")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_merge2",
      sexp(
        sexp(al_sym("p0"), al_sym("val")),
        sexp(al_sym("p1"), al_sym("val")),
        sexp(al_sym("h0_rem"), al_sym("i64")),
        sexp(al_sym("h1_rem"), al_sym("i64")),
        sexp(al_sym("depth"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("depth"), int64_t{65}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_hnode_mk2",
          int64_t{4294967296LL},
          al_sym("p0"),
          al_sym("p1")
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("i0"), al_sym("i64"), sexp(al_sym("and"), al_sym("h0_rem"), int64_t{31})),
          sexp(al_sym("i1"), al_sym("i64"), sexp(al_sym("and"), al_sym("h1_rem"), int64_t{31})),
          sexp(
            al_sym("b0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
                al_sym("i0"),
                int64_t{4},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("i0"), al_sym("i1")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sub"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_hnode_merge2",
                  al_sym("p0"),
                  al_sym("p1"),
                  sexp(al_sym("shr"), al_sym("h0_rem"), int64_t{5}),
                  sexp(al_sym("shr"), al_sym("h1_rem"), int64_t{5}),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{5})
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_hnode_mk1", al_sym("b0"), al_sym("sub"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("b1"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
                  al_sym("i1"),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("bm"), al_sym("i64"), sexp(al_sym("or"), al_sym("b0"), al_sym("b1")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("i0"), al_sym("i1")),
            sexp(al_sym("tailcall"), "rt_w1d_hnode_mk2", al_sym("bm"), al_sym("p0"), al_sym("p1")),
            sexp(al_sym("tailcall"), "rt_w1d_hnode_mk2", al_sym("bm"), al_sym("p1"), al_sym("p0"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_id_coll",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("kw"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                    ),
                    int64_t{0}
                  ),
                  int64_t{8}
                ),
                int64_t{16}
              ),
              int64_t{3}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("i"), int64_t{63}), int64_t{63}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("pr"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("pp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8})),
                al_sym("kw")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                  sexp(al_sym("ret"), sexp(al_sym("true"))),
                  sexp(al_sym("ret"), al_sym("pr"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
            sexp(al_sym("i64->val"), int64_t{0}),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_str_leaf_slow",
      sexp(
        sexp(al_sym("el"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pkw"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{1})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("ko"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("k")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ko")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
              al_sym("slen")
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
              sexp(al_sym("i64->val"), int64_t{0}),
              sexp(nullptr)
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("po"), al_sym("i64"), sexp(al_sym("-"), al_sym("pkw"), int64_t{2}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_bytes",
                  sexp(al_sym("+"), al_sym("po"), int64_t{16}),
                  sexp(al_sym("+"), al_sym("ko"), int64_t{16}),
                  al_sym("slen")
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{1})
                    ),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                  sexp(al_sym("ret"), sexp(al_sym("true"))),
                  sexp(al_sym("ret"), al_sym("el"))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                  sexp(al_sym("i64->val"), int64_t{0}),
                  sexp(nullptr)
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("call"),
                "rt_w1d_eq_bytes_raw",
                sexp(al_sym("+"), al_sym("po"), int64_t{16}),
                al_sym("slen"),
                sexp(al_sym("+"), al_sym("ko"), int64_t{16}),
                al_sym("slen")
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{1})
                  ),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                sexp(al_sym("ret"), sexp(al_sym("true"))),
                sexp(al_sym("ret"), al_sym("el"))
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
              sexp(al_sym("i64->val"), int64_t{0}),
              sexp(nullptr)
            )
          )
        )
      )
    )
  );
}

/// Part 6 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_str_coll` .. `rt_w1d_map_str_leaf_get` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_map_str_coll",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                    ),
                    int64_t{0}
                  ),
                  int64_t{8}
                ),
                int64_t{16}
              ),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("k")), int64_t{2})
              ),
              int64_t{8}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("i"), int64_t{63}), int64_t{63}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("pr"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("pkw"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                    ),
                    int64_t{8}
                  )
                )
              ),
              sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                    ),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                  sexp(al_sym("ret"), sexp(al_sym("true"))),
                  sexp(al_sym("ret"), al_sym("pr"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("pkw"), int64_t{2})),
                    int64_t{8}
                  ),
                  al_sym("slen")
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("ko"), al_sym("i64"), sexp(al_sym("-"), al_sym("kw"), int64_t{2})),
                  sexp(
                    al_sym("eq"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_eq_bytes",
                        sexp(al_sym("+"), sexp(al_sym("-"), al_sym("pkw"), int64_t{2}), int64_t{16}),
                        sexp(al_sym("+"), al_sym("ko"), int64_t{16}),
                        al_sym("slen")
                      ),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_eq_bytes_raw",
                        sexp(al_sym("+"), sexp(al_sym("-"), al_sym("pkw"), int64_t{2}), int64_t{16}),
                        al_sym("slen"),
                        sexp(al_sym("+"), al_sym("ko"), int64_t{16}),
                        al_sym("slen")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("eq"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                      sexp(al_sym("ret"), sexp(al_sym("true"))),
                      sexp(al_sym("ret"), al_sym("pr"))
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
            sexp(al_sym("i64->val"), int64_t{0}),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_find_slow_eq",
      sexp(
        sexp(al_sym("root"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("i64")),
        sexp(al_sym("rem"), al_sym("i64")),
        sexp(al_sym("slim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("root")),
          sexp(al_sym("h_full"), al_sym("i64"), sexp(al_sym("call"), "rt_val_hash", al_sym("k"))),
          sexp(al_sym("h"), al_sym("i64"), al_sym("h_full"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp_i"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{5})
              ),
              sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cp_i"))),
              sexp(
                al_sym("bm"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ns"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("shr"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0}),
                          int64_t{8}
                        ),
                        int64_t{16}
                      ),
                      int64_t{3}
                    )
                  ),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("i"), int64_t{63}), int64_t{63}),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
                    ),
                    sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("pr"),
                        al_sym("val"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{5})
                          ),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("pk"),
                        al_sym("val"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                          ),
                          int64_t{8}
                        )
                      ),
                      sexp(
                        al_sym("eq"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_key_eq_rem",
                          al_sym("pk"),
                          al_sym("k"),
                          al_sym("rem"),
                          al_sym("slim")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("eq"), int64_t{1}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                            ),
                            int64_t{16}
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                          sexp(al_sym("ret"), sexp(al_sym("true"))),
                          sexp(al_sym("ret"), al_sym("pr"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("eq"), int64_t{2}),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{2}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                    sexp(al_sym("i64->val"), int64_t{0}),
                    sexp(nullptr)
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bit"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
                      sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                      int64_t{4},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                    sexp(al_sym("i64->val"), int64_t{0}),
                    sexp(nullptr)
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("slot_idx"),
                    al_sym("i64"),
                    sexp(
                      al_sym("popcnt"),
                      sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("el"),
                    al_sym("val"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      al_sym("cp"),
                      al_sym("slot_idx"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("pk"),
                        al_sym("val"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1})),
                          int64_t{8}
                        )
                      ),
                      sexp(
                        al_sym("eq"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_key_eq_rem",
                          al_sym("pk"),
                          al_sym("k"),
                          sexp(al_sym("or"), al_sym("rem"), int64_t{1}),
                          al_sym("slim")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("eq"), int64_t{1}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el")), int64_t{1})
                            ),
                            int64_t{16}
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                          sexp(al_sym("ret"), sexp(al_sym("true"))),
                          sexp(al_sym("ret"), al_sym("el"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("eq"), int64_t{2}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("call"), "rt_val_hash", al_sym("pk")), al_sym("h_full")),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{1}), int64_t{0}),
                          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{2})),
                          sexp(al_sym("call-void"), "rt_err_depth")
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                        sexp(al_sym("i64->val"), int64_t{0}),
                        sexp(nullptr)
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("el")),
                sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5}))
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
            sexp(al_sym("i64->val"), int64_t{0}),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_find_slow",
      sexp(
        sexp(al_sym("root"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_map_find_slow_eq",
        al_sym("root"),
        al_sym("k"),
        al_sym("mode"),
        int64_t{1024},
        int64_t{-1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_str_leaf_get",
      sexp(
        sexp(al_sym("el"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("pkw"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
              al_sym("slen")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("slen"), int64_t{16}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eq"),
                    al_sym("b1"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            int64_t{14}
                          ),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        ),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{6}
                          ),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{6}
                          )
                        )
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("v"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("eq"), al_sym("v"), sexp(nullptr)))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          int64_t{14}
                        ),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          int64_t{22}
                        ),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22})
                      )
                    )
                  ),
                  sexp(
                    al_sym("d1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{-2}
                        ),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{-2}
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{6}
                        ),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{6}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("v"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), sexp(al_sym("or"), al_sym("d0"), al_sym("d1")), int64_t{0}),
                    al_sym("v"),
                    sexp(nullptr)
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("eq"),
                  al_sym("b1"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            int64_t{14}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{10}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{10}
                          )
                        )
                      )
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("v"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("eq"), al_sym("v"), sexp(nullptr)))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("mid"), al_sym("i64"), sexp(al_sym("shr"), al_sym("slen"), int64_t{1})),
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                    )
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{13}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{13}
                        )
                      )
                    ),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("mid"),
                          int64_t{1},
                          int64_t{14}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("mid"),
                          int64_t{1},
                          int64_t{14}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("v"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                al_sym("v"),
                sexp(nullptr)
              )
            )
          )
        )
      )
    )
  );
}

/// Part 7 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_str_leaf_has` .. `rt_w1d_map_str_long` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_map_str_leaf_has",
      sexp(sexp(al_sym("k"), al_sym("val")), sexp(al_sym("pkw"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
              al_sym("slen")
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("slen"), int64_t{16}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eq"),
                    al_sym("b1"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            int64_t{14}
                          ),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        ),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{6}
                          ),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{6}
                          )
                        )
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("select"), al_sym("eq"), sexp(al_sym("true")), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          int64_t{14}
                        ),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          int64_t{22}
                        ),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22})
                      )
                    )
                  ),
                  sexp(
                    al_sym("d1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{-2}
                        ),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{-2}
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{6}
                        ),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{6}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), sexp(al_sym("or"), al_sym("d0"), al_sym("d1")), int64_t{0}),
                    sexp(al_sym("true")),
                    sexp(nullptr)
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("eq"),
                  al_sym("b1"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            int64_t{14}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{10}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{10}
                          )
                        )
                      )
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("select"), al_sym("eq"), sexp(al_sym("true")), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("mid"), al_sym("i64"), sexp(al_sym("shr"), al_sym("slen"), int64_t{1})),
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                    )
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{13}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{13}
                        )
                      )
                    ),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("mid"),
                          int64_t{1},
                          int64_t{14}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("mid"),
                          int64_t{1},
                          int64_t{14}
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                sexp(al_sym("true")),
                sexp(nullptr)
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_str_leaf_pair",
      sexp(
        sexp(al_sym("el"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("pkw"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
              al_sym("slen")
            ),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("slen"), int64_t{16}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eq"),
                    al_sym("b1"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            int64_t{14}
                          ),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        ),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{6}
                          ),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{6}
                          )
                        )
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("select"),
                    al_sym("eq"),
                    sexp(al_sym("i64->val"), al_sym("ew")),
                    sexp(al_sym("i64->val"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          int64_t{14}
                        ),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          int64_t{22}
                        ),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22})
                      )
                    )
                  ),
                  sexp(
                    al_sym("d1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{-2}
                        ),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{-2}
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{6}
                        ),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{6}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("=="), sexp(al_sym("or"), al_sym("d0"), al_sym("d1")), int64_t{0}),
                    sexp(al_sym("i64->val"), al_sym("ew")),
                    sexp(al_sym("i64->val"), int64_t{0})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("eq"),
                  al_sym("b1"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            int64_t{14}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{10}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            al_sym("slen"),
                            int64_t{1},
                            int64_t{10}
                          )
                        )
                      )
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("select"),
                  al_sym("eq"),
                  sexp(al_sym("i64->val"), al_sym("ew")),
                  sexp(al_sym("i64->val"), int64_t{0})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ew")))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("mid"), al_sym("i64"), sexp(al_sym("shr"), al_sym("slen"), int64_t{1})),
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("xor"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                    )
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{13}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{13}
                        )
                      )
                    ),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                          al_sym("mid"),
                          int64_t{1},
                          int64_t{14}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("mid"),
                          int64_t{1},
                          int64_t{14}
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("select"),
                sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                sexp(al_sym("i64->val"), al_sym("ew")),
                sexp(al_sym("i64->val"), int64_t{0})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_str_probe_h",
      sexp(
        sexp(al_sym("root"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("h_in"), al_sym("i64")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur_w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("root"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(al_sym("h"), al_sym("i64"), al_sym("h_in")),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_w")),
              int64_t{3}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ew"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                    int64_t{8},
                    int64_t{11}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("val->i64"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                  ),
                  al_sym("kw")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                      sexp(al_sym("true")),
                      sexp(al_sym("i64->val"), al_sym("ew"))
                    )
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_str_leaf_slow",
                  sexp(al_sym("i64->val"), al_sym("ew")),
                  al_sym("k"),
                  al_sym("mode")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
            sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
            sexp(
              al_sym("set!"),
              al_sym("bm"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("bt"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bit"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      al_sym("bt"),
                      sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                      int64_t{4},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_map_str_coll",
                    sexp(al_sym("i64->val"), al_sym("cur_w")),
                    al_sym("k"),
                    al_sym("mode")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                      sexp(al_sym("i64->val"), int64_t{0}),
                      sexp(nullptr)
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("slot_idx"),
                    al_sym("i64"),
                    sexp(
                      al_sym("popcnt"),
                      sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("ew"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        al_sym("slot_idx"),
                        int64_t{8},
                        int64_t{11}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("val->i64"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                      ),
                      al_sym("kw")
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
                          sexp(al_sym("true")),
                          sexp(al_sym("i64->val"), al_sym("ew"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_map_str_leaf_slow",
                      sexp(al_sym("i64->val"), al_sym("ew")),
                      al_sym("k"),
                      al_sym("mode")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                sexp(
                  al_sym("set!"),
                  al_sym("bm"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{3}
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
            sexp(al_sym("i64->val"), int64_t{0}),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_str_long",
      sexp(
        sexp(al_sym("root"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_hash_bytes",
              sexp(al_sym("+"), al_sym("kw"), int64_t{14}),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_str_probe_h",
          al_sym("root"),
          al_sym("k"),
          al_sym("h"),
          al_sym("mode")
        )
      )
    )
  );
}

/// Part 8 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_get_str`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_map_get_str",
      sexp(sexp(al_sym("root"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_find_slow",
          al_sym("root"),
          al_sym("k"),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("root"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("slen"), int64_t{32}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_str_long",
            sexp(al_sym("i64->val"), al_sym("rw")),
            sexp(al_sym("i64->val"), al_sym("kw")),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("bm"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
            ),
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("sn"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
                int64_t{-1800455987208640293LL}
              )
            ),
            sexp(al_sym("h"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("slen"), int64_t{16}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                        al_sym("slen"),
                        int64_t{1},
                        int64_t{6}
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22}),
                      al_sym("sn")
                    )
                  ),
                  sexp(
                    al_sym("h0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("*"), al_sym("a0"), al_sym("b0")),
                      sexp(al_sym("umulh"), al_sym("a0"), al_sym("b0"))
                    )
                  ),
                  sexp(
                    al_sym("a1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                        al_sym("slen"),
                        int64_t{1},
                        int64_t{-2}
                      ),
                      al_sym("h0")
                    )
                  ),
                  sexp(
                    al_sym("b1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                        al_sym("slen"),
                        int64_t{1},
                        int64_t{6}
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a1"), al_sym("b1")),
                    sexp(al_sym("umulh"), al_sym("a1"), al_sym("b1"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      ),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{10}
                        )
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("w"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                sexp(al_sym("shr"), al_sym("slen"), int64_t{1}),
                                int64_t{1},
                                int64_t{14}
                              )
                            ),
                            int64_t{8}
                          ),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                al_sym("slen"),
                                int64_t{1},
                                int64_t{13}
                              )
                            ),
                            int64_t{16}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed")))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("h"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("*"), al_sym("a"), al_sym("sn")),
                      sexp(al_sym("umulh"), al_sym("a"), al_sym("sn"))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                    sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cur_w"), al_sym("i64"), al_sym("rw")),
              sexp(
                al_sym("bt"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pkw"),
                          al_sym("i64"),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                        ),
                        sexp(
                          al_sym("tailcall"),
                          "rt_w1d_map_str_leaf_get",
                          sexp(al_sym("i64->val"), al_sym("ew")),
                          sexp(al_sym("i64->val"), al_sym("kw")),
                          al_sym("pkw")
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                  sexp(
                    al_sym("set!"),
                    al_sym("bm"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{3}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                      sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                      sexp(
                        al_sym("set!"),
                        al_sym("bm"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{3}
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pkw"),
                          al_sym("i64"),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
                        sexp(al_sym("ret"), sexp(nullptr))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("kl"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                            al_sym("kl")
                          ),
                          sexp(al_sym("ret"), sexp(nullptr))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u>"), al_sym("kl"), int64_t{16}),
                          sexp(
                            al_sym("tailcall"),
                            "rt_w1d_map_str_leaf_get",
                            sexp(al_sym("i64->val"), al_sym("ew")),
                            sexp(al_sym("i64->val"), al_sym("kw")),
                            al_sym("pkw")
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">="), al_sym("kl"), int64_t{8}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("eq"),
                                al_sym("b1"),
                                sexp(
                                  al_sym("=="),
                                  sexp(
                                    al_sym("or"),
                                    sexp(
                                      al_sym("xor"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                        int64_t{14}
                                      ),
                                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                                    ),
                                    sexp(
                                      al_sym("xor"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                        al_sym("kl"),
                                        int64_t{1},
                                        int64_t{6}
                                      ),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                                        al_sym("kl"),
                                        int64_t{1},
                                        int64_t{6}
                                      )
                                    )
                                  ),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("ret"),
                              sexp(
                                al_sym("select"),
                                al_sym("eq"),
                                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15}),
                                sexp(nullptr)
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">="), al_sym("kl"), int64_t{4}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("eq"),
                                al_sym("b1"),
                                sexp(
                                  al_sym("=="),
                                  sexp(
                                    al_sym("or"),
                                    sexp(
                                      al_sym("xor"),
                                      sexp(
                                        al_sym("zext"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("load"),
                                          al_sym("i32"),
                                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                          int64_t{14}
                                        )
                                      ),
                                      sexp(
                                        al_sym("zext"),
                                        al_sym("i64"),
                                        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                                      )
                                    ),
                                    sexp(
                                      al_sym("xor"),
                                      sexp(
                                        al_sym("zext"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("loadx"),
                                          al_sym("i32"),
                                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                          al_sym("kl"),
                                          int64_t{1},
                                          int64_t{10}
                                        )
                                      ),
                                      sexp(
                                        al_sym("zext"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("loadx"),
                                          al_sym("i32"),
                                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                                          al_sym("kl"),
                                          int64_t{1},
                                          int64_t{10}
                                        )
                                      )
                                    )
                                  ),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("ret"),
                              sexp(
                                al_sym("select"),
                                al_sym("eq"),
                                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15}),
                                sexp(nullptr)
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("kl"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("d"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                sexp(
                                  al_sym("xor"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                                  ),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                                  )
                                ),
                                sexp(
                                  al_sym("or"),
                                  sexp(
                                    al_sym("xor"),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                        al_sym("kl"),
                                        int64_t{1},
                                        int64_t{13}
                                      )
                                    ),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                                        al_sym("kl"),
                                        int64_t{1},
                                        int64_t{13}
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("xor"),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                        sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                        int64_t{1},
                                        int64_t{14}
                                      )
                                    ),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                                        sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                        int64_t{1},
                                        int64_t{14}
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15}),
                              sexp(nullptr)
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_map_str_coll",
                      sexp(al_sym("i64->val"), al_sym("cur_w")),
                      sexp(al_sym("i64->val"), al_sym("kw")),
                      int64_t{1}
                    ),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                  sexp(
                    al_sym("set!"),
                    al_sym("bm"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{3}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pkw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{7}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{15}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
                sexp(al_sym("ret"), sexp(nullptr))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("kl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                    al_sym("kl")
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("kl"), int64_t{16}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_map_str_leaf_get",
                    sexp(al_sym("i64->val"), al_sym("cur_w")),
                    sexp(al_sym("i64->val"), al_sym("kw")),
                    al_sym("pkw")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("kl"), int64_t{8}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("eq"),
                        al_sym("b1"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                int64_t{14}
                              ),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                            ),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                al_sym("kl"),
                                int64_t{1},
                                int64_t{6}
                              ),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                al_sym("kl"),
                                int64_t{1},
                                int64_t{6}
                              )
                            )
                          ),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("select"),
                        al_sym("eq"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{15}
                        ),
                        sexp(nullptr)
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("kl"), int64_t{4}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("eq"),
                        al_sym("b1"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                  int64_t{14}
                                )
                              ),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                              )
                            ),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                  al_sym("kl"),
                                  int64_t{1},
                                  int64_t{10}
                                )
                              ),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("kw")),
                                  al_sym("kl"),
                                  int64_t{1},
                                  int64_t{10}
                                )
                              )
                            )
                          ),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("select"),
                        al_sym("eq"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{15}
                        ),
                        sexp(nullptr)
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("kl"), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{15}
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                          ),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                          )
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                al_sym("kl"),
                                int64_t{1},
                                int64_t{13}
                              )
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                al_sym("kl"),
                                int64_t{1},
                                int64_t{13}
                              )
                            )
                          ),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                int64_t{1},
                                int64_t{14}
                              )
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                int64_t{1},
                                int64_t{14}
                              )
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{15}
                      ),
                      sexp(nullptr)
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 9 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_has_str`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_map_has_str",
      sexp(sexp(al_sym("root"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_find_slow",
          al_sym("root"),
          al_sym("k"),
          int64_t{2}
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("root"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("slen"), int64_t{32}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_str_long",
            sexp(al_sym("i64->val"), al_sym("rw")),
            sexp(al_sym("i64->val"), al_sym("kw")),
            int64_t{2}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("bm"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{3})
            ),
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("sn"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
                int64_t{-1800455987208640293LL}
              )
            ),
            sexp(al_sym("h"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("slen"), int64_t{16}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                        al_sym("slen"),
                        int64_t{1},
                        int64_t{6}
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22}),
                      al_sym("sn")
                    )
                  ),
                  sexp(
                    al_sym("h0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("*"), al_sym("a0"), al_sym("b0")),
                      sexp(al_sym("umulh"), al_sym("a0"), al_sym("b0"))
                    )
                  ),
                  sexp(
                    al_sym("a1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                        al_sym("slen"),
                        int64_t{1},
                        int64_t{-2}
                      ),
                      al_sym("h0")
                    )
                  ),
                  sexp(
                    al_sym("b1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                        al_sym("slen"),
                        int64_t{1},
                        int64_t{6}
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a1"), al_sym("b1")),
                    sexp(al_sym("umulh"), al_sym("a1"), al_sym("b1"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      ),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                          al_sym("slen"),
                          int64_t{1},
                          int64_t{10}
                        )
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("w"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                sexp(al_sym("shr"), al_sym("slen"), int64_t{1}),
                                int64_t{1},
                                int64_t{14}
                              )
                            ),
                            int64_t{8}
                          ),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                al_sym("slen"),
                                int64_t{1},
                                int64_t{13}
                              )
                            ),
                            int64_t{16}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed")))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("h"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("*"), al_sym("a"), al_sym("sn")),
                      sexp(al_sym("umulh"), al_sym("a"), al_sym("sn"))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                    sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cur_w"), al_sym("i64"), al_sym("rw")),
              sexp(
                al_sym("bt"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pkw"),
                          al_sym("i64"),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                        sexp(al_sym("ret"), sexp(al_sym("true"))),
                        sexp(
                          al_sym("tailcall"),
                          "rt_w1d_map_str_leaf_has",
                          sexp(al_sym("i64->val"), al_sym("kw")),
                          al_sym("pkw")
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                  sexp(
                    al_sym("set!"),
                    al_sym("bm"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{3}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                      sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                      sexp(
                        al_sym("set!"),
                        al_sym("bm"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{3}
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pkw"),
                          al_sym("i64"),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                        sexp(al_sym("ret"), sexp(al_sym("true")))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
                        sexp(al_sym("ret"), sexp(nullptr))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("kl"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                            al_sym("kl")
                          ),
                          sexp(al_sym("ret"), sexp(nullptr))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u>"), al_sym("kl"), int64_t{16}),
                          sexp(
                            al_sym("tailcall"),
                            "rt_w1d_map_str_leaf_has",
                            sexp(al_sym("i64->val"), al_sym("kw")),
                            al_sym("pkw")
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">="), al_sym("kl"), int64_t{8}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("eq"),
                                al_sym("b1"),
                                sexp(
                                  al_sym("=="),
                                  sexp(
                                    al_sym("or"),
                                    sexp(
                                      al_sym("xor"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                        int64_t{14}
                                      ),
                                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                                    ),
                                    sexp(
                                      al_sym("xor"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                        al_sym("kl"),
                                        int64_t{1},
                                        int64_t{6}
                                      ),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i64"),
                                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                                        al_sym("kl"),
                                        int64_t{1},
                                        int64_t{6}
                                      )
                                    )
                                  ),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("select"), al_sym("eq"), sexp(al_sym("true")), sexp(nullptr))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">="), al_sym("kl"), int64_t{4}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("eq"),
                                al_sym("b1"),
                                sexp(
                                  al_sym("=="),
                                  sexp(
                                    al_sym("or"),
                                    sexp(
                                      al_sym("xor"),
                                      sexp(
                                        al_sym("zext"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("load"),
                                          al_sym("i32"),
                                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                          int64_t{14}
                                        )
                                      ),
                                      sexp(
                                        al_sym("zext"),
                                        al_sym("i64"),
                                        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                                      )
                                    ),
                                    sexp(
                                      al_sym("xor"),
                                      sexp(
                                        al_sym("zext"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("loadx"),
                                          al_sym("i32"),
                                          sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                          al_sym("kl"),
                                          int64_t{1},
                                          int64_t{10}
                                        )
                                      ),
                                      sexp(
                                        al_sym("zext"),
                                        al_sym("i64"),
                                        sexp(
                                          al_sym("loadx"),
                                          al_sym("i32"),
                                          sexp(al_sym("i64->ptr"), al_sym("kw")),
                                          al_sym("kl"),
                                          int64_t{1},
                                          int64_t{10}
                                        )
                                      )
                                    )
                                  ),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("select"), al_sym("eq"), sexp(al_sym("true")), sexp(nullptr))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("kl"), int64_t{0}),
                          sexp(al_sym("ret"), sexp(al_sym("true")))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("d"),
                              al_sym("i64"),
                              sexp(
                                al_sym("or"),
                                sexp(
                                  al_sym("xor"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                                  ),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                                  )
                                ),
                                sexp(
                                  al_sym("or"),
                                  sexp(
                                    al_sym("xor"),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                        al_sym("kl"),
                                        int64_t{1},
                                        int64_t{13}
                                      )
                                    ),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                                        al_sym("kl"),
                                        int64_t{1},
                                        int64_t{13}
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("xor"),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                        sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                        int64_t{1},
                                        int64_t{14}
                                      )
                                    ),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("loadx"),
                                        al_sym("i8"),
                                        sexp(al_sym("i64->ptr"), al_sym("kw")),
                                        sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                        int64_t{1},
                                        int64_t{14}
                                      )
                                    )
                                  )
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                              sexp(al_sym("true")),
                              sexp(nullptr)
                            )
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_map_str_coll",
                      sexp(al_sym("i64->val"), al_sym("cur_w")),
                      sexp(al_sym("i64->val"), al_sym("kw")),
                      int64_t{2}
                    ),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                  sexp(
                    al_sym("set!"),
                    al_sym("bm"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{3}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pkw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{7}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                sexp(al_sym("ret"), sexp(al_sym("true")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
                sexp(al_sym("ret"), sexp(nullptr))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("kl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                    al_sym("kl")
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("kl"), int64_t{16}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_map_str_leaf_has",
                    sexp(al_sym("i64->val"), al_sym("kw")),
                    al_sym("pkw")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("kl"), int64_t{8}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("eq"),
                        al_sym("b1"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                int64_t{14}
                              ),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                            ),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                al_sym("kl"),
                                int64_t{1},
                                int64_t{6}
                              ),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                al_sym("kl"),
                                int64_t{1},
                                int64_t{6}
                              )
                            )
                          ),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("select"), al_sym("eq"), sexp(al_sym("true")), sexp(nullptr))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("kl"), int64_t{4}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("eq"),
                        al_sym("b1"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                  int64_t{14}
                                )
                              ),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                              )
                            ),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                  al_sym("kl"),
                                  int64_t{1},
                                  int64_t{10}
                                )
                              ),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), al_sym("kw")),
                                  al_sym("kl"),
                                  int64_t{1},
                                  int64_t{10}
                                )
                              )
                            )
                          ),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("select"), al_sym("eq"), sexp(al_sym("true")), sexp(nullptr))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("kl"), int64_t{0}),
                  sexp(al_sym("ret"), sexp(al_sym("true")))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                          ),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                          )
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                al_sym("kl"),
                                int64_t{1},
                                int64_t{13}
                              )
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                al_sym("kl"),
                                int64_t{1},
                                int64_t{13}
                              )
                            )
                          ),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                int64_t{1},
                                int64_t{14}
                              )
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("kw")),
                                sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                int64_t{1},
                                int64_t{14}
                              )
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                      sexp(al_sym("true")),
                      sexp(nullptr)
                    )
                  )
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 10 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_find_str` .. `rt_w1d_map_find_pair` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_map_find_str",
      sexp(sexp(al_sym("root"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_map_find_slow",
          al_sym("root"),
          al_sym("k"),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("root"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("slen"), int64_t{32}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_str_long",
            sexp(al_sym("i64->val"), al_sym("rw")),
            sexp(al_sym("i64->val"), al_sym("kw")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("seed"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("sn"),
              al_sym("i64"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("seed"), al_sym("slen")),
                int64_t{-1800455987208640293LL}
              )
            ),
            sexp(al_sym("h"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{8}),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("slen"), int64_t{16}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("kw"), al_sym("slen"))),
                        int64_t{6}
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14}),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{22}),
                      al_sym("sn")
                    )
                  ),
                  sexp(
                    al_sym("h0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("*"), al_sym("a0"), al_sym("b0")),
                      sexp(al_sym("umulh"), al_sym("a0"), al_sym("b0"))
                    )
                  ),
                  sexp(
                    al_sym("a1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("kw"), al_sym("slen"))),
                        int64_t{-2}
                      ),
                      al_sym("h0")
                    )
                  ),
                  sexp(
                    al_sym("b1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("kw"), al_sym("slen"))),
                        int64_t{6}
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a1"), al_sym("b1")),
                    sexp(al_sym("umulh"), al_sym("a1"), al_sym("b1"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("slen"), int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      ),
                      al_sym("seed")
                    )
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("kw"), al_sym("slen"))),
                          int64_t{10}
                        )
                      ),
                      al_sym("sn")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("a"), al_sym("b")),
                    sexp(al_sym("umulh"), al_sym("a"), al_sym("b"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("w"),
                      al_sym("i64"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("+"), al_sym("kw"), sexp(al_sym("shr"), al_sym("slen"), int64_t{1}))
                                ),
                                int64_t{14}
                              )
                            ),
                            int64_t{8}
                          ),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("kw"), al_sym("slen"))),
                                int64_t{13}
                              )
                            ),
                            int64_t{16}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("xor"), al_sym("w"), al_sym("seed")))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("h"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("*"), al_sym("a"), al_sym("sn")),
                      sexp(al_sym("umulh"), al_sym("a"), al_sym("sn"))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("*"), al_sym("seed"), al_sym("sn")),
                    sexp(al_sym("umulh"), al_sym("seed"), al_sym("sn"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur_w"), al_sym("i64"), al_sym("rw")),
              sexp(
                al_sym("bm"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ew"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{8},
                        int64_t{11}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("pkw"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ew"))),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_map_str_leaf_pair",
                        sexp(al_sym("i64->val"), al_sym("ew")),
                        sexp(al_sym("i64->val"), al_sym("kw")),
                        al_sym("pkw")
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                sexp(
                  al_sym("set!"),
                  al_sym("bm"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bt"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_w"))),
                    sexp(
                      al_sym("bit"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          al_sym("bt"),
                          sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_map_str_coll",
                        sexp(al_sym("i64->val"), al_sym("cur_w")),
                        sexp(al_sym("i64->val"), al_sym("kw")),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("slot_idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("popcnt"),
                          sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("ew"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            al_sym("cp"),
                            al_sym("slot_idx"),
                            int64_t{8},
                            int64_t{11}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("pkw"),
                            al_sym("i64"),
                            sexp(
                              al_sym("val->i64"),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ew"))),
                          sexp(
                            al_sym("tailcall"),
                            "rt_w1d_map_str_leaf_pair",
                            sexp(al_sym("i64->val"), al_sym("ew")),
                            sexp(al_sym("i64->val"), al_sym("kw")),
                            al_sym("pkw")
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                    sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                    sexp(
                      al_sym("set!"),
                      al_sym("bm"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_find_pair",
      sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur_w"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cur_w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
            sexp(al_sym("h"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
            sexp(
              al_sym("set!"),
              al_sym("h"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u<="),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("kw"), int64_t{1}), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("seed"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("kw"), al_sym("seed"))),
                  sexp(
                    al_sym("y"),
                    al_sym("i64"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                      int64_t{-4658895280553007687LL}
                    )
                  ),
                  sexp(
                    al_sym("z"),
                    al_sym("i64"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                      int64_t{-7723592293110705685LL}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_find_str",
                  sexp(al_sym("i64->val"), al_sym("cur_w")),
                  al_sym("k")
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_find_slow",
                  sexp(al_sym("i64->val"), al_sym("cur_w")),
                  al_sym("k"),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bt"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur_w"))),
                  sexp(
                    al_sym("bm"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{3})
                  ),
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_map_id_coll",
                      sexp(al_sym("i64->val"), al_sym("cur_w")),
                      al_sym("kw"),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          al_sym("cp"),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("val->i64"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                        ),
                        al_sym("kw")
                      ),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ew"))),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5}))
                )
              )
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        )
      )
    )
  );
}

/// Part 11 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_no_nan` .. `rt_b_map_len` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_no_nan",
      sexp(sexp(al_sym("hn"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
              int64_t{3}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("pp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("kw"),
                    al_sym("i64"),
                    sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("vw"),
                    al_sym("i64"),
                    sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("kw"), int64_t{3}), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("kw"), int64_t{7}), int64_t{1}),
                    sexp(al_sym("ret"), int64_t{2}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("kp"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("kw"), int64_t{5}))
                        ),
                        sexp(
                          al_sym("ksub"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("kp"), int64_t{0}),
                            int64_t{248}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("ksub"), int64_t{216}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fv"),
                              al_sym("f64"),
                              sexp(al_sym("load"), al_sym("f64"), al_sym("kp"), int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{56}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{88}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{104}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{120}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{168}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{232})
                          ),
                          sexp(al_sym("ret"), int64_t{2})
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vw"), int64_t{3}), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{1}),
                    sexp(al_sym("ret"), int64_t{2}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("vp"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{5}))
                        ),
                        sexp(
                          al_sym("vsub"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
                            int64_t{248}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("vsub"), int64_t{216}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fv"),
                              al_sym("f64"),
                              sexp(al_sym("load"), al_sym("f64"), al_sym("vp"), int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{56}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{88}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{104}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{120}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{168}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{232})
                          ),
                          sexp(al_sym("ret"), int64_t{2})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("r"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1d_hnode_no_nan", al_sym("el"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("r"), int64_t{1}),
                  sexp(al_sym("ret"), al_sym("r"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_no_nan_sb",
      sexp(sexp(al_sym("hn"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ns"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
              int64_t{3}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{7}), int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("pp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("kw"),
                    al_sym("i64"),
                    sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8}))
                  ),
                  sexp(
                    al_sym("vw"),
                    al_sym("i64"),
                    sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("kw"), int64_t{3}), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("kw"), int64_t{7}), int64_t{1}),
                    sexp(al_sym("ret"), int64_t{2}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("kp"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("kw"), int64_t{5}))
                        ),
                        sexp(
                          al_sym("ksub"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("kp"), int64_t{0}),
                            int64_t{248}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("ksub"), int64_t{216}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fv"),
                              al_sym("f64"),
                              sexp(al_sym("load"), al_sym("f64"), al_sym("kp"), int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{56}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{88}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{104}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{120}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{168}),
                            sexp(al_sym("=="), al_sym("ksub"), int64_t{232})
                          ),
                          sexp(al_sym("ret"), int64_t{2})
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vw"), int64_t{3}), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{1}),
                    sexp(al_sym("ret"), int64_t{2}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("vp"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{5}))
                        ),
                        sexp(
                          al_sym("vsub"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
                            int64_t{248}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("vsub"), int64_t{216}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("fv"),
                              al_sym("f64"),
                              sexp(al_sym("load"), al_sym("f64"), al_sym("vp"), int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{56}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{88}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{104}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{120}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{168}),
                            sexp(al_sym("=="), al_sym("vsub"), int64_t{232})
                          ),
                          sexp(al_sym("ret"), int64_t{2})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("r"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1d_hnode_no_nan_sb", al_sym("el"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("r"), int64_t{1}),
                  sexp(al_sym("ret"), al_sym("r"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_make_map",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("i64->val"),
          sexp(
            al_sym("or"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_empty_map_raw")),
            int64_t{5}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_mapp",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("select"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
              int64_t{6312}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_map_len",
      sexp(sexp(al_sym("m"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
            int64_t{6312}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("fix-word"),
            sexp(
              al_sym("shl"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3}),
              int64_t{3}
            )
          )
        )
      )
    )
  );
}

/// Part 11b of the Group B HAMT map routine bundle: lockstep leaf and collision-node equality helpers
/// (`rt_w1d_hnode_eq_leaf`, `rt_w1d_hnode_eq_coll`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_11b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_eq_leaf",
      sexp(
        sexp(al_sym("el1"), al_sym("val")),
        sexp(al_sym("el2"), al_sym("val")),
        sexp(al_sym("rem"), al_sym("i64")),
        sexp(al_sym("slim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("k1"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el1")), int64_t{1})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("k2"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el2")), int64_t{1})
              ),
              int64_t{8}
            )
          ),
          sexp(al_sym("kw1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k1"))),
          sexp(al_sym("kw2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k2")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kw1"), al_sym("kw2")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("kw1"), int64_t{3}), int64_t{1}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_w1d_eq_self_fast", al_sym("kw1")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tk1"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw1"), int64_t{7}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("tk1"), sexp(al_sym("and"), al_sym("kw2"), int64_t{7})),
                sexp(al_sym("=="), al_sym("tk1"), int64_t{0}),
                sexp(al_sym("=="), al_sym("tk1"), int64_t{3}),
                sexp(al_sym("=="), al_sym("tk1"), int64_t{4}),
                sexp(al_sym("=="), al_sym("tk1"), int64_t{7})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("eq"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_key_eq_rem",
                    al_sym("k1"),
                    al_sym("k2"),
                    int64_t{1025},
                    al_sym("slim")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("eq"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("eq"), int64_t{2}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_val_hash", al_sym("k1")),
                    sexp(al_sym("call"), "rt_val_hash", al_sym("k2"))
                  ),
                  sexp(al_sym("ret"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{2})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("v1"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el1")), int64_t{1})
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("v2"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el2")), int64_t{1})
                ),
                int64_t{16}
              )
            ),
            sexp(al_sym("vw1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v1"))),
            sexp(al_sym("vw2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v2")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("vw1"), al_sym("vw2")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("vw1"), int64_t{3}), int64_t{1}),
              sexp(al_sym("ret"), int64_t{1}),
              sexp(al_sym("tailcall"), "rt_w1d_eq_self_fast", al_sym("vw1"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tv1"), al_sym("i64"), sexp(al_sym("and"), al_sym("vw1"), int64_t{7}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("tv1"), sexp(al_sym("and"), al_sym("vw2"), int64_t{7})),
                sexp(al_sym("=="), al_sym("tv1"), int64_t{0}),
                sexp(al_sym("=="), al_sym("tv1"), int64_t{3}),
                sexp(al_sym("=="), al_sym("tv1"), int64_t{4}),
                sexp(al_sym("=="), al_sym("tv1"), int64_t{7})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("tv1"), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("la"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("vw1")), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    al_sym("la"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("vw2")), int64_t{6})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_eq_bytes_raw",
                  sexp(al_sym("+"), al_sym("vw1"), int64_t{14}),
                  al_sym("la"),
                  sexp(al_sym("+"), al_sym("vw2"), int64_t{14}),
                  al_sym("la")
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_rec",
              al_sym("v1"),
              al_sym("v2"),
              sexp(al_sym("or"), al_sym("rem"), int64_t{1}),
              al_sym("slim")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_eq_coll",
      sexp(
        sexp(al_sym("hn1"), al_sym("val")),
        sexp(al_sym("hn2"), al_sym("val")),
        sexp(al_sym("rem"), al_sym("i64")),
        sexp(al_sym("slim"), al_sym("i64")),
        sexp(al_sym("sb"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ns1"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn1")), int64_t{5})
                    ),
                    int64_t{0}
                  ),
                  int64_t{8}
                ),
                int64_t{16}
              ),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("ns2"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn2")), int64_t{5})
                    ),
                    int64_t{0}
                  ),
                  int64_t{8}
                ),
                int64_t{16}
              ),
              int64_t{3}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ns1"), al_sym("ns2")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("und"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("ns1")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("el1"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn1")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("k1"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el1")), int64_t{1})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("v1"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el1")), int64_t{1})
                    ),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("found"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("saw_u"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("j"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("ns2")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("j"), int64_t{63}), int64_t{63})
                  ),
                  sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("el2"),
                      al_sym("val"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn2")), int64_t{5})
                        ),
                        al_sym("j"),
                        int64_t{8},
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("k2"),
                      al_sym("val"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el2")), int64_t{1})
                        ),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("eq"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_key_eq_rem",
                        al_sym("k1"),
                        al_sym("k2"),
                        int64_t{1025},
                        al_sym("slim")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("eq"), int64_t{1}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("v2"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("el2")), int64_t{1})
                            ),
                            int64_t{16}
                          )
                        ),
                        sexp(
                          al_sym("vr"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_eq_rec",
                            al_sym("v1"),
                            al_sym("v2"),
                            sexp(al_sym("or"), al_sym("rem"), int64_t{1}),
                            al_sym("slim")
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("vr"), int64_t{0}),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("vr"), int64_t{2}),
                        sexp(al_sym("set!"), al_sym("und"), int64_t{1})
                      ),
                      sexp(al_sym("set!"), al_sym("found"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("eq"), int64_t{2}),
                    sexp(al_sym("set!"), al_sym("saw_u"), int64_t{1})
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("found"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("saw_u"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("und"), int64_t{1}),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("und"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{1}), int64_t{0}),
            sexp(al_sym("ret"), int64_t{2})
          ),
          sexp(al_sym("call-void"), "rt_err_depth"),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  );
}

/// Part 11c of the Group B HAMT map routine bundle: single-pass lockstep structural HAMT equality
/// (`rt_w1d_hnode_eq`, `rt_w1d_hnode_eq_sb`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_11c() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_eq",
      sexp(
        sexp(al_sym("hn1"), al_sym("val")),
        sexp(al_sym("hn2"), al_sym("val")),
        sexp(al_sym("rem"), al_sym("i64")),
        sexp(al_sym("slim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("val->i64"), al_sym("hn1")),
          sexp(al_sym("val->i64"), al_sym("hn2"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_hnode_no_nan", al_sym("hn1"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("r"), int64_t{2}),
            sexp(al_sym("ret"), al_sym("r"))
          ),
          sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", sexp(al_sym("val->i64"), al_sym("hn1")))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p1"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn1")), int64_t{5})
            )
          ),
          sexp(
            al_sym("p2"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn2")), int64_t{5})
            )
          ),
          sexp(
            al_sym("bm1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p1"), int64_t{8})
          ),
          sexp(
            al_sym("bm2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p2"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("bm1"), al_sym("bm2")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm1"), int64_t{32}), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_hnode_eq_coll",
            al_sym("hn1"),
            al_sym("hn2"),
            al_sym("rem"),
            al_sym("slim"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ns"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p1"), int64_t{0}),
                    int64_t{8}
                  ),
                  int64_t{16}
                ),
                int64_t{3}
              )
            ),
            sexp(al_sym("has_same"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("und"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("el1"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn1")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("el2"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn2")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(al_sym("ew1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el1"))),
                sexp(al_sym("ew2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el2")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ew1"), al_sym("ew2")),
                sexp(al_sym("set!"), al_sym("has_same"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("and"), al_sym("ew1"), int64_t{7}))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("t1"), sexp(al_sym("and"), al_sym("ew2"), int64_t{7})),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("r"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("t1"), int64_t{1}),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_hnode_eq_leaf",
                            al_sym("el1"),
                            al_sym("el2"),
                            al_sym("rem"),
                            al_sym("slim")
                          ),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_hnode_eq",
                            al_sym("el1"),
                            al_sym("el2"),
                            sexp(al_sym("or"), al_sym("rem"), int64_t{1}),
                            al_sym("slim")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("r"), int64_t{2}),
                      sexp(al_sym("set!"), al_sym("und"), int64_t{1})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_same"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("ns")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("el1"),
                      al_sym("val"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn1")), int64_t{5})
                        ),
                        al_sym("j"),
                        int64_t{8},
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("el2"),
                      al_sym("val"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn2")), int64_t{5})
                        ),
                        al_sym("j"),
                        int64_t{8},
                        int64_t{16}
                      )
                    ),
                    sexp(al_sym("ew1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el1")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ew1"), sexp(al_sym("val->i64"), al_sym("el2"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew1"), int64_t{7}), int64_t{1}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("pp"),
                            al_sym("ptr"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew1"), int64_t{1}))
                          ),
                          sexp(
                            al_sym("kw"),
                            al_sym("i64"),
                            sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8}))
                          ),
                          sexp(
                            al_sym("vw"),
                            al_sym("i64"),
                            sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16}))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("kw"), int64_t{3}), int64_t{1}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("call"), "rt_w1d_eq_self_fast", al_sym("kw")),
                              int64_t{0}
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vw"), int64_t{3}), int64_t{1}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("call"), "rt_w1d_eq_self_fast", al_sym("vw")),
                              int64_t{0}
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("r"),
                            al_sym("i64"),
                            sexp(al_sym("call"), "rt_w1d_hnode_no_nan", al_sym("el1"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                          sexp(al_sym("ret"), int64_t{0})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("r"), int64_t{2}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_has_nan_eq", al_sym("ew1")), int64_t{0}),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("und"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{1}), int64_t{0}),
            sexp(al_sym("ret"), int64_t{2})
          ),
          sexp(al_sym("call-void"), "rt_err_depth"),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_eq_sb",
      sexp(
        sexp(al_sym("hn1"), al_sym("val")),
        sexp(al_sym("hn2"), al_sym("val")),
        sexp(al_sym("rem"), al_sym("i64")),
        sexp(al_sym("slim"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("val->i64"), al_sym("hn1")),
          sexp(al_sym("val->i64"), al_sym("hn2"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1d_hnode_no_nan_sb", al_sym("hn1"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("r"), int64_t{2}),
            sexp(al_sym("ret"), al_sym("r"))
          ),
          sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", sexp(al_sym("val->i64"), al_sym("hn1")))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p1"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn1")), int64_t{5})
            )
          ),
          sexp(
            al_sym("p2"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn2")), int64_t{5})
            )
          ),
          sexp(
            al_sym("bm1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p1"), int64_t{8})
          ),
          sexp(
            al_sym("bm2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p2"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("bm1"), al_sym("bm2")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm1"), int64_t{32}), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_hnode_eq_coll",
            al_sym("hn1"),
            al_sym("hn2"),
            al_sym("rem"),
            al_sym("slim"),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ns"),
              al_sym("i64"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p1"), int64_t{0}),
                    int64_t{8}
                  ),
                  int64_t{16}
                ),
                int64_t{3}
              )
            ),
            sexp(al_sym("has_same"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("und"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("el1"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn1")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("el2"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn2")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(al_sym("ew1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el1"))),
                sexp(al_sym("ew2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el2")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ew1"), al_sym("ew2")),
                sexp(al_sym("set!"), al_sym("has_same"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("t1"), al_sym("i64"), sexp(al_sym("and"), al_sym("ew1"), int64_t{7}))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("t1"), sexp(al_sym("and"), al_sym("ew2"), int64_t{7})),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("r"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("t1"), int64_t{1}),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_hnode_eq_leaf",
                            al_sym("el1"),
                            al_sym("el2"),
                            al_sym("rem"),
                            al_sym("slim")
                          ),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_hnode_eq_sb",
                            al_sym("el1"),
                            al_sym("el2"),
                            sexp(al_sym("or"), al_sym("rem"), int64_t{1}),
                            al_sym("slim")
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("r"), int64_t{2}),
                      sexp(al_sym("set!"), al_sym("und"), int64_t{1})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_same"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("ns")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("el1"),
                      al_sym("val"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn1")), int64_t{5})
                        ),
                        al_sym("j"),
                        int64_t{8},
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("el2"),
                      al_sym("val"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn2")), int64_t{5})
                        ),
                        al_sym("j"),
                        int64_t{8},
                        int64_t{16}
                      )
                    ),
                    sexp(al_sym("ew1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el1")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("ew1"), sexp(al_sym("val->i64"), al_sym("el2"))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew1"), int64_t{7}), int64_t{1}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("pp"),
                            al_sym("ptr"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew1"), int64_t{1}))
                          ),
                          sexp(
                            al_sym("kw"),
                            al_sym("i64"),
                            sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{8}))
                          ),
                          sexp(
                            al_sym("vw"),
                            al_sym("i64"),
                            sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("pp"), int64_t{16}))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("kw"), int64_t{3}), int64_t{1}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("call"), "rt_w1d_eq_self_fast", al_sym("kw")),
                              int64_t{0}
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vw"), int64_t{3}), int64_t{1}),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("call"), "rt_w1d_eq_self_fast", al_sym("vw")),
                              int64_t{0}
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("r"),
                            al_sym("i64"),
                            sexp(al_sym("call"), "rt_w1d_hnode_no_nan_sb", al_sym("el1"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                          sexp(al_sym("ret"), int64_t{0})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("r"), int64_t{2}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_has_nan_eq", al_sym("ew1")), int64_t{0}),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("und"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rem"), int64_t{1}), int64_t{0}),
            sexp(al_sym("ret"), int64_t{2})
          ),
          sexp(al_sym("call-void"), "rt_err_depth"),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  );
}

/// Part 12 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get_raw` .. `rt_b_map_has_raw` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_12() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_map_get_raw",
      sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur_w"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cur_w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
            sexp(al_sym("h"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_get_str",
              sexp(al_sym("i64->val"), al_sym("cur_w")),
              al_sym("k")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bm"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u<="),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("kw"), int64_t{1}), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("seed"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("kw"), al_sym("seed"))),
                  sexp(
                    al_sym("y"),
                    al_sym("i64"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                      int64_t{-4658895280553007687LL}
                    )
                  ),
                  sexp(
                    al_sym("z"),
                    al_sym("i64"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                      int64_t{-7723592293110705685LL}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_find_slow",
                  sexp(al_sym("i64->val"), al_sym("cur_w")),
                  al_sym("k"),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bt"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ew"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                            int64_t{8},
                            int64_t{11}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hit"),
                            al_sym("b1"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("val->i64"),
                                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                              ),
                              al_sym("kw")
                            )
                          ),
                          sexp(
                            al_sym("v"),
                            al_sym("val"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                          )
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                    sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                    sexp(
                      al_sym("set!"),
                      al_sym("bm"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{3}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("bit"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          al_sym("bt"),
                          sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                    sexp(al_sym("ret"), sexp(nullptr))
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("slot_idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("popcnt"),
                          sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("ew"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            al_sym("slot_idx"),
                            int64_t{8},
                            int64_t{11}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                        sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                        sexp(
                          al_sym("set!"),
                          al_sym("bm"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            int64_t{3}
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hit"),
                            al_sym("b1"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("val->i64"),
                                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                              ),
                              al_sym("kw")
                            )
                          ),
                          sexp(
                            al_sym("v"),
                            al_sym("val"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                          )
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("bit"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          al_sym("bt"),
                          sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_map_id_coll",
                        sexp(al_sym("i64->val"), al_sym("cur_w")),
                        al_sym("kw"),
                        int64_t{1}
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("slot_idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("popcnt"),
                          sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("ew"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            al_sym("slot_idx"),
                            int64_t{8},
                            int64_t{11}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hit"),
                            al_sym("b1"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("val->i64"),
                                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                              ),
                              al_sym("kw")
                            )
                          ),
                          sexp(
                            al_sym("v"),
                            al_sym("val"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                          )
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                    sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                    sexp(
                      al_sym("set!"),
                      al_sym("bm"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_map_has_raw",
      sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur_w"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cur_w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
            sexp(al_sym("h"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_map_has_str",
              sexp(al_sym("i64->val"), al_sym("cur_w")),
              al_sym("k")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bm"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u<="),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("kw"), int64_t{1}), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("seed"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("kw"), al_sym("seed"))),
                  sexp(
                    al_sym("y"),
                    al_sym("i64"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                      int64_t{-4658895280553007687LL}
                    )
                  ),
                  sexp(
                    al_sym("z"),
                    al_sym("i64"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                      int64_t{-7723592293110705685LL}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_find_slow",
                  sexp(al_sym("i64->val"), al_sym("cur_w")),
                  al_sym("k"),
                  int64_t{2}
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bt"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ew"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                            int64_t{8},
                            int64_t{11}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("select"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("val->i64"),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                            ),
                            al_sym("kw")
                          ),
                          sexp(al_sym("true")),
                          sexp(nullptr)
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                    sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                    sexp(
                      al_sym("set!"),
                      al_sym("bm"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{3}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("bit"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          al_sym("bt"),
                          sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                    sexp(al_sym("ret"), sexp(nullptr))
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("slot_idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("popcnt"),
                          sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("ew"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            al_sym("slot_idx"),
                            int64_t{8},
                            int64_t{11}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                        sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                        sexp(
                          al_sym("set!"),
                          al_sym("bm"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            int64_t{3}
                          )
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("select"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("val->i64"),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                            ),
                            al_sym("kw")
                          ),
                          sexp(al_sym("true")),
                          sexp(nullptr)
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("bit"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          al_sym("bt"),
                          sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_map_id_coll",
                        sexp(al_sym("i64->val"), al_sym("cur_w")),
                        al_sym("kw"),
                        int64_t{2}
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("slot_idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("popcnt"),
                          sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("ew"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            al_sym("slot_idx"),
                            int64_t{8},
                            int64_t{11}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("select"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("val->i64"),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                            ),
                            al_sym("kw")
                          ),
                          sexp(al_sym("true")),
                          sexp(nullptr)
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                    sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                    sexp(
                      al_sym("set!"),
                      al_sym("bm"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    )
  );
}

/// Part 13 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_13() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_map_get",
      sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
            int64_t{6312}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
        ),
        sexp(al_sym("tailcall"), "rt_b_map_get_raw", al_sym("m"), al_sym("k"))
      )
    )
  );
}

/// Part 14 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_has` .. `rt_w1d_map_sym_find` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_14() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_map_has",
      sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("m")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5}),
            int64_t{6312}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_map_val")
        ),
        sexp(al_sym("tailcall"), "rt_b_map_has_raw", al_sym("m"), al_sym("k"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_sym_find",
      sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("symk"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("symk")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("kw"), int64_t{7}), int64_t{3}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_map_find_pair",
            al_sym("m"),
            sexp(al_sym("i64->val"), al_sym("kw"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur_w"),
              al_sym("i64"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                  int64_t{11}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cur_w"), int64_t{7}),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
              ),
              sexp(
                al_sym("bm"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ew"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{8},
                        int64_t{11}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("val->i64"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                      ),
                      al_sym("kw")
                    ),
                    sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ew"))),
                    sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                sexp(
                  al_sym("set!"),
                  al_sym("bm"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bt"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("bit"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          al_sym("bt"),
                          sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_map_id_coll",
                        sexp(al_sym("i64->val"), al_sym("cur_w")),
                        al_sym("kw"),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("slot_idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("popcnt"),
                          sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("ew"),
                        al_sym("i64"),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                            al_sym("slot_idx"),
                            int64_t{8},
                            int64_t{11}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                          ),
                          al_sym("kw")
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ew"))),
                        sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                    sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                    sexp(
                      al_sym("set!"),
                      al_sym("bm"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        int64_t{3}
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        )
      )
    )
  );
}

/// Part 15 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get_sym_raw` .. `rt_b_map_has_sym_raw` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_15() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_map_get_sym_raw",
      sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("kw"), int64_t{7}), int64_t{3}),
          sexp(
            al_sym("tailcall"),
            "rt_b_map_get_raw",
            al_sym("m"),
            sexp(al_sym("i64->val"), al_sym("kw"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur_w"),
              al_sym("i64"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                  int64_t{11}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cur_w"), int64_t{7}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
              ),
              sexp(
                al_sym("bm"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              ),
              sexp(
                al_sym("bt"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                      sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                      sexp(
                        al_sym("set!"),
                        al_sym("bm"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{3}
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("hit"),
                          al_sym("b1"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("val->i64"),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                            ),
                            al_sym("kw")
                          )
                        ),
                        sexp(
                          al_sym("v"),
                          al_sym("val"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                        )
                      ),
                      sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ew"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{8},
                        int64_t{11}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hit"),
                        al_sym("b1"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                          ),
                          al_sym("kw")
                        )
                      ),
                      sexp(
                        al_sym("v"),
                        al_sym("val"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                      )
                    ),
                    sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                sexp(
                  al_sym("set!"),
                  al_sym("bm"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_map_id_coll",
                      sexp(al_sym("i64->val"), al_sym("cur_w")),
                      al_sym("kw"),
                      int64_t{1}
                    ),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("hit"),
                          al_sym("b1"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("val->i64"),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                            ),
                            al_sym("kw")
                          )
                        ),
                        sexp(
                          al_sym("v"),
                          al_sym("val"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                        )
                      ),
                      sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                  sexp(
                    al_sym("set!"),
                    al_sym("bm"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{3}
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_map_has_sym_raw",
      sexp(sexp(al_sym("m"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("kw"), int64_t{7}), int64_t{3}),
          sexp(
            al_sym("tailcall"),
            "rt_b_map_has_raw",
            al_sym("m"),
            sexp(al_sym("i64->val"), al_sym("kw"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur_w"),
              al_sym("i64"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                  int64_t{11}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cur_w"), int64_t{7}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{13})
              ),
              sexp(
                al_sym("bm"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              ),
              sexp(
                al_sym("bt"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                      sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                      sexp(
                        al_sym("set!"),
                        al_sym("bm"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          int64_t{3}
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("select"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                          ),
                          al_sym("kw")
                        ),
                        sexp(al_sym("true")),
                        sexp(nullptr)
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ew"),
                    al_sym("i64"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{8},
                        int64_t{11}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("select"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("val->i64"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                        ),
                        al_sym("kw")
                      ),
                      sexp(al_sym("true")),
                      sexp(nullptr)
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                sexp(
                  al_sym("set!"),
                  al_sym("bm"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bit"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("bt"),
                        sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_map_id_coll",
                      sexp(al_sym("i64->val"), al_sym("cur_w")),
                      al_sym("kw"),
                      int64_t{2}
                    ),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("slot_idx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("popcnt"),
                        sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("ew"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                          al_sym("slot_idx"),
                          int64_t{8},
                          int64_t{11}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("select"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                          ),
                          al_sym("kw")
                        ),
                        sexp(al_sym("true")),
                        sexp(nullptr)
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                  sexp(
                    al_sym("set!"),
                    al_sym("bm"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{3}
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    )
  );
}

/// Part 15b of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get_id_sub` (1 non-cold sub-node continuation for inline identity-key root probes).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_15b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_map_get_id_sub",
      sexp(
        sexp(al_sym("node"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("h0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur_w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("node"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("shr"), al_sym("h0"), int64_t{5})),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_w")),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("bt"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bit"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    al_sym("bt"),
                    sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                    int64_t{4},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_id_coll",
                  sexp(al_sym("i64->val"), al_sym("cur_w")),
                  al_sym("kw"),
                  int64_t{1}
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("slot_idx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("popcnt"),
                    sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("ew"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      al_sym("slot_idx"),
                      int64_t{8},
                      int64_t{11}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                  sexp(
                    al_sym("set!"),
                    al_sym("bm"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{3}
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hit"),
                      al_sym("b1"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("val->i64"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                        ),
                        al_sym("kw")
                      )
                    ),
                    sexp(
                      al_sym("v"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ew"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                    int64_t{8},
                    int64_t{11}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hit"),
                    al_sym("b1"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("val->i64"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                      ),
                      al_sym("kw")
                    )
                  ),
                  sexp(
                    al_sym("v"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
              )
            ),
            sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
            sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
            sexp(
              al_sym("set!"),
              al_sym("bm"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bit"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    al_sym("bt"),
                    sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                    int64_t{4},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_id_coll",
                  sexp(al_sym("i64->val"), al_sym("cur_w")),
                  al_sym("kw"),
                  int64_t{1}
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("slot_idx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("popcnt"),
                    sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("ew"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      al_sym("slot_idx"),
                      int64_t{8},
                      int64_t{11}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hit"),
                      al_sym("b1"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("val->i64"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                        ),
                        al_sym("kw")
                      )
                    ),
                    sexp(
                      al_sym("v"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("select"), al_sym("hit"), al_sym("v"), sexp(nullptr)))
                )
              ),
              sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
              sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
              sexp(
                al_sym("set!"),
                al_sym("bm"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Part 15c of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get_str_sub` (1 non-cold sub-node continuation for inline short-string root probes).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_15c() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_map_get_str_sub",
      sexp(
        sexp(al_sym("node"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("h0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cur_w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("node"))),
          sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
          sexp(al_sym("h"), al_sym("i64"), sexp(al_sym("shr"), al_sym("h0"), int64_t{5})),
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_w")),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("bt"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), sexp(al_sym("trunc"), al_sym("i32"), al_sym("bm")), int64_t{-1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ew"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                      int64_t{8},
                      int64_t{11}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pkw"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_map_str_leaf_get",
                      sexp(al_sym("i64->val"), al_sym("ew")),
                      sexp(al_sym("i64->val"), al_sym("kw")),
                      al_sym("pkw")
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
              sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
              sexp(
                al_sym("set!"),
                al_sym("bm"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bit"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    al_sym("bt"),
                    sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                    int64_t{4},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_str_coll",
                  sexp(al_sym("i64->val"), al_sym("cur_w")),
                  sexp(al_sym("i64->val"), al_sym("kw")),
                  int64_t{1}
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("slot_idx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("popcnt"),
                    sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("ew"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      al_sym("slot_idx"),
                      int64_t{8},
                      int64_t{11}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
                  sexp(
                    al_sym("set!"),
                    al_sym("bm"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{3}
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pkw"),
                      al_sym("i64"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
                    sexp(al_sym("ret"), sexp(nullptr))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("kl"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                        al_sym("kl")
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("kl"), int64_t{16}),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_map_str_leaf_get",
                        sexp(al_sym("i64->val"), al_sym("ew")),
                        sexp(al_sym("i64->val"), al_sym("kw")),
                        al_sym("pkw")
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("kl"), int64_t{8}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("eq"),
                            al_sym("b1"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("or"),
                                sexp(
                                  al_sym("xor"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                    int64_t{14}
                                  ),
                                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                                ),
                                sexp(
                                  al_sym("xor"),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                    al_sym("kl"),
                                    int64_t{1},
                                    int64_t{6}
                                  ),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                                    al_sym("kl"),
                                    int64_t{1},
                                    int64_t{6}
                                  )
                                )
                              ),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("select"),
                            al_sym("eq"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15}),
                            sexp(nullptr)
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("kl"), int64_t{4}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("eq"),
                            al_sym("b1"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("or"),
                                sexp(
                                  al_sym("xor"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i32"),
                                      sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                      int64_t{14}
                                    )
                                  ),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                                  )
                                ),
                                sexp(
                                  al_sym("xor"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("loadx"),
                                      al_sym("i32"),
                                      sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                      al_sym("kl"),
                                      int64_t{1},
                                      int64_t{10}
                                    )
                                  ),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("loadx"),
                                      al_sym("i32"),
                                      sexp(al_sym("i64->ptr"), al_sym("kw")),
                                      al_sym("kl"),
                                      int64_t{1},
                                      int64_t{10}
                                    )
                                  )
                                )
                              ),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("select"),
                            al_sym("eq"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15}),
                            sexp(nullptr)
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("kl"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15})
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("d"),
                          al_sym("i64"),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                              ),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                              )
                            ),
                            sexp(
                              al_sym("or"),
                              sexp(
                                al_sym("xor"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i8"),
                                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                    al_sym("kl"),
                                    int64_t{1},
                                    int64_t{13}
                                  )
                                ),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i8"),
                                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                                    al_sym("kl"),
                                    int64_t{1},
                                    int64_t{13}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("xor"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i8"),
                                    sexp(al_sym("i64->ptr"), al_sym("pkw")),
                                    sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                    int64_t{1},
                                    int64_t{14}
                                  )
                                ),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("i8"),
                                    sexp(al_sym("i64->ptr"), al_sym("kw")),
                                    sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                                    int64_t{1},
                                    int64_t{14}
                                  )
                                )
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("select"),
                          sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{15}),
                          sexp(nullptr)
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bit"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    al_sym("bt"),
                    sexp(al_sym("and"), al_sym("h"), int64_t{31}),
                    int64_t{4},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_map_str_coll",
                  sexp(al_sym("i64->val"), al_sym("cur_w")),
                  sexp(al_sym("i64->val"), al_sym("kw")),
                  int64_t{1}
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("slot_idx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("popcnt"),
                    sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
                  )
                ),
                sexp(
                  al_sym("ew"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      al_sym("slot_idx"),
                      int64_t{8},
                      int64_t{11}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
                  sexp(al_sym("break"))
                )
              ),
              sexp(al_sym("set!"), al_sym("cur_w"), al_sym("ew")),
              sexp(al_sym("set!"), al_sym("h"), sexp(al_sym("shr"), al_sym("h"), int64_t{5})),
              sexp(
                al_sym("set!"),
                al_sym("bm"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{3}
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pkw"),
              al_sym("i64"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{7}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                int64_t{15}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("kl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                al_sym("kl")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("kl"), int64_t{16}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_str_leaf_get",
                sexp(al_sym("i64->val"), al_sym("cur_w")),
                sexp(al_sym("i64->val"), al_sym("kw")),
                al_sym("pkw")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("kl"), int64_t{8}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eq"),
                    al_sym("b1"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            int64_t{14}
                          ),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                        ),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            al_sym("kl"),
                            int64_t{1},
                            int64_t{6}
                          ),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            al_sym("kl"),
                            int64_t{1},
                            int64_t{6}
                          )
                        )
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("select"),
                    al_sym("eq"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{15}
                    ),
                    sexp(nullptr)
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("kl"), int64_t{4}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eq"),
                    al_sym("b1"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("pkw")),
                              int64_t{14}
                            )
                          ),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                          )
                        ),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("pkw")),
                              al_sym("kl"),
                              int64_t{1},
                              int64_t{10}
                            )
                          ),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("kw")),
                              al_sym("kl"),
                              int64_t{1},
                              int64_t{10}
                            )
                          )
                        )
                      ),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("select"),
                    al_sym("eq"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                      int64_t{15}
                    ),
                    sexp(nullptr)
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("kl"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{15}
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{14})
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{14})
                      )
                    ),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            al_sym("kl"),
                            int64_t{1},
                            int64_t{13}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            al_sym("kl"),
                            int64_t{1},
                            int64_t{13}
                          )
                        )
                      ),
                      sexp(
                        al_sym("xor"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("pkw")),
                            sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                            int64_t{1},
                            int64_t{14}
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("kw")),
                            sexp(al_sym("shr"), al_sym("kl"), int64_t{1}),
                            int64_t{1},
                            int64_t{14}
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("=="), al_sym("d"), int64_t{0}),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{15}
                  ),
                  sexp(nullptr)
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 16 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_put` .. `rt_w1d_map_put_root_split_do` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_part_16() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_hnode_put",
      sexp(
        sexp(al_sym("hn"), al_sym("val")),
        sexp(al_sym("h_rem"), al_sym("i64")),
        sexp(al_sym("depth"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bm"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("shr"), al_sym("bm"), int64_t{32}), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("ns"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
                  int64_t{3}
                )
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("ns")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("pr"),
                    al_sym("val"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                      ),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("pk"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                      ),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_w1d_key_eq", al_sym("pk"), al_sym("k")),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("pv"),
                        al_sym("val"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pr")), int64_t{1})
                          ),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("val->i64"), al_sym("pv")),
                        sexp(al_sym("val->i64"), al_sym("v"))
                      ),
                      sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("nhn"),
                          al_sym("val"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_hnode_replace_kv",
                            al_sym("hn"),
                            al_sym("i"),
                            al_sym("k"),
                            al_sym("v")
                          )
                        )
                      ),
                      sexp(al_sym("ret"), al_sym("nhn"), int64_t{0})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nhn"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_hnode_insert_kv",
                    al_sym("hn"),
                    al_sym("ns"),
                    int64_t{4294967296LL},
                    al_sym("k"),
                    al_sym("v")
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("bit"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32"))),
                  sexp(al_sym("and"), al_sym("h_rem"), int64_t{31}),
                  int64_t{4},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("slot_idx"),
              al_sym("i64"),
              sexp(
                al_sym("popcnt"),
                sexp(al_sym("and"), al_sym("bm"), sexp(al_sym("-"), al_sym("bit"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bm"), al_sym("bit")), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nhn"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_hnode_insert_kv",
                    al_sym("hn"),
                    al_sym("slot_idx"),
                    sexp(al_sym("or"), al_sym("bm"), al_sym("bit")),
                    al_sym("k"),
                    al_sym("v")
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hn")), int64_t{5})
                  ),
                  al_sym("slot_idx"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ew"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("nc"), al_sym("val")), sexp(al_sym("added"), al_sym("i64"))),
                sexp(
                  al_sym("call"),
                  "rt_w1d_hnode_put",
                  al_sym("el"),
                  sexp(al_sym("shr"), al_sym("h_rem"), int64_t{5}),
                  sexp(al_sym("+"), al_sym("depth"), int64_t{5}),
                  al_sym("k"),
                  al_sym("v")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("val->i64"), al_sym("nc")),
                    sexp(al_sym("val->i64"), al_sym("el"))
                  ),
                  sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nhn"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_hnode_replace",
                        al_sym("hn"),
                        al_sym("slot_idx"),
                        al_sym("nc")
                      )
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("nhn"), al_sym("added"))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("pk"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("ew")), int64_t{7})
                ),
                sexp(al_sym("pkw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pk"))),
                sexp(al_sym("kw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("k"))),
                sexp(al_sym("ktg"), al_sym("i64"), sexp(al_sym("and"), al_sym("kw"), int64_t{7})),
                sexp(al_sym("matched"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("h_old"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("have_h"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("ktg"), int64_t{3}),
                  sexp(al_sym("=="), al_sym("ktg"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("ktg"), int64_t{7})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                  sexp(al_sym("set!"), al_sym("matched"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("ktg"), int64_t{2}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("pkw"), al_sym("kw")),
                    sexp(al_sym("set!"), al_sym("matched"), int64_t{1}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pkw"), int64_t{7}), int64_t{2}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("kl"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("kw")), int64_t{6})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pkw")), int64_t{6}),
                            al_sym("kl")
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("matched"),
                            sexp(
                              al_sym("call"),
                              "rt_w1d_eq_bytes_raw",
                              sexp(al_sym("+"), al_sym("pkw"), int64_t{14}),
                              al_sym("kl"),
                              sexp(al_sym("+"), al_sym("kw"), int64_t{14}),
                              al_sym("kl")
                            )
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("matched"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_key_eq_rem",
                      al_sym("pk"),
                      al_sym("k"),
                      int64_t{1025},
                      int64_t{-1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("matched"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pv"),
                      al_sym("val"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("el"))),
                        int64_t{15}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("val->i64"), al_sym("pv")),
                      sexp(al_sym("val->i64"), al_sym("v"))
                    ),
                    sexp(al_sym("ret"), al_sym("hn"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("nhn"),
                        al_sym("val"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_hnode_replace_kv",
                          al_sym("hn"),
                          al_sym("slot_idx"),
                          al_sym("k"),
                          al_sym("v")
                        )
                      )
                    ),
                    sexp(al_sym("ret"), al_sym("nhn"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("matched"), int64_t{2}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("h_old"), sexp(al_sym("call"), "rt_val_hash", al_sym("pk"))),
                  sexp(al_sym("set!"), al_sym("have_h"), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("depth"), int64_t{64}),
                        sexp(al_sym("shr"), al_sym("h_old"), al_sym("depth")),
                        int64_t{0}
                      ),
                      al_sym("h_rem")
                    ),
                    sexp(al_sym("call-void"), "rt_err_depth")
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("npr"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("k"), al_sym("v"))
                  ),
                  sexp(
                    al_sym("pk2"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("el"))),
                      int64_t{7}
                    )
                  ),
                  sexp(al_sym("pk2w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pk2"))),
                  sexp(al_sym("pk2t"), al_sym("i64"), sexp(al_sym("and"), al_sym("pk2w"), int64_t{7})),
                  sexp(al_sym("h0"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("have_h"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("h0"), al_sym("h_old")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("pk2t"), int64_t{3}),
                    sexp(
                      al_sym("set!"),
                      al_sym("h0"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("pk2w")),
                        int64_t{13}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("pk2t"), int64_t{0}),
                        sexp(al_sym("=="), al_sym("pk2t"), int64_t{7})
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("seed"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
                              int64_t{0}
                            )
                          ),
                          sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("xor"), al_sym("pk2w"), al_sym("seed"))),
                          sexp(
                            al_sym("y"),
                            al_sym("i64"),
                            sexp(
                              al_sym("*"),
                              sexp(al_sym("xor"), al_sym("x"), sexp(al_sym("shr"), al_sym("x"), int64_t{30})),
                              int64_t{-4658895280553007687LL}
                            )
                          ),
                          sexp(
                            al_sym("z"),
                            al_sym("i64"),
                            sexp(
                              al_sym("*"),
                              sexp(al_sym("xor"), al_sym("y"), sexp(al_sym("shr"), al_sym("y"), int64_t{27})),
                              int64_t{-7723592293110705685LL}
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("h0"),
                          sexp(al_sym("xor"), al_sym("z"), sexp(al_sym("shr"), al_sym("z"), int64_t{31}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("pk2t"), int64_t{2}),
                          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("h0"),
                          sexp(
                            al_sym("call"),
                            "rt_w1d_hash_bytes_raw",
                            sexp(al_sym("+"), al_sym("pk2w"), int64_t{14}),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("pk2w")),
                              int64_t{6}
                            )
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("h0"), sexp(al_sym("call"), "rt_val_hash", al_sym("pk2")))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("ndepth"), al_sym("i64"), sexp(al_sym("+"), al_sym("depth"), int64_t{5})),
                    sexp(
                      al_sym("h0_next"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("ndepth"), int64_t{64}),
                        sexp(al_sym("shr"), al_sym("h0"), al_sym("ndepth")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("sub"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_hnode_merge2",
                        al_sym("el"),
                        al_sym("npr"),
                        al_sym("h0_next"),
                        sexp(al_sym("shr"), al_sym("h_rem"), int64_t{5}),
                        al_sym("ndepth")
                      )
                    ),
                    sexp(
                      al_sym("nhn"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_hnode_replace",
                        al_sym("hn"),
                        al_sym("slot_idx"),
                        al_sym("sub")
                      )
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("nhn"), int64_t{1})
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_map_put_root_split_do",
      sexp(
        sexp(al_sym("m"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("slot_idx"), al_sym("i64")),
        sexp(al_sym("i01"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("rw"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                int64_t{11}
              )
            )
          ),
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rw")), int64_t{-5}),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u>"),
            sexp(
              al_sym("+"),
              sexp(al_sym("hp-get")),
              sexp(al_sym("+"), al_sym("totb"), int64_t{80})
            ),
            sexp(al_sym("hl-get"))
          ),
          sexp(al_sym("tailcall"), "rt_w1d_map_put_slow", al_sym("m"), al_sym("k"), al_sym("v"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
          ),
          sexp(
            al_sym("hp-set"),
            sexp(al_sym("+"), al_sym("cur"), sexp(al_sym("+"), al_sym("totb"), int64_t{80}))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{6152}),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("k")),
          sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{16}, al_sym("v")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("i0"), al_sym("i64"), sexp(al_sym("and"), al_sym("i01"), int64_t{31})),
              sexp(al_sym("i1"), al_sym("i64"), sexp(al_sym("shr"), al_sym("i01"), int64_t{8})),
              sexp(
                al_sym("bt"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_bit32")))
              ),
              sexp(
                al_sym("cbm"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("bt"), al_sym("i0"), int64_t{4}, int64_t{0})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("loadx"), al_sym("i32"), al_sym("bt"), al_sym("i1"), int64_t{4}, int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("r_src"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                      int64_t{11}
                    )
                  ),
                  int64_t{5}
                )
              ),
              sexp(
                al_sym("old_el"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("r_src")),
                  al_sym("slot_idx"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("new_pr"),
                al_sym("val"),
                sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
              )
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, int64_t{8424}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{32}, al_sym("cbm")),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("i0"), al_sym("i1")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{40}, al_sym("old_el")),
                sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{48}, al_sym("new_pr"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{40}, al_sym("new_pr")),
                sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{48}, al_sym("old_el"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("rt_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{56})),
                sexp(al_sym("mp_new"), al_sym("i64"), sexp(al_sym("+"), al_sym("rt_p"), al_sym("totb"))),
                sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp_new")))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, int64_t{6312}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("np"),
                int64_t{8},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("m"))),
                    int64_t{3}
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                al_sym("np"),
                int64_t{16},
                sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("rt_p"), int64_t{5}))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("cd"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rt_p"))),
                  sexp(al_sym("cs"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("r_src")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("totb"), int64_t{32}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("end32"), al_sym("i64"), sexp(al_sym("-"), al_sym("mp_new"), int64_t{32}))),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(al_sym("i64->ptr"), al_sym("end32")),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cs"),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{32})
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(al_sym("i64->ptr"), al_sym("end32")),
                      int64_t{16},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cs"),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{16})
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("u<"), sexp(al_sym("ptr->i64"), al_sym("cd")), al_sym("end32")),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cd"),
                        int64_t{0},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cs"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cd"),
                        int64_t{16},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("cs"),
                          int64_t{16}
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("cd"), sexp(al_sym("ptr+"), al_sym("cd"), int64_t{32})),
                      sexp(al_sym("set!"), al_sym("cs"), sexp(al_sym("ptr+"), al_sym("cs"), int64_t{32}))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("cd"),
                      int64_t{0},
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cs"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("cd"),
                      sexp(al_sym("-"), al_sym("totb"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cs"),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{16})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("rt_p")),
                al_sym("slot_idx"),
                int64_t{8},
                int64_t{16},
                sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{29}))
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("mp_new"), int64_t{5}))
              )
            )
          )
        )
      )
    )
  );
}

/// Returns the first half of the Group B persistent HAMT map routine bundle, in template order;
/// xa-air-rt-w1d-map-routines (xa_air_rt_w1_data_hamt_b.aln) appends the second half.
[[nodiscard]] AlVal xa_air_rt_w1d_hamt_a_routines() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_hamt_part_01(),
      al_list(xa_air_rt_w1d_hash_d_form()),
      xa_air_rt_w1d_hamt_part_02(),
      xa_air_rt_w1d_hamt_part_03(),
      xa_air_rt_w1d_hamt_part_04(),
      xa_air_rt_w1d_hamt_part_05(),
      xa_air_rt_w1d_hamt_part_06(),
      xa_air_rt_w1d_hamt_part_07(),
      xa_air_rt_w1d_hamt_part_08(),
      xa_air_rt_w1d_hamt_part_09(),
      xa_air_rt_w1d_hamt_part_10(),
      xa_air_rt_w1d_hamt_part_11(),
      xa_air_rt_w1d_hamt_part_11b(),
      xa_air_rt_w1d_hamt_part_11c(),
      xa_air_rt_w1d_hamt_part_12(),
      xa_air_rt_w1d_hamt_part_13(),
      xa_air_rt_w1d_hamt_part_14(),
      xa_air_rt_w1d_hamt_part_15(),
      xa_air_rt_w1d_hamt_part_15b(),
      xa_air_rt_w1d_hamt_part_15c(),
      xa_air_rt_w1d_hamt_part_16()
    )
  );
}

/// Pure 4-arg `(ext-bytes-f32-beam-search q eb meta s)` copying & FBIP in-place builtin entrypoints.
[[nodiscard]] AlVal xa_air_rt_w1d_ext_bytes_f32_beam_api() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_eb_beam_chk",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("meta"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wq"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("q"))),
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("eb"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("meta"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wq"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wq")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("wq")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("we"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{64}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wm")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{136}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i64v", al_sym("wm")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("ws")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("_base"), al_sym("i64")), sexp(al_sym("blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wm")), int64_t{3})
              ),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{3})
              ),
              sexp(
                al_sym("qlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wq")), int64_t{3})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("mlen"), int64_t{9}),
                sexp(al_sym("<"), al_sym("slen"), int64_t{4})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("mp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wm"), int64_t{11}))
                ),
                sexp(
                  al_sym("vec_off"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{0})
                ),
                sexp(
                  al_sym("dim"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{8})
                ),
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{16})
                ),
                sexp(
                  al_sym("opos"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{24})
                ),
                sexp(
                  al_sym("npos"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{32})
                ),
                sexp(
                  al_sym("e0"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{40})
                ),
                sexp(
                  al_sym("pk_off"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{48})
                ),
                sexp(
                  al_sym("su"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{56})
                ),
                sexp(
                  al_sym("ef"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{64})
                ),
                sexp(
                  al_sym("ccap"),
                  al_sym("i64"),
                  sexp(
                    al_sym("f64->i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{11})),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("vw"),
                  al_sym("i64"),
                  sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("n"), int64_t{63}), int64_t{6})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("dim"), int64_t{1}),
                  sexp(al_sym(">"), al_sym("dim"), al_sym("qlen")),
                  sexp(al_sym(">"), al_sym("dim"), int64_t{268435456}),
                  sexp(al_sym("<"), al_sym("n"), int64_t{1}),
                  sexp(al_sym(">"), al_sym("n"), int64_t{2147483647}),
                  sexp(al_sym("<"), al_sym("su"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("su"), al_sym("n")),
                  sexp(al_sym("<"), al_sym("ef"), int64_t{1}),
                  sexp(al_sym(">"), al_sym("ef"), al_sym("n")),
                  sexp(al_sym(">"), al_sym("ef"), int64_t{4096}),
                  sexp(al_sym("<"), al_sym("ccap"), int64_t{1}),
                  sexp(al_sym(">"), al_sym("ccap"), int64_t{1048576}),
                  sexp(al_sym("<"), al_sym("e0"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("e0"), int64_t{268435456}),
                  sexp(al_sym("<"), al_sym("vec_off"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("vec_off"), al_sym("blen")),
                  sexp(
                    al_sym(">"),
                    al_sym("n"),
                    sexp(
                      al_sym("udiv"),
                      sexp(al_sym("-"), al_sym("blen"), al_sym("vec_off")),
                      sexp(al_sym("shl"), al_sym("dim"), int64_t{2})
                    )
                  ),
                  sexp(al_sym("<"), al_sym("opos"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("opos"), al_sym("blen")),
                  sexp(
                    al_sym(">"),
                    sexp(al_sym("+"), al_sym("n"), int64_t{1}),
                    sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("blen"), al_sym("opos")), int64_t{4})
                  ),
                  sexp(al_sym("<"), al_sym("npos"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("npos"), al_sym("blen")),
                  sexp(
                    al_sym(">"),
                    al_sym("e0"),
                    sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("blen"), al_sym("npos")), int64_t{4})
                  ),
                  sexp(al_sym("<"), al_sym("pk_off"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("pk_off"), al_sym("blen")),
                  sexp(
                    al_sym(">"),
                    al_sym("n"),
                    sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("blen"), al_sym("pk_off")), int64_t{24})
                  ),
                  sexp(
                    al_sym(">"),
                    sexp(
                      al_sym("+"),
                      sexp(
                        al_sym("+"),
                        int64_t{4},
                        sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("ef"), al_sym("ccap")), int64_t{1})
                      ),
                      al_sym("vw")
                    ),
                    al_sym("slen")
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_ext_bytes_f32_beam_search",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("meta"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_eb_beam_chk",
            al_sym("q"),
            al_sym("eb"),
            al_sym("meta"),
            al_sym("s")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("c"), al_sym("val"), sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s")))),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("_blen"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_w1d_eb_beam_run",
                sexp(al_sym("val->i64"), al_sym("q")),
                al_sym("base"),
                sexp(al_sym("val->i64"), al_sym("meta")),
                sexp(al_sym("val->i64"), al_sym("c"))
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_ext_bytes_f32_beam_search",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("eb"), al_sym("val")),
        sexp(al_sym("meta"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_b_ext_bytes_f32_beam_search",
          al_sym("q"),
          al_sym("eb"),
          al_sym("meta"),
          al_sym("s")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_eb_beam_chk",
            al_sym("q"),
            al_sym("eb"),
            al_sym("meta"),
            al_sym("s")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("_blen"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_ext_bytes_resolve", al_sym("eb")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_eb_beam_run",
              sexp(al_sym("val->i64"), al_sym("q")),
              al_sym("base"),
              sexp(al_sym("val->i64"), al_sym("meta")),
              sexp(al_sym("val->i64"), al_sym("s"))
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("ret"), al_sym("s"))
    )
  );
}

