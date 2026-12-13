// [Alien pure view (cpp) | 30 fns, 0 structs | 0 effectful]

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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
}

[[nodiscard]] AlVal xa_air_rt_w1s_max_heap_routines();

/// Shared inline Cheney copy-or-forward AST form for a moving heap pointer `op` (header `chdr`, tag `tg`) stored
/// into `[dst-base + dst-off]`. When `maj-p` is non-nil, >= 256 KiB LOS-eligible leaves pause inside the `>= 40` arm.
[[nodiscard]] AlVal xa_air_rt_w1s_gc_copy_slot(auto op, auto chdr, auto tg, auto dst_base, auto dst_off, auto maj_p) {
  return al_list(
    al_sym("if"),
    al_list(al_sym("!="), chdr, int64_t{6152}),
    al_list(
      al_sym("if"),
      al_list(al_sym("!="), al_list(al_sym("and"), chdr, int64_t{1}), int64_t{0}),
      al_list(
        al_sym("store"),
        al_sym("i64"),
        al_list(al_sym("i64->ptr"), dst_base),
        dst_off,
        al_list(al_sym("or"), al_list(al_sym("-"), chdr, int64_t{1}), tg)
      ),
      al_list(
        al_sym("let"),
        al_list(al_list(al_sym("ctot"), al_sym("i64"), al_list(al_sym("shr"), chdr, int64_t{8}))),
        al_list(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("ctot"), int64_t{40}),
          al_cons(al_sym("progn"), al_append([&]() -> AlVal {
            if (al_truthy(maj_p)) {
              return al_list(
                al_list(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("ctot"), int64_t{262144}),
                  al_list(
                    al_sym("if"),
                    al_list(
                      al_sym("!="),
                      al_list(
                        al_sym("and"),
                        al_list(
                          al_sym("shr"),
                          int64_t{2156005508LL},
                          al_list(al_sym("shr"), al_list(al_sym("and"), chdr, int64_t{248}), int64_t{3})
                        ),
                        int64_t{1}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("ret"), sexp(al_sym("ptr->i64"), al_sym("to_p")), al_sym("scan"))
                  )
                )
              );
            } else {
              return nullptr;
            }
          }(), al_list(
            al_list(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, chdr),
            al_list(
              al_sym("let"),
              sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("-"), al_sym("ctot"), int64_t{32}))),
              al_list(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("off"), int64_t{8}),
                al_list(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("to_p"),
                  al_sym("off"),
                  al_list(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    op,
                    al_sym("off")
                  )
                ),
                al_list(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("to_p"),
                  sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                  al_list(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    op,
                    sexp(al_sym("+"), al_sym("off"), int64_t{16})
                  )
                ),
                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("-"), al_sym("off"), int64_t{32}))
              ),
              al_list(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("to_p"),
                int64_t{8},
                al_list(al_sym("vload"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), op, int64_t{8})
              ),
              al_list(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("to_p"),
                int64_t{24},
                al_list(
                  al_sym("vload"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  op,
                  int64_t{24}
                )
              )
            )
          ))),
          al_list(
            al_sym("progn"),
            al_list(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, chdr),
            al_list(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ctot"), int64_t{24}),
              al_list(
                al_sym("vstore"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("to_p"),
                int64_t{8},
                al_list(al_sym("vload"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), op, int64_t{8})
              ),
              al_list(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("ctot"), int64_t{32}),
                al_list(
                  al_sym("progn"),
                  al_list(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("to_p"),
                    int64_t{8},
                    al_list(al_sym("load"), al_sym("i64"), op, int64_t{8})
                  ),
                  al_list(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("to_p"),
                    int64_t{16},
                    al_list(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      op,
                      int64_t{16}
                    )
                  )
                ),
                al_list(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ctot"), int64_t{16}),
                  al_list(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("to_p"),
                    int64_t{8},
                    al_list(al_sym("load"), al_sym("i64"), op, int64_t{8})
                  )
                )
              )
            )
          )
        ),
        al_list(
          al_sym("store"),
          al_sym("i64"),
          op,
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("to_p")), int64_t{1})
        ),
        al_list(
          al_sym("store"),
          al_sym("i64"),
          al_list(al_sym("i64->ptr"), dst_base),
          dst_off,
          al_list(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("to_p")), tg)
        ),
        sexp(
          al_sym("set!"),
          al_sym("to_p"),
          sexp(al_sym("ptr+"), al_sym("to_p"), al_sym("ctot"))
        )
      )
    ),
    al_list(
      al_sym("let"),
      sexp(sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("to_p")))),
      sexp(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, int64_t{6152}),
      al_list(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("to_p"),
        int64_t{8},
        al_list(al_sym("vload"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), op, int64_t{8})
      ),
      al_list(
        al_sym("store"),
        al_sym("i64"),
        op,
        int64_t{0},
        sexp(al_sym("or"), al_sym("np"), int64_t{1})
      ),
      al_list(
        al_sym("store"),
        al_sym("i64"),
        al_list(al_sym("i64->ptr"), dst_base),
        dst_off,
        al_list(al_sym("or"), al_sym("np"), tg)
      ),
      sexp(al_sym("set!"), al_sym("to_p"), sexp(al_sym("ptr+"), al_sym("to_p"), int64_t{24}))
    )
  );
}

/// Single-slot moving-pointer copy helper for zero-spill major Cheney scans (no sbin).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_major_fast_slot(auto ov_expr, auto dst_base, auto dst_off) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("ov"), al_sym("i64"), ov_expr)),
    al_list(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov"), al_sym("os")), al_sym("tosz")),
        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov"), al_sym("ns")), al_sym("tnsz"))
      ),
      al_list(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))),
        al_list(
          al_sym("if"),
          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          al_list(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("op"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov"), int64_t{-8}))
              ),
              sexp(
                al_sym("chdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
              )
            ),
            xa_air_rt_w1s_gc_copy_slot(
              al_sym("op"),
              al_sym("chdr"),
              al_sym("tg"),
              dst_base,
              dst_off,
              true
            )
          )
        )
      )
    )
  );
}

/// Pair (hdr == 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 2x-MLP across car/cdr (3 copy-slot bodies),
/// reloading cdr from L1 after copying car, checking car/cdr aliasing, and keeping `scan` unchanged for LOS pause.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_major_fast_pair() {
  return al_list(
    al_sym("progn"),
    al_list(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ov0"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("scan")),
            int64_t{8}
          )
        )
      ),
      al_list(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov0"), al_sym("os")), al_sym("tosz")),
            sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov0"), al_sym("ns")), al_sym("tnsz"))
          ),
          sexp(
            al_sym("u<"),
            sexp(al_sym("-"), sexp(al_sym("and"), al_sym("ov0"), int64_t{7}), int64_t{1}),
            int64_t{6}
          )
        ),
        al_list(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tg0"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov0"), int64_t{7})),
            sexp(
              al_sym("op0"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov0"), int64_t{-8}))
            ),
            sexp(
              al_sym("chdr0"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("op0"), int64_t{0})
            ),
            sexp(al_sym("chdr1"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ov1p"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("scan")),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov1p"), al_sym("os")), al_sym("tosz")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov1p"), al_sym("ns")), al_sym("tnsz"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u<"),
                  sexp(al_sym("-"), sexp(al_sym("and"), al_sym("ov1p"), int64_t{7}), int64_t{1}),
                  int64_t{6}
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("chdr1"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov1p"), int64_t{-8})),
                    int64_t{0}
                  )
                )
              )
            )
          ),
          xa_air_rt_w1s_gc_copy_slot(
            al_sym("op0"),
            al_sym("chdr0"),
            al_sym("tg0"),
            al_sym("scan"),
            int64_t{8},
            true
          ),
          al_list(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("chdr1"), int64_t{0}),
            al_list(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ov1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("scan")),
                    int64_t{16}
                  )
                ),
                sexp(al_sym("tg1"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov1"), int64_t{7})),
                sexp(
                  al_sym("op1"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov1"), int64_t{-8}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("ptr->i64"), al_sym("op1")),
                  sexp(al_sym("ptr->i64"), al_sym("op0"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("chdr1"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("op1"), int64_t{0})
                )
              ),
              xa_air_rt_w1s_gc_copy_slot(
                al_sym("op1"),
                al_sym("chdr1"),
                al_sym("tg1"),
                al_sym("scan"),
                int64_t{16},
                true
              )
            )
          )
        ),
        xa_air_rt_w1s_gc_major_fast_slot(
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("scan")),
            int64_t{16}
          ),
          al_sym("scan"),
          int64_t{16}
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
  );
}

/// Generic (hdr != 6152) branch of `rt_w1s_gc_scan_major_fast`: zero-spill 1-slot loop with fast paths for strings (16),
/// HAMT nodes (232), maps (168, root at +16), vectors (104), and closures (32).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_major_fast_generic() {
  return al_list(
    al_sym("let"),
    sexp(
      sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
      sexp(al_sym("sb"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("se"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{16}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("scan"),
          sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
        ),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
        sexp(
          al_sym("set!"),
          al_sym("se"),
          sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
          sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("shr"), int64_t{577282360}, sexp(al_sym("shr"), al_sym("sub"), int64_t{3})),
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("scan"),
                sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
              ),
              sexp(al_sym("continue"))
            )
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
                    sexp(al_sym("i64->ptr"), al_sym("scan")),
                    int64_t{8}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
              sexp(
                al_sym("set!"),
                al_sym("se"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("scan"), int64_t{16}),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{32})),
                sexp(
                  al_sym("set!"),
                  al_sym("se"),
                  sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{16}))
              )
            )
          )
        )
      )
    ),
    al_list(
      al_sym("while"),
      sexp(al_sym("u<"), al_sym("sb"), al_sym("se")),
      xa_air_rt_w1s_gc_major_fast_slot(
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0}),
        al_sym("sb"),
        int64_t{0}
      ),
      sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("sb"), int64_t{8}))
    ),
    sexp(
      al_sym("set!"),
      al_sym("scan"),
      sexp(
        al_sym("+"),
        al_sym("scan"),
        sexp(
          al_sym("shr"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("scan")),
            int64_t{0}
          ),
          int64_t{8}
        )
      )
    )
  );
}

/// Slot scanner for the sbin major Cheney scanner (zero stack spills): pauses on >= 256 KiB or sbin/LOS hits.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_major_sbin_slot(auto ov_expr, auto dst_base, auto dst_off) {
  return al_list(
    al_sym("let"),
    al_list(al_list(al_sym("ov"), al_sym("i64"), ov_expr)),
    al_list(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov"), al_sym("os")), al_sym("tosz")),
        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("ov"), al_sym("ns")), al_sym("tnsz"))
      ),
      al_list(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))),
        al_list(
          al_sym("if"),
          sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          al_list(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("op"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov"), int64_t{-8}))
              ),
              sexp(
                al_sym("chdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
              )
            ),
            xa_air_rt_w1s_gc_copy_slot(
              al_sym("op"),
              al_sym("chdr"),
              al_sym("tg"),
              dst_base,
              dst_off,
              true
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ohdr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("ov"), int64_t{-8})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ohdr"), int64_t{4}), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ohdr"), int64_t{248}), int64_t{144})
              ),
              sexp(al_sym("ret"), sexp(al_sym("ptr->i64"), al_sym("to_p")), al_sym("scan"))
            )
          )
        )
      )
    )
  );
}

/// Pair (hdr == 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries).
[[nodiscard]] AlVal xa_air_rt_w1s_gc_major_sbin_pair() {
  return al_list(
    al_sym("progn"),
    xa_air_rt_w1s_gc_major_sbin_slot(
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("scan")),
        int64_t{8}
      ),
      al_sym("scan"),
      int64_t{8}
    ),
    xa_air_rt_w1s_gc_major_sbin_slot(
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("scan")),
        int64_t{16}
      ),
      al_sym("scan"),
      int64_t{16}
    ),
    sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
  );
}

/// Generic (hdr != 6152) branch of the call-free sbin major Cheney scanner (TC+69648 has unmarked entries).
[[nodiscard]] AlVal xa_air_rt_w1s_gc_major_sbin_generic() {
  return al_list(
    al_sym("let"),
    sexp(
      sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
      sexp(al_sym("sb"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("se"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{16}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("scan"),
          sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
        ),
        sexp(al_sym("continue"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
        sexp(
          al_sym("set!"),
          al_sym("se"),
          sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(al_sym("shr"), int64_t{577282360}, sexp(al_sym("shr"), al_sym("sub"), int64_t{3})),
              int64_t{1}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("scan"),
              sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
            ),
            sexp(al_sym("continue"))
          )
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
                  sexp(al_sym("i64->ptr"), al_sym("scan")),
                  int64_t{8}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
            sexp(
              al_sym("set!"),
              al_sym("se"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("scan"), int64_t{16}),
                sexp(al_sym("shl"), al_sym("n"), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{32})),
                sexp(
                  al_sym("set!"),
                  al_sym("se"),
                  sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{16}))
              )
            )
          )
        )
      )
    ),
    al_list(
      al_sym("while"),
      sexp(al_sym("u<"), al_sym("sb"), al_sym("se")),
      xa_air_rt_w1s_gc_major_sbin_slot(
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0}),
        al_sym("sb"),
        int64_t{0}
      ),
      sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("sb"), int64_t{8}))
    ),
    sexp(
      al_sym("set!"),
      al_sym("scan"),
      sexp(
        al_sym("+"),
        al_sym("scan"),
        sexp(
          al_sym("shr"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("scan")),
            int64_t{0}
          ),
          int64_t{8}
        )
      )
    )
  );
}

/// Wraps static pair/generic branches into a call-free leaf major Cheney scanner returning (to_p, pause_obj).
/// Pause-protocol invariant: to-space never overlaps [os, os+osz) or [ns, ns+nsz), and rt_w1s_los_reg(is_maj=1)
/// registers newly promoted LOS objects already marked, so rescanning a paused object is 100% idempotent.
[[nodiscard]] AlVal xa_air_rt_w1s_gc_wrap_major_fast(auto name, auto gen_br, auto pair_br) {
  return al_list(
    al_sym("routine"),
    name,
    sexp(
      sexp(al_sym("scan_s"), al_sym("i64")),
      sexp(al_sym("to_p_in"), al_sym("i64")),
      sexp(al_sym("ns"), al_sym("i64")),
      sexp(al_sym("nsz"), al_sym("i64")),
      sexp(al_sym("os"), al_sym("i64")),
      sexp(al_sym("osz"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64"), al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    al_list(
      al_sym("let"),
      sexp(
        sexp(al_sym("scan"), al_sym("i64"), al_sym("scan_s")),
        sexp(al_sym("to_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("to_p_in"))),
        sexp(
          al_sym("tnsz"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nsz"), int64_t{7}), int64_t{-8})
        ),
        sexp(
          al_sym("tosz"),
          al_sym("i64"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("osz"), int64_t{7}), int64_t{-8})
        )
      ),
      al_list(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("scan"), sexp(al_sym("ptr->i64"), al_sym("to_p"))),
        al_list(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("scan")),
                int64_t{0}
              )
            )
          ),
          al_list(al_sym("if"), sexp(al_sym("!="), al_sym("hdr"), int64_t{6152}), gen_br, pair_br)
        )
      ),
      sexp(al_sym("ret"), sexp(al_sym("ptr->i64"), al_sym("to_p")), int64_t{0})
    )
  );
}

/// Builds `rt_w1s_gc_scan_major_fast` (zero-spill 2x-MLP pair + generic scanner) and its `rt_w1s_gc_scan_major_loop` driver.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_w1s_gc_scan_major_loop_forms() {
  return al_list(
    xa_air_rt_w1s_gc_wrap_major_fast(
      "rt_w1s_gc_scan_major_fast",
      xa_air_rt_w1s_gc_major_fast_generic(),
      xa_air_rt_w1s_gc_major_fast_pair()
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_major_loop",
      sexp(
        sexp(al_sym("scan_s"), al_sym("i64")),
        sexp(al_sym("to_p_in"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("nsz"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("osz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("scan"), al_sym("i64"), al_sym("scan_s")),
          sexp(al_sym("to_p"), al_sym("i64"), al_sym("to_p_in")),
          sexp(al_sym("tmp"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("tp"), al_sym("i64")), sexp(al_sym("pause"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_w1s_gc_scan_major_fast",
              al_sym("scan"),
              al_sym("to_p"),
              al_sym("ns"),
              al_sym("nsz"),
              al_sym("os"),
              al_sym("osz")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pause"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("tp"))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("tmp"), int64_t{0}, al_sym("tp")),
            sexp(
              al_sym("set!"),
              al_sym("scan"),
              sexp(
                al_sym("call"),
                "rt_w1s_gc_scan_obj_2gen",
                al_sym("pause"),
                al_sym("ns"),
                sexp(al_sym("+"), al_sym("ns"), al_sym("nsz")),
                al_sym("os"),
                sexp(al_sym("+"), al_sym("os"), al_sym("osz")),
                sexp(al_sym("ptr->i64"), al_sym("tmp")),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("to_p"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("tmp"), int64_t{0})
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("to_p"))
      )
    )
  );
}

/// Part 1 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_err_arena_depth",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_arena_depth"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fatal_sb_mem",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(
          al_sym("i64->ptr"),
          sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{424})
        ),
        int64_t{0},
        int64_t{1}
      ),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_sb_mem"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_rem_try_grow",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count"))),
          sexp(al_sym("cap"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-cap"))),
          sexp(al_sym("buf"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
          sexp(
            al_sym("ncap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("cap"), int64_t{0}),
              int64_t{512},
              sexp(al_sym("shl"), al_sym("cap"), int64_t{1})
            )
          ),
          sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{3})),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("nbytes"),
              int64_t{3},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
            sexp(al_sym(">"), al_sym("cnt"), int64_t{0})
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("m")),
            sexp(al_sym("i64->ptr"), al_sym("buf")),
            sexp(al_sym("shl"), al_sym("cnt"), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
            sexp(al_sym(">"), al_sym("cap"), int64_t{0})
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("buf"),
            sexp(al_sym("shl"), al_sym("cap"), int64_t{3})
          )
        ),
        sexp(al_sym("tc-store"), al_sym("remset-buf"), al_sym("m")),
        sexp(al_sym("tc-store"), al_sym("remset-cap"), al_sym("ncap")),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_rem_grow_and_push",
      sexp(sexp(al_sym("slot_addr"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1s_rem_try_grow"), int64_t{0}),
        sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count")))),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
          al_sym("cnt"),
          int64_t{8},
          int64_t{0},
          al_sym("slot_addr")
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("remset-count"),
          sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_rem_slot",
      sexp(sexp(al_sym("slot_addr"), al_sym("i64")), sexp(al_sym("vw"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("slot_addr")),
        int64_t{0},
        al_sym("vw")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("vw"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(
              al_sym("nsz"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("tc-load"), al_sym("nursery-end")), al_sym("ns"))
            ),
            sexp(al_sym("adepth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("adepth"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("slot_addr"), al_sym("ns")), al_sym("nsz")),
                sexp(al_sym("ret"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u>="),
                  sexp(al_sym("-"), sexp(al_sym("-"), al_sym("vw"), al_sym("tg")), al_sym("ns")),
                  al_sym("nsz")
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("vw"), al_sym("tg")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz")),
                sexp(al_sym("ret"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                  sexp(
                    al_sym("a0_hp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("a0_hp")),
                    sexp(al_sym("u<"), al_sym("obj"), al_sym("cur_hp"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("abase"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base")))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("u<"), al_sym("slot_addr"), al_sym("abase")),
                        sexp(al_sym("u>="), al_sym("slot_addr"), al_sym("cur_hp"))
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("top_ent"),
                            al_sym("i64"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                              sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("adepth"), int64_t{1}), int64_t{5})
                            )
                          ),
                          sexp(
                            al_sym("fl"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("top_ent")),
                              int64_t{16}
                            )
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("top_ent")),
                          int64_t{16},
                          sexp(al_sym("or"), al_sym("fl"), int64_t{1})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("slot_addr"), al_sym("ns")), al_sym("nsz")),
                sexp(al_sym("ret"))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count"))),
              sexp(al_sym("cap"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-cap"))),
              sexp(al_sym("buf"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
                sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("buf")),
                    sexp(al_sym("-"), al_sym("cnt"), int64_t{1}),
                    int64_t{8},
                    int64_t{0}
                  ),
                  al_sym("slot_addr")
                )
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("buf"), int64_t{0}),
                sexp(al_sym(">="), al_sym("cnt"), al_sym("cap"))
              ),
              sexp(al_sym("tailcall"), "rt_w1s_rem_grow_and_push", al_sym("slot_addr"))
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("buf")),
              al_sym("cnt"),
              int64_t{8},
              int64_t{0},
              al_sym("slot_addr")
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("remset-count"),
              sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_arena_enter",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("depth"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("depth"), int64_t{64}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_arena_depth"),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                sexp(
                  al_sym("ent"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                      sexp(al_sym("shl"), al_sym("depth"), int64_t{5})
                    )
                  )
                ),
                sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(
                  al_sym("caller_fp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("fp-get"))),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{0}, al_sym("cur_hp")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ent"),
                int64_t{8},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                      sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                    ),
                    int64_t{4294967295LL}
                  ),
                  sexp(al_sym("shl"), sexp(al_sym("tc-load"), al_sym("remset-count")), int64_t{32})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("ent"),
                int64_t{16},
                sexp(al_sym("shl"), sexp(al_sym("tc-load"), al_sym("catch-top")), int64_t{1})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{24}, al_sym("caller_fp")),
              sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("cur_hp")),
              sexp(
                al_sym("tc-store"),
                al_sym("arena-depth"),
                sexp(al_sym("+"), al_sym("depth"), int64_t{1})
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                al_sym("depth"),
                int64_t{8},
                int64_t{0},
                sexp(al_sym("tc-load"), al_sym("arena-epoch"))
              ),
              sexp(al_sym("tc-store"), al_sym("arena-epoch"), int64_t{0}),
              sexp(al_sym("ret"))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("ent"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424}))
            ),
            sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(
              al_sym("caller_fp"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("fp-get"))),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{0}, al_sym("cur_hp")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ent"),
            int64_t{8},
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                  sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                ),
                int64_t{4294967295LL}
              ),
              sexp(al_sym("shl"), sexp(al_sym("tc-load"), al_sym("remset-count")), int64_t{32})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("ent"),
            int64_t{16},
            sexp(al_sym("shl"), sexp(al_sym("tc-load"), al_sym("catch-top")), int64_t{1})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ent"), int64_t{24}, al_sym("caller_fp")),
          sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("cur_hp")),
          sexp(
            al_sym("tc-store"),
            al_sym("arena-depth"),
            sexp(al_sym("+"), al_sym("depth"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-epoch")), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("arena-epoch"), al_sym("depth"))
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_arena_unwind_to",
      sexp(sexp(al_sym("fp"), al_sym("i64")), sexp(al_sym("cb"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("orig_depth"),
            al_sym("i64"),
            sexp(al_sym("tc-load"), al_sym("arena-depth"))
          ),
          sexp(al_sym("depth"), al_sym("i64"), al_sym("orig_depth")),
          sexp(
            al_sym("arr"),
            al_sym("i64"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{63424})
          ),
          sexp(al_sym("new_abase"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("depth"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ent"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("arr"),
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("depth"), int64_t{1}), int64_t{5})
                )
              ),
              sexp(
                al_sym("efp"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ent")),
                  int64_t{24}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("efp"), al_sym("fp")),
              sexp(al_sym("set!"), al_sym("depth"), sexp(al_sym("-"), al_sym("depth"), int64_t{1})),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("efp"), al_sym("fp")),
                  sexp(al_sym("!="), al_sym("cb"), int64_t{0}),
                  sexp(
                    al_sym("u>="),
                    sexp(
                      al_sym("shr"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ent")),
                        int64_t{16}
                      ),
                      int64_t{1}
                    ),
                    al_sym("cb")
                  )
                ),
                sexp(al_sym("set!"), al_sym("depth"), sexp(al_sym("-"), al_sym("depth"), int64_t{1})),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ent")),
                    int64_t{16},
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ent")),
                        int64_t{16}
                      ),
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("new_abase"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{0})
                  ),
                  sexp(al_sym("break"))
                )
              )
            )
          )
        ),
        sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("depth")),
        sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("new_abase")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("depth"), al_sym("orig_depth")),
            sexp(al_sym(">"), al_sym("depth"), int64_t{0})
          ),
          sexp(
            al_sym("tc-store"),
            al_sym("arena-epoch"),
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("arr"), int64_t{8768})),
              al_sym("depth"),
              int64_t{8},
              int64_t{0}
            )
          )
        )
      )
    )
  );
}

/// Part 2 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 7 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_arena_unwind_to_depth",
      sexp(
        sexp(al_sym("target_depth"), al_sym("i64")),
        sexp(al_sym("mark_dirty"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<="), al_sym("depth"), al_sym("target_depth")),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(al_sym("arr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
            sexp(al_sym("dirty"), al_sym("i64"), al_sym("mark_dirty")),
            sexp(al_sym("k"), al_sym("i64"), al_sym("target_depth"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("depth")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("fl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("arr"), sexp(al_sym("shl"), al_sym("k"), int64_t{5}))
                    ),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("fl"), int64_t{3}), int64_t{0}),
                sexp(al_sym("set!"), al_sym("dirty"), int64_t{1})
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("target_depth")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("target_depth"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("tc-store"), al_sym("arena-base"), int64_t{0}),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ent"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  al_sym("arr"),
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("target_depth"), int64_t{1}), int64_t{5})
                )
              )
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("arena-base"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{0})
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("arena-epoch"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                al_sym("target_depth"),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("dirty"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ent")),
                int64_t{16},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ent")),
                    int64_t{16}
                  ),
                  int64_t{1}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sync_arenas",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("base_hp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("depth"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("base_hp")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ent"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("depth")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ent")),
              int64_t{0},
              al_sym("base_hp")
            ),
            sexp(al_sym("set!"), al_sym("ent"), sexp(al_sym("+"), al_sym("ent"), int64_t{32})),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_rlim_inf",
      sexp(sexp(al_sym("res"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rl"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("sys"),
              al_sym("prlimit64"),
              int64_t{0},
              al_sym("res"),
              int64_t{0},
              sexp(al_sym("ptr->i64"), al_sym("rl"))
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("rl"), int64_t{0}),
              int64_t{-1}
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_thp_hint",
      sexp(
        sexp(al_sym("base"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("skip"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tcb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>"), al_sym("sz"), al_sym("skip")),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{122888})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{123000})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_opt_sbworker")),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("madvise"),
                sexp(al_sym("+"), al_sym("base"), al_sym("skip")),
                sexp(al_sym("-"), al_sym("sz"), al_sym("skip")),
                int64_t{14}
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_thp_hint_heap",
      sexp(sexp(al_sym("base"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_thp_hint",
        al_sym("base"),
        al_sym("sz"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("sz"), int64_t{16777216}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0})
          ),
          int64_t{0},
          int64_t{2097152}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_map_nursery",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">"), al_sym("sz"), int64_t{0}),
          sexp(al_sym("u<="), al_sym("sz"), int64_t{1073741824}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_opt_sbworker")),
              int64_t{0}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_rlim_inf", int64_t{9}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_rlim_inf", int64_t{2}), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("rsz"), al_sym("i64"), sexp(al_sym("shl"), al_sym("sz"), int64_t{2})),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("rsz"),
                  int64_t{3},
                  int64_t{16418},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_thp_hint",
                  al_sym("m"),
                  al_sym("rsz"),
                  int64_t{2097152}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
                  int64_t{0},
                  al_sym("m")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_end")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("m"), al_sym("rsz"))
                ),
                sexp(al_sym("ret"), al_sym("m"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("sys"),
          al_sym("mmap"),
          int64_t{0},
          al_sym("sz"),
          int64_t{3},
          int64_t{34},
          int64_t{-1},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_init_heap",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sbuf"),
          int64_t{0},
          int64_t{-7046029254386353131LL}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("got"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("getrandom"),
                sexp(al_sym("ptr->i64"), al_sym("sbuf")),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_hash_seed")),
            int64_t{0},
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("got"), int64_t{8}),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sbuf"), int64_t{0}),
              int64_t{-7046029254386353131LL}
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              int64_t{135168},
              int64_t{3},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("tab"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("tab"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_buckets")),
          int64_t{0},
          al_sym("tab")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nb"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1s_map_nursery", al_sym("sz"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nb"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w1s_prefault_init", al_sym("nb"), al_sym("sz"))
          ),
          sexp(al_sym("ret"), al_sym("nb"))
        )
      )
    )
  );
}

/// Part 3 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 6 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_grow",
      sexp(sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(al_sym("step"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("re0"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_end")),
              int64_t{0}
            )
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(
            al_sym("re"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("re0"), al_sym("ns")), al_sym("mcap"))
              ),
              sexp(al_sym("+"), al_sym("ns"), al_sym("mcap")),
              al_sym("re0")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ns"), al_sym("rb")),
            sexp(al_sym("!="), sexp(al_sym("hl-get")), al_sym("ne")),
            sexp(al_sym("<="), al_sym("step"), int64_t{0}),
            sexp(al_sym("u<="), al_sym("need"), al_sym("ne")),
            sexp(al_sym("u>"), al_sym("need"), al_sym("re"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("nne"), al_sym("i64"), sexp(al_sym("+"), al_sym("ne"), al_sym("step")))),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<"), al_sym("nne"), al_sym("need")),
            sexp(al_sym("set!"), al_sym("nne"), sexp(al_sym("+"), al_sym("nne"), al_sym("step")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nne"), al_sym("re")),
            sexp(al_sym("set!"), al_sym("nne"), al_sym("re"))
          ),
          sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("nne")),
          sexp(al_sym("hl-set"), al_sym("nne")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tcb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("nne"), al_sym("ne")), int64_t{4194304}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_opt_sbworker")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{122888})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{123000})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_env_flag1",
                    sexp(al_sym("data"), "rt_d_w1s_env_noprefault"),
                    int64_t{18}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("hwm"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{73760})),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("pf_lo0"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("need"), int64_t{262144})
                  ),
                  sexp(
                    al_sym("pf_lo"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("hwm"), al_sym("pf_lo0")),
                      al_sym("hwm"),
                      al_sym("pf_lo0")
                    )
                  ),
                  sexp(
                    al_sym("pf_hi"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("pf_lo"), int64_t{67108864}), al_sym("nne")),
                      sexp(al_sym("+"), al_sym("pf_lo"), int64_t{67108864}),
                      al_sym("nne")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>"), al_sym("pf_lo0"), al_sym("need")),
                    sexp(al_sym("u<"), al_sym("pf_lo"), al_sym("pf_hi"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{73760})),
                      int64_t{0},
                      al_sym("pf_hi")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("_pid"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_w1s_helper_spawn",
                            int64_t{1},
                            al_sym("pf_lo"),
                            al_sym("pf_hi")
                          )
                        )
                      ),
                      sexp(al_sym("ret"), int64_t{1})
                    )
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
      "rt_w1s_nursery_soft_end",
      sexp(sexp(al_sym("ns"), al_sym("i64")), sexp(al_sym("ne"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
              int64_t{0}
            )
          ),
          sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("eff"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u<"), al_sym("mcap"), al_sym("nsz"))
              ),
              al_sym("mcap"),
              al_sym("nsz")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("ret"), al_sym("ne"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ns"), al_sym("rb"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("ne"), al_sym("ns")), al_sym("mcap"))
              ),
              sexp(al_sym("+"), al_sym("ns"), al_sym("mcap")),
              al_sym("ne")
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("se"), al_sym("i64"), sexp(al_sym("+"), al_sym("ns"), al_sym("eff")))),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("se"), al_sym("ne")),
              al_sym("se"),
              al_sym("ne")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_shrink",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(
            al_sym("se"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_nursery_soft_end", al_sym("ns"), al_sym("ne"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u<"), al_sym("se"), al_sym("ne")),
            sexp(al_sym("u<="), sexp(al_sym("hp-get")), al_sym("se")),
            sexp(al_sym("=="), sexp(al_sym("hl-get")), al_sym("ne"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("se")),
            sexp(al_sym("hl-set"), al_sym("se"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_unmap",
      sexp(sexp(al_sym("ns"), al_sym("i64")), sexp(al_sym("ne"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("rbp_a"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base"))
          ),
          sexp(
            al_sym("rep_a"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_end"))
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("rbp_a"), int64_t{0})
          ),
          sexp(
            al_sym("re"),
            al_sym("i64"),
            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("rep_a"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("=="), al_sym("ns"), al_sym("rb")),
            sexp(al_sym("u>"), al_sym("re"), al_sym("rb"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("rbp_a"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("rep_a"), int64_t{0}, int64_t{0}),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("rb"),
              sexp(al_sym("-"), al_sym("re"), al_sym("rb"))
            )
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("ns"),
            sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_do_reset",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("saved_hp"), al_sym("i64"))),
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
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1s_fut_weak_sweep",
          al_sym("tc"),
          al_sym("saved_hp"),
          sexp(al_sym("hp-get")),
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("mode"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{320})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mode"), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("hp-set"), al_sym("saved_hp")),
            sexp(al_sym("call-void"), "rt_w1s_nursery_shrink"),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(
              al_sym("sbhp"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("cur_hp"), al_sym("sbhp")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("recl"), al_sym("i64"), sexp(al_sym("-"), al_sym("cur_hp"), al_sym("sbhp"))),
                sexp(
                  al_sym("mlft"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("recl"), al_sym("mlft")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_fatal_sb_mem"),
                  sexp(al_sym("ret"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                int64_t{0},
                sexp(al_sym("-"), al_sym("mlft"), al_sym("recl"))
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
            int64_t{0},
            al_sym("saved_hp")
          ),
          sexp(al_sym("hp-set"), al_sym("saved_hp")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sb_hl"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("mlft2"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("avail"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("sb_hl"), al_sym("saved_hp")),
                  sexp(al_sym("-"), al_sym("sb_hl"), al_sym("saved_hp")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("mlft2"), al_sym("avail")),
              sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("saved_hp"), al_sym("mlft2"))),
              sexp(al_sym("hl-set"), al_sym("sb_hl"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_old_try_init",
      sexp(sexp(al_sym("isz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("isz"), al_sym("mcap"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("isz"),
              int64_t{3},
              int64_t{34},
              int64_t{-1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("m"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1s_thp_hint",
          al_sym("m"),
          al_sym("isz"),
          int64_t{2097152}
        ),
        sexp(al_sym("tc-store"), al_sym("old-start"), al_sym("m")),
        sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("m")),
        sexp(
          al_sym("tc-store"),
          al_sym("old-end"),
          sexp(al_sym("+"), al_sym("m"), al_sym("isz"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{184})
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("semi-size")), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("semi-size"), al_sym("isz"))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// Part 4 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_old_alloc",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("nbytes"), int64_t{536870912}),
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
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("nbytes"), int64_t{0}),
              int64_t{8},
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{7}), int64_t{-8})
            )
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("sz"), al_sym("mcap"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("os"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
              sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("alt_s"), int64_t{1}), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w1s_ring_leave", int64_t{0}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("alt_s"),
                    sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                  ),
                  sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
                  sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("isz"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_old_init_sz",
                    al_sym("sz"),
                    sexp(al_sym("tc-load"), al_sym("nursery-size"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_w1s_old_try_init", al_sym("isz")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_gc_oom"),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
            sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
            sexp(
              al_sym("soft_oe"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_old_soft_oe",
                sexp(al_sym("tc-load"), al_sym("base")),
                sexp(al_sym("tc-load"), al_sym("old-start")),
                al_sym("oe"),
                al_sym("ob"),
                al_sym("sz")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("ob"), al_sym("sz")), al_sym("soft_oe")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
              sexp(
                al_sym("if"),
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
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                    sexp(
                      al_sym("sbhp"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("cur_hp"), al_sym("sbhp")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("used"), al_sym("i64"), sexp(al_sym("-"), al_sym("cur_hp"), al_sym("sbhp"))),
                        sexp(
                          al_sym("mlft"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("used"), al_sym("mlft")),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                            int64_t{0},
                            int64_t{0}
                          ),
                          sexp(al_sym("call-void"), "rt_w1s_fatal_sb_mem"),
                          sexp(al_sym("ret"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                        int64_t{0},
                        sexp(al_sym("-"), al_sym("mlft"), al_sym("used"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0},
                        al_sym("cur_hp")
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("orig_hl"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("orig_hl"), int64_t{0}),
                      sexp(al_sym("hl-set"), al_sym("orig_hl"))
                    )
                  )
                )
              ),
              sexp(al_sym("tc-store"), al_sym("is-major"), al_sym("sz")),
              sexp(al_sym("call-void"), "rt_gc_entry"),
              sexp(
                al_sym("if"),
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
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("nhp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                    sexp(al_sym("nhl"), al_sym("i64"), sexp(al_sym("hl-get"))),
                    sexp(
                      al_sym("mlft2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("avail2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>="), al_sym("nhl"), al_sym("nhp")),
                        sexp(al_sym("-"), al_sym("nhl"), al_sym("nhp")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                    int64_t{0},
                    al_sym("nhl")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                    int64_t{0},
                    al_sym("nhp")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                    int64_t{0},
                    al_sym("nhp")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("mlft2"), al_sym("avail2")),
                    sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("nhp"), al_sym("mlft2")))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ob"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
              sexp(al_sym("set!"), al_sym("oe"), sexp(al_sym("tc-load"), al_sym("old-end"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("ob"), al_sym("sz")), al_sym("oe")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_gc_oom"),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            )
          ),
          sexp(
            al_sym("tc-store"),
            al_sym("old-bump"),
            sexp(al_sym("+"), al_sym("ob"), al_sym("sz"))
          ),
          sexp(
            al_sym("tc-store"),
            al_sym("gc-bytes-alloc"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("gc-bytes-alloc")), al_sym("sz"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("old-alt-start")), int64_t{1}),
              int64_t{0}
            ),
            sexp(
              al_sym("memset"),
              sexp(al_sym("i64->ptr"), al_sym("ob")),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              al_sym("sz")
            )
          ),
          sexp(al_sym("ret"), al_sym("ob"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_evac_copy",
      sexp(
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("a_s"), al_sym("i64")),
        sexp(al_sym("a_e"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), al_sym("tg")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("u>="),
              sexp(al_sym("-"), al_sym("obj"), al_sym("a_s")),
              sexp(al_sym("-"), al_sym("a_e"), al_sym("a_s"))
            ),
            sexp(al_sym("ret"), al_sym("v"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj"))),
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}), al_sym("tg"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
                sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
                sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst")))
              ),
              sexp(
                al_sym("tc-store"),
                al_sym("old-bump"),
                sexp(al_sym("+"), al_sym("dst"), al_sym("totb"))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("hdr")),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("totb"), int64_t{24}),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  int64_t{8},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("op"),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("totb"), int64_t{56}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("-"), al_sym("totb"), int64_t{32})),
                      sexp(al_sym("off"), al_sym("i64"), int64_t{8})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("off"), al_sym("end")),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        al_sym("off"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("op"),
                          al_sym("off")
                        )
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("op"),
                          sexp(al_sym("+"), al_sym("off"), int64_t{16})
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{32}))
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      al_sym("end"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("op"),
                        al_sym("end")
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dp"),
                      sexp(al_sym("+"), al_sym("end"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("op"),
                        sexp(al_sym("+"), al_sym("end"), int64_t{16})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("totb"), int64_t{32}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("dp"),
                        int64_t{8},
                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                      ),
                      sexp(
                        al_sym("vstore"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("dp"),
                        int64_t{16},
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("op"),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("totb"), int64_t{40}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("dp"),
                          int64_t{8},
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("op"),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("dp"),
                          int64_t{24},
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("op"),
                            int64_t{24}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("totb"), int64_t{48}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("vstore"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("dp"),
                            int64_t{8},
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("op"),
                              int64_t{8}
                            )
                          ),
                          sexp(
                            al_sym("vstore"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("dp"),
                            int64_t{24},
                            sexp(
                              al_sym("vload"),
                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                              al_sym("op"),
                              int64_t{24}
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("dp"),
                            int64_t{40},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("totb"), int64_t{16}),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("dp"),
                            int64_t{8},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("op"),
                int64_t{0},
                sexp(al_sym("or"), al_sym("dst"), int64_t{1})
              ),
              sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")))
            )
          )
        )
      )
    )
  );
}

/// Part 5 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_evac_val",
      sexp(
        sexp(al_sym("v_i"), al_sym("i64")),
        sexp(al_sym("a_s"), al_sym("i64")),
        sexp(al_sym("a_e"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("ob0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump"))),
          sexp(
            al_sym("root_i"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1s_arena_evac_copy",
              al_sym("v_i"),
              al_sym("a_s"),
              al_sym("a_e")
            )
          ),
          sexp(al_sym("asz"), al_sym("i64"), sexp(al_sym("-"), al_sym("a_e"), al_sym("a_s"))),
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
              ),
              sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
              int64_t{0}
            )
          ),
          sexp(al_sym("scan"), al_sym("i64"), al_sym("ob0")),
          sexp(al_sym("to_p"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-bump")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("scan"), al_sym("to_p")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("scan")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248})),
              sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8})),
              sexp(al_sym("sb"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("se"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("shr"), int64_t{577282360}, sexp(al_sym("shr"), al_sym("sub"), int64_t{3})),
                      int64_t{1}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb"))),
                    sexp(al_sym("continue"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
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
                            sexp(al_sym("i64->ptr"), al_sym("scan")),
                            int64_t{8}
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
                      sexp(
                        al_sym("set!"),
                        al_sym("se"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("+"), al_sym("scan"), int64_t{16}),
                          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{16})),
                        sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{24}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{32})),
                          sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb")))
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("scan"), int64_t{8})),
                          sexp(al_sym("set!"), al_sym("se"), sexp(al_sym("+"), al_sym("scan"), int64_t{16}))
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("scan"), sexp(al_sym("+"), al_sym("scan"), al_sym("totb"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("u<"), al_sym("sb"), al_sym("se")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ov"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{0})
                  ),
                  sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("ov"), al_sym("tg")))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("a_s")), al_sym("asz")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj"))),
                          sexp(
                            al_sym("chdr"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("chdr"), int64_t{1}), int64_t{0}),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sb")),
                            int64_t{0},
                            sexp(al_sym("or"), sexp(al_sym("-"), al_sym("chdr"), int64_t{1}), al_sym("tg"))
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("to_p"))),
                              sexp(al_sym("ctot"), al_sym("i64"), sexp(al_sym("shr"), al_sym("chdr"), int64_t{8}))
                            ),
                            sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("chdr")),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("ctot"), int64_t{24}),
                              sexp(
                                al_sym("vstore"),
                                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                al_sym("dp"),
                                int64_t{8},
                                sexp(
                                  al_sym("vload"),
                                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                  al_sym("op"),
                                  int64_t{8}
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>="), al_sym("ctot"), int64_t{56}),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("-"), al_sym("ctot"), int64_t{32})),
                                    sexp(al_sym("off"), al_sym("i64"), int64_t{8})
                                  ),
                                  sexp(
                                    al_sym("while"),
                                    sexp(al_sym("<"), al_sym("off"), al_sym("end")),
                                    sexp(
                                      al_sym("vstore"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("dp"),
                                      al_sym("off"),
                                      sexp(
                                        al_sym("vload"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("op"),
                                        al_sym("off")
                                      )
                                    ),
                                    sexp(
                                      al_sym("vstore"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("dp"),
                                      sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                                      sexp(
                                        al_sym("vload"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("op"),
                                        sexp(al_sym("+"), al_sym("off"), int64_t{16})
                                      )
                                    ),
                                    sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{32}))
                                  ),
                                  sexp(
                                    al_sym("vstore"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("dp"),
                                    al_sym("end"),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("op"),
                                      al_sym("end")
                                    )
                                  ),
                                  sexp(
                                    al_sym("vstore"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("dp"),
                                    sexp(al_sym("+"), al_sym("end"), int64_t{16}),
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("op"),
                                      sexp(al_sym("+"), al_sym("end"), int64_t{16})
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("=="), al_sym("ctot"), int64_t{32}),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(
                                      al_sym("store"),
                                      al_sym("i64"),
                                      al_sym("dp"),
                                      int64_t{8},
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                    ),
                                    sexp(
                                      al_sym("vstore"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("dp"),
                                      int64_t{16},
                                      sexp(
                                        al_sym("vload"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("op"),
                                        int64_t{16}
                                      )
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("ctot"), int64_t{40}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("vstore"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("dp"),
                                        int64_t{8},
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("op"),
                                          int64_t{8}
                                        )
                                      ),
                                      sexp(
                                        al_sym("vstore"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("dp"),
                                        int64_t{24},
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("op"),
                                          int64_t{24}
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("=="), al_sym("ctot"), int64_t{48}),
                                      sexp(
                                        al_sym("progn"),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("dp"),
                                          int64_t{8},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{8}
                                          )
                                        ),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("dp"),
                                          int64_t{24},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{24}
                                          )
                                        ),
                                        sexp(
                                          al_sym("store"),
                                          al_sym("i64"),
                                          al_sym("dp"),
                                          int64_t{40},
                                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                                        )
                                      ),
                                      sexp(
                                        al_sym("if"),
                                        sexp(al_sym("=="), al_sym("ctot"), int64_t{16}),
                                        sexp(
                                          al_sym("store"),
                                          al_sym("i64"),
                                          al_sym("dp"),
                                          int64_t{8},
                                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                        )
                                      )
                                    )
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("op"),
                              int64_t{0},
                              sexp(al_sym("or"), al_sym("to_p"), int64_t{1})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("sb")),
                              int64_t{0},
                              sexp(al_sym("or"), al_sym("to_p"), al_sym("tg"))
                            ),
                            sexp(al_sym("set!"), al_sym("to_p"), sexp(al_sym("+"), al_sym("to_p"), al_sym("ctot")))
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz")),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("remset-buf")), int64_t{0}),
                              sexp(
                                al_sym(">="),
                                sexp(al_sym("tc-load"), al_sym("remset-count")),
                                sexp(al_sym("tc-load"), al_sym("remset-cap"))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1s_rem_try_grow"), int64_t{0}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_w1s_arena_evac_abort",
                                  al_sym("v_i"),
                                  al_sym("ob0"),
                                  al_sym("to_p"),
                                  al_sym("a_s"),
                                  al_sym("asz")
                                ),
                                sexp(al_sym("ret"), al_sym("root_i"))
                              )
                            )
                          ),
                          sexp(al_sym("call-void"), "rt_rem_slot", al_sym("sb"), al_sym("ov"))
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("sb"), sexp(al_sym("+"), al_sym("sb"), int64_t{8}))
            )
          )
        ),
        sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("to_p")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("evac_bytes"),
              al_sym("i64"),
              sexp(al_sym("-"), al_sym("to_p"), al_sym("ob0"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(
                  al_sym("sbhp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("used"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("cur_hp"), al_sym("sbhp")),
                    sexp(al_sym("-"), al_sym("cur_hp"), al_sym("sbhp")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("charge"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("evac_bytes"), al_sym("used")),
                    al_sym("evac_bytes"),
                    al_sym("used")
                  )
                ),
                sexp(
                  al_sym("mlft"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("charge"), al_sym("mlft")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_fatal_sb_mem"),
                  sexp(al_sym("ret"), al_sym("root_i"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                int64_t{0},
                sexp(al_sym("-"), al_sym("mlft"), al_sym("charge"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                int64_t{0},
                al_sym("cur_hp")
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_arena_do_reset", al_sym("tc"), al_sym("a_s")),
        sexp(al_sym("ret"), al_sym("root_i"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_evac_slots",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("hdr"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("+"), al_sym("p"), int64_t{8}),
            sexp(al_sym("+"), al_sym("p"), int64_t{24})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{32})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("+"),
              al_sym("p"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
                int64_t{32},
                int64_t{16}
              )
            ),
            sexp(al_sym("+"), al_sym("p"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("+"), al_sym("p"), int64_t{16}),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("p"), int64_t{16}),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8}),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("+"), al_sym("p"), int64_t{16}),
            sexp(al_sym("+"), al_sym("p"), int64_t{24})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{24}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{40}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{200})
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("+"), al_sym("p"), int64_t{8}),
            sexp(al_sym("+"), al_sym("p"), int64_t{16})
          )
        ),
        sexp(al_sym("ret"), al_sym("p"), al_sym("p"))
      )
    )
  );
}

/// Part 6 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_evac_unfwd",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("a_s"), al_sym("i64")),
        sexp(al_sym("asz"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), al_sym("tg")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("obj"), al_sym("a_s")), al_sym("asz")),
            sexp(al_sym("ret"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("h"), int64_t{1}), int64_t{0}),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("obj")),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("h"), int64_t{1})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("h"), int64_t{1})),
              int64_t{0},
              al_sym("obj")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_evac_abort",
      sexp(
        sexp(al_sym("v_i"), al_sym("i64")),
        sexp(al_sym("ob0"), al_sym("i64")),
        sexp(al_sym("to_p"), al_sym("i64")),
        sexp(al_sym("a_s"), al_sym("i64")),
        sexp(al_sym("asz"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("call-void"),
        "rt_w1s_evac_unfwd",
        al_sym("v_i"),
        al_sym("a_s"),
        al_sym("asz")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("scan"), al_sym("i64"), al_sym("ob0"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("scan"), al_sym("to_p")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("o"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("scan")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("o"), al_sym("a_s")), al_sym("asz")),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hdr"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("o")), int64_t{0})
                )
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("se"), al_sym("i64"))),
                sexp(al_sym("call"), "rt_w1s_evac_slots", al_sym("o"), al_sym("hdr")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("sp"), al_sym("i64"), al_sym("sb"))),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u<"), al_sym("sp"), al_sym("se")),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1s_evac_unfwd",
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0}),
                      al_sym("a_s"),
                      al_sym("asz")
                    ),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("sp"), int64_t{8}))
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("scan"),
                sexp(al_sym("+"), al_sym("scan"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count"))),
          sexp(al_sym("rbuf"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf")))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
            sexp(
              al_sym("u<"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("rbuf")),
                  sexp(al_sym("-"), al_sym("cnt"), int64_t{1}),
                  int64_t{8},
                  int64_t{0}
                ),
                al_sym("ob0")
              ),
              sexp(al_sym("-"), al_sym("to_p"), al_sym("ob0"))
            )
          ),
          sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}))
        ),
        sexp(al_sym("tc-store"), al_sym("remset-count"), al_sym("cnt"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("to_p"), al_sym("ob0")),
        sexp(
          al_sym("memset"),
          sexp(al_sym("i64->ptr"), al_sym("ob0")),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
          sexp(al_sym("-"), al_sym("to_p"), al_sym("ob0"))
        )
      ),
      sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("ob0")),
      sexp(al_sym("tailcall"), "rt_gc_oom")
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_remset_ptr_obj_p",
      sexp(sexp(al_sym("from"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rcnt"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-count"))),
          sexp(al_sym("rbuf"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
          sexp(al_sym("ri"), al_sym("i64"), al_sym("from")),
          sexp(al_sym("wi"), al_sym("i64"), al_sym("from")),
          sexp(al_sym("found"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("rbuf"), int64_t{0}),
            sexp(al_sym(">="), al_sym("from"), al_sym("rcnt"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("ri"), al_sym("rcnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("rbuf")),
                  al_sym("ri"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(al_sym("keep"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("e"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("hdr"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("e"), int64_t{1})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{8}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{24}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{32}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{40}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{232})
                    ),
                    sexp(al_sym("set!"), al_sym("found"), int64_t{1}),
                    sexp(al_sym("set!"), al_sym("keep"), int64_t{0})
                  )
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
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("rbuf")),
                  al_sym("wi"),
                  int64_t{8},
                  int64_t{0},
                  al_sym("e")
                ),
                sexp(al_sym("set!"), al_sym("wi"), sexp(al_sym("+"), al_sym("wi"), int64_t{1}))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
        ),
        sexp(al_sym("tc-store"), al_sym("remset-count"), al_sym("wi")),
        sexp(al_sym("ret"), al_sym("found"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_arena_exit_mv",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("depth"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(al_sym("new_depth"), al_sym("i64"), sexp(al_sym("-"), al_sym("depth"), int64_t{1})),
            sexp(al_sym("arr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
            sexp(
              al_sym("new_abase"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("new_depth"), int64_t{0}),
                int64_t{0},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      al_sym("arr"),
                      sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("new_depth"), int64_t{1}), int64_t{5})
                    )
                  ),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("new_depth")),
          sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("new_abase")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("new_depth"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("outer"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("arr"),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("new_depth"), int64_t{1}), int64_t{5})
                  )
                )
              ),
              sexp(
                al_sym("tc-store"),
                al_sym("arena-epoch"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                  al_sym("new_depth"),
                  int64_t{8},
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("outer")),
                int64_t{16},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("outer")),
                    int64_t{16}
                  ),
                  int64_t{1}
                )
              ),
              sexp(al_sym("ret"))
            ),
            sexp(al_sym("tailcall"), "rt_w1s_nursery_shrink")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_reset_ret",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("saved_hp"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_arena_do_reset", al_sym("tc"), al_sym("saved_hp")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                int64_t{0}
              ),
              int64_t{4611686018427387904LL}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1s_arena_shrink_ret", al_sym("v"))
      ),
      sexp(al_sym("ret"), al_sym("v"))
    )
  );
}

/// Part 7 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_exit_evac",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("saved_hp"), al_sym("i64")),
        sexp(al_sym("cur_hp"), al_sym("i64")),
        sexp(al_sym("new_depth"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("arr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
          sexp(
            al_sym("max_need"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("cur_hp"), al_sym("saved_hp"))
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("os"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
              sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("alt_s"), int64_t{1}), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w1s_ring_leave", int64_t{0}, int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("alt_s"),
                    sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
                  ),
                  sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
                  sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("init_need"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("max_need"), al_sym("mcap"))
                    ),
                    al_sym("mcap"),
                    al_sym("max_need")
                  )
                ),
                sexp(
                  al_sym("isz"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_old_init_sz",
                    al_sym("init_need"),
                    sexp(al_sym("tc-load"), al_sym("nursery-size"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("call"), "rt_w1s_old_try_init", al_sym("isz")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_gc_oom"),
                  sexp(al_sym("ret"), al_sym("v"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("os2"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
            sexp(al_sym("oe2"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
            sexp(
              al_sym("lim_oe"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                  sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("oe2"), al_sym("os2")), al_sym("mcap"))
                ),
                sexp(al_sym("+"), al_sym("os2"), al_sym("mcap")),
                al_sym("oe2")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("old-bump")), al_sym("max_need")),
              al_sym("lim_oe")
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("kept"), al_sym("val"), al_sym("v"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sbhp"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("cur_hp"), al_sym("sbhp")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("recl"), al_sym("i64"), sexp(al_sym("-"), al_sym("cur_hp"), al_sym("sbhp"))),
                        sexp(
                          al_sym("mlft"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("recl"), al_sym("mlft")),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                            int64_t{0},
                            int64_t{0}
                          ),
                          sexp(al_sym("call-void"), "rt_w1s_fatal_sb_mem"),
                          sexp(al_sym("ret"), al_sym("kept"))
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                        int64_t{0},
                        sexp(al_sym("-"), al_sym("mlft"), al_sym("recl"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0},
                        al_sym("cur_hp")
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("orig_hl"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("orig_hl"), int64_t{0}),
                      sexp(al_sym("hl-set"), al_sym("orig_hl"))
                    )
                  )
                )
              ),
              sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{1}),
              sexp(al_sym("call-void"), "rt_gc_entry"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("nhp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                    sexp(al_sym("nhl"), al_sym("i64"), sexp(al_sym("hl-get"))),
                    sexp(
                      al_sym("mlft2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("avail2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>="), al_sym("nhl"), al_sym("nhp")),
                        sexp(al_sym("-"), al_sym("nhl"), al_sym("nhp")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
                    int64_t{0},
                    al_sym("nhl")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                    int64_t{0},
                    al_sym("nhp")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                    int64_t{0},
                    al_sym("nhp")
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("mlft2"), al_sym("avail2")),
                    sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("nhp"), al_sym("mlft2")))
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("kept"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("evac_v"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1s_arena_evac_val",
                  sexp(al_sym("val->i64"), al_sym("v")),
                  al_sym("saved_hp"),
                  al_sym("cur_hp")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("new_depth"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("outer"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      al_sym("arr"),
                      sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("new_depth"), int64_t{1}), int64_t{5})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("outer")),
                  int64_t{16},
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("outer")),
                      int64_t{16}
                    ),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                        int64_t{0}
                      ),
                      int64_t{4611686018427387904LL}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1s_arena_shrink_ret",
                  sexp(al_sym("i64->val"), al_sym("evac_v"))
                )
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("evac_v")))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_exit_remchk",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth"))),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("new_depth"), al_sym("i64"), sexp(al_sym("-"), al_sym("depth"), int64_t{1})),
          sexp(al_sym("arr"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
          sexp(
            al_sym("ent"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("arr"), sexp(al_sym("shl"), al_sym("new_depth"), int64_t{5}))
          ),
          sexp(
            al_sym("saved_hp"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{0})
          ),
          sexp(
            al_sym("saved_ep"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{8})
          ),
          sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("call"),
              "rt_w1s_remset_ptr_obj_p",
              sexp(al_sym("shr"), al_sym("saved_ep"), int64_t{32})
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_arena_exit_mv"),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("new_abase"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("new_depth"), int64_t{0}),
                int64_t{0},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      al_sym("arr"),
                      sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("new_depth"), int64_t{1}), int64_t{5})
                    )
                  ),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("new_depth")),
          sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("new_abase")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("new_depth"), int64_t{0}),
            sexp(
              al_sym("tc-store"),
              al_sym("arena-epoch"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                al_sym("new_depth"),
                int64_t{8},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("vw"), int64_t{7}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
              sexp(
                al_sym("u<"),
                sexp(al_sym("-"), sexp(al_sym("-"), al_sym("vw"), al_sym("tg")), al_sym("saved_hp")),
                sexp(al_sym("-"), al_sym("cur_hp"), al_sym("saved_hp"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1s_arena_exit_evac",
              al_sym("v"),
              al_sym("saved_hp"),
              al_sym("cur_hp"),
              al_sym("new_depth")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_arena_do_reset", al_sym("tc"), al_sym("saved_hp")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("new_depth"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                  int64_t{0}
                ),
                int64_t{4611686018427387904LL}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1s_arena_shrink_ret", al_sym("v"))
        ),
        sexp(al_sym("ret"), al_sym("v"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_exit_dirty",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth"))),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("new_depth"), al_sym("i64"), sexp(al_sym("-"), al_sym("depth"), int64_t{1})),
          sexp(
            al_sym("ent"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
              sexp(al_sym("shl"), al_sym("new_depth"), int64_t{5})
            )
          )
        ),
        sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("new_depth")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("new_depth"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("outer"), al_sym("i64"), sexp(al_sym("-"), al_sym("ent"), int64_t{32}))),
            sexp(
              al_sym("tc-store"),
              al_sym("arena-base"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("outer")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("arena-epoch"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                al_sym("new_depth"),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("outer")),
              int64_t{16},
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("outer")),
                  int64_t{16}
                ),
                int64_t{1}
              )
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        ),
        sexp(al_sym("tc-store"), al_sym("arena-base"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("u<"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("tc-load"), al_sym("nursery-start")),
                  sexp(al_sym("tc-load"), al_sym("nursery-size"))
                ),
                sexp(al_sym("tc-load"), al_sym("nursery-end"))
              )
            ),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                    int64_t{0}
                  ),
                  int64_t{4611686018427387904LL}
                ),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1s_arena_shrink_ret", al_sym("v"))
        ),
        sexp(al_sym("ret"), al_sym("v"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_shrink_ret",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_nursery_shrink"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                  int64_t{0}
                ),
                int64_t{4611686018427387904LL}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122904})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{123000})),
              int64_t{0},
              int64_t{-1}
            ),
            sexp(al_sym("call-void"), "rt_gc_entry"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{123000})),
              int64_t{0},
              int64_t{0}
            )
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("v"))
    )
  );
}

/// Part 8 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 4 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_arena_exit",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("depth"), int64_t{1}),
          sexp(al_sym("tailcall"), "rt_w1s_arena_exit_nest", al_sym("v"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(al_sym("ent"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
            sexp(
              al_sym("flags"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ent")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{1}), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_w1s_arena_exit_dirty", al_sym("v"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{8}),
                int64_t{4294967295LL}
              ),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                  sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                ),
                int64_t{4294967295LL}
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1s_arena_exit_dirty", al_sym("v"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("saved_hp"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{0})
              ),
              sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("cur_hp"), al_sym("saved_hp")),
              sexp(al_sym("tailcall"), "rt_w1s_arena_exit_dirty", al_sym("v"))
            ),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{0}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{1}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{2}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{3}, sexp(nullptr)),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1s_arena_exit_remchk", al_sym("v"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("z"), al_sym("i64"), sexp(al_sym("-"), al_sym("depth"), int64_t{1}))),
              sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("z")),
              sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("z"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
                sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("vw"), int64_t{7}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
                  sexp(
                    al_sym("u<"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("vw"), al_sym("tg")), al_sym("saved_hp")),
                    sexp(al_sym("-"), al_sym("cur_hp"), al_sym("saved_hp"))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1s_arena_exit_evac",
                  al_sym("v"),
                  al_sym("saved_hp"),
                  al_sym("cur_hp"),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1s_arena_reset_ret",
                al_sym("v"),
                al_sym("tc"),
                al_sym("saved_hp")
              )
            ),
            sexp(al_sym("hp-set"), al_sym("saved_hp")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("u<"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("tc-load"), al_sym("nursery-start")),
                    sexp(al_sym("tc-load"), al_sym("nursery-size"))
                  ),
                  sexp(al_sym("tc-load"), al_sym("nursery-end"))
                ),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                        int64_t{0}
                      ),
                      int64_t{4611686018427387904LL}
                    ),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1s_arena_shrink_ret", al_sym("v"))
            ),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_arena_exit_nest",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("depth"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(al_sym("new_depth"), al_sym("i64"), sexp(al_sym("-"), al_sym("depth"), int64_t{1})),
            sexp(
              al_sym("ent"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                sexp(al_sym("shl"), al_sym("new_depth"), int64_t{5})
              )
            ),
            sexp(
              al_sym("flags"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ent")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{1}), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_w1s_arena_exit_dirty", al_sym("v"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{8}),
                int64_t{4294967295LL}
              ),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                  sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                ),
                int64_t{4294967295LL}
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1s_arena_exit_dirty", al_sym("v"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("saved_hp"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{0})
              ),
              sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("cur_hp"), al_sym("saved_hp")),
              sexp(al_sym("tailcall"), "rt_w1s_arena_exit_dirty", al_sym("v"))
            ),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{0}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{1}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{2}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{3}, sexp(nullptr)),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1s_arena_exit_remchk", al_sym("v"))
            ),
            sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("new_depth")),
            sexp(
              al_sym("tc-store"),
              al_sym("arena-base"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ent"), int64_t{32})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("arena-epoch"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                al_sym("new_depth"),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
                sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("vw"), int64_t{7}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
                  sexp(
                    al_sym("u<"),
                    sexp(al_sym("-"), sexp(al_sym("-"), al_sym("vw"), al_sym("tg")), al_sym("saved_hp")),
                    sexp(al_sym("-"), al_sym("cur_hp"), al_sym("saved_hp"))
                  )
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1s_arena_exit_evac",
                  al_sym("v"),
                  al_sym("saved_hp"),
                  al_sym("cur_hp"),
                  al_sym("new_depth")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1s_arena_reset_ret",
                al_sym("v"),
                al_sym("tc"),
                al_sym("saved_hp")
              )
            ),
            sexp(al_sym("hp-set"), al_sym("saved_hp")),
            sexp(al_sym("ret"), al_sym("v"))
          )
        )
      )
    )
  );
}

/// Per-TC hold table: [capacity, length], dense [mapping | mark] words, then 2*capacity buckets.
/// Buckets are dense indices plus one, never addresses or owning references. Capacity is a power of two.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_sbin_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_bytes",
      sexp(sexp(al_sym("cap"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pgmask"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16383},
              int64_t{4095}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("cap"), int64_t{24})),
              al_sym("pgmask")
            ),
            sexp(al_sym("xor"), al_sym("pgmask"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_slot",
      sexp(sexp(al_sym("tab"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
          ),
          sexp(
            al_sym("ep"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{16}))
          ),
          sexp(
            al_sym("buckets"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("tab"), int64_t{16}),
              sexp(al_sym("shl"), al_sym("cap"), int64_t{3})
            )
          ),
          sexp(
            al_sym("mask"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}), int64_t{1})
          ),
          sexp(
            al_sym("i"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("shr"),
                sexp(
                  al_sym("*"),
                  sexp(al_sym("shr"), al_sym("m"), int64_t{12}),
                  int64_t{-7046029254386353131LL}
                ),
                int64_t{32}
              ),
              al_sym("mask")
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("buckets"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
              ),
              sexp(
                al_sym("entry"),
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
                al_sym("or"),
                sexp(al_sym("=="), al_sym("entry"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      al_sym("ep"),
                      sexp(al_sym("-"), al_sym("entry"), int64_t{1}),
                      int64_t{8},
                      int64_t{0}
                    ),
                    int64_t{-2}
                  ),
                  al_sym("m")
                )
              ),
              sexp(al_sym("ret"), al_sym("slot"))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("i"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("i"), int64_t{1}), al_sym("mask"))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_reindex",
      sexp(sexp(al_sym("tab"), al_sym("i64")), sexp(al_sym("len"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
          ),
          sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("memset"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("ep"), sexp(al_sym("shl"), al_sym("cap"), int64_t{3}))
          ),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
          sexp(al_sym("shl"), al_sym("cap"), int64_t{4})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("len")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0}
                  ),
                  int64_t{-2}
                )
              ),
              sexp(
                al_sym("slot"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_sbin_slot", al_sym("tab"), al_sym("m"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{0},
              sexp(al_sym("+"), al_sym("i"), int64_t{1})
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_mark_in",
      sexp(sexp(al_sym("tab"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_sbin_slot", al_sym("tab"), al_sym("m"))
          ),
          sexp(
            al_sym("entry"),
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
          sexp(al_sym("!="), al_sym("entry"), int64_t{0}),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
            sexp(al_sym("-"), al_sym("entry"), int64_t{1}),
            int64_t{8},
            int64_t{0},
            sexp(al_sym("or"), al_sym("m"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_mark",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69648})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tab"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_w1s_sbin_mark_in", al_sym("tab"), al_sym("m"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sbin_sweep",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("len"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            ),
            sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
            sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
            sexp(
              al_sym("can_pool"),
              al_sym("b1"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1s_max_heap_cap"), int64_t{0}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{1}),
                sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("u>="), sexp(al_sym("tc-load"), al_sym("nursery-size")), int64_t{1048576})
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("w"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("len")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("marked"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("marked"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    al_sym("w"),
                    int64_t{8},
                    int64_t{0},
                    sexp(al_sym("and"), al_sym("marked"), int64_t{-2})
                  ),
                  sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("+"), al_sym("w"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  al_sym("can_pool"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("marked")),
                        int64_t{8},
                        int64_t{-1}
                      ),
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w1s_slab_pool_put",
                      al_sym("marked"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("marked")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_los_drop", al_sym("marked"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tbytes"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_sbin_bytes",
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("apple"),
                  sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tab"), al_sym("tbytes"))
                ),
                sexp(
                  al_sym("portable"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tab"), al_sym("tbytes"))
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tab")),
                int64_t{8},
                al_sym("w")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("w"), al_sym("len")),
                sexp(al_sym("call-void"), "rt_w1s_sbin_reindex", al_sym("tab"), al_sym("w"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
        int64_t{0},
        int64_t{0}
      )
    )
  );
}

/// Bounded process-wide large-slab reuse pool (Part 1: TTAS lock, exact-size LIFO pop, and full drain).
/// Layout of rt_slab_pool (536 B): [0]=lock, [8]=cnt (0..32), [16]=total_bytes (<= 33816576), [24+16*i]={addr, bytes}.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_slab_pool_part_1() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_slab_pool_lock",
      sexp(sexp(al_sym("p"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("!="),
              sexp(al_sym("xchg"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{1}),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("s"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{0}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("s"), int64_t{64}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("spin-hint")),
                    sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("sched_yield")),
                    sexp(al_sym("set!"), al_sym("s"), int64_t{0})
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_slab_pool_get",
      sexp(sexp(al_sym("bytes"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<"), al_sym("bytes"), int64_t{262144}),
              sexp(al_sym("u>"), al_sym("bytes"), int64_t{16793600})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_slab_pool"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{8}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("xchg"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{1}),
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w1s_slab_pool_lock", al_sym("p"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cnt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8})
                ),
                sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1})),
                sexp(al_sym("found"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym(">="), al_sym("i"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("off"),
                      al_sym("i64"),
                      sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("p"),
                        sexp(al_sym("+"), al_sym("off"), int64_t{8})
                      ),
                      al_sym("bytes")
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}))),
                      sexp(
                        al_sym("set!"),
                        al_sym("found"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("off"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("i"), al_sym("last")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("loff"),
                              al_sym("i64"),
                              sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("last"), int64_t{4}))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("p"),
                            al_sym("off"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("loff"))
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("p"),
                            sexp(al_sym("+"), al_sym("off"), int64_t{8}),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              al_sym("p"),
                              sexp(al_sym("+"), al_sym("loff"), int64_t{8})
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("loff2"),
                            al_sym("i64"),
                            sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("last"), int64_t{4}))
                          )
                        ),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), al_sym("loff2"), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("p"),
                          sexp(al_sym("+"), al_sym("loff2"), int64_t{8}),
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("last")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("p"),
                        int64_t{16},
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{16}),
                          al_sym("bytes")
                        )
                      ),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{0}),
              sexp(al_sym("ret"), al_sym("found"))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_slab_pool_drain",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_slab_pool"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("p"), int64_t{8}),
                int64_t{0}
              ),
              sexp(al_sym("ret"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("ev"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
                sexp(al_sym("ev_n"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("xchg"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{1}),
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_w1s_slab_pool_lock", al_sym("p"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cnt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8})
                  ),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("off"),
                        al_sym("i64"),
                        sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                      ),
                      sexp(al_sym("eoff"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("ev"),
                      al_sym("eoff"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("off"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("ev"),
                      sexp(al_sym("+"), al_sym("eoff"), int64_t{8}),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("p"),
                        sexp(al_sym("+"), al_sym("off"), int64_t{8})
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("p"), al_sym("off"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      sexp(al_sym("+"), al_sym("off"), int64_t{8}),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(al_sym("set!"), al_sym("ev_n"), al_sym("cnt")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{16}, int64_t{0})
              ),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("ev_n")),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("eoff"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{4}))),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("ev"), al_sym("eoff")),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("ev"),
                        sexp(al_sym("+"), al_sym("eoff"), int64_t{8})
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                )
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    )
  );
}

/// Bounded process-wide large-slab reuse pool (Part 2: metadata-scrubbing push with FIFO eviction outside the lock).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_slab_pool_part_2() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_slab_pool_put",
      sexp(sexp(al_sym("m"), al_sym("i64")), sexp(al_sym("bytes"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("m"))),
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{16})
              ),
              sexp(
                al_sym("semi"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_semi_size")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("bytes"), int64_t{262144}),
                sexp(al_sym("u<="), al_sym("bytes"), int64_t{16793600}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("semi"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("semi"), int64_t{1048576})
                ),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("old_totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("u>="), al_sym("old_totb"), int64_t{16}),
                      sexp(al_sym("u<="), al_sym("old_totb"), sexp(al_sym("-"), al_sym("bytes"), int64_t{24}))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("mp"),
                      sexp(al_sym("+"), al_sym("old_totb"), int64_t{16}),
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{0}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{8}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{16}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{24}, int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("p"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_slab_pool"))
                    ),
                    sexp(al_sym("ev"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{512})),
                    sexp(al_sym("ev_n"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("xchg"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{1}),
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_w1s_slab_pool_lock", al_sym("p"))
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("old_cnt"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{8})
                      ),
                      sexp(al_sym("cnt"), al_sym("i64"), al_sym("old_cnt")),
                      sexp(
                        al_sym("tot"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{16})
                      ),
                      sexp(al_sym("drop"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("<"), al_sym("drop"), al_sym("cnt")),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym(">="), sexp(al_sym("-"), al_sym("cnt"), al_sym("drop")), int64_t{32}),
                          sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("tot"), al_sym("bytes")), int64_t{33816576})
                        )
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("doff"),
                            al_sym("i64"),
                            sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("drop"), int64_t{4}))
                          ),
                          sexp(
                            al_sym("ea"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("doff"))
                          ),
                          sexp(
                            al_sym("eb"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              al_sym("p"),
                              sexp(al_sym("+"), al_sym("doff"), int64_t{8})
                            )
                          ),
                          sexp(al_sym("eoff"), al_sym("i64"), sexp(al_sym("shl"), al_sym("ev_n"), int64_t{4}))
                        ),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("ev"), al_sym("eoff"), al_sym("ea")),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("ev"),
                          sexp(al_sym("+"), al_sym("eoff"), int64_t{8}),
                          al_sym("eb")
                        ),
                        sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("-"), al_sym("tot"), al_sym("eb"))),
                        sexp(al_sym("set!"), al_sym("ev_n"), sexp(al_sym("+"), al_sym("ev_n"), int64_t{1})),
                        sexp(al_sym("set!"), al_sym("drop"), sexp(al_sym("+"), al_sym("drop"), int64_t{1}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("drop"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), al_sym("drop"))),
                          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("rem")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("src"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("+"),
                                  int64_t{24},
                                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("k"), al_sym("drop")), int64_t{4})
                                )
                              ),
                              sexp(
                                al_sym("dst"),
                                al_sym("i64"),
                                sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("k"), int64_t{4}))
                              )
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("p"),
                              al_sym("dst"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("p"), al_sym("src"))
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("p"),
                              sexp(al_sym("+"), al_sym("dst"), int64_t{8}),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                al_sym("p"),
                                sexp(al_sym("+"), al_sym("src"), int64_t{8})
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        ),
                        sexp(al_sym("set!"), al_sym("cnt"), al_sym("rem"))
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("woff"),
                          al_sym("i64"),
                          sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("cnt"), int64_t{4}))
                        )
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), al_sym("woff"), al_sym("m")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("p"),
                        sexp(al_sym("+"), al_sym("woff"), int64_t{8}),
                        al_sym("bytes")
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("drop"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("z"), al_sym("i64"), al_sym("cnt"))),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("z"), al_sym("old_cnt")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("zoff"),
                                al_sym("i64"),
                                sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("z"), int64_t{4}))
                              )
                            ),
                            sexp(al_sym("store"), al_sym("i64"), al_sym("p"), al_sym("zoff"), int64_t{0}),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("p"),
                              sexp(al_sym("+"), al_sym("zoff"), int64_t{8}),
                              int64_t{0}
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("z"), sexp(al_sym("+"), al_sym("z"), int64_t{1}))
                        )
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, al_sym("cnt")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("p"),
                      int64_t{16},
                      sexp(al_sym("+"), al_sym("tot"), al_sym("bytes"))
                    )
                  ),
                  sexp(al_sym("store-rel"), al_sym("i64"), al_sym("p"), int64_t{0}, int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("j"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("j"), al_sym("ev_n")),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("eoff"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{4}))),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("munmap"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("ev"), al_sym("eoff")),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            al_sym("ev"),
                            sexp(al_sym("+"), al_sym("eoff"), int64_t{8})
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                    )
                  ),
                  sexp(al_sym("ret"))
                )
              )
            )
          ),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("bytes"))
        ),
        sexp(
          al_sym("apple"),
          sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("m"), al_sym("bytes"))
        ),
        sexp(
          al_sym("portable"),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("bytes"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_slab_leaf_bytes",
      sexp(sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("need"), int64_t{1064960}),
        sexp(al_sym("ret"), int64_t{1064960})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("need"), int64_t{2113536}),
        sexp(al_sym("ret"), int64_t{2113536})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("need"), int64_t{4210688}),
        sexp(al_sym("ret"), int64_t{4210688})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("need"), int64_t{8404992}),
        sexp(al_sym("ret"), int64_t{8404992})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<="), al_sym("need"), int64_t{16793600}),
        sexp(al_sym("ret"), int64_t{16793600})
      ),
      sexp(al_sym("tailcall"), "rt_w1s_los_map_bytes", al_sym("need"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_worker_slab_alloc",
      sexp(
        sexp(al_sym("totb"), al_sym("i64")),
        sexp(al_sym("sub"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2}),
                sexp(al_sym("u<"), al_sym("totb"), int64_t{1048576}),
                sexp(al_sym("u>"), al_sym("totb"), int64_t{16777232}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-base")), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(al_sym("=="), al_sym("sb"), int64_t{1}),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(al_sym(">"), sexp(al_sym("call"), "rt_w1s_max_heap_cap"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("u<"), sexp(al_sym("tc-load"), al_sym("nursery-size")), int64_t{1048576}),
                sexp(
                  al_sym("u>="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
                    int64_t{0}
                  ),
                  int64_t{16777216}
                )
              ),
              sexp(al_sym("ret"), int64_t{0}, int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("bytes"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_slab_leaf_bytes",
                    sexp(al_sym("+"), al_sym("totb"), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("cached"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_slab_pool_get", al_sym("bytes"))
                ),
                sexp(
                  al_sym("fresh"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("cached"), int64_t{0}),
                    int64_t{0},
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("cached"), int64_t{0}),
                    al_sym("cached"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("bytes"),
                      int64_t{3},
                      int64_t{34},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_slab_pool_drain"),
                  sexp(
                    al_sym("set!"),
                    al_sym("m"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("bytes"),
                      int64_t{3},
                      int64_t{34},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                ),
                sexp(al_sym("ret"), int64_t{0}, int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("m")))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{0}, al_sym("bytes")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{8}, int64_t{1}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("mp"),
                  int64_t{16},
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("shl"), al_sym("totb"), int64_t{8}),
                    sexp(al_sym("or"), al_sym("sub"), int64_t{4})
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{24}, al_sym("n")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("mp"),
                  sexp(al_sym("+"), al_sym("totb"), int64_t{16}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("call"),
                      "rt_w1s_los_reg",
                      al_sym("tc"),
                      al_sym("m"),
                      al_sym("totb"),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("bytes")),
                    sexp(al_sym("ret"), int64_t{0}, int64_t{0})
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("m"), int64_t{16}), al_sym("fresh"))
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{0}, int64_t{0}))
      )
    )
  );
}

/// Non-moving Large-Object Space (LOS) promotion helpers for pointer-free leaves (>= 256 KiB): slabs use the exact
/// xf-leaf layout ([bytes, refcnt, hdr|4, payload..., freeze_memo=0]) tracked in TC+69648 so major GC marks in O(1)
/// without copying, minor GC skips them, actor spawn/send shares them zero-copy, and actor/lib teardown frees them.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_los_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_los_map_bytes",
      sexp(sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("mask"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16383},
              int64_t{4095}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("and"),
            sexp(al_sym("+"), al_sym("need"), al_sym("mask")),
            sexp(al_sym("xor"), al_sym("mask"), int64_t{-1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_los_reg",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64")),
        sexp(al_sym("totb"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
            )
          ),
          sexp(
            al_sym("len"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tab"), int64_t{0}),
            sexp(al_sym(">="), al_sym("len"), al_sym("cap"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ncap"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("cap"), int64_t{0}),
                  int64_t{128},
                  sexp(al_sym("shl"), al_sym("cap"), int64_t{1})
                )
              ),
              sexp(
                al_sym("tsz"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_sbin_bytes", al_sym("ncap"))
              ),
              sexp(
                al_sym("ntab"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("tsz"),
                  int64_t{3},
                  int64_t{34},
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("ntab"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("ntab"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ntab")),
              int64_t{0},
              al_sym("ncap")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ntab")),
              int64_t{8},
              al_sym("len")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tab"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntab"), int64_t{16})),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
                  sexp(al_sym("shl"), al_sym("len"), int64_t{3})
                ),
                sexp(al_sym("call-void"), "rt_w1s_sbin_reindex", al_sym("ntab"), al_sym("len")),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("apple"),
                    sexp(
                      al_sym("call-void"),
                      "rt_pal_munmap_raw",
                      al_sym("tab"),
                      sexp(al_sym("call"), "rt_w1s_sbin_bytes", al_sym("cap"))
                    )
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("tab"),
                      sexp(al_sym("call"), "rt_w1s_sbin_bytes", al_sym("cap"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0},
              al_sym("ntab")
            ),
            sexp(al_sym("set!"), al_sym("tab"), al_sym("ntab"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("slot"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1s_sbin_slot", al_sym("tab"), al_sym("m"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
            al_sym("len"),
            int64_t{8},
            int64_t{0},
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
              sexp(al_sym("or"), al_sym("m"), int64_t{1}),
              al_sym("m")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{0},
            sexp(al_sym("+"), al_sym("len"), int64_t{1})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tab")),
            int64_t{8},
            sexp(al_sym("+"), al_sym("len"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("is_maj"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
                int64_t{0},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
                    int64_t{0}
                  ),
                  al_sym("totb")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
                int64_t{0},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
                    int64_t{0}
                  ),
                  int64_t{1}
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
      "rt_w1s_los_try_promote",
      sexp(
        sexp(al_sym("op_i"), al_sym("i64")),
        sexp(al_sym("chdr"), al_sym("i64")),
        sexp(al_sym("tg"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("is_maj"), int64_t{0}),
              sexp(al_sym(">"), sexp(al_sym("call"), "rt_w1s_max_heap_cap"), int64_t{0})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("chdr"), int64_t{248})),
              sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("chdr"), int64_t{8})),
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("chdr"), int64_t{7}), int64_t{0}),
                sexp(al_sym("u<"), al_sym("totb"), int64_t{262144}),
                sexp(al_sym("u>"), al_sym("totb"), int64_t{536870912}),
                sexp(al_sym("=="), al_sym("sb"), int64_t{1}),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122904})),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{136})
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("not"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{16})
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{248})
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("bytes"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_los_map_bytes",
                    sexp(al_sym("+"), al_sym("totb"), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("cached"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_slab_pool_get", al_sym("bytes"))
                ),
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("cached"), int64_t{0}),
                    al_sym("cached"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("bytes"),
                      int64_t{3},
                      int64_t{34},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_slab_pool_drain"),
                  sexp(
                    al_sym("set!"),
                    al_sym("m"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("bytes"),
                      int64_t{3},
                      int64_t{34},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_los_reg",
                    al_sym("tc"),
                    al_sym("m"),
                    al_sym("totb"),
                    int64_t{1}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("impl"),
                    sexp(
                      al_sym("apple"),
                      sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("m"), al_sym("bytes"))
                    ),
                    sexp(
                      al_sym("portable"),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("bytes"))
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("m"))),
                  sexp(al_sym("nobj"), al_sym("i64"), sexp(al_sym("+"), al_sym("m"), int64_t{16}))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{0}, al_sym("bytes")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("mp"), int64_t{8}, int64_t{1}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("mp"),
                  int64_t{16},
                  sexp(al_sym("or"), al_sym("chdr"), int64_t{4})
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{24})),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("op_i"), int64_t{8})),
                  sexp(al_sym("-"), al_sym("totb"), int64_t{8})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("mp"),
                  sexp(al_sym("+"), al_sym("totb"), int64_t{16}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("op_i")),
                  int64_t{0},
                  sexp(al_sym("or"), al_sym("nobj"), int64_t{1})
                ),
                sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("nobj"), al_sym("tg")))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_los_drop",
      sexp(sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("m")),
            int64_t{8},
            int64_t{-1}
          ),
          int64_t{1}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bytes"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{0})
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("apple"),
            sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("m"), al_sym("bytes"))
          ),
          sexp(
            al_sym("portable"),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("bytes"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_los_release_all_tc",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("unmap_tab"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("len"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            ),
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
            ),
            sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("+"), al_sym("tab"), int64_t{16})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("len")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ep")),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{0}
                    ),
                    int64_t{-2}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w1s_los_drop", al_sym("m"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tab")),
            int64_t{8},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("unmap_tab"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bytes"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_sbin_bytes", al_sym("cap"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("apple"),
                  sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tab"), al_sym("bytes"))
                ),
                sexp(
                  al_sym("portable"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tab"), al_sym("bytes"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("len"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w1s_sbin_reindex", al_sym("tab"), int64_t{0})
            )
          )
        )
      )
    )
  );
}

/// ACR-aware initial old-gen sizing and soft-end cap for rt_old_alloc so pooled 64 KiB..2 MiB ACR actor slabs stay in
/// their bucket instead of mapping 1 MiB up front or filling past 2 MiB and thrashing raw unpooled mmap/munmap pairs.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_old_sizing_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_old_init_sz",
      sexp(sexp(al_sym("sz"), al_sym("i64")), sexp(al_sym("nsz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pgmask"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16383},
              int64_t{4095}
            )
          ),
          sexp(
            al_sym("need_sz"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), al_sym("sz"), al_sym("pgmask")),
              sexp(al_sym("xor"), al_sym("pgmask"), int64_t{-1})
            )
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("base0"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("nsz"), int64_t{1048576}),
                  al_sym("nsz"),
                  int64_t{1048576}
                )
              ),
              sexp(
                al_sym("base_sz"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("base0"), al_sym("mcap"))
                  ),
                  al_sym("mcap"),
                  al_sym("base0")
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("base_sz"), al_sym("need_sz")),
                al_sym("need_sz"),
                al_sym("base_sz")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("need_sz"), int64_t{65536}),
              int64_t{65536},
              al_sym("need_sz")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("need_sz"), int64_t{2097152}),
          sexp(al_sym("ret"), al_sym("need_sz"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("want0"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("sz"), int64_t{2}), al_sym("nsz")),
                int64_t{4096}
              )
            ),
            sexp(
              al_sym("want"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("want0"), al_sym("mcap"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("need_sz"), al_sym("mcap")),
                  al_sym("need_sz"),
                  al_sym("mcap")
                ),
                al_sym("want0")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("want"), int64_t{65536}),
            sexp(al_sym("ret"), int64_t{65536})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("want"), int64_t{131072}),
            sexp(al_sym("ret"), int64_t{131072})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("want"), int64_t{262144}),
            sexp(al_sym("ret"), int64_t{262144})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("want"), int64_t{524288}),
            sexp(al_sym("ret"), int64_t{524288})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("want"), int64_t{1048576}),
            sexp(al_sym("ret"), int64_t{1048576})
          ),
          sexp(al_sym("ret"), int64_t{2097152})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_old_soft_oe",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("ob"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
            sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("oe"), al_sym("os")), al_sym("mcap"))
          ),
          sexp(al_sym("set!"), al_sym("oe"), sexp(al_sym("+"), al_sym("os"), al_sym("mcap")))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("=="), al_sym("ob"), al_sym("os")),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122904})),
              int64_t{0}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), al_sym("oe"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("osz"), al_sym("i64"), sexp(al_sym("-"), al_sym("oe"), al_sym("os")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("osz"), int64_t{65536}),
            sexp(al_sym("u>"), al_sym("osz"), int64_t{2097152}),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), al_sym("osz"), sexp(al_sym("-"), al_sym("osz"), int64_t{1})),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), al_sym("oe"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
            sexp(al_sym("semi"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("semi-size"))),
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("semi"), int64_t{65536}),
                int64_t{65536},
                al_sym("semi")
              )
            ),
            sexp(al_sym("r4"), al_sym("i64"), sexp(al_sym("shl"), al_sym("sz"), int64_t{2})),
            sexp(
              al_sym("span"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("base"), al_sym("r4")),
                al_sym("r4"),
                al_sym("base")
              )
            ),
            sexp(
              al_sym("lim1"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("os"), sexp(al_sym("+"), al_sym("span"), al_sym("nsz"))),
                int64_t{4096}
              )
            ),
            sexp(
              al_sym("margin"),
              al_sym("i64"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("nsz"), al_sym("sz")), int64_t{8192})
            ),
            sexp(
              al_sym("lim2"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("osz"), al_sym("margin")),
                sexp(al_sym("+"), al_sym("os"), sexp(al_sym("-"), al_sym("osz"), al_sym("margin"))),
                al_sym("oe")
              )
            ),
            sexp(
              al_sym("lim"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("lim1"), al_sym("lim2")),
                al_sym("lim1"),
                al_sym("lim2")
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), al_sym("lim"), al_sym("oe")),
              al_sym("lim"),
              al_sym("oe")
            )
          )
        )
      )
    )
  );
}

/// Drop future blocks during collection without requiring a current TC.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_future_release() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_release_blk",
      sexp(sexp(al_sym("blk"), al_sym("i64")), sexp(al_sym("tab"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("if"), sexp(al_sym("<="), al_sym("blk"), int64_t{2}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("blk"), int64_t{56})),
              int64_t{0},
              int64_t{-1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("old"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("enc"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("blk"), int64_t{40})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("enc"), int64_t{7}), int64_t{0}),
                sexp(al_sym("!="), al_sym("enc"), int64_t{7}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("enc"), int64_t{-8}), int64_t{0})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("em"), al_sym("i64"), sexp(al_sym("and"), al_sym("enc"), int64_t{-8})),
                  sexp(
                    al_sym("fl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("em")), int64_t{16})
                  ),
                  sexp(
                    al_sym("eab"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("em")), int64_t{8})
                  ),
                  sexp(
                    al_sym("need_w2p"),
                    al_sym("b1"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{62}), int64_t{1}),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{60}), int64_t{1}),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{61}), int64_t{1}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("fl"), int64_t{58}), int64_t{1}),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("and"), al_sym("need_w2p"), sexp(al_sym("!="), al_sym("tab"), int64_t{0})),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("blk")),
                      int64_t{0},
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("tab")),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("tab")),
                      int64_t{16},
                      al_sym("blk")
                    ),
                    sexp(al_sym("ret"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("eab"), int64_t{0}),
                  sexp(
                    al_sym("impl"),
                    sexp(
                      al_sym("apple"),
                      sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("em"), al_sym("eab"))
                    ),
                    sexp(
                      al_sym("portable"),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("em"), al_sym("eab"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bsz"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                    int64_t{16384},
                    int64_t{4096}
                  )
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("apple"),
                  sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("blk"), al_sym("bsz"))
                ),
                sexp(
                  al_sym("portable"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("blk"), al_sym("bsz"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 9 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 5 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_weak_reg_tc",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("fut_obj"), al_sym("i64")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("free_fn"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tab"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("len"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
              ),
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("len"), al_sym("cap")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("old_bytes"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), int64_t{32}, sexp(al_sym("*"), al_sym("cap"), int64_t{24})),
                        int64_t{4095}
                      ),
                      int64_t{-4096}
                    )
                  ),
                  sexp(
                    al_sym("new_bytes"),
                    al_sym("i64"),
                    sexp(al_sym("shl"), al_sym("old_bytes"), int64_t{1})
                  ),
                  sexp(
                    al_sym("new_cap"),
                    al_sym("i64"),
                    sexp(al_sym("udiv"), sexp(al_sym("-"), al_sym("new_bytes"), int64_t{32}), int64_t{24})
                  ),
                  sexp(
                    al_sym("ntab"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("new_bytes"),
                      int64_t{3},
                      int64_t{34},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<="), al_sym("ntab"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("ntab"), int64_t{-4096})
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("ntab")),
                  sexp(al_sym("i64->ptr"), al_sym("tab")),
                  sexp(al_sym("+"), int64_t{32}, sexp(al_sym("*"), al_sym("len"), int64_t{24}))
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tab"), al_sym("old_bytes")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("ntab")),
                  int64_t{0},
                  al_sym("new_cap")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
                  int64_t{0},
                  al_sym("ntab")
                ),
                sexp(al_sym("set!"), al_sym("tab"), al_sym("ntab"))
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("tab"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{4096},
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("tab"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("tab"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tab")),
              int64_t{0},
              int64_t{169}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tab")),
              int64_t{8},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tab")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tab")),
              int64_t{24},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0},
              al_sym("tab")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("len2"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            ),
            sexp(
              al_sym("ep"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("tab"), int64_t{32}),
                  sexp(al_sym("*"), al_sym("len2"), int64_t{24})
                )
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{0}, al_sym("fut_obj")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{8}, al_sym("blk")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{16}, int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tab")),
            int64_t{8},
            sexp(al_sym("+"), al_sym("len2"), int64_t{1})
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_weak_reg",
      sexp(
        sexp(al_sym("fut_obj"), al_sym("i64")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("free_fn"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_fut_weak_reg_tc",
        sexp(al_sym("tc-load"), al_sym("base")),
        al_sym("fut_obj"),
        al_sym("blk"),
        al_sym("free_fn")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_weak_unreg",
      sexp(sexp(al_sym("blk"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("len"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            ),
            sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("+"), al_sym("tab"), int64_t{32})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("len")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("*"), al_sym("i"), int64_t{24}))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    sexp(al_sym("+"), al_sym("off"), int64_t{8})
                  ),
                  al_sym("blk")
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("last"), al_sym("i64"), sexp(al_sym("-"), al_sym("len"), int64_t{1}))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("i"), al_sym("last")),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("loff"), al_sym("i64"), sexp(al_sym("*"), al_sym("last"), int64_t{24}))),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        al_sym("off"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ep")),
                          al_sym("loff")
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        sexp(al_sym("+"), al_sym("off"), int64_t{8}),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ep")),
                          sexp(al_sym("+"), al_sym("loff"), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("ep")),
                          sexp(al_sym("+"), al_sym("loff"), int64_t{16})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tab")),
                    int64_t{8},
                    al_sym("last")
                  ),
                  sexp(al_sym("ret"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_weak_sweep",
      sexp(
        sexp(al_sym("tc"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("len"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            ),
            sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("+"), al_sym("tab"), int64_t{32})),
            sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("-"), al_sym("ne"), al_sym("ns"))),
            sexp(al_sym("osz"), al_sym("i64"), sexp(al_sym("-"), al_sym("oe"), al_sym("os"))),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("has_old"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("len")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("*"), al_sym("i"), int64_t{24})),
                sexp(
                  al_sym("fobj"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    al_sym("off")
                  )
                ),
                sexp(
                  al_sym("blk"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    sexp(al_sym("+"), al_sym("off"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("in_n"),
                  al_sym("b1"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("fobj"), al_sym("ns")), al_sym("nsz"))
                  )
                ),
                sexp(
                  al_sym("in_o"),
                  al_sym("b1"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("fobj"), al_sym("os")), al_sym("osz"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("or"), al_sym("in_n"), al_sym("in_o")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hdr"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("fobj")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("moved"), al_sym("i64"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1})),
                        sexp(al_sym("woff"), al_sym("i64"), sexp(al_sym("*"), al_sym("w"), int64_t{24}))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        al_sym("woff"),
                        al_sym("moved")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        sexp(al_sym("+"), al_sym("woff"), int64_t{8}),
                        al_sym("blk")
                      ),
                      sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("+"), al_sym("w"), int64_t{1}))
                    ),
                    sexp(al_sym("call-void"), "rt_w1s_fut_release_blk", al_sym("blk"), al_sym("tab"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("woff"), al_sym("i64"), sexp(al_sym("*"), al_sym("w"), int64_t{24}))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("w"), al_sym("i")),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        al_sym("woff"),
                        al_sym("fobj")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        sexp(al_sym("+"), al_sym("woff"), int64_t{8}),
                        al_sym("blk")
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("+"), al_sym("w"), int64_t{1})),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                      sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("fobj"), al_sym("os")), al_sym("osz"))
                    ),
                    sexp(al_sym("set!"), al_sym("has_old"), int64_t{1})
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tab")),
            int64_t{8},
            al_sym("w")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tab")),
              int64_t{24},
              sexp(al_sym("shl"), al_sym("w"), int64_t{32})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("!="), al_sym("has_old"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tab")),
                int64_t{24},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("tab")),
                    int64_t{24}
                  ),
                  int64_t{1}
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_drain_final",
      sexp(sexp(al_sym("tab"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tab"))),
          sexp(
            al_sym("bsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{16384},
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("blk"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tab")),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("blk"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("tp"),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("blk")), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("blk")),
                    int64_t{40}
                  ),
                  int64_t{-8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("mp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("m"))),
                  sexp(
                    al_sym("bytes"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{16}),
                      int64_t{288230376151711744LL}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rp"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          al_sym("m"),
                          sexp(
                            al_sym("+"),
                            int64_t{48},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{32})
                          )
                        )
                      ),
                      sexp(
                        al_sym("nr"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("mp"), int64_t{40})
                      ),
                      sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("i"), al_sym("nr")),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("r"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("rp")),
                              al_sym("i"),
                              int64_t{8},
                              int64_t{0}
                            )
                          ),
                          sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("and"), al_sym("r"), int64_t{7}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("k"), int64_t{1}),
                            sexp(al_sym("=="), al_sym("k"), int64_t{3})
                          ),
                          sexp(
                            al_sym("call-void"),
                            "rt_w2p_sbin_drop",
                            sexp(al_sym("-"), al_sym("r"), al_sym("k"))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("k"), int64_t{2}),
                            sexp(
                              al_sym("call-void"),
                              "rt_w1s_fut_release_blk",
                              sexp(al_sym("-"), al_sym("r"), int64_t{2}),
                              al_sym("tab")
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("apple"),
                    sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("m"), al_sym("bytes"))
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), al_sym("bytes"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("apple"),
              sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("blk"), al_sym("bsz"))
            ),
            sexp(
              al_sym("portable"),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("blk"), al_sym("bsz"))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("blk"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tab")),
              int64_t{16}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_weak_release_all",
      sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("unmap_tab"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("len"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            ),
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
            ),
            sexp(al_sym("ep"), al_sym("i64"), sexp(al_sym("+"), al_sym("tab"), int64_t{32})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("len")),
            sexp(
              al_sym("call-void"),
              "rt_w1s_fut_release_blk",
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ep")),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("i"), int64_t{24}), int64_t{8})
              ),
              al_sym("tab")
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tab")),
            int64_t{8},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tab")),
            int64_t{24},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("unmap_tab"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("bytes"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), int64_t{32}, sexp(al_sym("*"), al_sym("cap"), int64_t{24})),
                      int64_t{4095}
                    ),
                    int64_t{-4096}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w1s_fut_drain_final", al_sym("tab")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("apple"),
                  sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("tab"), al_sym("bytes"))
                ),
                sexp(
                  al_sym("portable"),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tab"), al_sym("bytes"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 10 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_fut_weak_unmap_tab",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tab"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{0})
            ),
            sexp(
              al_sym("bytes"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), int64_t{32}, sexp(al_sym("*"), al_sym("cap"), int64_t{24})),
                  int64_t{4095}
                ),
                int64_t{-4096}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("tab"), al_sym("bytes"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_copy_2gen",
      sexp(
        sexp(al_sym("v"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("v"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("v"), al_sym("tg"))),
            sexp(
              al_sym("nsz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
                ),
                sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("osz"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                ),
                sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("not"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("os")), al_sym("osz")),
                sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz"))
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{5})
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("os"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69648})
                      ),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hdr"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0}),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{144})
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_w1s_sbin_mark",
                        sexp(al_sym("-"), al_sym("obj"), int64_t{16})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), al_sym("v"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("hdr"), int64_t{1}), al_sym("tg"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("totb"), int64_t{262144})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("lv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1s_los_try_promote",
                        al_sym("obj"),
                        al_sym("hdr"),
                        al_sym("tg"),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("lv"), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("lv"))
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("dst"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj"))),
                  sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("dst"), al_sym("totb"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("hdr")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("totb"), int64_t{24}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{8},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{16},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("totb"), int64_t{16}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      int64_t{8},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("totb"), int64_t{32}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          int64_t{8},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          int64_t{16},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("dp"),
                          int64_t{24},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("totb"), int64_t{40}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("dp"),
                            int64_t{8},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("dp"),
                            int64_t{16},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("dp"),
                            int64_t{24},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("dp"),
                            int64_t{32},
                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{32})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("totb"), int64_t{48}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("dp"),
                              int64_t{8},
                              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("dp"),
                              int64_t{16},
                              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("dp"),
                              int64_t{24},
                              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{24})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("dp"),
                              int64_t{32},
                              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{32})
                            ),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("dp"),
                              int64_t{40},
                              sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(al_sym("sp"), al_sym("i64"), sexp(al_sym("+"), al_sym("obj"), int64_t{8})),
                              sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("+"), al_sym("dst"), int64_t{8})),
                              sexp(al_sym("end_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("dst"), al_sym("totb")))
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("wp"), int64_t{16}), al_sym("end_p")),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("wp")),
                                int64_t{0},
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("wp")),
                                int64_t{8},
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{8})
                              ),
                              sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("sp"), int64_t{16})),
                              sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{16}))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u<"), al_sym("wp"), al_sym("end_p")),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("wp")),
                                int64_t{0},
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{0})
                              )
                            )
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("op"),
                  int64_t{0},
                  sexp(al_sym("or"), al_sym("dst"), int64_t{1})
                ),
                sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 11 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: static-quoted rt_w1s_gc_scan_range_2gen (>= 128 cells).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_gc_scan_range_2gen",
      sexp(
        sexp(al_sym("s_i"), al_sym("i64")),
        sexp(al_sym("e_i"), al_sym("i64")),
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("os"), al_sym("i64")),
        sexp(al_sym("oe"), al_sym("i64")),
        sexp(al_sym("to_slot"), al_sym("i64")),
        sexp(al_sym("is_maj"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), al_sym("s_i")),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("ne"), al_sym("ns"))
              ),
              sexp(al_sym("-"), al_sym("ne"), al_sym("ns")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("osz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
              ),
              sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sbin_tab"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                sexp(al_sym("=="), al_sym("os"), int64_t{0})
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69648})
                ),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("to_p"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("to_slot")),
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), al_sym("cur"), al_sym("e_i")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ov"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ov"), int64_t{7}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("tg"), int64_t{1}), int64_t{6}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("ov"), al_sym("tg")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("os")), al_sym("osz")),
                    sexp(al_sym("u<"), sexp(al_sym("-"), al_sym("obj"), al_sym("ns")), al_sym("nsz"))
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("op"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj"))),
                      sexp(
                        al_sym("chdr"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("chdr"), int64_t{6152}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("chdr"), int64_t{1}), int64_t{0}),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          sexp(al_sym("or"), sexp(al_sym("-"), al_sym("chdr"), int64_t{1}), al_sym("tg"))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(al_sym("ctot"), al_sym("i64"), sexp(al_sym("shr"), al_sym("chdr"), int64_t{8})),
                            sexp(al_sym("lv"), al_sym("i64"), int64_t{0})
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                              sexp(al_sym("u>="), al_sym("ctot"), int64_t{262144})
                            ),
                            sexp(
                              al_sym("set!"),
                              al_sym("lv"),
                              sexp(
                                al_sym("call"),
                                "rt_w1s_los_try_promote",
                                al_sym("obj"),
                                al_sym("chdr"),
                                al_sym("tg"),
                                int64_t{1}
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("lv"), int64_t{0}),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cur")),
                                int64_t{0},
                                al_sym("lv")
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("!="), al_sym("is_maj"), int64_t{0}),
                                  sexp(al_sym("=="), al_sym("os"), int64_t{0})
                                ),
                                sexp(
                                  al_sym("set!"),
                                  al_sym("sbin_tab"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("i64->ptr"),
                                      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69648})
                                    ),
                                    int64_t{0}
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, al_sym("chdr")),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>="), al_sym("ctot"), int64_t{56}),
                                sexp(
                                  al_sym("let"),
                                  sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("-"), al_sym("ctot"), int64_t{32}))),
                                  sexp(
                                    al_sym("while"),
                                    sexp(al_sym(">"), al_sym("off"), int64_t{8}),
                                    sexp(
                                      al_sym("vstore"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("to_p"),
                                      al_sym("off"),
                                      sexp(
                                        al_sym("vload"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("op"),
                                        al_sym("off")
                                      )
                                    ),
                                    sexp(
                                      al_sym("vstore"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("to_p"),
                                      sexp(al_sym("+"), al_sym("off"), int64_t{16}),
                                      sexp(
                                        al_sym("vload"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("op"),
                                        sexp(al_sym("+"), al_sym("off"), int64_t{16})
                                      )
                                    ),
                                    sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("-"), al_sym("off"), int64_t{32}))
                                  ),
                                  sexp(
                                    al_sym("vstore"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("to_p"),
                                    int64_t{8},
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("op"),
                                      int64_t{8}
                                    )
                                  ),
                                  sexp(
                                    al_sym("vstore"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("to_p"),
                                    int64_t{24},
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("op"),
                                      int64_t{24}
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("=="), al_sym("ctot"), int64_t{24}),
                                  sexp(
                                    al_sym("vstore"),
                                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                    al_sym("to_p"),
                                    int64_t{8},
                                    sexp(
                                      al_sym("vload"),
                                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                      al_sym("op"),
                                      int64_t{8}
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("=="), al_sym("ctot"), int64_t{32}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(
                                        al_sym("store"),
                                        al_sym("i64"),
                                        al_sym("to_p"),
                                        int64_t{8},
                                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                      ),
                                      sexp(
                                        al_sym("vstore"),
                                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                        al_sym("to_p"),
                                        int64_t{16},
                                        sexp(
                                          al_sym("vload"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("op"),
                                          int64_t{16}
                                        )
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("=="), al_sym("ctot"), int64_t{40}),
                                      sexp(
                                        al_sym("progn"),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("to_p"),
                                          int64_t{8},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{8}
                                          )
                                        ),
                                        sexp(
                                          al_sym("vstore"),
                                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                          al_sym("to_p"),
                                          int64_t{24},
                                          sexp(
                                            al_sym("vload"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("op"),
                                            int64_t{24}
                                          )
                                        )
                                      ),
                                      sexp(
                                        al_sym("if"),
                                        sexp(al_sym("=="), al_sym("ctot"), int64_t{48}),
                                        sexp(
                                          al_sym("progn"),
                                          sexp(
                                            al_sym("vstore"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("to_p"),
                                            int64_t{8},
                                            sexp(
                                              al_sym("vload"),
                                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                              al_sym("op"),
                                              int64_t{8}
                                            )
                                          ),
                                          sexp(
                                            al_sym("vstore"),
                                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                            al_sym("to_p"),
                                            int64_t{24},
                                            sexp(
                                              al_sym("vload"),
                                              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                                              al_sym("op"),
                                              int64_t{24}
                                            )
                                          ),
                                          sexp(
                                            al_sym("store"),
                                            al_sym("i64"),
                                            al_sym("to_p"),
                                            int64_t{40},
                                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{40})
                                          )
                                        ),
                                        sexp(
                                          al_sym("if"),
                                          sexp(al_sym("=="), al_sym("ctot"), int64_t{16}),
                                          sexp(
                                            al_sym("store"),
                                            al_sym("i64"),
                                            al_sym("to_p"),
                                            int64_t{8},
                                            sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                                          )
                                        )
                                      )
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                al_sym("op"),
                                int64_t{0},
                                sexp(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("to_p")), int64_t{1})
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("cur")),
                                int64_t{0},
                                sexp(al_sym("or"), sexp(al_sym("ptr->i64"), al_sym("to_p")), al_sym("tg"))
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("to_p"),
                                sexp(al_sym("ptr+"), al_sym("to_p"), al_sym("ctot"))
                              )
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("to_p")))),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("to_p"), int64_t{0}, int64_t{6152}),
                        sexp(
                          al_sym("vstore"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("to_p"),
                          int64_t{8},
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                            al_sym("op"),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("op"),
                          int64_t{0},
                          sexp(al_sym("or"), al_sym("np"), int64_t{1})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          sexp(al_sym("or"), al_sym("np"), al_sym("tg"))
                        ),
                        sexp(al_sym("set!"), al_sym("to_p"), sexp(al_sym("ptr+"), al_sym("to_p"), int64_t{24}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("sbin_tab"), int64_t{0}),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                        sexp(al_sym("=="), al_sym("tg"), int64_t{5})
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("hdr"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{4}), int64_t{0}),
                          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{144})
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_w1s_sbin_mark_in",
                          al_sym("sbin_tab"),
                          sexp(al_sym("-"), al_sym("obj"), int64_t{16})
                        )
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{8}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("to_slot")),
          int64_t{0},
          sexp(al_sym("ptr->i64"), al_sym("to_p"))
        )
      )
    )
  );
}

/// Part 12 of the xa-air-rt-w1s-gc-arena-routines Alien-S routine bundle: `rt_w1s_gc_scan_major_fast` and its `rt_w1s_gc_scan_major_loop` driver.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines_part_12() {
  return xa_air_rt_w1s_rt_w1s_gc_scan_major_loop_forms();
}

/// Assembles the gc-arena-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
[[nodiscard]] AlVal xa_air_rt_w1s_gc_arena_routines() {
  return al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(xa_air_rt_w1s_gc_arena_routines_part_01(), xa_air_rt_w1s_gc_arena_routines_part_02()), xa_air_rt_w1s_gc_arena_routines_part_03()), xa_air_rt_w1s_gc_arena_routines_part_04()), xa_air_rt_w1s_gc_arena_routines_part_05()), xa_air_rt_w1s_gc_arena_routines_part_06()), xa_air_rt_w1s_gc_arena_routines_part_07()), xa_air_rt_w1s_gc_arena_routines_part_08()), xa_air_rt_w1s_sbin_routines()), xa_air_rt_w1s_slab_pool_part_1()), xa_air_rt_w1s_slab_pool_part_2()), xa_air_rt_w1s_los_routines()), xa_air_rt_w1s_old_sizing_routines()), al_append(xa_air_rt_w1s_gc_future_release(), xa_air_rt_w1s_max_heap_routines())), xa_air_rt_w1s_gc_arena_routines_part_09()), xa_air_rt_w1s_gc_arena_routines_part_10()), xa_air_rt_w1s_gc_arena_routines_part_11()), xa_air_rt_w1s_gc_arena_routines_part_12()), xa_air_rt_w1s_gc_arena_routines_b());
}

/// Returns the adaptive main-nursery routines: once the init prefix retires (rt_w1s_promote_init_prefix) the main
/// thread allocates in a soft prefix [ns, ns + soft) of its nursery that minor collections grow toward nursery-size
/// when they find enough survivors or stack roots, so a program that allocates little keeps a small resident set.
[[nodiscard]] AlVal xa_air_rt_w1s_nursery_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_soft0",
      sexp(sexp(al_sym("nsz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap"))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("mcap"), al_sym("nsz"))
          ),
          sexp(al_sym("ret"), al_sym("mcap"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("u<"), al_sym("nsz"), int64_t{1048576}),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_compile_run_p"), int64_t{0})
        ),
        sexp(al_sym("ret"), al_sym("nsz"))
      ),
      sexp(al_sym("ret"), int64_t{1048576})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_next_end",
      sexp(
        sexp(al_sym("ns"), al_sym("i64")),
        sexp(al_sym("ne"), al_sym("i64")),
        sexp(al_sym("surv"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
              int64_t{0}
            )
          ),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(al_sym("nsz0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u<"), al_sym("mcap"), al_sym("nsz0"))
              ),
              al_sym("mcap"),
              al_sym("nsz0")
            )
          ),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("-"), al_sym("ne"), al_sym("ns")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ns"), al_sym("rb")),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("u>="), al_sym("cur"), al_sym("nsz"))
          ),
          sexp(al_sym("tailcall"), "rt_w1s_nursery_soft_end", al_sym("ns"), al_sym("ne"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("top"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_argv")),
                int64_t{0}
              )
            ),
            sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("fp-get"))),
            sexp(
              al_sym("s0"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), al_sym("nsz"), int64_t{1048576}),
                al_sym("nsz"),
                int64_t{1048576}
              )
            ),
            sexp(
              al_sym("work"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("surv"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("top"), al_sym("fp")),
                  sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("top"), al_sym("fp")), int64_t{3}),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("nxt"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), sexp(al_sym("*"), al_sym("work"), int64_t{6}), al_sym("cur")),
                al_sym("nsz"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), sexp(al_sym("shl"), al_sym("work"), int64_t{4}), al_sym("cur")),
                    sexp(al_sym("u>="), sexp(al_sym("tc-load"), al_sym("gc-bytes-live")), al_sym("cur"))
                  ),
                  sexp(al_sym("shl"), al_sym("cur"), int64_t{1}),
                  al_sym("cur")
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nxt"), al_sym("nsz")),
            sexp(al_sym("set!"), al_sym("nxt"), al_sym("nsz"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u<"), al_sym("cur"), al_sym("s0")),
              sexp(al_sym("u<"), al_sym("nxt"), al_sym("nsz"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_w2s_thp_advise",
                sexp(al_sym("+"), al_sym("ns"), al_sym("cur")),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("ns"), al_sym("s0")), int64_t{2097151}),
                  int64_t{-2097152}
                ),
                int64_t{15}
              ),
              sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("ns"), al_sym("s0")))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nxt"), al_sym("cur")),
            sexp(
              al_sym("call-void"),
              "rt_w1s_nursery_grow_pf",
              sexp(al_sym("+"), al_sym("ns"), al_sym("cur")),
              sexp(al_sym("+"), al_sym("ns"), al_sym("nxt"))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("ns"), al_sym("nxt")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_lift",
      sexp(sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(al_sym("mcap"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_max_heap_cap")),
          sexp(al_sym("nsz0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(
            al_sym("nsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("mcap"), int64_t{0}),
                sexp(al_sym("u<"), al_sym("mcap"), al_sym("nsz0"))
              ),
              al_sym("mcap"),
              al_sym("nsz0")
            )
          ),
          sexp(al_sym("full"), al_sym("i64"), sexp(al_sym("+"), al_sym("ns"), al_sym("nsz"))),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
              int64_t{0}
            )
          ),
          sexp(al_sym("tgt"), al_sym("i64"), sexp(al_sym("-"), al_sym("ne"), al_sym("ns")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("!="), al_sym("ns"), al_sym("rb")),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("hl-get")), al_sym("ne")),
            sexp(al_sym("u>="), al_sym("ne"), al_sym("full")),
            sexp(al_sym("u<="), al_sym("need"), al_sym("ne")),
            sexp(al_sym("u>"), al_sym("need"), al_sym("full")),
            sexp(al_sym("=="), al_sym("tgt"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("ns"), al_sym("tgt")), al_sym("need")),
          sexp(al_sym("set!"), al_sym("tgt"), sexp(al_sym("shl"), al_sym("tgt"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("tgt"), al_sym("nsz")),
          sexp(al_sym("set!"), al_sym("tgt"), al_sym("nsz"))
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("nursery-end"),
          sexp(al_sym("+"), al_sym("ns"), al_sym("tgt"))
        ),
        sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("ns"), al_sym("tgt"))),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_unsoft",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(
            al_sym("full"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("ns"), sexp(al_sym("tc-load"), al_sym("nursery-size")))
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_base")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
            sexp(al_sym("=="), al_sym("ns"), al_sym("rb")),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("=="), sexp(al_sym("hl-get")), al_sym("ne")),
            sexp(al_sym("u<"), al_sym("ne"), al_sym("full"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("full")),
            sexp(al_sym("hl-set"), al_sym("full"))
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("hl-get")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_nursery_grow_pf",
      sexp(sexp(al_sym("lo"), al_sym("i64")), sexp(al_sym("hi"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tcb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("hi"), sexp(al_sym("+"), al_sym("lo"), int64_t{4194304})),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{176})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_opt_sbworker")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcb"), int64_t{123000})),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("call"),
            "rt_w1s_env_flag1",
            sexp(al_sym("data"), "rt_d_w1s_env_noprefault"),
            int64_t{18}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("lo"), int64_t{67108864}), al_sym("hi")),
              sexp(al_sym("+"), al_sym("lo"), int64_t{67108864}),
              al_sym("hi")
            )
          ),
          sexp(
            al_sym("_pid"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_helper_spawn", int64_t{1}, al_sym("lo"), al_sym("end"))
          )
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Opt-in hard old-gen heap cap helpers (compile-time `--gc-max-heap` baked constant + `ALIEN_MAX_HEAP=<bytes>` env).
// local
[[nodiscard]] AlVal xa_air_rt_w1s_max_heap_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_baked_max_heap",
      sexp(sexp(al_sym("probe"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("probe"), int64_t{1}),
              int64_t{744023336510881794LL},
              int64_t{744023336510881793LL}
            )
          ),
          sexp(
            al_sym("raw"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("m"), int64_t{4294967295LL})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("raw"), int64_t{1048576}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("ret"), sexp(al_sym("shl"), al_sym("raw"), int64_t{12}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_env_max_heap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("envp"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
              int64_t{0}
            )
          ),
          sexp(al_sym("idx"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("envp"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ent"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("envp")),
                  al_sym("idx"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ent"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ep"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ent")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{0})
                    ),
                    int64_t{65}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{1})
                    ),
                    int64_t{76}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{2})
                    ),
                    int64_t{73}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{3})
                    ),
                    int64_t{69}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{4})
                    ),
                    int64_t{78}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{5})
                    ),
                    int64_t{95}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{6})
                    ),
                    int64_t{77}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{7})
                    ),
                    int64_t{65}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{8})
                    ),
                    int64_t{88}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{9})
                    ),
                    int64_t{95}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{10})
                    ),
                    int64_t{72}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{11})
                    ),
                    int64_t{69}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{12})
                    ),
                    int64_t{65}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{13})
                    ),
                    int64_t{80}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), int64_t{14})
                    ),
                    int64_t{61}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("k"), al_sym("i64"), int64_t{15}),
                    sexp(al_sym("v"), al_sym("i64"), int64_t{0}),
                    sexp(al_sym("ndig"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ch"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("ep"), al_sym("k"))
                          )
                        )
                      ),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ch"), int64_t{0}), sexp(al_sym("break"))),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), al_sym("ch"), int64_t{48}),
                          sexp(al_sym(">"), al_sym("ch"), int64_t{57})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("ndig"), int64_t{0}),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("ndig"), sexp(al_sym("+"), al_sym("ndig"), int64_t{1})),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u<"), al_sym("v"), int64_t{4294967296LL}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("nv"),
                              al_sym("i64"),
                              sexp(
                                al_sym("+"),
                                sexp(
                                  al_sym("+"),
                                  sexp(al_sym("shl"), al_sym("v"), int64_t{3}),
                                  sexp(al_sym("shl"), al_sym("v"), int64_t{1})
                                ),
                                sexp(al_sym("-"), al_sym("ch"), int64_t{48})
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("v"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u>"), al_sym("nv"), int64_t{4294967296LL}),
                              int64_t{4294967296LL},
                              al_sym("nv")
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("ndig"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("v"), int64_t{0}),
                      sexp(al_sym("ret"), int64_t{0}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("v0"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u<"), al_sym("v"), int64_t{65536}),
                              int64_t{65536},
                              al_sym("v")
                            )
                          ),
                          sexp(
                            al_sym("v1"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("v0"), int64_t{16383}), int64_t{-16384}),
                              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("v0"), int64_t{4095}), int64_t{-4096})
                            )
                          )
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("u>"), al_sym("v1"), int64_t{4294967296LL}),
                            int64_t{4294967296LL},
                            al_sym("v1")
                          )
                        )
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
          )
        ),
        sexp(al_sym("ret"), int64_t{-1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_max_heap_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cached"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70128})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("cached"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cached"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("cached"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ev"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_env_max_heap")),
              sexp(
                al_sym("cap"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("ev"), int64_t{0}),
                  al_sym("ev"),
                  sexp(al_sym("call"), "rt_w1s_baked_max_heap", al_sym("tc"))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70128})),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("cap"), int64_t{0}),
                al_sym("cap"),
                int64_t{-1}
              )
            ),
            sexp(al_sym("ret"), al_sym("cap"))
          )
        )
      )
    )
  );
}

