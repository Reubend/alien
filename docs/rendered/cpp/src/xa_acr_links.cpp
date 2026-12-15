// [Alien pure view (cpp) | 32 fns, 0 structs | 0 effectful]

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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }

/// Return static AIR (data ...) forms for supervision exit symbols and error diagnostics.
[[nodiscard]] AlVal xa_acr_links_data_forms() {
  return sexp(
    sexp(al_sym("data"), "acr_d_sym_exit", "string", "exit"),
    sexp(al_sym("data"), "acr_d_sym_kill", "string", "kill"),
    sexp(
      al_sym("data"),
      "acr_d_msg_noproc",
      "string",
      "link: target process does not exist\n"
    ),
    sexp(al_sym("data"), "acr_d_msg_killed", "string", "actor exited by signal\n")
  );
}

/// Collect the locked link-list operations that manage peer pins and in-flight nodes.
// local
[[nodiscard]] AlVal xa_acr_links_link_nodes() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_otp_link_has_locked",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("peer"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{176}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
              al_sym("peer")
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_otp_link_remove_locked",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("peer"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{176}
            )
          ),
          sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
                al_sym("peer")
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{176},
                    al_sym("nxt")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("prev")),
                    int64_t{8},
                    al_sym("nxt")
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("cur")),
                sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("peer")),
                sexp(al_sym("ret"), int64_t{1})
              )
            ),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_otp_link_remove_lid_locked",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("lid"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{176}
            )
          ),
          sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              ),
              sexp(
                al_sym("praw"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(al_sym("peer"), al_sym("i64"), sexp(al_sym("and"), al_sym("praw"), int64_t{-2}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("peer"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("peer")),
                      int64_t{0}
                    ),
                    int64_t{4294967295LL}
                  ),
                  al_sym("lid")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("praw"), int64_t{1}), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{2})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{176},
                    al_sym("nxt")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("prev")),
                    int64_t{8},
                    al_sym("nxt")
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("cur")),
                sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("peer")),
                sexp(al_sym("ret"), int64_t{1})
              )
            ),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_otp_link_mark_locked",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("peer"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{176}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
              al_sym("peer")
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{0},
                sexp(al_sym("or"), al_sym("peer"), int64_t{1})
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_otp_link_unmark_locked",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("peer"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{176}
            )
          ),
          sexp(al_sym("prev"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("tag"), al_sym("i64"), sexp(al_sym("or"), al_sym("peer"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
                al_sym("tag")
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{176},
                    al_sym("nxt")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("prev")),
                    int64_t{8},
                    al_sym("nxt")
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("cur")),
                sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("peer")),
                sexp(al_sym("ret"), int64_t{1})
              )
            ),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Collect helpers to force a local exit or deliver a detached exit message.
// local
[[nodiscard]] AlVal xa_acr_links_exit_delivery() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_otp_force_exit",
    sexp(sexp(al_sym("target"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("widx"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("target")),
            int64_t{8}
          )
        )
      ),
      sexp(al_sym("if"), sexp(al_sym("<"), al_sym("widx"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("warr"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("warr"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("target"), int64_t{64})),
            sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("need_wake"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("pushed"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("marked"), al_sym("i64"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("target")),
                int64_t{88}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("target")),
                int64_t{192},
                int64_t{2}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("tc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("target")),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("job"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122984})),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("job"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("child_pid"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("job")),
                              int64_t{120}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("child_pid"), int64_t{1}),
                          sexp(al_sym("sys-void"), al_sym("kill"), al_sym("child_pid"), int64_t{9})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("marked"), int64_t{1}),
              sexp(
                al_sym("set!"),
                al_sym("widx"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("target")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("widx"), int64_t{0}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(
                    al_sym("set!"),
                    al_sym("w"),
                    sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192}))
                  ),
                  sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("widx2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("target")),
                          int64_t{8}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("widx2"), al_sym("widx")),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("target")),
                              int64_t{16}
                            ),
                            int64_t{4}
                          ),
                          sexp(
                            al_sym("let-mv"),
                            sexp(sexp(al_sym("_old_fe"), al_sym("i64")), sexp(al_sym("fe_ok"), al_sym("b1"))),
                            sexp(
                              al_sym("cas"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("target")),
                              int64_t{16},
                              int64_t{4},
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("if"),
                              al_sym("fe_ok"),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("call-void"), "rt_acr_timer_remove_locked", al_sym("w"), al_sym("target")),
                                sexp(al_sym("store"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("target")), int64_t{128}, int64_t{0}),
                                sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("target")),
                                sexp(al_sym("set!"), al_sym("pushed"), int64_t{1}),
                                sexp(al_sym("set!"), al_sym("need_wake"), sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("w")))
                              )
                            )
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
                        sexp(al_sym("break"))
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
                        sexp(al_sym("set!"), al_sym("widx"), al_sym("widx2")),
                        sexp(al_sym("if"), sexp(al_sym("<"), al_sym("widx"), int64_t{0}), sexp(al_sym("break")))
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("need_wake"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("w"), al_sym("need_wake")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("pushed"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("marked"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_reactor_cancel_actor", al_sym("target"))
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_otp_deliver_exit_sym",
    sexp(
      sexp(al_sym("dst_act"), al_sym("i64")),
      sexp(al_sym("raw_pid"), al_sym("i64")),
      sexp(al_sym("kind"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("enc"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_msg_alloc", int64_t{0}))),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("enc"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("enc"), int64_t{24}))
          ),
          sexp(al_sym("plen"), al_sym("i64"), int64_t{33})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{1},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("p"),
          int64_t{2},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{4})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{6},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{101})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{7},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{120})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{105})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{9},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{116})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{10},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{11},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{8})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{12}, al_sym("raw_pid")),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{20},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{21},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("p"),
              int64_t{22},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{6})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{26},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{27},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{28},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{29},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{109})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{30},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{97})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{31},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{108})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{32},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("plen"), int64_t{33})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{3}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("p"),
                int64_t{22},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{6})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{26},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{27},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{28},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{112})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{29},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{30},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{31},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{99})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{32},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("plen"), int64_t{33})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                al_sym("p"),
                int64_t{22},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{5})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{26},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{101})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{27},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{28},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{29},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{30},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
              ),
              sexp(
                al_sym("store"),
                al_sym("i8"),
                al_sym("p"),
                int64_t{31},
                sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("plen"), int64_t{32})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("enc")),
          int64_t{16},
          al_sym("plen")
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<="),
            sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("dst_act"), al_sym("enc"), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc"))
        )
      )
    )
  ));
}

/// Collect local link, unlink, liveness and trap-exit entry points.
// local
[[nodiscard]] AlVal xa_acr_links_link_api() {
  return sexp(sexp(al_sym("routine"), "rt_acr_link", sexp(sexp(al_sym("target_pid_val"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}), sexp(al_sym("let"), sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("target_pid_val")))), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
            int64_t{0}
          ),
          int64_t{248}
        ),
        int64_t{72}
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_not_pid")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("call-void"), "rt_w2p_enter_multicore"), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("self_act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor")),
      sexp(
        al_sym("raw_pid"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("target_pid_val")), int64_t{5})
          ),
          int64_t{8}
        )
      ),
      sexp(
        al_sym("dst_node"),
        al_sym("i64"),
        sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
      ),
      sexp(
        al_sym("dst_local"),
        al_sym("i64"),
        sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
      ),
      sexp(
        al_sym("my_node"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("dst_node"), al_sym("my_node")),
        sexp(al_sym("=="), al_sym("dst_node"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("target"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("target"), al_sym("self_act")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("target"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("n1"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_mon_alloc")),
              sexp(al_sym("n2"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_mon_alloc"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("n1"), int64_t{0}),
                sexp(al_sym("=="), al_sym("n2"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("n1"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("n1"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("n2"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("n2"))
                ),
                sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("self_act"), al_sym("target")),
                    al_sym("self_act"),
                    al_sym("target")
                  )
                ),
                sexp(
                  al_sym("hi"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("self_act"), al_sym("target")),
                    al_sym("target"),
                    al_sym("self_act")
                  )
                ),
                sexp(al_sym("lo_lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("lo"), int64_t{64})),
                sexp(al_sym("hi_lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("hi"), int64_t{64})),
                sexp(al_sym("linked"), al_sym("i64"), int64_t{0})
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lo_lk")),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("hi_lk")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("target")),
                    int64_t{88}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("linked"), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_acr_otp_link_has_locked", al_sym("self_act"), al_sym("target")),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("self_act")),
                        int64_t{208},
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("target")),
                        int64_t{208},
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("n1")),
                        int64_t{0},
                        al_sym("target")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("n1")),
                        int64_t{8},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("self_act")),
                          int64_t{176}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("self_act")),
                        int64_t{176},
                        al_sym("n1")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("n2")),
                        int64_t{0},
                        al_sym("self_act")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("n2")),
                        int64_t{8},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("target")),
                          int64_t{176}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("target")),
                        int64_t{176},
                        al_sym("n2")
                      ),
                      sexp(al_sym("set!"), al_sym("n1"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("n2"), int64_t{0})
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("hi_lk")),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lo_lk")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("n1"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("n1"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("n2"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("n2"))
              ),
              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("linked"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("true")))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("self_act")),
          int64_t{184}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("call-void"),
          "rt_acr_otp_deliver_exit_sym",
          al_sym("self_act"),
          al_sym("raw_pid"),
          int64_t{3}
        ),
        sexp(al_sym("ret"), sexp(al_sym("true")))
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_noproc")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  ))), sexp(
    al_sym("routine"),
    "rt_acr_unlink",
    sexp(sexp(al_sym("target_pid_val"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("target_pid_val")))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            ),
            int64_t{72}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_not_pid")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("self_act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor")),
          sexp(
            al_sym("raw_pid"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("target_pid_val")), int64_t{5})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("dst_node"),
            al_sym("i64"),
            sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
          ),
          sexp(
            al_sym("dst_local"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
          ),
          sexp(
            al_sym("my_node"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("dst_node"), al_sym("my_node")),
            sexp(al_sym("=="), al_sym("dst_node"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("target"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("target"), int64_t{0}),
                sexp(al_sym("!="), al_sym("target"), al_sym("self_act"))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("lo"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("self_act"), al_sym("target")),
                      al_sym("self_act"),
                      al_sym("target")
                    )
                  ),
                  sexp(
                    al_sym("hi"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("self_act"), al_sym("target")),
                      al_sym("target"),
                      al_sym("self_act")
                    )
                  ),
                  sexp(al_sym("lo_lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("lo"), int64_t{64})),
                  sexp(al_sym("hi_lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("hi"), int64_t{64}))
                ),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lo_lk")),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("hi_lk")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("_r1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_otp_link_remove_locked",
                        al_sym("self_act"),
                        al_sym("target")
                      )
                    ),
                    sexp(
                      al_sym("_r2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_otp_link_remove_locked",
                        al_sym("target"),
                        al_sym("self_act")
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("hi_lk")),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lo_lk"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("target"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("target"), al_sym("self_act")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("self_act"), int64_t{64})),
                  sexp(al_sym("st"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
                  sexp(
                    al_sym("set!"),
                    al_sym("st"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_otp_link_remove_lid_locked",
                      al_sym("self_act"),
                      al_sym("dst_local")
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
                  sexp(al_sym("if"), sexp(al_sym("!="), al_sym("st"), int64_t{2}), sexp(al_sym("break"))),
                  sexp(al_sym("sys-void"), al_sym("sched_yield"))
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("true")))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_pid_alive",
    sexp(sexp(al_sym("target_pid_val"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("target_pid_val")))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
                int64_t{0}
              ),
              int64_t{248}
            ),
            int64_t{72}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_not_pid")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("raw_pid"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("dst_node"),
            al_sym("i64"),
            sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
          ),
          sexp(
            al_sym("dst_local"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
          ),
          sexp(
            al_sym("my_node"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("dst_node"), al_sym("my_node")),
            sexp(al_sym("!="), al_sym("dst_node"), int64_t{0})
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("lf"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_tbl_alive_lf", al_sym("dst_local"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("lf"), int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("lf"), int64_t{0}),
                sexp(al_sym("true")),
                sexp(nullptr)
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("target"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("target"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("live"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("target")),
                  int64_t{88}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("live"), int64_t{0}),
                sexp(al_sym("true")),
                sexp(nullptr)
              )
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_trap_exit",
    sexp(sexp(al_sym("flag_val"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("self_act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor")),
        sexp(
          al_sym("new_f"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("flag_val")), int64_t{7}),
            int64_t{0},
            int64_t{1}
          )
        ),
        sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("self_act"), int64_t{64})),
        sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
      sexp(
        al_sym("set!"),
        al_sym("prev"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("self_act")),
          int64_t{184}
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("self_act")),
        int64_t{184},
        al_sym("new_f")
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("prev"), int64_t{0}),
          sexp(al_sym("true")),
          sexp(nullptr)
        )
      )
    )
  ));
}

/// Collect the explicit exit-signal entry point and the reaper propagation hook.
// local
[[nodiscard]] AlVal xa_acr_links_exit_propagation() {
  return sexp(sexp(al_sym("routine"), "rt_acr_exit_signal", sexp(
    sexp(al_sym("target_pid_val"), al_sym("val")),
    sexp(al_sym("reason_val"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}), sexp(al_sym("let"), sexp(sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("target_pid_val")))), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wp"), int64_t{7}), int64_t{5}),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wp"), int64_t{5})),
            int64_t{0}
          ),
          int64_t{248}
        ),
        int64_t{72}
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_not_pid")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("call-void"), "rt_w2p_enter_multicore"), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("pid_keep"), al_sym("val"), al_sym("target_pid_val")),
      sexp(al_sym("reason_keep"), al_sym("val"), al_sym("reason_val")),
      sexp(
        al_sym("kill_sym"),
        al_sym("val"),
        sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_kill"))
      ),
      sexp(
        al_sym("norm_sym"),
        al_sym("val"),
        sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_normal"))
      ),
      sexp(
        al_sym("is_kill"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), al_sym("reason_keep")),
            sexp(al_sym("val->i64"), al_sym("kill_sym"))
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("is_norm"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), al_sym("reason_keep")),
            sexp(al_sym("val->i64"), al_sym("norm_sym"))
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("raw_pid"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pid_keep")), int64_t{5})
          ),
          int64_t{8}
        )
      ),
      sexp(
        al_sym("dst_node"),
        al_sym("i64"),
        sexp(al_sym("shr"), al_sym("raw_pid"), int64_t{32})
      ),
      sexp(
        al_sym("dst_local"),
        al_sym("i64"),
        sexp(al_sym("and"), al_sym("raw_pid"), int64_t{4294967295LL})
      ),
      sexp(
        al_sym("my_node"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("self_act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("dst_node"), al_sym("my_node")),
          sexp(al_sym("!="), al_sym("dst_node"), int64_t{0})
        ),
        sexp(al_sym("ret"), sexp(al_sym("true")))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("target"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("target"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_kill"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("target"), al_sym("self_act")),
                sexp(
                  al_sym(">="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("target")),
                    int64_t{8}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_killed")),
                sexp(al_sym("ret"), sexp(al_sym("true")))
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_otp_force_exit", al_sym("target")),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("trap"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("target")),
                int64_t{184}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("trap"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("is_norm"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("target"), al_sym("self_act")),
                      sexp(
                        al_sym(">="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("target")),
                          int64_t{8}
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_killed")),
                      sexp(al_sym("ret"), sexp(al_sym("true")))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_acr_otp_force_exit", al_sym("target"))
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
              sexp(al_sym("ret"), sexp(al_sym("true")))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("sender_pid"), al_sym("val"), sexp(al_sym("call"), "rt_acr_self")),
            sexp(
              al_sym("exit_sym"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_string_to_symbol", sexp(al_sym("data"), "acr_d_sym_exit"))
            ),
            sexp(
              al_sym("tail1"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("reason_keep"), sexp(nullptr))
            ),
            sexp(
              al_sym("tail2"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("sender_pid"), al_sym("tail1"))
            ),
            sexp(
              al_sym("msg_val"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("exit_sym"), al_sym("tail2"))
            ),
            sexp(
              al_sym("enc"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_wire_encode", al_sym("msg_val"), int64_t{256})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("enc"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dst"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("dst_local"))
                ),
                sexp(al_sym("delivered"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("dst"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("dst")),
                        int64_t{184}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("delivered"),
                      sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("dst"), al_sym("enc"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("is_norm"), int64_t{0}),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("=="), al_sym("dst"), al_sym("self_act")),
                          sexp(
                            al_sym(">="),
                            sexp(al_sym("load-acq"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dst")), int64_t{8}),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc")),
                          sexp(al_sym("set!"), al_sym("enc"), int64_t{0}),
                          sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("dst")),
                          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_killed")),
                          sexp(al_sym("ret"), sexp(al_sym("true")))
                        ),
                        sexp(al_sym("call-void"), "rt_acr_otp_force_exit", al_sym("dst"))
                      )
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("dst"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("enc"), int64_t{0}),
                  sexp(al_sym("<="), al_sym("delivered"), int64_t{0})
                ),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc"))
              )
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        )
      )
    )
  ))), sexp(
    al_sym("routine"),
    "rt_acr_propagate_links",
    sexp(sexp(al_sym("dying_act"), al_sym("i64")), sexp(al_sym("is_err"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("dying_act"), int64_t{64})),
        sexp(al_sym("links"), al_sym("i64"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
      sexp(
        al_sym("set!"),
        al_sym("links"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("dying_act")),
          int64_t{176}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("dying_act")),
        int64_t{176},
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("links"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nid"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("lid"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("dying_act")),
                int64_t{0}
              ),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("raw_pid"),
            al_sym("i64"),
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("nid"), int64_t{32}), al_sym("lid"))
          ),
          sexp(al_sym("cur"), al_sym("i64"), al_sym("links"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("peer"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0}),
                  int64_t{-2}
                )
              ),
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_mon_free", al_sym("cur")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("peer"), int64_t{0}),
                sexp(al_sym("!="), al_sym("peer"), al_sym("dying_act"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("plk"), al_sym("i64"), sexp(al_sym("+"), al_sym("peer"), int64_t{64})),
                  sexp(al_sym("marked"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("palive"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("ptrap"), al_sym("i64"), int64_t{0})
                ),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("plk")),
                sexp(
                  al_sym("set!"),
                  al_sym("marked"),
                  sexp(al_sym("call"), "rt_acr_otp_link_mark_locked", al_sym("peer"), al_sym("dying_act"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("palive"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("peer")),
                    int64_t{88}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("ptrap"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("peer")),
                    int64_t{184}
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("plk")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("marked"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("palive"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("ptrap"), int64_t{0}),
                    sexp(
                      al_sym("call-void"),
                      "rt_acr_otp_deliver_exit_sym",
                      al_sym("peer"),
                      al_sym("raw_pid"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                        int64_t{0},
                        int64_t{1}
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("is_err"), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_acr_otp_force_exit", al_sym("peer"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("marked"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("plk")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("_r"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_acr_otp_link_unmark_locked",
                            al_sym("peer"),
                            al_sym("dying_act")
                          )
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("plk"))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("peer")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        )
      )
    )
  ));
}

/// Collect connection lifecycle and outgoing remote-monitor bookkeeping routines.
// local
[[nodiscard]] AlVal xa_acr_links_remote_monitor_nodes() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_conn_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_conn_fl_lock")),
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_conn_fl_head")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("set!"),
          al_sym("n"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fl")), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("fl")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("n")), int64_t{0})
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("n"),
            sexp(al_sym("call"), "rt_perm_alloc_try", int64_t{48})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("n")))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("np"), int64_t{8}, int64_t{-1}),
            sexp(al_sym("store-rel"), al_sym("i64"), al_sym("np"), int64_t{16}, int64_t{1}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{24}, int64_t{-1}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{32}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{40}, int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_conn_release",
      sexp(sexp(al_sym("conn"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("conn"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("prev"),
            al_sym("i64"),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("conn")),
              int64_t{16},
              int64_t{-1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("prev"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_conn_fl_lock")),
              sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_conn_fl_head"))
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("conn")),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fl")), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fl")),
              int64_t{0},
              al_sym("conn")
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_conn_close",
      sexp(sexp(al_sym("conn"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("conn"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("old_fd"), al_sym("i64"), int64_t{-1})),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("conn")),
        sexp(
          al_sym("set!"),
          al_sym("old_fd"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("conn")),
            int64_t{8}
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("conn")),
          int64_t{8},
          int64_t{-1}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("conn")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("old_fd"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("old_fd"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rmon_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_fl_lock")),
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_fl_head")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("set!"),
          al_sym("n"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fl")), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("fl")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("n")), int64_t{0})
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("n"),
            sexp(al_sym("call"), "rt_perm_alloc_try", int64_t{64})
          )
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rmon_free",
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("n"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_fl_lock")),
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_fl_head"))
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("n")),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fl")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fl")),
          int64_t{0},
          al_sym("n")
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rmon_add",
      sexp(
        sexp(al_sym("ref"), al_sym("i64")),
        sexp(al_sym("watcher_node"), al_sym("i64")),
        sexp(al_sym("watcher_lid"), al_sym("i64")),
        sexp(al_sym("remote_pid"), al_sym("i64")),
        sexp(al_sym("target_node"), al_sym("i64")),
        sexp(al_sym("conn_gen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_rmon_alloc"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_lock")),
            sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_head"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{8},
            al_sym("ref")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{16},
            al_sym("watcher_lid")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{24},
            al_sym("remote_pid")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{32},
            al_sym("target_node")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{40},
            al_sym("conn_gen")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{48},
            al_sym("watcher_node")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{56},
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("hd")),
            int64_t{0},
            al_sym("n")
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rmon_take_node",
      sexp(sexp(al_sym("ref"), al_sym("i64")), sexp(al_sym("req_owner"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_lock")),
          sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_head")),
          sexp(al_sym("node"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
            ),
            sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8}),
                    al_sym("ref")
                  ),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("req_owner"), int64_t{0}),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{16}
                      ),
                      al_sym("req_owner")
                    )
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("hd")),
                      int64_t{0},
                      al_sym("nxt")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("prev")),
                      int64_t{0},
                      al_sym("nxt")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("node"), al_sym("cur")),
                  sexp(al_sym("break"))
                )
              ),
              sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(al_sym("ret"), al_sym("node"))
      )
    )
  );
}

/// Collect the encoding and authenticated delivery routines for remote DOWN messages.
// local
[[nodiscard]] AlVal xa_acr_links_remote_monitor_delivery() {
  return sexp(sexp(al_sym("routine"), "rt_acr_deliver_rmon_down", sexp(
    sexp(al_sym("dst_act"), al_sym("i64")),
    sexp(al_sym("ref"), al_sym("i64")),
    sexp(al_sym("remote_pid"), al_sym("i64")),
    sexp(al_sym("reason_code"), al_sym("i64"))
  ), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(sexp(al_sym("enc"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_msg_alloc", int64_t{0}))), sexp(al_sym("if"), sexp(al_sym("=="), al_sym("enc"), int64_t{0}), sexp(al_sym("ret"))), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("p"),
        al_sym("ptr"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("enc"), int64_t{24}))
      ),
      sexp(al_sym("plen"), al_sym("i64"), int64_t{44})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{0},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{1},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      al_sym("p"),
      int64_t{2},
      sexp(al_sym("trunc"), al_sym("i32"), int64_t{5})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{6},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{58})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{7},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{100})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{8},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{9},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{119})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{10},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{11},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{12},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{1})
    ),
    sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{13}, al_sym("ref")),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{21},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{22},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{8})
    ),
    sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{23}, al_sym("remote_pid")),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{31},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{5})
    ),
    sexp(
      al_sym("store"),
      al_sym("i8"),
      al_sym("p"),
      int64_t{32},
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{4})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("reason_code"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("p"),
          int64_t{33},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{6})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{37},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{38},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{39},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{40},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{109})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{41},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{97})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{42},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{108})
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("p"),
          int64_t{43},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
        ),
        sexp(al_sym("set!"), al_sym("plen"), int64_t{44})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("reason_code"), int64_t{1}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            al_sym("p"),
            int64_t{33},
            sexp(al_sym("trunc"), al_sym("i32"), int64_t{5})
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            int64_t{37},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{101})
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            int64_t{38},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            int64_t{39},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            int64_t{40},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            int64_t{41},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            al_sym("p"),
            int64_t{42},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("plen"), int64_t{43})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("reason_code"), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("p"),
              int64_t{33},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{6})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{37},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{38},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{39},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{112})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{40},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{114})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{41},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{42},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{99})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{43},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("plen"), int64_t{44})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              al_sym("p"),
              int64_t{33},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{13})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{37},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{58})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{38},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{39},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{40},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{99})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{41},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{42},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{43},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{44},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{101})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{45},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{99})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{46},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{116})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{47},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{105})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{48},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{111})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{49},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{110})
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              al_sym("p"),
              int64_t{50},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("plen"), int64_t{51})
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("enc")),
      int64_t{16},
      al_sym("plen")
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("<="),
        sexp(al_sym("call"), "rt_acr_deliver_msg", al_sym("dst_act"), al_sym("enc"), int64_t{0}),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("enc"))
    )
  ))), sexp(
    al_sym("routine"),
    "rt_acr_rmon_handle_down",
    sexp(
      sexp(al_sym("peer_node"), al_sym("i64")),
      sexp(al_sym("conn_gen"), al_sym("i64")),
      sexp(al_sym("ref"), al_sym("i64")),
      sexp(al_sym("remote_pid"), al_sym("i64")),
      sexp(al_sym("reason_code"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<"), al_sym("reason_code"), int64_t{0}),
        sexp(al_sym(">"), al_sym("reason_code"), int64_t{3}),
        sexp(
          al_sym("!="),
          sexp(al_sym("shr"), al_sym("remote_pid"), int64_t{32}),
          al_sym("peer_node")
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_lock")),
        sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_head")),
        sexp(al_sym("wl"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("node"), al_sym("i64"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
          ),
          sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8}),
                  al_sym("ref")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{24}),
                  al_sym("remote_pid")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{32}),
                  al_sym("peer_node")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{40}),
                  al_sym("conn_gen")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("hd")),
                    int64_t{0},
                    al_sym("nxt")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("prev")),
                    int64_t{0},
                    al_sym("nxt")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("wl"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{16})
                ),
                sexp(al_sym("set!"), al_sym("node"), al_sym("cur")),
                sexp(al_sym("break"))
              )
            ),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("node"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_rmon_free", al_sym("node")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("wact"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("wl"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("wact"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_deliver_rmon_down",
                  al_sym("wact"),
                  al_sym("ref"),
                  al_sym("remote_pid"),
                  al_sym("reason_code")
                ),
                sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("wact"))
              )
            )
          )
        )
      )
    )
  ));
}

/// Collect generation-scoped remote-monitor cleanup and incoming watcher allocation.
// local
[[nodiscard]] AlVal xa_acr_links_remote_monitor_cleanup() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_rmon_flush_node_gen",
      sexp(sexp(al_sym("peer_node"), al_sym("i64")), sexp(al_sym("conn_gen"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rmon_head")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_lock")),
          sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_head")),
          sexp(al_sym("detached"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
            ),
            sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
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
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{32}
                    ),
                    al_sym("peer_node")
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cur")),
                      int64_t{40}
                    ),
                    al_sym("conn_gen")
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("hd")),
                      int64_t{0},
                      al_sym("nxt")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("prev")),
                      int64_t{0},
                      al_sym("nxt")
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{0},
                    al_sym("detached")
                  ),
                  sexp(al_sym("set!"), al_sym("detached"), al_sym("cur"))
                ),
                sexp(al_sym("set!"), al_sym("prev"), al_sym("cur"))
              ),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("c"), al_sym("i64"), al_sym("detached"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("c"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{0})
                ),
                sexp(
                  al_sym("ref"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{8})
                ),
                sexp(
                  al_sym("wl"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{16})
                ),
                sexp(
                  al_sym("rp"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{24})
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_rmon_free", al_sym("c")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("wact"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("wl"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("wact"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("call-void"),
                      "rt_acr_deliver_rmon_down",
                      al_sym("wact"),
                      al_sym("ref"),
                      al_sym("rp"),
                      int64_t{3}
                    ),
                    sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("wact"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), al_sym("nxt"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rmon_purge_watcher",
      sexp(sexp(al_sym("watcher_lid"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_lock")),
          sexp(al_sym("hd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rmon_head")),
          sexp(al_sym("detached"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
            ),
            sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{16}
                  ),
                  al_sym("watcher_lid")
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("hd")),
                      int64_t{0},
                      al_sym("nxt")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("prev")),
                      int64_t{0},
                      al_sym("nxt")
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{0},
                    al_sym("detached")
                  ),
                  sexp(al_sym("set!"), al_sym("detached"), al_sym("cur"))
                ),
                sexp(al_sym("set!"), al_sym("prev"), al_sym("cur"))
              ),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("c"), al_sym("i64"), al_sym("detached"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("c"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("c"))),
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{0})
                ),
                sexp(
                  al_sym("ref"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
                ),
                sexp(
                  al_sym("rp"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{24})
                ),
                sexp(
                  al_sym("tn"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{32})
                ),
                sexp(
                  al_sym("cgen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{40})
                ),
                sexp(
                  al_sym("wn"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{48})
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_rmon_free", al_sym("c")),
              sexp(
                al_sym("call-void"),
                "rt_acr_node_send_demon_async",
                al_sym("rp"),
                al_sym("tn"),
                al_sym("wn"),
                al_sym("watcher_lid"),
                al_sym("ref"),
                al_sym("cgen")
              ),
              sexp(al_sym("set!"), al_sym("c"), al_sym("nxt"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rwatch_alloc",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_fl_lock")),
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_fl_head")),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("set!"),
          al_sym("n"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fl")), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("fl")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("n")), int64_t{0})
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("n"),
            sexp(al_sym("call"), "rt_perm_alloc_try", int64_t{64})
          )
        ),
        sexp(al_sym("ret"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_rwatch_free",
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("n"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_fl_lock")),
          sexp(al_sym("fl"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_fl_head"))
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("n")),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fl")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("fl")),
          int64_t{0},
          al_sym("n")
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      )
    )
  );
}

/// Collect the operations that attach, remove and purge incoming watchers.
// local
[[nodiscard]] AlVal xa_acr_links_remote_watcher_registry() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_rwatch_attach",
    sexp(
      sexp(al_sym("target_lid"), al_sym("i64")),
      sexp(al_sym("remote_pid"), al_sym("i64")),
      sexp(al_sym("watcher_node"), al_sym("i64")),
      sexp(al_sym("watcher_lid"), al_sym("i64")),
      sexp(al_sym("ref"), al_sym("i64")),
      sexp(al_sym("conn"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("conn"), int64_t{0}),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("target"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_tbl_lookup", al_sym("target_lid"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("target"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rn"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_rwatch_alloc"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rn"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("target"), int64_t{64})),
            sexp(al_sym("status"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rn")),
            int64_t{8},
            al_sym("target_lid")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rn")),
            int64_t{16},
            al_sym("remote_pid")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rn")),
            int64_t{24},
            al_sym("watcher_node")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rn")),
            int64_t{32},
            al_sym("watcher_lid")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rn")),
            int64_t{40},
            al_sym("ref")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rn")),
            int64_t{48},
            al_sym("conn")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("rn")),
            int64_t{56},
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("target")),
                int64_t{88}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("rlk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_lock")),
                sexp(al_sym("rhd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_head")),
                sexp(al_sym("dup"), al_sym("i64"), int64_t{0})
              ),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("rlk")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cur"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rhd")), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{24}),
                          al_sym("watcher_node")
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{32}),
                          al_sym("watcher_lid")
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{40}),
                          al_sym("ref")
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("dup"), int64_t{1}),
                        sexp(al_sym("break"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("cur"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("dup"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("status"), int64_t{2}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("gcnt"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rwatch_cnt")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("ccnt"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("conn")),
                        int64_t{32}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym(">="), al_sym("ccnt"), int64_t{4096}),
                      sexp(al_sym(">="), al_sym("gcnt"), int64_t{16384})
                    ),
                    sexp(al_sym("set!"), al_sym("status"), int64_t{-1}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("conn")),
                        int64_t{16},
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("conn")),
                        int64_t{32},
                        sexp(al_sym("+"), al_sym("ccnt"), int64_t{1})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("rn")),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rhd")), int64_t{0})
                      ),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("rhd")),
                        int64_t{0},
                        al_sym("rn")
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rwatch_cnt")),
                        int64_t{0},
                        int64_t{1}
                      ),
                      sexp(al_sym("set!"), al_sym("status"), int64_t{1})
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("rlk"))
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("mlk")),
          sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("target")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("status"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_acr_rwatch_free", al_sym("rn"))
          ),
          sexp(al_sym("ret"), al_sym("status"))
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_rwatch_remove",
    sexp(
      sexp(al_sym("conn"), al_sym("i64")),
      sexp(al_sym("target_lid"), al_sym("i64")),
      sexp(al_sym("watcher_node"), al_sym("i64")),
      sexp(al_sym("watcher_lid"), al_sym("i64")),
      sexp(al_sym("ref"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("conn"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rwatch_cnt")),
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("rlk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_lock")),
        sexp(al_sym("rhd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_head")),
        sexp(al_sym("found"), al_sym("i64"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("rlk")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rhd")), int64_t{0})
          ),
          sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cur")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{48}),
                  al_sym("conn")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8}),
                  al_sym("target_lid")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{24}),
                  al_sym("watcher_node")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{32}),
                  al_sym("watcher_lid")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{40}),
                  al_sym("ref")
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("rhd")),
                    int64_t{0},
                    al_sym("nxt")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("prev")),
                    int64_t{0},
                    al_sym("nxt")
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("conn")),
                  int64_t{32},
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("conn")),
                      int64_t{32}
                    ),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rwatch_cnt")),
                  int64_t{0},
                  int64_t{-1}
                ),
                sexp(al_sym("set!"), al_sym("found"), al_sym("cur")),
                sexp(al_sym("break"))
              )
            ),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("cur")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("rlk")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("found"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_rwatch_free", al_sym("found")),
          sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("conn"))
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_rwatch_purge_conn",
    sexp(sexp(al_sym("conn"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("conn"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rwatch_cnt")),
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("rlk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_lock")),
        sexp(al_sym("rhd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_head")),
        sexp(al_sym("detached"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("removed"), al_sym("i64"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("rlk")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rhd")), int64_t{0})
          ),
          sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{48}
                ),
                al_sym("conn")
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("rhd")),
                    int64_t{0},
                    al_sym("nxt")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("prev")),
                    int64_t{0},
                    al_sym("nxt")
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur")),
                  int64_t{0},
                  al_sym("detached")
                ),
                sexp(al_sym("set!"), al_sym("detached"), al_sym("cur")),
                sexp(
                  al_sym("set!"),
                  al_sym("removed"),
                  sexp(al_sym("+"), al_sym("removed"), int64_t{1})
                )
              ),
              sexp(al_sym("set!"), al_sym("prev"), al_sym("cur"))
            ),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("removed"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("conn")),
            int64_t{32},
            sexp(
              al_sym("-"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("conn")),
                int64_t{32}
              ),
              al_sym("removed")
            )
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rwatch_cnt")),
            int64_t{0},
            sexp(al_sym("-"), int64_t{0}, al_sym("removed"))
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("rlk")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("c"), al_sym("i64"), al_sym("detached"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("c"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{0})
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_rwatch_free", al_sym("c")),
            sexp(al_sym("call-void"), "rt_acr_conn_release", al_sym("conn")),
            sexp(al_sym("set!"), al_sym("c"), al_sym("nxt"))
          )
        )
      )
    )
  ));
}

/// Collect the reaper notification and outgoing demonitor routines.
// local
[[nodiscard]] AlVal xa_acr_links_remote_watch_exit() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_rwatch_on_exit",
      sexp(sexp(al_sym("target_lid"), al_sym("i64")), sexp(al_sym("is_err"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rlk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_lock")),
          sexp(al_sym("rhd"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_rwatch_head")),
          sexp(al_sym("detached"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("removed"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("rlk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rhd")), int64_t{0})
            ),
            sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8}),
                  al_sym("target_lid")
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cn"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cur")),
                        int64_t{48}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("rhd")),
                      int64_t{0},
                      al_sym("nxt")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("prev")),
                      int64_t{0},
                      al_sym("nxt")
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("cn"), int64_t{0}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cn")),
                      int64_t{32},
                      sexp(
                        al_sym("-"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cn")), int64_t{32}),
                        int64_t{1}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{0},
                    al_sym("detached")
                  ),
                  sexp(al_sym("set!"), al_sym("detached"), al_sym("cur")),
                  sexp(
                    al_sym("set!"),
                    al_sym("removed"),
                    sexp(al_sym("+"), al_sym("removed"), int64_t{1})
                  )
                ),
                sexp(al_sym("set!"), al_sym("prev"), al_sym("cur"))
              ),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("removed"), int64_t{0}),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rwatch_cnt")),
            int64_t{0},
            sexp(al_sym("-"), int64_t{0}, al_sym("removed"))
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("rlk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("c"), al_sym("i64"), al_sym("detached")),
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                int64_t{0},
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("c"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{0})
                ),
                sexp(
                  al_sym("rpid"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{16})
                ),
                sexp(
                  al_sym("wl"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{32})
                ),
                sexp(
                  al_sym("ref"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{40})
                ),
                sexp(
                  al_sym("conn"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c")), int64_t{48})
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_rwatch_free", al_sym("c")),
              sexp(
                al_sym("call-void"),
                "rt_acr_node_send_down_async",
                al_sym("conn"),
                al_sym("rpid"),
                al_sym("wl"),
                al_sym("ref"),
                al_sym("rc")
              ),
              sexp(al_sym("set!"), al_sym("c"), al_sym("nxt"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_demonitor",
      sexp(sexp(al_sym("ref_val"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{32}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ref_val")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ref"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("ref"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          ),
          sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("self_act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor")),
              sexp(
                al_sym("my_lid"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("self_act")),
                    int64_t{0}
                  ),
                  int64_t{4294967295LL}
                )
              ),
              sexp(
                al_sym("node"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_rmon_take_node", al_sym("ref"), al_sym("my_lid"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("node"), int64_t{0}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("node"))),
                  sexp(
                    al_sym("rpid"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("np"), int64_t{24})
                  ),
                  sexp(
                    al_sym("tn"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("np"), int64_t{32})
                  ),
                  sexp(
                    al_sym("cgen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("np"), int64_t{40})
                  ),
                  sexp(
                    al_sym("wn"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("np"), int64_t{48})
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_rmon_free", al_sym("node")),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_node_send_demon_async",
                  al_sym("rpid"),
                  al_sym("tn"),
                  al_sym("wn"),
                  al_sym("my_lid"),
                  al_sym("ref"),
                  al_sym("cgen")
                )
              )
            ),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          )
        )
      )
    )
  );
}

/// Emit the per-word delta pack and relative-word recheck routines for template-delta parked images.
[[nodiscard]] AlVal xa_acr_links_dimg_pack() {
  return sexp(sexp(al_sym("routine"), "rt_acr_dimg_pack", sexp(
    sexp(al_sym("p"), al_sym("i64")),
    sexp(al_sym("n"), al_sym("i64")),
    sexp(al_sym("bit0"), al_sym("i64")),
    sexp(al_sym("d"), al_sym("i64")),
    sexp(al_sym("ctx"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("d"), int64_t{0}),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(al_sym("let"), sexp(
    sexp(
      true,
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ctx")),
        int64_t{16}
      )
    ),
    sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("q"), al_sym("i64"), al_sym("d"))
  ), sexp(al_sym("while"), sexp(al_sym("<"), al_sym("i"), al_sym("n")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("bit0"), al_sym("i"))),
      sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("and"), al_sym("idx"), int64_t{63})),
      sexp(al_sym("room"), al_sym("i64"), sexp(al_sym("-"), int64_t{64}, al_sym("sh"))),
      sexp(
        al_sym("take"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), sexp(al_sym("-"), al_sym("n"), al_sym("i")), al_sym("room")),
          sexp(al_sym("-"), al_sym("n"), al_sym("i")),
          al_sym("room")
        )
      ),
      sexp(
        al_sym("msk"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("take"), int64_t{64}),
          sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("take")), int64_t{1}),
          int64_t{-1}
        )
      ),
      sexp(
        al_sym("wo"),
        al_sym("i64"),
        sexp(
          al_sym("+"),
          true,
          sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("idx"), int64_t{6}), int64_t{3})
        )
      ),
      sexp(
        al_sym("rtw"),
        al_sym("i64"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wo")), int64_t{32}),
            al_sym("sh")
          ),
          al_sym("msk")
        )
      ),
      sexp(
        al_sym("raw"),
        al_sym("i64"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wo")), int64_t{80}),
            al_sym("sh")
          ),
          al_sym("msk")
        )
      ),
      sexp(al_sym("mm"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
      sexp(
        al_sym("pp"),
        al_sym("i64"),
        sexp(al_sym("+"), al_sym("p"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
      ),
      sexp(
        al_sym("tp"),
        al_sym("i64"),
        sexp(
          al_sym("+"),
          sexp(al_sym("+"), true, int64_t{176}),
          sexp(al_sym("shl"), al_sym("idx"), int64_t{3})
        )
      ),
      sexp(al_sym("bit"), al_sym("i64"), int64_t{1})
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("take")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pp_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("pp"))),
          sexp(al_sym("tp_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tp")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("pp_p"), int64_t{0}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp_p"), int64_t{0})
                ),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("pp_p"), int64_t{8}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp_p"), int64_t{8})
                )
              ),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("pp_p"), int64_t{16}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp_p"), int64_t{16})
                ),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("pp_p"), int64_t{24}),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tp_p"), int64_t{24})
                )
              )
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp_p"), int64_t{0}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp_p"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("mm"), sexp(al_sym("or"), al_sym("mm"), al_sym("bit")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp_p"), int64_t{8}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp_p"), int64_t{8})
              ),
              sexp(
                al_sym("set!"),
                al_sym("mm"),
                sexp(al_sym("or"), al_sym("mm"), sexp(al_sym("shl"), al_sym("bit"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp_p"), int64_t{16}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp_p"), int64_t{16})
              ),
              sexp(
                al_sym("set!"),
                al_sym("mm"),
                sexp(al_sym("or"), al_sym("mm"), sexp(al_sym("shl"), al_sym("bit"), int64_t{2}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("pp_p"), int64_t{24}),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tp_p"), int64_t{24})
              ),
              sexp(
                al_sym("set!"),
                al_sym("mm"),
                sexp(al_sym("or"), al_sym("mm"), sexp(al_sym("shl"), al_sym("bit"), int64_t{3}))
              )
            )
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("pp"), sexp(al_sym("+"), al_sym("pp"), int64_t{32})),
      sexp(al_sym("set!"), al_sym("tp"), sexp(al_sym("+"), al_sym("tp"), int64_t{32})),
      sexp(al_sym("set!"), al_sym("bit"), sexp(al_sym("shl"), al_sym("bit"), int64_t{4})),
      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("k"), al_sym("take")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pp")), int64_t{0}),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tp")), int64_t{0})
        ),
        sexp(al_sym("set!"), al_sym("mm"), sexp(al_sym("or"), al_sym("mm"), al_sym("bit")))
      ),
      sexp(al_sym("set!"), al_sym("pp"), sexp(al_sym("+"), al_sym("pp"), int64_t{8})),
      sexp(al_sym("set!"), al_sym("tp"), sexp(al_sym("+"), al_sym("tp"), int64_t{8})),
      sexp(al_sym("set!"), al_sym("bit"), sexp(al_sym("shl"), al_sym("bit"), int64_t{1})),
      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("rtw"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("otop"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{24}
            )
          ),
          sexp(
            al_sym("pp0"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("p"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
            )
          ),
          sexp(
            al_sym("tp0"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), true, int64_t{176}),
                sexp(al_sym("shl"), al_sym("idx"), int64_t{3})
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("rtw"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("rk"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("rtw"))),
              sexp(al_sym("rb"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, al_sym("rk")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  al_sym("pp0"),
                  al_sym("rk"),
                  int64_t{8},
                  int64_t{0}
                ),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    al_sym("tp0"),
                    al_sym("rk"),
                    int64_t{8},
                    int64_t{0}
                  ),
                  al_sym("otop")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("mm"),
                sexp(al_sym("and"), al_sym("mm"), sexp(al_sym("xor"), al_sym("rb"), int64_t{-1}))
              ),
              sexp(al_sym("set!"), al_sym("mm"), sexp(al_sym("or"), al_sym("mm"), al_sym("rb")))
            ),
            sexp(
              al_sym("set!"),
              al_sym("rtw"),
              sexp(al_sym("and"), al_sym("rtw"), sexp(al_sym("-"), al_sym("rtw"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("raw"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ctx")),
              int64_t{32}
            )
          ),
          sexp(
            al_sym("pp0"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("p"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
            )
          ),
          sexp(
            al_sym("tp0"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), true, int64_t{176}),
                sexp(al_sym("shl"), al_sym("idx"), int64_t{3})
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("raw"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("rk"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("raw"))),
              sexp(al_sym("rb"), al_sym("i64"), sexp(al_sym("shl"), int64_t{1}, al_sym("rk")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  al_sym("pp0"),
                  al_sym("rk"),
                  int64_t{8},
                  int64_t{0}
                ),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    al_sym("tp0"),
                    al_sym("rk"),
                    int64_t{8},
                    int64_t{0}
                  ),
                  al_sym("act")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("mm"),
                sexp(al_sym("and"), al_sym("mm"), sexp(al_sym("xor"), al_sym("rb"), int64_t{-1}))
              ),
              sexp(al_sym("set!"), al_sym("mm"), sexp(al_sym("or"), al_sym("mm"), al_sym("rb")))
            ),
            sexp(
              al_sym("set!"),
              al_sym("raw"),
              sexp(al_sym("and"), al_sym("raw"), sexp(al_sym("-"), al_sym("raw"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("mm"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ctx")), int64_t{0}),
                sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("idx"), int64_t{6}), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("lim"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ctx")), int64_t{8})
          ),
          sexp(
            al_sym("pp0"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("p"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("bp"),
          int64_t{0},
          sexp(
            al_sym("or"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{0}),
            sexp(al_sym("shl"), al_sym("mm"), al_sym("sh"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("mm"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("q"), int64_t{8}), al_sym("lim")),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("q")),
            int64_t{0},
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              al_sym("pp0"),
              sexp(al_sym("ctz"), al_sym("mm")),
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{8})),
          sexp(
            al_sym("set!"),
            al_sym("mm"),
            sexp(al_sym("and"), al_sym("mm"), sexp(al_sym("-"), al_sym("mm"), int64_t{1}))
          )
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("take")))
  )), sexp(al_sym("ret"), al_sym("q")))));
}

/// Emit the per-word delta unpack and whole-image trial pack for template-delta parked images.
[[nodiscard]] AlVal xa_acr_links_dimg_unpack() {
  return sexp(sexp(al_sym("routine"), "rt_acr_dimg_unpack", sexp(
    sexp(al_sym("p"), al_sym("i64")),
    sexp(al_sym("n"), al_sym("i64")),
    sexp(al_sym("bit0"), al_sym("i64")),
    sexp(al_sym("q0"), al_sym("i64")),
    sexp(al_sym("ctx"), al_sym("i64")),
    sexp(al_sym("skipz"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(
      true,
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ctx")),
        int64_t{16}
      )
    ),
    sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("q"), al_sym("i64"), al_sym("q0"))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("skipz"), int64_t{0}),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("n"), int64_t{16}),
      sexp(
        al_sym("memcpy"),
        sexp(al_sym("i64->ptr"), al_sym("p")),
        sexp(
          al_sym("i64->ptr"),
          sexp(
            al_sym("+"),
            sexp(al_sym("+"), true, int64_t{176}),
            sexp(al_sym("shl"), al_sym("bit0"), int64_t{3})
          )
        ),
        sexp(al_sym("shl"), al_sym("n"), int64_t{3})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dst"), al_sym("i64"), al_sym("p")),
          sexp(
            al_sym("src"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), true, int64_t{176}),
              sexp(al_sym("shl"), al_sym("bit0"), int64_t{3})
            )
          ),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("n"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("rem"), int64_t{4}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
              sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("src")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              int64_t{8},
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              int64_t{24},
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
            )
          ),
          sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("+"), al_sym("dst"), int64_t{32})),
          sexp(al_sym("set!"), al_sym("src"), sexp(al_sym("+"), al_sym("src"), int64_t{32})),
          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{4}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("dst")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("src")), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("dst"), sexp(al_sym("+"), al_sym("dst"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("src"), sexp(al_sym("+"), al_sym("src"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
        )
      )
    )
  ), sexp(
    al_sym("while"),
    sexp(al_sym("<"), al_sym("i"), al_sym("n")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("+"), al_sym("bit0"), al_sym("i"))),
        sexp(al_sym("sh"), al_sym("i64"), sexp(al_sym("and"), al_sym("idx"), int64_t{63})),
        sexp(al_sym("room"), al_sym("i64"), sexp(al_sym("-"), int64_t{64}, al_sym("sh"))),
        sexp(
          al_sym("take"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), sexp(al_sym("-"), al_sym("n"), al_sym("i")), al_sym("room")),
            sexp(al_sym("-"), al_sym("n"), al_sym("i")),
            al_sym("room")
          )
        ),
        sexp(
          al_sym("msk"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("take"), int64_t{64}),
            sexp(al_sym("-"), sexp(al_sym("shl"), int64_t{1}, al_sym("take")), int64_t{1}),
            int64_t{-1}
          )
        ),
        sexp(
          al_sym("widx"),
          al_sym("i64"),
          sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("idx"), int64_t{6}), int64_t{3})
        ),
        sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("+"), true, al_sym("widx"))),
        sexp(
          al_sym("bw"),
          al_sym("i64"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ctx")), int64_t{0}),
                    al_sym("widx")
                  )
                ),
                int64_t{0}
              ),
              al_sym("sh")
            ),
            al_sym("msk")
          )
        ),
        sexp(al_sym("nbw"), al_sym("i64"), sexp(al_sym("xor"), al_sym("bw"), int64_t{-1})),
        sexp(
          al_sym("rtw"),
          al_sym("i64"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wo")), int64_t{32}),
                al_sym("sh")
              ),
              al_sym("msk")
            ),
            al_sym("nbw")
          )
        ),
        sexp(
          al_sym("raw"),
          al_sym("i64"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("shr"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("wo")), int64_t{80}),
                al_sym("sh")
              ),
              al_sym("msk")
            ),
            al_sym("nbw")
          )
        ),
        sexp(
          al_sym("pp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("p"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("tp"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), true, int64_t{176}),
              sexp(al_sym("shl"), al_sym("idx"), int64_t{3})
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("skipz"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nzw"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("wo")),
                      int64_t{128}
                    ),
                    al_sym("sh")
                  ),
                  al_sym("msk")
                ),
                al_sym("nbw")
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("nzw"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("nzw")))),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("pp"),
                al_sym("k"),
                int64_t{8},
                int64_t{0},
                sexp(al_sym("loadx"), al_sym("i64"), al_sym("tp"), al_sym("k"), int64_t{8}, int64_t{0})
              ),
              sexp(
                al_sym("set!"),
                al_sym("nzw"),
                sexp(al_sym("and"), al_sym("nzw"), sexp(al_sym("-"), al_sym("nzw"), int64_t{1}))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("or"), sexp(al_sym("or"), al_sym("rtw"), al_sym("raw")), al_sym("bw")),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rtw"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("otop"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx")),
                    int64_t{24}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("!="), al_sym("rtw"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("rtw")))),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    al_sym("pp"),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("loadx"), al_sym("i64"), al_sym("tp"), al_sym("k"), int64_t{8}, int64_t{0}),
                      al_sym("otop")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("rtw"),
                    sexp(al_sym("and"), al_sym("rtw"), sexp(al_sym("-"), al_sym("rtw"), int64_t{1}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("raw"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("act"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ctx")),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("!="), al_sym("raw"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("raw")))),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    al_sym("pp"),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0},
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("loadx"), al_sym("i64"), al_sym("tp"), al_sym("k"), int64_t{8}, int64_t{0}),
                      al_sym("act")
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("raw"),
                    sexp(al_sym("and"), al_sym("raw"), sexp(al_sym("-"), al_sym("raw"), int64_t{1}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("bw"), int64_t{0}),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              al_sym("pp"),
              sexp(al_sym("ctz"), al_sym("bw")),
              int64_t{8},
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("q")), int64_t{0})
            ),
            sexp(al_sym("set!"), al_sym("q"), sexp(al_sym("+"), al_sym("q"), int64_t{8})),
            sexp(
              al_sym("set!"),
              al_sym("bw"),
              sexp(al_sym("and"), al_sym("bw"), sexp(al_sym("-"), al_sym("bw"), int64_t{1}))
            )
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), al_sym("take")))
    )
  ), sexp(al_sym("ret"), al_sym("q")))), sexp(
    al_sym("routine"),
    "rt_acr_dimg_try",
    sexp(
      sexp(true, al_sym("i64")),
      sexp(al_sym("tc"), al_sym("i64")),
      sexp(al_sym("srsp"), al_sym("i64")),
      sexp(al_sym("used"), al_sym("i64")),
      sexp(al_sym("bm"), al_sym("i64")),
      sexp(al_sym("nbw"), al_sym("i64")),
      sexp(al_sym("lim"), al_sym("i64")),
      sexp(al_sym("otop"), al_sym("i64")),
      sexp(al_sym("act"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("memset"),
      sexp(al_sym("i64->ptr"), al_sym("bm")),
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
      sexp(al_sym("shl"), al_sym("nbw"), int64_t{3})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ctx"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{40}))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ctx")),
        int64_t{0},
        al_sym("bm")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ctx")),
        int64_t{8},
        al_sym("lim")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ctx")),
        int64_t{16},
        true
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ctx")),
        int64_t{24},
        al_sym("otop")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ctx")),
        int64_t{32},
        al_sym("act")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("q0"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_dimg_pack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{122880}),
              int64_t{14},
              int64_t{0},
              sexp(al_sym("+"), al_sym("bm"), sexp(al_sym("shl"), al_sym("nbw"), int64_t{3})),
              al_sym("ctx")
            )
          ),
          sexp(
            al_sym("q1"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_dimg_pack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{8}),
              int64_t{63},
              int64_t{14},
              al_sym("q0"),
              al_sym("ctx")
            )
          ),
          sexp(
            al_sym("q2"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_dimg_pack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{63392}),
              int64_t{4},
              int64_t{77},
              al_sym("q1"),
              al_sym("ctx")
            )
          ),
          sexp(
            al_sym("q3"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_dimg_pack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{65472}),
              int64_t{8},
              int64_t{81},
              al_sym("q2"),
              al_sym("ctx")
            )
          ),
          sexp(
            al_sym("q4"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_dimg_pack",
              sexp(al_sym("+"), al_sym("tc"), int64_t{69632}),
              int64_t{21},
              int64_t{89},
              al_sym("q3"),
              al_sym("ctx")
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("call"),
            "rt_acr_dimg_pack",
            al_sym("srsp"),
            sexp(al_sym("shr"), al_sym("used"), int64_t{3}),
            int64_t{110},
            al_sym("q4"),
            al_sym("ctx")
          )
        )
      )
    )
  ));
}

/// Emit the lock-free fan-in lane of native main's mailbox: green senders on workers push single immediate words onto
/// a Treiber stack instead of contending for main's mailbox lock. Every locked delivery to main first spills the lane
/// into the queue, and main takes the lane under its lock only once the queue is empty. The head word packs the
/// newest node with the lane depth in bits 48..63; nodes are 16 bytes (+0 next, +8 word) from worker magazines
/// (sched TC+127696) refilled from the worker return batch (slot+8) or the shared free stack acr_mlane_free.
[[nodiscard]] AlVal xa_acr_links_mlane() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_mlane_node",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("mw"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                int64_t{127696}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("slot"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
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
            sexp(al_sym("=="), al_sym("h"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("h"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("h"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slot")),
                    int64_t{8},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slot")),
                    int64_t{16},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slot")),
                    int64_t{24},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("xchg"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_mlane_free")),
                    int64_t{0},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("h"), int64_t{0}),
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
                        int64_t{65536},
                        int64_t{3},
                        int64_t{34},
                        int64_t{-1},
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("i"), al_sym("i64"), int64_t{1})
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
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), int64_t{4096}),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("m"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                      ),
                      int64_t{0},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("i"), int64_t{4095}),
                        sexp(
                          al_sym("+"),
                          al_sym("m"),
                          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("i"), int64_t{1}), int64_t{4})
                        ),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("m")),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("m"), int64_t{16})
                  ),
                  sexp(al_sym("set!"), al_sym("h"), al_sym("m"))
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("h")), int64_t{0})
          ),
          sexp(al_sym("ret"), al_sym("h"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mlane_free_chain",
      sexp(sexp(al_sym("first"), al_sym("i64")), sexp(al_sym("last"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_mlane_free")),
          sexp(al_sym("done"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("done"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("old"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("fp")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("last")),
              int64_t{0},
              al_sym("old")
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("_seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{0},
                al_sym("old"),
                al_sym("first")
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("set!"), al_sym("done"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_mlane_push",
      sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("word"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("impl"), sexp(al_sym("acr-lib"), sexp(al_sym("ret"), int64_t{0}))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_seed")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("mcap"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_max_mbox")),
              int64_t{0}
            )
          ),
          sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_mlane_head")),
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("mcap"), int64_t{65536}),
            sexp(
              al_sym(">="),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("shr"), al_sym("h"), int64_t{48}),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{168}
                    )
                  ),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{224}
                  )
                ),
                int64_t{8192}
              ),
              al_sym("mcap")
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), sexp(al_sym("shr"), al_sym("h"), int64_t{48}), int64_t{64}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("mlk")),
                  int64_t{0},
                  int64_t{1}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sr"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_mlane_spill_locked", al_sym("act"))
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("mlk")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("sr"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{0})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("h"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("hp")),
                    int64_t{0}
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), sexp(al_sym("shr"), al_sym("h"), int64_t{48}), int64_t{4096}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_mlane_node")),
            sexp(al_sym("done"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{8},
            al_sym("word")
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), al_sym("done"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("n")),
              int64_t{0},
              sexp(al_sym("and"), al_sym("h"), int64_t{281474976710655LL})
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("hp")),
                int64_t{0},
                al_sym("h"),
                sexp(
                  al_sym("or"),
                  al_sym("n"),
                  sexp(
                    al_sym("shl"),
                    sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("h"), int64_t{48}), int64_t{1}),
                    int64_t{48}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                al_sym("ok"),
                sexp(al_sym("set!"), al_sym("done"), int64_t{1}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("h"), al_sym("seen")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), sexp(al_sym("shr"), al_sym("h"), int64_t{48}), int64_t{4096}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("slot"),
                          al_sym("i64"),
                          sexp(al_sym("call"), "rt_acr_mag_slot", int64_t{127696})
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("n")),
                        int64_t{0},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("slot")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("slot")),
                        int64_t{0},
                        al_sym("n")
                      ),
                      sexp(al_sym("ret"), int64_t{0})
                    )
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("h"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{120}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("xadd"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{152},
                int64_t{1}
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                sexp(al_sym("+"), al_sym("act"), int64_t{152}),
                int64_t{129},
                int64_t{1},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_wake_stats")),
                int64_t{0}
              ),
              int64_t{1}
            ),
            sexp(al_sym("call-void"), "rt_acr_wake_stat_k", int64_t{6})
          ),
          sexp(al_sym("ret"), int64_t{1})
        )
      )
    )
  );
}

/// Emit lock-free per-green-actor immediate fan-in lane (act+152) and worker return-batch helpers.
// local
[[nodiscard]] AlVal xa_acr_links_glane_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_mlane_ret_one",
    sexp(sexp(al_sym("node"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("mw"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("slot"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
              int64_t{127696}
            ),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("slot"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_mlane_free_chain", al_sym("node"), al_sym("node")),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("hd"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{24}
              ),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("node")),
          int64_t{0},
          al_sym("hd")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("slot")),
          int64_t{8},
          al_sym("node")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("hd"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{16},
            al_sym("node")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("cnt"), int64_t{256}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("tl"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{8},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{24},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_mlane_free_chain", al_sym("node"), al_sym("tl"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{24},
            al_sym("cnt")
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_mlane_free_list",
    sexp(sexp(al_sym("first"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("if"), sexp(al_sym("=="), al_sym("first"), int64_t{0}), sexp(al_sym("ret"))),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("p"), al_sym("i64"), al_sym("first")),
        sexp(al_sym("last"), al_sym("i64"), al_sym("first"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("!="), al_sym("p"), int64_t{0}),
        sexp(al_sym("set!"), al_sym("last"), al_sym("p")),
        sexp(
          al_sym("set!"),
          al_sym("p"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
        )
      ),
      sexp(al_sym("call-void"), "rt_acr_mlane_free_chain", al_sym("first"), al_sym("last"))
    )
  ), sexp(al_sym("routine"), "rt_acr_glane_wake", sexp(sexp(al_sym("act"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64})),
      sexp(
        al_sym("warr"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("cur_w"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("w"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("need_wake"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("wake_peer"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("xchg"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("mlk")),
          int64_t{0},
          int64_t{1}
        ),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("mlk"))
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
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{88}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{16}
          ),
          int64_t{4}
        ),
        sexp(al_sym("!="), al_sym("warr"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("widx"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("widx"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{128}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{144}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{16}
              ),
              int64_t{4}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_seed")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tw"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192}))
              ),
              sexp(
                al_sym("tstc"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("tw")),
                  int64_t{48}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("tstc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{16},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{128},
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ir"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_acr_inbox_push", al_sym("tw"), al_sym("act"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("mlk")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_inbox_wake", al_sym("tw"), al_sym("ir")),
                  sexp(al_sym("ret"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("widx"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("w"),
            sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{0},
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("widx2"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("widx2"), al_sym("widx")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{16}
                    ),
                    int64_t{4}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{144}
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("call-void"), "rt_acr_timer_remove_locked", al_sym("w"), al_sym("act"))
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{16},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{128},
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act")),
                    sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{1}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("w"), al_sym("cur_w")),
                      sexp(
                        al_sym("set!"),
                        al_sym("need_wake"),
                        sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("w"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("widx"), al_sym("widx2"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("mlk")),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("need_wake"), int64_t{0}),
      sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("w"), al_sym("need_wake"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("wake_peer"), int64_t{0}),
        sexp(al_sym("=="), al_sym("need_wake"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
    )
  )), sexp(
    al_sym("routine"),
    "rt_acr_glane_push",
    sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("word"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("impl"), sexp(al_sym("acr-lib"), sexp(al_sym("ret"), int64_t{0}))),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("mcap"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_max_mbox")),
            int64_t{0}
          )
        ),
        sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{152})),
        sexp(
          al_sym("h"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("hp")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("h"), int64_t{1}), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-3})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("h"), int64_t{2}), int64_t{0}),
          sexp(al_sym("<"), al_sym("mcap"), int64_t{65536}),
          sexp(al_sym(">="), sexp(al_sym("shr"), al_sym("h"), int64_t{48}), int64_t{4096})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("dm"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("shr"), al_sym("h"), int64_t{48}),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{168}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), sexp(al_sym("+"), al_sym("dm"), int64_t{12288}), al_sym("mcap")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("plen"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{112}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{224}
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">="),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("dm"), al_sym("plen")), int64_t{8192}),
                al_sym("mcap")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("mw"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("slot"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                int64_t{127696}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("done"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("n")), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("call"), "rt_acr_mlane_node"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("n")),
          int64_t{8},
          al_sym("word")
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), al_sym("done"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("h"), int64_t{3}), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("n")),
                int64_t{0},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{0},
                al_sym("n")
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("h"), int64_t{1}), int64_t{0}),
                  int64_t{-3},
                  int64_t{0}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), sexp(al_sym("shr"), al_sym("h"), int64_t{48}), int64_t{4096}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("n")),
                int64_t{0},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slot")),
                int64_t{0},
                al_sym("n")
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("n")),
            int64_t{0},
            sexp(al_sym("and"), al_sym("h"), int64_t{281474976710652LL})
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(
              al_sym("cas"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0},
              al_sym("h"),
              sexp(
                al_sym("or"),
                sexp(al_sym("or"), al_sym("n"), int64_t{2}),
                sexp(
                  al_sym("shl"),
                  sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("h"), int64_t{48}), int64_t{1}),
                  int64_t{48}
                )
              )
            ),
            sexp(
              al_sym("if"),
              al_sym("ok"),
              sexp(al_sym("set!"), al_sym("done"), int64_t{1}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("spin-hint")),
                sexp(al_sym("set!"), al_sym("h"), al_sym("seen"))
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{16}
            ),
            int64_t{4}
          ),
          sexp(al_sym("call-void"), "rt_acr_glane_wake", al_sym("act"))
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_glane_spill_locked",
    sexp(sexp(al_sym("act"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{152})),
        sexp(
          al_sym("h0"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("hp")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("h0"), int64_t{48}), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("h0"), int64_t{1}), int64_t{0})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c"),
            al_sym("i64"),
            sexp(
              al_sym("xchg"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("hp")),
              int64_t{0},
              int64_t{2}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("shr"), al_sym("c"), int64_t{48}), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rem"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_mlane_append_chain",
                al_sym("act"),
                sexp(
                  al_sym("call"),
                  "rt_acr_mlane_reverse",
                  sexp(al_sym("and"), al_sym("c"), int64_t{281474976710652LL})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("rem"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_mlane_free_list", al_sym("rem")),
              sexp(al_sym("ret"), int64_t{-2})
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  ));
}

/// Emit batched worker local ID allocation and worker send-target cache helpers.
// local
[[nodiscard]] AlVal xa_acr_links_fast_helpers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_alloc_lid",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym(">"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
              int64_t{0}
            ),
            int64_t{256}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_seed")),
              int64_t{0}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("mw"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("slot"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("mw"), int64_t{0}),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("mw")), int64_t{48}),
                  int64_t{127552}
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slot")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("end"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slot")),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("cur"), al_sym("end")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slot")),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("cur"), int64_t{1})
                  ),
                  sexp(al_sym("ret"), al_sym("cur"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ap"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_next_local_id"))
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("g"),
                        al_sym("i64"),
                        sexp(al_sym("load-acq"), al_sym("i64"), al_sym("ap"), int64_t{0})
                      ),
                      sexp(
                        al_sym("base"),
                        al_sym("i64"),
                        sexp(al_sym("if"), sexp(al_sym("<"), al_sym("g"), int64_t{2}), int64_t{2}, al_sym("g"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("base"), int64_t{4294967230LL}),
                      sexp(al_sym("break"))
                    ),
                    sexp(
                      al_sym("let-mv"),
                      sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                      sexp(
                        al_sym("cas"),
                        al_sym("i64"),
                        al_sym("ap"),
                        int64_t{0},
                        al_sym("g"),
                        sexp(al_sym("+"), al_sym("base"), int64_t{64})
                      ),
                      sexp(
                        al_sym("if"),
                        al_sym("ok"),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("slot")),
                            int64_t{0},
                            sexp(al_sym("+"), al_sym("base"), int64_t{1})
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("slot")),
                            int64_t{8},
                            sexp(al_sym("+"), al_sym("base"), int64_t{64})
                          ),
                          sexp(al_sym("ret"), al_sym("base"))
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
      sexp(al_sym("tailcall"), "rt_w2p_alloc_local_id")
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wsc_set",
      sexp(
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("act"), al_sym("i64")),
        sexp(al_sym("lid"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("stc"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
          ),
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127536})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("old"), al_sym("act")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127536})),
          int64_t{0},
          al_sym("act")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127544})),
          int64_t{0},
          al_sym("lid")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("old"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("old"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_wsc_clear",
      sexp(sexp(al_sym("stc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127536})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("old"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127536})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127544})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("old"))
          )
        )
      )
    )
  );
}

/// Emit zero-GC scheduler-side direct park evacuation for small pid/pair-only nurseries (inverse of park_heap_direct).
// local
[[nodiscard]] AlVal xa_acr_links_park_direct() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_nursery_direct_p",
    sexp(
      sexp(al_sym("tc"), al_sym("i64")),
      sexp(al_sym("cns"), al_sym("i64")),
      sexp(al_sym("used"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<"), al_sym("used"), int64_t{0}),
        sexp(al_sym(">"), al_sym("used"), int64_t{128}),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("used"), int64_t{7}), int64_t{0})
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc")))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{40}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{64}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{72}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{96}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{104}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{112}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{128}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{200}),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{272}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{280}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{320}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{400}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{480}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{65496}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{69648}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{69720}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{70056}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{73696}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tp"), int64_t{73704}),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("p"), al_sym("i64"), al_sym("cns")),
        sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("+"), al_sym("cns"), al_sym("used")))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<"), al_sym("p"), al_sym("end")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("h"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("h"), int64_t{4168}),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{16})),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("h"), int64_t{6152}),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{24})),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), al_sym("end")),
          int64_t{1},
          int64_t{0}
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_acr_park_evac_direct", sexp(sexp(al_sym("act"), al_sym("i64")), sexp(al_sym("atc"), al_sym("i64"))), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("stk"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{40}
      )
    ),
    sexp(
      al_sym("ssz"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{48}
      )
    ),
    sexp(
      al_sym("srsp"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{24}
      )
    ),
    sexp(
      al_sym("top"),
      al_sym("i64"),
      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("stk"), al_sym("ssz")), int64_t{2560})
    ),
    sexp(al_sym("cns"), al_sym("i64"), sexp(al_sym("+"), al_sym("top"), int64_t{896})),
    sexp(
      al_sym("nsz"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_bytes")),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("x64"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
        int64_t{1},
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
      sexp(al_sym("=="), al_sym("srsp"), int64_t{0}),
      sexp(al_sym("=="), al_sym("atc"), sexp(al_sym("+"), al_sym("stk"), al_sym("ssz")))
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{16}
        ),
        al_sym("cns")
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{24}
        ),
        sexp(al_sym("+"), al_sym("cns"), al_sym("nsz"))
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{120}
        ),
        sexp(al_sym("+"), al_sym("cns"), al_sym("nsz"))
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{136}
        ),
        int64_t{512}
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{344}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{352}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{360}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{376}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{384}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("atc")),
          int64_t{392}
        ),
        int64_t{0}
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("sv"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("atc"), int64_t{122920})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("u<"), al_sym("sv"), al_sym("srsp")),
        sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("sv"), int64_t{48}), al_sym("top"))
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{0}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{8}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{16}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{24}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{32}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{40}),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("hp_off"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
          int64_t{24},
          int64_t{80}
        )
      ),
      sexp(
        al_sym("saved_hp"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("srsp"), al_sym("hp_off"))),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("hlen"),
        al_sym("i64"),
        sexp(al_sym("-"), al_sym("saved_hp"), al_sym("cns"))
      ),
      sexp(al_sym("stk_u"), al_sym("i64"), sexp(al_sym("-"), al_sym("top"), al_sym("srsp")))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<="), al_sym("stk_u"), int64_t{0}),
        sexp(al_sym(">"), sexp(al_sym("+"), int64_t{96}, al_sym("stk_u")), int64_t{2048}),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("stk_u"), int64_t{7}), int64_t{0})
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("call"),
          "rt_acr_nursery_direct_p",
          al_sym("atc"),
          al_sym("cns"),
          al_sym("hlen")
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("soff"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            int64_t{64},
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("hlen"), int64_t{15}), int64_t{-16})
          )
        ),
        sexp(
          al_sym("hkey"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("stk_u"), int64_t{16}), al_sym("hlen"))
        ),
        sexp(
          al_sym("hc"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_dimg_hint", al_sym("hkey"), int64_t{32})
        ),
        sexp(
          al_sym("cls"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hc"), int64_t{32}),
            al_sym("hc"),
            sexp(
              al_sym("shr"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    al_sym("soff"),
                    sexp(al_sym("call"), "rt_acr_park_snap_bytes", al_sym("atc"))
                  ),
                  al_sym("stk_u")
                ),
                int64_t{1}
              ),
              int64_t{6}
            )
          )
        ),
        sexp(
          al_sym("blk"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("cls"), int64_t{31}),
            sexp(al_sym("call"), "rt_acr_cblk_alloc", al_sym("cls")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("blk"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("hlen"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("hb"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), int64_t{64})),
            sexp(al_sym("delta"), al_sym("i64"), sexp(al_sym("-"), al_sym("hb"), al_sym("cns"))),
            sexp(
              al_sym("rs"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                al_sym("srsp"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                  int64_t{0},
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("fp"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("srsp"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                      int64_t{40},
                      int64_t{0}
                    )
                  )
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("hb")),
            sexp(al_sym("i64->ptr"), al_sym("cns")),
            al_sym("hlen")
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_range",
            al_sym("rs"),
            sexp(
              al_sym("+"),
              al_sym("rs"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
                int64_t{16},
                int64_t{32}
              )
            ),
            al_sym("cns"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("x64"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_acr_rebase_range",
              sexp(al_sym("+"), al_sym("srsp"), int64_t{32}),
              sexp(al_sym("+"), al_sym("srsp"), int64_t{40}),
              al_sym("cns"),
              al_sym("hlen"),
              al_sym("delta")
            )
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("fp"), int64_t{0}),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("fp"), int64_t{7}), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("fp"), int64_t{8})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("n"), int64_t{65536})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_rebase_range",
                  sexp(
                    al_sym("-"),
                    al_sym("fp"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("n"), int64_t{1}), int64_t{3})
                  ),
                  sexp(al_sym("-"), al_sym("fp"), int64_t{8}),
                  al_sym("cns"),
                  al_sym("hlen"),
                  al_sym("delta")
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("fp"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_range",
            sexp(al_sym("+"), al_sym("atc"), int64_t{232}),
            sexp(al_sym("+"), al_sym("atc"), int64_t{264}),
            al_sym("cns"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_range",
            sexp(al_sym("+"), al_sym("atc"), int64_t{65480}),
            sexp(al_sym("+"), al_sym("atc"), int64_t{65488}),
            al_sym("cns"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_range",
            sexp(al_sym("+"), al_sym("atc"), int64_t{69744}),
            sexp(al_sym("+"), al_sym("atc"), int64_t{69800}),
            al_sym("cns"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_rebase_pairs",
            al_sym("hb"),
            sexp(al_sym("+"), al_sym("hb"), al_sym("hlen")),
            al_sym("cns"),
            al_sym("hlen"),
            al_sym("delta")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("srsp"), al_sym("hp_off"))),
            int64_t{0},
            al_sym("cns")
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("blk")),
        int64_t{0},
        al_sym("cls")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("blk")),
        int64_t{8},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("blk")),
        int64_t{16},
        al_sym("hlen")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("blk")),
        int64_t{24},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("blk")),
        int64_t{56},
        sexp(
          al_sym("or"),
          al_sym("hkey"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hc"), int64_t{32}),
            sexp(al_sym("shl"), int64_t{1}, int64_t{40}),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{248},
        al_sym("blk")
      ),
      sexp(al_sym("ret"), al_sym("blk"))
    )
  ))));
}

/// Emit frameless leaf local green immediate delivery and dTLB-clean recv-match stash helpers.
// local
[[nodiscard]] AlVal xa_acr_links_fast_msg() {
  return al_quasiquote(sexp(sexp(
    al_sym("routine"),
    "rt_acr_deliver_imm_wake",
    sexp(
      sexp(al_sym("cur_w"), al_sym("i64")),
      sexp(al_sym("mlk"), al_sym("i64")),
      sexp(al_sym("old_rn"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("old_rn"), int64_t{0}),
      sexp(
        al_sym("progn"),
        al_unquote(xa_acr_cl_push_pub_form(al_sym("cur_w"), al_sym("old_rn"), nullptr)),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("mlk")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("cur_w")),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("cur_w")),
    sexp(al_sym("ret"), int64_t{1})
  ), sexp(
    al_sym("routine"),
    "rt_acr_deliver_imm_fast",
    sexp(
      sexp(al_sym("act"), al_sym("i64")),
      sexp(al_sym("payload"), al_sym("i64")),
      sexp(al_sym("cur_w"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("cur_w"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_glane_any")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_seed")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("<="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_max_mbox")),
            int64_t{0}
          ),
          int64_t{1}
        ),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
            int64_t{80}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cur_w")),
            int64_t{8}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_deliver_msg",
        al_sym("act"),
        al_sym("payload"),
        int64_t{1}
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("cl_em0"), al_sym("i64"), int64_t{0})),
      al_unquote(xa_acr_cl_owner_empty_form(al_sym("cur_w"), al_sym("cl_em0"))),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("cl_em0"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_acr_deliver_msg",
          al_sym("act"),
          al_sym("payload"),
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("mlk"), al_sym("i64"), sexp(al_sym("+"), al_sym("act"), int64_t{64}))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("xchg"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("mlk")),
            int64_t{0},
            int64_t{1}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("tailcall"),
          "rt_acr_deliver_msg",
          al_sym("act"),
          al_sym("payload"),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("btc"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{32}
            )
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
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{88}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{16}
              ),
              int64_t{4}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{168}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{112}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{224}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{144}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{128}
              ),
              int64_t{-2}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{8}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                int64_t{72}
              )
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{152}
              ),
              int64_t{0}
            ),
            sexp(al_sym("=="), al_sym("btc"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{24}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{248}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960})),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mlk")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("tailcall"),
              "rt_acr_deliver_msg",
              al_sym("act"),
              al_sym("payload"),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{16},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960})),
          int64_t{0},
          sexp(al_sym("xor"), al_sym("payload"), int64_t{3})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("old_rn"),
              al_sym("i64"),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                int64_t{80},
                al_sym("act")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("old_rn"), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_acr_deliver_imm_wake",
              al_sym("cur_w"),
              al_sym("mlk"),
              al_sym("old_rn")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("wake_i"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  int64_t{1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mlk")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("wake_i"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_acr_deliver_imm_wake",
                al_sym("cur_w"),
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_recv_stash_take",
    nullptr,
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
          int64_t{0}
        )
      ),
      sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122968})
          ),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("st"), al_sym("val"), sexp(al_sym("tc-load"), al_sym("root-stash")))),
      sexp(al_sym("tc-store"), al_sym("root-stash"), sexp(nullptr)),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("st")), int64_t{0}),
          sexp(nullptr),
          al_sym("st")
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_recv_stash_put",
    sexp(sexp(al_sym("lst"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{32}),
          int64_t{0}
        )
      ),
      sexp(al_sym("tailcall"), "rt_w2p_sb_cap_err_val")
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("lst")), int64_t{7}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("lst")), int64_t{7}),
              int64_t{1}
            ),
            sexp(al_sym("tailcall"), "rt_w2p_err_type_val")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122968})),
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ad"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("ad"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("obj"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("lst")), int64_t{1})
                  ),
                  sexp(
                    al_sym("a0"),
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
                    sexp(al_sym("u>="), al_sym("obj"), al_sym("a0")),
                    sexp(al_sym("u<"), al_sym("obj"), al_sym("cur_hp"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("top"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                            sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("ad"), int64_t{1}), int64_t{5})
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("top"),
                      int64_t{16},
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("top"), int64_t{16}),
                        int64_t{1}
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
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122968})),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("tc-store"), al_sym("root-stash"), al_sym("lst"))
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_pool_lock",
    sexp(sexp(al_sym("lk"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("lp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("lk")))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("xchg"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{1}),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sp"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load-acq"), al_sym("i64"), al_sym("lp"), int64_t{0}),
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("sp"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("sp"), int64_t{64}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("sched_yield")),
                sexp(al_sym("set!"), al_sym("sp"), int64_t{0})
              ),
              sexp(al_sym("spin-hint"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("xchg"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{1}),
              int64_t{0}
            ),
            sexp(al_sym("ret"))
          )
        )
      )
    )
  )));
}

/// Emit native-main actor bootstrap and current-actor lookup (shared by xa-acr-rt-core-routines).
[[nodiscard]] AlVal xa_acr_rt_core_main_actor() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_no_thp_main",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{123000})
            ),
            int64_t{0},
            int64_t{1}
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
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_opt_sbworker")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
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
                  al_sym("re"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_nur_rsv_end")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
                sexp(al_sym("as"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
                sexp(al_sym("ae"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end")))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("rb"), al_sym("ns")),
                  sexp(al_sym("u>"), al_sym("re"), al_sym("rb"))
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("madvise"),
                  al_sym("rb"),
                  sexp(al_sym("-"), al_sym("re"), al_sym("rb")),
                  int64_t{15}
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("as"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("and"), al_sym("as"), int64_t{-2})),
                    sexp(al_sym("rr"), al_sym("i64"), sexp(al_sym("-"), al_sym("ae"), al_sym("sb")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("rr"), int64_t{0})
                    ),
                    sexp(al_sym("sys-void"), al_sym("madvise"), al_sym("os"), al_sym("rr"), int64_t{15})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("rr"), int64_t{0})
                    ),
                    sexp(al_sym("sys-void"), al_sym("madvise"), al_sym("sb"), al_sym("rr"), int64_t{15})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("oe"), al_sym("os"))
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("madvise"),
                    al_sym("os"),
                    sexp(al_sym("-"), al_sym("oe"), al_sym("os")),
                    int64_t{15}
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
      "rt_acr_ensure_main",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("mp"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_main_act")),
          sexp(
            al_sym("cur"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mp")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("cur"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_main_lock"))),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
          sexp(
            al_sym("set!"),
            al_sym("cur"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mp")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("ret"), al_sym("cur"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_desc_alloc"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("act"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act")))),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{0}, int64_t{1}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{8}, int64_t{-1}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{16}, int64_t{7}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{32}, int64_t{0}),
              sexp(al_sym("store-rel"), al_sym("i64"), al_sym("ap"), int64_t{88}, int64_t{1}),
              sexp(al_sym("store"), al_sym("val"), al_sym("ap"), int64_t{104}, sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tk"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("thread-kind")))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tk"), int64_t{4294967295LL}), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("nid"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_node_id")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("tc-store"),
                    al_sym("thread-kind"),
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("nid"), int64_t{32}), int64_t{1})
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_tbl_insert", al_sym("act")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("mp")),
              int64_t{0},
              al_sym("act")
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(al_sym("call-void"), "rt_acr_no_thp_main"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_cap")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("mdef"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                      int64_t{1024},
                      int64_t{4096}
                    )
                  ),
                  sexp(
                    al_sym("mcap"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_parse_env_u64",
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_msg_pool_cap")),
                      int64_t{23},
                      al_sym("mdef"),
                      int64_t{0},
                      int64_t{65536}
                    )
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_cap")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("mcap"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_cap")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ocap"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_parse_env_u64",
                      sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_old_pool_cap")),
                      int64_t{23},
                      int64_t{67108864},
                      int64_t{0},
                      int64_t{1073741824}
                    )
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_old_pool_cap")),
                  int64_t{0},
                  sexp(al_sym("+"), al_sym("ocap"), int64_t{1})
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("act"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_current_actor",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("act"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("act"))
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122896})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("thread-kind")), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("tc-load"), al_sym("thread-kind")),
                  int64_t{4294967295LL}
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_msg_not_actor")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("tailcall"), "rt_acr_ensure_main")
      )
    )
  );
}

/// Emit rt_acr_stpl_alloc with mmap outside acr_stpl_lock so 128..256 workers never convoy on first detach.
[[nodiscard]] AlVal xa_acr_links_stpl_alloc() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_stpl_alloc",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_stpl_lock")),
          sexp(al_sym("r"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("drop_m"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_ptr")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("e"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_end")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("p"), int64_t{0}),
              sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("p"), al_sym("sz")), al_sym("e"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_bytes")),
                  int64_t{0}
                ),
                int64_t{4194304}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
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
                        int64_t{65536},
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
                  sexp(al_sym("call-void"), "rt_acr_pool_lock", al_sym("lk")),
                  sexp(
                    al_sym("set!"),
                    al_sym("p"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_ptr")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("e"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_end")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("p"), int64_t{0}),
                      sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("p"), al_sym("sz")), al_sym("e"))
                    ),
                    sexp(al_sym("set!"), al_sym("drop_m"), al_sym("m")),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("<"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_bytes")),
                          int64_t{0}
                        ),
                        int64_t{4194304}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("impl"),
                          sexp(
                            al_sym("acr-lib"),
                            sexp(al_sym("call-void"), "rt_acr_lib_track", al_sym("m"), int64_t{65536})
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_bytes")),
                          int64_t{0},
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_bytes")),
                              int64_t{0}
                            ),
                            int64_t{65536}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("p"), al_sym("m")),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_end")),
                          int64_t{0},
                          sexp(al_sym("+"), al_sym("m"), int64_t{65536})
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("drop_m"), al_sym("m")),
                        sexp(al_sym("set!"), al_sym("p"), int64_t{0})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stpl_ptr")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("p"), al_sym("sz"))
              ),
              sexp(al_sym("set!"), al_sym("r"), al_sym("p"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("drop_m"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("drop_m"), int64_t{65536})
        ),
        sexp(al_sym("ret"), al_sym("r"))
      )
    )
  );
}

/// Emit static .data globals for the grown-nursery slab pool, chunk-grow serialization and idle-trim hysteresis.
[[nodiscard]] AlVal xa_acr_links_data_ir(auto acc) {
  return xa_asm(
    acc,
    label("acr_slab_growing"),
    quad_data(int64_t{0}),
    label("acr_tcp_growing"),
    quad_data(int64_t{0}),
    label("acr_slab_act"),
    quad_data(int64_t{0}),
    label("acr_slab_trim_seen"),
    quad_data(int64_t{0}),
    label("acr_slab_trim_ns"),
    quad_data(int64_t{0}),
    label("acr_cap_act"),
    quad_data(int64_t{0}),
    label("acr_cap_trim_seen"),
    quad_data(int64_t{0}),
    label("acr_cap_trim_ns"),
    quad_data(int64_t{0}),
    label("acr_nur_pool_lock"),
    quad_data(int64_t{0}),
    label("acr_nur_pool_free"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_nur_pool_cnt"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_nur_pool_cap"),
    quad_data(int64_t{0}),
    label("acr_nur_pool_bytes"),
    quad_data(int64_t{0}),
    label("acr_nur_bkt_act"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_nur_bkt_seen"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    label("acr_nur_bkt_ns"),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0}),
    quad_data(int64_t{0})
  );
}

/// Return the static .data labels emitted by xa-acr-links-data-ir.
[[nodiscard]] AlVal xa_acr_links_data_labels() {
  return al_list(
    "acr_slab_growing",
    "acr_tcp_growing",
    "acr_slab_act",
    "acr_slab_trim_seen",
    "acr_slab_trim_ns",
    "acr_cap_act",
    "acr_cap_trim_seen",
    "acr_cap_trim_ns",
    "acr_nur_pool_lock",
    "acr_nur_pool_free",
    "acr_nur_pool_cnt",
    "acr_nur_pool_cap",
    "acr_nur_pool_bytes",
    "acr_nur_bkt_act",
    "acr_nur_bkt_seen",
    "acr_nur_bkt_ns"
  );
}

/// Emit grown-nursery pool allocation and release (32K, 64K, 128K, 256K; lock-free worker mags at TC+130176).
// local
[[nodiscard]] AlVal xa_acr_links_nur_pool_core() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_nur_bucket",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{32768}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{65536}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{131072}),
        sexp(al_sym("ret"), int64_t{2})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{262144}),
        sexp(al_sym("ret"), int64_t{3})
      ),
      sexp(al_sym("ret"), int64_t{-1})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_nur_pool_cap",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_pool_cap")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bud"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_budget")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("bud"), int64_t{33554432}),
            int64_t{33554432},
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("bud"), int64_t{268435456}),
              int64_t{268435456},
              al_sym("bud")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_nur_pool_reserve",
      sexp(sexp(al_sym("sz"), al_sym("i64")), sexp(al_sym("cap"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_pool_bytes"))
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("bp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("cur"), int64_t{0}),
                sexp(al_sym("u>"), sexp(al_sym("+"), al_sym("cur"), al_sym("sz")), al_sym("cap"))
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
              sexp(
                al_sym("cas"),
                al_sym("i64"),
                al_sym("bp"),
                int64_t{0},
                al_sym("cur"),
                sexp(al_sym("+"), al_sym("cur"), al_sym("sz"))
              ),
              sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret"), int64_t{1}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_nur_alloc",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_nur_bucket", al_sym("sz"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("b"), int64_t{0}),
              sexp(al_sym("call"), "rt_acr_nur_pool_cap"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("b"), int64_t{0}),
            sexp(al_sym(">"), al_sym("cap"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("mslot"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_mag_slot",
                    sexp(al_sym("+"), int64_t{130176}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0},
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{8},
                        sexp(
                          al_sym("-"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("mslot")),
                            int64_t{8}
                          ),
                          int64_t{1}
                        )
                      ),
                      sexp(al_sym("ret"), al_sym("hd"))
                    )
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_nur_pool_lock")),
                sexp(
                  al_sym("fp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "acr_nur_pool_free"),
                    sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("cp"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("sym-addr"), "acr_nur_pool_cnt"),
                    sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("fp")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("xchg"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("lk")),
                        int64_t{0},
                        int64_t{1}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hd"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hd"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("fp")),
                          int64_t{0},
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cp")),
                          int64_t{0},
                          sexp(
                            al_sym("-"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0}),
                            int64_t{1}
                          )
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("lk")),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_pool_bytes")),
                          int64_t{0},
                          sexp(al_sym("-"), int64_t{0}, al_sym("sz"))
                        ),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("sym-addr"), "acr_nur_bkt_act"),
                              sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                            )
                          ),
                          int64_t{0},
                          int64_t{1}
                        ),
                        sexp(al_sym("ret"), al_sym("hd"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("lk")),
                    int64_t{0},
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_nur_bkt_act"),
                  sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                )
              ),
              int64_t{0},
              int64_t{1}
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
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_nur_free",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(al_sym("<="), al_sym("sz"), int64_t{0})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_nur_bucket", al_sym("sz"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("b"), int64_t{0}),
              sexp(al_sym("call"), "rt_acr_nur_pool_cap"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("b"), int64_t{0}),
            sexp(al_sym(">"), al_sym("cap"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mslot"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_mag_slot",
                  sexp(al_sym("+"), int64_t{130176}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                )
              ),
              sexp(al_sym("wcap"), al_sym("i64"), sexp(al_sym("shr"), int64_t{8}, al_sym("b")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("mslot"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("cnt"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mslot")),
                      int64_t{8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("cnt"), al_sym("wcap")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("p")),
                      int64_t{0},
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mslot")),
                      int64_t{0},
                      al_sym("p")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mslot")),
                      int64_t{8},
                      sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        al_sym("cnt"),
                        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("b"), int64_t{0}), int64_t{1}, int64_t{0})
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("sym-addr"), "acr_nur_bkt_act"),
                            sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                          )
                        ),
                        int64_t{0},
                        int64_t{1}
                      )
                    ),
                    sexp(al_sym("ret"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_nur_pool_reserve", al_sym("sz"), al_sym("cap")),
                int64_t{0}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_nur_pool_lock")),
                  sexp(
                    al_sym("fp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "acr_nur_pool_free"),
                      sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                    )
                  ),
                  sexp(
                    al_sym("cp"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "acr_nur_pool_cnt"),
                      sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("xchg"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("lk")),
                      int64_t{0},
                      int64_t{1}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("fp")),
                  int64_t{0},
                  al_sym("p")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cp")),
                  int64_t{0},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0}),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lk")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "acr_nur_bkt_act"),
                      sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                    )
                  ),
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(al_sym("ret"))
              )
            )
          )
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("p"), al_sym("sz")),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Emit grown-nursery pool idle trimming (250 ms hysteresis) and --lib no-TC drain.
// local
[[nodiscard]] AlVal xa_acr_links_nur_pool_maint() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_nur_keep_floor",
    nullptr,
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("pcap"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("pcap"), int64_t{16}),
          int64_t{0},
          int64_t{2097152}
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_nur_bkt_idle",
    sexp(sexp(al_sym("b"), al_sym("i64")), sexp(al_sym("now"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("o"), al_sym("i64"), sexp(al_sym("shl"), al_sym("b"), int64_t{3})),
        sexp(
          al_sym("act"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("sym-addr"), "acr_nur_bkt_act"), al_sym("o"))
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("sp"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("sym-addr"), "acr_nur_bkt_seen"), al_sym("o"))
        ),
        sexp(
          al_sym("tp"),
          al_sym("i64"),
          sexp(al_sym("+"), sexp(al_sym("sym-addr"), "acr_nur_bkt_ns"), al_sym("o"))
        ),
        sexp(
          al_sym("ts"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tp")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("now"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
          sexp(
            al_sym("!="),
            al_sym("act"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sp")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sp")),
            int64_t{0},
            al_sym("act")
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tp")),
            int64_t{0},
            al_sym("now")
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), sexp(al_sym("-"), al_sym("now"), al_sym("ts")), int64_t{250000000}),
          int64_t{1},
          int64_t{0}
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_nur_trim_due",
    nullptr,
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("keep_b"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_nur_keep_floor")),
        sexp(
          al_sym("bytes"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_pool_bytes")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("keep_b"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("b"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("ts"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("b"), int64_t{4}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bt"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "acr_nur_bkt_ns"),
                      sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                    )
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("ms"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_mag_slot",
                  sexp(al_sym("+"), int64_t{130176}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("bt"), int64_t{0}),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("bt"), al_sym("ts"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("bytes"), al_sym("keep_b")),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("sym-addr"), "acr_nur_pool_cnt"),
                            sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                          )
                        ),
                        int64_t{0}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ms"), int64_t{0}),
                    sexp(
                      al_sym(">"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{8}),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("b"), int64_t{0}), int64_t{1}, int64_t{0})
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ts"), al_sym("bt"))
            )
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
            sexp(al_sym("due"), al_sym("i64"), sexp(al_sym("+"), al_sym("ts"), int64_t{251000000}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("now"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("due"), al_sym("now")),
              al_sym("due"),
              sexp(al_sym("+"), al_sym("now"), int64_t{10000000})
            )
          )
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_acr_nur_pool_trim_idle", sexp(
    sexp(al_sym("w"), al_sym("i64")),
    sexp(al_sym("wseq_s"), al_sym("i64")),
    sexp(al_sym("dl"), al_sym("i64")),
    sexp(al_sym("epfd"), al_sym("i64"))
  ), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("keep_b"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_nur_keep_floor")),
      sexp(al_sym("ba"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_nur_pool_bytes")),
      sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_nur_pool_lock")),
      sexp(al_sym("now"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("keep_b"), int64_t{0}),
        sexp(
          al_sym("<="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ba")),
            int64_t{0}
          ),
          al_sym("keep_b")
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("has_m"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("bm"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("bm"), int64_t{4}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym(">"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                        sexp(al_sym("+"), int64_t{130176}, sexp(al_sym("shl"), al_sym("bm"), int64_t{4}))
                      )
                    ),
                    int64_t{8}
                  ),
                  sexp(al_sym("if"), sexp(al_sym("=="), al_sym("bm"), int64_t{0}), int64_t{1}, int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("has_m"), int64_t{1})
              ),
              sexp(al_sym("set!"), al_sym("bm"), sexp(al_sym("+"), al_sym("bm"), int64_t{1}))
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("has_m"), int64_t{0}), sexp(al_sym("ret")))
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("keep_b"), int64_t{0}),
      sexp(al_sym("set!"), al_sym("now"), sexp(al_sym("call"), "rt_acr_now_ns"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("w"), int64_t{0}),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("keep_b"), int64_t{0}),
          sexp(al_sym("!="), al_sym("now"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("b"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("b"), int64_t{4}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mslot"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                  sexp(al_sym("+"), int64_t{130176}, sexp(al_sym("shl"), al_sym("b"), int64_t{4}))
                )
              ),
              sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shl"), int64_t{32768}, al_sym("b"))),
              sexp(
                al_sym("mkeep"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("keep_b"), int64_t{0}),
                    sexp(al_sym(">"), al_sym("b"), int64_t{0})
                  ),
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym(">"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("mslot")),
                    int64_t{8}
                  ),
                  al_sym("mkeep")
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("keep_b"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_acr_nur_bkt_idle", al_sym("b"), al_sym("now")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym(">"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mslot")),
                      int64_t{8}
                    ),
                    al_sym("mkeep")
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("mslot")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("call"),
                      "rt_acr_slab_reclaim_yield",
                      al_sym("w"),
                      al_sym("wseq_s"),
                      al_sym("dl"),
                      al_sym("epfd")
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("hd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("nx"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("hd")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("mslot")),
                    int64_t{0},
                    al_sym("nx")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("mslot")),
                    int64_t{8},
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("mslot")),
                        int64_t{8}
                      ),
                      int64_t{1}
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("hd"), al_sym("sz"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("while"),
      sexp(
        al_sym(">"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ba")),
          int64_t{0}
        ),
        al_sym("keep_b")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("call"),
              "rt_acr_slab_reclaim_yield",
              al_sym("w"),
              al_sym("wseq_s"),
              al_sym("dl"),
              al_sym("epfd")
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("b"), al_sym("i64"), int64_t{3}),
          sexp(al_sym("popped"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">="), al_sym("b"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shl"), int64_t{32768}, al_sym("b"))),
              sexp(
                al_sym("fp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_nur_pool_free"),
                  sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                )
              ),
              sexp(
                al_sym("cp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "acr_nur_pool_cnt"),
                  sexp(al_sym("shl"), al_sym("b"), int64_t{3})
                )
              ),
              sexp(al_sym("batch"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("n"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("fp")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("keep_b"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_acr_nur_bkt_idle", al_sym("b"), al_sym("now")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("xchg"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("lk")),
                      int64_t{0},
                      int64_t{1}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("cur_b"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ba")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("cur"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fp")), int64_t{0})
                    ),
                    sexp(
                      al_sym("cnt"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cp")), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("w"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("w")),
                          int64_t{32}
                        ),
                        al_sym("wseq_s")
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">"), al_sym("cur_b"), al_sym("keep_b")),
                        sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                        sexp(al_sym("<"), al_sym("n"), int64_t{8})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("nx"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cur")),
                          int64_t{0},
                          al_sym("batch")
                        ),
                        sexp(al_sym("set!"), al_sym("batch"), al_sym("cur")),
                        sexp(al_sym("set!"), al_sym("cur"), al_sym("nx")),
                        sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1})),
                        sexp(al_sym("set!"), al_sym("cur_b"), sexp(al_sym("-"), al_sym("cur_b"), al_sym("sz"))),
                        sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("fp")),
                    int64_t{0},
                    al_sym("cur")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cp")),
                    int64_t{0},
                    al_sym("cnt")
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lk")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("xadd"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ba")),
                      int64_t{0},
                      sexp(al_sym("-"), int64_t{0}, sexp(al_sym("*"), al_sym("n"), al_sym("sz")))
                    ),
                    sexp(al_sym("set!"), al_sym("popped"), sexp(al_sym("+"), al_sym("popped"), al_sym("n"))),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("!="), al_sym("batch"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("nx"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("batch")),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("batch"), al_sym("sz")),
                        sexp(al_sym("set!"), al_sym("batch"), al_sym("nx"))
                      )
                    )
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("-"), al_sym("b"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("popped"), int64_t{0}),
          sexp(al_sym("ret"))
        )
      )
    )
  )), sexp(
    al_sym("routine"),
    "rt_acr_nur_pool_drain",
    nullptr,
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("lp"),
          al_sym("ptr"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_pool_lock"))
        ),
        sexp(al_sym("fbase"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_nur_pool_free")),
        sexp(al_sym("cbase"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_nur_pool_cnt")),
        sexp(
          al_sym("hds"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{32}))
        ),
        sexp(al_sym("b"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(
          al_sym("!="),
          sexp(al_sym("xchg"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{1}),
          int64_t{0}
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("lp"), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("spin-hint"))
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("b"), int64_t{4}),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("hds")),
          al_sym("b"),
          int64_t{8},
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("fbase"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("fbase"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("cbase"), sexp(al_sym("shl"), al_sym("b"), int64_t{3}))
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_nur_bkt_seen"),
              sexp(al_sym("shl"), al_sym("b"), int64_t{3})
            )
          ),
          int64_t{0},
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "acr_nur_bkt_act"),
                sexp(al_sym("shl"), al_sym("b"), int64_t{3})
              )
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "acr_nur_bkt_ns"),
              sexp(al_sym("shl"), al_sym("b"), int64_t{3})
            )
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_pool_bytes")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nur_pool_cap")),
        int64_t{0},
        int64_t{-1}
      ),
      sexp(al_sym("store-rel"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}),
      sexp(al_sym("set!"), al_sym("b"), int64_t{0}),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("b"), int64_t{4}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("hds")),
                al_sym("b"),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(al_sym("sz"), al_sym("i64"), sexp(al_sym("shl"), int64_t{32768}, al_sym("b")))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nx"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                )
              ),
              sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("cur"), al_sym("sz")),
              sexp(al_sym("set!"), al_sym("cur"), al_sym("nx"))
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("+"), al_sym("b"), int64_t{1}))
      ),
      sexp(al_sym("ret"))
    )
  ));
}

/// Emit idle-trim hysteresis for slab slots/TC batches (20 ms), capture blocks (250 ms), and combined trim deadline.
// local
[[nodiscard]] AlVal xa_acr_links_slab_hyst() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_slab_trim_ready",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
            int64_t{0}
          ),
          int64_t{16}
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_act")),
              int64_t{0}
            )
          ),
          sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_trim_ns")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("now"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
            sexp(
              al_sym("!="),
              al_sym("act"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_trim_seen")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_trim_seen")),
              int64_t{0},
              al_sym("act")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_trim_ns")),
              int64_t{0},
              al_sym("now")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), sexp(al_sym("-"), al_sym("now"), al_sym("ts")), int64_t{20000000}),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_slab_trim_due",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pcap"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("keep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("pcap"), int64_t{16}),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{16}),
                sexp(al_sym("shl"), al_sym("nw"), int64_t{2}),
                int64_t{64}
              )
            )
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_trim_ns")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
            sexp(al_sym("<="), al_sym("pcap"), int64_t{16})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_warm_count")),
                int64_t{0}
              ),
              al_sym("keep")
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_batches")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
            sexp(al_sym("due"), al_sym("i64"), sexp(al_sym("+"), al_sym("ts"), int64_t{21000000}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("now"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("due"), al_sym("now")),
              al_sym("due"),
              sexp(al_sym("+"), al_sym("now"), int64_t{10000000})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_cap_trim_ready",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
            int64_t{0}
          ),
          int64_t{16}
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_act")),
              int64_t{0}
            )
          ),
          sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_trim_ns")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("now"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
            sexp(
              al_sym("!="),
              al_sym("act"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_trim_seen")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_trim_seen")),
              int64_t{0},
              al_sym("act")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_trim_ns")),
              int64_t{0},
              al_sym("now")
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), sexp(al_sym("-"), al_sym("now"), al_sym("ts")), int64_t{250000000}),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_cap_trim_due",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("pcap"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ts"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_trim_ns")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("ms"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_mag_slot", int64_t{127520})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("ts"), int64_t{0}),
            sexp(al_sym("<="), al_sym("pcap"), int64_t{16})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_cap_cnt")),
                int64_t{0}
              ),
              int64_t{4}
            ),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("ms"), int64_t{0}),
              sexp(
                al_sym("<="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ms")), int64_t{8}),
                int64_t{4}
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns")),
            sexp(al_sym("due"), al_sym("i64"), sexp(al_sym("+"), al_sym("ts"), int64_t{251000000}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("now"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("due"), al_sym("now")),
              al_sym("due"),
              sexp(al_sym("+"), al_sym("now"), int64_t{10000000})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_all_trim_due",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("best"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_msg_trim_due")),
          sexp(al_sym("d1"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_old_trim_due")),
          sexp(al_sym("d2"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_nur_trim_due")),
          sexp(al_sym("d3"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_slab_trim_due")),
          sexp(al_sym("d4"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_cap_trim_due"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("d1"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("best"), int64_t{0}),
              sexp(al_sym("<"), al_sym("d1"), al_sym("best"))
            )
          ),
          sexp(al_sym("set!"), al_sym("best"), al_sym("d1"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("d2"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("best"), int64_t{0}),
              sexp(al_sym("<"), al_sym("d2"), al_sym("best"))
            )
          ),
          sexp(al_sym("set!"), al_sym("best"), al_sym("d2"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("d3"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("best"), int64_t{0}),
              sexp(al_sym("<"), al_sym("d3"), al_sym("best"))
            )
          ),
          sexp(al_sym("set!"), al_sym("best"), al_sym("d3"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("d4"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("best"), int64_t{0}),
              sexp(al_sym("<"), al_sym("d4"), al_sym("best"))
            )
          ),
          sexp(al_sym("set!"), al_sym("best"), al_sym("d4"))
        ),
        sexp(al_sym("ret"), al_sym("best"))
      )
    )
  );
}

/// Return the shared lock-free Treiber MPSC inbox CAS push form (sets res_sym to 1 on 0->non-empty, 2 otherwise).
// local
[[nodiscard]] AlVal xa_acr_links_inbox_push_form(auto stc_sym, auto act_sym, auto ld_sym, auto res_sym) {
  return al_quasiquote(sexp(
    al_sym("progn"),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_unquote(ld_sym), int64_t{0}),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_unquote(stc_sym), int64_t{130312})),
        int64_t{0},
        al_unquote(ld_sym)
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("hp"),
          al_sym("i64"),
          sexp(al_sym("+"), al_unquote(stc_sym), int64_t{130304})
        ),
        sexp(
          al_sym("old"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("hp")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_unquote(act_sym)),
          int64_t{56},
          al_sym("old")
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("seen"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("hp")),
            int64_t{0},
            al_sym("old"),
            al_unquote(act_sym)
          ),
          sexp(
            al_sym("if"),
            al_sym("ok"),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_unquote(res_sym),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("old"), int64_t{0}),
                  int64_t{1},
                  int64_t{2}
                )
              ),
              sexp(al_sym("break"))
            )
          ),
          sexp(al_sym("spin-hint")),
          sexp(al_sym("set!"), al_sym("old"), al_sym("seen"))
        )
      )
    )
  ));
}

/// Emit lock-free intrusive MPSC remote inbox push, wake, owner drain, and work-stealing routines (sched TC +130304/+130312).
// local
[[nodiscard]] AlVal xa_acr_links_inbox_core() {
  return al_quasiquote(sexp(sexp(
    al_sym("routine"),
    "rt_acr_inbox_push",
    sexp(
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("act"), al_sym("i64")),
      sexp(al_sym("ld"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("stc"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{48}
          )
        ),
        sexp(al_sym("ires"), al_sym("i64"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("stc"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      al_unquote(xa_acr_links_inbox_push_form(al_sym("stc"), al_sym("act"), al_sym("ld"), al_sym("ires"))),
      sexp(al_sym("ret"), al_sym("ires"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_inbox_wake",
    sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("ires"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("if"), sexp(al_sym("<="), al_sym("ires"), int64_t{0}), sexp(al_sym("ret"))),
    sexp(al_sym("fence")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("need"), al_sym("i64"), int64_t{0})),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{176}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("set!"),
          al_sym("need"),
          sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("w"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("need"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("w"), al_sym("need")),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("w"))
      )
    )
  ), sexp(al_sym("routine"), "rt_acr_inbox_drain", sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("tc"), al_sym("i64"))), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(sexp(al_sym("hp"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304}))), sexp(
    al_sym("if"),
    sexp(
      al_sym("=="),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("hp")),
        int64_t{0}
      ),
      int64_t{0}
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("raw"),
      al_sym("i64"),
      sexp(
        al_sym("xchg"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("hp")),
        int64_t{0},
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("raw"), int64_t{0}),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{130312})),
        int64_t{0}
      ),
      int64_t{0}
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ld"),
          al_sym("i64"),
          sexp(
            al_sym("xchg"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{130312})),
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127576})),
        int64_t{0},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127576})),
            int64_t{0}
          ),
          al_sym("ld")
        )
      )
    )
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("prev"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("p"), al_sym("i64"), al_sym("raw")),
    sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("while"),
    sexp(al_sym("!="), al_sym("p"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("nx"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{56})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("p")),
        int64_t{56},
        al_sym("prev")
      ),
      sexp(al_sym("set!"), al_sym("prev"), al_sym("p")),
      sexp(al_sym("set!"), al_sym("p"), al_sym("nx")),
      sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1}))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("first"), al_sym("i64"), al_sym("prev")),
      sexp(
        al_sym("rest"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("first")),
          int64_t{56}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("first")),
      int64_t{56},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("first")),
      int64_t{16},
      int64_t{1}
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("rest"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064})),
                int64_t{0}
              ),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128072})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{152}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{160},
            int64_t{1}
          )
        ),
        sexp(al_sym("ret"), al_sym("first"))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("cl_b"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("cl_t"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128072})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<"),
          sexp(al_sym("-"), int64_t{256}, sexp(al_sym("-"), al_sym("cl_b"), al_sym("cl_t"))),
          sexp(al_sym("-"), al_sym("cnt"), int64_t{1})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("set!"),
            al_sym("cl_t"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127936})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128072})),
            int64_t{0},
            al_sym("cl_t")
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("room"),
            al_sym("i64"),
            sexp(al_sym("-"), int64_t{256}, sexp(al_sym("-"), al_sym("cl_b"), al_sym("cl_t")))
          ),
          sexp(al_sym("pushed"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("rest"), int64_t{0}),
            sexp(al_sym("<"), al_sym("pushed"), al_sym("room"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nx2"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("rest")),
                  int64_t{56}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("rest")),
              int64_t{56},
              int64_t{0}
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128128})),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("cl_b"), al_sym("pushed")), int64_t{255}),
              int64_t{8},
              int64_t{0},
              al_sym("rest")
            ),
            sexp(al_sym("set!"), al_sym("pushed"), sexp(al_sym("+"), al_sym("pushed"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("rest"), al_sym("nx2"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("pushed"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("+"), al_sym("cl_b"), al_sym("pushed")))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064})),
              int64_t{0},
              al_sym("nb")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128000})),
              int64_t{0},
              al_sym("nb")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("rest"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("rtail"), al_sym("i64"), al_sym("rest")),
          sexp(al_sym("rcnt"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("rtail")),
              int64_t{56}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("set!"),
            al_sym("rtail"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("rtail")),
              int64_t{56}
            )
          ),
          sexp(al_sym("set!"), al_sym("rcnt"), sexp(al_sym("+"), al_sym("rcnt"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("xchg"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{0},
              int64_t{1}
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tl"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{8},
              al_sym("rest")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tl")),
              int64_t{56},
              al_sym("rest")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{16},
            al_sym("rtail")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{152},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{152}),
              al_sym("rcnt")
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(al_sym("fence")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
    ),
    sexp(al_sym("ret"), al_sym("first"))
  ))))), sexp(
    al_sym("routine"),
    "rt_acr_inbox_steal",
    sexp(
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("wid"), al_sym("i64")),
      sexp(al_sym("victim"), al_sym("i64")),
      sexp(al_sym("v_stc"), al_sym("i64")),
      sexp(al_sym("snap"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("raw"),
          al_sym("i64"),
          sexp(
            al_sym("xchg"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("v_stc"), int64_t{130304})),
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("raw"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("prev"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("p"), al_sym("i64"), al_sym("raw")),
          sexp(al_sym("got"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nx"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{56})
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{8},
              al_sym("wid")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{56},
              al_sym("prev")
            ),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("p")),
            sexp(al_sym("set!"), al_sym("p"), al_sym("nx")),
            sexp(al_sym("set!"), al_sym("got"), sexp(al_sym("+"), al_sym("got"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("v_stc"), int64_t{127944})),
          int64_t{0},
          al_sym("got")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ldp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48}),
                int64_t{127576}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ldp")),
            int64_t{0},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ldp")), int64_t{0}),
              al_sym("got")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("snap")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("first"), al_sym("i64"), al_sym("prev")),
            sexp(
              al_sym("rest"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("first")),
                int64_t{56}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("first")),
            int64_t{56},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("first")),
            int64_t{16},
            int64_t{1}
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("rest"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nx2"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("rest")),
                    int64_t{56}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("rest")),
                int64_t{56},
                int64_t{0}
              ),
              al_unquote(xa_acr_cl_push_pub_form(al_sym("w"), al_sym("rest"), nullptr)),
              sexp(al_sym("set!"), al_sym("rest"), al_sym("nx2"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("got"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
          ),
          sexp(al_sym("ret"), al_sym("first"))
        )
      )
    )
  )));
}

/// Emit lock-free remote delivery wake and spawn enqueue helpers using the MPSC remote inbox.
// local
[[nodiscard]] AlVal xa_acr_links_inbox_ops() {
  return al_quasiquote(sexp(sexp(al_sym("routine"), "rt_acr_deliver_remote_lf", sexp(
    sexp(al_sym("act"), al_sym("i64")),
    sexp(al_sym("mlk"), al_sym("i64")),
    sexp(al_sym("w"), al_sym("i64")),
    sexp(al_sym("cur_w"), al_sym("i64")),
    sexp(al_sym("cur_act"), al_sym("i64")),
    sexp(al_sym("can_direct"), al_sym("i64")),
    sexp(al_sym("payload"), al_sym("i64")),
    sexp(al_sym("offload"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("steal_en"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_steal_enabled")),
        int64_t{0}
      )
    ),
    sexp(al_sym("tw"), al_sym("i64"), al_sym("w")),
    sexp(al_sym("ld"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("=="), al_sym("offload"), int64_t{0}),
      sexp(al_sym("!="), al_sym("cur_act"), int64_t{0}),
      sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
      sexp(al_sym("!="), al_sym("steal_en"), int64_t{0}),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
          int64_t{80}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("cur_w")),
          int64_t{8}
        ),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("cl_em"), al_sym("i64"), int64_t{0}),
        sexp(
          al_sym("w_stc"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{48}
          )
        )
      ),
      al_unquote(xa_acr_cl_owner_empty_form(al_sym("cur_w"), al_sym("cl_em"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("cl_em"), int64_t{0}),
          sexp(al_sym("!="), al_sym("w_stc"), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{16},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{128},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("can_direct"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("btc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("btc"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{24}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("act")),
                      int64_t{248}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960})),
                    int64_t{0},
                    sexp(al_sym("xor"), al_sym("payload"), int64_t{3})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{200},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act")),
                    int64_t{168},
                    int64_t{0}
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{8},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cur_w")),
              int64_t{72}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ldp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{48}
                  ),
                  int64_t{127576}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ldp")),
              int64_t{0},
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ldp")), int64_t{0}),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w_stc"), int64_t{127944})),
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{56},
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("old_rn"),
                al_sym("i64"),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{80},
                  al_sym("act")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("old_rn"), int64_t{0}),
              al_unquote(xa_acr_cl_push_pub_form(al_sym("cur_w"), al_sym("old_rn"), nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("wake_i"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_nappers")),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                          int64_t{0}
                        ),
                        int64_t{0}
                      )
                    ),
                    int64_t{1},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("mlk")),
                int64_t{0},
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("old_rn"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("cur_w")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("wake_i"), int64_t{0}),
                  sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("cur_w"))
                )
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        )
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("tstc"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("offload"), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("nw"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("warr"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_workers_ptr")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("nw"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("cidx"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                int64_t{72}
              )
            ),
            sexp(
              al_sym("aid"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{0})
            ),
            sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("nw"), int64_t{1})),
            sexp(al_sym("r"), al_sym("i64"), sexp(al_sym("and"), al_sym("aid"), al_sym("nmask"))),
            sexp(
              al_sym("oidx"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("nw"), al_sym("nmask")), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("r"), al_sym("cidx")),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("r"), int64_t{1}), al_sym("nmask")),
                  al_sym("r")
                ),
                sexp(
                  al_sym("urem"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("cidx"), int64_t{1}),
                    sexp(al_sym("urem"), al_sym("aid"), al_sym("nmask"))
                  ),
                  al_sym("nw")
                )
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("tw"),
            sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("oidx"), int64_t{192}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("tstc"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tw")),
              int64_t{48}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tstc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{8},
            al_sym("oidx")
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ldp"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                    int64_t{48}
                  ),
                  int64_t{127576}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ldp")),
              int64_t{0},
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ldp")), int64_t{0}),
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("ld"), int64_t{1})
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("set!"),
          al_sym("tstc"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tw")),
            int64_t{48}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tstc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("act")),
      int64_t{16},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("act")),
      int64_t{128},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("can_direct"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("btc"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{32}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("btc"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{24}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{248}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960})),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("btc"), int64_t{122960})),
              int64_t{0},
              sexp(al_sym("xor"), al_sym("payload"), int64_t{3})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{200},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{168},
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("ir"), al_sym("i64"), int64_t{0})),
      al_unquote(xa_acr_links_inbox_push_form(al_sym("tstc"), al_sym("act"), al_sym("ld"), al_sym("ir"))),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("mlk")),
        int64_t{0},
        int64_t{0}
      ),
      sexp(al_sym("fence")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("need"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tw")),
              int64_t{176}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("set!"),
            al_sym("need"),
            sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("tw"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("need"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("tw"), al_sym("need")),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("tw"))
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  ))), sexp(
    al_sym("routine"),
    "rt_acr_spawn_enqueue",
    sexp(
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("cur_w"), al_sym("i64")),
      sexp(al_sym("act"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("cur_w"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_seed")),
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("w"), al_sym("cur_w")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ldp"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cur_w")),
                  int64_t{48}
                ),
                int64_t{127576}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ldp")),
            int64_t{0},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ldp")), int64_t{0}),
              int64_t{1}
            )
          ),
          al_unquote(xa_acr_cl_push_pub_form(al_sym("cur_w"), al_sym("act"), nullptr)),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ql_s"), al_sym("i64"), int64_t{0})),
            al_unquote(xa_acr_cl_len_set_form(al_sym("cur_w"), al_sym("ql_s"))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("ql_s"), int64_t{1}),
                sexp(al_sym("=="), al_sym("ql_s"), int64_t{2}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("ql_s"), int64_t{256}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ql_s"), int64_t{255}), int64_t{0})
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("fence")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                      int64_t{0}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_signal_sleeping_peer", al_sym("cur_w"))
                )
              )
            )
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ir"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_inbox_push", al_sym("w"), al_sym("act"), int64_t{1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("ir"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_inbox_wake", al_sym("w"), al_sym("ir")),
              sexp(al_sym("ret"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("xchg"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{0},
          int64_t{1}
        ),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w"))
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{56},
      sexp(
        al_sym("+"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{56}),
        int64_t{1}
      )
    ),
    sexp(al_sym("call-void"), "rt_acr_runq_push_locked", al_sym("w"), al_sym("act")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sim_main"),
          al_sym("b1"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_seed")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122888})
                ),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_sim_started")),
                int64_t{0}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ql"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{152})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("wake"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                al_sym("sim_main"),
                sexp(al_sym("=="), al_sym("w"), al_sym("cur_w")),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{176}
                  ),
                  int64_t{0}
                )
              ),
              int64_t{0},
              sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("w"))
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("w"), al_sym("wake"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("or"),
              sexp(al_sym(">"), al_sym("ql"), int64_t{1}),
              sexp(al_sym("=="), al_sym("wake"), int64_t{0})
            ),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_idle_sleepers")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym(">"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                    int64_t{0}
                  ),
                  int64_t{256}
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("ql"), int64_t{2}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ql"), int64_t{255}), int64_t{0})
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("ql"), int64_t{4}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("ql"), int64_t{15}), int64_t{0})
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
        )
      )
    )
  )));
}

/// Return the lock-free glane private-batch pop form (odd-tagged act+232 chain); mv_p selects (ret v 1) vs (ret v).
[[nodiscard]] AlVal xa_acr_links_recv_pbatch_form(auto mv_p) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("sp_r"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{232}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("sp_r"), int64_t{0}),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sp_r"), int64_t{1}), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("c_r"), al_sym("i64"), sexp(al_sym("-"), al_sym("sp_r"), int64_t{1})),
          sexp(
            al_sym("w_r"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c_r")), int64_t{8})
          ),
          sexp(
            al_sym("nx_r"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("c_r")), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("nx_r"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{232},
              sexp(al_sym("or"), al_sym("nx_r"), int64_t{1})
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{224},
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{224}
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{224},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{232},
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_mlane_ret_one", al_sym("c_r")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w_r"), int64_t{7}), int64_t{0}),
          al_unquote(al_if(al_truthy(mv_p), [&]() { return sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("w_r")), int64_t{1}); }, [&]() { return sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("w_r"))); }))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w_r"), int64_t{7}), int64_t{2}),
          al_unquote([&]() -> AlVal {
            if (al_truthy(mv_p)) {
              return sexp(
                al_sym("ret"),
                sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("w_r")),
                int64_t{1}
              );
            } else {
              return sexp(al_sym("ret"), sexp(al_sym("call"), "rt_acr_decode_local_down", al_sym("w_r")));
            }
          }())
        ),
        al_unquote([&]() -> AlVal {
          if (al_truthy(mv_p)) {
            return sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("w_r"), int64_t{6}),
                sexp(al_sym("true")),
                sexp(al_sym("i64->val"), al_sym("w_r"))
              ),
              int64_t{1}
            );
          } else {
            return sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("w_r"), int64_t{6}),
                sexp(al_sym("true")),
                sexp(al_sym("i64->val"), al_sym("w_r"))
              )
            );
          }
        }())
      )
    )
  ));
}

/// Return the shared inline w+8 direct actor->actor handoff form for I/O waiters (max_slm caps consecutive handoffs).
[[nodiscard]] AlVal xa_acr_links_io_fast_handoff_form(auto max_slm) {
  return al_quasiquote(sexp(al_sym("let"), sexp(sexp(al_sym("handed_io"), al_sym("i64"), int64_t{0})), sexp(al_sym("if"), sexp(
    al_sym("and"),
    sexp(
      al_sym("!="),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{8}
      ),
      int64_t{0}
    ),
    sexp(
      al_sym("=="),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{184}
      ),
      int64_t{0}
    ),
    sexp(
      al_sym("=="),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{144}
      ),
      int64_t{0}
    ),
    sexp(
      al_sym("=="),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{216}
      ),
      int64_t{0}
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("stc_io"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{48})
    ),
    sexp(
      al_sym("th_io"),
      al_sym("i64"),
      sexp(
        al_sym("load-acq"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{24}
      )
    ),
    sexp(
      al_sym("stk_io"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{120}
      )
    ),
    sexp(
      al_sym("slm_io"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc_io"), int64_t{126472})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("th_io"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("th_io")),
                int64_t{0}
              ),
              int64_t{0}
            )
          )
        ),
        int64_t{15},
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cw")),
                int64_t{80}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc_io"), int64_t{130304})),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          al_unquote(max_slm),
          int64_t{63}
        )
      )
    )
  ), sexp(al_sym("if"), sexp(al_sym("<"), al_sym("stk_io"), al_sym("slm_io")), sexp(al_sym("progn"), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(
        al_sym("xchg"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{0},
        int64_t{1}
      ),
      int64_t{0}
    ),
    sexp(al_sym("call-void"), "rt_spin_lock", al_sym("cw"))
  ), sexp(al_sym("if"), sexp(
    al_sym("=="),
    sexp(
      al_sym("load-acq"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("act")),
      int64_t{216}
    ),
    int64_t{0}
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("nx_a"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{8})
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("!="), al_sym("nx_a"), int64_t{0}),
      sexp(al_sym("!="), al_sym("nx_a"), al_sym("act")),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nx_a")),
          int64_t{24}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nx_a")),
          int64_t{32}
        ),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("nx2"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nx_a")),
            int64_t{56}
          )
        ),
        sexp(
          al_sym("ql_io"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cw")),
              int64_t{152}
            ),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("ntc_io"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nx_a")),
            int64_t{32}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("nx_a")),
        int64_t{56},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{8},
        al_sym("nx2")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{152},
        al_sym("ql_io")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ql_io"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("<="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc_io"), int64_t{128064})),
                int64_t{0}
              ),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc_io"), int64_t{127936})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc_io"), int64_t{130304})),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("cw")),
            int64_t{160},
            int64_t{1}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("nx2"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("cw")),
          int64_t{16},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{16},
        int64_t{5}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{120},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{120}
          ),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("act")),
        int64_t{128},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc_io"), int64_t{122896})),
        int64_t{0},
        al_sym("cw")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("nx_a")),
        int64_t{16},
        int64_t{1}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc_io"), int64_t{122912})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc_io"), int64_t{122928})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ntc_io"), int64_t{122880})),
        int64_t{0},
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("nx_a")),
              int64_t{192}
            ),
            int64_t{2}
          ),
          int64_t{0},
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slice_budget")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{88},
        al_sym("nx_a")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{96},
        sexp(al_sym("-"), al_sym("cw"), int64_t{64})
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("cw")),
        int64_t{120},
        sexp(al_sym("+"), al_sym("stk_io"), int64_t{1})
      ),
      sexp(al_sym("set!"), al_sym("handed_io"), int64_t{1}),
      sexp(
        al_sym("call-void"),
        "rt_acr_ctx_switch",
        sexp(al_sym("+"), al_sym("act"), int64_t{24}),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nx_a")),
          int64_t{24}
        ),
        al_sym("ntc_io")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w2_io"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("w2_io"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("pr_io"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w2_io")),
                  int64_t{96}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("pr_io"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w2_io")),
                  int64_t{96},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("pr_io")),
                  int64_t{64},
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
          al_sym("!="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{128}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{128},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{216}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("xchg"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{216},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{192}
          ),
          int64_t{2}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122880})
          ),
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("cw")),
      int64_t{0},
      int64_t{0}
    )
  )), sexp(
    al_sym("store-rel"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("cw")),
    int64_t{0},
    int64_t{0}
  )))))), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("handed_io"), int64_t{0}),
    sexp(al_sym("call-void"), "rt_acr_park_wait_io", al_sym("act"))
  )));
}

/// Return the adaptive post-run spin form (brief <=8w pre-spin + single-spinner acr_idle_spinner slot).
[[nodiscard]] AlVal xa_acr_links_worker_spin() {
  return sexp(al_sym("if"), sexp(
    al_sym("and"),
    sexp(al_sym("=="), al_sym("act"), int64_t{0}),
    sexp(al_sym("!="), al_sym("ran"), int64_t{0}),
    sexp(al_sym("=="), al_sym("sim"), int64_t{0})
  ), sexp(al_sym("let"), sexp(sexp(al_sym("spin_ok"), al_sym("i64"), int64_t{1})), sexp(
    al_sym("impl"),
    sexp(al_sym("acr-no-reactor"), sexp(al_sym("progn"))),
    sexp(
      al_sym("portable"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_reactor_shard_has_waiters", al_sym("w")),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pdl_i")),
              int64_t{0}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("set!"), al_sym("spin_ok"), int64_t{0})
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("spin_ok"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("sp"), al_sym("i64"), int64_t{0}),
        sexp(
          al_sym("nw_sp"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nworkers")),
            int64_t{0}
          )
        ),
        sexp(al_sym("spa"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_idle_spinner"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">"), al_sym("nw_sp"), int64_t{1}),
          sexp(al_sym("<="), al_sym("nw_sp"), int64_t{8})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ps"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("ps"), int64_t{512}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{80}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{8}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym(">"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064})),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127936})),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("break"))
            ),
            sexp(al_sym("spin-hint")),
            sexp(al_sym("set!"), al_sym("ps"), sexp(al_sym("+"), al_sym("ps"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{80}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{8}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064})),
                  int64_t{0}
                ),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127936})),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("continue"))
          )
        )
      ),
      sexp(
        al_sym("xchg"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("spa")),
        int64_t{0},
        al_sym("w")
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("sp"), int64_t{4096}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{80}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("w")),
                int64_t{8}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304})),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064})),
                int64_t{0}
              ),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127936})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("spa")),
                int64_t{0}
              ),
              al_sym("w")
            )
          ),
          sexp(al_sym("break"))
        ),
        sexp(al_sym("spin-hint")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sp"), int64_t{255}), int64_t{255}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("act"),
              sexp(al_sym("call"), "rt_acr_try_steal", al_sym("w"), int64_t{0})
            ),
            sexp(al_sym("if"), sexp(al_sym("!="), al_sym("act"), int64_t{0}), sexp(al_sym("break")))
          )
        ),
        sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("sp"), int64_t{1}))
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("_sp_old"), al_sym("i64")), sexp(al_sym("_sp_ok"), al_sym("b1"))),
        sexp(
          al_sym("cas"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("spa")),
          int64_t{0},
          al_sym("w"),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{80}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{8}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{130304})),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{128064})),
                  int64_t{0}
                ),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{127936})),
                  int64_t{0}
                )
              )
            )
          ),
          sexp(al_sym("continue"))
        )
      )
    )
  )));
}

/// Return the ACR supervision and remote-monitor runtime routines in manifest order.
[[nodiscard]] AlVal xa_acr_links_routines() {
  return xa_append_fast(
    xa_acr_links_link_nodes(),
    xa_append_fast(
      xa_acr_links_exit_delivery(),
      xa_append_fast(
        xa_acr_links_link_api(),
        xa_append_fast(
          xa_acr_links_exit_propagation(),
          xa_append_fast(
            xa_acr_links_remote_monitor_nodes(),
            xa_append_fast(
              xa_acr_links_remote_monitor_delivery(),
              xa_append_fast(
                xa_acr_links_remote_monitor_cleanup(),
                xa_append_fast(
                  xa_acr_links_remote_watcher_registry(),
                  xa_append_fast(
                    xa_acr_links_remote_watch_exit(),
                    xa_append_fast(
                      xa_acr_links_glane_routines(),
                      xa_append_fast(
                        xa_acr_links_fast_helpers(),
                        xa_append_fast(
                          xa_acr_links_park_direct(),
                          xa_append_fast(
                            xa_acr_links_fast_msg(),
                            xa_append_fast(
                              xa_acr_links_nur_pool_core(),
                              xa_append_fast(
                                xa_acr_links_nur_pool_maint(),
                                xa_append_fast(
                                  xa_acr_links_slab_hyst(),
                                  xa_append_fast(xa_acr_links_inbox_core(), xa_acr_links_inbox_ops())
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
      )
    )
  );
}

/// Return the exact signature allowlist matching every (routine ...) in xa-acr-links-routines.
[[nodiscard]] AlVal xa_acr_links_expected_sigs() {
  return al_list(
    al_list("rt_acr_otp_link_has_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_otp_link_remove_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_otp_link_remove_lid_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_otp_link_mark_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_otp_link_unmark_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_otp_force_exit", al_list("i64"), nullptr),
    al_list("rt_acr_otp_deliver_exit_sym", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_link", al_list("val"), al_list("val")),
    al_list("rt_acr_unlink", al_list("val"), al_list("val")),
    al_list("rt_acr_pid_alive", al_list("val"), al_list("val")),
    al_list("rt_acr_trap_exit", al_list("val"), al_list("val")),
    al_list("rt_acr_exit_signal", al_list("val", "val"), al_list("val")),
    al_list("rt_acr_propagate_links", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_conn_alloc", nullptr, al_list("i64")),
    al_list("rt_acr_conn_release", al_list("i64"), nullptr),
    al_list("rt_acr_conn_close", al_list("i64"), nullptr),
    al_list("rt_acr_rmon_alloc", nullptr, al_list("i64")),
    al_list("rt_acr_rmon_free", al_list("i64"), nullptr),
    al_list(
      "rt_acr_rmon_add",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_rmon_take_node", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_deliver_rmon_down", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_rmon_handle_down", al_list("i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_rmon_flush_node_gen", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_rmon_purge_watcher", al_list("i64"), nullptr),
    al_list("rt_acr_rwatch_alloc", nullptr, al_list("i64")),
    al_list("rt_acr_rwatch_free", al_list("i64"), nullptr),
    al_list(
      "rt_acr_rwatch_attach",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_rwatch_remove", al_list("i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_rwatch_purge_conn", al_list("i64"), nullptr),
    al_list("rt_acr_rwatch_on_exit", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_demonitor", al_list("val"), al_list("val")),
    al_list("rt_acr_mlane_ret_one", al_list("i64"), nullptr),
    al_list("rt_acr_mlane_free_list", al_list("i64"), nullptr),
    al_list("rt_acr_glane_wake", al_list("i64"), nullptr),
    al_list("rt_acr_glane_push", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_glane_spill_locked", al_list("i64"), al_list("i64")),
    al_list("rt_acr_alloc_lid", nullptr, al_list("i64")),
    al_list("rt_acr_wsc_set", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_wsc_clear", al_list("i64"), nullptr),
    al_list("rt_acr_nursery_direct_p", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_park_evac_direct", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_deliver_imm_wake", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_deliver_imm_fast", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_recv_stash_take", nullptr, al_list("val")),
    al_list("rt_acr_recv_stash_put", al_list("val"), al_list("val")),
    al_list("rt_acr_pool_lock", al_list("i64"), nullptr),
    al_list("rt_acr_nur_bucket", al_list("i64"), al_list("i64")),
    al_list("rt_acr_nur_pool_cap", nullptr, al_list("i64")),
    al_list("rt_acr_nur_pool_reserve", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_nur_alloc", al_list("i64"), al_list("i64")),
    al_list("rt_acr_nur_free", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_nur_keep_floor", nullptr, al_list("i64")),
    al_list("rt_acr_nur_bkt_idle", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_nur_trim_due", nullptr, al_list("i64")),
    al_list("rt_acr_nur_pool_trim_idle", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_nur_pool_drain", nullptr, nullptr),
    al_list("rt_acr_slab_trim_ready", nullptr, al_list("i64")),
    al_list("rt_acr_slab_trim_due", nullptr, al_list("i64")),
    al_list("rt_acr_cap_trim_ready", nullptr, al_list("i64")),
    al_list("rt_acr_cap_trim_due", nullptr, al_list("i64")),
    al_list("rt_acr_all_trim_due", nullptr, al_list("i64")),
    al_list("rt_acr_inbox_push", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_inbox_wake", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_inbox_drain", al_list("i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_inbox_steal",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_deliver_remote_lf",
      al_list("i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_spawn_enqueue", al_list("i64", "i64", "i64"), nullptr)
  );
}

