// [Alien pure view (cpp) | 42 fns, 0 structs | 0 effectful]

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
template <typename F1, typename F2> inline auto al_if(bool c, F1&& a, F2&& b) {
  using R1 = std::decay_t<std::invoke_result_t<F1>>;
  using R2 = std::decay_t<std::invoke_result_t<F2>>;
  if constexpr (std::is_same_v<R1, R2>) {
    return c ? a() : b();
  } else if constexpr ((std::is_same_v<R1, std::string> && !std::is_same_v<R2, std::nullptr_t> && std::is_convertible_v<R2, std::string_view>) ||
                       (std::is_same_v<R2, std::string> && !std::is_same_v<R1, std::nullptr_t> && std::is_convertible_v<R1, std::string_view>)) {
    return c ? std::string(a()) : std::string(b());
  } else if constexpr (std::is_integral_v<R1> && !std::is_same_v<R1, bool> &&
                       std::is_integral_v<R2> && !std::is_same_v<R2, bool>) {
    return c ? static_cast<int64_t>(a()) : static_cast<int64_t>(b());
  } else {
    return c ? AlVal(a()) : AlVal(b());
  }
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

/// Build a branchless <= 32B inline byte-copy form into `dst` from `src` of length `len`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_copy_le32(auto dst, auto src, auto len, auto use_let) {
  const auto b8 = al_if(al_truthy(use_let), [&]() { return sexp(sexp(al_sym("o8"), al_sym("i64"), sexp(al_sym("-"), al_sym("__l__"), int64_t{8}))); }, [&]() { return nullptr; });
  const auto b16 = [&]() -> AlVal {
    if (al_truthy(use_let)) {
      return sexp(
        sexp(al_sym("o8"), al_sym("i64"), sexp(al_sym("-"), al_sym("__l__"), int64_t{8})),
        sexp(al_sym("o16"), al_sym("i64"), sexp(al_sym("-"), al_sym("__l__"), int64_t{16}))
      );
    } else {
      return nullptr;
    }
  }();
  const auto b4 = al_if(al_truthy(use_let), [&]() { return sexp(sexp(al_sym("o4"), al_sym("i64"), sexp(al_sym("-"), al_sym("__l__"), int64_t{4}))); }, [&]() { return nullptr; });
  const auto o8 = al_if(al_truthy(use_let), [&]() { return al_sym("o8"); }, [&]() { return sexp(al_sym("-"), al_sym("__l__"), int64_t{8}); });
  const auto o16 = al_if(al_truthy(use_let), [&]() { return al_sym("o16"); }, [&]() { return sexp(al_sym("-"), al_sym("__l__"), int64_t{16}); });
  const auto o4 = al_if(al_truthy(use_let), [&]() { return al_sym("o4"); }, [&]() { return sexp(al_sym("-"), al_sym("__l__"), int64_t{4}); });
  return xa_air_rt_pal_ffi_sub(
    al_list(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("__l__"), int64_t{8}),
      al_list(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("__l__"), int64_t{16}),
        al_append(al_if(al_truthy(use_let), [&]() { return al_list(al_sym("let"), b8); }, [&]() { return sexp(al_sym("progn")); }), al_list(
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("__d__"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), al_sym("__s__"), int64_t{0})
          ),
          al_list(
            al_sym("store"),
            al_sym("i64"),
            al_sym("__d__"),
            o8,
            al_list(al_sym("load"), al_sym("i64"), al_sym("__s__"), o8)
          )
        )),
        al_append(al_if(al_truthy(use_let), [&]() { return al_list(al_sym("let"), b16); }, [&]() { return sexp(al_sym("progn")); }), al_list(
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("__d__"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), al_sym("__s__"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("__d__"),
            int64_t{8},
            sexp(al_sym("load"), al_sym("i64"), al_sym("__s__"), int64_t{8})
          ),
          al_list(
            al_sym("store"),
            al_sym("i64"),
            al_sym("__d__"),
            o16,
            al_list(al_sym("load"), al_sym("i64"), al_sym("__s__"), o16)
          ),
          al_list(
            al_sym("store"),
            al_sym("i64"),
            al_sym("__d__"),
            o8,
            al_list(al_sym("load"), al_sym("i64"), al_sym("__s__"), o8)
          )
        ))
      ),
      al_list(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("__l__"), int64_t{4}),
        al_append(al_if(al_truthy(use_let), [&]() { return al_list(al_sym("let"), b4); }, [&]() { return sexp(al_sym("progn")); }), al_list(
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("__d__"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i32"), al_sym("__s__"), int64_t{0})
          ),
          al_list(
            al_sym("store"),
            al_sym("i32"),
            al_sym("__d__"),
            o4,
            al_list(al_sym("load"), al_sym("i32"), al_sym("__s__"), o4)
          )
        )),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("__d__"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i8"), al_sym("__s__"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("__l__"), int64_t{1}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("__d__"),
              int64_t{1},
              sexp(al_sym("load"), al_sym("i8"), al_sym("__s__"), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("__l__"), int64_t{2}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("__d__"),
              int64_t{2},
              sexp(al_sym("load"), al_sym("i8"), al_sym("__s__"), int64_t{2})
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__d__"), dst),
      al_cons(al_sym("__s__"), src),
      al_cons(al_sym("__l__"), len)
    )
  );
}

/// Build the shared 16B/8B/4B/2B inline substring copy form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_sub_copy16() {
  return sexp(
    al_sym("if"),
    sexp(al_sym("u<="), al_sym("sub_len"), int64_t{16}),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>="), al_sym("sub_len"), int64_t{8}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("cur")),
          int64_t{16},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("sub_len"))),
          int64_t{8},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("sub_len"))),
            int64_t{6}
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("sub_len"), int64_t{4}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("sub_len"))),
            int64_t{12},
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("sub_len"))),
              int64_t{10}
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{14})
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("sub_len"))),
            int64_t{14},
            sexp(
              al_sym("load"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("sub_len"))),
              int64_t{12}
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
          )
        )
      )
    )
  );
}

/// Build the shared 32B unrolled SIMD bulk copy loop for `dp`, `sp`, and byte length `n`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_simd32_loop(auto dp, auto sp, auto n) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("-"), al_sym("__n__"), int64_t{32}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("off"), al_sym("lim")),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("__d__"),
          al_sym("off"),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("__s__"),
            al_sym("off")
          )
        ),
        sexp(
          al_sym("vstore"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("__d__"),
          sexp(al_sym("+"), al_sym("off"), int64_t{16}),
          sexp(
            al_sym("vload"),
            sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
            al_sym("__s__"),
            sexp(al_sym("+"), al_sym("off"), int64_t{16})
          )
        ),
        sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), int64_t{32}))
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("__d__"),
        al_sym("lim"),
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("__s__"),
          al_sym("lim")
        )
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        al_sym("__d__"),
        sexp(al_sym("-"), al_sym("__n__"), int64_t{16}),
        sexp(
          al_sym("vload"),
          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
          al_sym("__s__"),
          sexp(al_sym("-"), al_sym("__n__"), int64_t{16})
        )
      )
    ),
    al_list(
      al_cons(al_sym("__d__"), dp),
      al_cons(al_sym("__s__"), sp),
      al_cons(al_sym("__n__"), n)
    )
  );
}

/// Build a stack-floor entry routine (`rt_w1d_eq_rec_top` or `rt_w1d_equal_slow`) tailcalling `rt_w1d_eq_rec`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_slim_top(auto nm, auto params, auto rem_expr) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("routine"),
      al_sym("__nm__"),
      al_sym("__p__"),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("s0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("stack-limit"))),
          sexp(al_sym("slim"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("s0"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("act"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122888})
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("act"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("slim"), al_sym("s0")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{40}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("slim"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                    sexp(al_sym("+"), al_sym("sb"), int64_t{20480}),
                    al_sym("s0")
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_eq_rec",
          al_sym("a"),
          al_sym("b"),
          al_sym("__rem__"),
          al_sym("slim")
        )
      )
    ),
    al_list(
      al_cons(al_sym("__nm__"), nm),
      al_cons(al_sym("__p__"), params),
      al_cons(al_sym("__rem__"), rem_expr)
    )
  );
}

/// Build a depth-limit probe/trap branch for `rt_w1d_eq_rec`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_depth(auto rem_sym) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("__r__"), int64_t{1}), int64_t{0}),
      sexp(al_sym("ret"), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_depth"),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    al_list(al_cons(al_sym("__r__"), rem_sym))
  );
}

/// Build the shared child-value equality check used by `rt_w1d_eq_rec` on pairs and boxed vectors.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_elem(auto ea, auto eb, auto eaw, auto ebw, auto et) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("__aw__"), al_sym("__bw__")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("__t__"), int64_t{1}),
          sexp(al_sym("=="), al_sym("__t__"), int64_t{5})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("call"), "rt_w1d_eq_self_fast", al_sym("__aw__")),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_rec",
                  al_sym("__a__"),
                  al_sym("__b__"),
                  al_sym("nrem"),
                  al_sym("slim")
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("r"), int64_t{1}),
            sexp(al_sym("ret"), al_sym("r"))
          )
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("__t__"), sexp(al_sym("and"), al_sym("__bw__"), int64_t{7})),
            sexp(al_sym("=="), al_sym("__t__"), int64_t{0}),
            sexp(al_sym("=="), al_sym("__t__"), int64_t{3}),
            sexp(al_sym("=="), al_sym("__t__"), int64_t{4}),
            sexp(al_sym("=="), al_sym("__t__"), int64_t{7})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("__t__"), int64_t{2}),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("la"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("__aw__")),
                  int64_t{6}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                al_sym("la"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("__bw__")),
                  int64_t{6}
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_bytes_raw",
                  sexp(al_sym("+"), al_sym("__aw__"), int64_t{14}),
                  al_sym("la"),
                  sexp(al_sym("+"), al_sym("__bw__"), int64_t{14}),
                  al_sym("la")
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_rec",
                  al_sym("__a__"),
                  al_sym("__b__"),
                  al_sym("nrem"),
                  al_sym("slim")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("r"), int64_t{1}),
              sexp(al_sym("ret"), al_sym("r"))
            )
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__a__"), ea),
      al_cons(al_sym("__b__"), eb),
      al_cons(al_sym("__aw__"), eaw),
      al_cons(al_sym("__bw__"), ebw),
      al_cons(al_sym("__t__"), et)
    )
  );
}

/// Build a worklist push-with-grow block for `rt_w1d_has_nan`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_nan_push(auto val_sym) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("s_len"), al_sym("s_cap")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("other_b"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("v_cap"), int64_t{64}),
                int64_t{0},
                sexp(al_sym("shl"), al_sym("v_cap"), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("ns"), al_sym("i64")), sexp(al_sym("err"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_w1d_has_nan_s_grow",
              al_sym("tc"),
              al_sym("s_ptr"),
              al_sym("s_cap"),
              al_sym("s_len"),
              al_sym("other_b")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("err"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("res"), al_sym("err")),
                sexp(al_sym("break"))
              )
            ),
            sexp(al_sym("set!"), al_sym("s_ptr"), al_sym("ns")),
            sexp(
              al_sym("set!"),
              al_sym("s_cap"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("s_cap"), int64_t{64}),
                int64_t{512},
                sexp(al_sym("shl"), al_sym("s_cap"), int64_t{1})
              )
            )
          )
        )
      ),
      sexp(
        al_sym("storex"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("s_ptr")),
        al_sym("s_len"),
        int64_t{8},
        int64_t{0},
        al_sym("__v__")
      ),
      sexp(al_sym("set!"), al_sym("s_len"), sexp(al_sym("+"), al_sym("s_len"), int64_t{1}))
    ),
    al_list(al_cons(al_sym("__v__"), val_sym))
  );
}

/// Build a `(rt_b_*, rt_fbip_*)` pair of public beam builtin routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_beam_pair(auto names, auto params, auto arg_names, auto chk_forms, auto run_args) {
  const auto b_nm = al_nth(int64_t{1}, names);
  const auto fb_nm = al_nth(int64_t{2}, names);
  const auto b_body = xa_air_rt_w1d_concat(
    al_list(
      chk_forms,
      al_list(
        al_list(
          al_sym("let"),
          sexp(sexp(al_sym("c"), al_sym("val"), sexp(al_sym("call"), "rt_w1d_f64v_copy", al_sym("s")))),
          al_cons(al_sym("call-void"), al_cons(al_head(run_args), al_cons(sexp(al_sym("val->i64"), al_sym("c")), al_tail(run_args)))),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    )
  );
  const auto fb_body = xa_air_rt_w1d_concat(
    al_list(
      al_list(
        al_list(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
          al_cons(al_sym("tailcall"), al_cons(b_nm, arg_names))
        )
      ),
      chk_forms,
      al_list(
        al_cons(al_sym("call-void"), al_cons(al_head(run_args), al_cons(sexp(al_sym("val->i64"), al_sym("s")), al_tail(run_args)))),
        sexp(al_sym("ret"), al_sym("s"))
      )
    )
  );
  return al_list(
    al_cons(al_sym("routine"), al_cons(b_nm, al_cons(params, al_cons(al_sym("->"), al_cons(sexp(al_sym("val")), b_body))))),
    al_cons(al_sym("routine"), al_cons(fb_nm, al_cons(params, al_cons(al_sym("->"), al_cons(sexp(al_sym("val")), fb_body)))))
  );
}

/// Part 1 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_eq_bytes` .. `rt_w1d_eq_self_kind` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_01() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_bytes",
        sexp(
          sexp(al_sym("b1"), al_sym("i64")),
          sexp(al_sym("b2"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("b1"), al_sym("b2")),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("n"), int64_t{64}),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
          ),
          sexp(al_sym("tailcall"), "rt_w1d_eq_bytes_sb", al_sym("b1"), al_sym("b2"), al_sym("n"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_eq_bytes_raw",
          al_sym("b1"),
          al_sym("n"),
          al_sym("b2"),
          al_sym("n")
        )
      ),
      al_sym("__eq_top__"),
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_cross_struct",
        sexp(
          sexp(al_sym("rs"), al_sym("val")),
          sexp(al_sym("bv"), al_sym("val")),
          sexp(al_sym("is_i64"), al_sym("i64")),
          sexp(al_sym("nrem"), al_sym("i64")),
          sexp(al_sym("slim"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("rp_i"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rs")), int64_t{5})
            ),
            sexp(
              al_sym("bp_i"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bv")), int64_t{5})
            ),
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("rp_i")),
                int64_t{0}
              )
            ),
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
              al_sym("bn"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("bp_i")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("n"), al_sym("bn")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("n"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("nrem"), int64_t{0}),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
                sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nrem"), int64_t{1}), int64_t{0}),
              sexp(al_sym("ret"), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_depth"),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), al_sym("n"), int64_t{1})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("s0"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("rp_i")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("v0"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("bp_i")),
                  int64_t{0},
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1d_eq_rec",
                  al_sym("s0"),
                  al_sym("v0"),
                  al_sym("nrem"),
                  al_sym("slim")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("r"), int64_t{1}),
              sexp(al_sym("ret"), al_sym("r"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{1})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("rp_c"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rs")), int64_t{5})
                  ),
                  sexp(
                    al_sym("bp_c"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bv")), int64_t{5})
                  ),
                  sexp(
                    al_sym("vel"),
                    al_sym("val"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("bp_c")),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_i64"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rw"),
                        al_sym("i64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("rp_c")),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{8}
                        )
                      ),
                      sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vel")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("rw"), sexp(al_sym("sar"), al_sym("vw"), int64_t{3})),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{6}),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("qp"),
                              al_sym("ptr"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{6}))
                            ),
                            sexp(
                              al_sym("sn"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("qp"), int64_t{8})
                            ),
                            sexp(
                              al_sym("nl"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("qp"), int64_t{16})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("u>"), al_sym("nl"), int64_t{2}),
                            sexp(al_sym("ret"), int64_t{0})
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("mg"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load"), al_sym("i32"), al_sym("qp"), int64_t{24})
                                  ),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">"), al_sym("nl"), int64_t{1}),
                              sexp(
                                al_sym("set!"),
                                al_sym("mg"),
                                sexp(
                                  al_sym("or"),
                                  al_sym("mg"),
                                  sexp(
                                    al_sym("shl"),
                                    sexp(
                                      al_sym("zext"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i32"), al_sym("qp"), int64_t{28})
                                    ),
                                    int64_t{32}
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">="), al_sym("sn"), int64_t{0}),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("<"), al_sym("mg"), int64_t{0}),
                                  sexp(al_sym("!="), al_sym("rw"), al_sym("mg"))
                                ),
                                sexp(al_sym("ret"), int64_t{0})
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("u>"), al_sym("mg"), int64_t{-9223372036854775807LL-1}),
                                  sexp(al_sym("!="), al_sym("rw"), sexp(al_sym("-"), int64_t{0}, al_sym("mg")))
                                ),
                                sexp(al_sym("ret"), int64_t{0})
                              )
                            )
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rf"),
                        al_sym("f64"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("f64"),
                          sexp(al_sym("i64->ptr"), al_sym("rp_c")),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{8}
                        )
                      ),
                      sexp(al_sym("vw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vel")))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("vw"), int64_t{7}), int64_t{5}),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("vp"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("vw"), int64_t{5}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0}),
                            int64_t{248}
                          ),
                          int64_t{216}
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("not"),
                          sexp(
                            al_sym("f=="),
                            al_sym("rf"),
                            sexp(al_sym("load"), al_sym("f64"), al_sym("vp"), int64_t{8})
                          )
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_ieee_obj",
        sexp(sexp(al_sym("w"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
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
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{120})
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_self_kind",
        sexp(sexp(al_sym("w"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
            sexp(al_sym("ret"), int64_t{2})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tg"), int64_t{5}),
            sexp(al_sym("ret"), int64_t{0})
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
                sexp(al_sym("=="), al_sym("sub"), int64_t{168})
              ),
              sexp(al_sym("ret"), int64_t{2})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_eq_ieee_obj", al_sym("w"))
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__eq_top__"), xa_air_rt_w1d_slim_top(
        "rt_w1d_eq_rec_top",
        sexp(
          sexp(al_sym("a"), al_sym("val")),
          sexp(al_sym("b"), al_sym("val")),
          sexp(al_sym("rem"), al_sym("i64"))
        ),
        al_sym("rem")
      ))
    )
  );
}

/// Part 2 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_key_eq_rem` .. `rt_w1d_has_nan_mmap` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_02() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          al_sym("__params__"),
          al_sym("->"),
          sexp(al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
              sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
              sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ta"), int64_t{1}),
                    sexp(al_sym("!="), al_sym("ta"), int64_t{5})
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("ta"), int64_t{5}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sub"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                          int64_t{248}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("sub"), int64_t{216}),
                        sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
                        sexp(al_sym("!="), al_sym("sub"), int64_t{168}),
                        sexp(al_sym("!="), al_sym("sub"), int64_t{56}),
                        sexp(al_sym("!="), al_sym("sub"), int64_t{88}),
                        sexp(al_sym("!="), al_sym("sub"), int64_t{120})
                      ),
                      sexp(al_sym("ret"), int64_t{1})
                    )
                  )
                ),
                al_sym("__fb__")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ta"), sexp(al_sym("and"), al_sym("wb"), int64_t{7})),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ta"), int64_t{2}),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("la"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{6})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      al_sym("la"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{6})
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<="), al_sym("la"), int64_t{16}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("la"), int64_t{8}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14}),
                                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{14})
                              ),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
                                  int64_t{6}
                                ),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("la"))),
                                  int64_t{6}
                                )
                              )
                            ),
                            int64_t{1},
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), al_sym("la"), int64_t{4}),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("=="),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14})
                                ),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{14})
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
                                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
                                    int64_t{10}
                                  )
                                ),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("i32"),
                                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("la"))),
                                    int64_t{10}
                                  )
                                )
                              )
                            ),
                            int64_t{1},
                            int64_t{0}
                          )
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_eq_bytes_raw",
                    sexp(al_sym("+"), al_sym("wa"), int64_t{14}),
                    al_sym("la"),
                    sexp(al_sym("+"), al_sym("wb"), int64_t{14}),
                    al_sym("la")
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ta"), int64_t{1}),
                sexp(al_sym("!="), al_sym("ta"), int64_t{5}),
                sexp(al_sym("!="), al_sym("ta"), int64_t{6}),
                sexp(al_sym("!="), al_sym("ta"), int64_t{2})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            al_sym("__fb__")
          )
        ),
        sexp(al_sym("__nm__"), al_sym("__params__"), al_sym("__fb__")),
        sexp(
          sexp(
            "rt_w1d_key_eq_rem",
            sexp(
              sexp(al_sym("a"), al_sym("val")),
              sexp(al_sym("b"), al_sym("val")),
              sexp(al_sym("rem"), al_sym("i64")),
              sexp(al_sym("slim_in"), al_sym("i64"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("slim_in"), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1d_eq_rec_top", al_sym("a"), al_sym("b"), al_sym("rem")),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_eq_rec",
                al_sym("a"),
                al_sym("b"),
                al_sym("rem"),
                al_sym("slim_in")
              )
            )
          ),
          sexp(
            "rt_w1d_key_eq",
            sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
            sexp(al_sym("tailcall"), "rt_equal_bool", al_sym("a"), al_sym("b"))
          )
        ),
        nullptr
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_nan_cand",
          sexp(sexp(al_sym("w"), al_sym("i64"))),
          al_sym("->"),
          sexp(al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tg"), int64_t{5}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("op"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
                ),
                sexp(
                  al_sym("sub"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0}),
                    int64_t{248}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("fv"),
                      al_sym("f64"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("op"), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv")),
                      int64_t{0},
                      int64_t{2}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{232})
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_sb_try_charge",
          sexp(sexp(al_sym("tc"), al_sym("i64")), sexp(al_sym("cost"), al_sym("i64"))),
          al_sym("->"),
          sexp(al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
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
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("cur"), al_sym("cost")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                    int64_t{0},
                    int64_t{-1}
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
                int64_t{0},
                sexp(al_sym("-"), al_sym("cur"), al_sym("cost"))
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_has_nan_mmap",
          sexp(
            sexp(al_sym("tc"), al_sym("i64")),
            sexp(al_sym("nbytes"), al_sym("i64")),
            sexp(al_sym("other_bytes"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("i64"), al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sb"),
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
              sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("total"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("nbytes"), al_sym("other_bytes"))
                  ),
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
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("total"), int64_t{67108864}),
                    sexp(al_sym("u>"), al_sym("used"), al_sym("mlft")),
                    sexp(al_sym("u>"), al_sym("total"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used")))
                  ),
                  sexp(al_sym("ret"), int64_t{0}, int64_t{3})
                )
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
                sexp(
                  al_sym("ret"),
                  int64_t{0},
                  sexp(al_sym("if"), sexp(al_sym("=="), al_sym("sb"), int64_t{2}), int64_t{3}, int64_t{4})
                )
              ),
              sexp(al_sym("ret"), al_sym("m"), int64_t{0})
            )
          )
        )
      )
    )
  );
}

/// Build a boxed-object NaN-check branch for `rt_w1d_eq_self_fast`.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_self_chk(auto p_sym, auto sub_sym) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("__sub__"), int64_t{216}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fv"),
            al_sym("f64"),
            sexp(al_sym("load"), al_sym("f64"), al_sym("__p__"), int64_t{8})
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
          sexp(al_sym("=="), al_sym("__sub__"), int64_t{56}),
          sexp(al_sym("=="), al_sym("__sub__"), int64_t{88}),
          sexp(al_sym("=="), al_sym("__sub__"), int64_t{104}),
          sexp(al_sym("=="), al_sym("__sub__"), int64_t{120}),
          sexp(al_sym("=="), al_sym("__sub__"), int64_t{168}),
          sexp(al_sym("=="), al_sym("__sub__"), int64_t{232})
        ),
        sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
      )
    ),
    al_list(al_cons(al_sym("__p__"), p_sym), al_cons(al_sym("__sub__"), sub_sym))
  );
}

/// Part 3 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_has_nan_v_grow` .. `rt_w1d_eq_self_fast` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_03() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          al_sym("__params__"),
          al_sym("->"),
          sexp(al_sym("i64"), al_sym("i64")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("__cap__"), int64_t{67108864}),
            sexp(
              al_sym("ret"),
              int64_t{0},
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
                int64_t{3},
                int64_t{4}
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ncap"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("__cap__"), int64_t{64}),
                  int64_t{512},
                  sexp(al_sym("shl"), al_sym("__cap__"), int64_t{1})
                )
              ),
              sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("ncap"), int64_t{3})),
              sexp(
                al_sym("old_b"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("__cap__"), int64_t{64}),
                  int64_t{0},
                  sexp(al_sym("shl"), al_sym("__cap__"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("__np__"), al_sym("i64")), sexp(al_sym("err"), al_sym("i64"))),
              sexp(
                al_sym("call"),
                "rt_w1d_has_nan_mmap",
                al_sym("tc"),
                al_sym("nbytes"),
                sexp(al_sym("+"), al_sym("other_bytes"), al_sym("old_b"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("err"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{0}, al_sym("err"))
              ),
              al_sym("__copy__"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("__cap__"), int64_t{64}),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  al_sym("__ptr__"),
                  sexp(al_sym("shl"), al_sym("__cap__"), int64_t{3})
                )
              ),
              sexp(al_sym("ret"), al_sym("__np__"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("__nm__"),
          al_sym("__params__"),
          al_sym("__ptr__"),
          al_sym("__cap__"),
          al_sym("__np__"),
          al_sym("__copy__")
        ),
        sexp(
          sexp(
            "rt_w1d_has_nan_v_grow",
            sexp(
              sexp(al_sym("tc"), al_sym("i64")),
              sexp(al_sym("v_ptr"), al_sym("i64")),
              sexp(al_sym("v_cap"), al_sym("i64")),
              sexp(al_sym("other_bytes"), al_sym("i64"))
            ),
            al_sym("v_ptr"),
            al_sym("v_cap"),
            al_sym("nv"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("ncap"), int64_t{1})),
                sexp(al_sym("ri"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("ri"), al_sym("v_cap")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ek"),
                      al_sym("i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
                        al_sym("ri"),
                        int64_t{8},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ek"), int64_t{0}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("rk"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ek"), int64_t{3})),
                        sexp(
                          al_sym("rj"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("*"),
                              sexp(al_sym("xor"), al_sym("rk"), sexp(al_sym("shr"), al_sym("rk"), int64_t{30})),
                              int64_t{-7046029254386353131LL}
                            ),
                            al_sym("nmask")
                          )
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("loadx"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("nv")),
                            al_sym("rj"),
                            int64_t{8},
                            int64_t{0}
                          ),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("rj"),
                          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("rj"), int64_t{1}), al_sym("nmask"))
                        )
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("nv")),
                        al_sym("rj"),
                        int64_t{8},
                        int64_t{0},
                        al_sym("ek")
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{1}))
              )
            )
          ),
          sexp(
            "rt_w1d_has_nan_s_grow",
            sexp(
              sexp(al_sym("tc"), al_sym("i64")),
              sexp(al_sym("s_ptr"), al_sym("i64")),
              sexp(al_sym("s_cap"), al_sym("i64")),
              sexp(al_sym("s_len"), al_sym("i64")),
              sexp(al_sym("other_bytes"), al_sym("i64"))
            ),
            al_sym("s_ptr"),
            al_sym("s_cap"),
            al_sym("ns"),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("ns")),
              sexp(al_sym("i64->ptr"), al_sym("s_ptr")),
              sexp(al_sym("shl"), al_sym("s_len"), int64_t{3})
            )
          )
        ),
        nullptr
      ),
      xa_air_rt_pal_ffi_sub(
        sexp(
          sexp(
            al_sym("routine"),
            "rt_w1d_has_nan_eq",
            sexp(sexp(al_sym("w"), al_sym("i64"))),
            al_sym("->"),
            sexp(al_sym("i64")),
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_has_nan", al_sym("w")), int64_t{0}),
                int64_t{1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("routine"),
            "rt_w1d_eq_self_fast",
            sexp(sexp(al_sym("w"), al_sym("i64"))),
            al_sym("->"),
            sexp(al_sym("i64")),
            sexp(al_sym("attrs"), al_sym("noguard")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))),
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
                      al_sym("sub"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{0}),
                        int64_t{248}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("fv"),
                          al_sym("f64"),
                          sexp(al_sym("load"), al_sym("f64"), al_sym("op"), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv")),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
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
                          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("n"), int64_t{0}),
                        sexp(al_sym("ret"), int64_t{1})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("n"), int64_t{16}),
                        sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("el"),
                                al_sym("i64"),
                                sexp(al_sym("loadx"), al_sym("i64"), al_sym("op"), al_sym("k"), int64_t{8}, int64_t{16})
                              ),
                              sexp(al_sym("et"), al_sym("i64"), sexp(al_sym("and"), al_sym("el"), int64_t{7}))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("et"), int64_t{1}),
                              sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("et"), int64_t{5}),
                              sexp(
                                al_sym("let*"),
                                sexp(
                                  sexp(
                                    al_sym("ep"),
                                    al_sym("ptr"),
                                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("el"), int64_t{5}))
                                  ),
                                  sexp(
                                    al_sym("esub"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("and"),
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0}),
                                      int64_t{248}
                                    )
                                  )
                                ),
                                al_sym("__echk__")
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        ),
                        sexp(al_sym("ret"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8}),
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), int64_t{1}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("r"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_w1d_hnode_no_nan",
                              sexp(al_sym("load"), al_sym("val"), al_sym("op"), int64_t{16})
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("r"), int64_t{2}),
                          sexp(al_sym("ret"), al_sym("r"))
                        ),
                        sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{232})
                    ),
                    sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("cur"), al_sym("i64"), al_sym("w")),
                  sexp(al_sym("rem"), al_sym("i64"), int64_t{16})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("pp"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{8})
                      ),
                      sexp(al_sym("ht"), al_sym("i64"), sexp(al_sym("and"), al_sym("hd"), int64_t{7}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ht"), int64_t{1}),
                      sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ht"), int64_t{5}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("hp"),
                            al_sym("ptr"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("hd"), int64_t{5}))
                          ),
                          sexp(
                            al_sym("hsub"),
                            al_sym("i64"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), int64_t{0}),
                              int64_t{248}
                            )
                          )
                        ),
                        al_sym("__hchk__")
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("tl"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("pp"), int64_t{16})
                        ),
                        sexp(al_sym("tt"), al_sym("i64"), sexp(al_sym("and"), al_sym("tl"), int64_t{7}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("tt"), int64_t{1}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("cur"), al_sym("tl")),
                          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("tt"), int64_t{5}),
                            sexp(al_sym("ret"), int64_t{1})
                          ),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("tp"),
                                al_sym("ptr"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("tl"), int64_t{5}))
                              ),
                              sexp(
                                al_sym("tsub"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{0}),
                                  int64_t{248}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), al_sym("tsub"), int64_t{216}),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("fv"),
                                    al_sym("f64"),
                                    sexp(al_sym("load"), al_sym("f64"), al_sym("tp"), int64_t{8})
                                  )
                                ),
                                sexp(
                                  al_sym("ret"),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv")),
                                    int64_t{1},
                                    int64_t{0}
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("=="), al_sym("tsub"), int64_t{56}),
                                sexp(al_sym("=="), al_sym("tsub"), int64_t{88}),
                                sexp(al_sym("=="), al_sym("tsub"), int64_t{104}),
                                sexp(al_sym("=="), al_sym("tsub"), int64_t{120}),
                                sexp(al_sym("=="), al_sym("tsub"), int64_t{168}),
                                sexp(al_sym("=="), al_sym("tsub"), int64_t{232})
                              ),
                              sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
                            ),
                            sexp(al_sym("ret"), int64_t{1})
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("tailcall"), "rt_w1d_has_nan_eq", al_sym("w"))
              )
            )
          )
        ),
        al_list(
          al_cons(al_sym("__echk__"), xa_air_rt_w1d_self_chk(al_sym("ep"), al_sym("esub"))),
          al_cons(al_sym("__hchk__"), xa_air_rt_w1d_self_chk(al_sym("hp"), al_sym("hsub")))
        )
      )
    )
  );
}

/// Piece 1 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_has_nan_piece_1() {
  const auto z16 = sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("vz"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{0})
      )
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("zi"), int64_t{512}),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
        al_sym("zi"),
        al_sym("vz")
      ),
      sexp(
        al_sym("vstore"),
        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
        sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
        sexp(al_sym("+"), al_sym("zi"), int64_t{16}),
        al_sym("vz")
      ),
      sexp(al_sym("set!"), al_sym("zi"), sexp(al_sym("+"), al_sym("zi"), int64_t{32}))
    )
  );
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("v_ptr"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
        ),
        sexp(
          al_sym("s_ptr"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
        ),
        sexp(al_sym("v_cap"), al_sym("i64"), int64_t{64}),
        sexp(al_sym("v_len"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("s_cap"), al_sym("i64"), int64_t{64}),
        sexp(al_sym("s_len"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("cur"), al_sym("i64"), al_sym("root_w")),
        sexp(al_sym("res"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("zi"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("x86-64"), al_sym("__z16__")),
        sexp(al_sym("aarch64"), al_sym("__z16__")),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("zi"), int64_t{64}),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
              al_sym("zi"),
              int64_t{8},
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("zi"), sexp(al_sym("+"), al_sym("zi"), int64_t{1}))
          )
        )
      )
    ),
    al_list(al_cons(al_sym("__z16__"), z16))
  );
}

/// Piece 2 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_has_nan_piece_2() {
  return sexp(
    al_sym("while"),
    sexp(al_sym("=="), int64_t{1}, int64_t{1}),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("cur"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("s_len"), int64_t{0}),
          sexp(al_sym("break"))
        ),
        sexp(al_sym("set!"), al_sym("s_len"), sexp(al_sym("-"), al_sym("s_len"), int64_t{1})),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(
            al_sym("loadx"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("s_ptr")),
            al_sym("s_len"),
            int64_t{8},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("is_sb"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_w1d_sb_try_charge", al_sym("tc"), int64_t{1}),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("res"), int64_t{2}),
          sexp(al_sym("break"))
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("v_cap"), int64_t{1})),
        sexp(al_sym("hk"), al_sym("i64"), sexp(al_sym("shr"), al_sym("cur"), int64_t{3})),
        sexp(
          al_sym("idx"),
          al_sym("i64"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("hk"), sexp(al_sym("shr"), al_sym("hk"), int64_t{30})),
              int64_t{-7046029254386353131LL}
            ),
            al_sym("mask")
          )
        ),
        sexp(al_sym("seen"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ek"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
                al_sym("idx"),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ek"), al_sym("cur")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("seen"), int64_t{1}),
              sexp(al_sym("break"))
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ek"), int64_t{0}), sexp(al_sym("break"))),
          sexp(
            al_sym("set!"),
            al_sym("idx"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), al_sym("mask"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("seen"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
          sexp(al_sym("continue"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), sexp(al_sym("shl"), al_sym("v_len"), int64_t{1}), al_sym("v_cap")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("other_b"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("s_cap"), int64_t{64}),
                int64_t{0},
                sexp(al_sym("shl"), al_sym("s_cap"), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("nv"), al_sym("i64")), sexp(al_sym("err"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_w1d_has_nan_v_grow",
              al_sym("tc"),
              al_sym("v_ptr"),
              al_sym("v_cap"),
              al_sym("other_b")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("err"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("res"), al_sym("err")),
                sexp(al_sym("break"))
              )
            ),
            sexp(al_sym("set!"), al_sym("v_ptr"), al_sym("nv")),
            sexp(
              al_sym("set!"),
              al_sym("v_cap"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("v_cap"), int64_t{64}),
                int64_t{512},
                sexp(al_sym("shl"), al_sym("v_cap"), int64_t{1})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("v_cap"), int64_t{1}))),
              sexp(
                al_sym("set!"),
                al_sym("idx"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("*"),
                    sexp(al_sym("xor"), al_sym("hk"), sexp(al_sym("shr"), al_sym("hk"), int64_t{30})),
                    int64_t{-7046029254386353131LL}
                  ),
                  al_sym("nmask")
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
                    al_sym("idx"),
                    int64_t{8},
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("idx"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), al_sym("nmask"))
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("storex"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("v_ptr")),
        al_sym("idx"),
        int64_t{8},
        int64_t{0},
        al_sym("cur")
      ),
      sexp(al_sym("set!"), al_sym("v_len"), sexp(al_sym("+"), al_sym("v_len"), int64_t{1}))
    )
  );
}

/// Piece 3 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_has_nan_piece_3() {
  const auto fscan = sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("sub"), al_sym("__sub__")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("n"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("is_sb"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1d_sb_try_charge",
              al_sym("tc"),
              sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{3}), int64_t{1})
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("res"), int64_t{2}),
            sexp(al_sym("break"))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("fv"), al_sym("f64"), al_sym("__ld__"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                sexp(al_sym("break"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        )
      ),
      sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break"))),
      sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
      sexp(al_sym("continue"))
    )
  );
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("cur"), int64_t{7}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("op"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}))
              ),
              sexp(
                al_sym("hd"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
              ),
              sexp(
                al_sym("tl"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
              ),
              sexp(al_sym("ht"), al_sym("i64"), sexp(al_sym("and"), al_sym("hd"), int64_t{7}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("ht"), int64_t{1}),
                sexp(al_sym("=="), al_sym("ht"), int64_t{5})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("ht"), int64_t{1}),
                      int64_t{1},
                      sexp(al_sym("call"), "rt_w1d_nan_cand", al_sym("hd"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("hc"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("hc"), int64_t{1}), al_sym("__push_hd__"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tt"), al_sym("i64"), sexp(al_sym("and"), al_sym("tl"), int64_t{7}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tt"), int64_t{1}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("tl")),
                  sexp(al_sym("continue"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tt"), int64_t{5}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("tc_c"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w1d_nan_cand", al_sym("tl"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tc_c"), int64_t{2}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tc_c"), int64_t{1}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur"), al_sym("tl")),
                      sexp(al_sym("continue"))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
            sexp(al_sym("continue"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("op"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{5}))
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
                    al_sym("fv"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("op"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
                sexp(al_sym("continue"))
              )
            ),
            al_sym("__f64_scan__"),
            al_sym("__f32_scan__"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("shr"),
                      sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
                      int64_t{3}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_sb"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_sb_try_charge",
                        al_sym("tc"),
                        sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("n"), int64_t{3}), int64_t{1})
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("res"), int64_t{2}),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("s0"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                    ),
                    sexp(al_sym("sc"), al_sym("i64"), sexp(al_sym("call"), "rt_w1d_nan_cand", al_sym("s0")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sc"), int64_t{2}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(al_sym("if"), sexp(al_sym("=="), al_sym("sc"), int64_t{1}), al_sym("__push_s0__"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("fv"),
                          al_sym("f64"),
                          sexp(al_sym("loadx"), al_sym("f64"), al_sym("op"), al_sym("k"), int64_t{8}, int64_t{16})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("not"), sexp(al_sym("f-ord"), al_sym("fv"), al_sym("fv"))),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                          sexp(al_sym("break"))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break"))),
                sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cnt"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("cnt"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
                    sexp(al_sym("continue"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rh"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rh"), int64_t{7}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
                      sexp(al_sym("continue"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("rh")),
                  sexp(al_sym("continue"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{232})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("op"), int64_t{8}),
                      sexp(
                        al_sym("shr"),
                        sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{16}),
                        int64_t{3}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("is_sb"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_sb_try_charge",
                        al_sym("tc"),
                        sexp(al_sym("+"), al_sym("n"), int64_t{1})
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("res"), int64_t{2}),
                      sexp(al_sym("break"))
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("el"),
                          al_sym("i64"),
                          sexp(al_sym("loadx"), al_sym("i64"), al_sym("op"), al_sym("k"), int64_t{8}, int64_t{16})
                        ),
                        sexp(al_sym("et"), al_sym("i64"), sexp(al_sym("and"), al_sym("el"), int64_t{7}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("et"), int64_t{1}),
                          sexp(al_sym("=="), al_sym("et"), int64_t{5})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("ec"),
                              al_sym("i64"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("et"), int64_t{1}),
                                int64_t{1},
                                sexp(al_sym("call"), "rt_w1d_nan_cand", al_sym("el"))
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("ec"), int64_t{2}),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("res"), int64_t{1}),
                              sexp(al_sym("break"))
                            )
                          ),
                          sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ec"), int64_t{1}), al_sym("__push_el__"))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("!="), al_sym("res"), int64_t{0}), sexp(al_sym("break"))),
                sexp(al_sym("set!"), al_sym("cur"), int64_t{0}),
                sexp(al_sym("continue"))
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("cur"), int64_t{0})
      )
    ),
    al_list(
      al_cons(al_sym("__push_hd__"), xa_air_rt_w1d_nan_push(al_sym("hd"))),
      al_cons(al_sym("__push_s0__"), xa_air_rt_w1d_nan_push(al_sym("s0"))),
      al_cons(al_sym("__push_el__"), xa_air_rt_w1d_nan_push(al_sym("el"))),
      al_cons(al_sym("__f64_scan__"), xa_air_rt_pal_ffi_sub(
        fscan,
        sexp(
          al_cons(al_sym("__sub__"), int64_t{56}),
          sexp(
            al_sym("__ld__"),
            al_sym("loadx"),
            al_sym("f64"),
            al_sym("op"),
            al_sym("k"),
            int64_t{8},
            int64_t{16}
          )
        )
      )),
      al_cons(al_sym("__f32_scan__"), xa_air_rt_pal_ffi_sub(
        fscan,
        sexp(
          al_cons(al_sym("__sub__"), int64_t{88}),
          sexp(
            al_sym("__ld__"),
            al_sym("f32->f64"),
            sexp(al_sym("loadx"), al_sym("f32"), al_sym("op"), al_sym("k"), int64_t{4}, int64_t{16})
          )
        )
      ))
    )
  );
}

/// Rebuilds the oversized `rt_w1d_has_nan` routine form from inline quoted heads and same-shard
/// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_has_nan_form() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_w1d_has_nan",
        sexp(sexp(al_sym("root_w"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"))
      ),
      al_list(
        xa_air_rt_w1d_concat(
          al_list(
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                sexp(
                  al_sym("slim"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{504})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("is_sb"),
                  al_sym("i64"),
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
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
                  sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_sb_stack_err"),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            ),
            al_list(
              xa_air_rt_w1d_concat(
                al_list(
                  xa_air_rt_w1d_has_nan_piece_1(),
                  al_list(xa_air_rt_w1d_concat(al_list(xa_air_rt_w1d_has_nan_piece_2(), xa_air_rt_w1d_has_nan_piece_3()))),
                  sexp(
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("v_cap"), int64_t{64}),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("munmap"),
                        al_sym("v_ptr"),
                        sexp(al_sym("shl"), al_sym("v_cap"), int64_t{3})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("s_cap"), int64_t{64}),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("munmap"),
                        al_sym("s_ptr"),
                        sexp(al_sym("shl"), al_sym("s_cap"), int64_t{3})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("res"), int64_t{2}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_sandbox_fuel_err"),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("res"), int64_t{3}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("res"), int64_t{4}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_gc_oom"),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    ),
                    sexp(al_sym("ret"), al_sym("res"))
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

/// Piece 1 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_rec_piece_1() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("ta"), int64_t{1}),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("rem"), int64_t{2}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
              sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
            )
          )
        ),
        al_sym("__depth__")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ta"), int64_t{1}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("pa_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wa"), int64_t{1})),
            sexp(al_sym("pb_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{1})),
            sexp(
              al_sym("ha"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("hb"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{8}
              )
            ),
            sexp(al_sym("haw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ha"))),
            sexp(al_sym("hbw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hb"))),
            sexp(al_sym("ht"), al_sym("i64"), sexp(al_sym("and"), al_sym("haw"), int64_t{7}))
          ),
          al_sym("__helem__"),
          sexp(
            al_sym("set!"),
            al_sym("ca"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{1})
              ),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cb"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{1})
              ),
              int64_t{16}
            )
          ),
          sexp(al_sym("set!"), al_sym("wa"), sexp(al_sym("val->i64"), al_sym("ca"))),
          sexp(al_sym("set!"), al_sym("wb"), sexp(al_sym("val->i64"), al_sym("cb"))),
          sexp(al_sym("set!"), al_sym("ta"), sexp(al_sym("and"), al_sym("wa"), int64_t{7})),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ta"), int64_t{1}),
                  sexp(al_sym("!="), al_sym("ta"), int64_t{5})
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                sexp(al_sym("tailcall"), "rt_w1d_eq_self_fast", al_sym("wa"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sk"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1d_eq_self_kind", al_sym("wa"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sk"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sk"), int64_t{2}),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_has_nan", al_sym("wa")), int64_t{0}),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("ta"), sexp(al_sym("and"), al_sym("wb"), int64_t{7})),
              sexp(al_sym("=="), al_sym("ta"), int64_t{0})
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("continue"))
        )
      )
    ),
    al_list(
      al_cons(al_sym("__depth__"), xa_air_rt_w1d_eq_depth(al_sym("rem"))),
      al_cons(al_sym("__helem__"), xa_air_rt_w1d_eq_elem(
        al_sym("ha"),
        al_sym("hb"),
        al_sym("haw"),
        al_sym("hbw"),
        al_sym("ht")
      ))
    )
  );
}

/// Piece 2 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_rec_piece_2() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("pa_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wa"), int64_t{5})),
        sexp(al_sym("pb_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
        sexp(
          al_sym("hdra"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("pa_i")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("hdrb"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("pb_i")),
            int64_t{0}
          )
        ),
        sexp(al_sym("suba"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdra"), int64_t{248})),
        sexp(al_sym("subb"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdrb"), int64_t{248}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("suba"), al_sym("subb")),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suba"), int64_t{152}),
              sexp(al_sym("=="), al_sym("subb"), int64_t{104})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_cross_struct",
              al_sym("ca"),
              al_sym("cb"),
              int64_t{1},
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suba"), int64_t{104}),
              sexp(al_sym("=="), al_sym("subb"), int64_t{152})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_cross_struct",
              al_sym("cb"),
              al_sym("ca"),
              int64_t{1},
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suba"), int64_t{120}),
              sexp(al_sym("=="), al_sym("subb"), int64_t{104})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_cross_struct",
              al_sym("ca"),
              al_sym("cb"),
              int64_t{0},
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("suba"), int64_t{104}),
              sexp(al_sym("=="), al_sym("subb"), int64_t{120})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_cross_struct",
              al_sym("cb"),
              al_sym("ca"),
              int64_t{0},
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suba"), int64_t{72}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{8}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{8}
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suba"), int64_t{216}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("f=="),
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{8}
              ),
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{8}
              )
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suba"), int64_t{200}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{24}
              )
            ),
            sexp(
              al_sym("lb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bsa"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("bsb"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("oa"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bsa")), int64_t{2}),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("ob"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bsb")), int64_t{2}),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                    int64_t{16}
                  )
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_eq_bytes", al_sym("oa"), al_sym("ob"), al_sym("la"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suba"), int64_t{168}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ca_cnt"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("cb_cnt"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("ca_cnt"), al_sym("cb_cnt")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ca_cnt"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("rem"), int64_t{2}),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
                sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
              )
            ),
            al_sym("__depth__")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_hnode_eq_sb",
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{16}
              ),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{16}
              ),
              al_sym("nrem"),
              al_sym("slim")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_hnode_eq",
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("pa_i")),
              int64_t{16}
            ),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("pb_i")),
              int64_t{16}
            ),
            al_sym("nrem"),
            al_sym("slim")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suba"), int64_t{104}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("lb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("la"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("rem"), int64_t{2}),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
                sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
              )
            ),
            al_sym("__depth__")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), al_sym("la"), int64_t{1})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("la")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("ea"),
                    al_sym("val"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{5})
                      ),
                      al_sym("k"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("eb"),
                    al_sym("val"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{5})
                      ),
                      al_sym("k"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("eaw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ea"))),
                  sexp(al_sym("ebw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("eb"))),
                  sexp(al_sym("et"), al_sym("i64"), sexp(al_sym("and"), al_sym("eaw"), int64_t{7}))
                ),
                al_sym("__velem__")
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      ),
      al_sym("__eq_136__"),
      al_sym("__eq_56__"),
      al_sym("__eq_88__"),
      al_sym("__eq_184__"),
      al_sym("__eq_248__")
    ),
    [&]() -> AlVal {
      const auto bt = sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suba"), al_sym("__sub__")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("lb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_eq_bytes",
            al_sym("__a__"),
            al_sym("__b__"),
            al_sym("__n__")
          )
        )
      );
      const auto ft = sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("suba"), al_sym("__sub__")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("lb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("+"), al_sym("la"), int64_t{1})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("la")),
              sexp(
                al_sym("if"),
                sexp(al_sym("not"), sexp(al_sym("f=="), al_sym("__ea__"), al_sym("__eb__"))),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      );
      return al_list(
        al_cons(al_sym("__depth__"), xa_air_rt_w1d_eq_depth(al_sym("rem"))),
        al_cons(al_sym("__velem__"), xa_air_rt_w1d_eq_elem(
          al_sym("ea"),
          al_sym("eb"),
          al_sym("eaw"),
          al_sym("ebw"),
          al_sym("et")
        )),
        al_cons(al_sym("__eq_136__"), xa_air_rt_pal_ffi_sub(
          bt,
          sexp(
            al_cons(al_sym("__sub__"), int64_t{136}),
            sexp(al_sym("__a__"), al_sym("+"), al_sym("pa_i"), int64_t{16}),
            sexp(al_sym("__b__"), al_sym("+"), al_sym("pb_i"), int64_t{16}),
            sexp(al_sym("__n__"), al_sym("shl"), al_sym("la"), int64_t{3})
          )
        )),
        al_cons(al_sym("__eq_56__"), xa_air_rt_pal_ffi_sub(
          ft,
          sexp(
            al_cons(al_sym("__sub__"), int64_t{56}),
            sexp(
              al_sym("__ea__"),
              al_sym("loadx"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("pa_i")),
              al_sym("k"),
              int64_t{8},
              int64_t{16}
            ),
            sexp(
              al_sym("__eb__"),
              al_sym("loadx"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("pb_i")),
              al_sym("k"),
              int64_t{8},
              int64_t{16}
            )
          )
        )),
        al_cons(al_sym("__eq_88__"), xa_air_rt_pal_ffi_sub(
          ft,
          sexp(
            al_cons(al_sym("__sub__"), int64_t{88}),
            sexp(
              al_sym("__ea__"),
              al_sym("f32->f64"),
              sexp(
                al_sym("loadx"),
                al_sym("f32"),
                sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                al_sym("k"),
                int64_t{4},
                int64_t{16}
              )
            ),
            sexp(
              al_sym("__eb__"),
              al_sym("f32->f64"),
              sexp(
                al_sym("loadx"),
                al_sym("f32"),
                sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                al_sym("k"),
                int64_t{4},
                int64_t{16}
              )
            )
          )
        )),
        al_cons(al_sym("__eq_184__"), xa_air_rt_pal_ffi_sub(
          bt,
          sexp(
            al_cons(al_sym("__sub__"), int64_t{184}),
            sexp(
              al_sym("__a__"),
              al_sym("+"),
              sexp(al_sym("-"), al_sym("wa"), int64_t{5}),
              int64_t{16}
            ),
            sexp(
              al_sym("__b__"),
              al_sym("+"),
              sexp(al_sym("-"), al_sym("wb"), int64_t{5}),
              int64_t{16}
            ),
            sexp(al_sym("__n__"), al_sym("*"), al_sym("la"), int64_t{4})
          )
        )),
        al_cons(al_sym("__eq_248__"), xa_air_rt_pal_ffi_sub(
          bt,
          sexp(
            al_cons(al_sym("__sub__"), int64_t{248}),
            sexp(
              al_sym("__a__"),
              al_sym("+"),
              sexp(al_sym("-"), al_sym("wa"), int64_t{5}),
              int64_t{16}
            ),
            sexp(
              al_sym("__b__"),
              al_sym("+"),
              sexp(al_sym("-"), al_sym("wb"), int64_t{5}),
              int64_t{16}
            ),
            al_cons(al_sym("__n__"), al_sym("la"))
          )
        ))
      );
    }()
  );
}

/// Piece 3 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_rec_piece_3() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("suba"), int64_t{120}),
          sexp(al_sym("=="), al_sym("suba"), int64_t{152})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hdra"), al_sym("hdrb")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("wa"), al_sym("wb")),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("rem"), int64_t{2}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
                  sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
                )
              )
            ),
            al_sym("__depth__")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdra"), int64_t{8}), int64_t{16}),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), al_sym("n"), int64_t{1})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("s0a"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{5})
                    ),
                    int64_t{8}
                  )
                ),
                sexp(
                  al_sym("s0b"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{5})
                    ),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("val->i64"), al_sym("s0a")),
                  sexp(al_sym("val->i64"), al_sym("s0b"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("r"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_eq_rec",
                        al_sym("s0a"),
                        al_sym("s0b"),
                        al_sym("nrem"),
                        al_sym("slim")
                      )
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
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pa_c"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ca")), int64_t{5})
                    ),
                    sexp(
                      al_sym("pb_c"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cb")), int64_t{5})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("suba"), int64_t{120}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("not"),
                        sexp(
                          al_sym("f=="),
                          sexp(
                            al_sym("loadx"),
                            al_sym("f64"),
                            sexp(al_sym("i64->ptr"), al_sym("pa_c")),
                            al_sym("k"),
                            int64_t{8},
                            int64_t{16}
                          ),
                          sexp(
                            al_sym("loadx"),
                            al_sym("f64"),
                            sexp(al_sym("i64->ptr"), al_sym("pb_c")),
                            al_sym("k"),
                            int64_t{8},
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pa_c")),
                          al_sym("k"),
                          int64_t{8},
                          int64_t{16}
                        ),
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("pb_c")),
                          al_sym("k"),
                          int64_t{8},
                          int64_t{16}
                        )
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        )
      )
    ),
    al_list(al_cons(al_sym("__depth__"), xa_air_rt_w1d_eq_depth(al_sym("rem"))))
  );
}

/// Piece 4 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_rec_piece_4() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ta"), int64_t{2}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("oa"), al_sym("i64"), sexp(al_sym("-"), al_sym("wa"), int64_t{2})),
          sexp(al_sym("ob"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
          sexp(
            al_sym("la"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("oa")), int64_t{8})
          ),
          sexp(
            al_sym("lb"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ob")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("la"), al_sym("lb")),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_eq_bytes",
            sexp(al_sym("+"), al_sym("oa"), int64_t{16}),
            sexp(al_sym("+"), al_sym("ob"), int64_t{16}),
            al_sym("la")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_eq_bytes_raw",
            sexp(al_sym("+"), al_sym("oa"), int64_t{16}),
            al_sym("la"),
            sexp(al_sym("+"), al_sym("ob"), int64_t{16}),
            al_sym("lb")
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("ta"), int64_t{6}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("pa_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wa"), int64_t{6})),
          sexp(al_sym("pb_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{6})),
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pa_i")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pb_i")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("na"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pa_i")),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("nb"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pb_i")),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("sa"), al_sym("sb")),
            sexp(al_sym("!="), al_sym("na"), al_sym("nb"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("na"), int64_t{8}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_sb_charge",
              sexp(al_sym("shr"), al_sym("na"), int64_t{3})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("na")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("pa_i")),
                    al_sym("k"),
                    int64_t{4},
                    int64_t{24}
                  )
                ),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("pb_i")),
                    al_sym("k"),
                    int64_t{4},
                    int64_t{24}
                  )
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  );
}

/// Rebuilds the oversized `rt_w1d_eq_rec` routine form from inline quoted heads and same-shard
/// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_eq_rec_form() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_rec",
        sexp(
          sexp(al_sym("a"), al_sym("val")),
          sexp(al_sym("b"), al_sym("val")),
          sexp(al_sym("rem"), al_sym("i64")),
          sexp(al_sym("slim"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard"))
      ),
      al_list(
        xa_air_rt_w1d_concat(
          al_list(
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("wa0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
                sexp(al_sym("wb0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
                sexp(al_sym("ta0"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa0"), int64_t{7}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("wa0"), al_sym("wb0")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ta0"), int64_t{1}),
                      sexp(al_sym("!="), al_sym("ta0"), int64_t{5})
                    ),
                    sexp(al_sym("ret"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                    sexp(al_sym("tailcall"), "rt_w1d_eq_self_fast", al_sym("wa0"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sk"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_w1d_eq_self_kind", al_sym("wa0"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sk"), int64_t{0}),
                      sexp(al_sym("ret"), int64_t{1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("sk"), int64_t{2}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_has_nan", al_sym("wa0")), int64_t{0}),
                          int64_t{1},
                          int64_t{0}
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ta0"), sexp(al_sym("and"), al_sym("wb0"), int64_t{7})),
                  sexp(al_sym("=="), al_sym("ta0"), int64_t{0})
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            al_list(
              xa_air_rt_w1d_concat(
                al_list(
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(al_sym("ca"), al_sym("val"), al_sym("a")),
                      sexp(al_sym("cb"), al_sym("val"), al_sym("b")),
                      sexp(al_sym("wa"), al_sym("i64"), al_sym("wa0")),
                      sexp(al_sym("wb"), al_sym("i64"), al_sym("wb0")),
                      sexp(al_sym("ta"), al_sym("i64"), al_sym("ta0")),
                      sexp(al_sym("nrem"), al_sym("i64"), sexp(al_sym("-"), al_sym("rem"), int64_t{2}))
                    )
                  ),
                  al_list(
                    xa_air_rt_w1d_concat(
                      al_list(
                        xa_air_rt_w1d_eq_rec_piece_1(),
                        al_list(
                          xa_air_rt_w1d_concat(
                            al_list(
                              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("ta"), int64_t{5})),
                              al_list(xa_air_rt_w1d_concat(al_list(xa_air_rt_w1d_eq_rec_piece_2(), xa_air_rt_w1d_eq_rec_piece_3())))
                            )
                          )
                        ),
                        xa_air_rt_w1d_eq_rec_piece_4()
                      )
                    )
                  ),
                  sexp(sexp(al_sym("ret"), int64_t{0}))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 4 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_equal_slow` .. `rt_b_put` (6 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_04() {
  return al_cons(xa_air_rt_w1d_slim_top(
    "rt_w1d_equal_slow",
    sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
    int64_t{1024}
  ), sexp(
    sexp(
      al_sym("routine"),
      "rt_equal_bool",
      sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
          sexp(al_sym("ta"), al_sym("i64"), sexp(al_sym("and"), al_sym("wa"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wa"), al_sym("wb")),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ta"), int64_t{1}),
                sexp(al_sym("!="), al_sym("ta"), int64_t{5})
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_w1d_eq_self_fast", al_sym("wa"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ta"), int64_t{5}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sub"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{-5}),
                      int64_t{248}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("sub"), int64_t{216}),
                    sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
                    sexp(al_sym("!="), al_sym("sub"), int64_t{168}),
                    sexp(al_sym("!="), al_sym("sub"), int64_t{56}),
                    sexp(al_sym("!="), al_sym("sub"), int64_t{88}),
                    sexp(al_sym("!="), al_sym("sub"), int64_t{120})
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                )
              )
            ),
            sexp(al_sym("tailcall"), "rt_w1d_equal_slow", al_sym("a"), al_sym("b"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("ta"), sexp(al_sym("and"), al_sym("wb"), int64_t{7})),
            sexp(al_sym("=="), al_sym("ta"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ta"), int64_t{2}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("la"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{6})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  al_sym("la"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{6})
                ),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("la"), int64_t{16}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("la"), int64_t{8}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("xor"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14}),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{14})
                            ),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
                                int64_t{6}
                              ),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("la"))),
                                int64_t{6}
                              )
                            )
                          ),
                          int64_t{0}
                        ),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("la"), int64_t{4}),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("or"),
                            sexp(
                              al_sym("xor"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14})
                              ),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{14})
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
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
                                  int64_t{10}
                                )
                              ),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i32"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("la"))),
                                  int64_t{10}
                                )
                              )
                            )
                          ),
                          int64_t{0}
                        ),
                        int64_t{1},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("la"), int64_t{0}),
                    sexp(al_sym("ret"), int64_t{1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{14})
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{14})
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{0})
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
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), al_sym("la"))),
                          int64_t{13}
                        )
                      ),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), al_sym("la"))),
                          int64_t{13}
                        )
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("la"), int64_t{3}),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{15})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{15})
                        )
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{0})
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_eq_bytes_raw",
                sexp(al_sym("+"), al_sym("wa"), int64_t{14}),
                al_sym("la"),
                sexp(al_sym("+"), al_sym("wb"), int64_t{14}),
                al_sym("la")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ta"), int64_t{3}),
            sexp(al_sym("=="), al_sym("ta"), int64_t{4}),
            sexp(al_sym("=="), al_sym("ta"), int64_t{7})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("tailcall"), "rt_w1d_equal_slow", al_sym("a"), al_sym("b"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_len",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("w"), int64_t{7}),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{0}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_b_string_length", al_sym("v"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
          sexp(al_sym("tailcall"), "rt_b_length", al_sym("v"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("vp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))
              ),
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{0})
              ),
              sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{248})
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{8}),
                    int64_t{3}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("vp"), int64_t{24}),
                    int64_t{3}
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
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8})
                )
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_err_len_type_val", al_sym("v"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_raws_at",
      sexp(
        sexp(al_sym("col"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("is_i64"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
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
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("col")), int64_t{5})
              ),
              int64_t{0}
            )
          ),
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
            al_sym("i"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1d_idx_bounds", al_sym("idx"), al_sym("n"))
          ),
          sexp(
            al_sym("oc"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("col")), int64_t{5})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("oc")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_i64"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_i64_to_val",
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("oc")),
              al_sym("i"),
              int64_t{8},
              int64_t{8}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_f64_box",
            sexp(
              al_sym("loadx"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("oc")),
              al_sym("i"),
              int64_t{8},
              int64_t{8}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_at",
      sexp(sexp(al_sym("col"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("col"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_b_char_code_at", al_sym("col"), al_sym("idx"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
            sexp(al_sym("=="), al_sym("w"), int64_t{7})
          ),
          sexp(al_sym("tailcall"), "rt_b_nth", al_sym("idx"), al_sym("col"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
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
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(al_sym("tailcall"), "rt_b_vec_ref", al_sym("col"), al_sym("idx"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
              sexp(al_sym("tailcall"), "rt_w1d_raws_at", al_sym("col"), al_sym("idx"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
              sexp(al_sym("tailcall"), "rt_w1d_raws_at", al_sym("col"), al_sym("idx"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
              sexp(al_sym("tailcall"), "rt_b_slice_ref", al_sym("col"), al_sym("idx"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
              sexp(al_sym("tailcall"), "rt_b_i64_vec_ref", al_sym("col"), al_sym("idx"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
              sexp(al_sym("tailcall"), "rt_b_f64_vec_ref", al_sym("col"), al_sym("idx"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
              sexp(al_sym("tailcall"), "rt_b_f32_vec_ref", al_sym("col"), al_sym("idx"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
              sexp(al_sym("tailcall"), "rt_b_i32_vec_ref", al_sym("col"), al_sym("idx"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
              sexp(al_sym("tailcall"), "rt_b_u8_vec_ref", al_sym("col"), al_sym("idx"))
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_err_expects_val",
          sexp(al_sym("data"), "rt_d_ef_at"),
          al_sym("w")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_put",
      sexp(
        sexp(al_sym("col"), al_sym("val")),
        sexp(al_sym("k"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("col"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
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
              sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_map_put_unchecked",
                al_sym("col"),
                al_sym("k"),
                al_sym("v")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                sexp(al_sym("=="), al_sym("sub"), int64_t{152})
              ),
              sexp(al_sym("tailcall"), "rt_b_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
              sexp(al_sym("tailcall"), "rt_b_i64_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
              sexp(al_sym("tailcall"), "rt_b_f64_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
              sexp(al_sym("tailcall"), "rt_b_f32_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
              sexp(al_sym("tailcall"), "rt_b_i32_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
              sexp(al_sym("tailcall"), "rt_b_u8_vec_set", al_sym("col"), al_sym("k"), al_sym("v"))
            )
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_err_expects_val",
          sexp(al_sym("data"), "rt_d_ef_put"),
          al_sym("w")
        )
      )
    )
  ));
}

/// Part 5 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_b_vec_ref` .. `rt_w1d_substring_clamp` (9 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_05() {
  return xa_air_rt_w1d_concat(
    al_list(
      sexp(
        sexp(
          al_sym("routine"),
          "rt_b_vec_ref",
          sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
              sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_err_expects_val",
                sexp(al_sym("data"), "rt_d_ef_vref"),
                al_sym("wv")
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
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{-5}),
                    int64_t{248}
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
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
                    sexp(al_sym("tailcall"), "rt_prim_oob_val")
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("n"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
                      ),
                      sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("i"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
                          sexp(al_sym("tailcall"), "rt_prim_oob_val")
                        )
                      )
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("wv")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{11}
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                sexp(al_sym("tailcall"), "rt_vec_ref_raw", al_sym("v"), al_sym("idx"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
                sexp(al_sym("tailcall"), "rt_vec_ref_raw", al_sym("v"), al_sym("idx"), int64_t{1})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_err_expects_val",
                sexp(al_sym("data"), "rt_d_ef_vref"),
                al_sym("wv")
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_b_vec_len",
          sexp(sexp(al_sym("v"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hdr"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{-5})
                ),
                sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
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
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{152})
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8})
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            )
          )
        )
      ),
      xa_air_rt_sub_rows(
        sexp(
          al_sym("routine"),
          al_sym("__nm__"),
          sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("idx"), al_sym("val"))),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
              sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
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
              al_sym("__ret__")
            )
          )
        ),
        sexp(al_sym("__nm__"), al_sym("__ret__")),
        sexp(
          sexp(
            "rt_b_char_code_at",
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("ws")),
                      sexp(al_sym("+"), int64_t{14}, al_sym("i"))
                    )
                  ),
                  int64_t{3}
                )
              )
            )
          ),
          sexp(
            "rt_b_string_ref",
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("ws")),
                      sexp(al_sym("+"), int64_t{14}, al_sym("i"))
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
          )
        ),
        nullptr
      ),
      sexp(
        sexp(
          al_sym("routine"),
          "rt_w1d_str_copy_finish",
          sexp(
            sexp(al_sym("cur"), al_sym("i64")),
            sexp(al_sym("src"), al_sym("i64")),
            sexp(al_sym("n"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("n"), int64_t{64}),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1f_u8_copy_avx",
                  sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
                  al_sym("src"),
                  al_sym("n")
                )
              ),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1f_u8_copy_avx",
                  sexp(al_sym("+"), al_sym("cur"), int64_t{16}),
                  al_sym("src"),
                  al_sym("n")
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
                  sexp(al_sym("i64->ptr"), al_sym("src")),
                  al_sym("n")
                )
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
              sexp(al_sym("i64->ptr"), al_sym("src")),
              al_sym("n")
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_substring_slow",
          sexp(
            sexp(al_sym("s"), al_sym("val")),
            sexp(al_sym("si"), al_sym("i64")),
            sexp(al_sym("sub_len"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_alloc_any", al_sym("sub_len"))
              ),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              ),
              sexp(
                al_sym("os"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("sub_len"), int64_t{64}),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("x86-64"),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1f_u8_copy_avx",
                    sexp(al_sym("+"), al_sym("oo"), int64_t{16}),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("os"), int64_t{16}), al_sym("si")),
                    al_sym("sub_len")
                  )
                ),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1f_u8_copy_avx",
                    sexp(al_sym("+"), al_sym("oo"), int64_t{16}),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("os"), int64_t{16}), al_sym("si")),
                    al_sym("sub_len")
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("os"), int64_t{16}), al_sym("si"))
                    ),
                    al_sym("sub_len")
                  )
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("os"), int64_t{16}), al_sym("si"))
                ),
                al_sym("sub_len")
              )
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_substring_sb",
          sexp(
            sexp(al_sym("s"), al_sym("val")),
            sexp(al_sym("start"), al_sym("val")),
            sexp(al_sym("end"), al_sym("val"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              ),
              sexp(
                al_sym("si"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("start")), int64_t{3})
              ),
              sexp(
                al_sym("ei"),
                al_sym("i64"),
                sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("end")), int64_t{3})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("si"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), al_sym("slen"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("si"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("si"), al_sym("slen")),
              sexp(al_sym("set!"), al_sym("si"), al_sym("slen"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("ei"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("ei"), sexp(al_sym("+"), al_sym("ei"), al_sym("slen"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("ei"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("ei"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("ei"), al_sym("slen")),
              sexp(al_sym("set!"), al_sym("ei"), al_sym("slen"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("sub_len"), al_sym("i64"), sexp(al_sym("-"), al_sym("ei"), al_sym("si")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("sub_len"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
                  sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_w1d_sb_charge",
                sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("sub_len"), int64_t{6}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub_len"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("b"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("s"))),
                          sexp(al_sym("+"), int64_t{14}, al_sym("si"))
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
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("si"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("sub_len"), al_sym("slen"))
                ),
                sexp(al_sym("ret"), al_sym("s"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_substring_slow",
                al_sym("s"),
                al_sym("si"),
                al_sym("sub_len")
              )
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_str_copy_med",
          sexp(
            sexp(al_sym("cur"), al_sym("i64")),
            sexp(al_sym("src"), al_sym("i64")),
            sexp(al_sym("len"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
              ),
              sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src")))
            ),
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
              sexp(al_sym("-"), al_sym("len"), int64_t{32}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("len"), int64_t{32})
              )
            ),
            sexp(
              al_sym("vstore"),
              sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
              al_sym("dp"),
              sexp(al_sym("-"), al_sym("len"), int64_t{16}),
              sexp(
                al_sym("vload"),
                sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("len"), int64_t{16})
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
            )
          )
        ),
        sexp(
          al_sym("routine"),
          "rt_w1d_substring_clamp",
          sexp(
            sexp(al_sym("ws"), al_sym("i64")),
            sexp(al_sym("si_in"), al_sym("i64")),
            sexp(al_sym("ei_in"), al_sym("i64")),
            sexp(al_sym("slen"), al_sym("i64"))
          ),
          al_sym("->"),
          sexp(al_sym("val")),
          sexp(al_sym("attrs"), al_sym("noguard")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("si"), al_sym("i64"), al_sym("si_in")),
              sexp(al_sym("ei"), al_sym("i64"), al_sym("ei_in"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("si"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), al_sym("slen"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("si"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("si"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("si"), al_sym("slen")),
              sexp(al_sym("set!"), al_sym("si"), al_sym("slen"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("ei"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("ei"), sexp(al_sym("+"), al_sym("ei"), al_sym("slen"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("ei"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("ei"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("ei"), al_sym("slen")),
              sexp(al_sym("set!"), al_sym("ei"), al_sym("slen"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("sub_len"), al_sym("i64"), sexp(al_sym("-"), al_sym("ei"), al_sym("si")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("sub_len"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub_len"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("b"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("ws")),
                          sexp(al_sym("+"), int64_t{14}, al_sym("si"))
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
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("si"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("sub_len"), al_sym("slen"))
                ),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ws")))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_substring_alloc",
                al_sym("ws"),
                al_sym("si"),
                al_sym("sub_len")
              )
            )
          )
        )
      )
    )
  );
}

/// Part 6 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_substring_alloc` .. `rt_w1d_str_append2_copy_long` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_06() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_substring_alloc",
        sexp(
          sexp(al_sym("ws"), al_sym("i64")),
          sexp(al_sym("si"), al_sym("i64")),
          sexp(al_sym("sub_len"), al_sym("i64"))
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
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("sub_len"), int64_t{24}), int64_t{-8})
            ),
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_substring_slow",
              sexp(al_sym("i64->val"), al_sym("ws")),
              al_sym("si"),
              al_sym("sub_len")
            )
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nxt")),
            int64_t{-8},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur")),
            int64_t{8},
            al_sym("sub_len")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("+"), al_sym("ws"), al_sym("si")))),
            al_sym("__sub16__"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u<="), al_sym("sub_len"), int64_t{32}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{16},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{14}
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("sub_len"))),
                  int64_t{0},
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("sub_len"))),
                    int64_t{-2}
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("sub_len"), int64_t{64}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_str_copy_finish",
                al_sym("cur"),
                sexp(al_sym("+"), al_sym("w"), int64_t{14}),
                al_sym("sub_len")
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_str_copy_med",
                al_sym("cur"),
                sexp(al_sym("+"), al_sym("w"), int64_t{14}),
                al_sym("sub_len")
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_b_substring",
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
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
            sexp(al_sym("w1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
            sexp(al_sym("w2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("xor"), al_sym("ws"), int64_t{2}),
                  sexp(al_sym("or"), al_sym("w1"), al_sym("w2"))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val"),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_substring_sb",
              sexp(al_sym("i64->val"), al_sym("ws")),
              sexp(al_sym("i64->val"), al_sym("w1")),
              sexp(al_sym("i64->val"), al_sym("w2"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              ),
              sexp(al_sym("si"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w1"), int64_t{3})),
              sexp(al_sym("ei"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w2"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("si"), al_sym("slen")),
                sexp(al_sym("u>"), al_sym("ei"), al_sym("slen"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_substring_clamp",
                al_sym("ws"),
                al_sym("si"),
                al_sym("ei"),
                al_sym("slen")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("sub_len"), al_sym("i64"), sexp(al_sym("-"), al_sym("ei"), al_sym("si")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("sub_len"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub_len"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("b"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("ws")),
                          sexp(al_sym("+"), int64_t{14}, al_sym("si"))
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
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub_len"), al_sym("slen")),
                sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("ws")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("sub_len"), int64_t{32}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_substring_alloc",
                  al_sym("ws"),
                  al_sym("si"),
                  al_sym("sub_len")
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("sub_len"), int64_t{24}), int64_t{-8})
                  ),
                  sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_substring_slow",
                    sexp(al_sym("i64->val"), al_sym("ws")),
                    al_sym("si"),
                    al_sym("sub_len")
                  )
                ),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("nxt")),
                  int64_t{-8},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{8},
                  al_sym("sub_len")
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("+"), al_sym("ws"), al_sym("si")))),
                  al_sym("__sub16__"),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{16},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(al_sym("i64->ptr"), al_sym("w")),
                      int64_t{14}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), al_sym("sub_len"))),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("sub_len"))),
                      int64_t{-2}
                    )
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_str_append2_slow",
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
                int64_t{6}
              )
            ),
            sexp(
              al_sym("lb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                int64_t{6}
              )
            ),
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("la"), al_sym("lb")))
            ),
            sexp(
              al_sym("oo"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
            ),
            sexp(
              al_sym("oa"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("a")), int64_t{2})
            ),
            sexp(
              al_sym("ob"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("b")), int64_t{2})
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oa"), int64_t{16})),
            al_sym("la")
          ),
          sexp(
            al_sym("memcpy"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("la"))
            ),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ob"), int64_t{16})),
            al_sym("lb")
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_str_append2_sb",
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("la"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("a"))),
                int64_t{6}
              )
            ),
            sexp(
              al_sym("lb"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("b"))),
                int64_t{6}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("la"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
              sexp(al_sym("ret"), al_sym("b"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("lb"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
              sexp(al_sym("ret"), al_sym("a"))
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("+"),
              int64_t{1},
              sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("la"), al_sym("lb")), int64_t{6})
            )
          ),
          sexp(al_sym("tailcall"), "rt_w1d_str_append2_slow", al_sym("a"), al_sym("b"))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_str_append2_copy_long",
        sexp(
          sexp(al_sym("cur"), al_sym("i64")),
          sexp(al_sym("wa"), al_sym("i64")),
          sexp(al_sym("wb"), al_sym("i64")),
          sexp(al_sym("la"), al_sym("i64")),
          sexp(al_sym("lb"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), int64_t{14})),
          al_sym("la")
        ),
        sexp(
          al_sym("memcpy"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}), al_sym("la"))
          ),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), int64_t{14})),
          al_sym("lb")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
        )
      )
    ),
    al_list(al_cons(al_sym("__sub16__"), xa_air_rt_w1d_sub_copy16()))
  );
}

/// Part 7 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_str_append2_fill` .. `rt_w1d_str_append_fill` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_07() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_str_append2_fill",
        sexp(
          sexp(al_sym("cur"), al_sym("i64")),
          sexp(al_sym("wa"), al_sym("i64")),
          sexp(al_sym("wb"), al_sym("i64")),
          sexp(al_sym("la"), al_sym("i64")),
          sexp(al_sym("lb"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("da"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
            ),
            sexp(
              al_sym("sa"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wa"), int64_t{14}))
            )
          ),
          al_sym("__cpa__")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("db"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}), al_sym("la"))
              )
            ),
            sexp(
              al_sym("sb"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wb"), int64_t{14}))
            )
          ),
          al_sym("__cpb__")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_str_append2",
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
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wa"), int64_t{7}), int64_t{2}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wb"), int64_t{7}), int64_t{2})
            ),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_str_append2_sb",
              sexp(al_sym("i64->val"), al_sym("wa")),
              sexp(al_sym("i64->val"), al_sym("wb"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("la"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wa")), int64_t{6})
              ),
              sexp(
                al_sym("lb"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wb")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("la"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("wb")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("lb"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("wa")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("la"), int64_t{67108864}),
                sexp(al_sym("u>"), al_sym("lb"), int64_t{67108864})
              ),
              sexp(al_sym("tailcall"), "rt_err_str_big_val")
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tot"), al_sym("i64"), sexp(al_sym("+"), al_sym("la"), al_sym("lb")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("tot"), int64_t{67108864}),
                sexp(al_sym("tailcall"), "rt_err_str_big_val")
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tot"), int64_t{24}), int64_t{-8})
                  ),
                  sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                    sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_str_append2_slow",
                    sexp(al_sym("i64->val"), al_sym("wa")),
                    sexp(al_sym("i64->val"), al_sym("wb"))
                  )
                ),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("tot")),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("pp"),
                    sexp(al_sym("+"), int64_t{16}, al_sym("tot")),
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("lb2"), al_sym("i64"), sexp(al_sym("-"), al_sym("tot"), al_sym("la")))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u>"), al_sym("la"), int64_t{32}),
                      sexp(al_sym("u>"), al_sym("lb2"), int64_t{32})
                    ),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_str_append2_copy_long",
                      al_sym("cur"),
                      al_sym("wa"),
                      al_sym("wb"),
                      al_sym("la"),
                      al_sym("lb2")
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_str_append2_fill",
                    al_sym("cur"),
                    al_sym("wa"),
                    al_sym("wb"),
                    al_sym("la"),
                    al_sym("lb2")
                  )
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_str_append_copy_long",
        sexp(
          sexp(al_sym("cur"), al_sym("i64")),
          sexp(al_sym("argc"), al_sym("i64")),
          sexp(al_sym("argv"), al_sym("ptr"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("argc")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ws"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      al_sym("argv"),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), al_sym("dst")),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14})),
                    al_sym("slen")
                  ),
                  sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("+"), al_sym("dst"), al_sym("slen")))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_str_append_fill",
        sexp(
          sexp(al_sym("cur"), al_sym("i64")),
          sexp(al_sym("argc"), al_sym("i64")),
          sexp(al_sym("argv"), al_sym("ptr"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dst"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
            ),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("argc")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ws"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      al_sym("argv"),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{14}))
                    )
                  ),
                  al_sym("__cps__"),
                  sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("ptr+"), al_sym("dst"), al_sym("slen")))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__cpa__"), xa_air_rt_w1d_copy_le32(al_sym("da"), al_sym("sa"), al_sym("la"), nullptr)),
      al_cons(al_sym("__cpb__"), xa_air_rt_w1d_copy_le32(al_sym("db"), al_sym("sb"), al_sym("lb"), nullptr)),
      al_cons(al_sym("__cps__"), xa_air_rt_w1d_copy_le32(al_sym("dst"), al_sym("sp"), al_sym("slen"), int64_t{1}))
    )
  );
}

/// Part 8 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_b_string_append` .. `rt_w1d_join_copy_long` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_string_append",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("tailcall"),
          "rt_variadic_string_append",
          sexp(nullptr),
          al_sym("argc"),
          sexp(al_sym("ptr->i64"), al_sym("argv"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("argc"), int64_t{1}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("s"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("argv"), int64_t{0})
            ),
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
          ),
          sexp(al_sym("ret"), al_sym("s"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("big"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ws"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    al_sym("argv"),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("argc"), int64_t{1030}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_err_expects_val",
                  sexp(al_sym("data"), "rt_d_efs_sapp"),
                  al_sym("ws")
                ),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("slen"), int64_t{67108864}),
                sexp(al_sym("tailcall"), "rt_err_str_big_val")
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("slen"), int64_t{32}),
                sexp(al_sym("set!"), al_sym("big"), int64_t{1})
              ),
              sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), al_sym("slen"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("tot"), int64_t{67108864}),
                sexp(al_sym("tailcall"), "rt_err_str_big_val")
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tot"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tot"), int64_t{24}), int64_t{-8})
            ),
            sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
            sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
              sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_variadic_string_append",
              sexp(nullptr),
              al_sym("argc"),
              sexp(al_sym("ptr->i64"), al_sym("argv"))
            )
          ),
          sexp(al_sym("hp-set"), al_sym("nxt")),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("tot")),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("pp"),
              sexp(al_sym("+"), int64_t{16}, al_sym("tot")),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("big"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("tot"), int64_t{256})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_str_append_copy_long",
              al_sym("cur"),
              al_sym("argc"),
              al_sym("argv")
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_str_append_fill",
            al_sym("cur"),
            al_sym("argc"),
            al_sym("argv")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_string_join_slow",
      sexp(
        sexp(al_sym("lst"), al_sym("val")),
        sexp(al_sym("sep"), al_sym("val")),
        sexp(al_sym("tot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("out"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("tot"))),
          sexp(
            al_sym("dst"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(al_sym("c2"), al_sym("val"), al_sym("lst")),
          sexp(
            al_sym("seplen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sep"))),
              int64_t{6}
            )
          ),
          sexp(al_sym("fst"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("fst"), int64_t{0}),
              sexp(al_sym(">"), al_sym("seplen"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sep")), int64_t{14})
                ),
                al_sym("seplen")
              ),
              sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("+"), al_sym("dst"), al_sym("seplen")))
            )
          ),
          sexp(al_sym("set!"), al_sym("fst"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                )
              ),
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
              ),
              sexp(
                al_sym("tl"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
              ),
              sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el"))),
              sexp(
                al_sym("elen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("elen"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), int64_t{14})),
                  al_sym("elen")
                ),
                sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("+"), al_sym("dst"), al_sym("elen")))
              )
            ),
            sexp(al_sym("set!"), al_sym("c2"), al_sym("tl"))
          )
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_string_join_sb",
      sexp(sexp(al_sym("lst"), al_sym("val")), sexp(al_sym("sep"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("lst")),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("sum"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(al_sym("call-void"), "rt_w1d_sb_charge", int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                )
              ),
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
              ),
              sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("we"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_err_not_str"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("elen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{6})
                )
              ),
              sexp(al_sym("set!"), al_sym("sum"), sexp(al_sym("+"), al_sym("sum"), al_sym("elen"))),
              sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("cur"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_pair"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cnt"), int64_t{1}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("lst")), int64_t{1})
              ),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("seplen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sep"))),
                int64_t{6}
              )
            ),
            sexp(
              al_sym("tot"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("sum"),
                sexp(al_sym("*"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}), al_sym("seplen"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tot"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("tot"), int64_t{67108864}),
                int64_t{67108864},
                al_sym("tot")
              ),
              int64_t{6}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_string_join_slow",
            al_sym("lst"),
            al_sym("sep"),
            al_sym("tot")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_join_copy_long",
      sexp(
        sexp(al_sym("cur"), al_sym("i64")),
        sexp(al_sym("lst"), al_sym("val")),
        sexp(al_sym("sep"), al_sym("val")),
        sexp(al_sym("seplen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), int64_t{16})),
          sexp(al_sym("c2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst"))),
          sexp(al_sym("fst"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c2"), int64_t{7}), int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("fst"), int64_t{0}),
              sexp(al_sym(">"), al_sym("seplen"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sep")), int64_t{14})
                ),
                al_sym("seplen")
              ),
              sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("+"), al_sym("dst"), al_sym("seplen")))
            )
          ),
          sexp(al_sym("set!"), al_sym("fst"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("we"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{7})
                )
              ),
              sexp(
                al_sym("elen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("elen"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), int64_t{14})),
                  al_sym("elen")
                ),
                sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("+"), al_sym("dst"), al_sym("elen")))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("c2"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{15})
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
        )
      )
    )
  );
}

/// Build a frameless string-join fill routine (`rt_w1d_join_fill_sep1` or `rt_w1d_join_fill_sepN`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_join_fill_sep(auto nm, auto params, auto sep_write) {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      al_sym("routine"),
      al_sym("__nm__"),
      al_sym("__params__"),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dst"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
          ),
          sexp(
            al_sym("w0"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("lw")), int64_t{7})
            )
          ),
          sexp(
            al_sym("e0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w0")), int64_t{6})
          ),
          sexp(
            al_sym("c2"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("lw")), int64_t{15})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("e0"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w0"), int64_t{14}))
              )
            ),
            al_sym("__cp0__"),
            sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("ptr+"), al_sym("dst"), al_sym("e0")))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("c2"), int64_t{7}),
          al_sym("__sep1__"),
          al_sym("__sep2__"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("we"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{7})
                )
              ),
              sexp(
                al_sym("elen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{6})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("elen"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), int64_t{14}))
                  )
                ),
                al_sym("__cpe__"),
                sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("ptr+"), al_sym("dst"), al_sym("elen")))
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("c2"),
            sexp(
              al_sym("val->i64"),
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{15})
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
        )
      )
    ),
    al_list(
      al_cons(al_sym("__nm__"), nm),
      al_cons(al_sym("__params__"), params),
      al_cons(al_sym("__cp0__"), xa_air_rt_w1d_copy_le32(al_sym("dst"), al_sym("sp"), al_sym("e0"), int64_t{1})),
      al_cons(al_sym("__cpe__"), xa_air_rt_w1d_copy_le32(al_sym("dst"), al_sym("sp"), al_sym("elen"), int64_t{1})),
      al_cons(al_sym("__sep1__"), al_head(sep_write)),
      al_cons(al_sym("__sep2__"), al_head(al_tail(sep_write)))
    )
  );
}

/// Build a frameless string-join driver (`rt_w1d_join_nosep`, `rt_w1d_join_sep1`, or `rt_w1d_join_sepN`).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_join_driver(auto nm, auto params, auto binds, auto pre_forms, auto tot_init, auto tot_step, auto tot_cmp, auto zero_forms, auto slow_call, auto long_cond, auto long_call, auto fill_call) {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_w1d_concat(
    al_list(
      al_list(
        xa_air_rt_pal_ffi_sub(
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c"), int64_t{7}), int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("we"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("we"), int64_t{7}), int64_t{2}),
                sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("elen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{6})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("elen"), int64_t{67108864}),
                  sexp(al_sym("tailcall"), "rt_err_str_big_val")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("elen"), int64_t{32}),
                  sexp(al_sym("set!"), al_sym("big"), int64_t{1})
                ),
                sexp(al_sym("set!"), al_sym("tot"), al_sym("__tstep__")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("__tcmp__"), al_sym("tot"), int64_t{67108864}),
                  sexp(al_sym("tailcall"), "rt_err_str_big_val")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("c"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
              )
            )
          ),
          al_list(al_cons(al_sym("__tstep__"), tot_step), al_cons(al_sym("__tcmp__"), tot_cmp))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("c"), int64_t{7}),
          sexp(al_sym("tailcall"), "rt_err_pair_val")
        )
      ),
      zero_forms,
      al_list(
        xa_air_rt_pal_ffi_sub(
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tot"), int64_t{24}), int64_t{-8})
              ),
              sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u<"), al_sym("nxt"), al_sym("cur")),
                sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get")))
              ),
              al_sym("__slow__")
            ),
            sexp(al_sym("hp-set"), al_sym("nxt")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("tot")),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("pp"),
                sexp(al_sym("+"), int64_t{16}, al_sym("tot")),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
              )
            ),
            sexp(al_sym("if"), al_sym("__lcond__"), al_sym("__long__")),
            al_sym("__fill__")
          ),
          al_list(
            al_cons(al_sym("__slow__"), slow_call),
            al_cons(al_sym("__lcond__"), long_cond),
            al_cons(al_sym("__long__"), long_call),
            al_cons(al_sym("__fill__"), fill_call)
          )
        )
      )
    )
  );
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(
    sexp(al_sym("c"), al_sym("i64"), al_sym("lw")),
    al_list(al_sym("tot"), al_sym("i64"), tot_init),
    sexp(al_sym("big"), al_sym("i64"), int64_t{0})
  ), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_sym("let"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_list(_x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_list(
    sexp(
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("lw"), int64_t{7}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("lw"), int64_t{7}), int64_t{1}),
        sexp(al_sym("tailcall"), "rt_err_pair_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tl0"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("lw")), int64_t{15})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tl0"), int64_t{7}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("el0"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("lw")), int64_t{7})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("el0")), int64_t{7}),
                int64_t{2}
              ),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
            ),
            sexp(al_sym("ret"), al_sym("el0"))
          )
        )
      )
    ),
    pre_forms,
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_air_rt_w1d_concat(_x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(binds, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_sym("let"), _x_th_7);
  return al_list(
    al_sym("routine"),
    nm,
    params,
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    _x_th_8
  );
}

/// Part 9 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_join_fill_nosep` .. `rt_b_string_join` (7 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_09() {
  const auto sep1_let = sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("sep1"),
        al_sym("val"),
        sexp(
          al_sym("i64->val"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("+"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_byte_strs")),
              sexp(al_sym("*"), al_sym("sepb"), int64_t{24})
            ),
            int64_t{2}
          )
        )
      )
    ),
    al_sym("__tc__")
  );
  return al_list(
    xa_air_rt_pal_ffi_sub(
      sexp(
        al_sym("routine"),
        "rt_w1d_join_fill_nosep",
        sexp(sexp(al_sym("cur"), al_sym("i64")), sexp(al_sym("lw"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dst"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}))
            ),
            sexp(al_sym("c2"), al_sym("i64"), al_sym("lw"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("c2"), int64_t{7}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("we"),
                  al_sym("i64"),
                  sexp(
                    al_sym("val->i64"),
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{7})
                  )
                ),
                sexp(
                  al_sym("elen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("we")), int64_t{6})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("elen"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sp"),
                      al_sym("ptr"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("we"), int64_t{14}))
                    )
                  ),
                  al_sym("__cpe__"),
                  sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("ptr+"), al_sym("dst"), al_sym("elen")))
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("c2"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c2")), int64_t{15})
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{2}))
          )
        )
      ),
      al_list(al_cons(al_sym("__cpe__"), xa_air_rt_w1d_copy_le32(al_sym("dst"), al_sym("sp"), al_sym("elen"), int64_t{1})))
    ),
    xa_air_rt_w1d_join_driver(
      "rt_w1d_join_nosep",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      sexp(sexp(al_sym("lw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))),
      nullptr,
      int64_t{0},
      sexp(al_sym("+"), al_sym("tot"), al_sym("elen")),
      al_sym("u>"),
      sexp(
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tot"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_string_join_slow",
        sexp(al_sym("i64->val"), al_sym("lw")),
        sexp(al_sym("data"), "rt_d_empty"),
        al_sym("tot")
      ),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), al_sym("big"), int64_t{0}),
        sexp(al_sym("u>"), al_sym("tot"), int64_t{1024})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_join_copy_long",
        al_sym("cur"),
        sexp(al_sym("i64->val"), al_sym("lw")),
        sexp(al_sym("data"), "rt_d_empty"),
        int64_t{0}
      ),
      sexp(al_sym("tailcall"), "rt_w1d_join_fill_nosep", al_sym("cur"), al_sym("lw"))
    ),
    xa_air_rt_w1d_join_fill_sep(
      "rt_w1d_join_fill_sep1",
      sexp(
        sexp(al_sym("cur"), al_sym("i64")),
        sexp(al_sym("lw"), al_sym("i64")),
        sexp(al_sym("sepb"), al_sym("i64"))
      ),
      sexp(
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("dst"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("sepb"))
        ),
        sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("ptr+"), al_sym("dst"), int64_t{1}))
      )
    ),
    xa_air_rt_w1d_join_driver(
      "rt_w1d_join_sep1",
      sexp(sexp(al_sym("lst"), al_sym("val")), sexp(al_sym("sepb"), al_sym("i64"))),
      sexp(sexp(al_sym("lw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))),
      nullptr,
      int64_t{-1},
      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tot"), al_sym("elen")), int64_t{1}),
      al_sym("u>"),
      nullptr,
      xa_air_rt_pal_ffi_sub(
        sep1_let,
        sexp(
          sexp(
            al_sym("__tc__"),
            al_sym("tailcall"),
            "rt_w1d_string_join_slow",
            sexp(al_sym("i64->val"), al_sym("lw")),
            al_sym("sep1"),
            al_sym("tot")
          )
        )
      ),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), al_sym("big"), int64_t{0}),
        sexp(al_sym("u>"), al_sym("tot"), int64_t{1024})
      ),
      xa_air_rt_pal_ffi_sub(
        sep1_let,
        sexp(
          sexp(
            al_sym("__tc__"),
            al_sym("tailcall"),
            "rt_w1d_join_copy_long",
            al_sym("cur"),
            sexp(al_sym("i64->val"), al_sym("lw")),
            al_sym("sep1"),
            int64_t{1}
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_join_fill_sep1",
        al_sym("cur"),
        al_sym("lw"),
        al_sym("sepb")
      )
    ),
    xa_air_rt_w1d_join_fill_sep(
      "rt_w1d_join_fill_sepN",
      sexp(
        sexp(al_sym("cur"), al_sym("i64")),
        sexp(al_sym("lw"), al_sym("i64")),
        sexp(al_sym("wsep"), al_sym("i64")),
        sexp(al_sym("seplen"), al_sym("i64"))
      ),
      sexp(
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ssp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("wsep"), int64_t{14}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("seplen"), int64_t{8}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("so8"), al_sym("i64"), sexp(al_sym("-"), al_sym("seplen"), int64_t{8}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dst"),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), al_sym("ssp"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dst"),
                al_sym("so8"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("ssp"), al_sym("so8"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("seplen"), int64_t{4}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("so4"), al_sym("i64"), sexp(al_sym("-"), al_sym("seplen"), int64_t{4}))),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  al_sym("dst"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i32"), al_sym("ssp"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  al_sym("dst"),
                  al_sym("so4"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("ssp"), al_sym("so4"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dst"),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i8"), al_sym("ssp"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dst"),
                  int64_t{1},
                  sexp(al_sym("load"), al_sym("i8"), al_sym("ssp"), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("seplen"), int64_t{2}),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("dst"),
                    int64_t{2},
                    sexp(al_sym("load"), al_sym("i8"), al_sym("ssp"), int64_t{2})
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("dst"),
          sexp(al_sym("ptr+"), al_sym("dst"), al_sym("seplen"))
        )
      )
    ),
    xa_air_rt_w1d_join_driver(
      "rt_w1d_join_sepN",
      sexp(
        sexp(al_sym("lst"), al_sym("val")),
        sexp(al_sym("sep"), al_sym("val")),
        sexp(al_sym("seplen"), al_sym("i64"))
      ),
      sexp(
        sexp(al_sym("lw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst"))),
        sexp(al_sym("wsep"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sep")))
      ),
      sexp(
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("seplen"), int64_t{67108864}),
          sexp(al_sym("tailcall"), "rt_err_str_big_val")
        )
      ),
      sexp(al_sym("-"), int64_t{0}, al_sym("seplen")),
      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tot"), al_sym("elen")), al_sym("seplen")),
      al_sym(">"),
      nullptr,
      sexp(
        al_sym("tailcall"),
        "rt_w1d_string_join_slow",
        sexp(al_sym("i64->val"), al_sym("lw")),
        sexp(al_sym("i64->val"), al_sym("wsep")),
        al_sym("tot")
      ),
      sexp(
        al_sym("or"),
        sexp(al_sym("!="), al_sym("big"), int64_t{0}),
        sexp(al_sym("u>"), al_sym("tot"), int64_t{1024}),
        sexp(al_sym("u>"), al_sym("seplen"), int64_t{16})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_join_copy_long",
        al_sym("cur"),
        sexp(al_sym("i64->val"), al_sym("lw")),
        sexp(al_sym("i64->val"), al_sym("wsep")),
        al_sym("seplen")
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_join_fill_sepN",
        al_sym("cur"),
        al_sym("lw"),
        al_sym("wsep"),
        al_sym("seplen")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_string_join",
      sexp(sexp(al_sym("lst"), al_sym("val")), sexp(al_sym("sep"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wsep"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sep")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wsep"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_string_join_sb", al_sym("lst"), al_sym("sep"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("seplen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("wsep")),
                int64_t{6}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("seplen"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_w1d_join_nosep", al_sym("lst"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("seplen"), int64_t{1}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_join_sep1",
              al_sym("lst"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("wsep")),
                  int64_t{14}
                )
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_join_sepN",
            al_sym("lst"),
            al_sym("sep"),
            al_sym("seplen")
          )
        )
      )
    )
  );
}

/// Part 12 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_vec_set_slow` .. `rt_w1d_nth_sb` (5 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_12() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_vec_set_slow",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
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
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(
            al_sym("ov"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          sexp(al_sym("i64->ptr"), al_sym("ov")),
          al_sym("totb")
        ),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          al_sym("i"),
          int64_t{8},
          int64_t{16},
          al_sym("val_v")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_vec_set_long",
      sexp(
        sexp(al_sym("cur"), al_sym("i64")),
        sexp(al_sym("ov"), al_sym("i64")),
        sexp(al_sym("totb"), al_sym("i64")),
        sexp(al_sym("i"), al_sym("i64")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), al_sym("cur")),
        sexp(al_sym("i64->ptr"), al_sym("ov")),
        al_sym("totb")
      ),
      sexp(
        al_sym("storex"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("cur")),
        al_sym("i"),
        int64_t{8},
        int64_t{16},
        al_sym("val_v")
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5}))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_vec_set",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("idx"), al_sym("val")),
        sexp(al_sym("val_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_err_expects_val",
            sexp(al_sym("data"), "rt_d_ef_vset"),
            al_sym("wv")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
            sexp(
              al_sym("sub"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0}),
                int64_t{248}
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
              al_sym("tailcall"),
              "rt_vec_set_raw",
              al_sym("v"),
              al_sym("idx"),
              al_sym("val_v"),
              al_sym("sub")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sub"), int64_t{104}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_err_expects_val",
              sexp(al_sym("data"), "rt_d_ef_vset"),
              al_sym("wv")
            )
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
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
              ),
              sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("i"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("n")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("i"), al_sym("n")),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("totb"),
                  al_sym("i64"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("u>"),
                  sexp(al_sym("+"), sexp(al_sym("hp-get")), al_sym("totb")),
                  sexp(al_sym("hl-get"))
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_vec_set_slow",
                  al_sym("v"),
                  al_sym("i"),
                  al_sym("val_v")
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("hp-get")))),
                sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("cur"), al_sym("totb"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("totb"), int64_t{64}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_w1d_vec_set_long",
                    al_sym("cur"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
                    al_sym("totb"),
                    al_sym("i"),
                    al_sym("val_v")
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur"))),
                    sexp(
                      al_sym("sp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<="), al_sym("totb"), int64_t{32}),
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
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16},
                  al_sym("val_v")
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("cur"), int64_t{5}))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_append",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("argc"), int64_t{1}),
        sexp(al_sym("ret"), sexp(al_sym("load"), al_sym("val"), al_sym("argv"), int64_t{0}))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("argc"), int64_t{2}),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("a"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("argv"), int64_t{0})
            ),
            sexp(
              al_sym("b"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("argv"), int64_t{8})
            ),
            sexp(al_sym("c0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("c0"), int64_t{7}), int64_t{1}),
            sexp(al_sym("ret"), al_sym("b"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("c0"), int64_t{7}), int64_t{1}),
                sexp(al_sym("<="), al_sym("n"), int64_t{33554432})
              ),
              sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("c0"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("c0"), int64_t{1})),
                    int64_t{16}
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("n"), int64_t{33554432}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("*"), al_sym("n"), int64_t{24})),
                  sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("hlim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), al_sym("totb")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("u>="), al_sym("nxt"), al_sym("hp0")),
                    sexp(al_sym("u<="), al_sym("nxt"), al_sym("hlim"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("hp-set"), al_sym("nxt")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("wp"), al_sym("i64"), al_sym("hp0")),
                        sexp(al_sym("c1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("a")))
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("u<"), al_sym("wp"), al_sym("nxt")),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("cp"),
                              al_sym("ptr"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("c1"), int64_t{1}))
                            ),
                            sexp(
                              al_sym("hd"),
                              al_sym("val"),
                              sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
                            ),
                            sexp(
                              al_sym("tl"),
                              al_sym("i64"),
                              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16}))
                            ),
                            sexp(al_sym("wpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("wp"))),
                            sexp(al_sym("nwp"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), int64_t{24}))
                          ),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{0}, int64_t{6152}),
                          sexp(al_sym("store"), al_sym("val"), al_sym("wpp"), int64_t{8}, al_sym("hd")),
                          sexp(
                            al_sym("store"),
                            al_sym("val"),
                            al_sym("wpp"),
                            int64_t{16},
                            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("nwp"), int64_t{1}))
                          ),
                          sexp(al_sym("set!"), al_sym("wp"), al_sym("nwp")),
                          sexp(al_sym("set!"), al_sym("c1"), al_sym("tl"))
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{24})),
                        int64_t{16},
                        al_sym("b")
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("hp0"), int64_t{1}))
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
        al_sym("tailcall"),
        "rt_variadic_append",
        sexp(nullptr),
        al_sym("argc"),
        sexp(al_sym("ptr->i64"), al_sym("argv"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_nth_sb",
      sexp(sexp(al_sym("i"), al_sym("i64")), sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst"))),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("i"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("rem"), int64_t{63}), int64_t{0}),
            sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1})
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{16}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
              int64_t{8}
            )
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    )
  );
}

/// Part 13 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_b_nth` .. `rt_b_length` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_13() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_nth",
      sexp(sexp(al_sym("idx"), al_sym("val")), sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wi"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("idx"))),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wi"), int64_t{7}), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_num_val")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("wi"), int64_t{512}),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("wi"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr)),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_nth_sb",
                sexp(al_sym("sar"), al_sym("wi"), int64_t{3}),
                al_sym("lst")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wi"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(
            al_sym("val->i64"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{15}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wi"), int64_t{8}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(
            al_sym("val->i64"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{15}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wi"), int64_t{16}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("cur"),
          sexp(
            al_sym("val->i64"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("cur")),
              int64_t{15}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wi"), int64_t{24}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("i"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("sar"), al_sym("wi"), int64_t{3}), int64_t{3})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("i"), int64_t{4}),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
                int64_t{0}
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{4}))
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("i"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_length_sb",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cnt"), int64_t{63}), int64_t{0}),
            sexp(al_sym("call-void"), "rt_sb_charge", int64_t{1})
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_length",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
                  int64_t{8}
                ),
                int64_t{3}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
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
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{8}
                    ),
                    int64_t{3}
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
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_length_sb", al_sym("v"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cur"), al_sym("i64"), al_sym("w")),
            sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
              int64_t{0}
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cur"), int64_t{1}), int64_t{7}),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{15}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1}))
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cnt"), int64_t{3}))
          )
        )
      )
    )
  );
}

/// Part 14 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_b_reverse`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_14() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_reverse",
      sexp(sexp(al_sym("lst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_reverse_onto", al_sym("lst"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("c1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("lst")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("c1"), int64_t{1}), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("t1"),
              al_sym("i64"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{15})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("-"), al_sym("t1"), int64_t{1}), int64_t{7}),
              int64_t{0}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{24}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
                sexp(al_sym("tailcall"), "rt_reverse_onto", al_sym("lst"), sexp(nullptr))
              ),
              sexp(al_sym("hp-set"), al_sym("nxt")),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("wpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0")))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{0}, int64_t{6152}),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("wpp"),
                  int64_t{8},
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{7})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{16}, int64_t{7}),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("hp0"), int64_t{1}))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("t2"),
                al_sym("i64"),
                sexp(
                  al_sym("val->i64"),
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("t1")), int64_t{15})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("t2"), int64_t{1}), int64_t{7}),
                int64_t{0}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
                  sexp(al_sym("nxt"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{48}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("nxt"), sexp(al_sym("hl-get"))),
                  sexp(al_sym("tailcall"), "rt_reverse_onto", al_sym("lst"), sexp(nullptr))
                ),
                sexp(al_sym("hp-set"), al_sym("nxt")),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("wpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{0}, int64_t{6152}),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("wpp"),
                    int64_t{8},
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{7})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{16}, int64_t{7}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{24}, int64_t{6152}),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("wpp"),
                    int64_t{32},
                    sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("t1")), int64_t{7})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("wpp"),
                    int64_t{40},
                    sexp(al_sym("+"), al_sym("hp0"), int64_t{1})
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("hp0"), int64_t{25}))
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("hp0"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("lim"), al_sym("i64"), sexp(al_sym("hl-get"))),
                sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("+"), al_sym("hp0"), int64_t{48}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("wp"), al_sym("lim")),
                sexp(al_sym("tailcall"), "rt_reverse_onto", al_sym("lst"), sexp(nullptr))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("wpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("hp0"))),
                  sexp(al_sym("hdr"), al_sym("i64"), int64_t{6152})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{0}, al_sym("hdr")),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("wpp"),
                  int64_t{8},
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c1")), int64_t{7})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{16}, int64_t{7}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("wpp"), int64_t{24}, al_sym("hdr")),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  al_sym("wpp"),
                  int64_t{32},
                  sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("t1")), int64_t{7})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("wpp"),
                  int64_t{40},
                  sexp(al_sym("+"), al_sym("hp0"), int64_t{1})
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("c"), al_sym("i64"), al_sym("t2"))),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("wp"), int64_t{96}), al_sym("lim")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("w"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("wp"))),
                        sexp(
                          al_sym("cn1"),
                          al_sym("i64"),
                          sexp(
                            al_sym("val->i64"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
                          )
                        ),
                        sexp(
                          al_sym("v0"),
                          al_sym("val"),
                          sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
                        )
                      ),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{0}, al_sym("hdr")),
                      sexp(al_sym("store"), al_sym("val"), al_sym("w"), int64_t{8}, al_sym("v0")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("w"),
                        int64_t{16},
                        sexp(al_sym("-"), al_sym("wp"), int64_t{23})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cn1"), int64_t{1}), int64_t{7}),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("wp"), int64_t{24})),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wp"), int64_t{1}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("cn2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("val->i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("val"),
                                sexp(al_sym("i64->ptr"), al_sym("cn1")),
                                int64_t{15}
                              )
                            )
                          ),
                          sexp(
                            al_sym("v1"),
                            al_sym("val"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cn1")), int64_t{7})
                          )
                        ),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{24}, al_sym("hdr")),
                        sexp(al_sym("store"), al_sym("val"), al_sym("w"), int64_t{32}, al_sym("v1")),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("w"),
                          int64_t{40},
                          sexp(al_sym("+"), al_sym("wp"), int64_t{1})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cn2"), int64_t{1}), int64_t{7}),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("wp"), int64_t{48})),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wp"), int64_t{25}))
                            )
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("cn3"),
                              al_sym("i64"),
                              sexp(
                                al_sym("val->i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("val"),
                                  sexp(al_sym("i64->ptr"), al_sym("cn2")),
                                  int64_t{15}
                                )
                              )
                            ),
                            sexp(
                              al_sym("v2"),
                              al_sym("val"),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cn2")), int64_t{7})
                            )
                          ),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{48}, al_sym("hdr")),
                          sexp(al_sym("store"), al_sym("val"), al_sym("w"), int64_t{56}, al_sym("v2")),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            al_sym("w"),
                            int64_t{64},
                            sexp(al_sym("+"), al_sym("wp"), int64_t{25})
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(al_sym("and"), sexp(al_sym("-"), al_sym("cn3"), int64_t{1}), int64_t{7}),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("hp-set"), sexp(al_sym("+"), al_sym("wp"), int64_t{72})),
                              sexp(
                                al_sym("ret"),
                                sexp(al_sym("i64->val"), sexp(al_sym("+"), al_sym("wp"), int64_t{49}))
                              )
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("cn4"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("val->i64"),
                                  sexp(
                                    al_sym("load"),
                                    al_sym("val"),
                                    sexp(al_sym("i64->ptr"), al_sym("cn3")),
                                    int64_t{15}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("v3"),
                                al_sym("val"),
                                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("cn3")), int64_t{7})
                              )
                            ),
                            sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{72}, al_sym("hdr")),
                            sexp(al_sym("store"), al_sym("val"), al_sym("w"), int64_t{80}, al_sym("v3")),
                            sexp(
                              al_sym("store"),
                              al_sym("i64"),
                              al_sym("w"),
                              int64_t{88},
                              sexp(al_sym("+"), al_sym("wp"), int64_t{49})
                            ),
                            sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{96})),
                            sexp(al_sym("set!"), al_sym("c"), al_sym("cn4")),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("!="),
                                sexp(al_sym("and"), sexp(al_sym("-"), al_sym("c"), int64_t{1}), int64_t{7}),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("hp-set"), al_sym("wp")),
                                sexp(
                                  al_sym("ret"),
                                  sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("wp"), int64_t{23}))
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
                      sexp(sexp(al_sym("nxt1"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), int64_t{24}))),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("nxt1"), al_sym("lim")),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("hp-set"), al_sym("wp")),
                          sexp(
                            al_sym("tailcall"),
                            "rt_reverse_onto",
                            sexp(al_sym("i64->val"), al_sym("c")),
                            sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("wp"), int64_t{23}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("w"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("wp"))),
                          sexp(
                            al_sym("cn"),
                            al_sym("i64"),
                            sexp(
                              al_sym("val->i64"),
                              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{15})
                            )
                          ),
                          sexp(
                            al_sym("v"),
                            al_sym("val"),
                            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{7})
                          )
                        ),
                        sexp(al_sym("store"), al_sym("i64"), al_sym("w"), int64_t{0}, al_sym("hdr")),
                        sexp(al_sym("store"), al_sym("val"), al_sym("w"), int64_t{8}, al_sym("v")),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          al_sym("w"),
                          int64_t{16},
                          sexp(al_sym("-"), al_sym("wp"), int64_t{23})
                        ),
                        sexp(al_sym("set!"), al_sym("wp"), al_sym("nxt1")),
                        sexp(al_sym("set!"), al_sym("c"), al_sym("cn")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("and"), sexp(al_sym("-"), al_sym("c"), int64_t{1}), int64_t{7}),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("hp-set"), al_sym("wp")),
                            sexp(
                              al_sym("ret"),
                              sexp(al_sym("i64->val"), sexp(al_sym("-"), al_sym("wp"), int64_t{23}))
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
      )
    )
  );
}

/// Part 15 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_big_to_str` .. `rt_w1d_quote_bytes` (2 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_15() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_big_to_str",
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{6})
                ),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("nl"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("max_dig"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("*"), al_sym("nl"), int64_t{10}), int64_t{2})
              ),
              sexp(
                al_sym("wstr"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("nl"), int64_t{256}),
                  sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("shl"), al_sym("nl"), int64_t{2})),
                  sexp(nullptr)
                )
              ),
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_alloc", al_sym("max_dig"))
              ),
              sexp(
                al_sym("sbuf"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("nl"), int64_t{256}),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1024})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("wbuf_i"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("nl"), int64_t{256}),
                  al_sym("sbuf"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wstr")), int64_t{2}),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("src_i"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{6})
              ),
              sexp(
                al_sym("sign2"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("src_i")),
                  int64_t{8}
                )
              ),
              sexp(al_sym("wp"), al_sym("i64"), al_sym("max_dig")),
              sexp(al_sym("rem_nl"), al_sym("i64"), al_sym("nl")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("rem_nl")),
              sexp(
                al_sym("storex"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("wbuf_i")),
                al_sym("i"),
                int64_t{4},
                int64_t{0},
                sexp(
                  al_sym("loadx"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("src_i")),
                  al_sym("i"),
                  int64_t{4},
                  int64_t{24}
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("rem_nl"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("rem_nl"), int64_t{64}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1d_sb_charge",
                    sexp(al_sym("shr"), al_sym("rem_nl"), int64_t{5})
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("rem"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("-"), al_sym("rem_nl"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym(">="), al_sym("k"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("cur"),
                        al_sym("i64"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("shl"), al_sym("rem"), int64_t{32}),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("i32"),
                              sexp(al_sym("i64->ptr"), al_sym("wbuf_i")),
                              al_sym("k"),
                              int64_t{4},
                              int64_t{0}
                            )
                          )
                        )
                      ),
                      sexp(al_sym("q"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("cur"), int64_t{10}))
                    ),
                    sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("urem"), al_sym("cur"), int64_t{10})),
                    sexp(
                      al_sym("storex"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("wbuf_i")),
                      al_sym("k"),
                      int64_t{4},
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i32"), al_sym("q"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("rem_nl"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        sexp(al_sym("i64->ptr"), al_sym("wbuf_i")),
                        sexp(al_sym("-"), al_sym("rem_nl"), int64_t{1}),
                        int64_t{4},
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("rem_nl"), sexp(al_sym("-"), al_sym("rem_nl"), int64_t{1}))
                ),
                sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), int64_t{1})),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                      int64_t{16}
                    )
                  ),
                  al_sym("wp"),
                  sexp(al_sym("trunc"), al_sym("i8"), sexp(al_sym("+"), al_sym("rem"), int64_t{48}))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("sign2"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("-"), al_sym("wp"), int64_t{1})),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                      int64_t{16}
                    )
                  ),
                  al_sym("wp"),
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("dlen"), al_sym("i64"), sexp(al_sym("-"), al_sym("max_dig"), al_sym("wp"))),
                sexp(al_sym("res"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("dlen"))),
                sexp(
                  al_sym("ro"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{2})
                ),
                sexp(
                  al_sym("oo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ro"), int64_t{16})),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("wp"))
                ),
                al_sym("dlen")
              ),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_quote_bytes",
        sexp(sexp(al_sym("s_or_sl"), al_sym("val")), sexp(al_sym("is_slice"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("is_slice"), int64_t{0}),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s_or_sl")), int64_t{2})
                  ),
                  int64_t{8}
                ),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s_or_sl")), int64_t{5})
                  ),
                  int64_t{24}
                )
              )
            ),
            sexp(al_sym("extra"), al_sym("i64"), int64_t{2}),
            sexp(al_sym("src0"), al_sym("i64"), int64_t{0})
          ),
          al_sym("__src0__"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("p0"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src0"))),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("p0"), al_sym("i"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{92}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{13})
                  ),
                  sexp(al_sym("set!"), al_sym("extra"), sexp(al_sym("+"), al_sym("extra"), int64_t{1}))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_str_alloc", sexp(al_sym("+"), al_sym("slen"), al_sym("extra")))
              ),
              sexp(
                al_sym("oo"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
              ),
              sexp(al_sym("src1"), al_sym("i64"), int64_t{0})
            ),
            al_sym("__src1__"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("p1"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src1"))),
                sexp(
                  al_sym("op"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}))
                ),
                sexp(al_sym("wp"), al_sym("i64"), int64_t{1}),
                sexp(al_sym("j"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("op"),
                int64_t{0},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{34})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("c"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), al_sym("p1"), al_sym("j"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("c"), int64_t{34}),
                      sexp(al_sym("=="), al_sym("c"), int64_t{92})
                    ),
                    al_sym("__esc_c__"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                      al_sym("__esc_n__"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("c"), int64_t{9}),
                        al_sym("__esc_t__"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("c"), int64_t{13}),
                          al_sym("__esc_r__"),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("store"),
                              al_sym("i8"),
                              al_sym("op"),
                              al_sym("wp"),
                              sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
                            ),
                            sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1}))
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("op"),
                al_sym("wp"),
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{34})
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    ),
    [&]() -> AlVal {
      const auto src_t = sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("is_slice"), int64_t{0}),
        sexp(
          al_sym("set!"),
          al_sym("__v__"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s_or_sl")), int64_t{2}),
            int64_t{16}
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
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s_or_sl")), int64_t{5})
              )
            ),
            sexp(
              al_sym("bs"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{8})
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("__v__"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bs")), int64_t{2}),
              sexp(
                al_sym("+"),
                int64_t{16},
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
              )
            )
          )
        )
      );
      const auto esc_t = sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("op"),
          al_sym("wp"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{92})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("op"),
          sexp(al_sym("+"), al_sym("wp"), int64_t{1}),
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("__ch__"))
        ),
        sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{2}))
      );
      return al_list(
        al_cons(al_sym("__src0__"), xa_air_rt_pal_ffi_sub(src_t, sexp(al_cons(al_sym("__v__"), al_sym("src0"))))),
        al_cons(al_sym("__src1__"), xa_air_rt_pal_ffi_sub(src_t, sexp(al_cons(al_sym("__v__"), al_sym("src1"))))),
        al_cons(al_sym("__esc_c__"), xa_air_rt_pal_ffi_sub(esc_t, sexp(al_cons(al_sym("__ch__"), al_sym("c"))))),
        al_cons(al_sym("__esc_n__"), xa_air_rt_pal_ffi_sub(esc_t, sexp(al_cons(al_sym("__ch__"), int64_t{110})))),
        al_cons(al_sym("__esc_t__"), xa_air_rt_pal_ffi_sub(esc_t, sexp(al_cons(al_sym("__ch__"), int64_t{116})))),
        al_cons(al_sym("__esc_r__"), xa_air_rt_pal_ffi_sub(esc_t, sexp(al_cons(al_sym("__ch__"), int64_t{114}))))
      );
    }()
  );
}

/// Part 16 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_fmt_sym` .. `rt_w1d_join_rev_chunks` (3 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_16() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_fmt_sym",
      sexp(sexp(al_sym("sym"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sn"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_symbol_to_string", al_sym("sym"))
          ),
          sexp(
            al_sym("os"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sn")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("call"),
              "rt_str_append2",
              sexp(al_sym("data"), "rt_d_fmt_bar"),
              sexp(al_sym("data"), "rt_d_fmt_bar")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("sp_i"), al_sym("i64"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
            sexp(
              al_sym("lut_i"),
              al_sym("i64"),
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_lut_delim"))
            ),
            sexp(al_sym("needs_bar"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("esc_extra"), al_sym("i64"), int64_t{0}),
            sexp(
              al_sym("c0"),
              al_sym("i64"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sp_i")), int64_t{0})
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{35}),
            sexp(al_sym("set!"), al_sym("needs_bar"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("slen"), int64_t{1}),
              sexp(al_sym("=="), al_sym("c0"), int64_t{46})
            ),
            sexp(al_sym("set!"), al_sym("needs_bar"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("slen"), int64_t{3}),
              sexp(al_sym("=="), al_sym("c0"), int64_t{110}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sp_i")), int64_t{1})
                ),
                int64_t{105}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sp_i")), int64_t{2})
                ),
                int64_t{108}
              )
            ),
            sexp(al_sym("set!"), al_sym("needs_bar"), int64_t{1})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("c"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                      al_sym("i")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("c"), int64_t{124}),
                  sexp(al_sym("=="), al_sym("c"), int64_t{92})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("needs_bar"), int64_t{1}),
                  sexp(
                    al_sym("set!"),
                    al_sym("esc_extra"),
                    sexp(al_sym("+"), al_sym("esc_extra"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("lut_i")),
                          al_sym("c")
                        )
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">="), al_sym("c"), int64_t{65}),
                      sexp(al_sym("<="), al_sym("c"), int64_t{90})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("needs_bar"), int64_t{1})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("needs_bar"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("k0"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
                      sexp(al_sym(">"), al_sym("slen"), int64_t{1})
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k0"), al_sym("slen")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("dk"),
                      al_sym("i64"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i8"),
                          sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                          al_sym("k0")
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("<"), al_sym("dk"), int64_t{48}),
                      sexp(al_sym(">"), al_sym("dk"), int64_t{57})
                    ),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("k0"), sexp(al_sym("+"), al_sym("k0"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("k0"), al_sym("slen")),
                sexp(al_sym("set!"), al_sym("needs_bar"), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("p1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("=="), al_sym("c0"), int64_t{45}),
                          sexp(al_sym("=="), al_sym("c0"), int64_t{43})
                        ),
                        int64_t{1},
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("e1"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("e1"), al_sym("p1")),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("e1"), al_sym("slen")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("d1"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                              al_sym("e1")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("<"), al_sym("d1"), int64_t{48}),
                          sexp(al_sym(">"), al_sym("d1"), int64_t{57})
                        ),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("e1"), sexp(al_sym("+"), al_sym("e1"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("e1"), al_sym("p1")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("e2"), al_sym("i64"), al_sym("e1")),
                        sexp(al_sym("has_dot"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("bad_dot"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("<"), al_sym("e1"), al_sym("slen")),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                                al_sym("e1")
                              )
                            ),
                            int64_t{46}
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("e2"), sexp(al_sym("+"), al_sym("e1"), int64_t{1})),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("<"), al_sym("e2"), al_sym("slen")),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("d2"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i8"),
                                      sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                                      al_sym("e2")
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("<"), al_sym("d2"), int64_t{48}),
                                  sexp(al_sym(">"), al_sym("d2"), int64_t{57})
                                ),
                                sexp(al_sym("break"))
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("e2"), sexp(al_sym("+"), al_sym("e2"), int64_t{1}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("e2"), sexp(al_sym("+"), al_sym("e1"), int64_t{1})),
                            sexp(al_sym("set!"), al_sym("bad_dot"), int64_t{1}),
                            sexp(al_sym("set!"), al_sym("has_dot"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("bad_dot"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(al_sym("e3"), al_sym("i64"), al_sym("e2")),
                            sexp(al_sym("has_exp"), al_sym("i64"), int64_t{0})
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("e2"), al_sym("slen")),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("ce"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i8"),
                                      sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                                      al_sym("e2")
                                    )
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("or"),
                                  sexp(al_sym("=="), al_sym("ce"), int64_t{101}),
                                  sexp(al_sym("=="), al_sym("ce"), int64_t{69})
                                ),
                                sexp(
                                  al_sym("let"),
                                  sexp(sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("+"), al_sym("e2"), int64_t{1}))),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
                                    sexp(
                                      al_sym("let"),
                                      sexp(
                                        sexp(
                                          al_sym("cs"),
                                          al_sym("i64"),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i8"),
                                              sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                                              al_sym("j")
                                            )
                                          )
                                        )
                                      ),
                                      sexp(
                                        al_sym("if"),
                                        sexp(
                                          al_sym("or"),
                                          sexp(al_sym("=="), al_sym("cs"), int64_t{45}),
                                          sexp(al_sym("=="), al_sym("cs"), int64_t{43})
                                        ),
                                        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                                      )
                                    )
                                  ),
                                  sexp(al_sym("set!"), al_sym("e3"), al_sym("j")),
                                  sexp(
                                    al_sym("while"),
                                    sexp(al_sym("<"), al_sym("e3"), al_sym("slen")),
                                    sexp(
                                      al_sym("let"),
                                      sexp(
                                        sexp(
                                          al_sym("d3"),
                                          al_sym("i64"),
                                          sexp(
                                            al_sym("zext"),
                                            al_sym("i64"),
                                            sexp(
                                              al_sym("load"),
                                              al_sym("i8"),
                                              sexp(al_sym("i64->ptr"), al_sym("sp_i")),
                                              al_sym("e3")
                                            )
                                          )
                                        )
                                      ),
                                      sexp(
                                        al_sym("if"),
                                        sexp(
                                          al_sym("or"),
                                          sexp(al_sym("<"), al_sym("d3"), int64_t{48}),
                                          sexp(al_sym(">"), al_sym("d3"), int64_t{57})
                                        ),
                                        sexp(al_sym("break"))
                                      )
                                    ),
                                    sexp(al_sym("set!"), al_sym("e3"), sexp(al_sym("+"), al_sym("e3"), int64_t{1}))
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym(">"), al_sym("e3"), al_sym("j")),
                                    sexp(al_sym("set!"), al_sym("has_exp"), int64_t{1}),
                                    sexp(al_sym("set!"), al_sym("e3"), int64_t{-1})
                                  )
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("=="), al_sym("e3"), al_sym("slen")),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("!="), al_sym("has_dot"), int64_t{0}),
                                sexp(al_sym("!="), al_sym("has_exp"), int64_t{0})
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("needs_bar"), int64_t{1})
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
            al_sym("if"),
            sexp(al_sym("=="), al_sym("needs_bar"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("sn"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_str_alloc",
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("slen"), al_sym("esc_extra")), int64_t{2})
                )
              ),
              sexp(
                al_sym("sp2"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sn")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("op2"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                  int64_t{16}
                )
              ),
              sexp(al_sym("wp"), al_sym("i64"), int64_t{1}),
              sexp(al_sym("j"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("op2")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{124})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("j"), al_sym("slen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("sp2")), al_sym("j"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("c"), int64_t{124}),
                    sexp(al_sym("=="), al_sym("c"), int64_t{92})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("op2")),
                      al_sym("wp"),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{92})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("op2")),
                      sexp(al_sym("+"), al_sym("wp"), int64_t{1}),
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
                    ),
                    sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{2}))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("op2")),
                      al_sym("wp"),
                      sexp(al_sym("trunc"), al_sym("i8"), al_sym("c"))
                    ),
                    sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("op2")),
              al_sym("wp"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{124})
            ),
            sexp(al_sym("ret"), al_sym("out"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_fmt_tag_len",
      sexp(sexp(al_sym("pfx"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ns"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1d_u64_to_str", al_sym("n"))
          ),
          sexp(
            al_sym("s1"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_str_append2", al_sym("pfx"), al_sym("ns"))
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_str_append2",
          al_sym("s1"),
          sexp(al_sym("data"), "rt_d_fmt_gt")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_join_rev_chunks",
      sexp(sexp(al_sym("rchunks"), al_sym("val")), sexp(al_sym("tot_len"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("tot_len"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_str_alloc", al_sym("tot_len"))
          ),
          sexp(
            al_sym("oo"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
          ),
          sexp(al_sym("pos"), al_sym("i64"), al_sym("tot_len")),
          sexp(al_sym("cur"), al_sym("val"), al_sym("rchunks"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                )
              ),
              sexp(
                al_sym("s"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{8})
              ),
              sexp(
                al_sym("tl"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{16})
              ),
              sexp(
                al_sym("os"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
              ),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("os")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("-"), al_sym("pos"), al_sym("slen"))),
                sexp(
                  al_sym("memcpy"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("oo"), int64_t{16}), al_sym("pos"))
                  ),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("os"), int64_t{16})),
                  al_sym("slen")
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("tl"))
          )
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Part 17 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_fmt_list`, verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_17() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_fmt_list",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("stk"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_b_cons",
              sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("fix-word"), int64_t{8}), al_sym("x")),
              sexp(nullptr)
            )
          ),
          sexp(al_sym("out"), al_sym("val"), sexp(nullptr)),
          sexp(al_sym("tot"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("stk")), int64_t{7}),
            int64_t{1}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ent"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("stk")), int64_t{1})
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("rest"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("stk")), int64_t{1})
                  ),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("tag"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ent")), int64_t{1})
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("item"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("ent")), int64_t{1})
                  ),
                  int64_t{16}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("stk"), al_sym("rest")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tag"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("out"),
                  sexp(al_sym("call"), "rt_b_cons", al_sym("item"), al_sym("out"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("tot"),
                  sexp(
                    al_sym("+"),
                    al_sym("tot"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("item")), int64_t{2})
                      ),
                      int64_t{8}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("item")), int64_t{7}),
                  int64_t{1}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("s"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_w1d_fmt_inner", al_sym("item"))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("out"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("s"), al_sym("out"))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("tot"),
                    sexp(
                      al_sym("+"),
                      al_sym("tot"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
                        ),
                        int64_t{8}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("hd"),
                      al_sym("val"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("item")), int64_t{1})
                        ),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("tl"),
                      al_sym("val"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("item")), int64_t{1})
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(al_sym("isq"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("hd")), int64_t{7}),
                        int64_t{3}
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("tl")), int64_t{7}),
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("val->i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("tl")), int64_t{1})
                            ),
                            int64_t{16}
                          )
                        ),
                        int64_t{7}
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("sn"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hd")), int64_t{3})
                            ),
                            int64_t{8}
                          )
                        ),
                        sexp(
                          al_sym("sn_i"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sn")), int64_t{2})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("sn_i")),
                              int64_t{8}
                            ),
                            int64_t{5}
                          ),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sn_i"), int64_t{16})),
                                int64_t{0}
                              )
                            ),
                            int64_t{113}
                          ),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sn_i"), int64_t{16})),
                                int64_t{1}
                              )
                            ),
                            int64_t{117}
                          ),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sn_i"), int64_t{16})),
                                int64_t{2}
                              )
                            ),
                            int64_t{111}
                          ),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sn_i"), int64_t{16})),
                                int64_t{3}
                              )
                            ),
                            int64_t{116}
                          ),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sn_i"), int64_t{16})),
                                int64_t{4}
                              )
                            ),
                            int64_t{101}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("isq"), int64_t{1})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("isq"), int64_t{1}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("set!"),
                        al_sym("out"),
                        sexp(
                          al_sym("call"),
                          "rt_b_cons",
                          sexp(al_sym("data"), "rt_d_fmt_squote"),
                          al_sym("out")
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), int64_t{1})),
                      sexp(
                        al_sym("set!"),
                        al_sym("stk"),
                        sexp(
                          al_sym("call"),
                          "rt_b_cons",
                          sexp(
                            al_sym("call"),
                            "rt_b_cons",
                            sexp(al_sym("fix-word"), int64_t{8}),
                            sexp(
                              al_sym("load"),
                              al_sym("val"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("tl")), int64_t{1})
                              ),
                              int64_t{8}
                            )
                          ),
                          al_sym("stk")
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("rl"), al_sym("val"), sexp(nullptr)),
                        sexp(al_sym("cur"), al_sym("val"), al_sym("item")),
                        sexp(al_sym("fst"), al_sym("i64"), int64_t{1})
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("out"),
                        sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_lparen"), al_sym("out"))
                      ),
                      sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), int64_t{1})),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
                          int64_t{1}
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("el"),
                              al_sym("val"),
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
                            al_sym("rl"),
                            sexp(al_sym("call"), "rt_b_cons", al_sym("el"), al_sym("rl"))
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
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("stk"),
                        sexp(
                          al_sym("call"),
                          "rt_b_cons",
                          sexp(
                            al_sym("call"),
                            "rt_b_cons",
                            sexp(al_sym("fix-word"), int64_t{0}),
                            sexp(al_sym("data"), "rt_d_rparen")
                          ),
                          al_sym("stk")
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("set!"),
                            al_sym("stk"),
                            sexp(
                              al_sym("call"),
                              "rt_b_cons",
                              sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("fix-word"), int64_t{8}), al_sym("cur")),
                              al_sym("stk")
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("stk"),
                            sexp(
                              al_sym("call"),
                              "rt_b_cons",
                              sexp(
                                al_sym("call"),
                                "rt_b_cons",
                                sexp(al_sym("fix-word"), int64_t{0}),
                                sexp(al_sym("data"), "rt_d_dot")
                              ),
                              al_sym("stk")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rl")), int64_t{7}),
                          int64_t{1}
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("fst"), int64_t{0}),
                          sexp(
                            al_sym("set!"),
                            al_sym("stk"),
                            sexp(
                              al_sym("call"),
                              "rt_b_cons",
                              sexp(
                                al_sym("call"),
                                "rt_b_cons",
                                sexp(al_sym("fix-word"), int64_t{0}),
                                sexp(al_sym("data"), "rt_d_sp")
                              ),
                              al_sym("stk")
                            )
                          )
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("stk"),
                          sexp(
                            al_sym("call"),
                            "rt_b_cons",
                            sexp(
                              al_sym("call"),
                              "rt_b_cons",
                              sexp(al_sym("fix-word"), int64_t{8}),
                              sexp(
                                al_sym("load"),
                                al_sym("val"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rl")), int64_t{1})
                                ),
                                int64_t{8}
                              )
                            ),
                            al_sym("stk")
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("fst"), int64_t{0}),
                        sexp(
                          al_sym("set!"),
                          al_sym("rl"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rl")), int64_t{1})
                            ),
                            int64_t{16}
                          )
                        )
                      )
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_w1d_join_rev_chunks", al_sym("out"), al_sym("tot"))
      )
    )
  );
}

/// Part 18 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_fmt_inner` .. `rt_b_sym` (4 routines), verbatim in template order.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_18() {
  const auto vec_t = sexp(
    al_sym("if"),
    al_sym("__cond__"),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("n"), al_sym("i64"), al_sym("__n__")),
        sexp(
          al_sym("rchunks"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_vec_open"), sexp(nullptr))
        ),
        sexp(al_sym("tot"), al_sym("i64"), int64_t{2}),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("n")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("i"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("rchunks"),
              sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_sp"), al_sym("rchunks"))
            ),
            sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let*"),
          al_sym("__binds__"),
          sexp(
            al_sym("set!"),
            al_sym("rchunks"),
            sexp(al_sym("call"), "rt_b_cons", al_sym("es"), al_sym("rchunks"))
          ),
          sexp(
            al_sym("set!"),
            al_sym("tot"),
            sexp(
              al_sym("+"),
              al_sym("tot"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("es")), int64_t{2})
                ),
                int64_t{8}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("set!"),
        al_sym("rchunks"),
        sexp(
          al_sym("call"),
          "rt_b_cons",
          sexp(al_sym("data"), "rt_d_rparen"),
          al_sym("rchunks")
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w1d_join_rev_chunks",
        al_sym("rchunks"),
        sexp(al_sym("+"), al_sym("tot"), int64_t{1})
      )
    )
  );
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_fmt_inner",
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("w"), int64_t{7}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_nil"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("w"), sexp(al_sym("val->i64"), sexp(al_sym("true")))),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_t"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_b_number_to_string", al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
            sexp(al_sym("tailcall"), "rt_b_number_to_string", al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_w1d_quote_bytes", al_sym("x"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
            sexp(al_sym("tailcall"), "rt_w1d_fmt_sym", al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
            sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_clo_str"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
            sexp(al_sym("tailcall"), "rt_w1d_fmt_list", al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("op_i"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                sexp(
                  al_sym("hdr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_i")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("sub"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
                sexp(al_sym("ret"), sexp(al_sym("call-rt"), "rt_b_f64_to_str", al_sym("x")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
                sexp(al_sym("tailcall"), "rt_w1d_quote_bytes", al_sym("x"), int64_t{1})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fmt_tag_len",
                  sexp(al_sym("data"), "rt_d_fmt_map_pfx"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_i")),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fmt_tag_len",
                  sexp(al_sym("data"), "rt_d_fmt_i64v_pfx"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_i")),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fmt_tag_len",
                  sexp(al_sym("data"), "rt_d_fmt_f64v_pfx"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_i")),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fmt_tag_len",
                  sexp(al_sym("data"), "rt_d_fmt_f32v_pfx"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_i")),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fmt_tag_len",
                  sexp(al_sym("data"), "rt_d_fmt_i32v_pfx"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_i")),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fmt_tag_len",
                  sexp(al_sym("data"), "rt_d_fmt_u8v_pfx"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_i")),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_fmt_fut"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
                sexp(
                  al_sym("tailcall"),
                  "rt_w1d_fmt_tag_len",
                  sexp(al_sym("data"), "rt_d_fmt_eb_pfx"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("op_i")),
                    int64_t{24}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{96}),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_fmt_mb"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{72}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("pv"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("op_i")),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("ns"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_u64_to_str",
                        sexp(al_sym("shr"), al_sym("pv"), int64_t{32})
                      )
                    ),
                    sexp(
                      al_sym("ls"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_w1d_u64_to_str",
                        sexp(al_sym("and"), al_sym("pv"), int64_t{4294967295LL})
                      )
                    ),
                    sexp(
                      al_sym("s1"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_str_append2",
                        sexp(al_sym("data"), "rt_d_fmt_pid_pfx"),
                        al_sym("ns")
                      )
                    ),
                    sexp(
                      al_sym("s2"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_str_append2",
                        al_sym("s1"),
                        sexp(al_sym("data"), "rt_d_fmt_dotch")
                      )
                    ),
                    sexp(
                      al_sym("s3"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_str_append2", al_sym("s2"), al_sym("ls"))
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_str_append2",
                    al_sym("s3"),
                    sexp(al_sym("data"), "rt_d_fmt_gt")
                  )
                )
              ),
              al_sym("__v104__"),
              al_sym("__vraw__")
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_obj_str"))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_b_format_sexp",
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7}),
            int64_t{1}
          ),
          sexp(al_sym("tailcall"), "rt_w1d_fmt_list", al_sym("x"))
        ),
        sexp(al_sym("tailcall"), "rt_w1d_fmt_inner", al_sym("x"))
      ),
      sexp(
        al_sym("routine"),
        "rt_b_str",
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x"))),
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(al_sym("ret"), al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_b_number_to_string", al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
            sexp(al_sym("tailcall"), "rt_b_number_to_string", al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
              sexp(al_sym("=="), al_sym("w"), int64_t{7})
            ),
            sexp(al_sym("tailcall"), "rt_b_symbol_to_string", al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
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
                sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
                sexp(al_sym("tailcall"), "rt_b_slice_to_string", al_sym("x"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
                sexp(al_sym("tailcall"), "rt_b_f64_to_str", al_sym("x"))
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_b_format_sexp", al_sym("x"))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_b_sym",
        sexp(sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tg"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
            sexp(al_sym("ret"), al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(al_sym("tailcall"), "rt_b_string_to_symbol", al_sym("x"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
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
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{5})
                      ),
                      int64_t{0}
                    ),
                    int64_t{248}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{200}),
                sexp(al_sym("tailcall"), "rt_b_slice_to_symbol", al_sym("x"))
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_err_expects_val",
            sexp(al_sym("data"), "rt_d_ef_sym"),
            sexp(al_sym("val->i64"), al_sym("x"))
          )
        )
      )
    ),
    al_list(
      al_cons(al_sym("__v104__"), xa_air_rt_pal_ffi_sub(
        vec_t,
        sexp(
          sexp(al_sym("__cond__"), al_sym("=="), al_sym("sub"), int64_t{104}),
          sexp(
            al_sym("__n__"),
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("op_i")),
            int64_t{8}
          ),
          sexp(
            al_sym("__binds__"),
            sexp(
              al_sym("el"),
              al_sym("val"),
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
              )
            ),
            sexp(
              al_sym("es"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_format_sexp", al_sym("el"))
            )
          )
        )
      )),
      al_cons(al_sym("__vraw__"), xa_air_rt_pal_ffi_sub(
        vec_t,
        sexp(
          sexp(
            al_sym("__cond__"),
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{152})
          ),
          sexp(
            al_sym("__n__"),
            al_sym("shr"),
            sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}), int64_t{8}),
            int64_t{3}
          ),
          sexp(
            al_sym("__binds__"),
            sexp(
              al_sym("oc"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{5})
            ),
            sexp(
              al_sym("el"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("i"), int64_t{0}),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("oc")), int64_t{8}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
                  sexp(
                    al_sym("call"),
                    "rt_f64_box",
                    sexp(
                      al_sym("loadx"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("oc")),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("call"),
                    "rt_w1d_i64_to_val",
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("oc")),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{8}
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("es"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_format_sexp", al_sym("el"))
            )
          )
        )
      ))
    )
  );
}

/// Part 19 of the Group G polymorphic routine bundle: frameless strbuf copy/clear/to-str and sandboxed byte-eq helpers.
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_19() {
  return xa_air_rt_pal_ffi_sub(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_w1d_eq_bytes_sb",
        sexp(
          sexp(al_sym("b1"), al_sym("i64")),
          sexp(al_sym("b2"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("i64")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("call-void"),
          "rt_w1d_sb_charge",
          sexp(al_sym("shr"), al_sym("n"), int64_t{6})
        ),
        sexp(
          al_sym("tailcall"),
          "rt_w1d_eq_bytes_raw",
          al_sym("b1"),
          al_sym("n"),
          al_sym("b2"),
          al_sym("n")
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_strbuf_copy_long",
        sexp(
          sexp(al_sym("sb"), al_sym("val")),
          sexp(al_sym("src_i"), al_sym("i64")),
          sexp(al_sym("dst_i"), al_sym("i64")),
          sexp(al_sym("count"), al_sym("i64")),
          sexp(al_sym("new_n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst_i"))),
            sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src_i")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("count"), int64_t{2048}),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1f_u8_copy_avx",
                  al_sym("dst_i"),
                  al_sym("src_i"),
                  al_sym("count")
                )
              ),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1f_u8_copy_avx",
                  al_sym("dst_i"),
                  al_sym("src_i"),
                  al_sym("count")
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(al_sym("memcpy"), al_sym("dp"), al_sym("sp"), al_sym("count"))
              )
            ),
            al_sym("__simd_c__")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sb"))),
          int64_t{3},
          al_sym("new_n")
        ),
        sexp(al_sym("ret"), al_sym("sb"))
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_strbuf_to_str_slow",
        sexp(sexp(al_sym("sb"), al_sym("val")), sexp(al_sym("n"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_sb_charge",
            sexp(al_sym("+"), int64_t{1}, sexp(al_sym("shr"), al_sym("n"), int64_t{6}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("out"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_str_alloc_any", al_sym("n"))
            ),
            sexp(
              al_sym("dst"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{14})
              )
            ),
            sexp(
              al_sym("src"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("sb")), int64_t{19})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("n"), int64_t{512}),
            sexp(al_sym("memcpy"), al_sym("dst"), al_sym("src"), al_sym("n")),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("n"), int64_t{32}),
              al_sym("__simd_s__"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("n"), int64_t{16}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dst"),
                    int64_t{0},
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("src"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dst"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("src"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{16})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{8}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dst"),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i64"), al_sym("src"), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dst"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{8}),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("src"),
                        sexp(al_sym("-"), al_sym("n"), int64_t{8})
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("n"), int64_t{4}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i32"),
                        al_sym("dst"),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i32"),
                        al_sym("dst"),
                        sexp(al_sym("-"), al_sym("n"), int64_t{4}),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          al_sym("src"),
                          sexp(al_sym("-"), al_sym("n"), int64_t{4})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("n"), int64_t{2}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i16"),
                          al_sym("dst"),
                          int64_t{0},
                          sexp(al_sym("load"), al_sym("i16"), al_sym("src"), int64_t{0})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i8"),
                          al_sym("dst"),
                          sexp(al_sym("-"), al_sym("n"), int64_t{1}),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            al_sym("src"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{1})
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i8"),
                        al_sym("dst"),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i8"), al_sym("src"), int64_t{0})
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("out"))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_str_fill_long",
        sexp(
          sexp(al_sym("dst"), al_sym("i64")),
          sexp(al_sym("src_i"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("dp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), int64_t{16}))
            ),
            sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src_i")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("n"), int64_t{512}),
            sexp(al_sym("memcpy"), al_sym("dp"), al_sym("sp"), al_sym("n")),
            al_sym("__simd_f__")
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{2}))
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_w1d_strbuf_clear_slow",
        sexp(sexp(al_sym("sb"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_w1d_strbuf_writable", al_sym("sb")),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("val->i64"), al_sym("sb"))),
              int64_t{3},
              int64_t{0}
            ),
            sexp(al_sym("ret"), al_sym("sb"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_b_strbuf_clear", al_sym("sb"))
      )
    ),
    al_list(
      al_cons(al_sym("__simd_c__"), xa_air_rt_w1d_simd32_loop(al_sym("dp"), al_sym("sp"), al_sym("count"))),
      al_cons(al_sym("__simd_s__"), xa_air_rt_w1d_simd32_loop(al_sym("dst"), al_sym("src"), al_sym("n"))),
      al_cons(al_sym("__simd_f__"), xa_air_rt_w1d_simd32_loop(al_sym("dp"), al_sym("sp"), al_sym("n")))
    )
  );
}

/// Part 20 of the Group G polymorphic routine bundle: bounded byte scan (`rt_w1d_bounded_scan`, `rt_b_bytes_find_byte_in`)
/// and `rt_w1d_sfind_tail8` (placed here so data_bytes and data_str stay under the 3000 LOC shard cap).
// local
[[nodiscard]] AlVal xa_air_rt_w1d_poly_part_20() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_bounded_scan",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("i64")),
        sexp(al_sym("target"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("or"), al_sym("a"), al_sym("b")), int64_t{7}),
            int64_t{0}
          ),
          sexp(al_sym("tailcall"), "rt_prim_oob_val")
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
            ),
            sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("a"), int64_t{3})),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("b"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hi"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("hi"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("hi"), al_sym("n")),
            sexp(al_sym("set!"), al_sym("hi"), al_sym("n"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("lo"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("lo"), al_sym("hi")),
            sexp(al_sym("set!"), al_sym("lo"), al_sym("hi"))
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
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")), int64_t{6})
              )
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
              sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_find_byte_words",
                al_sym("sp"),
                al_sym("lo"),
                al_sym("hi"),
                al_sym("target")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{1}),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_json_special",
                sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
                al_sym("lo"),
                al_sym("hi")
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_skip_ws_rest",
              sexp(al_sym("+"), al_sym("ws"), int64_t{14}),
              al_sym("lo"),
              al_sym("hi")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_bytes_find_byte_in",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("start"), al_sym("val")),
        sexp(al_sym("end"), al_sym("val")),
        sexp(al_sym("ch"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("start"))),
          sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("end"))),
          sexp(al_sym("wch"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ch")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("or"), sexp(al_sym("xor"), al_sym("ws"), int64_t{2}), al_sym("a")),
                sexp(al_sym("or"), al_sym("b"), al_sym("wch"))
              ),
              int64_t{7}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wch"), int64_t{7}), int64_t{0}),
              sexp(al_sym("tailcall"), "rt_prim_oob_val")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ws"), int64_t{7}), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_str_val")
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("target"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("sar"), al_sym("wch"), int64_t{3}), int64_t{255})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_bounded_scan",
              al_sym("s"),
              al_sym("start"),
              al_sym("end"),
              int64_t{0},
              al_sym("target")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ws")), int64_t{6})
              ),
              sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("a"), int64_t{3})),
              sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("b"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("hi"), al_sym("n")),
                sexp(al_sym("u>"), al_sym("lo"), al_sym("hi"))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("hi"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("hi"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("hi"), al_sym("n")),
                  sexp(al_sym("set!"), al_sym("hi"), al_sym("n"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("lo"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("lo"), al_sym("hi")),
                  sexp(al_sym("set!"), al_sym("lo"), al_sym("hi"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("lo"), al_sym("hi")),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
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
                al_sym("impl"),
                sexp(
                  al_sym("x86-64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("n"), int64_t{16}),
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
                          sexp(al_sym(">="), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")), int64_t{64}),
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
                          al_sym("lo"),
                          al_sym("hi"),
                          al_sym("target")
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("hi")),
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
                                    al_sym("lo")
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
                                  sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("ctz"), al_sym("m0"))),
                                  int64_t{3}
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("+"), al_sym("lo"), int64_t{16})),
                              sexp(al_sym("cap"), al_sym("i64"), sexp(al_sym("+"), al_sym("lo"), int64_t{272}))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">"), al_sym("cap"), al_sym("hi")),
                              sexp(al_sym("set!"), al_sym("cap"), al_sym("hi"))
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
                              sexp(al_sym("=="), al_sym("p"), al_sym("hi")),
                              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<"), sexp(al_sym("-"), al_sym("hi"), al_sym("p")), int64_t{16}),
                              sexp(
                                al_sym("let*"),
                                sexp(
                                  sexp(
                                    al_sym("base"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("select"),
                                      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("p"), int64_t{16}), al_sym("n")),
                                      al_sym("p"),
                                      sexp(al_sym("-"), al_sym("n"), int64_t{16})
                                    )
                                  ),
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
                                            al_sym("base")
                                          ),
                                          al_sym("vt")
                                        )
                                      ),
                                      sexp(al_sym("-"), al_sym("p"), al_sym("base"))
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(al_sym("!="), al_sym("mt"), int64_t{0}),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("idx"),
                                        al_sym("i64"),
                                        sexp(al_sym("+"), al_sym("p"), sexp(al_sym("ctz"), al_sym("mt")))
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(al_sym("<"), al_sym("idx"), al_sym("hi")),
                                      sexp(
                                        al_sym("ret"),
                                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                                      )
                                    )
                                  )
                                ),
                                sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
                              )
                            ),
                            sexp(
                              al_sym("tailcall"),
                              "rt_w1d_find_byte_words",
                              al_sym("sp"),
                              al_sym("p"),
                              al_sym("hi"),
                              al_sym("target")
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("base"),
                            al_sym("i64"),
                            sexp(
                              al_sym("select"),
                              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("n")),
                              al_sym("lo"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{16})
                            )
                          ),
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
                                    al_sym("base")
                                  ),
                                  al_sym("vt")
                                )
                              ),
                              sexp(al_sym("-"), al_sym("lo"), al_sym("base"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("mt"), int64_t{0}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("idx"),
                                al_sym("i64"),
                                sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("ctz"), al_sym("mt")))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<"), al_sym("idx"), al_sym("hi")),
                              sexp(
                                al_sym("ret"),
                                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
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
                  al_sym("portable"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")), int64_t{16}),
                    sexp(
                      al_sym("tailcall"),
                      "rt_w1d_find_byte_words",
                      al_sym("sp"),
                      al_sym("lo"),
                      al_sym("hi"),
                      al_sym("target")
                    )
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("lo"), al_sym("hi")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("lo"))
                    ),
                    al_sym("target")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("lo"), sexp(al_sym("+"), al_sym("lo"), int64_t{1}))
              ),
              sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_sfind_tail8",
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
          sexp(al_sym("ones"), al_sym("i64"), int64_t{72340172838076673LL}),
          sexp(al_sym("highs"), al_sym("i64"), int64_t{-9187201950435737472LL}),
          sexp(
            al_sym("pat0"),
            al_sym("i64"),
            sexp(
              al_sym("*"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("np"), int64_t{0})
              ),
              al_sym("ones")
            )
          ),
          sexp(
            al_sym("x0"),
            al_sym("i64"),
            sexp(
              al_sym("xor"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), al_sym("si")),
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
            al_sym("tailcall"),
            "rt_w1d_sfind_tail",
            al_sym("hp"),
            al_sym("np"),
            sexp(
              al_sym("+"),
              al_sym("si"),
              sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hz0")), int64_t{3})
            ),
            al_sym("lim"),
            al_sym("nlen")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("last8"), al_sym("i64"), sexp(al_sym("-"), al_sym("lim"), int64_t{7})),
            sexp(
              al_sym("y0"),
              al_sym("i64"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("hp"), al_sym("last8")),
                al_sym("pat0")
              )
            ),
            sexp(
              al_sym("hy0"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("-"), al_sym("y0"), al_sym("ones")),
                  sexp(al_sym("xor"), al_sym("y0"), int64_t{-1})
                ),
                al_sym("highs")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hy0"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cand"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    al_sym("last8"),
                    sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hy0")), int64_t{3})
                  )
                ),
                sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("+"), al_sym("si"), int64_t{8}))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1d_sfind_tail",
                al_sym("hp"),
                al_sym("np"),
                sexp(
                  al_sym("select"),
                  sexp(al_sym("<"), al_sym("cand"), al_sym("lo")),
                  al_sym("lo"),
                  al_sym("cand")
                ),
                al_sym("lim"),
                al_sym("nlen")
              )
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), int64_t{-8}))
        )
      )
    )
  );
}

/// Returns Wave 1 Data upgraded polymorphic routines (equal, len, at, put, format-sexp, str, sym)
/// that override M4a core stubs to handle maps, slices, packed vectors, and BigInts.
[[nodiscard]] AlVal xa_air_rt_w1d_poly_routines() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_poly_part_01(),
      xa_air_rt_w1d_poly_part_02(),
      xa_air_rt_w1d_poly_part_03(),
      al_list(xa_air_rt_w1d_has_nan_form()),
      al_list(xa_air_rt_w1d_eq_rec_form()),
      xa_air_rt_w1d_poly_part_04(),
      xa_air_rt_w1d_poly_part_05(),
      xa_air_rt_w1d_poly_part_06(),
      xa_air_rt_w1d_poly_part_07(),
      xa_air_rt_w1d_poly_part_08(),
      xa_air_rt_w1d_poly_part_09(),
      xa_air_rt_w1d_poly_part_12(),
      xa_air_rt_w1d_poly_part_13(),
      xa_air_rt_w1d_poly_part_14(),
      xa_air_rt_w1d_poly_part_15(),
      xa_air_rt_w1d_poly_part_16(),
      xa_air_rt_w1d_poly_part_17(),
      xa_air_rt_w1d_poly_part_18(),
      xa_air_rt_w1d_poly_part_19(),
      xa_air_rt_w1d_poly_part_20()
    )
  );
}

/// The beam result sort kernels shared by f64-beam-sort and the pool walk of f32-beam-search.
[[nodiscard]] AlVal xa_air_rt_w1d_beam_sort() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_pairs_order",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("wh"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pe"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("h"), sexp(al_sym("shl"), al_sym("n"), int64_t{4}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("+"), al_sym("h"), int64_t{16})),
          sexp(al_sym("q"), al_sym("i64"), al_sym("h"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("p"), al_sym("pe")),
            sexp(
              al_sym("f<"),
              sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
              sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{-16})
            )
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym(">="), al_sym("p"), al_sym("pe")),
            sexp(al_sym("=="), al_sym("wh"), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("select"),
              sexp(al_sym(">="), al_sym("p"), al_sym("pe")),
              int64_t{2},
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("h"), int64_t{16})),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("p"), al_sym("pe")),
            sexp(
              al_sym("f<"),
              sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0}),
              sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("q")), int64_t{0})
            ),
            sexp(
              al_sym("or"),
              sexp(al_sym(">="), sexp(al_sym("+"), al_sym("p"), int64_t{16}), al_sym("pe")),
              sexp(
                al_sym("f<"),
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{16}),
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("q")), int64_t{0})
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{32})),
          sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{16}))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("select"),
            sexp(al_sym(">="), al_sym("p"), al_sym("pe")),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_pairs_select",
      sexp(
        sexp(al_sym("h"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pe"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("h"), sexp(al_sym("shl"), al_sym("n"), int64_t{4}))
          ),
          sexp(
            al_sym("pm"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("h"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("select"),
                    sexp(al_sym("<"), al_sym("m"), al_sym("n")),
                    al_sym("m"),
                    al_sym("n")
                  ),
                  int64_t{1}
                ),
                int64_t{4}
              )
            )
          ),
          sexp(al_sym("pt"), al_sym("i64"), sexp(al_sym("+"), al_sym("h"), int64_t{16}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("pt"), al_sym("pe")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("key"),
                al_sym("f64"),
                sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pt")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("pt"), al_sym("pm")),
                sexp(
                  al_sym("f<"),
                  al_sym("key"),
                  sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pm")), int64_t{0})
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("pay"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pt")), int64_t{8})
                  ),
                  sexp(
                    al_sym("pj"),
                    al_sym("i64"),
                    sexp(
                      al_sym("select"),
                      sexp(al_sym("<="), al_sym("pt"), al_sym("pm")),
                      al_sym("pt"),
                      al_sym("pm")
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("pt"), al_sym("pm")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pt")),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pm")), int64_t{0})
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pt")),
                      int64_t{8},
                      sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pm")), int64_t{8})
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("pj"), al_sym("h")),
                    sexp(
                      al_sym("f<"),
                      al_sym("key"),
                      sexp(
                        al_sym("load"),
                        al_sym("f64"),
                        sexp(al_sym("i64->ptr"), al_sym("pj")),
                        int64_t{-16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("pj")),
                    int64_t{0},
                    sexp(
                      al_sym("load"),
                      al_sym("f64"),
                      sexp(al_sym("i64->ptr"), al_sym("pj")),
                      int64_t{-16}
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("f64"),
                    sexp(al_sym("i64->ptr"), al_sym("pj")),
                    int64_t{8},
                    sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pj")), int64_t{-8})
                  ),
                  sexp(al_sym("set!"), al_sym("pj"), sexp(al_sym("-"), al_sym("pj"), int64_t{16}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("pj")),
                  int64_t{0},
                  al_sym("key")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), al_sym("pj")),
                  int64_t{8},
                  al_sym("pay")
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("pj"), al_sym("h")),
                    sexp(
                      al_sym("not"),
                      sexp(
                        al_sym("f<"),
                        sexp(
                          al_sym("load"),
                          al_sym("f64"),
                          sexp(al_sym("i64->ptr"), al_sym("pj")),
                          int64_t{-16}
                        ),
                        al_sym("key")
                      )
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("not"),
                  sexp(
                    al_sym("f<"),
                    sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("pm")), int64_t{0}),
                    al_sym("key")
                  )
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("pt"), sexp(al_sym("+"), al_sym("pt"), int64_t{16}))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_sort_run",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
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
            al_sym("rn0"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{24})
            )
          ),
          sexp(
            al_sym("rn"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("rn0"), int64_t{0}),
                sexp(al_sym("<="), al_sym("rn0"), al_sym("k"))
              ),
              al_sym("rn0"),
              al_sym("k")
            )
          ),
          sexp(
            al_sym("rb"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("b"), int64_t{4}), int64_t{3})
            )
          ),
          sexp(
            al_sym("sel"),
            al_sym("i64"),
            sexp(
              al_sym("select"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("m"), int64_t{0}),
                sexp(al_sym("<="), sexp(al_sym("shl"), al_sym("m"), int64_t{2}), al_sym("k"))
              ),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("o"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1d_pairs_order",
              al_sym("rb"),
              al_sym("rn"),
              sexp(al_sym("-"), int64_t{1}, al_sym("sel"))
            )
          ),
          sexp(
            al_sym("j"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("shr"), al_sym("rn"), int64_t{1}), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("o"), int64_t{2}),
            sexp(al_sym("!="), al_sym("sel"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_w1d_pairs_reverse", al_sym("rb"), al_sym("rn"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("o"), int64_t{2}),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("sel"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_w1d_pairs_select", al_sym("rb"), al_sym("rn"), al_sym("m")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("o"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym(">="), al_sym("j"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_w1d_heap_down_max",
              al_sym("rb"),
              al_sym("rn"),
              al_sym("j"),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("rb")),
                al_sym("j"),
                int64_t{16},
                int64_t{0}
              ),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("rb")),
                al_sym("j"),
                int64_t{16},
                int64_t{8}
              ),
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("-"), al_sym("j"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("rn"), int64_t{1}),
          sexp(
            al_sym("call-void"),
            "rt_w1d_heap_down_max",
            al_sym("rb"),
            al_sym("rn"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("rb")), int64_t{0}),
            sexp(al_sym("load"), al_sym("f64"), sexp(al_sym("i64->ptr"), al_sym("rb")), int64_t{8}),
            sexp(al_sym("-"), al_sym("rn"), int64_t{1})
          )
        ),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Public beam builtins: copying rt_b_* forms and in-place rt_fbip_* forms (unique s in mutable memory).
[[nodiscard]] AlVal xa_air_rt_w1d_beam_pub() {
  return xa_air_rt_w1d_concat(
    al_list(
      xa_air_rt_w1d_beam_pair(
        sexp(al_sym("routine"), "rt_b_f64_beam_reset", "rt_fbip_f64_beam_reset"),
        sexp(
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("beam_v"), al_sym("val")),
          sexp(al_sym("k_v"), al_sym("val")),
          sexp(al_sym("a_v"), al_sym("val"))
        ),
        sexp(al_sym("s"), al_sym("beam_v"), al_sym("k_v"), al_sym("a_v")),
        sexp(
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_w1d_beam_reset_chk",
                al_sym("s"),
                al_sym("beam_v"),
                al_sym("k_v"),
                al_sym("a_v")
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          "rt_w1d_beam_reset_run",
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("beam_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("k_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("a_v")), int64_t{3})
        )
      ),
      xa_air_rt_w1d_beam_pair(
        sexp(al_sym("routine"), "rt_b_f64_beam_merge", "rt_fbip_f64_beam_merge"),
        sexp(
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("ko_v"), al_sym("val")),
          sexp(al_sym("ids"), al_sym("val")),
          sexp(al_sym("io_v"), al_sym("val")),
          sexp(al_sym("cnt_v"), al_sym("val")),
          sexp(al_sym("beam_v"), al_sym("val")),
          sexp(al_sym("skip"), al_sym("val"))
        ),
        sexp(
          al_sym("s"),
          al_sym("ko_v"),
          al_sym("ids"),
          al_sym("io_v"),
          al_sym("cnt_v"),
          al_sym("beam_v"),
          al_sym("skip")
        ),
        sexp(
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_w1d_beam_merge_chk",
                al_sym("s"),
                al_sym("ko_v"),
                al_sym("ids"),
                al_sym("io_v"),
                al_sym("cnt_v"),
                al_sym("beam_v"),
                al_sym("skip")
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          "rt_w1d_beam_merge_run",
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ko_v")), int64_t{3}),
          sexp(al_sym("val->i64"), al_sym("ids")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("io_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("beam_v")), int64_t{3}),
          sexp(al_sym("val->i64"), al_sym("skip"))
        )
      ),
      xa_air_rt_w1d_beam_pair(
        sexp(al_sym("routine"), "rt_b_f64_beam_pop", "rt_fbip_f64_beam_pop"),
        sexp(sexp(al_sym("s"), al_sym("val")), sexp(al_sym("beam_v"), al_sym("val"))),
        sexp(al_sym("s"), al_sym("beam_v")),
        sexp(
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w1d_beam_chk", al_sym("s"), al_sym("beam_v")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          "rt_w1d_beam_pop_run",
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("beam_v")), int64_t{3})
        )
      ),
      xa_air_rt_w1d_beam_pair(
        sexp(al_sym("routine"), "rt_b_f64_beam_sort", "rt_fbip_f64_beam_sort"),
        sexp(
          sexp(al_sym("s"), al_sym("val")),
          sexp(al_sym("beam_v"), al_sym("val")),
          sexp(al_sym("m_v"), al_sym("val"))
        ),
        sexp(al_sym("s"), al_sym("beam_v"), al_sym("m_v")),
        sexp(
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_w1d_beam_chk", al_sym("s"), al_sym("beam_v")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("m_v")), int64_t{7}),
                int64_t{0}
              ),
              sexp(al_sym("<"), sexp(al_sym("val->i64"), al_sym("m_v")), int64_t{0})
            ),
            sexp(al_sym("tailcall"), "rt_prim_oob_val")
          )
        ),
        sexp(
          "rt_w1d_beam_sort_run",
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("beam_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("m_v")), int64_t{3})
        )
      )
    )
  );
}

/// One best-first expansion step over a beam block (visited filter + score + merge + pop) and its builtin forms.
[[nodiscard]] AlVal xa_air_rt_w1d_beam_step() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_step_chk",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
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
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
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
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{-5}),
                int64_t{248}
              ),
              int64_t{184}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_i32v", al_sym("wv")),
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
                  sexp(al_sym("val->i64"), al_sym("off_v")),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("val->i64"), al_sym("cnt_v")),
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
              al_sym("off"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
            ),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3})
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
              al_sym("nv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wv")), int64_t{3})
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
              al_sym("bk"),
              al_sym("i64"),
              sexp(
                al_sym("f64->i64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{0})
              )
            ),
            sexp(
              al_sym("ba"),
              al_sym("i64"),
              sexp(
                al_sym("f64->i64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{16})
              )
            ),
            sexp(
              al_sym("bend"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("b"), int64_t{4}),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("bk"), al_sym("ba")), int64_t{1})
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
              sexp(al_sym("<"), al_sym("off"), int64_t{0}),
              sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
              sexp(al_sym(">"), al_sym("cnt"), int64_t{512}),
              sexp(al_sym(">"), al_sym("off"), al_sym("nv")),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("off"), al_sym("cnt")), al_sym("nv")),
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
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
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
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ip"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{11})
                )
              ),
              sexp(al_sym("nrow"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("nf"), al_sym("rs"))),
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
                      sexp(
                        al_sym("loadx"),
                        al_sym("i32"),
                        al_sym("ip"),
                        sexp(al_sym("+"), al_sym("off"), al_sym("i")),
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
                    sexp(al_sym(">="), al_sym("x"), al_sym("nrow")),
                    sexp(
                      al_sym(">="),
                      al_sym("x"),
                      sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("ns"), al_sym("sl")), int64_t{1})
                    ),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">"), al_sym("nk"), int64_t{0}),
                      sexp(al_sym(">="), al_sym("x"), al_sym("nk"))
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_prim_oob"),
                    sexp(al_sym("ret"), int64_t{-1})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1d_beam_step_run",
      sexp(
        sexp(al_sym("ws"), al_sym("i64")),
        sexp(al_sym("b"), al_sym("i64")),
        sexp(al_sym("wq"), al_sym("i64")),
        sexp(al_sym("wf"), al_sym("i64")),
        sexp(al_sym("rs"), al_sym("i64")),
        sexp(al_sym("wv"), al_sym("i64")),
        sexp(al_sym("off"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("wk"), al_sym("i64")),
        sexp(al_sym("sl"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4096})),
          sexp(al_sym("ids"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{2048})),
          sexp(
            al_sym("vp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("wv"), int64_t{11}),
                sexp(al_sym("shl"), al_sym("off"), int64_t{2})
              )
            )
          ),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ws"), int64_t{11}))
          ),
          sexp(
            al_sym("st"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
                sexp(al_sym("shl"), al_sym("sl"), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("gen"),
            al_sym("i64"),
            sexp(
              al_sym("f64->i64"),
              sexp(
                al_sym("loadx"),
                al_sym("f64"),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("sl"), int64_t{1}),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("g32"), al_sym("i32"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("gen"))),
          sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("x"),
                al_sym("i64"),
                sexp(
                  al_sym("sext"),
                  al_sym("i64"),
                  sexp(al_sym("loadx"), al_sym("i32"), al_sym("vp"), al_sym("i"), int64_t{4}, int64_t{0})
                )
              ),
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
                      sexp(al_sym("loadx"), al_sym("i32"), al_sym("st"), al_sym("x"), int64_t{4}, int64_t{0})
                    ),
                    sexp(al_sym("sext"), al_sym("i64"), al_sym("g32"))
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("i32"),
              al_sym("st"),
              al_sym("x"),
              int64_t{4},
              int64_t{0},
              al_sym("g32")
            ),
            sexp(
              al_sym("storex"),
              al_sym("i32"),
              al_sym("ids"),
              al_sym("w"),
              int64_t{4},
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("x"))
            ),
            sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("+"), al_sym("w"), al_sym("nw")))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_w1d_f32_dots",
              sexp(al_sym("+"), al_sym("wq"), int64_t{11}),
              sexp(al_sym("+"), al_sym("wf"), int64_t{11}),
              al_sym("rs"),
              al_sym("rs"),
              sexp(al_sym("ptr->i64"), al_sym("ids")),
              int64_t{0},
              al_sym("w"),
              sexp(al_sym("ptr->i64"), al_sym("buf"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_w1d_beam_merge_core",
              al_sym("ws"),
              sexp(al_sym("ptr->i64"), al_sym("buf")),
              sexp(al_sym("ptr->i64"), al_sym("ids")),
              int64_t{0},
              al_sym("w"),
              al_sym("b"),
              al_sym("wk")
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("k"),
              al_sym("i64"),
              sexp(
                al_sym("f64->i64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{0})
              )
            ),
            sexp(
              al_sym("cn"),
              al_sym("i64"),
              sexp(
                al_sym("f64->i64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{8})
              )
            ),
            sexp(
              al_sym("rn"),
              al_sym("i64"),
              sexp(
                al_sym("f64->i64"),
                sexp(al_sym("loadx"), al_sym("f64"), al_sym("sp"), al_sym("b"), int64_t{8}, int64_t{24})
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
              al_sym("cp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("+"), al_sym("ws"), int64_t{11}),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("+"), al_sym("b"), int64_t{4}),
                      sexp(al_sym("shl"), al_sym("k"), int64_t{1})
                    ),
                    int64_t{3}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("cn"), int64_t{0}),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("rn"), al_sym("k")),
                sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                sexp(
                  al_sym("f>"),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("cp"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("f64"), al_sym("rp"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("storex"),
              al_sym("f64"),
              al_sym("sp"),
              sexp(al_sym("-"), al_sym("b"), int64_t{1}),
              int64_t{8},
              int64_t{0},
              sexp(al_sym("f"), -1.0)
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("storex"),
                al_sym("f64"),
                al_sym("sp"),
                sexp(al_sym("-"), al_sym("b"), int64_t{1}),
                int64_t{8},
                int64_t{0},
                sexp(al_sym("load"), al_sym("f64"), al_sym("cp"), int64_t{8})
              ),
              sexp(al_sym("call-void"), "rt_w1d_beam_pop_run", al_sym("ws"), al_sym("b"))
            )
          )
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_f32_beam_step",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("skip"), al_sym("val")),
        sexp(al_sym("sl_v"), al_sym("val"))
      ),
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
              "rt_w1d_beam_step_chk",
              al_sym("s"),
              al_sym("b_v"),
              al_sym("q"),
              al_sym("fl"),
              al_sym("rs_v"),
              al_sym("v"),
              al_sym("off_v"),
              al_sym("cnt_v"),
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
            al_sym("call-void"),
            "rt_w1d_beam_step_run",
            sexp(al_sym("val->i64"), al_sym("c")),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
            sexp(al_sym("val->i64"), al_sym("q")),
            sexp(al_sym("val->i64"), al_sym("fl")),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
            sexp(al_sym("val->i64"), al_sym("v")),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3}),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
            sexp(al_sym("val->i64"), al_sym("skip")),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sl_v")), int64_t{3})
          ),
          sexp(al_sym("ret"), al_sym("c"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_f32_beam_step",
      sexp(
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("b_v"), al_sym("val")),
        sexp(al_sym("q"), al_sym("val")),
        sexp(al_sym("fl"), al_sym("val")),
        sexp(al_sym("rs_v"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("off_v"), al_sym("val")),
        sexp(al_sym("cnt_v"), al_sym("val")),
        sexp(al_sym("skip"), al_sym("val")),
        sexp(al_sym("sl_v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1d_f64v_inplace", al_sym("s")), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_b_f32_beam_step",
          al_sym("s"),
          al_sym("b_v"),
          al_sym("q"),
          al_sym("fl"),
          al_sym("rs_v"),
          al_sym("v"),
          al_sym("off_v"),
          al_sym("cnt_v"),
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
              "rt_w1d_beam_step_chk",
              al_sym("s"),
              al_sym("b_v"),
              al_sym("q"),
              al_sym("fl"),
              al_sym("rs_v"),
              al_sym("v"),
              al_sym("off_v"),
              al_sym("cnt_v"),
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
          al_sym("call-void"),
          "rt_w1d_beam_step_run",
          sexp(al_sym("val->i64"), al_sym("s")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("b_v")), int64_t{3}),
          sexp(al_sym("val->i64"), al_sym("q")),
          sexp(al_sym("val->i64"), al_sym("fl")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rs_v")), int64_t{3}),
          sexp(al_sym("val->i64"), al_sym("v")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3}),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("cnt_v")), int64_t{3}),
          sexp(al_sym("val->i64"), al_sym("skip")),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sl_v")), int64_t{3})
        ),
        sexp(al_sym("ret"), al_sym("s"))
      )
    )
  );
}

