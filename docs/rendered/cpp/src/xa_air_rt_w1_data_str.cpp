// [Alien pure view (cpp) | 51 fns, 0 structs | 0 effectful]

#include <any>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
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
template <typename T> inline bool al_is_null(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return true; }
  else if constexpr (std::is_same_v<D, bool>) return !x;
  else if constexpr (requires { x.is_null(); }) return x.is_null();
  else if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_is_null(*x);
  else if constexpr (requires { x.has_value(); }) return !x.has_value();
  else if constexpr (std::is_pointer_v<std::remove_cv_t<std::remove_reference_t<T>>>) return x == nullptr;
  else { (void)x; return false; }
}
template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }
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
template <typename C> inline auto al_head(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.first; xs.second; }) return xs.first;
  else if constexpr (requires { xs.head; }) return xs.head;
  else if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<D, std::string>) return xs.empty() ? typename D::value_type{} : static_cast<typename D::value_type>(xs.front());
  else { (void)xs; return AlVal{}; }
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

[[nodiscard]] AlVal xa_air_rt_w1d_list_to_vec_routines();
[[nodiscard]] AlVal xa_air_rt_w1d_vecx_routines();

/// Emits a string-or-slice decode form assigning byte pointer `bvar` and length `lvar` from word `wvar`/`tvar`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_str_or_slice(auto wvar, auto tvar, auto bvar, auto lvar, auto spvar, auto bsvar, auto err) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("__t__"), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("__l__"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("__w__"), int64_t{2})),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("__b__"),
          sexp(al_sym("+"), sexp(al_sym("-"), al_sym("__w__"), int64_t{2}), int64_t{16})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("__t__"), int64_t{5}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("__w__"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            ),
            int64_t{200}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("__sp__"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("__w__"), int64_t{5}))
            ),
            sexp(
              al_sym("__bs__"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("__sp__"), int64_t{8})
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("__l__"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("__sp__"), int64_t{24})
          ),
          sexp(
            al_sym("set!"),
            al_sym("__b__"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("__bs__")), int64_t{2}),
                int64_t{16}
              ),
              sexp(al_sym("load"), al_sym("i64"), al_sym("__sp__"), int64_t{16})
            )
          )
        ),
        al_sym("__err__")
      )
    ),
    al_list(
      al_cons(al_sym("__w__"), wvar),
      al_cons(al_sym("__t__"), tvar),
      al_cons(al_sym("__b__"), bvar),
      al_cons(al_sym("__l__"), lvar),
      al_cons(al_sym("__sp__"), spvar),
      al_cons(al_sym("__bs__"), bsvar),
      al_cons(al_sym("__err__"), err)
    )
  );
}

/// Part 1 of the Group C slice/string routine bundle (`rt_slice_chk` .. `rt_b_slice_ref`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_slice_chk",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("i"), al_sym("val")),
        sexp(al_sym("j"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("i"))),
          sexp(al_sym("wj"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("j")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wj"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(al_sym("sj"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wj"), int64_t{3})),
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
            sexp(al_sym("ts"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7})),
            sexp(al_sym("slen"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{2}),
            sexp(
              al_sym("set!"),
              al_sym("slen"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ts"), int64_t{5}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{200}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("slen"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                  int64_t{24}
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("si"), int64_t{0}),
              sexp(al_sym(">"), al_sym("si"), al_sym("sj")),
              sexp(al_sym(">"), al_sym("sj"), al_sym("slen"))
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_slice_alloc_slow",
      sexp(
        sexp(al_sym("bstr"), al_sym("val")),
        sexp(al_sym("off"), al_sym("i64")),
        sexp(al_sym("slen"), al_sym("i64"))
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
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8392}),
        sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("bstr")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("off")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("slen")),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_slice",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w1"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w2"), int64_t{7}), int64_t{0})
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
            sexp(al_sym("ts"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7})),
            sexp(al_sym("bstr"), al_sym("val"), al_sym("s")),
            sexp(al_sym("off0"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("len0"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{2}),
            sexp(
              al_sym("set!"),
              al_sym("len0"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ts"), int64_t{5}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{200}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("bstr"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("off0"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("len0"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w1"), int64_t{3})),
              sexp(al_sym("ei"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w2"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                sexp(al_sym(">"), al_sym("si"), al_sym("ei")),
                sexp(al_sym(">"), al_sym("ei"), al_sym("len0"))
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{32}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("nxt"), al_sym("cur")),
                  sexp(al_sym("u<="), al_sym("nxt"), al_sym("lim"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("hp-set"), al_sym("nxt")),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{8392}),
                    sexp(al_sym("store"), al_sym("val"), al_sym("pp"), int64_t{8}, al_sym("bstr")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("pp"),
                      int64_t{16},
                      sexp(al_sym("+"), al_sym("off0"), al_sym("si"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("pp"),
                      int64_t{24},
                      sexp(al_sym("-"), al_sym("ei"), al_sym("si"))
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
                "rt_w1d_slice_alloc_slow",
                al_sym("bstr"),
                sexp(al_sym("+"), al_sym("off0"), al_sym("si")),
                sexp(al_sym("-"), al_sym("ei"), al_sym("si"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_slicep",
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
          al_sym("let"),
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
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{200}),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_slice_len",
      sexp(sexp(al_sym("sl"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sl")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_slice_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                int64_t{248}
              ),
              int64_t{200}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_slice_val")
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24}),
                int64_t{3}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_slice_ref",
      sexp(sexp(al_sym("sl"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sl"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_slice_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                int64_t{248}
              ),
              int64_t{200}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_slice_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
              ),
              sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("i"), al_sym("slen")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("slen")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("i"), al_sym("slen")),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("bstr"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                ),
                sexp(
                  al_sym("off"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                ),
                sexp(
                  al_sym("b"),
                  al_sym("i8"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("bstr"))),
                    sexp(al_sym("+"), sexp(al_sym("+"), int64_t{14}, al_sym("off")), al_sym("i"))
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), al_sym("b")), int64_t{3})
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 2 of the Group C slice/string routine bundle (`rt_b_slice_eq` .. `rt_b_slice_to_symbol`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_02() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_b_slice_eq",
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
            sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_w1d_slice_eq_full", al_sym("a"), al_sym("b"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_eq_bytes_val",
                  sexp(al_sym("+"), al_sym("wa"), int64_t{14}),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                    int64_t{8}
                  ),
                  sexp(al_sym("+"), al_sym("wb"), int64_t{14}),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                        int64_t{0}
                      ),
                      int64_t{248}
                    ),
                    int64_t{200}
                  )
                ),
                sexp(al_sym("tailcall"), "rt_w1d_slice_eq_full", al_sym("a"), al_sym("b"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("spb"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5}))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_eq_bytes_val",
                  sexp(al_sym("+"), al_sym("wa"), int64_t{14}),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
                    int64_t{8}
                  ),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("spb"), int64_t{8})),
                      int64_t{14}
                    ),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("spb"), int64_t{16})
                  ),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("spb"), int64_t{24})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{5}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                ),
                int64_t{200}
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_slice_eq_full", al_sym("a"), al_sym("b"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("spa"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wa"), int64_t{5}))
              ),
              sexp(
                al_sym("pa"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("spa"), int64_t{8})),
                    int64_t{14}
                  ),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("spa"), int64_t{16})
                )
              ),
              sexp(
                al_sym("la"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("spa"), int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                al_sym("pa"),
                al_sym("la"),
                sexp(al_sym("+"), al_sym("wb"), int64_t{14}),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{200}
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1d_slice_eq_full", al_sym("a"), al_sym("b"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("spb"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5}))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                al_sym("pa"),
                al_sym("la"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("spb"), int64_t{8})),
                    int64_t{14}
                  ),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("spb"), int64_t{16})
                ),
                sexp(al_sym("load"), al_sym("i64"), al_sym("spb"), int64_t{24})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_slice_eq_full",
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
            sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
            sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7})),
            sexp(al_sym("tb"), al_sym("i64"), sexp(al_sym("and"), al_sym("wb"), int64_t{7})),
            sexp(al_sym("ba"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("la"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("bb"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("lb"), al_sym("i64"), int64_t{0})
          ),
          al_sym("__dec_a__"),
          al_sym("__dec_b__"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("la"), int64_t{6}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ba"), al_sym("bb")),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_bytes_raw",
                  al_sym("ba"),
                  al_sym("la"),
                  al_sym("bb"),
                  al_sym("lb")
                ),
                int64_t{0}
              ),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_b_slice_to_string",
        sexp(sexp(al_sym("sl"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sl")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_slice"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{200}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_slice"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                  int64_t{24}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("slen"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("slen"), int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
                  ),
                  sexp(
                    al_sym("bstr"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                  ),
                  sexp(
                    al_sym("off"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                            int64_t{16}
                          )
                        ),
                        al_sym("off")
                      )
                    )
                  ),
                  sexp(
                    al_sym("tbl"),
                    al_sym("i64"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_byte_strs"))
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("i64->val"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("*"), al_sym("b"), int64_t{24})),
                      int64_t{2}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_str_alloc_any", al_sym("slen"))
                ),
                sexp(
                  al_sym("oo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                ),
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sl")), int64_t{5})
                  )
                ),
                sexp(
                  al_sym("bstr"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                ),
                sexp(
                  al_sym("off"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                ),
                sexp(
                  al_sym("src"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                      int64_t{16}
                    ),
                    al_sym("off")
                  )
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                sexp(al_sym("i64->ptr"), al_sym("src")),
                al_sym("slen")
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_slice_to_symbol_long",
        sexp(sexp(al_sym("sl"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("s"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_slice_to_string", al_sym("sl"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_b_string_to_symbol", al_sym("s"))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_b_slice_to_symbol",
        sexp(sexp(al_sym("sl"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sl")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_slice_val")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                  int64_t{248}
                ),
                int64_t{200}
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_slice_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("slen"), int64_t{512}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("bstr"),
                      al_sym("val"),
                      sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                    ),
                    sexp(
                      al_sym("off"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                    ),
                    sexp(
                      al_sym("src"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                          int64_t{16}
                        ),
                        al_sym("off")
                      )
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_intern_buf_ptr", al_sym("src"), al_sym("slen"))
                ),
                sexp(al_sym("tailcall"), "rt_w1d_slice_to_symbol_long", al_sym("sl"))
              )
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__dec_a__"), xa_air_rt_w1d_str_or_slice(
        al_sym("wa"),
        al_sym("ta"),
        al_sym("ba"),
        al_sym("la"),
        al_sym("sp"),
        al_sym("bs"),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )),
      al_cons(al_sym("__dec_b__"), xa_air_rt_w1d_str_or_slice(
        al_sym("wb"),
        al_sym("tb"),
        al_sym("bb"),
        al_sym("lb"),
        al_sym("sp"),
        al_sym("bs"),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ))
    )
  );
}

/// Short-span (< 16 B) overlapping word/byte equality checks for pointers `a`/`b` and length symbol `n`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_short_eq(auto n) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("__n__"), int64_t{8}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("select"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("a"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("b"), int64_t{0})
                ),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("a"),
                    sexp(al_sym("-"), al_sym("__n__"), int64_t{8})
                  ),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("b"),
                    sexp(al_sym("-"), al_sym("__n__"), int64_t{8})
                  )
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("__n__"), int64_t{4}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("select"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("a"), int64_t{0})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("b"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("a"),
                      sexp(al_sym("-"), al_sym("__n__"), int64_t{4})
                    )
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("b"),
                      sexp(al_sym("-"), al_sym("__n__"), int64_t{4})
                    )
                  )
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("__n__"), int64_t{2}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("select"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i16"), al_sym("a"), int64_t{0})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i16"), al_sym("b"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("xor"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i16"),
                      al_sym("a"),
                      sexp(al_sym("-"), al_sym("__n__"), int64_t{2})
                    )
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i16"),
                      al_sym("b"),
                      sexp(al_sym("-"), al_sym("__n__"), int64_t{2})
                    )
                  )
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("__n__"), int64_t{1}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("select"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("a"), int64_t{0})
              ),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("b"), int64_t{0})
              )
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      ),
      sexp(al_sym("ret"), sexp(al_sym("true")))
    ),
    al_list(al_cons(al_sym("__n__"), n))
  );
}

/// x86-64 >= 16 B equality forms (16..32B SSE2, >= 64B AVX2 tailcall, prefix-first 32B SSE2 loop).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_x64_16() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("n"), int64_t{32}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("select"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("vmask"),
                sexp(
                  al_sym("veq"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("a"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("b"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("vmask"),
                sexp(
                  al_sym("veq"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("a"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{16})
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("b"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{16})
                  )
                )
              )
            ),
            int64_t{65535}
          ),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym(">="), al_sym("n"), int64_t{64}),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1x_eq_bytes_avx_val",
        al_sym("a"),
        al_sym("b"),
        al_sym("n")
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("a0"), al_sym("ptr"), al_sym("a")),
        sexp(al_sym("b0"), al_sym("ptr"), al_sym("b")),
        sexp(
          al_sym("k"),
          al_sym("i64"),
          sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{5})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("vmask"),
              sexp(
                al_sym("veq"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("a"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{32})
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("b"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{32})
                )
              )
            ),
            sexp(
              al_sym("vmask"),
              sexp(
                al_sym("veq"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("a"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{16})
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("b"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{16})
                )
              )
            )
          ),
          int64_t{65535}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym(">"), al_sym("k"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("vmask"),
                sexp(
                  al_sym("veq"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("a"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("b"),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("vmask"),
                sexp(
                  al_sym("veq"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("a"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("b"),
                    int64_t{16}
                  )
                )
              )
            ),
            int64_t{65535}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("ptr+"), al_sym("a"), int64_t{32})),
        sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), int64_t{32})),
        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
      ),
      sexp(al_sym("ret"), sexp(al_sym("true")))
    )
  );
}

/// AArch64 NEON 16..32B return form and 32B/iter loop form for `a`/`b` and length `n`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_a64_parts() {
  return al_cons(sexp(
    al_sym("ret"),
    sexp(
      al_sym("select"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("vred"),
          al_sym("max"),
          sexp(
            al_sym("vadd"),
            sexp(
              al_sym("veq"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("a"),
                int64_t{0}
              ),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("b"),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("veq"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("a"),
                sexp(al_sym("-"), al_sym("n"), int64_t{16})
              ),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("b"),
                sexp(al_sym("-"), al_sym("n"), int64_t{16})
              )
            )
          )
        ),
        int64_t{-2}
      ),
      sexp(al_sym("true")),
      sexp(nullptr)
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("a0"), al_sym("ptr"), al_sym("a")),
      sexp(al_sym("b0"), al_sym("ptr"), al_sym("b")),
      sexp(
        al_sym("k"),
        al_sym("i64"),
        sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("n"), int64_t{1}), int64_t{5})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("vred"),
          al_sym("max"),
          sexp(
            al_sym("vadd"),
            sexp(
              al_sym("veq"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("a"),
                sexp(al_sym("-"), al_sym("n"), int64_t{32})
              ),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("b"),
                sexp(al_sym("-"), al_sym("n"), int64_t{32})
              )
            ),
            sexp(
              al_sym("veq"),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("a"),
                sexp(al_sym("-"), al_sym("n"), int64_t{16})
              ),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("b"),
                sexp(al_sym("-"), al_sym("n"), int64_t{16})
              )
            )
          )
        ),
        int64_t{-2}
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym(">"), al_sym("k"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("vred"),
            al_sym("max"),
            sexp(
              al_sym("vadd"),
              sexp(
                al_sym("veq"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("a"),
                  int64_t{0}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("b"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("veq"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("a"),
                  int64_t{16}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("b"),
                  int64_t{16}
                )
              )
            )
          ),
          int64_t{-2}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(al_sym("set!"), al_sym("a"), sexp(al_sym("ptr+"), al_sym("a"), int64_t{32})),
      sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), int64_t{32})),
      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
    ),
    sexp(al_sym("ret"), sexp(al_sym("true")))
  ));
}

/// Part 3 of the Group C slice/string routine bundle (`rt_str_range_eq` .. `rt_str_range_to_sym`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_03() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_str_range_eq",
        sexp(
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("i"), al_sym("val")),
          sexp(al_sym("j"), al_sym("val")),
          sexp(al_sym("other"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("i"))),
            sexp(al_sym("wj"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("j")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wj"), int64_t{7}), int64_t{0})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
              sexp(al_sym("sj"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wj"), int64_t{3})),
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
              sexp(al_sym("ts"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7})),
              sexp(al_sym("ba"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("slen"), al_sym("i64"), int64_t{0})
            ),
            al_sym("__dec_s__"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                sexp(al_sym(">"), al_sym("si"), al_sym("sj")),
                sexp(al_sym(">"), al_sym("sj"), al_sym("slen"))
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("other"))),
                sexp(al_sym("to"), al_sym("i64"), sexp(al_sym("and"), al_sym("wo"), int64_t{7})),
                sexp(al_sym("bb"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("lb"), al_sym("i64"), int64_t{0})
              ),
              al_sym("__dec_o__"),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("rlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("sj"), al_sym("si")))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("rlen"), al_sym("lb")),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("rlen"), int64_t{6}))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("pa"), al_sym("i64"), sexp(al_sym("+"), al_sym("ba"), al_sym("si")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("pa"), al_sym("bb")),
                    sexp(al_sym("ret"), sexp(al_sym("true")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("rlen"), int64_t{16}),
                    al_sym("__short_eq__")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_eq_bytes_raw",
                          al_sym("pa"),
                          al_sym("rlen"),
                          al_sym("bb"),
                          al_sym("lb")
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("true")),
                      sexp(nullptr)
                    )
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_str_range_to_str",
        sexp(
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("i"), al_sym("val")),
          sexp(al_sym("j"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("i"))),
            sexp(al_sym("wj"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("j")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wj"), int64_t{7}), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
              sexp(al_sym("sj"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wj"), int64_t{3})),
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
              sexp(al_sym("ts"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7})),
              sexp(al_sym("slen"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("is_slice"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ts"), int64_t{2}),
              sexp(
                al_sym("set!"),
                al_sym("slen"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("ts"), int64_t{5}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                        int64_t{0}
                      ),
                      int64_t{248}
                    ),
                    int64_t{200}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("slen"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                      int64_t{24}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("is_slice"), int64_t{1})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_err_not_str"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                sexp(al_sym(">"), al_sym("si"), al_sym("sj")),
                sexp(al_sym(">"), al_sym("sj"), al_sym("slen"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("rlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("sj"), al_sym("si")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rlen"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_str_alloc_any", al_sym("rlen"))
                  ),
                  sexp(
                    al_sym("oo"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                  ),
                  sexp(al_sym("src"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("is_slice"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("src"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                      sexp(al_sym("+"), int64_t{16}, al_sym("si"))
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("sp"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{5})
                        )
                      ),
                      sexp(
                        al_sym("bstr"),
                        al_sym("val"),
                        sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                      ),
                      sexp(
                        al_sym("off"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("src"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                          sexp(al_sym("+"), int64_t{16}, al_sym("off"))
                        ),
                        al_sym("si")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                  sexp(al_sym("i64->ptr"), al_sym("src")),
                  al_sym("rlen")
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_str_range_to_sym_long",
        sexp(
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("i"), al_sym("val")),
          sexp(al_sym("j"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tmp"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_str_range_to_str", al_sym("s"), al_sym("i"), al_sym("j"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_b_string_to_symbol", al_sym("tmp"))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_str_range_to_sym",
        sexp(
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("i"), al_sym("val")),
          sexp(al_sym("j"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("i"))),
            sexp(al_sym("wj"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("j")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wj"), int64_t{7}), int64_t{0})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
              sexp(al_sym("sj"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wj"), int64_t{3})),
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
              sexp(al_sym("ts"), al_sym("i64"), sexp(al_sym("and"), al_sym("ws"), int64_t{7}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ts"), int64_t{2}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("slen"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("si"), al_sym("sj")),
                    sexp(al_sym(">"), al_sym("sj"), al_sym("slen"))
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("rlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("sj"), al_sym("si")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("rlen"), int64_t{512}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_intern_buf_ptr",
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}), al_sym("si")),
                      al_sym("rlen")
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_str_range_to_sym_long",
                      al_sym("s"),
                      al_sym("i"),
                      al_sym("j")
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ts"), int64_t{5}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  ),
                  int64_t{200}
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{5}))
                  ),
                  sexp(
                    al_sym("slen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("si"), al_sym("sj")),
                    sexp(al_sym(">"), al_sym("sj"), al_sym("slen"))
                  ),
                  sexp(al_sym("tailcall"), "rt_prim_oob_val")
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("rlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("sj"), al_sym("si")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("rlen"), int64_t{512}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("bstr"),
                          al_sym("val"),
                          sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
                        ),
                        sexp(
                          al_sym("off"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                        )
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_intern_buf_ptr",
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bstr")), int64_t{2}),
                            sexp(al_sym("+"), int64_t{16}, al_sym("off"))
                          ),
                          al_sym("si")
                        ),
                        al_sym("rlen")
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_str_range_to_sym_long",
                      al_sym("s"),
                      al_sym("i"),
                      al_sym("j")
                    )
                  )
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__dec_s__"), xa_air_rt_w1d_str_or_slice(
        al_sym("ws"),
        al_sym("ts"),
        al_sym("ba"),
        al_sym("slen"),
        al_sym("sp"),
        al_sym("bstr"),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
      )),
      al_cons(al_sym("__dec_o__"), xa_air_rt_w1d_str_or_slice(
        al_sym("wo"),
        al_sym("to"),
        al_sym("bb"),
        al_sym("lb"),
        al_sym("sp2"),
        al_sym("bstr2"),
        sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
      )),
      al_cons(al_sym("__short_eq__"), al_cons(al_sym("let"), al_cons(sexp(
        sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
        sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bb")))
      ), xa_air_rt_w1d_short_eq(al_sym("rlen")))))
    )
  );
}

/// Part 4a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_b_string_eq_at`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_04a() {
  const auto a64 = xa_air_rt_w1d_eq_a64_parts();
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_b_string_eq_at",
        sexp(
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("idx"), al_sym("val")),
          sexp(al_sym("sub"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
            sexp(al_sym("wsub"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sub"))),
            sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("xor"), al_sym("ws"), int64_t{2}),
                      sexp(al_sym("xor"), al_sym("wsub"), int64_t{2})
                    ),
                    al_sym("wi")
                  ),
                  int64_t{7}
                ),
                int64_t{0}
              ),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_string_eq_at_full",
              al_sym("s"),
              al_sym("idx"),
              al_sym("sub")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              ),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("wsub")),
                  int64_t{6}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("slen"), al_sym("n")),
                sexp(al_sym("u>"), al_sym("i"), sexp(al_sym("-"), al_sym("slen"), al_sym("n")))
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("a"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("ws"), sexp(al_sym("+"), al_sym("i"), int64_t{14}))
                  )
                ),
                sexp(
                  al_sym("b"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wsub"), int64_t{14}))
                )
              ),
              sexp(al_sym("if"), sexp(al_sym("<"), al_sym("n"), int64_t{16}), al_sym("__short_eq__")),
              sexp(al_sym("impl"), al_sym("__x64__"), al_sym("__a64__")),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                sexp(al_sym("+"), al_sym("ws"), sexp(al_sym("+"), al_sym("i"), int64_t{14})),
                al_sym("n"),
                sexp(al_sym("+"), al_sym("wsub"), int64_t{14}),
                al_sym("n")
              )
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__short_eq__"), al_cons(al_sym("progn"), xa_air_rt_w1d_short_eq(al_sym("n")))),
      al_cons(al_sym("__x64__"), al_cons(al_sym("x86-64"), xa_air_rt_w1d_eq_x64_16())),
      al_cons(al_sym("__a64__"), al_list(
        al_sym("aarch64"),
        al_list(al_sym("if"), sexp(al_sym("<="), al_sym("n"), int64_t{32}), al_head(a64)),
        al_tail(a64)
      ))
    )
  );
}

/// Part 4b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_w1d_eq_bytes_val`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_04b() {
  const auto a64 = xa_air_rt_w1d_eq_a64_parts();
  const auto short_ = al_cons(al_sym("let"), al_cons(sexp(
    sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
    sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb")))
  ), xa_air_rt_w1d_short_eq(al_sym("n"))));
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_bytes_val",
        sexp(
          sexp(al_sym("pa"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64")),
          sexp(al_sym("pb"), al_sym("i64")),
          sexp(al_sym("lb"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("x86-64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("n"), al_sym("lb")),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pa"), al_sym("pb")),
              sexp(al_sym("ret"), sexp(al_sym("true")))
            ),
            sexp(al_sym("if"), sexp(al_sym(">="), al_sym("n"), int64_t{16}), al_sym("__x64_let__")),
            al_sym("__short_eq__")
          ),
          sexp(
            al_sym("aarch64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("n"), al_sym("lb")),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pa"), al_sym("pb")),
              sexp(al_sym("ret"), sexp(al_sym("true")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("n"), int64_t{16}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
                  sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb")))
                ),
                sexp(al_sym("if"), sexp(al_sym(">="), al_sym("n"), int64_t{32}), al_sym("__a64_32__")),
                al_sym("__a64_16__")
              )
            ),
            al_sym("__short_eq__")
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_eq_bytes_raw",
                    al_sym("pa"),
                    al_sym("n"),
                    al_sym("pb"),
                    al_sym("lb")
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("true")),
                sexp(nullptr)
              )
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__short_eq__"), short_),
      al_cons(al_sym("__x64_let__"), al_cons(al_sym("let"), al_cons(sexp(
        sexp(al_sym("a"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pa"))),
        sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pb")))
      ), xa_air_rt_w1d_eq_x64_16()))),
      al_cons(al_sym("__a64_32__"), al_tail(a64)),
      al_cons(al_sym("__a64_16__"), al_head(a64))
    )
  );
}

/// Part 5 of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_w1d_string_eq_at_full` .. `rt_w1d_sfind_verify_resume` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_string_eq_at_full",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("sub"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("wsub"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sub"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wsub"), int64_t{7}), int64_t{2})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ti"), al_sym("i64"), sexp(al_sym("and"), al_sym("wi"), int64_t{7}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ti"), int64_t{6}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ti"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_num"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("sublen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wsub"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("i"), int64_t{0}),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("i"), al_sym("sublen")), al_sym("slen"))
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("sublen"), int64_t{6}))
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_bytes_raw",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("-"), al_sym("ws"), int64_t{2}), int64_t{16}),
                    al_sym("i")
                  ),
                  al_sym("sublen"),
                  sexp(al_sym("+"), sexp(al_sym("-"), al_sym("wsub"), int64_t{2}), int64_t{16}),
                  al_sym("sublen")
                ),
                int64_t{0}
              ),
              sexp(al_sym("true")),
              sexp(nullptr)
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_string_find_sb",
      sexp(
        sexp(al_sym("hay"), al_sym("val")),
        sexp(al_sym("needle"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hay"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("needle"))),
          sexp(
            al_sym("hlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wh")), int64_t{6})
          ),
          sexp(
            al_sym("nlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wn")), int64_t{6})
          ),
          sexp(
            al_sym("si"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("start")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("si"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("si"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("nlen"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("si"), al_sym("hlen")),
                sexp(al_sym("i64->val"), int64_t{-8}),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("si"), int64_t{3}))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("hlen"), al_sym("nlen")))),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("si"), al_sym("lim")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("wn")), int64_t{14})
                )
              ),
              sexp(al_sym("pos"), al_sym("i64"), al_sym("si"))
            ),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), al_sym("pos"), al_sym("lim")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hp1"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hay")), int64_t{14})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("hp1"), al_sym("pos"))
                    ),
                    al_sym("c0")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pos"), int64_t{63}), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("k"), al_sym("i64"), int64_t{1}),
                      sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("k"), al_sym("nlen")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("k"), int64_t{63}), int64_t{0}),
                        sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hp2"),
                            al_sym("ptr"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("hay")), int64_t{14})
                            )
                          ),
                          sexp(
                            al_sym("np2"),
                            al_sym("ptr"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("needle")), int64_t{14})
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                al_sym("hp2"),
                                sexp(al_sym("+"), al_sym("pos"), al_sym("k"))
                              )
                            ),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("np2"), al_sym("k"))
                            )
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                            sexp(al_sym("break"))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sfind_tail",
      sexp(
        sexp(al_sym("hp"), al_sym("ptr")),
        sexp(al_sym("np"), al_sym("ptr")),
        sexp(al_sym("si"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64")),
        sexp(al_sym("nlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("li"), al_sym("i64"), sexp(al_sym("-"), al_sym("nlen"), int64_t{1})),
          sexp(
            al_sym("c0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
            )
          ),
          sexp(
            al_sym("clast"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("np"), al_sym("li"))
            )
          ),
          sexp(al_sym("pos"), al_sym("i64"), al_sym("si"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), al_sym("pos"), al_sym("lim")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("hp"), al_sym("pos"))
                ),
                al_sym("c0")
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    al_sym("hp"),
                    sexp(al_sym("+"), al_sym("pos"), al_sym("li"))
                  )
                ),
                al_sym("clast")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("li"), int64_t{1}),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sfind_verify_resume",
                al_sym("hp"),
                al_sym("np"),
                al_sym("pos"),
                al_sym("lim"),
                sexp(al_sym("+"), al_sym("li"), int64_t{1}),
                int64_t{1},
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sfind_verify_resume",
      sexp(
        sexp(al_sym("hp"), al_sym("ptr")),
        sexp(al_sym("np"), al_sym("ptr")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64")),
        sexp(al_sym("nlen"), al_sym("i64")),
        sexp(al_sym("m_in"), al_sym("i64")),
        sexp(al_sym("step"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("last_idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("nlen"), int64_t{1})),
          sexp(al_sym("mm"), al_sym("i64"), al_sym("m_in"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("mm"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cand"),
                al_sym("ptr"),
                sexp(
                  al_sym("ptr+"),
                  al_sym("hp"),
                  sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("mm")))
                )
              ),
              sexp(al_sym("j"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{8}), al_sym("last_idx")),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cand"), al_sym("j")),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("np"), al_sym("j"))
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{4}), al_sym("last_idx")),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("cand"), al_sym("j"))
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("np"), al_sym("j"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{4}))
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("j"), al_sym("last_idx")),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("cand"), al_sym("j"))
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("np"), al_sym("j"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("j"), al_sym("last_idx")),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("ptr->i64"), al_sym("cand")),
                      sexp(al_sym("ptr->i64"), al_sym("hp"))
                    ),
                    int64_t{3}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("mm"),
            sexp(al_sym("and"), al_sym("mm"), sexp(al_sym("-"), al_sym("mm"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("pos"), al_sym("step")))),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nxt"), al_sym("lim")),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("lim"), al_sym("nxt")))),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("span"), int64_t{31}),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_sfind_avx2",
                    al_sym("hp"),
                    al_sym("np"),
                    al_sym("nxt"),
                    al_sym("lim"),
                    al_sym("nlen")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("span"), int64_t{15}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_sfind_sse2",
                    al_sym("hp"),
                    al_sym("np"),
                    al_sym("nxt"),
                    al_sym("lim"),
                    al_sym("nlen")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("span"), int64_t{7}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_sfind_tail8",
                    al_sym("hp"),
                    al_sym("np"),
                    al_sym("nxt"),
                    al_sym("lim"),
                    al_sym("nlen")
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_sfind_tail",
                  al_sym("hp"),
                  al_sym("np"),
                  al_sym("nxt"),
                  al_sym("lim"),
                  al_sym("nlen")
                )
              ),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("span"), int64_t{15}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_sfind_neon",
                    al_sym("hp"),
                    al_sym("np"),
                    al_sym("nxt"),
                    al_sym("lim"),
                    al_sym("nlen")
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("span"), int64_t{7}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_sfind_tail8",
                    al_sym("hp"),
                    al_sym("np"),
                    al_sym("nxt"),
                    al_sym("lim"),
                    al_sym("nlen")
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_sfind_tail",
                  al_sym("hp"),
                  al_sym("np"),
                  al_sym("nxt"),
                  al_sym("lim"),
                  al_sym("nlen")
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_sfind_tail",
                  al_sym("hp"),
                  al_sym("np"),
                  al_sym("nxt"),
                  al_sym("lim"),
                  al_sym("nlen")
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 6a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_w1d_sfind_sse2` (moved `rt_w1d_sfind_tail8` to xa-air-rt-w1d-poly-part-20 to keep shard LOC < 3000).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_06a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sfind_sse2",
      sexp(
        sexp(al_sym("hp"), al_sym("ptr")),
        sexp(al_sym("np"), al_sym("ptr")),
        sexp(al_sym("si"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64")),
        sexp(al_sym("nlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("lim"), al_sym("si")), int64_t{15}),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), sexp(al_sym("-"), al_sym("lim"), al_sym("si")), int64_t{7}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sfind_tail8",
                al_sym("hp"),
                al_sym("np"),
                al_sym("si"),
                al_sym("lim"),
                al_sym("nlen")
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sfind_tail",
                al_sym("hp"),
                al_sym("np"),
                al_sym("si"),
                al_sym("lim"),
                al_sym("nlen")
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur0"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("hp"), al_sym("si"))),
              sexp(
                al_sym("cur1"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("cur0"), sexp(al_sym("-"), al_sym("nlen"), int64_t{1}))
              ),
              sexp(
                al_sym("end16"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("ptr->i64"), al_sym("hp")),
                  sexp(al_sym("-"), al_sym("lim"), int64_t{15})
                )
              ),
              sexp(
                al_sym("vc0"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vbcast"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("vcl"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vbcast"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      al_sym("np"),
                      sexp(al_sym("-"), al_sym("nlen"), int64_t{1})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u<="),
                sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("cur0")), int64_t{16}),
                al_sym("end16")
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("end32"), al_sym("i64"), sexp(al_sym("-"), al_sym("end16"), int64_t{16}))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u<="), sexp(al_sym("ptr->i64"), al_sym("cur0")), al_sym("end32")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("m0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("cur0"),
                                int64_t{0}
                              ),
                              al_sym("vc0")
                            )
                          ),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("cur1"),
                                int64_t{0}
                              ),
                              al_sym("vcl")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("m1"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("cur0"),
                                int64_t{16}
                              ),
                              al_sym("vc0")
                            )
                          ),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("cur1"),
                                int64_t{16}
                              ),
                              al_sym("vcl")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("m"),
                        al_sym("i64"),
                        sexp(al_sym("or"), al_sym("m0"), sexp(al_sym("shl"), al_sym("m1"), int64_t{16}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("pos"),
                            al_sym("i64"),
                            sexp(
                              al_sym("-"),
                              sexp(al_sym("ptr->i64"), al_sym("cur0")),
                              sexp(al_sym("ptr->i64"), al_sym("hp"))
                            )
                          ),
                          sexp(
                            al_sym("nl"),
                            al_sym("i64"),
                            sexp(
                              al_sym("+"),
                              sexp(
                                al_sym("-"),
                                sexp(al_sym("ptr->i64"), al_sym("cur1")),
                                sexp(al_sym("ptr->i64"), al_sym("cur0"))
                              ),
                              int64_t{1}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                                int64_t{3}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("tailcall"),
                          "rt_w1d_sfind_verify_resume",
                          al_sym("hp"),
                          al_sym("np"),
                          al_sym("pos"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), al_sym("end32"), sexp(al_sym("ptr->i64"), al_sym("hp"))),
                            int64_t{31}
                          ),
                          al_sym("nl"),
                          al_sym("m"),
                          int64_t{32}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur0"), sexp(al_sym("ptr+"), al_sym("cur0"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("cur1"), sexp(al_sym("ptr+"), al_sym("cur1"), int64_t{32}))
                ),
                sexp(al_sym("set!"), al_sym("end16"), sexp(al_sym("+"), al_sym("end32"), int64_t{16}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), sexp(al_sym("ptr->i64"), al_sym("cur0")), al_sym("end16")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("cur0"),
                            int64_t{0}
                          ),
                          al_sym("vc0")
                        )
                      ),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("cur1"),
                            int64_t{0}
                          ),
                          al_sym("vcl")
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("pos"),
                        al_sym("i64"),
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("ptr->i64"), al_sym("cur0")),
                          sexp(al_sym("ptr->i64"), al_sym("hp"))
                        )
                      ),
                      sexp(
                        al_sym("nl"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          sexp(
                            al_sym("-"),
                            sexp(al_sym("ptr->i64"), al_sym("cur1")),
                            sexp(al_sym("ptr->i64"), al_sym("cur0"))
                          ),
                          int64_t{1}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_sfind_verify_resume",
                      al_sym("hp"),
                      al_sym("np"),
                      al_sym("pos"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), al_sym("end16"), sexp(al_sym("ptr->i64"), al_sym("hp"))),
                        int64_t{15}
                      ),
                      al_sym("nl"),
                      al_sym("m"),
                      int64_t{16}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur0"), sexp(al_sym("ptr+"), al_sym("cur0"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("cur1"), sexp(al_sym("ptr+"), al_sym("cur1"), int64_t{16}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pos"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("ptr->i64"), al_sym("cur0")),
                    sexp(al_sym("ptr->i64"), al_sym("hp"))
                  )
                ),
                sexp(
                  al_sym("last"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("end16"), sexp(al_sym("ptr->i64"), al_sym("hp")))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("pos"), sexp(al_sym("+"), al_sym("last"), int64_t{15})),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("nl"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("ptr->i64"), al_sym("cur1")),
                          sexp(al_sym("ptr->i64"), al_sym("cur0"))
                        ),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("hm"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                      )
                    ),
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("hp"),
                                al_sym("last")
                              ),
                              al_sym("vc0")
                            )
                          ),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("hp"),
                                sexp(al_sym("+"), al_sym("last"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}))
                              ),
                              al_sym("vcl")
                            )
                          )
                        ),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("hm"),
                          sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("fix-word"),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                              int64_t{3}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_sfind_verify_resume",
                        al_sym("hp"),
                        al_sym("np"),
                        al_sym("last"),
                        sexp(al_sym("+"), al_sym("last"), int64_t{15}),
                        al_sym("nl"),
                        al_sym("m"),
                        int64_t{16}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_sfind_tail",
            al_sym("hp"),
            al_sym("np"),
            al_sym("si"),
            al_sym("lim"),
            al_sym("nlen")
          )
        )
      )
    )
  );
}

/// Part 6b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
/// `rt_w1d_sfind_avx2` .. `rt_w1d_sfind_swar` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_06b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sfind_avx2",
      sexp(
        sexp(al_sym("hp"), al_sym("ptr")),
        sexp(al_sym("np"), al_sym("ptr")),
        sexp(al_sym("si"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64")),
        sexp(al_sym("nlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur0"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("hp"), al_sym("si"))),
              sexp(
                al_sym("cur1"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("cur0"), sexp(al_sym("-"), al_sym("nlen"), int64_t{1}))
              ),
              sexp(
                al_sym("end32"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("ptr->i64"), al_sym("hp")),
                  sexp(al_sym("-"), al_sym("lim"), int64_t{31})
                )
              ),
              sexp(
                al_sym("vc0"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(
                  al_sym("vbcast"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("vcl"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                sexp(
                  al_sym("vbcast"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      al_sym("np"),
                      sexp(al_sym("-"), al_sym("nlen"), int64_t{1})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<="), sexp(al_sym("ptr->i64"), al_sym("cur0")), al_sym("end32")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                            al_sym("cur0"),
                            int64_t{0}
                          ),
                          al_sym("vc0")
                        )
                      ),
                      sexp(
                        al_sym("vmask"),
                        sexp(
                          al_sym("veq"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                            al_sym("cur1"),
                            int64_t{0}
                          ),
                          al_sym("vcl")
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("vzeroupper")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pos"),
                          al_sym("i64"),
                          sexp(
                            al_sym("-"),
                            sexp(al_sym("ptr->i64"), al_sym("cur0")),
                            sexp(al_sym("ptr->i64"), al_sym("hp"))
                          )
                        ),
                        sexp(
                          al_sym("nl"),
                          al_sym("i64"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("-"),
                              sexp(al_sym("ptr->i64"), al_sym("cur1")),
                              sexp(al_sym("ptr->i64"), al_sym("cur0"))
                            ),
                            int64_t{1}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("fix-word"),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                              int64_t{3}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_sfind_verify_resume",
                        al_sym("hp"),
                        al_sym("np"),
                        al_sym("pos"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), al_sym("end32"), sexp(al_sym("ptr->i64"), al_sym("hp"))),
                          int64_t{31}
                        ),
                        al_sym("nl"),
                        al_sym("m"),
                        int64_t{32}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur0"), sexp(al_sym("ptr+"), al_sym("cur0"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cur1"), sexp(al_sym("ptr+"), al_sym("cur1"), int64_t{32}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pos"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("ptr->i64"), al_sym("cur0")),
                    sexp(al_sym("ptr->i64"), al_sym("hp"))
                  )
                ),
                sexp(
                  al_sym("last"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("end32"), sexp(al_sym("ptr->i64"), al_sym("hp")))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("pos"), sexp(al_sym("+"), al_sym("last"), int64_t{31})),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("nl"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("ptr->i64"), al_sym("cur1")),
                          sexp(al_sym("ptr->i64"), al_sym("cur0"))
                        ),
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("hm"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                      )
                    ),
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("hp"),
                                al_sym("last")
                              ),
                              al_sym("vc0")
                            )
                          ),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{32}),
                                al_sym("hp"),
                                sexp(al_sym("+"), al_sym("last"), sexp(al_sym("-"), al_sym("nl"), int64_t{1}))
                              ),
                              al_sym("vcl")
                            )
                          )
                        ),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("hm"),
                          sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("vzeroupper")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("fix-word"),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                              int64_t{3}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1d_sfind_verify_resume",
                        al_sym("hp"),
                        al_sym("np"),
                        al_sym("last"),
                        sexp(al_sym("+"), al_sym("last"), int64_t{31}),
                        al_sym("nl"),
                        al_sym("m"),
                        int64_t{32}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("vzeroupper")),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_sfind_tail",
            al_sym("hp"),
            al_sym("np"),
            al_sym("si"),
            al_sym("lim"),
            al_sym("nlen")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sfind_neon",
      sexp(
        sexp(al_sym("hp"), al_sym("ptr")),
        sexp(al_sym("np"), al_sym("ptr")),
        sexp(al_sym("si"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64")),
        sexp(al_sym("nlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("lim"), al_sym("si")), int64_t{15}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_sfind_tail",
              al_sym("hp"),
              al_sym("np"),
              al_sym("si"),
              al_sym("lim"),
              al_sym("nlen")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("cur0"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("hp"), al_sym("si"))),
              sexp(
                al_sym("cur1"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("cur0"), sexp(al_sym("-"), al_sym("nlen"), int64_t{1}))
              ),
              sexp(
                al_sym("end0"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("ptr->i64"), al_sym("hp")),
                  sexp(al_sym("-"), al_sym("lim"), int64_t{15})
                )
              ),
              sexp(
                al_sym("vc0"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vbcast"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("vcl"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                sexp(
                  al_sym("vbcast"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      al_sym("np"),
                      sexp(al_sym("-"), al_sym("nlen"), int64_t{1})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<="), sexp(al_sym("ptr->i64"), al_sym("cur0")), al_sym("end0")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("e0"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("veq"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("cur0"),
                        int64_t{0}
                      ),
                      al_sym("vc0")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("vred"), al_sym("min"), al_sym("e0")), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("m"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("vmask"), al_sym("e0")),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("cur1"),
                                int64_t{0}
                              ),
                              al_sym("vcl")
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("pos"),
                            al_sym("i64"),
                            sexp(
                              al_sym("-"),
                              sexp(al_sym("ptr->i64"), al_sym("cur0")),
                              sexp(al_sym("ptr->i64"), al_sym("hp"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("nlen"), int64_t{2}),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("fix-word"),
                              sexp(
                                al_sym("shl"),
                                sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                                int64_t{3}
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("tailcall"),
                          "rt_w1d_sfind_verify_resume",
                          al_sym("hp"),
                          al_sym("np"),
                          al_sym("pos"),
                          al_sym("lim"),
                          al_sym("nlen"),
                          al_sym("m"),
                          int64_t{16}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("cur0"), sexp(al_sym("ptr+"), al_sym("cur0"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("cur1"), sexp(al_sym("ptr+"), al_sym("cur1"), int64_t{16}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("pos"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("ptr->i64"), al_sym("cur0")),
                    sexp(al_sym("ptr->i64"), al_sym("hp"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("pos"), al_sym("lim")),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sfind_tail",
                al_sym("hp"),
                al_sym("np"),
                al_sym("pos"),
                al_sym("lim"),
                al_sym("nlen")
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_sfind_tail",
            al_sym("hp"),
            al_sym("np"),
            al_sym("si"),
            al_sym("lim"),
            al_sym("nlen")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sfind_swar",
      sexp(
        sexp(al_sym("hp"), al_sym("ptr")),
        sexp(al_sym("np"), al_sym("ptr")),
        sexp(al_sym("si"), al_sym("i64")),
        sexp(al_sym("lim"), al_sym("i64")),
        sexp(al_sym("nlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("last_idx"), al_sym("i64"), sexp(al_sym("-"), al_sym("nlen"), int64_t{1})),
          sexp(
            al_sym("c0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
            )
          ),
          sexp(
            al_sym("clast"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("np"), al_sym("last_idx"))
            )
          ),
          sexp(al_sym("ones"), al_sym("i64"), int64_t{72340172838076673LL}),
          sexp(al_sym("highs"), al_sym("i64"), int64_t{-9187201950435737472LL}),
          sexp(al_sym("pat0"), al_sym("i64"), sexp(al_sym("*"), al_sym("c0"), al_sym("ones"))),
          sexp(al_sym("patl"), al_sym("i64"), sexp(al_sym("*"), al_sym("clast"), al_sym("ones"))),
          sexp(al_sym("swar_lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("lim"), int64_t{7})),
          sexp(al_sym("pos"), al_sym("i64"), al_sym("si"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), al_sym("pos"), al_sym("swar_lim")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x0"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), al_sym("pos")),
                  al_sym("pat0")
                )
              ),
              sexp(
                al_sym("hz0"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("-"), al_sym("x0"), al_sym("ones")),
                    sexp(al_sym("xor"), al_sym("x0"), int64_t{-1})
                  ),
                  al_sym("highs")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("hz0"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("hp"),
                        sexp(al_sym("+"), al_sym("pos"), al_sym("last_idx"))
                      ),
                      al_sym("patl")
                    )
                  ),
                  sexp(
                    al_sym("hz"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      al_sym("hz0"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("-"), al_sym("x1"), al_sym("ones")),
                          sexp(al_sym("xor"), al_sym("x1"), int64_t{-1})
                        ),
                        al_sym("highs")
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("hz"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("off"),
                        al_sym("i64"),
                        sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hz")), int64_t{3})
                      ),
                      sexp(al_sym("cand"), al_sym("i64"), sexp(al_sym("+"), al_sym("pos"), al_sym("off")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("hp"), al_sym("cand"))
                          ),
                          al_sym("c0")
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              al_sym("hp"),
                              sexp(al_sym("+"), al_sym("cand"), al_sym("last_idx"))
                            )
                          ),
                          al_sym("clast")
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(al_sym("ok"), al_sym("i64"), int64_t{1}),
                          sexp(al_sym("k"), al_sym("i64"), int64_t{1})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("nlen"), int64_t{2}),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cand"), int64_t{3}))
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("last_idx")),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                al_sym("hp"),
                                sexp(al_sym("+"), al_sym("cand"), al_sym("k"))
                              ),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("np"), al_sym("k"))
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                              sexp(al_sym("break"))
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("<"), al_sym("k"), al_sym("last_idx")),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("!="),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i8"),
                                    al_sym("hp"),
                                    sexp(al_sym("+"), al_sym("cand"), al_sym("k"))
                                  )
                                ),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("np"), al_sym("k"))
                                )
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                                sexp(al_sym("break"))
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cand"), int64_t{3}))
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("hz"),
                    sexp(al_sym("and"), al_sym("hz"), sexp(al_sym("-"), al_sym("hz"), int64_t{1}))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("pos"), al_sym("lim")),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_sfind_tail",
          al_sym("hp"),
          al_sym("np"),
          al_sym("pos"),
          al_sym("lim"),
          al_sym("nlen")
        )
      )
    )
  );
}

/// Part 7a of the Group C slice/string routine bundle: `rt_w1d_string_find_dispatch`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_07a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_string_find_dispatch",
      sexp(
        sexp(al_sym("wh"), al_sym("i64")),
        sexp(al_sym("wn"), al_sym("i64")),
        sexp(al_sym("si"), al_sym("i64")),
        sexp(al_sym("nlen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("hlen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wh")), int64_t{6})
          ),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("hlen"), al_sym("nlen")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("si"), al_sym("lim")),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wh"), int64_t{14}))
            ),
            sexp(
              al_sym("np"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wn"), int64_t{14}))
            ),
            sexp(al_sym("span"), al_sym("i64"), sexp(al_sym("-"), al_sym("lim"), al_sym("si")))
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("x86-64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("span"), int64_t{31}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_sfind_avx2",
                  al_sym("hp"),
                  al_sym("np"),
                  al_sym("si"),
                  al_sym("lim"),
                  al_sym("nlen")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("span"), int64_t{15}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_sfind_sse2",
                  al_sym("hp"),
                  al_sym("np"),
                  al_sym("si"),
                  al_sym("lim"),
                  al_sym("nlen")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("lim"), int64_t{15}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("last0"), al_sym("i64"), sexp(al_sym("-"), al_sym("lim"), int64_t{15})),
                    sexp(
                      al_sym("vc0"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vbcast"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("vcl"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vbcast"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("np"),
                            sexp(al_sym("-"), al_sym("nlen"), int64_t{1})
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("shr"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("hp"),
                                al_sym("last0")
                              ),
                              al_sym("vc0")
                            )
                          ),
                          sexp(
                            al_sym("vmask"),
                            sexp(
                              al_sym("veq"),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("hp"),
                                sexp(al_sym("+"), al_sym("last0"), sexp(al_sym("-"), al_sym("nlen"), int64_t{1}))
                              ),
                              al_sym("vcl")
                            )
                          )
                        ),
                        sexp(al_sym("-"), al_sym("si"), al_sym("last0"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("m"), int64_t{0}),
                    sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("nlen"), int64_t{2}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("+"), al_sym("si"), sexp(al_sym("ctz"), al_sym("m"))),
                          int64_t{3}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("nlen"), int64_t{16}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("cand"),
                              al_sym("ptr"),
                              sexp(
                                al_sym("ptr+"),
                                al_sym("hp"),
                                sexp(al_sym("+"), al_sym("si"), sexp(al_sym("ctz"), al_sym("m")))
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("nlen"), int64_t{3}),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("cand"), int64_t{1})
                                ),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{1})
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("<="), al_sym("nlen"), int64_t{7}),
                                sexp(
                                  al_sym("and"),
                                  sexp(
                                    al_sym("=="),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i32"), al_sym("cand"), int64_t{0})
                                    ),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i32"), al_sym("np"), int64_t{0})
                                    )
                                  ),
                                  sexp(
                                    al_sym("=="),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i32"),
                                        al_sym("cand"),
                                        sexp(al_sym("-"), al_sym("nlen"), int64_t{4})
                                      )
                                    ),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i32"),
                                        al_sym("np"),
                                        sexp(al_sym("-"), al_sym("nlen"), int64_t{4})
                                      )
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("and"),
                                  sexp(
                                    al_sym("=="),
                                    sexp(al_sym("load"), al_sym("i64"), al_sym("cand"), int64_t{0}),
                                    sexp(al_sym("load"), al_sym("i64"), al_sym("np"), int64_t{0})
                                  ),
                                  sexp(
                                    al_sym("=="),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i64"),
                                      al_sym("cand"),
                                      sexp(al_sym("-"), al_sym("nlen"), int64_t{8})
                                    ),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i64"),
                                      al_sym("np"),
                                      sexp(al_sym("-"), al_sym("nlen"), int64_t{8})
                                    )
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("ret"),
                              sexp(
                                al_sym("fix-word"),
                                sexp(
                                  al_sym("shl"),
                                  sexp(
                                    al_sym("-"),
                                    sexp(al_sym("ptr->i64"), al_sym("cand")),
                                    sexp(al_sym("ptr->i64"), al_sym("hp"))
                                  ),
                                  int64_t{3}
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("m"),
                          sexp(al_sym("and"), al_sym("m"), sexp(al_sym("-"), al_sym("m"), int64_t{1}))
                        )
                      ),
                      sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_sfind_verify_resume",
                    al_sym("hp"),
                    al_sym("np"),
                    al_sym("si"),
                    al_sym("lim"),
                    al_sym("nlen"),
                    al_sym("m"),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("span"), int64_t{7}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_sfind_tail8",
                  al_sym("hp"),
                  al_sym("np"),
                  al_sym("si"),
                  al_sym("lim"),
                  al_sym("nlen")
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sfind_tail",
                al_sym("hp"),
                al_sym("np"),
                al_sym("si"),
                al_sym("lim"),
                al_sym("nlen")
              )
            ),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("span"), int64_t{15}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_sfind_neon",
                  al_sym("hp"),
                  al_sym("np"),
                  al_sym("si"),
                  al_sym("lim"),
                  al_sym("nlen")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("span"), int64_t{7}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_sfind_tail8",
                  al_sym("hp"),
                  al_sym("np"),
                  al_sym("si"),
                  al_sym("lim"),
                  al_sym("nlen")
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sfind_tail",
                al_sym("hp"),
                al_sym("np"),
                al_sym("si"),
                al_sym("lim"),
                al_sym("nlen")
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sfind_swar",
                al_sym("hp"),
                al_sym("np"),
                al_sym("si"),
                al_sym("lim"),
                al_sym("nlen")
              )
            )
          )
        )
      )
    )
  );
}

/// Part 7b of the Group C slice/string routine bundle: `rt_b_string_find`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slice_part_07b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_string_find",
      sexp(
        sexp(al_sym("hay"), al_sym("val")),
        sexp(al_sym("needle"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wh"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hay"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("needle"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("xor"), al_sym("wh"), int64_t{2}),
                  sexp(al_sym("xor"), al_sym("wn"), int64_t{2})
                ),
                al_sym("ws")
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wh"), int64_t{7}), int64_t{2}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{2})
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_string_find_sb",
            sexp(al_sym("i64->val"), al_sym("wh")),
            sexp(al_sym("i64->val"), al_sym("wn")),
            sexp(al_sym("i64->val"), al_sym("ws"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("ws"), int64_t{3})),
            sexp(
              al_sym("nlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wn")), int64_t{6})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("si"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("si"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nlen"), int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hlen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wh")), int64_t{6})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("si"), al_sym("hlen")),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wh"), int64_t{14}))
                  ),
                  sexp(
                    al_sym("target"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("wn")), int64_t{14})
                    )
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("x86-64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("hlen"), int64_t{16}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("vt"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("target"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">="), sexp(al_sym("-"), al_sym("hlen"), al_sym("si")), int64_t{64}),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                                int64_t{0}
                              ),
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("tailcall"),
                            "rt_w1d_find_byte_words",
                            al_sym("sp"),
                            al_sym("si"),
                            al_sym("hlen"),
                            al_sym("target")
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("si"), int64_t{16}), al_sym("hlen")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("m0"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("vmask"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("sp"),
                                      al_sym("si")
                                    ),
                                    al_sym("vt")
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                              sexp(
                                al_sym("ret"),
                                sexp(
                                  al_sym("fix-word"),
                                  sexp(
                                    al_sym("shl"),
                                    sexp(al_sym("+"), al_sym("si"), sexp(al_sym("ctz"), al_sym("m0"))),
                                    int64_t{3}
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("+"), al_sym("si"), int64_t{16})),
                                sexp(al_sym("cap"), al_sym("i64"), sexp(al_sym("+"), al_sym("si"), int64_t{272}))
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym(">"), al_sym("cap"), al_sym("hlen")),
                                sexp(al_sym("set!"), al_sym("cap"), al_sym("hlen"))
                              ),
                              sexp(
                                al_sym("while"),
                                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p"), int64_t{32}), al_sym("cap")),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("v0"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      sexp(
                                        al_sym("veq"),
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("sp"),
                                          al_sym("p")
                                        ),
                                        al_sym("vt")
                                      )
                                    ),
                                    sexp(
                                      al_sym("v1"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      sexp(
                                        al_sym("veq"),
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("sp"),
                                          sexp(al_sym("+"), al_sym("p"), int64_t{16})
                                        ),
                                        al_sym("vt")
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(
                                      al_sym("!="),
                                      sexp(al_sym("vmask"), sexp(al_sym("vor"), al_sym("v0"), al_sym("v1"))),
                                      int64_t{0}
                                    ),
                                    sexp(
                                      al_sym("let"),
                                      sexp(sexp(al_sym("ma"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("v0")))),
                                      sexp(
                                        al_sym("if"),
                                        sexp(al_sym("!="), al_sym("ma"), int64_t{0}),
                                        sexp(
                                          al_sym("ret"),
                                          sexp(
                                            al_sym("fix-word"),
                                            sexp(
                                              al_sym("shl"),
                                              sexp(al_sym("+"), al_sym("p"), sexp(al_sym("ctz"), al_sym("ma"))),
                                              int64_t{3}
                                            )
                                          )
                                        ),
                                        sexp(
                                          al_sym("ret"),
                                          sexp(
                                            al_sym("fix-word"),
                                            sexp(
                                              al_sym("shl"),
                                              sexp(
                                                al_sym("+"),
                                                sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                                                sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("v1")))
                                              ),
                                              int64_t{3}
                                            )
                                          )
                                        )
                                      )
                                    )
                                  )
                                ),
                                sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{32}))
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p"), int64_t{16}), al_sym("cap")),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("m1"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("vmask"),
                                        sexp(
                                          al_sym("veq"),
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("sp"),
                                            al_sym("p")
                                          ),
                                          al_sym("vt")
                                        )
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("!="), al_sym("m1"), int64_t{0}),
                                    sexp(
                                      al_sym("ret"),
                                      sexp(
                                        al_sym("fix-word"),
                                        sexp(
                                          al_sym("shl"),
                                          sexp(al_sym("+"), al_sym("p"), sexp(al_sym("ctz"), al_sym("m1"))),
                                          int64_t{3}
                                        )
                                      )
                                    )
                                  ),
                                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("p"), al_sym("hlen")),
                                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("<"), sexp(al_sym("-"), al_sym("hlen"), al_sym("p")), int64_t{16}),
                                sexp(
                                  al_sym("let*"),
                                  sexp(
                                    sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("hlen"), int64_t{16})),
                                    sexp(
                                      al_sym("mt"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("shr"),
                                        sexp(
                                          al_sym("vmask"),
                                          sexp(
                                            al_sym("veq"),
                                            sexp(
                                              al_sym("vload"),
                                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                              al_sym("sp"),
                                              al_sym("last")
                                            ),
                                            al_sym("vt")
                                          )
                                        ),
                                        sexp(al_sym("-"), al_sym("p"), al_sym("last"))
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("ret"),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("!="), al_sym("mt"), int64_t{0}),
                                      sexp(
                                        al_sym("fix-word"),
                                        sexp(
                                          al_sym("shl"),
                                          sexp(al_sym("+"), al_sym("p"), sexp(al_sym("ctz"), al_sym("mt"))),
                                          int64_t{3}
                                        )
                                      ),
                                      sexp(al_sym("i64->val"), int64_t{-8})
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("tailcall"),
                                "rt_w1d_find_byte_words",
                                al_sym("sp"),
                                al_sym("p"),
                                al_sym("hlen"),
                                al_sym("target")
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("hlen"), int64_t{16})),
                            sexp(
                              al_sym("mt"),
                              al_sym("i64"),
                              sexp(
                                al_sym("shr"),
                                sexp(
                                  al_sym("vmask"),
                                  sexp(
                                    al_sym("veq"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("sp"),
                                      al_sym("last")
                                    ),
                                    al_sym("vt")
                                  )
                                ),
                                sexp(al_sym("-"), al_sym("si"), al_sym("last"))
                              )
                            )
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("mt"), int64_t{0}),
                              sexp(
                                al_sym("fix-word"),
                                sexp(
                                  al_sym("shl"),
                                  sexp(al_sym("+"), al_sym("si"), sexp(al_sym("ctz"), al_sym("mt"))),
                                  int64_t{3}
                                )
                              ),
                              sexp(al_sym("i64->val"), int64_t{-8})
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), sexp(al_sym("-"), al_sym("hlen"), al_sym("si")), int64_t{8}),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1x_find_byte_sse",
                        al_sym("sp"),
                        al_sym("si"),
                        al_sym("hlen"),
                        al_sym("target")
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("si"), al_sym("hlen")),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("si"))
                          ),
                          al_sym("target")
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("si"), int64_t{3}))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
                    ),
                    sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_find_byte_words",
                      al_sym("sp"),
                      al_sym("si"),
                      al_sym("hlen"),
                      al_sym("target")
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nlen"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym(">"),
                  al_sym("si"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wh")), int64_t{6})
                ),
                sexp(al_sym("i64->val"), int64_t{-8}),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("si"), int64_t{3}))
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_string_find_dispatch",
            al_sym("wh"),
            al_sym("wn"),
            al_sym("si"),
            al_sym("nlen")
          )
        )
      )
    )
  );
}

/// Returns Wave 1 Data zero-copy string slice routines (slice, ref, eq, conversions)
/// along with range-based string equality, search, and join utilities.
[[nodiscard]] AlVal xa_air_rt_w1d_slice_routines() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_slice_part_01(),
      xa_air_rt_w1d_slice_part_02(),
      xa_air_rt_w1d_slice_part_03(),
      xa_air_rt_w1d_slice_part_04a(),
      xa_air_rt_w1d_slice_part_04b(),
      xa_air_rt_w1d_slice_part_05(),
      xa_air_rt_w1d_slice_part_06a(),
      xa_air_rt_w1d_slice_part_06b(),
      xa_air_rt_w1d_slice_part_07a(),
      xa_air_rt_w1d_slice_part_07b()
    )
  );
}

/// Part 1 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
/// `rt_w1d_sha256_block` .. `rt_w1d_sha_final` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_crypto_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_sha256_block",
      sexp(sexp(al_sym("st"), al_sym("ptr")), sexp(al_sym("blk"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("tailcall"),
          "rt_sha256_blocks_shani",
          al_sym("st"),
          al_sym("blk"),
          int64_t{1}
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_sha256_blocks_scalar",
          al_sym("st"),
          al_sym("blk"),
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha_init",
      sexp(sexp(al_sym("st"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("memcpy"),
        al_sym("st"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_h0"))),
        int64_t{32}
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("st"), int64_t{32}, int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha_update",
      sexp(
        sexp(al_sym("st"), al_sym("ptr")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("tot0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
          ),
          sexp(al_sym("fill"), al_sym("i64"), sexp(al_sym("and"), al_sym("tot0"), int64_t{63})),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("sbuf"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("st")), int64_t{40})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("st"),
          int64_t{32},
          sexp(al_sym("+"), al_sym("tot0"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("fill"), int64_t{0}),
            sexp(al_sym(">="), sexp(al_sym("+"), al_sym("fill"), al_sym("n")), int64_t{64})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("-"), int64_t{64}, al_sym("fill")))),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), al_sym("fill"))),
              sexp(al_sym("i64->ptr"), al_sym("buf")),
              al_sym("need")
            ),
            sexp(al_sym("call-void"), "rt_w1d_sha256_block", al_sym("st"), al_sym("sbuf")),
            sexp(al_sym("set!"), al_sym("pos"), al_sym("need")),
            sexp(al_sym("set!"), al_sym("fill"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), al_sym("pos")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rem_b"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("n"), al_sym("pos")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("rem_b"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("end_p"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("shl"), al_sym("rem_b"), int64_t{6}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_sha256_blocks_shani",
                    al_sym("st"),
                    sexp(al_sym("+"), al_sym("buf"), al_sym("pos")),
                    al_sym("rem_b")
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sha256_blocks_scalar",
                    al_sym("st"),
                    sexp(al_sym("+"), al_sym("buf"), al_sym("pos")),
                    al_sym("rem_b")
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), al_sym("end_p"))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("pos")))),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), al_sym("fill"))),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("pos"))),
              al_sym("rem")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sha_final",
      sexp(sexp(al_sym("st"), al_sym("ptr")), sexp(al_sym("out32"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("tot"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
          ),
          sexp(al_sym("fill"), al_sym("i64"), sexp(al_sym("and"), al_sym("tot"), int64_t{63})),
          sexp(
            al_sym("sbuf"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("st")), int64_t{40})
          ),
          sexp(al_sym("sptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sbuf")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("sptr"),
          al_sym("fill"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
        ),
        sexp(al_sym("set!"), al_sym("fill"), sexp(al_sym("+"), al_sym("fill"), int64_t{1})),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("fill"), int64_t{56}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("fill"), int64_t{64}),
              sexp(
                al_sym("memset"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), al_sym("fill"))),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                sexp(al_sym("-"), int64_t{64}, al_sym("fill"))
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_sha256_block", al_sym("st"), al_sym("sbuf")),
            sexp(al_sym("set!"), al_sym("fill"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fill"), int64_t{56}),
          sexp(
            al_sym("memset"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), al_sym("fill"))),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            sexp(al_sym("-"), int64_t{56}, al_sym("fill"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sptr"),
          int64_t{56},
          sexp(al_sym("bswap64"), sexp(al_sym("shl"), al_sym("tot"), int64_t{3}))
        ),
        sexp(al_sym("call-void"), "rt_w1d_sha256_block", al_sym("st"), al_sym("sbuf")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out32")))),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{0},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{0}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{4},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{4}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{8},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{8}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{12},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{12}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{16},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{16}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{20},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{20}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{24},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{24}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{28},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{28}))
          )
        )
      )
    )
  );
}

/// Part 2 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
/// `rt_sha256_raw` .. `rt_b_sha256` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_crypto_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_sha256_raw",
      sexp(
        sexp(al_sym("msg_ptr"), al_sym("i64")),
        sexp(al_sym("mlen"), al_sym("i64")),
        sexp(al_sym("out32_ptr"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("scratch"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
          sexp(al_sym("st"), al_sym("ptr"), al_sym("scratch")),
          sexp(al_sym("blk"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("scratch"), int64_t{32})),
          sexp(
            al_sym("h0p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_h0")))
          ),
          sexp(
            al_sym("shani"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
              int64_t{0}
            )
          ),
          sexp(al_sym("pos"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("st"),
          int64_t{0},
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("h0p"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("st"),
          int64_t{16},
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("h0p"),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("mlen"), int64_t{64}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("nblks"), al_sym("i64"), sexp(al_sym("shr"), al_sym("mlen"), int64_t{6}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_sha256_blocks_shani",
                al_sym("st"),
                al_sym("msg_ptr"),
                al_sym("nblks")
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                al_sym("st"),
                al_sym("msg_ptr"),
                al_sym("nblks")
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("shl"), al_sym("nblks"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("mlen"), al_sym("pos"))),
            sexp(
              al_sym("mptr"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("msg_ptr"), al_sym("pos")))
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("rem")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("blk"),
              al_sym("i"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), al_sym("i"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("rem"), int64_t{56}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{56}, int64_t{0}),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("rem")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("blk"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("mptr"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("blk"),
                al_sym("rem"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_sha256_blocks_shani",
                  al_sym("st"),
                  sexp(al_sym("ptr->i64"), al_sym("blk")),
                  int64_t{1}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sha256_blocks_scalar",
                  al_sym("st"),
                  sexp(al_sym("ptr->i64"), al_sym("blk")),
                  int64_t{1}
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{0}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{8}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{16}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{24}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{32}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{40}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), int64_t{48}, int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("z"), al_sym("i64"), al_sym("i"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("z"), int64_t{56}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("blk"), al_sym("z"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("z"), sexp(al_sym("+"), al_sym("z"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("rem")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("blk"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("mptr"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("blk"),
                al_sym("rem"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("blk"),
            int64_t{56},
            sexp(al_sym("bswap64"), sexp(al_sym("shl"), al_sym("mlen"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_sha256_blocks_shani",
              al_sym("st"),
              sexp(al_sym("ptr->i64"), al_sym("blk")),
              int64_t{1}
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sha256_blocks_scalar",
              al_sym("st"),
              sexp(al_sym("ptr->i64"), al_sym("blk")),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("out32_ptr")))),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{0},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{0}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{4},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{4}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{8},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{8}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{12},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{12}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{16},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{16}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{20},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{20}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{24},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{24}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("op"),
            int64_t{28},
            sexp(al_sym("bswap32"), sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{28}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("scratch"))),
            sexp(al_sym("wi"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("wi"), int64_t{96}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("wi"))),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{8}))
          )
        ),
        sexp(al_sym("fence"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sha256",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("slen0"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("slen0"), int64_t{6}))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{56}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
              sexp(al_sym("u>="), al_sym("nxt"), al_sym("hp0")),
              sexp(al_sym("u<="), al_sym("nxt"), al_sym("lim"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0"))),
                  sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
                  sexp(
                    al_sym("slen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, int64_t{14352}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, int64_t{32}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{48}, int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_sha256_raw",
                  sexp(al_sym("+"), al_sym("os"), int64_t{16}),
                  al_sym("slen"),
                  sexp(al_sym("+"), al_sym("hp0"), int64_t{16})
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp0"), int64_t{2}))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{32})),
              sexp(
                al_sym("os"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
              ),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
              ),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_sha256_raw",
              sexp(al_sym("+"), al_sym("os"), int64_t{16}),
              al_sym("slen"),
              sexp(al_sym("+"), al_sym("oo"), int64_t{16})
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Piece 1 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_sha256_raw_piece_1() {
  return sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("scratch"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{288})),
      sexp(
        al_sym("shani"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_sha_ni")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("klen"), int64_t{32}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("kptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("kp"))),
          sexp(
            al_sym("k0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), int64_t{0})
          ),
          sexp(
            al_sym("k1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), int64_t{8})
          ),
          sexp(
            al_sym("k2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), int64_t{16})
          ),
          sexp(
            al_sym("k3"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), int64_t{24})
          ),
          sexp(
            al_sym("hcp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_hmac_consts"))
            )
          ),
          sexp(
            al_sym("ip16"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("hcp"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("op16"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("hcp"),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{32},
          sexp(al_sym("xor"), al_sym("k0"), int64_t{3906369333256140342LL})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{40},
          sexp(al_sym("xor"), al_sym("k1"), int64_t{3906369333256140342LL})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{48},
          sexp(al_sym("xor"), al_sym("k2"), int64_t{3906369333256140342LL})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{56},
          sexp(al_sym("xor"), al_sym("k3"), int64_t{3906369333256140342LL})
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("scratch"),
          int64_t{64},
          al_sym("ip16")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("scratch"),
          int64_t{80},
          al_sym("ip16")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{160},
          sexp(al_sym("xor"), al_sym("k0"), int64_t{6655295901103053916LL})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{168},
          sexp(al_sym("xor"), al_sym("k1"), int64_t{6655295901103053916LL})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{176},
          sexp(al_sym("xor"), al_sym("k2"), int64_t{6655295901103053916LL})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{184},
          sexp(al_sym("xor"), al_sym("k3"), int64_t{6655295901103053916LL})
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("scratch"),
          int64_t{192},
          al_sym("op16")
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("scratch"),
          int64_t{208},
          al_sym("op16")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("klen"), int64_t{64}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_sha256_raw",
            al_sym("kp"),
            al_sym("klen"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("k0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("scratch"), int64_t{32})
              ),
              sexp(
                al_sym("k1"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("scratch"), int64_t{40})
              ),
              sexp(
                al_sym("k2"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("scratch"), int64_t{48})
              ),
              sexp(
                al_sym("k3"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("scratch"), int64_t{56})
              ),
              sexp(
                al_sym("hcp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_hmac_consts"))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{32},
              sexp(al_sym("xor"), al_sym("k0"), int64_t{3906369333256140342LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{40},
              sexp(al_sym("xor"), al_sym("k1"), int64_t{3906369333256140342LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{48},
              sexp(al_sym("xor"), al_sym("k2"), int64_t{3906369333256140342LL})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("scratch"),
              int64_t{56},
              sexp(al_sym("xor"), al_sym("k3"), int64_t{3906369333256140342LL})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ip16"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("hcp"),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("op16"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("hcp"),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("scratch"),
                int64_t{64},
                al_sym("ip16")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("scratch"),
                int64_t{80},
                al_sym("ip16")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("scratch"),
                int64_t{160},
                sexp(al_sym("xor"), al_sym("k0"), int64_t{6655295901103053916LL})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("scratch"),
                int64_t{168},
                sexp(al_sym("xor"), al_sym("k1"), int64_t{6655295901103053916LL})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("scratch"),
                int64_t{176},
                sexp(al_sym("xor"), al_sym("k2"), int64_t{6655295901103053916LL})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("scratch"),
                int64_t{184},
                sexp(al_sym("xor"), al_sym("k3"), int64_t{6655295901103053916LL})
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("scratch"),
                int64_t{192},
                al_sym("op16")
              ),
              sexp(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("scratch"),
                int64_t{208},
                al_sym("op16")
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("kptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("kp"))),
            sexp(
              al_sym("ipad"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("scratch"), int64_t{32})
            ),
            sexp(
              al_sym("opad"),
              al_sym("ptr"),
              sexp(al_sym("ptr+"), al_sym("scratch"), int64_t{160})
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("klen")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("ipad"),
              al_sym("i"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("kptr"), al_sym("i"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("z"), al_sym("i64"), al_sym("i"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("z"), int64_t{64}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ipad"), al_sym("z"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("z"), sexp(al_sym("+"), al_sym("z"), int64_t{8}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("klen")),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("ipad"),
              al_sym("i"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("kptr"), al_sym("i"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), int64_t{8}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("kw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      al_sym("ipad"),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  al_sym("ipad"),
                  al_sym("j"),
                  int64_t{8},
                  int64_t{0},
                  sexp(al_sym("xor"), al_sym("kw"), int64_t{3906369333256140342LL})
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  al_sym("opad"),
                  al_sym("j"),
                  int64_t{8},
                  int64_t{0},
                  sexp(al_sym("xor"), al_sym("kw"), int64_t{6655295901103053916LL})
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("h0p"),
          al_sym("ptr"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_h0")))
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("scratch"),
        int64_t{0},
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("h0p"),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("scratch"),
        int64_t{16},
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("h0p"),
          int64_t{16}
        )
      )
    )
  );
}

/// Piece 2 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_sha256_raw_piece_2() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("mlen"), int64_t{56}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("mptr"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("mp"))),
          sexp(
            al_sym("mblk"),
            al_sym("ptr"),
            sexp(al_sym("ptr+"), al_sym("scratch"), int64_t{96})
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("mlen")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("mblk"),
            al_sym("i"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), al_sym("i"))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("z"), al_sym("i64"), al_sym("i"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("z"), int64_t{56}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), al_sym("z"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("z"), sexp(al_sym("+"), al_sym("z"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("mlen")),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("mblk"),
            al_sym("i"),
            sexp(al_sym("load"), al_sym("i8"), al_sym("mptr"), al_sym("i"))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("mblk"),
          al_sym("mlen"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scratch"),
          int64_t{152},
          sexp(
            al_sym("bswap64"),
            sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{64}, al_sym("mlen")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_sha256_blocks_shani",
            al_sym("scratch"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
            int64_t{2}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha256_blocks_scalar",
            al_sym("scratch"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
            int64_t{2}
          )
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_sha256_blocks_shani",
            al_sym("scratch"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
            int64_t{1}
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sha256_blocks_scalar",
            al_sym("scratch"),
            sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{32}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pos"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("mlen"), int64_t{64}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nblks"), al_sym("i64"), sexp(al_sym("shr"), al_sym("mlen"), int64_t{6}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_sha256_blocks_shani",
                  al_sym("scratch"),
                  al_sym("mp"),
                  al_sym("nblks")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sha256_blocks_scalar",
                  al_sym("scratch"),
                  al_sym("mp"),
                  al_sym("nblks")
                )
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("shl"), al_sym("nblks"), int64_t{6}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("mlen"), al_sym("pos"))),
              sexp(
                al_sym("mptr"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("mp"), al_sym("pos")))
              ),
              sexp(
                al_sym("mblk"),
                al_sym("ptr"),
                sexp(al_sym("ptr+"), al_sym("scratch"), int64_t{96})
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("rem")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("mblk"),
                al_sym("i"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("mptr"), al_sym("i"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("rem"), int64_t{56}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{56}, int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("rem")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("mblk"),
                    al_sym("i"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("mptr"), al_sym("i"))
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("mblk"),
                  al_sym("rem"),
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_sha256_blocks_shani",
                    al_sym("scratch"),
                    sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{96}),
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sha256_blocks_scalar",
                    al_sym("scratch"),
                    sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{96}),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{0}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{8}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{16}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{24}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{32}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{40}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), int64_t{48}, int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("z"), al_sym("i64"), al_sym("i"))),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("z"), int64_t{56}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("mblk"), al_sym("z"), int64_t{0}),
                    sexp(al_sym("set!"), al_sym("z"), sexp(al_sym("+"), al_sym("z"), int64_t{8}))
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("rem")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("mblk"),
                    al_sym("i"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("mptr"), al_sym("i"))
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("mblk"),
                  al_sym("rem"),
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{128})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("mblk"),
              int64_t{56},
              sexp(
                al_sym("bswap64"),
                sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{64}, al_sym("mlen")), int64_t{3})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
              sexp(
                al_sym("call-void"),
                "rt_sha256_blocks_shani",
                al_sym("scratch"),
                sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{96}),
                int64_t{1}
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                al_sym("scratch"),
                sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{96}),
                int64_t{1}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("scratch"),
      int64_t{224},
      sexp(
        al_sym("bswap32"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{0})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("scratch"),
      int64_t{228},
      sexp(
        al_sym("bswap32"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{4})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("scratch"),
      int64_t{232},
      sexp(
        al_sym("bswap32"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{8})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("scratch"),
      int64_t{236},
      sexp(
        al_sym("bswap32"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{12})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("scratch"),
      int64_t{240},
      sexp(
        al_sym("bswap32"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{16})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("scratch"),
      int64_t{244},
      sexp(
        al_sym("bswap32"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{20})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("scratch"),
      int64_t{248},
      sexp(
        al_sym("bswap32"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{24})
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("scratch"),
      int64_t{252},
      sexp(
        al_sym("bswap32"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{28})
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("hcp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_hmac_consts"))
          )
        ),
        sexp(
          al_sym("h0p"),
          al_sym("ptr"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_sha_h0")))
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("scratch"),
        int64_t{256},
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("hcp"),
          int64_t{32}
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("scratch"),
        int64_t{272},
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("hcp"),
          int64_t{48}
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("scratch"),
        int64_t{0},
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("h0p"),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("scratch"),
        int64_t{16},
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("h0p"),
          int64_t{16}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("shani"), int64_t{0}),
      sexp(
        al_sym("call-void"),
        "rt_sha256_blocks_shani",
        al_sym("scratch"),
        sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{160}),
        int64_t{2}
      ),
      sexp(
        al_sym("call-void"),
        "rt_w1d_sha256_blocks_scalar",
        al_sym("scratch"),
        sexp(al_sym("+"), sexp(al_sym("ptr->i64"), al_sym("scratch")), int64_t{160}),
        int64_t{2}
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("outp")))),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("op"),
        int64_t{0},
        sexp(
          al_sym("bswap32"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{0})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("op"),
        int64_t{4},
        sexp(
          al_sym("bswap32"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{4})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("op"),
        int64_t{8},
        sexp(
          al_sym("bswap32"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{8})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("op"),
        int64_t{12},
        sexp(
          al_sym("bswap32"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{12})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("op"),
        int64_t{16},
        sexp(
          al_sym("bswap32"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{16})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("op"),
        int64_t{20},
        sexp(
          al_sym("bswap32"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{20})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("op"),
        int64_t{24},
        sexp(
          al_sym("bswap32"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{24})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        al_sym("op"),
        int64_t{28},
        sexp(
          al_sym("bswap32"),
          sexp(al_sym("load"), al_sym("i32"), al_sym("scratch"), int64_t{28})
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("scratch"))),
        sexp(al_sym("wi"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("wi"), int64_t{288}),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("wi"))),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{8}))
      )
    ),
    sexp(al_sym("fence"))
  );
}

/// Rebuilds the oversized `rt_hmac_sha256_raw` routine form from inline quoted heads and same-shard
/// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_hmac_sha256_raw_form() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_hmac_sha256_raw",
        sexp(
          sexp(al_sym("kp"), al_sym("i64")),
          sexp(al_sym("klen"), al_sym("i64")),
          sexp(al_sym("mp"), al_sym("i64")),
          sexp(al_sym("mlen"), al_sym("i64")),
          sexp(al_sym("outp"), al_sym("i64"))
        ),
        al_sym("->"),
        nullptr,
        sexp(al_sym("attrs"), al_sym("noguard"))
      ),
      al_list(
        xa_air_rt_w1d_concat(
          al_list(
            xa_air_rt_w1d_hmac_sha256_raw_piece_1(),
            xa_air_rt_w1d_hmac_sha256_raw_piece_2()
          )
        )
      )
    )
  );
}

/// Part 3 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
/// `rt_b_hmac_sha256`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_crypto_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_hmac_sha256",
      sexp(sexp(al_sym("key"), al_sym("val")), sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("key"))),
          sexp(al_sym("wm"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("msg")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wm"), int64_t{7}), int64_t{2})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("klen0"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("mlen0"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wm"), int64_t{2})),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("kcost"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("klen0"), int64_t{64}),
                  al_sym("klen0"),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{2},
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("kcost"), al_sym("mlen0")), int64_t{6})
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{56}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
              sexp(al_sym("u>="), al_sym("nxt"), al_sym("hp0")),
              sexp(al_sym("u<="), al_sym("nxt"), al_sym("lim"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0"))),
                  sexp(al_sym("ok"), al_sym("i64"), sexp(al_sym("-"), al_sym("wk"), int64_t{2})),
                  sexp(
                    al_sym("klen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ok")), int64_t{8})
                  ),
                  sexp(al_sym("om"), al_sym("i64"), sexp(al_sym("-"), al_sym("wm"), int64_t{2})),
                  sexp(
                    al_sym("mlen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("om")), int64_t{8})
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{0}, int64_t{14352}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{8}, int64_t{32}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("op"), int64_t{48}, int64_t{0}),
                sexp(
                  al_sym("call-void"),
                  "rt_hmac_sha256_raw",
                  sexp(al_sym("+"), al_sym("ok"), int64_t{16}),
                  al_sym("klen"),
                  sexp(al_sym("+"), al_sym("om"), int64_t{16}),
                  al_sym("mlen"),
                  sexp(al_sym("+"), al_sym("hp0"), int64_t{16})
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp0"), int64_t{2}))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", int64_t{32})),
              sexp(
                al_sym("ok"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("key")), int64_t{2})
              ),
              sexp(
                al_sym("klen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ok")), int64_t{8})
              ),
              sexp(
                al_sym("om"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{2})
              ),
              sexp(
                al_sym("mlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("om")), int64_t{8})
              ),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_hmac_sha256_raw",
              sexp(al_sym("+"), al_sym("ok"), int64_t{16}),
              al_sym("klen"),
              sexp(al_sym("+"), al_sym("om"), int64_t{16}),
              al_sym("mlen"),
              sexp(al_sym("+"), al_sym("oo"), int64_t{16})
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    )
  );
}

/// Returns Wave 1 Data streaming SHA-256 (init, block compression, update, final) and HMAC-SHA256 routines.
[[nodiscard]] AlVal xa_air_rt_w1d_crypto_routines() {
  return al_cons(xa_air_rt_w1d_sha256_block_routine(), xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_crypto_part_01(),
      xa_air_rt_w1d_crypto_part_02(),
      al_list(xa_air_rt_w1d_hmac_sha256_raw_form()),
      xa_air_rt_w1d_crypto_part_03()
    )
  ));
}

/// Boxed `vec-make`, `list-to-vec`, and family-polymorphic `vecx` routines: inline nursery bump fills and
/// checked GC-safe paths keeping old-to-young and cross-arena write barriers for boxed vectors.
[[nodiscard]] AlVal xa_air_rt_w1d_vec_make_routines() {
  return xa_append_fast(
    xa_air_rt_w1d_vecx_routines(),
    xa_append_fast(
      xa_air_rt_w1d_list_to_vec_routines(),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_vec_make_slow",
          sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("init"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
              sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("init"))),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
              ),
              sexp(al_sym("k"), al_sym("i64"), al_sym("n"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w1x_fill64",
                    al_sym("dp"),
                    al_sym("n"),
                    al_sym("wi"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                  sexp(
                    al_sym("u<"),
                    sexp(al_sym("-"), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{1}),
                    int64_t{6}
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                    sexp(
                      al_sym("u>="),
                      sexp(al_sym("-"), al_sym("p"), al_sym("ns")),
                      sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                  al_sym("wi")
                )
              ),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_vec_make",
          sexp(sexp(al_sym("n_v"), al_sym("val")), sexp(al_sym("init"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("n_v")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wn"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("n"), int64_t{33554432}),
                sexp(al_sym("tailcall"), "rt_w1d_err_vsz_val", int64_t{33554432})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0})
                ),
                sexp(al_sym("tailcall"), "rt_w1d_vec_make_slow", al_sym("n"), al_sym("init"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                  ),
                  sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb"))),
                  sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                    sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
                    sexp(
                      al_sym("u>="),
                      sexp(al_sym("-"), al_sym("cur"), al_sym("ns")),
                      sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
                    )
                  ),
                  sexp(al_sym("tailcall"), "rt_w1d_vec_make_slow", al_sym("n"), al_sym("init"))
                ),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
                    ),
                    sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("init")))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("n"), int64_t{24}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1x_fill64",
                      al_sym("dp"),
                      al_sym("n"),
                      al_sym("wi"),
                      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("k"), al_sym("i64"), al_sym("n"))),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">="), al_sym("k"), int64_t{8}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("wi")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("wi")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("wi")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("wi")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{32}, al_sym("wi")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{40}, al_sym("wi")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{48}, al_sym("wi")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{56}, al_sym("wi")),
                      sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{64})),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{8}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("k"), int64_t{4}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("wi")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("wi")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("wi")),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("wi")),
                        sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{4}))
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("wi")),
                      sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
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

/// Windows x64 one-row gather-dot loop of rt_w1d_f32_dots (src/xa_air_rt_w1_data_bytes.aln, kept here for that file's
/// size cap): Win64 allocates only xmm0..xmm5, so the x86-64 arm's eight 8-lane accumulators spill and a spilled
/// 256-bit value has no lowering. Each row keeps its own two accumulators (the same 16 canonical lanes, f64 reduction
/// xa-air-rt-w1d-f32-red-x64 and unfused tail), so every result is bit-identical to the x86-64 arm.
[[nodiscard]] AlVal xa_air_rt_w1d_f32_dots_win() {
  return al_list(
    al_sym("windows"),
    al_list(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("has"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
            int64_t{0}
          )
        ),
        sexp(al_sym("rb4"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rs"), int64_t{2})),
        sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("dim"), int64_t{-16})),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("has"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("r"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("idp"), int64_t{0}),
                    sexp(al_sym("+"), al_sym("start"), al_sym("i")),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("idp")),
                        al_sym("i"),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("op")),
                al_sym("i"),
                int64_t{8},
                int64_t{0},
                sexp(
                  al_sym("call"),
                  "rt_w1d_f32_dot32_sc",
                  al_sym("qp"),
                  sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r"), al_sym("rb4"))),
                  al_sym("dim")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"))
        )
      ),
      al_list(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
        al_list(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("r0"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("idp"), int64_t{0}),
                sexp(al_sym("+"), al_sym("start"), al_sym("i")),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("idp")),
                    al_sym("i"),
                    int64_t{4},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("pa"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("r0"), al_sym("rb4")))
              )
            ),
            sexp(al_sym("pq"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("qp"))),
            sexp(
              al_sym("a0"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(
              al_sym("a1"),
              sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
              sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f32"), int64_t{8}))
            ),
            sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("da"), al_sym("f64"), sexp(al_sym("f"), 0.0))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
            sexp(
              al_sym("set!"),
              al_sym("a0"),
              sexp(
                al_sym("vfma"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  al_sym("pa"),
                  int64_t{0}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  al_sym("pq"),
                  int64_t{0}
                ),
                al_sym("a0")
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("a1"),
              sexp(
                al_sym("vfma"),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  al_sym("pa"),
                  int64_t{32}
                ),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                  al_sym("pq"),
                  int64_t{32}
                ),
                al_sym("a1")
              )
            ),
            sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{8}), al_sym("dim")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pa"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f32"), int64_t{8}),
                    al_sym("pq"),
                    int64_t{0}
                  ),
                  al_sym("a0")
                )
              ),
              sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            )
          ),
          xa_air_rt_w1d_f32_red_x64(al_sym("a0"), al_sym("a1"), al_sym("da")),
          sexp(al_sym("vzeroupper")),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("dim")),
            sexp(
              al_sym("set!"),
              al_sym("da"),
              sexp(
                al_sym("fadd"),
                al_sym("da"),
                sexp(
                  al_sym("fmul"),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pq"), int64_t{0})),
                  sexp(al_sym("f32->f64"), sexp(al_sym("load"), al_sym("f32"), al_sym("pa"), int64_t{0}))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pq"), sexp(al_sym("ptr+"), al_sym("pq"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("pa"), sexp(al_sym("ptr+"), al_sym("pa"), int64_t{4})),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("op")),
            al_sym("i"),
            int64_t{8},
            int64_t{0},
            al_sym("da")
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      ),
      sexp(al_sym("ret"))
    )
  );
}

/// Argument checks and the stepwise heap walk of f32-beam-search.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_beam_search_a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_search_chk",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("g"), al_sym("val")),
        sexp(al_sym("gb_v"), al_sym("val")),
        sexp(al_sym("gs_v"), al_sym("val")),
        sexp(al_sym("skip"), al_sym("val")),
        sexp(al_sym("sl_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_w1d_beam_chk", al_sym("s"), al_sym("b_v")),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wq"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("q"))),
          sexp(al_sym("wf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fl"))),
          sexp(al_sym("wg"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("g"))),
          sexp(al_sym("wk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("skip")))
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
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wf"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wf")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("wf")),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wg"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wg")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("wg")),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wk"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_u8v", al_sym("wk")),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("rs_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("gb_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("gs_v")),
                    sexp(al_sym("val->i64"), al_sym("sl_v"))
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("b"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3})
            ),
            sexp(
              al_sym("rs"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3})
            ),
            sexp(
              al_sym("gb"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("gb_v")), int64_t{3})
            ),
            sexp(
              al_sym("gs"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("gs_v")), int64_t{3})
            ),
            sexp(
              al_sym("sl"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sl_v")), int64_t{3})
            ),
            sexp(
              al_sym("ns"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("s"))),
                int64_t{3}
              )
            ),
            sexp(
              al_sym("nf"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wf")), int64_t{3})
            ),
            sexp(
              al_sym("ng"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wg")), int64_t{3})
            ),
            sexp(
              al_sym("nk"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{3})
            ),
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{11})
              )
            ),
            sexp(
              al_sym("bend"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("b"), int64_t{4}),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("f64->i64"),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{0})
                    ),
                    sexp(
                      al_sym("f64->i64"),
                      sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{16})
                    )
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
              sexp(al_sym("<"), al_sym("b"), int64_t{1}),
              sexp(al_sym("<"), al_sym("rs"), int64_t{1}),
              sexp(
                al_sym(">"),
                al_sym("rs"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wq")), int64_t{3})
              ),
              sexp(al_sym(">"), al_sym("rs"), al_sym("nf")),
              sexp(al_sym("<"), al_sym("gb"), int64_t{0}),
              sexp(al_sym(">"), al_sym("gb"), al_sym("ng")),
              sexp(al_sym("<"), al_sym("gs"), int64_t{1}),
              sexp(al_sym(">"), al_sym("gs"), al_sym("ng")),
              sexp(al_sym("<="), al_sym("sl"), al_sym("bend")),
              sexp(al_sym(">"), al_sym("sl"), al_sym("ns"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{-1})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("nrow"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("nf"), al_sym("rs"))),
              sexp(
                al_sym("xs"),
                al_sym("i64"),
                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("ns"), al_sym("sl")), int64_t{1})
              ),
              sexp(
                al_sym("x1"),
                al_sym("i64"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("<"), al_sym("xs"), al_sym("nrow")),
                  al_sym("xs"),
                  al_sym("nrow")
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("nk"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("nk"), al_sym("x1"))
                ),
                al_sym("nk"),
                al_sym("x1")
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_search_run",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("wq"), al_sym("i64")),
        sexp(al_sym("wf"), al_sym("i64")),
        sexp(al_sym("rs"), al_sym("i64")),
        sexp(al_sym("wg"), al_sym("i64")),
        sexp(al_sym("gb"), al_sym("i64")),
        sexp(al_sym("gs"), al_sym("i64")),
        sexp(al_sym("wk"), al_sym("i64")),
        sexp(al_sym("sl"), al_sym("i64")),
        sexp(al_sym("xmax"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sa"), al_sym("i64"), sexp(al_sym("+"), al_sym("ws"), int64_t{11})),
          sexp(al_sym("ga"), al_sym("i64"), sexp(al_sym("+"), al_sym("wg"), int64_t{11})),
          sexp(
            al_sym("ng"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wg")), int64_t{3})
          ),
          sexp(
            al_sym("umax"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("ng"), al_sym("gb")),
              sexp(
                al_sym("udiv"),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("ng"), al_sym("gb")), int64_t{1}),
                al_sym("gs")
              ),
              int64_t{-1}
            )
          ),
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("sa")),
                al_sym("b"),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(al_sym("go"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wk")), int64_t{3}),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("f64->i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("sa")),
                  al_sym("b"),
                  int64_t{8},
                  int64_t{8}
                )
              ),
              int64_t{0}
            ),
            sexp(al_sym(">="), al_sym("k"), int64_t{1}),
            sexp(
              al_sym(">="),
              sexp(
                al_sym("f64->i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("sa")),
                  al_sym("b"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              al_sym("k")
            ),
            sexp(al_sym("<"), al_sym("k"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_beam_pool_run",
            al_sym("ws"),
            al_sym("b"),
            al_sym("wq"),
            al_sym("wf"),
            al_sym("rs"),
            al_sym("wg"),
            al_sym("gb"),
            al_sym("gs"),
            al_sym("umax"),
            al_sym("sl"),
            al_sym("xmax")
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("go"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("uf"),
                al_sym("f64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("sa")),
                  sexp(al_sym("-"), al_sym("b"), int64_t{1}),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(al_sym("u"), al_sym("i64"), sexp(al_sym("f64->i64"), al_sym("uf")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("f<"), al_sym("uf"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("set!"), al_sym("go"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("f64->bits"), sexp(al_sym("i64->f64"), al_sym("u"))),
                      sexp(al_sym("f64->bits"), al_sym("uf"))
                    ),
                    sexp(al_sym(">"), al_sym("u"), al_sym("umax"))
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
                      al_sym("base"),
                      al_sym("i64"),
                      sexp(al_sym("+"), al_sym("gb"), sexp(al_sym("*"), al_sym("u"), al_sym("gs")))
                    ),
                    sexp(
                      al_sym("cnt"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), al_sym("ga")),
                          al_sym("base"),
                          int64_t{4},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("cnt"), int64_t{512}),
                      sexp(
                        al_sym(">"),
                        sexp(al_sym("+"), sexp(al_sym("+"), al_sym("base"), int64_t{1}), al_sym("cnt")),
                        al_sym("ng")
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_prim_oob"),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("x"),
                          al_sym("i64"),
                          sexp(
                            al_sym("sext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("ga")),
                              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("base"), int64_t{1}), al_sym("i")),
                              int64_t{4},
                              int64_t{0}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), al_sym("x"), int64_t{0}),
                          sexp(al_sym(">="), al_sym("x"), al_sym("xmax"))
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_prim_oob"),
                          sexp(al_sym("ret"), int64_t{0})
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_sb_charge",
                      sexp(
                        al_sym("+"),
                        int64_t{1},
                        sexp(al_sym("*"), al_sym("cnt"), sexp(al_sym("+"), al_sym("rs"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_beam_step_run",
                    al_sym("ws"),
                    al_sym("b"),
                    al_sym("wq"),
                    al_sym("wf"),
                    al_sym("rs"),
                    al_sym("wg"),
                    sexp(al_sym("+"), al_sym("base"), int64_t{1}),
                    al_sym("cnt"),
                    al_sym("wk"),
                    al_sym("sl")
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// The pool walk of f32-beam-search and its builtin forms.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_beam_search_b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_pool_stamp",
      sexp(
        sexp(al_sym("vp"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("st"), al_sym("i64")),
        sexp(al_sym("g32"), al_sym("i64")),
        sexp(al_sym("idp"), al_sym("i64")),
        sexp(al_sym("xmax"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("v"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp"))),
          sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("st"))),
          sexp(al_sym("ip"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("idp"))),
          sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("v"), al_sym("i"), int64_t{4}, int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("x"), int64_t{0}),
                sexp(al_sym(">="), al_sym("x"), al_sym("xmax"))
              ),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("sext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i32"), al_sym("sp"), al_sym("x"), int64_t{4}, int64_t{0})
                      ),
                      al_sym("g32")
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                al_sym("sp"),
                al_sym("x"),
                int64_t{4},
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("g32"))
              ),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                al_sym("ip"),
                al_sym("w"),
                int64_t{4},
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i32"), al_sym("x"))
              ),
              sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("+"), al_sym("w"), al_sym("nw")))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("w"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_pool_merge",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("k"), al_sym("i64")),
        sexp(al_sym("rn"), al_sym("i64")),
        sexp(al_sym("cur"), al_sym("i64")),
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("idp"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("h"))),
          sexp(al_sym("n"), al_sym("i64"), al_sym("rn")),
          sexp(al_sym("c"), al_sym("i64"), al_sym("cur")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("w")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("key"),
                al_sym("f64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("bp")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("n"), al_sym("k")),
                sexp(
                  al_sym("f<"),
                  al_sym("key"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("hp"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{1}),
                    int64_t{16},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("j"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("<"), al_sym("n"), al_sym("k")),
                      al_sym("n"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("q"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("h"), sexp(al_sym("shl"), al_sym("j"), int64_t{4}))
                    )
                  ),
                  sexp(al_sym("go"), al_sym("i64"), int64_t{1})
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("go"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("j"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("pk"),
                        al_sym("f64"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("q"), int64_t{-16})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("f>"), al_sym("pk"), al_sym("key")),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("store"), al_sym("f64"), al_sym("q"), int64_t{0}, al_sym("pk")),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("q"),
                          int64_t{8},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("q"), int64_t{-8})
                        ),
                        sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("ptr+"), al_sym("q"), int64_t{-16})),
                        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
                      ),
                      sexp(al_sym("set!"), al_sym("go"), int64_t{0})
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("f64"), al_sym("q"), int64_t{0}, al_sym("key")),
                sexp(
                  al_sym("store"),
                  al_sym("f64"),
                  al_sym("q"),
                  int64_t{8},
                  sexp(
                    al_sym("i64->f64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("idp")),
                        al_sym("i"),
                        int64_t{4},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("n"), al_sym("k")),
                  sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("c")),
                  sexp(al_sym("set!"), al_sym("c"), al_sym("j"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("n"), int64_t{32}), al_sym("c"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_pool_run",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("wq"), al_sym("i64")),
        sexp(al_sym("wf"), al_sym("i64")),
        sexp(al_sym("rs"), al_sym("i64")),
        sexp(al_sym("wg"), al_sym("i64")),
        sexp(al_sym("gb"), al_sym("i64")),
        sexp(al_sym("gs"), al_sym("i64")),
        sexp(al_sym("umax"), al_sym("i64")),
        sexp(al_sym("sl"), al_sym("i64")),
        sexp(al_sym("xmax"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("buf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
          ),
          sexp(
            al_sym("ids"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2048}))
          ),
          sexp(al_sym("sa"), al_sym("i64"), sexp(al_sym("+"), al_sym("ws"), int64_t{11})),
          sexp(al_sym("ga"), al_sym("i64"), sexp(al_sym("+"), al_sym("wg"), int64_t{11})),
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("sa"), sexp(al_sym("shl"), al_sym("sl"), int64_t{3}))
          ),
          sexp(
            al_sym("g32"),
            al_sym("i64"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(
                al_sym("trunc"),
                al_sym("i32"),
                sexp(
                  al_sym("f64->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("sa")),
                    sexp(al_sym("-"), al_sym("sl"), int64_t{1}),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("sa")),
                al_sym("b"),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("ra"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("sa"),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("b"), int64_t{4}), int64_t{3})
            )
          ),
          sexp(
            al_sym("ng"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wg")), int64_t{3})
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(al_sym("rn"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("cur"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("uf"),
            al_sym("f64"),
            sexp(
              al_sym("loadx"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("sa")),
              sexp(al_sym("-"), al_sym("b"), int64_t{1}),
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(al_sym("go"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1d_beam_sort_run",
          al_sym("ws"),
          al_sym("b"),
          al_sym("k")
        ),
        sexp(
          al_sym("set!"),
          al_sym("rn"),
          sexp(
            al_sym("f64->i64"),
            sexp(
              al_sym("loadx"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("sa")),
              al_sym("b"),
              int64_t{8},
              int64_t{24}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("rn"), int64_t{0}),
            sexp(al_sym(">"), al_sym("rn"), al_sym("k"))
          ),
          sexp(al_sym("set!"), al_sym("rn"), al_sym("k"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("rn")),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("ra")),
            al_sym("j"),
            int64_t{16},
            int64_t{8},
            sexp(
              al_sym("fsub"),
              sexp(al_sym("f"), -1.0),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("ra")),
                al_sym("j"),
                int64_t{16},
                int64_t{8}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(al_sym("set!"), al_sym("cur"), al_sym("rn")),
        sexp(
          al_sym("if"),
          sexp(al_sym("f<"), al_sym("uf"), sexp(al_sym("f"), 0.0)),
          sexp(al_sym("set!"), al_sym("go"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("go"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("u"), al_sym("i64"), sexp(al_sym("f64->i64"), al_sym("uf")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("f64->bits"), sexp(al_sym("i64->f64"), al_sym("u"))),
                  sexp(al_sym("f64->bits"), al_sym("uf"))
                ),
                sexp(al_sym(">"), al_sym("u"), al_sym("umax"))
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
                  al_sym("base"),
                  al_sym("i64"),
                  sexp(al_sym("+"), al_sym("gb"), sexp(al_sym("*"), al_sym("u"), al_sym("gs")))
                ),
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("ga")),
                      al_sym("base"),
                      int64_t{4},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("w"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                  sexp(al_sym(">"), al_sym("cnt"), int64_t{512}),
                  sexp(
                    al_sym(">"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("base"), int64_t{1}), al_sym("cnt")),
                    al_sym("ng")
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(
                    al_sym("+"),
                    int64_t{1},
                    sexp(al_sym("*"), al_sym("cnt"), sexp(al_sym("+"), al_sym("rs"), int64_t{1}))
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("w"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_pool_stamp",
                  sexp(
                    al_sym("+"),
                    al_sym("ga"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("base"), int64_t{1}), int64_t{2})
                  ),
                  al_sym("cnt"),
                  al_sym("st"),
                  al_sym("g32"),
                  al_sym("ids"),
                  al_sym("xmax")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("w"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("w"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_f32_dots",
                    sexp(al_sym("+"), al_sym("wq"), int64_t{11}),
                    sexp(al_sym("+"), al_sym("wf"), int64_t{11}),
                    al_sym("rs"),
                    al_sym("rs"),
                    al_sym("ids"),
                    int64_t{0},
                    al_sym("w"),
                    al_sym("buf")
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("r"),
                    sexp(
                      al_sym("call"),
                      "rt_w1d_pool_merge",
                      al_sym("ra"),
                      al_sym("k"),
                      al_sym("rn"),
                      al_sym("cur"),
                      al_sym("buf"),
                      al_sym("ids"),
                      al_sym("w")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("rn"), sexp(al_sym("shr"), al_sym("r"), int64_t{32})),
                  sexp(
                    al_sym("set!"),
                    al_sym("cur"),
                    sexp(al_sym("and"), al_sym("r"), int64_t{4294967295LL})
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("cur"), al_sym("rn")),
                  sexp(
                    al_sym("f<"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("ra")),
                      al_sym("cur"),
                      int64_t{16},
                      int64_t{8}
                    ),
                    sexp(al_sym("f"), 0.0)
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("cur"), al_sym("rn")),
                sexp(al_sym("set!"), al_sym("go"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("uf"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("ra")),
                      al_sym("cur"),
                      int64_t{16},
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("ra")),
                    al_sym("cur"),
                    int64_t{16},
                    int64_t{8},
                    sexp(al_sym("fsub"), sexp(al_sym("f"), -1.0), al_sym("uf"))
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                )
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("rn")),
          sexp(
            al_sym("storex"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("ra")),
            al_sym("j"),
            int64_t{16},
            int64_t{8},
            sexp(
              al_sym("fsub"),
              sexp(al_sym("f"), -1.0),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("ra")),
                al_sym("j"),
                int64_t{16},
                int64_t{8}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(al_sym("call-void"), "rt_w1d_pairs_reverse", al_sym("ra"), al_sym("rn")),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          al_sym("b"),
          int64_t{8},
          int64_t{8},
          sexp(al_sym("f"), 0.0)
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          al_sym("b"),
          int64_t{8},
          int64_t{24},
          sexp(al_sym("i64->f64"), al_sym("rn"))
        ),
        sexp(
          al_sym("storex"),
          al_sym("f64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          sexp(al_sym("-"), al_sym("b"), int64_t{1}),
          int64_t{8},
          int64_t{0},
          sexp(al_sym("f"), -1.0)
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    al_sym("__beam_b__"),
    al_sym("__beam_fbip__")
  );
}

/// Builds the copying and in-place FBIP entry routines for `f32-beam-search`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_beam_entries() {
  const auto params = sexp(
    sexp(al_sym("s"), al_sym("val")),
    sexp(al_sym("b_v"), al_sym("val")),
    sexp(al_sym("q"), al_sym("val")),
    sexp(al_sym("fl"), al_sym("val")),
    sexp(al_sym("rs_v"), al_sym("val")),
    sexp(al_sym("g"), al_sym("val")),
    sexp(al_sym("gb_v"), al_sym("val")),
    sexp(al_sym("gs_v"), al_sym("val")),
    sexp(al_sym("skip"), al_sym("val")),
    sexp(al_sym("sl_v"), al_sym("val"))
  );
  const auto run_call = sexp(
    al_sym("call"),
    "rt_w1d_beam_search_run",
    sexp(al_sym("val->i64"), al_sym("__target__")),
    sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
    sexp(al_sym("val->i64"), al_sym("q")),
    sexp(al_sym("val->i64"), al_sym("fl")),
    sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
    sexp(al_sym("val->i64"), al_sym("g")),
    sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("gb_v")), int64_t{3}),
    sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("gs_v")), int64_t{3}),
    sexp(al_sym("val->i64"), al_sym("skip")),
    sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sl_v")), int64_t{3}),
    al_sym("lim")
  );
  return al_cons(xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("routine"),
      "rt_b_f32_beam_search",
      al_sym("__params__"),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_beam_search_chk",
              al_sym("s"),
              al_sym("b_v"),
              al_sym("q"),
              al_sym("fl"),
              al_sym("rs_v"),
              al_sym("g"),
              al_sym("gb_v"),
              al_sym("gs_v"),
              al_sym("skip"),
              al_sym("sl_v")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("lim"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("c"), al_sym("val"), sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("__run__"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    ),
    al_list(
      al_cons(al_sym("__params__"), params),
      al_cons(al_sym("__run__"), xa_air_rt_pal_ffi_sub(run_call, sexp(al_cons(al_sym("__target__"), al_sym("c")))))
    )
  ), xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("routine"),
      "rt_fbip_f32_beam_search",
      al_sym("__params__"),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_b_f32_beam_search",
          al_sym("s"),
          al_sym("b_v"),
          al_sym("q"),
          al_sym("fl"),
          al_sym("rs_v"),
          al_sym("g"),
          al_sym("gb_v"),
          al_sym("gs_v"),
          al_sym("skip"),
          al_sym("sl_v")
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_beam_search_chk",
              al_sym("s"),
              al_sym("b_v"),
              al_sym("q"),
              al_sym("fl"),
              al_sym("rs_v"),
              al_sym("g"),
              al_sym("gb_v"),
              al_sym("gs_v"),
              al_sym("skip"),
              al_sym("sl_v")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("lim"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("__run__"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(al_sym("ret"), al_sym("s"))
      )
    ),
    al_list(
      al_cons(al_sym("__params__"), params),
      al_cons(al_sym("__run__"), xa_air_rt_pal_ffi_sub(run_call, sexp(al_cons(al_sym("__target__"), al_sym("s")))))
    )
  ));
}

/// Returns the f32-beam-search routines (argument checks, heap and pool walks, builtin forms).
[[nodiscard]] AlVal xa_air_rt_w1d_beam_search_routines() {
  const auto ents = xa_air_rt_w1d_beam_entries();
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_beam_search_a(),
      xa_air_rt_pal_ffi_sub(
        xa_air_rt_w1d_beam_search_b(),
        al_list(
          al_cons(al_sym("__beam_b__"), al_head(ents)),
          al_cons(al_sym("__beam_fbip__"), al_tail(ents))
        )
      )
    )
  );
}

/// Argument checks and kernels of the code row scans.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_code_scan_a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_code_rows_chk",
      sexp(
        sexp(al_sym("c"), al_sym("val")),
        sexp(al_sym("w_v"), al_sym("val")),
        sexp(al_sym("st_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("c"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("out")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wc"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wc")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_u8v", al_sym("wc")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wo"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wo")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("wo")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("w_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("st_v")),
                  sexp(al_sym("val->i64"), al_sym("cnt_v"))
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("w_v")), int64_t{3})
            ),
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("st_v")), int64_t{3})
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
            ),
            sexp(
              al_sym("nc"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wc")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("w"), int64_t{0}),
              sexp(al_sym("<"), al_sym("st"), int64_t{0}),
              sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
              sexp(
                al_sym(">"),
                al_sym("cnt"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wo")), int64_t{3})
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("w"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("st"), al_sym("nc")),
                  sexp(
                    al_sym(">"),
                    sexp(al_sym("+"), al_sym("st"), al_sym("cnt")),
                    sexp(al_sym("udiv"), al_sym("nc"), al_sym("w"))
                  )
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(
                  al_sym("+"),
                  al_sym("cnt"),
                  sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("cnt"), al_sym("w")), int64_t{3})
                )
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ham_chk",
      sexp(
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("c"), al_sym("val")),
        sexp(al_sym("nb_v"), al_sym("val")),
        sexp(al_sym("st_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wq"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("q")))),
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
              int64_t{248}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_u8v", al_sym("wq")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_code_rows_chk",
              al_sym("c"),
              al_sym("nb_v"),
              al_sym("st_v"),
              al_sym("cnt_v"),
              al_sym("out")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("nb_v")), int64_t{3}),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wq")), int64_t{3})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_adc_chk",
      sexp(
        sexp(al_sym("c"), al_sym("val")),
        sexp(al_sym("m_v"), al_sym("val")),
        sexp(al_sym("lut"), al_sym("val")),
        sexp(al_sym("st_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("out"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lut")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wl"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wl")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64v", al_sym("wl")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_code_rows_chk",
              al_sym("c"),
              al_sym("m_v"),
              al_sym("st_v"),
              al_sym("cnt_v"),
              al_sym("out")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("m_v")), int64_t{3}),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wl")), int64_t{3}),
              int64_t{8}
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
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_ham_run",
      sexp(
        sexp(al_sym("qp"), al_sym("i64")),
        sexp(al_sym("cp"), al_sym("i64")),
        sexp(al_sym("nb"), al_sym("i64")),
        sexp(al_sym("st"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("o"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("op"))),
          sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("and"), al_sym("nb"), int64_t{-8})),
          sexp(
            al_sym("rp"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("cp"), sexp(al_sym("*"), al_sym("st"), al_sym("nb")))
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("d"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("lim")),
              sexp(
                al_sym("set!"),
                al_sym("d"),
                sexp(
                  al_sym("+"),
                  al_sym("d"),
                  sexp(
                    al_sym("popcnt"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("qp"), al_sym("j"))),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("rp"), al_sym("j"))),
                        int64_t{0}
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("nb")),
              sexp(
                al_sym("set!"),
                al_sym("d"),
                sexp(
                  al_sym("+"),
                  al_sym("d"),
                  sexp(
                    al_sym("popcnt"),
                    sexp(
                      al_sym("xor"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("qp"), al_sym("j"))),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("rp"), al_sym("j"))),
                          int64_t{0}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("o"),
              al_sym("i"),
              int64_t{8},
              int64_t{0},
              sexp(al_sym("i64->f64"), al_sym("d"))
            )
          ),
          sexp(al_sym("set!"), al_sym("rp"), sexp(al_sym("+"), al_sym("rp"), al_sym("nb"))),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_adc_run",
      sexp(
        sexp(al_sym("cp"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64")),
        sexp(al_sym("lp"), al_sym("i64")),
        sexp(al_sym("st"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("op"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("o"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("op"))),
          sexp(al_sym("l"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("lp"))),
          sexp(
            al_sym("rp"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("cp"), sexp(al_sym("*"), al_sym("st"), al_sym("m")))
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("r"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rp"))),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("s0"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("s1"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("s2"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("s3"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("s0"),
                sexp(
                  al_sym("fadd"),
                  al_sym("s0"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("l"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i8"), al_sym("r"), al_sym("j"), int64_t{1}, int64_t{0})
                      )
                    ),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s1"),
                sexp(
                  al_sym("fadd"),
                  al_sym("s1"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("l"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), int64_t{1}), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          al_sym("r"),
                          sexp(al_sym("+"), al_sym("j"), int64_t{1}),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s2"),
                sexp(
                  al_sym("fadd"),
                  al_sym("s2"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("l"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), int64_t{2}), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          al_sym("r"),
                          sexp(al_sym("+"), al_sym("j"), int64_t{2}),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("s3"),
                sexp(
                  al_sym("fadd"),
                  al_sym("s3"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("l"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), int64_t{3}), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          al_sym("r"),
                          sexp(al_sym("+"), al_sym("j"), int64_t{3}),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{4}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("j"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("s0"),
                sexp(
                  al_sym("fadd"),
                  al_sym("s0"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("l"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), al_sym("j"), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("loadx"), al_sym("i8"), al_sym("r"), al_sym("j"), int64_t{1}, int64_t{0})
                      )
                    ),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), sexp(al_sym("+"), al_sym("j"), int64_t{1}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("s1"),
                sexp(
                  al_sym("fadd"),
                  al_sym("s1"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("l"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), int64_t{1}), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          al_sym("r"),
                          sexp(al_sym("+"), al_sym("j"), int64_t{1}),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), sexp(al_sym("+"), al_sym("j"), int64_t{2}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("s2"),
                sexp(
                  al_sym("fadd"),
                  al_sym("s2"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("f64"),
                    al_sym("l"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("j"), int64_t{2}), int64_t{8}),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i8"),
                          al_sym("r"),
                          sexp(al_sym("+"), al_sym("j"), int64_t{2}),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    ),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("o"),
              al_sym("i"),
              int64_t{8},
              int64_t{0},
              sexp(
                al_sym("fadd"),
                sexp(al_sym("fadd"), al_sym("s0"), al_sym("s1")),
                sexp(al_sym("fadd"), al_sym("s2"), al_sym("s3"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("rp"), sexp(al_sym("+"), al_sym("rp"), al_sym("m"))),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Public code row scan builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_code_scan_b() {
  return xa_air_rt_w1d_concat(
    xa_air_rt_sub_rows(
      sexp(
        sexp(
          al_sym("routine"),
          al_sym("__bnm__"),
          sexp(
            sexp(al_sym("__a1__"), al_sym("val")),
            sexp(al_sym("__a2__"), al_sym("val")),
            sexp(al_sym("__a3__"), al_sym("val")),
            sexp(al_sym("st_v"), al_sym("val")),
            sexp(al_sym("cnt_v"), al_sym("val")),
            sexp(al_sym("out"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                al_sym("__chk__"),
                al_sym("__a1__"),
                al_sym("__a2__"),
                al_sym("__a3__"),
                al_sym("st_v"),
                al_sym("cnt_v"),
                al_sym("out")
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("o"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("out"))
              )
            ),
            sexp(
              al_sym("call-void"),
              al_sym("__run__"),
              al_sym("__r1__"),
              al_sym("__r2__"),
              al_sym("__r3__"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("st_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("o")), int64_t{11})
            ),
            sexp(al_sym("ret"), al_sym("o"))
          )
        ),
        sexp(
          al_sym("routine"),
          al_sym("__fnm__"),
          sexp(
            sexp(al_sym("__a1__"), al_sym("val")),
            sexp(al_sym("__a2__"), al_sym("val")),
            sexp(al_sym("__a3__"), al_sym("val")),
            sexp(al_sym("st_v"), al_sym("val")),
            sexp(al_sym("cnt_v"), al_sym("val")),
            sexp(al_sym("out"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("if"),
            al_sym("__guard__"),
            sexp(
              al_sym("tailcall"),
              al_sym("__bnm__"),
              al_sym("__a1__"),
              al_sym("__a2__"),
              al_sym("__a3__"),
              al_sym("st_v"),
              al_sym("cnt_v"),
              al_sym("out")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                al_sym("__chk__"),
                al_sym("__a1__"),
                al_sym("__a2__"),
                al_sym("__a3__"),
                al_sym("st_v"),
                al_sym("cnt_v"),
                al_sym("out")
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("call-void"),
            al_sym("__run__"),
            al_sym("__r1__"),
            al_sym("__r2__"),
            al_sym("__r3__"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("st_v")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
            sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{11})
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      ),
      sexp(
        al_sym("__bnm__"),
        al_sym("__fnm__"),
        al_sym("__a1__"),
        al_sym("__a2__"),
        al_sym("__a3__"),
        al_sym("__chk__"),
        al_sym("__run__"),
        al_sym("__r1__"),
        al_sym("__r2__"),
        al_sym("__r3__"),
        al_sym("__guard__")
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_b_u8_vec_hamming_rows",
          "rt_fbip_u8_vec_hamming_rows",
          al_sym("q"),
          al_sym("c"),
          al_sym("nb_v"),
          "rt_w1d_ham_chk",
          "rt_w1d_ham_run",
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("q")), int64_t{11}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("c")), int64_t{11}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("nb_v")), int64_t{3}),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("out")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_u8_vec_adc_rows",
          "rt_fbip_u8_vec_adc_rows",
          al_sym("c"),
          al_sym("m_v"),
          al_sym("lut"),
          "rt_w1d_adc_chk",
          "rt_w1d_adc_run",
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("c")), int64_t{11}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("m_v")), int64_t{3}),
          sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("lut")), int64_t{11}),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("=="),
              sexp(al_sym("val->i64"), al_sym("out")),
              sexp(al_sym("val->i64"), al_sym("lut"))
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("out")),
              int64_t{0}
            )
          )
        )
      ),
      nullptr
    )
  );
}

/// Returns the compact-code row scan routines (u8-vec-hamming-rows, u8-vec-adc-rows).
[[nodiscard]] AlVal xa_air_rt_w1d_code_scan_routines() {
  return xa_air_rt_w1d_concat(al_list(xa_air_rt_w1d_code_scan_a(), xa_air_rt_w1d_code_scan_b()));
}

/// Rectangle geometry, overlap-safe move and row-copy kernels shared by the 2D byte copies.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_u8_2d_a() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_span2d_ok",
      sexp(
        sexp(al_sym("len"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64")),
        sexp(al_sym("st"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("rows"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("len"), al_sym("off")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("w"), al_sym("rem")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("rows"), int64_t{1}),
            sexp(al_sym("=="), al_sym("st"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("u<="),
              sexp(al_sym("-"), al_sym("rows"), int64_t{1}),
              sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("rem"), al_sym("w")), al_sym("st"))
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_mul_sat62",
      sexp(sexp(al_sym("a"), al_sym("i64")), sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("a"), int64_t{0}),
          sexp(al_sym("=="), al_sym("b"), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("u>"),
          al_sym("a"),
          sexp(al_sym("udiv"), int64_t{4611686018427387904LL}, al_sym("b"))
        ),
        sexp(al_sym("ret"), int64_t{4611686018427387904LL})
      ),
      sexp(al_sym("ret"), sexp(al_sym("*"), al_sym("a"), al_sym("b")))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_u8_move",
      sexp(
        sexp(al_sym("d"), al_sym("i64")),
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("d"), al_sym("s")),
          sexp(al_sym("=="), al_sym("n"), int64_t{0})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("s"), al_sym("n")), al_sym("d")),
          sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), al_sym("n")), al_sym("s"))
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("d")),
            sexp(al_sym("i64->ptr"), al_sym("s")),
            al_sym("n")
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("d"), al_sym("s")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("gap"), al_sym("i64"), sexp(al_sym("-"), al_sym("s"), al_sym("d"))),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("gap"), int64_t{64}),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("k"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("gap"), sexp(al_sym("-"), al_sym("n"), al_sym("i"))),
                      al_sym("gap"),
                      sexp(al_sym("-"), al_sym("n"), al_sym("i"))
                    )
                  )
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("i"))),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("s"), al_sym("i"))),
                  al_sym("k")
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("k")))
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("n")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("i"))),
                  int64_t{0},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("s"), al_sym("i"))),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("u<"), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("i"))),
                  int64_t{0},
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("s"), al_sym("i"))),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("gap"), al_sym("i64"), sexp(al_sym("-"), al_sym("d"), al_sym("s"))),
            sexp(al_sym("j"), al_sym("i64"), al_sym("n"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("gap"), int64_t{64}),
            sexp(
              al_sym("while"),
              sexp(al_sym("u>"), al_sym("j"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("k"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("gap"), al_sym("j")),
                      al_sym("gap"),
                      al_sym("j")
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), al_sym("k"))),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("j"))),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("s"), al_sym("j"))),
                  al_sym("k")
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("while"),
                sexp(al_sym("u>="), al_sym("j"), int64_t{8}),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{8})),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("j"))),
                  int64_t{0},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("s"), al_sym("j"))),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("u>"), al_sym("j"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1})),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("j"))),
                  int64_t{0},
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("s"), al_sym("j"))),
                    int64_t{0}
                  )
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_blit2d_rows",
      sexp(
        sexp(al_sym("dp"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("sp"), al_sym("i64")),
        sexp(al_sym("sst"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("rows"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("dst"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("s1"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("sp"),
                sexp(al_sym("*"), sexp(al_sym("-"), al_sym("rows"), int64_t{1}), al_sym("sst"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("w"), int64_t{32}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1f_u8_copy_avx", al_sym("dp"), al_sym("s1"), al_sym("w"))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("dp")),
            sexp(al_sym("i64->ptr"), al_sym("s1")),
            al_sym("w")
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("dst"), al_sym("w")),
              al_sym("dst"),
              al_sym("w")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("k"), int64_t{32}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1f_blit2d_rows_avx",
            al_sym("dp"),
            al_sym("dst"),
            al_sym("sp"),
            al_sym("sst"),
            al_sym("w"),
            al_sym("rows")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("r"), al_sym("i64"), al_sym("rows")),
            sexp(al_sym("d"), al_sym("i64"), al_sym("dp")),
            sexp(al_sym("s"), al_sym("i64"), al_sym("sp"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("r"), int64_t{1}),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("d")),
              sexp(al_sym("i64->ptr"), al_sym("s")),
              al_sym("k")
            ),
            sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), al_sym("dst"))),
            sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), al_sym("sst"))),
            sexp(al_sym("set!"), al_sym("r"), sexp(al_sym("-"), al_sym("r"), int64_t{1}))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("d")),
            sexp(al_sym("i64->ptr"), al_sym("s")),
            al_sym("w")
          )
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_blit2d_self",
      sexp(
        sexp(al_sym("d"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("i64")),
        sexp(al_sym("soff"), al_sym("i64")),
        sexp(al_sym("st"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("rows"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("st"), al_sym("w")),
        sexp(
          al_sym("call-void"),
          "rt_w1d_u8_move",
          sexp(
            al_sym("+"),
            sexp(al_sym("val->i64"), al_sym("d")),
            sexp(al_sym("+"), int64_t{11}, al_sym("doff"))
          ),
          sexp(
            al_sym("+"),
            sexp(al_sym("val->i64"), al_sym("d")),
            sexp(al_sym("+"), int64_t{11}, al_sym("soff"))
          ),
          sexp(
            al_sym("+"),
            sexp(al_sym("*"), sexp(al_sym("-"), al_sym("rows"), int64_t{1}), al_sym("st")),
            al_sym("w")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("doff"), al_sym("soff")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("rows")),
              sexp(
                al_sym("call-void"),
                "rt_w1d_u8_move",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("d")),
                  sexp(
                    al_sym("+"),
                    int64_t{11},
                    sexp(al_sym("+"), al_sym("doff"), sexp(al_sym("*"), al_sym("i"), al_sym("st")))
                  )
                ),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("d")),
                  sexp(
                    al_sym("+"),
                    int64_t{11},
                    sexp(al_sym("+"), al_sym("soff"), sexp(al_sym("*"), al_sym("i"), al_sym("st")))
                  )
                ),
                al_sym("w")
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), al_sym("rows"))),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("i"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1})),
              sexp(
                al_sym("call-void"),
                "rt_w1d_u8_move",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("d")),
                  sexp(
                    al_sym("+"),
                    int64_t{11},
                    sexp(al_sym("+"), al_sym("doff"), sexp(al_sym("*"), al_sym("i"), al_sym("st")))
                  )
                ),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("d")),
                  sexp(
                    al_sym("+"),
                    int64_t{11},
                    sexp(al_sym("+"), al_sym("soff"), sexp(al_sym("*"), al_sym("i"), al_sym("st")))
                  )
                ),
                al_sym("w")
              )
            )
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("d"))
    )
  );
}

/// Checked entries of the 2D byte copies: copying (rt_b_*) and in-place FBIP (rt_fbip_*, affine destination) forms.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_u8_2d_b() {
  const auto cp_tmpl = sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("total"),
        al_sym("i64"),
        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("__len__"), int64_t{23}), int64_t{-8})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
      sexp(
        al_sym("call-void"),
        "rt_w1d_sb_charge",
        sexp(
          al_sym("+"),
          int64_t{1},
          sexp(
            al_sym("shr"),
            sexp(
              al_sym("+"),
              al_sym("total"),
              sexp(al_sym("call"), "rt_w1d_mul_sat62", al_sym("r"), al_sym("__wid__"))
            ),
            int64_t{6}
          )
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("obj"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("src"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("__vec__")), int64_t{5})
        )
      ),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), int64_t{8})),
        sexp(al_sym("-"), al_sym("total"), int64_t{8})
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("obj")),
        int64_t{0},
        sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("total"), int64_t{8}), int64_t{248})
      )
    )
  );
  const auto copy_wrap = xa_air_rt_sub_rows(
    sexp(
      al_sym("routine"),
      al_sym("__nm__"),
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off"), al_sym("val")),
        sexp(al_sym("st"), al_sym("val")),
        sexp(al_sym("rows"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_u8_copy_str_2d",
        al_sym("v"),
        al_sym("off"),
        al_sym("st"),
        al_sym("rows"),
        al_sym("s"),
        al_sym("__af__")
      )
    ),
    sexp(al_sym("__nm__"), al_sym("__af__")),
    sexp(
      sexp(al_sym("routine"), "rt_b_u8_vec_copy_str_2d", int64_t{0}),
      sexp(al_sym("routine"), "rt_fbip_u8_vec_copy_str_2d", int64_t{1})
    ),
    nullptr
  );
  const auto blit_wrap = xa_air_rt_sub_rows(
    sexp(
      al_sym("routine"),
      al_sym("__nm__"),
      sexp(
        sexp(al_sym("d"), al_sym("val")),
        sexp(al_sym("doff"), al_sym("val")),
        sexp(al_sym("dst"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("soff"), al_sym("val")),
        sexp(al_sym("sst"), al_sym("val")),
        sexp(al_sym("w"), al_sym("val")),
        sexp(al_sym("rows"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_u8_blit_2d",
        al_sym("__af__"),
        al_sym("d"),
        al_sym("doff"),
        al_sym("dst"),
        al_sym("s"),
        al_sym("soff"),
        al_sym("sst"),
        al_sym("w"),
        al_sym("rows")
      )
    ),
    sexp(al_sym("__nm__"), al_sym("__af__")),
    sexp(
      sexp(al_sym("routine"), "rt_b_u8_vec_blit_2d", int64_t{0}),
      sexp(al_sym("routine"), "rt_fbip_u8_vec_blit_2d", int64_t{1})
    ),
    nullptr
  );
  const auto core = xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_u8_copy_str_2d",
        sexp(
          sexp(al_sym("v"), al_sym("val")),
          sexp(al_sym("off"), al_sym("val")),
          sexp(al_sym("st_v"), al_sym("val")),
          sexp(al_sym("rows_v"), al_sym("val")),
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("affine"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{5}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("vw"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("vw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("vw"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{7}),
              int64_t{2}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("off")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("st_v")),
                    sexp(al_sym("val->i64"), al_sym("rows_v"))
                  )
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("i"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off")), int64_t{3})
              ),
              sexp(
                al_sym("st"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("st_v")), int64_t{3})
              ),
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rows_v")), int64_t{3})
              ),
              sexp(
                al_sym("len"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("vw")), int64_t{3})
              ),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("s"))),
                  int64_t{6}
                )
              ),
              sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
              sexp(al_sym("obj"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("st"), int64_t{0}),
                sexp(al_sym("<"), al_sym("r"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("i"), al_sym("len"))
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                sexp(al_sym("=="), al_sym("n"), int64_t{0})
              ),
              sexp(al_sym("ret"), al_sym("v"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_span2d_ok",
                  al_sym("len"),
                  al_sym("i"),
                  al_sym("st"),
                  al_sym("n"),
                  al_sym("r")
                ),
                int64_t{0}
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_vec_writable",
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("obj"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              al_sym("__cp_str__")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_blit2d_rows",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("res")),
                  sexp(al_sym("+"), int64_t{11}, al_sym("i"))
                ),
                al_sym("st"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{14}),
                int64_t{0},
                al_sym("n"),
                al_sym("r")
              ),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_u8_blit_2d",
        sexp(
          sexp(al_sym("affine"), al_sym("i64")),
          sexp(al_sym("d"), al_sym("val")),
          sexp(al_sym("doff_v"), al_sym("val")),
          sexp(al_sym("dst_v"), al_sym("val")),
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("soff_v"), al_sym("val")),
          sexp(al_sym("sst_v"), al_sym("val")),
          sexp(al_sym("w_v"), al_sym("val")),
          sexp(al_sym("rows_v"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("dw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("d"))),
            sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("dw"), int64_t{7}), int64_t{5}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("dw"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{5}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{248}
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_u8v_val", al_sym("sw"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("doff_v")),
                    sexp(al_sym("val->i64"), al_sym("dst_v"))
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("val->i64"), al_sym("soff_v")),
                      sexp(al_sym("val->i64"), al_sym("sst_v"))
                    ),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("val->i64"), al_sym("w_v")),
                      sexp(al_sym("val->i64"), al_sym("rows_v"))
                    )
                  )
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("doff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("doff_v")), int64_t{3})
              ),
              sexp(
                al_sym("dst"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dst_v")), int64_t{3})
              ),
              sexp(
                al_sym("soff"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("soff_v")), int64_t{3})
              ),
              sexp(
                al_sym("sst"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sst_v")), int64_t{3})
              ),
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("w_v")), int64_t{3})
              ),
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rows_v")), int64_t{3})
              ),
              sexp(
                al_sym("dlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dw")), int64_t{3})
              ),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sw")), int64_t{3})
              ),
              sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
              sexp(
                al_sym("same"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("dw"), al_sym("sw")),
                  int64_t{1},
                  int64_t{0}
                )
              ),
              sexp(al_sym("reuse"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("obj"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("dst"), int64_t{0}),
                sexp(al_sym("<"), al_sym("sst"), int64_t{0}),
                sexp(al_sym("<"), al_sym("w"), int64_t{0}),
                sexp(al_sym("<"), al_sym("r"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("doff"), al_sym("dlen")),
                sexp(al_sym("u>"), al_sym("soff"), al_sym("slen"))
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                sexp(al_sym("=="), al_sym("w"), int64_t{0})
              ),
              sexp(al_sym("ret"), al_sym("d"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_span2d_ok",
                    al_sym("dlen"),
                    al_sym("doff"),
                    al_sym("dst"),
                    al_sym("w"),
                    al_sym("r")
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_span2d_ok",
                    al_sym("slen"),
                    al_sym("soff"),
                    al_sym("sst"),
                    al_sym("w"),
                    al_sym("r")
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("same"), int64_t{1}),
                sexp(al_sym("=="), al_sym("doff"), al_sym("soff")),
                sexp(al_sym("=="), al_sym("dst"), al_sym("sst"))
              ),
              sexp(al_sym("ret"), al_sym("d"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("affine"), int64_t{0}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_vec_writable",
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("d")), int64_t{5})
                  ),
                  int64_t{1}
                )
              ),
              sexp(al_sym("set!"), al_sym("reuse"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("reuse"), int64_t{1}),
                sexp(al_sym("=="), al_sym("same"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("dst"), al_sym("sst")),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_blit2d_self",
                  al_sym("d"),
                  al_sym("doff"),
                  al_sym("soff"),
                  al_sym("dst"),
                  al_sym("w"),
                  al_sym("r")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("u<"),
                      al_sym("soff"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          al_sym("doff"),
                          sexp(al_sym("*"), sexp(al_sym("-"), al_sym("r"), int64_t{1}), al_sym("dst"))
                        ),
                        al_sym("w")
                      )
                    ),
                    sexp(
                      al_sym("u<"),
                      al_sym("doff"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("+"),
                          al_sym("soff"),
                          sexp(al_sym("*"), sexp(al_sym("-"), al_sym("r"), int64_t{1}), al_sym("sst"))
                        ),
                        al_sym("w")
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("reuse"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("reuse"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("obj"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("d")), int64_t{5})
              ),
              al_sym("__cp_blit__")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("obj"), int64_t{5}))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_blit2d_rows",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("res")),
                  sexp(al_sym("+"), int64_t{11}, al_sym("doff"))
                ),
                al_sym("dst"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("val->i64"), al_sym("s")),
                  sexp(al_sym("+"), int64_t{11}, al_sym("soff"))
                ),
                al_sym("sst"),
                al_sym("w"),
                al_sym("r")
              ),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__cp_str__"), xa_air_rt_pal_ffi_sub(
        cp_tmpl,
        sexp(
          al_cons(al_sym("__len__"), al_sym("len")),
          al_cons(al_sym("__wid__"), al_sym("n")),
          al_cons(al_sym("__vec__"), al_sym("v"))
        )
      )),
      al_cons(al_sym("__cp_blit__"), xa_air_rt_pal_ffi_sub(
        cp_tmpl,
        sexp(
          al_cons(al_sym("__len__"), al_sym("dlen")),
          al_cons(al_sym("__wid__"), al_sym("w")),
          al_cons(al_sym("__vec__"), al_sym("d"))
        )
      ))
    )
  );
  return xa_air_rt_w1d_concat(al_list(al_list(al_head(core)), copy_wrap, al_tail(core), blit_wrap));
}

/// Returns the 2D byte copy routines (u8-vec-copy-str-2d, u8-vec-blit-2d).
[[nodiscard]] AlVal xa_air_rt_w1d_u8_2d_routines() {
  return xa_air_rt_w1d_concat(al_list(xa_air_rt_w1d_u8_2d_a(), xa_air_rt_w1d_u8_2d_b()));
}

/// Diversity-pruning neighbor selection (the HNSW/NSG/Vamana heuristic) and its builtin forms.
[[nodiscard]] AlVal xa_air_rt_w1d_rng() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_rng_chk",
      sexp(
        sexp(al_sym("g"), al_sym("val")),
        sexp(al_sym("ob_v"), al_sym("val")),
        sexp(al_sym("mt_v"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("qadd"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("mc_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wg"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("g"))),
          sexp(al_sym("wq"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("qadd"))),
          sexp(al_sym("wf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fl")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wg"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wg")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("wg")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_w1d_beam_chk", al_sym("s"), al_sym("b_v")),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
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
              int64_t{216}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f64", al_sym("wq")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wf"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wf")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{88}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_f32v", al_sym("wf")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("val->i64"), al_sym("ob_v")),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("val->i64"), al_sym("mt_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("dim_v")),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("val->i64"), al_sym("rs_v")),
                      sexp(al_sym("val->i64"), al_sym("mc_v"))
                    )
                  )
                )
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ob"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ob_v")), int64_t{3})
            ),
            sexp(
              al_sym("mt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mt_v")), int64_t{3})
            ),
            sexp(
              al_sym("dim"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3})
            ),
            sexp(
              al_sym("rs"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3})
            ),
            sexp(
              al_sym("mc"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mc_v")), int64_t{3})
            ),
            sexp(
              al_sym("ng"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wg")), int64_t{3})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("ob"), int64_t{0}),
              sexp(al_sym("<"), al_sym("mt"), int64_t{0}),
              sexp(al_sym(">"), al_sym("mt"), int64_t{512}),
              sexp(al_sym(">"), al_sym("ob"), al_sym("ng")),
              sexp(al_sym(">="), sexp(al_sym("+"), al_sym("ob"), al_sym("mt")), al_sym("ng")),
              sexp(al_sym("<"), al_sym("dim"), int64_t{0}),
              sexp(al_sym("<="), al_sym("rs"), al_sym("dim")),
              sexp(
                al_sym(">"),
                al_sym("rs"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wf")), int64_t{3})
              ),
              sexp(al_sym("<"), al_sym("mc"), int64_t{0}),
              sexp(al_sym(">"), al_sym("mc"), int64_t{2})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(
                al_sym("+"),
                int64_t{1},
                sexp(
                  al_sym("*"),
                  sexp(
                    al_sym("f64->i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("f64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{11})
                      ),
                      sexp(
                        al_sym("shl"),
                        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
                        int64_t{3}
                      )
                    )
                  ),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("+"), al_sym("mt"), int64_t{1}),
                    sexp(al_sym("+"), al_sym("dim"), int64_t{1})
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_rng_keep",
      sexp(
        sexp(al_sym("bp"), al_sym("i64")),
        sexp(al_sym("np"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("cx"), al_sym("f64")),
        sexp(al_sym("wgt"), al_sym("f64")),
        sexp(al_sym("dq"), al_sym("f64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("b"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("bp"))),
          sexp(al_sym("nb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("np"))),
          sexp(al_sym("j"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("n")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("nv"),
                al_sym("f64"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("nb"), int64_t{0})
              ),
              sexp(
                al_sym("dv"),
                al_sym("f64"),
                sexp(al_sym("load"), al_sym("f64"), al_sym("b"), int64_t{0})
              ),
              sexp(al_sym("t1"), al_sym("f64"), sexp(al_sym("fadd"), al_sym("cx"), al_sym("nv"))),
              sexp(al_sym("t2"), al_sym("f64"), sexp(al_sym("fmul"), al_sym("wgt"), al_sym("dv"))),
              sexp(al_sym("d"), al_sym("f64"), sexp(al_sym("fsub"), al_sym("t1"), al_sym("t2")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("f<"), al_sym("d"), al_sym("dq")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("ptr+"), al_sym("b"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("nb"), sexp(al_sym("ptr+"), al_sym("nb"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_rng_run",
      sexp(
        sexp(al_sym("wg"), al_sym("i64")),
        sexp(al_sym("ob"), al_sym("i64")),
        sexp(al_sym("mt"), al_sym("i64")),
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("qadd"), al_sym("f64")),
        sexp(al_sym("wf"), al_sym("i64")),
        sexp(al_sym("dim"), al_sym("i64")),
        sexp(al_sym("rs"), al_sym("i64")),
        sexp(al_sym("mc"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{11}))
          ),
          sexp(
            al_sym("k"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{0})
            )
          ),
          sexp(
            al_sym("rp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("b"), int64_t{4}), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("gp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wg"), int64_t{11}))
          ),
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("+"), al_sym("wf"), int64_t{11})),
          sexp(
            al_sym("nf"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wf")), int64_t{3})
          ),
          sexp(
            al_sym("mx0"),
            al_sym("i64"),
            sexp(
              al_sym("udiv"),
              sexp(al_sym("-"), al_sym("nf"), sexp(al_sym("+"), al_sym("dim"), int64_t{1})),
              al_sym("rs")
            )
          ),
          sexp(
            al_sym("maxx"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("mx0"), int64_t{2147483647}),
              int64_t{2147483647},
              al_sym("mx0")
            )
          ),
          sexp(al_sym("rb4"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rs"), int64_t{2})),
          sexp(
            al_sym("wgt"),
            al_sym("f64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mc"), int64_t{0}),
              sexp(al_sym("f"), 2.0),
              sexp(al_sym("f"), 1.0)
            )
          ),
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4096})),
          sexp(al_sym("nbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4096})),
          sexp(al_sym("nsel"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("i"), al_sym("k")),
            sexp(al_sym("<"), al_sym("nsel"), al_sym("mt"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("key"),
                al_sym("f64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("rp"), al_sym("i"), int64_t{16}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("f<"), al_sym("key"), sexp(al_sym("f"), 1.0e+299)),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("xf"),
                    al_sym("f64"),
                    sexp(al_sym("loadx"), al_sym("f64"), al_sym("rp"), al_sym("i"), int64_t{16}, int64_t{8})
                  ),
                  sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("f64->i64"), al_sym("xf"))),
                  sexp(al_sym("dq"), al_sym("f64"), sexp(al_sym("fadd"), al_sym("key"), al_sym("qadd"))),
                  sexp(al_sym("keep"), al_sym("i64"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("f64->bits"), sexp(al_sym("i64->f64"), al_sym("x"))),
                      sexp(al_sym("f64->bits"), al_sym("xf"))
                    ),
                    sexp(al_sym("<"), al_sym("x"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("x"), al_sym("maxx"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_prim_oob"),
                    sexp(al_sym("ret"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nx"),
                      al_sym("f64"),
                      sexp(
                        al_sym("f32->f64"),
                        sexp(
                          al_sym("load"),
                          al_sym("f32"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(
                              al_sym("+"),
                              al_sym("fp"),
                              sexp(
                                al_sym("+"),
                                sexp(al_sym("*"), al_sym("x"), al_sym("rb4")),
                                sexp(al_sym("shl"), al_sym("dim"), int64_t{2})
                              )
                            )
                          ),
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("nsel"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("cx"),
                          al_sym("f64"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("mc"), int64_t{0}),
                            al_sym("nx"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("mc"), int64_t{1}),
                              sexp(al_sym("f"), 1.0),
                              sexp(al_sym("f"), 0.0)
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_f32_dots",
                        sexp(al_sym("+"), al_sym("fp"), sexp(al_sym("*"), al_sym("x"), al_sym("rb4"))),
                        al_sym("fp"),
                        al_sym("dim"),
                        al_sym("rs"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("ptr->i64"), al_sym("gp")),
                          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("ob"), int64_t{1}), int64_t{2})
                        ),
                        int64_t{0},
                        al_sym("nsel"),
                        sexp(al_sym("ptr->i64"), al_sym("buf"))
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("keep"),
                        sexp(
                          al_sym("call"),
                          "rt_w1d_rng_keep",
                          sexp(al_sym("ptr->i64"), al_sym("buf")),
                          sexp(al_sym("ptr->i64"), al_sym("nbuf")),
                          al_sym("nsel"),
                          al_sym("cx"),
                          al_sym("wgt"),
                          al_sym("dq")
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("keep"), int64_t{0}),
                    sexp(
                      al_sym("storex"),
                      al_sym("f64"),
                      al_sym("nbuf"),
                      al_sym("nsel"),
                      int64_t{8},
                      int64_t{0},
                      al_sym("nx")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("keep"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      al_sym("gp"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("ob"), int64_t{1}), al_sym("nsel")),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("x"))
                    ),
                    sexp(al_sym("set!"), al_sym("nsel"), sexp(al_sym("+"), al_sym("nsel"), int64_t{1}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("i"), al_sym("k"))
            )
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i32"),
          al_sym("gp"),
          al_sym("ob"),
          int64_t{4},
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("nsel"))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_vec_rng_select",
      sexp(
        sexp(al_sym("g"), al_sym("val")),
        sexp(al_sym("ob_v"), al_sym("val")),
        sexp(al_sym("mt_v"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("qadd"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("mc_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1d_rng_chk",
            al_sym("g"),
            al_sym("ob_v"),
            al_sym("mt_v"),
            al_sym("s"),
            al_sym("b_v"),
            al_sym("qadd"),
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("mc_v")
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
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
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("g")), int64_t{5})
                ),
                int64_t{0}
              ),
              int64_t{8}
            )
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("g")), int64_t{5})
          ),
          al_sym("totb")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
            int64_t{-5}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_rng_run",
              al_sym("c"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ob_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mt_v")), int64_t{3}),
              sexp(al_sym("val->i64"), al_sym("s")),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("qadd"))),
                int64_t{3}
              ),
              sexp(al_sym("val->i64"), al_sym("fl")),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mc_v")), int64_t{3})
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("c")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f32_vec_rng_select",
      sexp(
        sexp(al_sym("g"), al_sym("val")),
        sexp(al_sym("ob_v"), al_sym("val")),
        sexp(al_sym("mt_v"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("qadd"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("dim_v"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("mc_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wg"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("g")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wg"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wg")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            ),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w1d_vec_writable", sexp(al_sym("-"), al_sym("wg"), int64_t{5})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_b_f32_vec_rng_select",
            al_sym("g"),
            al_sym("ob_v"),
            al_sym("mt_v"),
            al_sym("s"),
            al_sym("b_v"),
            al_sym("qadd"),
            al_sym("fl"),
            al_sym("dim_v"),
            al_sym("rs_v"),
            al_sym("mc_v")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_rng_chk",
              al_sym("g"),
              al_sym("ob_v"),
              al_sym("mt_v"),
              al_sym("s"),
              al_sym("b_v"),
              al_sym("qadd"),
              al_sym("fl"),
              al_sym("dim_v"),
              al_sym("rs_v"),
              al_sym("mc_v")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_rng_run",
              al_sym("wg"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ob_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mt_v")), int64_t{3}),
              sexp(al_sym("val->i64"), al_sym("s")),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("qadd"))),
                int64_t{3}
              ),
              sexp(al_sym("val->i64"), al_sym("fl")),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("dim_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("mc_v")), int64_t{3})
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(al_sym("ret"), al_sym("g"))
      )
    )
  );
}

/// `rt_fbip_strbuf_to_str`, which AIR lowering selects for the `strbuf-to-str` of a uniquely owned builder that is dead
/// after the call (xa-air-sbf-fn turns every other site back into the copying `rt_b_strbuf_to_str`).
[[nodiscard]] AlVal xa_air_rt_w1d_strbuf_freeze_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_fbip_strbuf_to_str_old",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb"))),
          sexp(al_sym("mode"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("w"))),
          sexp(
            al_sym("hdr"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{-5})
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{3})
          ),
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-8})),
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("obj"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
          ),
          sexp(
            al_sym("send"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("obj"), sexp(al_sym("+"), al_sym("wa"), int64_t{32}))
          ),
          sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
              sexp(al_sym("=="), al_sym("mode"), int64_t{3})
            ),
            sexp(al_sym("u>="), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-start"))),
            sexp(al_sym("u<"), al_sym("obj"), sexp(al_sym("tc-load"), al_sym("old-bump")))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("old_ok"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("ab"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("old_ok"), int64_t{1}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-epoch")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ep"), int64_t{0}),
                    sexp(
                      al_sym("u>="),
                      sexp(al_sym("-"), al_sym("end"), al_sym("obj")),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{11}),
                        int64_t{33}
                      )
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("end"), int64_t{8})),
                        int64_t{0}
                      ),
                      al_sym("ep")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("old_ok"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("old_ok"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("tail"), al_sym("i64"), sexp(al_sym("-"), al_sym("end"), al_sym("send"))),
                  sexp(
                    al_sym("at_ob"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("end"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{1}),
                            int64_t{0}
                          ),
                          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2})
                        )
                      ),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("at_ob"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("tail"), int64_t{4096}),
                    sexp(al_sym("u<"), al_sym("n"), al_sym("tail"))
                  ),
                  sexp(al_sym("tailcall"), "rt_b_strbuf_to_str", al_sym("sb"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p"),
                  sexp(al_sym("+"), al_sym("wa"), int64_t{19}),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("+"), al_sym("wa"), int64_t{19})
                    ),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("shl"),
                        int64_t{1},
                        sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("n"), int64_t{7}), int64_t{3})
                      ),
                      int64_t{1}
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{11}, al_sym("n")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("p"),
                  int64_t{3},
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("wa"), int64_t{24}), int64_t{8}),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{-5}, int64_t{2064}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("at_ob"), int64_t{0}),
                  sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("send")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("tail"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("send")),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("tail"), int64_t{8}), int64_t{16})
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("w"), int64_t{5}))
                )
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_b_strbuf_to_str", al_sym("sb"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_strbuf_to_str",
      sexp(sexp(al_sym("sb"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sb")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_b_strbuf_to_str", sexp(al_sym("i64->val"), al_sym("w")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{208}),
            sexp(al_sym("tailcall"), "rt_b_strbuf_to_str", sexp(al_sym("i64->val"), al_sym("w")))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{3})
              ),
              sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{-8})),
              sexp(
                al_sym("end"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), al_sym("w"), int64_t{5}),
                  sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})
                )
              ),
              sexp(
                al_sym("send"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("w"), int64_t{27}), al_sym("wa"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("n"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("send"), al_sym("end"))
              ),
              sexp(al_sym("tailcall"), "rt_b_strbuf_to_str", sexp(al_sym("i64->val"), al_sym("w")))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("u<"), al_sym("ns"), al_sym("ab")),
                    al_sym("ab"),
                    al_sym("ns")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("w"), int64_t{5}), al_sym("lo")),
                  sexp(
                    al_sym("u>="),
                    sexp(al_sym("-"), al_sym("w"), int64_t{5}),
                    sexp(al_sym("tc-load"), al_sym("nursery-end"))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fbip_strbuf_to_str_old",
                  sexp(al_sym("i64->val"), al_sym("w"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("end"), sexp(al_sym("hp-get"))),
              sexp(al_sym("hp-set"), al_sym("send")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("tail"), al_sym("i64"), sexp(al_sym("-"), al_sym("end"), al_sym("send")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>"), al_sym("tail"), int64_t{4096}),
                    sexp(al_sym("u<"), al_sym("n"), al_sym("tail"))
                  ),
                  sexp(al_sym("tailcall"), "rt_b_strbuf_to_str", sexp(al_sym("i64->val"), al_sym("w")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("tail"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("send")),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("tail"), int64_t{8}), int64_t{16})
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{3},
              sexp(
                al_sym("or"),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("wa"), int64_t{24}), int64_t{8}),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{11},
              al_sym("n")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{-5},
              int64_t{2064}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("and"), al_sym("n"), int64_t{7})),
                sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("send")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{-8}, int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("rem"), int64_t{4}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("-"), al_sym("rem"), int64_t{8})),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("sp"),
                      int64_t{-4},
                      sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("rem"), int64_t{6}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        sexp(al_sym("ptr+"), al_sym("sp"), sexp(al_sym("-"), al_sym("rem"), int64_t{8})),
                        int64_t{0},
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i16"),
                        al_sym("sp"),
                        int64_t{-2},
                        sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("sp"),
                      int64_t{-1},
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("w"), int64_t{5}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_alloc_slow",
      sexp(
        sexp(al_sym("cap"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("size"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_pfree_large_alloc", al_sym("size"))
          ),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("size"), int64_t{8}), int64_t{208})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("cap")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("memset"),
            sexp(al_sym("ptr+"), al_sym("pp"), int64_t{24}),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            sexp(al_sym("-"), al_sym("size"), int64_t{24})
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
      "rt_w1d_strbuf_alloc_arena",
      sexp(sexp(al_sym("cap"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_strbuf_alloc_slow",
          al_sym("cap"),
          al_sym("n"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("cap"), int64_t{32}), int64_t{-8})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("size"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("cap"), int64_t{40}), int64_t{-8})
          ),
          sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-epoch")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ep"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-epoch-gen")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<="),
                sexp(al_sym("sext"), al_sym("i64"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("gen"))),
                int64_t{0}
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_strbuf_alloc_arena_slow",
                al_sym("cap"),
                al_sym("n"),
                al_sym("size")
              )
            ),
            sexp(al_sym("set!"), al_sym("ep"), sexp(al_sym("+"), al_sym("gen"), int64_t{1})),
            sexp(al_sym("tc-store"), al_sym("arena-epoch-gen"), al_sym("ep")),
            sexp(al_sym("tc-store"), al_sym("arena-epoch"), al_sym("ep"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("size")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("nxt"), al_sym("cur")),
              sexp(al_sym("u<="), al_sym("nxt"), sexp(al_sym("hl-get")))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("size"), int64_t{8}), int64_t{208})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("cap")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("nxt"), int64_t{8})),
                int64_t{0},
                al_sym("ep")
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_strbuf_alloc_arena_slow",
            al_sym("cap"),
            al_sym("n"),
            al_sym("size")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_strbuf_alloc_arena_slow",
      sexp(
        sexp(al_sym("cap"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("size"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-epoch")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ep"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("gen"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-epoch-gen")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<="),
                sexp(al_sym("sext"), al_sym("i64"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("gen"))),
                int64_t{0}
              ),
              sexp(
                al_sym("set!"),
                al_sym("gen"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_arena_epoch_gen")),
                    int64_t{0},
                    int64_t{4294967296LL}
                  ),
                  int64_t{4294967296LL}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("ep"), sexp(al_sym("+"), al_sym("gen"), int64_t{1})),
            sexp(al_sym("tc-store"), al_sym("arena-epoch-gen"), al_sym("ep")),
            sexp(al_sym("tc-store"), al_sym("arena-epoch"), al_sym("ep"))
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("size"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("size"), int64_t{8}), int64_t{208})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, al_sym("cap")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("p"), sexp(al_sym("-"), al_sym("size"), int64_t{8}))
          ),
          int64_t{0},
          sexp(al_sym("tc-load"), al_sym("arena-epoch"))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    )
  );
}

/// Single-pass proper-list to fresh boxed vector routines backing direct `(apply vec xs)` lowering: frameless nursery
/// bump fast path plus checked slow path for sandbox-2, arenas, and full-nursery/old-space allocations.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_list_to_vec_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_list_to_vec_slow_n",
      sexp(sexp(al_sym("xs"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(
            al_sym("vec"),
            al_sym("val"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
          ),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
            sexp(
              al_sym("u<"),
              sexp(al_sym("-"), al_sym("p"), al_sym("ns")),
              sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
              ),
              sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("xs"))),
              sexp(al_sym("k"), al_sym("i64"), al_sym("n"))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dp"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
              ),
              sexp(
                al_sym("set!"),
                al_sym("c"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
              ),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cur"), al_sym("val"), al_sym("xs")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                ),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                    ),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                  ),
                  int64_t{16}
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("vec"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_list_to_vec_slow",
      sexp(sexp(al_sym("xs"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("xs")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("sb2"),
            al_sym("b1"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("if"),
            al_sym("sb2"),
            sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
              ),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("and"), al_sym("sb2"), sexp(al_sym("=="), al_sym("n"), int64_t{0})),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_err_expects",
              sexp(al_sym("data"), "rt_d_ef_aplist"),
              sexp(al_sym("val->i64"), al_sym("cur"))
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("n"), int64_t{33554432}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_list_to_vec_slow_n", al_sym("xs"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_list_to_vec",
      sexp(sexp(al_sym("xs"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0})
        ),
        sexp(al_sym("tailcall"), "rt_w1d_list_to_vec_slow", al_sym("xs"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("c"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("xs"))),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c"), int64_t{7}), int64_t{1}),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
          sexp(
            al_sym("set!"),
            al_sym("c"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("c"), int64_t{7}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_err_expects_val",
            sexp(al_sym("data"), "rt_d_ef_aplist"),
            al_sym("c")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("n"), int64_t{33554432}),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
            ),
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb"))),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
              sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
              sexp(
                al_sym("u>="),
                sexp(al_sym("-"), al_sym("cur"), al_sym("ns")),
                sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_list_to_vec_slow_n", al_sym("xs"), al_sym("n"))
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
              ),
              sexp(al_sym("src"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("xs"))),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{2}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("s1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("src")),
                      int64_t{15}
                    )
                  ),
                  sexp(
                    al_sym("s2"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("s1")), int64_t{15})
                  ),
                  sexp(
                    al_sym("s3"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("s2")), int64_t{15})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("src")), int64_t{7})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  int64_t{8},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("s1")), int64_t{7})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("s2")), int64_t{7})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  int64_t{24},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("s3")), int64_t{7})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("src"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("s3")), int64_t{15})
                ),
                sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("and"), al_sym("n"), int64_t{3})),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dp"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("src")), int64_t{7})
              ),
              sexp(
                al_sym("set!"),
                al_sym("src"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("src")),
                  int64_t{15}
                )
              ),
              sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
            )
          )
        )
      )
    )
  );
}

/// Emits the boxed write-barrier check and return tail shared by `vecx` append, push, and sub.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_vecx_wb_ret(auto cnd) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("res"),
          al_sym("val"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      ),
      sexp(
        al_sym("if"),
        al_sym("__cnd__"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
              sexp(
                al_sym("u>="),
                sexp(al_sym("-"), al_sym("p"), al_sym("ns")),
                sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_vecx_wb_slots", al_sym("res"), al_sym("n"))
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("res"))
    ),
    al_list(al_cons(al_sym("__cnd__"), cnd))
  );
}

/// Emits the single-segment 3-way memcpy / `rt_w1d_vecx_fin` copy dispatch for `vec-push` and `vec-sub`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_vecx_copy1(auto src, auto nb) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("if"),
      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("__nb__"), int64_t{1}), int64_t{255}),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
        sexp(al_sym("i64->ptr"), al_sym("__src__")),
        al_sym("__nb__")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("__nb__"), int64_t{256}), int64_t{192}),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_vecx_fin",
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5})),
          al_sym("__src__"),
          al_sym("__nb__"),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("__nb__"), int64_t{0}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
            sexp(al_sym("i64->ptr"), al_sym("__src__")),
            al_sym("__nb__")
          )
        )
      )
    ),
    al_list(al_cons(al_sym("__src__"), src), al_cons(al_sym("__nb__"), nb))
  );
}

/// Part 1 of the family-polymorphic vector bundle: family classification, boxed write-barrier sweep, and `vec-append`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_vecx_part_01() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_vecx_fam",
        sexp(sexp(al_sym("v"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("i64"), al_sym("i64"), al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_type"),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sub"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{56})
              ),
              sexp(al_sym("ret"), al_sym("sub"), int64_t{3}, int64_t{33554432})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{184})
              ),
              sexp(al_sym("ret"), al_sym("sub"), int64_t{2}, int64_t{134217724})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
              sexp(al_sym("ret"), al_sym("sub"), int64_t{0}, int64_t{268435456})
            ),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), int64_t{0}, int64_t{0}, int64_t{0})
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_vecx_wb_slots",
        sexp(sexp(al_sym("res"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
        al_sym("->"),
        nullptr,
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5})
            ),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("u<"),
                sexp(al_sym("-"), al_sym("p"), al_sym("ns")),
                sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
              ),
              sexp(al_sym("u>="), al_sym("p"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(
                al_sym("u<="),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("p"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                ),
                sexp(al_sym("hp-get"))
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("slot"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("vw"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slot")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("-"), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{1}),
                  int64_t{6}
                ),
                sexp(al_sym("call-void"), "rt_rem_slot", al_sym("slot"), al_sym("vw"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_vecx_fin",
        sexp(
          sexp(al_sym("res"), al_sym("val")),
          sexp(al_sym("s1"), al_sym("i64")),
          sexp(al_sym("n1"), al_sym("i64")),
          sexp(al_sym("s2"), al_sym("i64")),
          sexp(al_sym("n2"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dd"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{11})
            ),
            sexp(al_sym("ss"), al_sym("i64"), al_sym("s1")),
            sexp(al_sym("nb"), al_sym("i64"), al_sym("n1")),
            sexp(al_sym("seg"), al_sym("i64"), int64_t{2})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym(">"), al_sym("seg"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("nb"), int64_t{256}), int64_t{192}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dd"))),
                  sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ss"))),
                  sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nb"), int64_t{5}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym(">"), al_sym("k"), int64_t{0}),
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
                  sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{32})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nb"), int64_t{16}), int64_t{0}),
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
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{16}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nb"), int64_t{8}), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
                    ),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{8})),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{8}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nb"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i32"),
                      al_sym("dp"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i32"), al_sym("sp"), int64_t{0})
                    ),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{4})),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{4}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nb"), int64_t{2}), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i16"),
                      al_sym("dp"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i16"), al_sym("sp"), int64_t{0})
                    ),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("ptr+"), al_sym("dp"), int64_t{2})),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nb"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dd")),
                  sexp(al_sym("i64->ptr"), al_sym("ss")),
                  al_sym("nb")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("dd"), sexp(al_sym("+"), al_sym("dd"), al_sym("nb"))),
            sexp(al_sym("set!"), al_sym("ss"), al_sym("s2")),
            sexp(al_sym("set!"), al_sym("nb"), al_sym("n2")),
            sexp(al_sym("set!"), al_sym("seg"), sexp(al_sym("-"), al_sym("seg"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5})
            ),
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8})
            ),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
                  int64_t{248}
                ),
                int64_t{104}
              ),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(
                  al_sym("u>="),
                  sexp(al_sym("-"), al_sym("p"), al_sym("ns")),
                  sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w1d_vecx_wb_slots", al_sym("res"), al_sym("n"))
          )
        ),
        sexp(al_sym("ret"), al_sym("res"))
      ),
      sexp(
        al_sym("routine"),
        "rt_b_vecx_append",
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let-mv"),
          sexp(
            sexp(al_sym("sub"), al_sym("i64")),
            sexp(al_sym("sh"), al_sym("i64")),
            sexp(al_sym("mx"), al_sym("i64"))
          ),
          sexp(al_sym("call"), "rt_w1d_vecx_fam", al_sym("a")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{5}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_type"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sub_b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                      int64_t{0}
                    ),
                    int64_t{248}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sub_b"), al_sym("sub")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_err_type"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("na"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("nb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("+"), al_sym("na"), al_sym("nb")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("n"), al_sym("mx")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), al_sym("sh"))),
                        int64_t{7}
                      ),
                      int64_t{-8}
                    )
                  ),
                  sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                  sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
                  sexp(
                    al_sym("oa"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{5})
                  ),
                  sexp(
                    al_sym("ob"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{5})
                  ),
                  sexp(al_sym("ba"), al_sym("i64"), sexp(al_sym("shl"), al_sym("na"), al_sym("sh"))),
                  sexp(al_sym("bb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nb"), al_sym("sh")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("sub"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
                    sexp(al_sym(">"), al_sym("n"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ba"), int64_t{256}), int64_t{192}),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("bb"), int64_t{256}), int64_t{192})
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_vecx_fin",
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5})),
                    sexp(al_sym("+"), al_sym("oa"), int64_t{16}),
                    al_sym("ba"),
                    sexp(al_sym("+"), al_sym("ob"), int64_t{16}),
                    al_sym("bb")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("ba"), int64_t{0}),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oa"), int64_t{16})),
                        al_sym("ba")
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("bb"), int64_t{0}),
                      sexp(
                        al_sym("memcpy"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("+"), al_sym("p"), int64_t{16}), al_sym("ba"))
                        ),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ob"), int64_t{16})),
                        al_sym("bb")
                      )
                    )
                  )
                ),
                al_sym("__wb_ret__")
              )
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__wb_ret__"), xa_air_rt_w1d_vecx_wb_ret(
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
          sexp(al_sym(">"), al_sym("n"), int64_t{0})
        )
      ))
    )
  );
}

/// Part 2 of the family-polymorphic vector bundle: `vec-push` with exact family element conversion and barriers.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_vecx_part_02() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_b_vecx_push",
        sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let-mv"),
          sexp(
            sexp(al_sym("sub"), al_sym("i64")),
            sexp(al_sym("sh"), al_sym("i64")),
            sexp(al_sym("mx"), al_sym("i64"))
          ),
          sexp(al_sym("call"), "rt_w1d_vecx_fam", al_sym("v")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("lane"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
              sexp(
                al_sym("set!"),
                al_sym("lane"),
                sexp(al_sym("call"), "rt_w1d_val_to_i64", al_sym("x"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                sexp(
                  al_sym("set!"),
                  al_sym("lane"),
                  sexp(al_sym("f64->bits"), sexp(al_sym("call"), "rt_w1d_val_to_f64", al_sym("x")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                  sexp(
                    al_sym("set!"),
                    al_sym("lane"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("x"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                    sexp(
                      al_sym("set!"),
                      al_sym("lane"),
                      sexp(al_sym("call"), "rt_w1d_val_to_i32", al_sym("x"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
                      sexp(
                        al_sym("set!"),
                        al_sym("lane"),
                        sexp(al_sym("call"), "rt_w1d_val_to_u8", al_sym("x"))
                      )
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nv"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("+"), al_sym("nv"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("n"), al_sym("mx")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_prim_oob"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), al_sym("sh"))),
                        int64_t{7}
                      ),
                      int64_t{-8}
                    )
                  ),
                  sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                  sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
                  sexp(
                    al_sym("ov"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  ),
                  sexp(al_sym("bv"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nv"), al_sym("sh")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("sub"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                  sexp(
                    al_sym("storex"),
                    al_sym("val"),
                    al_sym("pp"),
                    al_sym("nv"),
                    int64_t{8},
                    int64_t{16},
                    al_sym("x")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sh"), int64_t{3}),
                    sexp(
                      al_sym("storex"),
                      al_sym("i64"),
                      al_sym("pp"),
                      al_sym("nv"),
                      int64_t{8},
                      int64_t{16},
                      al_sym("lane")
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sh"), int64_t{2}),
                      sexp(
                        al_sym("storex"),
                        al_sym("i32"),
                        al_sym("pp"),
                        al_sym("nv"),
                        int64_t{4},
                        int64_t{16},
                        sexp(al_sym("trunc"), al_sym("i32"), al_sym("lane"))
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("i8"),
                        al_sym("pp"),
                        al_sym("nv"),
                        int64_t{1},
                        int64_t{16},
                        sexp(al_sym("trunc"), al_sym("i8"), al_sym("lane"))
                      )
                    )
                  )
                ),
                al_sym("__cp1__"),
                al_sym("__wb_ret__")
              )
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__cp1__"), xa_air_rt_w1d_vecx_copy1(sexp(al_sym("+"), al_sym("ov"), int64_t{16}), al_sym("bv"))),
      al_cons(al_sym("__wb_ret__"), xa_air_rt_w1d_vecx_wb_ret(sexp(al_sym("=="), al_sym("sub"), int64_t{104})))
    )
  );
}

/// Part 3 of the family-polymorphic vector bundle: `vec-sub` and thin tail-calling `vec-take`, `vec-drop`, `vec-tail`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_vecx_part_03() {
  return xa_append_fast(
    xa_air_rt_pal_ffi_sub(
      sexp(
        sexp(
          al_sym("routine"),
          "rt_b_vecx_sub",
          sexp(
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("lo_v"), al_sym("val")),
            sexp(al_sym("hi_v"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let-mv"),
            sexp(
              sexp(al_sym("sub"), al_sym("i64")),
              sexp(al_sym("sh"), al_sym("i64")),
              sexp(al_sym("mx"), al_sym("i64"))
            ),
            sexp(al_sym("call"), "rt_w1d_vecx_fam", al_sym("v")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("wlo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lo_v"))),
                sexp(al_sym("whi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hi_v")))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wlo"), int64_t{7}), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("whi"), int64_t{7}), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_err_type"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wlo"), int64_t{3})),
                  sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("whi"), int64_t{3})),
                  sexp(
                    al_sym("nv"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                      ),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("lo"), al_sym("hi")),
                    sexp(al_sym(">"), al_sym("hi"), al_sym("nv"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_prim_oob"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("n"), al_sym("mx")),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_prim_oob"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1d_sb_charge",
                      sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{6}), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("totb"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), al_sym("sh"))),
                            int64_t{7}
                          ),
                          int64_t{-8}
                        )
                      ),
                      sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                      sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
                      sexp(
                        al_sym("ov"),
                        al_sym("i64"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                      ),
                      sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("n"), al_sym("sh")))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("pp"),
                      int64_t{0},
                      sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("sub"))
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
                        sexp(al_sym(">"), al_sym("n"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("pp"),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                        int64_t{0}
                      )
                    ),
                    al_sym("__cp1__"),
                    al_sym("__wb_ret__")
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_vecx_take",
          sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("tailcall"),
            "rt_b_vecx_sub",
            al_sym("v"),
            sexp(al_sym("fix-word"), int64_t{0}),
            al_sym("k")
          )
        )
      ),
      al_list(
        al_cons(al_sym("__cp1__"), xa_air_rt_w1d_vecx_copy1(
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), al_sym("ov"), int64_t{16}),
            sexp(al_sym("shl"), al_sym("lo"), al_sym("sh"))
          ),
          al_sym("nb")
        )),
        al_cons(al_sym("__wb_ret__"), xa_air_rt_w1d_vecx_wb_ret(
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
            sexp(al_sym(">"), al_sym("n"), int64_t{0})
          )
        ))
      )
    ),
    xa_air_rt_sub_rows(
      sexp(
        al_sym("routine"),
        al_sym("__nm__"),
        al_sym("__params__"),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(al_sym("tailcall"), "rt_err_type_val")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sub"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                    int64_t{0}
                  ),
                  int64_t{248}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{248})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_b_vecx_sub",
                al_sym("v"),
                al_sym("__lo__"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                      int64_t{8}
                    ),
                    int64_t{3}
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_err_type_val")
            )
          )
        )
      ),
      sexp(al_sym("__nm__"), al_sym("__params__"), al_sym("__lo__")),
      sexp(
        sexp(
          "rt_b_vecx_drop",
          sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("k"), al_sym("val"))),
          al_sym("k")
        ),
        sexp(
          "rt_b_vecx_tail",
          sexp(sexp(al_sym("v"), al_sym("val"))),
          sexp(al_sym("fix-word"), int64_t{8})
        )
      ),
      nullptr
    )
  );
}

/// Assembles the Wave-T21 Pillar C family-polymorphic vector routines merged via xa-air-rt-w1d-vec-make-routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_vecx_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_w1d_vecx_part_03();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_w1d_vecx_part_02(), _x_th_1);
  return xa_append_fast(xa_air_rt_w1d_vecx_part_01(), _x_th_2);
}

/// Splat rows of the vector classifier (34, 1, 39, 2 and 62 at 32-byte strides): the SSE2 and NEON kernels read the
/// first 16 bytes of a row and the AVX2 kernel all 32.
[[nodiscard]] AlVal xa_air_rt_w1d_html_data() {
  return al_list(
    al_list(
      al_sym("data"),
      "rt_d_simd_html",
      "raw",
      xa_air_rt_w1d_splats32_rev(
        al_list(int64_t{62}, int64_t{2}, int64_t{39}, int64_t{1}, int64_t{34}),
        nullptr
      )
    )
  );
}

/// Emits the vector HTML special-byte classifier expression for vector variable `v`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_html_cls(auto v) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("vor"),
      sexp(al_sym("veq"), al_sym("__v__"), al_sym("k34")),
      sexp(
        al_sym("vor"),
        sexp(al_sym("veq"), sexp(al_sym("vor"), al_sym("__v__"), al_sym("k1")), al_sym("k39")),
        sexp(al_sym("veq"), sexp(al_sym("vor"), al_sym("__v__"), al_sym("k2")), al_sym("k62"))
      )
    ),
    al_list(al_cons(al_sym("__v__"), v))
  );
}

/// Emits the 6 `let*` bindings loading the HTML splat table rows at vector width `w` (16 or 32).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_html_splats(auto w) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("tb"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_html"))
        )
      ),
      sexp(
        al_sym("k34"),
        sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
          al_sym("tb"),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("k1"),
        sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
          al_sym("tb"),
          int64_t{32}
        )
      ),
      sexp(
        al_sym("k39"),
        sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
          al_sym("tb"),
          int64_t{64}
        )
      ),
      sexp(
        al_sym("k2"),
        sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
          al_sym("tb"),
          int64_t{96}
        )
      ),
      sexp(
        al_sym("k62"),
        sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
          al_sym("tb"),
          int64_t{128}
        )
      )
    ),
    al_list(al_cons(al_sym("__w__"), w))
  );
}

/// Emits the 8-byte SWAR HTML special-byte test `let*` block for word expression `wexpr` and trailing forms `tail`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_html_swar(auto wexpr, auto tail) {
  return al_cons(al_sym("let*"), al_cons(xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(al_sym("w"), al_sym("i64"), al_sym("__wexpr__")),
      sexp(
        al_sym("x1"),
        al_sym("i64"),
        sexp(al_sym("xor"), al_sym("w"), int64_t{2459565876494606882LL})
      ),
      sexp(
        al_sym("x2"),
        al_sym("i64"),
        sexp(
          al_sym("xor"),
          sexp(al_sym("or"), al_sym("w"), al_sym("ones")),
          int64_t{2821266740684990247LL}
        )
      ),
      sexp(
        al_sym("x3"),
        al_sym("i64"),
        sexp(
          al_sym("xor"),
          sexp(al_sym("or"), al_sym("w"), int64_t{144680345676153346LL}),
          int64_t{4485090715960753726LL}
        )
      ),
      sexp(
        al_sym("hz"),
        al_sym("i64"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(al_sym("-"), al_sym("x1"), al_sym("ones")),
              sexp(al_sym("xor"), al_sym("x1"), int64_t{-1})
            ),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("-"), al_sym("x2"), al_sym("ones")),
                sexp(al_sym("xor"), al_sym("x2"), int64_t{-1})
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("-"), al_sym("x3"), al_sym("ones")),
                sexp(al_sym("xor"), al_sym("x3"), int64_t{-1})
              )
            )
          ),
          al_sym("highs")
        )
      )
    ),
    al_list(al_cons(al_sym("__wexpr__"), wexpr))
  ), al_cons(sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("hz"), int64_t{0}),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("fix-word"),
        sexp(
          al_sym("shl"),
          sexp(
            al_sym("+"),
            al_sym("pos"),
            sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hz")), int64_t{3})
          ),
          int64_t{3}
        )
      )
    )
  ), tail)));
}

/// Entry, full checks and the SWAR word scan of bytes-find-html-special.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_html_scan_a() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_b_bytes_find_html_special",
        sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
            sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("or"), sexp(al_sym("+"), al_sym("ws"), int64_t{6}), al_sym("wstart")),
                  int64_t{7}
                ),
                int64_t{0}
              ),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_html_special_full",
              sexp(al_sym("i64->val"), al_sym("ws")),
              sexp(al_sym("i64->val"), al_sym("wstart"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_html_special_full",
                  sexp(al_sym("i64->val"), al_sym("ws")),
                  sexp(al_sym("i64->val"), al_sym("wstart"))
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_html_special_words",
                  al_sym("sp"),
                  al_sym("pos"),
                  al_sym("slen")
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("x86-64"),
                  sexp(
                    al_sym("let*"),
                    al_sym("__splats16_entry__"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), sexp(al_sym("+"), al_sym("p2"), int64_t{16}), al_sym("slen")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">="), al_sym("p2"), al_sym("slen")),
                          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                        ),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                            sexp(
                              al_sym("w"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              sexp(
                                al_sym("vload"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("sp"),
                                al_sym("last")
                              )
                            ),
                            sexp(al_sym("m2"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("__clsw__")))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("m2"), int64_t{0}),
                            sexp(
                              al_sym("ret"),
                              sexp(
                                al_sym("fix-word"),
                                sexp(
                                  al_sym("shl"),
                                  sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m2"))),
                                  int64_t{3}
                                )
                              )
                            )
                          ),
                          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), sexp(al_sym("-"), al_sym("slen"), al_sym("p2")), int64_t{64}),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_has_avx2_fma")),
                            int64_t{0}
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w1x_html_special_avx",
                        al_sym("sp"),
                        al_sym("p2"),
                        al_sym("slen")
                      )
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1x_html_special_sse",
                      al_sym("sp"),
                      al_sym("p2"),
                      al_sym("slen")
                    )
                  )
                ),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1x_html_special_sse",
                    al_sym("sp"),
                    al_sym("pos"),
                    al_sym("slen")
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_html_special_words",
                    al_sym("sp"),
                    al_sym("pos"),
                    al_sym("slen")
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_html_special_full",
        sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("start"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
            sexp(al_sym("wstart"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_not_str"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wstart"), int64_t{7}), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wstart"), int64_t{3})),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("pos"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("pos"), al_sym("slen")),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("tailcall"),
                "rt_b_bytes_find_html_special",
                sexp(al_sym("i64->val"), al_sym("ws")),
                sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
                ),
                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                sexp(
                  al_sym("f"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("p0"), al_sym("i64"), al_sym("pos")),
                sexp(al_sym("lim"), al_sym("i64"), al_sym("slen"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("f"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<="), al_sym("f"), int64_t{1048576}),
                  sexp(
                    al_sym("<"),
                    sexp(al_sym("+"), al_sym("p0"), sexp(al_sym("shl"), al_sym("f"), int64_t{6})),
                    al_sym("slen")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("lim"),
                  sexp(al_sym("+"), al_sym("p0"), sexp(al_sym("shl"), al_sym("f"), int64_t{6}))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("lim")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("b"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u<"), al_sym("b"), int64_t{64}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("shr"), int64_t{5764608364847824896LL}, al_sym("b")),
                          int64_t{1}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1d_sb_charge",
                        sexp(
                          al_sym("+"),
                          int64_t{1},
                          sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("pos"), al_sym("p0")), int64_t{6})
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("lim"), al_sym("slen")),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(al_sym("+"), al_sym("f"), int64_t{1})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1d_sb_charge",
                  sexp(
                    al_sym("+"),
                    int64_t{1},
                    sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("slen"), al_sym("p0")), int64_t{6})
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_html_special_words",
        sexp(
          sexp(al_sym("sp"), al_sym("ptr")),
          sexp(al_sym("pos"), al_sym("i64")),
          sexp(al_sym("slen"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ones"), al_sym("i64"), int64_t{72340172838076673LL}),
            sexp(al_sym("highs"), al_sym("i64"), int64_t{-9187201950435737472LL})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{8}), al_sym("slen")),
            al_sym("__swar1__"),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("pos"), al_sym("slen")),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
          ),
          sexp(al_sym("if"), sexp(al_sym(">="), al_sym("slen"), int64_t{8}), al_sym("__swar2__")),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u<"), al_sym("b"), int64_t{64}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), int64_t{5764608364847824896LL}, al_sym("b")),
                      int64_t{1}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        )
      )
    ),
    al_list(
      al_cons(al_sym("__splats16_entry__"), xa_append_fast(
        xa_air_rt_w1d_html_splats(int64_t{16}),
        al_list(
          sexp(
            al_sym("v"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            sexp(
              al_sym("vload"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("sp"),
              al_sym("pos")
            )
          ),
          al_list(
            al_sym("m"),
            al_sym("i64"),
            al_list(al_sym("vmask"), xa_air_rt_w1d_html_cls(al_sym("v")))
          ),
          sexp(al_sym("p2"), al_sym("i64"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
        )
      )),
      al_cons(al_sym("__clsw__"), xa_air_rt_w1d_html_cls(al_sym("w"))),
      al_cons(al_sym("__swar1__"), xa_air_rt_w1d_html_swar(
        sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("pos")),
        nullptr
      )),
      al_cons(al_sym("__swar2__"), xa_air_rt_w1d_html_swar(
        sexp(
          al_sym("shr"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            al_sym("sp"),
            sexp(al_sym("-"), al_sym("slen"), int64_t{8})
          ),
          sexp(
            al_sym("shl"),
            sexp(al_sym("-"), sexp(al_sym("+"), al_sym("pos"), int64_t{8}), al_sym("slen")),
            int64_t{3}
          )
        ),
        sexp(sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8})))
      ))
    )
  );
}

/// Emits the x86-64 vector scan `let*` body for `rt_w1x_html_special_sse` (w=16) and `rt_w1x_html_special_avx` (w=32).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_html_x64_body(auto w, auto w2, auto vz) {
  const auto hit_pos = [&]() -> AlVal {
    if (al_truthy(vz)) {
      return sexp(
        al_sym("progn"),
        sexp(al_sym("vzeroupper")),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("fix-word"),
            sexp(
              al_sym("shl"),
              sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
              int64_t{3}
            )
          )
        )
      );
    } else {
      return sexp(
        al_sym("ret"),
        sexp(
          al_sym("fix-word"),
          sexp(
            al_sym("shl"),
            sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m"))),
            int64_t{3}
          )
        )
      );
    }
  }();
  const auto hit_last = [&]() -> AlVal {
    if (al_truthy(vz)) {
      return sexp(
        al_sym("progn"),
        sexp(al_sym("vzeroupper")),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("fix-word"),
            sexp(
              al_sym("shl"),
              sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
              int64_t{3}
            )
          )
        )
      );
    } else {
      return sexp(
        al_sym("ret"),
        sexp(
          al_sym("fix-word"),
          sexp(
            al_sym("shl"),
            sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
            int64_t{3}
          )
        )
      );
    }
  }();
  return al_cons(al_sym("let*"), al_cons(xa_air_rt_w1d_html_splats(w), xa_append_fast(
    xa_air_rt_pal_ffi_sub(
      sexp(
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), al_sym("__w2__")), al_sym("slen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("v0"),
                sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
                  al_sym("sp"),
                  al_sym("pos")
                )
              ),
              sexp(
                al_sym("v1"),
                sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
                  al_sym("sp"),
                  sexp(al_sym("+"), al_sym("pos"), al_sym("__w__"))
                )
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("vmask"), al_sym("__c0__")),
                  sexp(al_sym("shl"), sexp(al_sym("vmask"), al_sym("__c1__")), al_sym("__w__"))
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("!="), al_sym("m"), int64_t{0}), al_sym("__hpos__"))
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("__w2__")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), al_sym("__w__")), al_sym("slen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("v"),
                sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
                  al_sym("sp"),
                  al_sym("pos")
                )
              ),
              sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("__cv__")))
            ),
            sexp(al_sym("if"), sexp(al_sym("!="), al_sym("m"), int64_t{0}), al_sym("__hpos__")),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("__w__")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), al_sym("__w__"))),
              sexp(
                al_sym("hm"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                )
              ),
              sexp(
                al_sym("v"),
                sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
                sexp(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), al_sym("__w__")),
                  al_sym("sp"),
                  al_sym("last")
                )
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("vmask"), al_sym("__cv__")),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("hm"),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                  )
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("!="), al_sym("m"), int64_t{0}), al_sym("__hlast__"))
          )
        )
      ),
      al_list(
        al_cons(al_sym("__w__"), w),
        al_cons(al_sym("__w2__"), w2),
        al_cons(al_sym("__c0__"), xa_air_rt_w1d_html_cls(al_sym("v0"))),
        al_cons(al_sym("__c1__"), xa_air_rt_w1d_html_cls(al_sym("v1"))),
        al_cons(al_sym("__cv__"), xa_air_rt_w1d_html_cls(al_sym("v"))),
        al_cons(al_sym("__hpos__"), hit_pos),
        al_cons(al_sym("__hlast__"), hit_last)
      )
    ),
    [&]() -> AlVal {
      if (al_truthy(vz)) {
        return sexp(
          sexp(al_sym("vzeroupper")),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        );
      } else {
        return sexp(sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8})));
      }
    }()
  )));
}

/// The 16-byte and AVX2 vector kernels of bytes-find-html-special.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_html_scan_b() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1x_html_special_sse",
        sexp(
          sexp(al_sym("sp"), al_sym("ptr")),
          sexp(al_sym("pos"), al_sym("i64")),
          sexp(al_sym("slen"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("impl"),
          sexp(al_sym("x86-64"), al_sym("__sse_x64__")),
          sexp(
            al_sym("aarch64"),
            sexp(
              al_sym("let*"),
              al_sym("__splats16__"),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{32}), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("v0"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("pos")
                      )
                    ),
                    sexp(
                      al_sym("v1"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("+"), al_sym("pos"), int64_t{16})
                      )
                    ),
                    sexp(al_sym("e0"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("__c0__")),
                    sexp(al_sym("e1"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("__c1__"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("vred"), al_sym("min"), sexp(al_sym("vor"), al_sym("e0"), al_sym("e1"))),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("m0"), al_sym("i64"), sexp(al_sym("vmask"), al_sym("e0")))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("m0"), int64_t{0}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("fix-word"),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("+"), al_sym("pos"), sexp(al_sym("ctz"), al_sym("m0"))),
                              int64_t{3}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("+"), al_sym("pos"), int64_t{16}),
                              sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("e1")))
                            ),
                            int64_t{3}
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{32}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("pos"), int64_t{16}), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("v"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("pos")
                      )
                    ),
                    sexp(al_sym("e"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), al_sym("__cv__"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("vred"), al_sym("min"), al_sym("e")), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(
                            al_sym("+"),
                            al_sym("pos"),
                            sexp(al_sym("ctz"), sexp(al_sym("vmask"), al_sym("e")))
                          ),
                          int64_t{3}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{16}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("slen")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("slen"), int64_t{16})),
                    sexp(
                      al_sym("hm"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_simd_hmask"))
                      )
                    ),
                    sexp(
                      al_sym("v"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        al_sym("last")
                      )
                    ),
                    sexp(
                      al_sym("m"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("vmask"), al_sym("__cv__")),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("hm"),
                          sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("pos"), al_sym("last")), int64_t{3})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("fix-word"),
                        sexp(
                          al_sym("shl"),
                          sexp(al_sym("+"), al_sym("last"), sexp(al_sym("ctz"), al_sym("m"))),
                          int64_t{3}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_html_special_words",
              al_sym("sp"),
              al_sym("pos"),
              al_sym("slen")
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1x_html_special_avx",
        sexp(
          sexp(al_sym("sp"), al_sym("ptr")),
          sexp(al_sym("pos"), al_sym("i64")),
          sexp(al_sym("slen"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("impl"),
          sexp(al_sym("x86-64"), al_sym("__avx_x64__")),
          sexp(
            al_sym("windows"),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_html_special_sse",
              al_sym("sp"),
              al_sym("pos"),
              al_sym("slen")
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("tailcall"),
              "rt_w1x_html_special_sse",
              al_sym("sp"),
              al_sym("pos"),
              al_sym("slen")
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__sse_x64__"), xa_air_rt_w1d_html_x64_body(int64_t{16}, int64_t{32}, nullptr)),
      al_cons(al_sym("__avx_x64__"), xa_air_rt_w1d_html_x64_body(int64_t{32}, int64_t{64}, int64_t{1})),
      al_cons(al_sym("__splats16__"), xa_air_rt_w1d_html_splats(int64_t{16})),
      al_cons(al_sym("__c0__"), xa_air_rt_w1d_html_cls(al_sym("v0"))),
      al_cons(al_sym("__c1__"), xa_air_rt_w1d_html_cls(al_sym("v1"))),
      al_cons(al_sym("__cv__"), xa_air_rt_w1d_html_cls(al_sym("v")))
    )
  );
}

/// Returns the bytes-find-html-special routines (entry, full checks, SWAR word scan, 16-byte and AVX2 kernels).
[[nodiscard]] AlVal xa_air_rt_w1d_html_scan_routines() {
  return xa_air_rt_w1d_concat(al_list(xa_air_rt_w1d_html_scan_a(), xa_air_rt_w1d_html_scan_b()));
}

