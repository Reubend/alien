// [Alien pure view (cpp) | 21 fns, 0 structs | 0 effectful]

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

/// Part 01 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_unlock_locks.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_guard_part_01() {
  return sexp(sexp(al_sym("routine"), "rt_sb_unlock_locks", sexp(sexp(al_sym("msg"), al_sym("val"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
      sexp(
        al_sym("locks"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{432})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("locks"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{4}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{8}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{16}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ux_fd_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{32}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{64}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_peer_lock")),
            int64_t{0},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{432})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{440})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{456})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{464})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{472})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{496})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{504})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63400})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65528})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("jht"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("jhsz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
        int64_t{0},
        sexp(nullptr)
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("jht"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("jht"), al_sym("jhsz"))
      )
    ),
    sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
    sexp(al_sym("tc-store"), al_sym("mv-count"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("mv"),
          al_sym("ptr"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{232}))
        )
      ),
      sexp(al_sym("store"), al_sym("val"), al_sym("mv"), int64_t{0}, sexp(nullptr)),
      sexp(al_sym("store"), al_sym("val"), al_sym("mv"), int64_t{8}, sexp(nullptr)),
      sexp(al_sym("store"), al_sym("val"), al_sym("mv"), int64_t{16}, sexp(nullptr)),
      sexp(al_sym("store"), al_sym("val"), al_sym("mv"), int64_t{24}, sexp(nullptr))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("stop_node"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63408})),
              int64_t{0}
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
                al_sym("node"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("node"), int64_t{0}),
                sexp(al_sym("=="), al_sym("node"), al_sym("stop_node"))
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554352})),
                  int64_t{0}
                ),
                int64_t{1}
              ),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554360})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554368})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554376})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554384})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554392})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554400})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nxt"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424})),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
                int64_t{0},
                al_sym("nxt")
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("node"), int64_t{33554432})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("maddr"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("msz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("maddr"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("maddr"), al_sym("msz"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ebuf"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("esz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("ebuf"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ebuf"), al_sym("esz"))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("fdp1"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fdp1"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("close"), sexp(al_sym("-"), al_sym("fdp1"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("pjob"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69656})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("pmbytes"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69664})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("pout"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69672})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("pcnt"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69680})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("pidx"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69688})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69656})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69664})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69672})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69680})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69688})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("pout"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("i"), al_sym("i64"), al_sym("pidx"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("pcnt")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("pout")),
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
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("e"), int64_t{7}), int64_t{1}),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("e"), int64_t{7}), int64_t{3})
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w2p_msg_free",
                  sexp(al_sym("and"), al_sym("e"), int64_t{-8})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("pjob"), int64_t{0}),
          sexp(al_sym("!="), al_sym("pmbytes"), int64_t{0})
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("pjob"), al_sym("pmbytes"))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("fblk"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69696})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69696})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("!="), al_sym("fblk"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nxt_fblk"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fblk")),
                int64_t{72}
              )
            ),
            sexp(
              al_sym("fenv"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fblk")),
                int64_t{32}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("fblk")),
            int64_t{72},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("fenv"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fblk")),
                int64_t{32},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("fenv"))
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("fenc"), al_sym("i64")), sexp(al_sym("fok"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_w2p_pool_try_enc", al_sym("msg"), int64_t{1}),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fblk")),
              int64_t{40},
              al_sym("fenc")
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("fblk")),
            int64_t{0},
            int64_t{3}
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("futex"),
            al_sym("fblk"),
            int64_t{129},
            int64_t{2147483647},
            int64_t{0},
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("fblk")),
          sexp(al_sym("set!"), al_sym("fblk"), al_sym("nxt_fblk"))
        )
      )
    )
  )));
}

/// Part 02 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_unwind_try_jit + rt_fatal_str.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_guard_part_02() {
  return sexp(sexp(al_sym("routine"), "rt_w2s_unwind_try_jit", sexp(sexp(al_sym("msg_in"), al_sym("val"))), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"), sexp(al_sym("let"), sexp(
    sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
    sexp(
      al_sym("stop_node"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3}),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{63408})
          ),
          int64_t{0}
        ),
        int64_t{0}
      )
    ),
    sexp(al_sym("msg"), al_sym("val"), al_sym("msg_in"))
  ), sexp(al_sym("while"), sexp(al_sym("=="), int64_t{1}, int64_t{1}), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("node"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("node"), int64_t{0}),
        sexp(al_sym("=="), al_sym("node"), al_sym("stop_node"))
      ),
      sexp(al_sym("break"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554352})),
          int64_t{0}
        ),
        int64_t{1}
      ),
      sexp(al_sym("break"))
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
      int64_t{0},
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554360})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
      int64_t{0},
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554368})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
      int64_t{0},
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554376})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
      int64_t{0},
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554384})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
      int64_t{0},
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554392})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
      int64_t{0},
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554400})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("nxt"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
        int64_t{0},
        al_sym("nxt")
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("maddr"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("msz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("maddr"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("maddr"), al_sym("msz"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ebuf"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("esz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("ebuf"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ebuf"), al_sym("esz"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("fdp1"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fdp1"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("close"), sexp(al_sym("-"), al_sym("fdp1"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
      int64_t{0},
      al_sym("node")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
      int64_t{0},
      int64_t{33554432}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{472})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65528})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("stash0"), al_sym("val"), sexp(al_sym("tc-load"), al_sym("root-stash")))),
      sexp(al_sym("tc-store"), al_sym("root-stash"), sexp(nullptr)),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{7}),
          int64_t{4}
        ),
        sexp(al_sym("set!"), al_sym("msg"), sexp(al_sym("data"), "rt_d_w2s_msg_clo_jit"))
      ),
      sexp(
        al_sym("set!"),
        al_sym("msg"),
        sexp(
          al_sym("call"),
          "rt_jit_evacuate_val",
          al_sym("msg"),
          al_sym("node"),
          sexp(al_sym("+"), al_sym("node"), int64_t{33554432})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("stash0")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sw"), int64_t{7}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("root-stash"), al_sym("stash0")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{4}),
              sexp(
                al_sym("tc-store"),
                al_sym("root-stash"),
                sexp(
                  al_sym("call"),
                  "rt_jit_evacuate_val",
                  al_sym("stash0"),
                  al_sym("node"),
                  sexp(al_sym("+"), al_sym("node"), int64_t{33554432})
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
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("node"), int64_t{33554432})
  )), sexp(al_sym("ret"), al_sym("msg")))), sexp(
    al_sym("routine"),
    "rt_fatal_str",
    sexp(sexp(al_sym("msg"), al_sym("val"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
    sexp(al_sym("call-void"), "rt_restore_heap_regs"),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base")))
            )
          ),
          sexp(al_sym("tc-store"), al_sym("stack-limit"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tc"), int64_t{416}, sexp(al_sym("hp-get"))),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("orig_hl"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("tc"), int64_t{368})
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
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{3}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("node"),
                  al_sym("i64"),
                  sexp(al_sym("val->i64"), sexp(al_sym("tc-load"), al_sym("jit-chain")))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("node"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    al_sym("node"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("tc"), int64_t{63408})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("msg"),
                  sexp(al_sym("call"), "rt_w2s_unwind_try_jit", al_sym("msg"))
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_sb_unlock_locks", al_sym("msg")),
          sexp(al_sym("call-void"), "rt_sb_longjmp", al_sym("msg")),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("act_catch"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base"))),
            int64_t{63392}
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("act_catch"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("av"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
          sexp(al_sym("store"), al_sym("val"), al_sym("av"), int64_t{0}, al_sym("msg")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("_ign"),
                al_sym("val"),
                sexp(
                  al_sym("call-rt"),
                  "rt_jit_invoke_tramp",
                  al_sym("act_catch"),
                  int64_t{1},
                  sexp(al_sym("ptr->i64"), al_sym("av")),
                  int64_t{0},
                  int64_t{0},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
            sexp(al_sym("ret"))
          )
        )
      )
    ),
    sexp(
      al_sym("call-void"),
      "rt_write_cstr",
      int64_t{2},
      sexp(al_sym("data"), "rt_d_err_pfx")
    ),
    sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("msg")),
    sexp(al_sym("call-void"), "rt_fatal_nl", al_sym("msg")),
    sexp(al_sym("call-void"), "rt_print_backtrace"),
    sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
    sexp(al_sym("ret"))
  ));
}

/// Part 03 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_b_error .. rt_w2s_error_uncaught.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_guard_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_error",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv")))),
        sexp(al_sym("call-void"), "rt_restore_heap_regs"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sb"), int64_t{0}),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_error_uncaught",
              al_sym("argc"),
              sexp(al_sym("i64->ptr"), al_sym("av"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_error"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("argc"), int64_t{1}),
            sexp(
              al_sym("tailcall"),
              "rt_w2s_error_join_fatal",
              al_sym("argc"),
              sexp(al_sym("i64->ptr"), al_sym("av"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("msg"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("av")), int64_t{0})
              ),
              sexp(
                al_sym("tg"),
                al_sym("i64"),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("msg")), int64_t{7})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
              sexp(al_sym("tailcall"), "rt_fatal_str", al_sym("msg"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
                sexp(al_sym("!="), al_sym("tg"), int64_t{3}),
                sexp(al_sym("!="), al_sym("tg"), int64_t{7})
              ),
              sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_sb_err"))
            ),
            sexp(al_sym("tailcall"), "rt_w2s_error_format", al_sym("msg"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_error_format",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_b_format_sexp", al_sym("msg"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_fatal_str", al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_error_join_fatal",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2s_error_join", al_sym("argc"), al_sym("argv"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_fatal_str", al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_error_join",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_msg_error"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tg"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("av")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{0}
                      )
                    ),
                    int64_t{7}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("tg"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("tg"), int64_t{2}),
                  sexp(al_sym("!="), al_sym("tg"), int64_t{3}),
                  sexp(al_sym("!="), al_sym("tg"), int64_t{7})
                ),
                sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_w2s_msg_sb_err"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("acc"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w2s_error_part",
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("av")), int64_t{0})
              )
            ),
            sexp(al_sym("j"), al_sym("i64"), int64_t{1})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("argc")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_str_append2", al_sym("acc"), sexp(al_sym("data"), "rt_d_sp"))
                ),
                sexp(
                  al_sym("part"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_w2s_error_part",
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("av")),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("call"), "rt_str_append2", al_sym("sp"), al_sym("part"))
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("acc"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_error_part",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("x")), int64_t{7}),
          int64_t{2}
        ),
        sexp(al_sym("ret"), al_sym("x"))
      ),
      sexp(al_sym("tailcall"), "rt_b_format_sexp", al_sym("x"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_error_uncaught",
      sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("act_catch"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base"))),
              int64_t{63392}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("act_catch"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("msg"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w2s_error_join", al_sym("argc"), al_sym("argv"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("av"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
              sexp(al_sym("store"), al_sym("val"), al_sym("av"), int64_t{0}, al_sym("msg")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("_ign"),
                    al_sym("val"),
                    sexp(
                      al_sym("call-rt"),
                      "rt_jit_invoke_tramp",
                      al_sym("act_catch"),
                      int64_t{1},
                      sexp(al_sym("ptr->i64"), al_sym("av")),
                      int64_t{0},
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
                sexp(al_sym("ret"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("av_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("call-void"),
          "rt_write_cstr",
          int64_t{2},
          sexp(al_sym("data"), "rt_d_err_pfx")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("argc"), int64_t{0}),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "rt_d_msg_error")
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("i"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_sp"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("arg"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("av_i")),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("arg")), int64_t{7}),
                int64_t{2}
              ),
              sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("arg")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("s"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_format_sexp", al_sym("arg"))
                  )
                ),
                sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("s"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
        sexp(al_sym("call-void"), "rt_print_backtrace"),
        sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Part 04 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_stack_err .. rt_sb_chk_cap.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_guard_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_sb_stack_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_sb_stack"))
      ),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_msg_stk_ovf"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sandbox_stack_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_sb_stack"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sandbox_fuel_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_sb_fuel"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sandbox_mem_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{424})),
          int64_t{0},
          int64_t{1}
        )
      ),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_sb_mem"))
    ),
    sexp(
      al_sym("routine"),
      "rt_sandbox_tick",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("tc"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("tc-load"), al_sym("base")))
            ),
            sexp(
              al_sym("f"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("tc"), int64_t{328}),
                int64_t{1}
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tc"), int64_t{328}, al_sym("f")),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("f"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_sandbox_fuel_err")
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("slim"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("stack-limit")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("slim"), int64_t{0}),
            sexp(al_sym("u<="), sexp(al_sym("fp-get")), al_sym("slim"))
          ),
          sexp(al_sym("call-void"), "rt_sb_stack_err")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_sb_chk_cap",
      sexp(sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("need"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), al_sym("need")),
              al_sym("need")
            )
          ),
          sexp(al_sym("call-void"), "rt_sb_cap_err")
        )
      )
    )
  );
}

/// Part 05 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_alloc_slow.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_guard_part_05() {
  return sexp(sexp(al_sym("routine"), "rt_alloc_slow", sexp(sexp(al_sym("nbytes"), al_sym("i64"))), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("if"),
    sexp(al_sym("u>"), al_sym("nbytes"), int64_t{536870912}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_prim_oob"),
      sexp(al_sym("ret"), int64_t{0})
    )
  ), sexp(al_sym("let*"), sexp(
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
    sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("tc_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc"))),
        sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
        sexp(
          al_sym("sbhp"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{408})
        ),
        sexp(al_sym("used"), al_sym("i64"), sexp(al_sym("-"), al_sym("cur_hp"), al_sym("sbhp"))),
        sexp(
          al_sym("mlft"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{336})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("used"), al_sym("mlft")),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("sz"), al_sym("rem")),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("nrem"), al_sym("i64"), sexp(al_sym("-"), al_sym("rem"), al_sym("sz"))),
            sexp(
              al_sym("orig_hl"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{368})
            ),
            sexp(
              al_sym("avail"),
              al_sym("i64"),
              sexp(al_sym("-"), al_sym("orig_hl"), al_sym("cur_hp"))
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{336}, al_sym("nrem")),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("sz"), al_sym("avail")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nhp"), al_sym("i64"), sexp(al_sym("+"), al_sym("cur_hp"), al_sym("sz")))),
              sexp(al_sym("hp-set"), al_sym("nhp")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{408}, al_sym("nhp")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{416}, al_sym("nhp")),
              sexp(
                al_sym("hl-set"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("nrem"), sexp(al_sym("-"), al_sym("avail"), al_sym("sz"))),
                  sexp(al_sym("+"), al_sym("nhp"), al_sym("nrem")),
                  al_sym("orig_hl")
                )
              ),
              sexp(al_sym("ret"), al_sym("cur_hp"))
            )
          ),
          sexp(al_sym("hl-set"), al_sym("orig_hl"))
        )
      )
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("c0"), al_sym("i64"), sexp(al_sym("hp-get"))),
    sexp(al_sym("l0"), al_sym("i64"), sexp(al_sym("hl-get"))),
    sexp(al_sym("n0"), al_sym("i64"), sexp(al_sym("+"), al_sym("c0"), al_sym("sz")))
  ), sexp(al_sym("if"), sexp(
    al_sym("and"),
    sexp(
      al_sym("not"),
      sexp(
        al_sym("and"),
        sexp(al_sym("u>="), al_sym("n0"), al_sym("c0")),
        sexp(al_sym("u<="), al_sym("n0"), al_sym("l0"))
      )
    ),
    sexp(
      al_sym("or"),
      sexp(al_sym("u<"), al_sym("n0"), al_sym("c0")),
      sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1s_arena_grow", al_sym("n0")), int64_t{0})
    )
  ), sexp(
    al_sym("progn"),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2s_large_old_p", al_sym("sz")), int64_t{0}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sbm"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(
            al_sym("ac"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122992})),
                int64_t{0}
              ),
              int64_t{1048575}
            )
          ),
          sexp(al_sym("nsz0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
          sexp(al_sym("adep"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth"))),
          sexp(
            al_sym("ac_lim"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("adep"), int64_t{0}),
              sexp(al_sym("-"), al_sym("ac"), sexp(al_sym("shr"), al_sym("ac"), int64_t{2})),
              sexp(al_sym("shr"), al_sym("ac"), int64_t{1})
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
            sexp(al_sym("!="), al_sym("ac"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("nsz0"), al_sym("ac")),
            sexp(al_sym("u<="), al_sym("sz"), int64_t{131072}),
            sexp(al_sym("u<="), al_sym("sz"), al_sym("ac_lim")),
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
              sexp(al_sym("=="), al_sym("sbm"), int64_t{0}),
              sexp(al_sym("=="), al_sym("sbm"), int64_t{3})
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{123000})),
              int64_t{0},
              al_sym("sz")
            ),
            sexp(al_sym("call-void"), "rt_gc_entry"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{123000})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("cg"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(al_sym("lg"), al_sym("i64"), sexp(al_sym("hl-get"))),
                sexp(al_sym("ng"), al_sym("i64"), sexp(al_sym("+"), al_sym("cg"), al_sym("sz"))),
                sexp(al_sym("nsz1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size"))),
                sexp(
                  al_sym("nlim"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("adep"), int64_t{0}),
                    sexp(al_sym("-"), al_sym("nsz1"), sexp(al_sym("shr"), al_sym("nsz1"), int64_t{2})),
                    sexp(al_sym("shr"), al_sym("nsz1"), int64_t{1})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("ng"), al_sym("cg")),
                  sexp(al_sym("u<="), al_sym("ng"), al_sym("lg")),
                  sexp(al_sym("u<="), al_sym("sz"), al_sym("nlim"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("hp-set"), al_sym("ng")),
                  sexp(al_sym("ret"), al_sym("cg"))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sbm"), int64_t{2}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tc")),
            int64_t{408},
            sexp(al_sym("hp-get"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("lp"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w2s_alloc_old_large", al_sym("sz"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sbm"), int64_t{2}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tc_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc"))),
                sexp(al_sym("lhp"), al_sym("i64"), sexp(al_sym("hp-get"))),
                sexp(
                  al_sym("lhl0"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{368})
                ),
                sexp(
                  al_sym("lhl"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("lhl0"), int64_t{0}),
                    sexp(al_sym("hl-get")),
                    al_sym("lhl0")
                  )
                ),
                sexp(
                  al_sym("lmlft"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{336})
                ),
                sexp(
                  al_sym("lavail"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("lhl"), al_sym("lhp")),
                    sexp(al_sym("-"), al_sym("lhl"), al_sym("lhp")),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{368}, al_sym("lhl")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{408}, al_sym("lhp")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{416}, al_sym("lhp")),
              sexp(
                al_sym("hl-set"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("lmlft"), al_sym("lavail")),
                  sexp(al_sym("+"), al_sym("lhp"), al_sym("lmlft")),
                  al_sym("lhl")
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("lp"))
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_gc_entry"),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("c1"), al_sym("i64"), sexp(al_sym("hp-get"))),
        sexp(al_sym("l1"), al_sym("i64"), sexp(al_sym("hl-get"))),
        sexp(al_sym("n1"), al_sym("i64"), sexp(al_sym("+"), al_sym("c1"), al_sym("sz")))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("not"),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("n1"), al_sym("c1")),
              sexp(al_sym("u<="), al_sym("n1"), al_sym("l1"))
            )
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_w1s_nursery_lift", al_sym("n1")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_gc_grow_for", al_sym("sz")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("c2"), al_sym("i64"), sexp(al_sym("hp-get"))),
              sexp(al_sym("l2"), al_sym("i64"), sexp(al_sym("hl-get"))),
              sexp(al_sym("n2"), al_sym("i64"), sexp(al_sym("+"), al_sym("c2"), al_sym("sz")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("not"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("u>="), al_sym("n2"), al_sym("c2")),
                  sexp(al_sym("u<="), al_sym("n2"), al_sym("l2"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        )
      )
    )
  ))), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("hp-get"))),
      sexp(al_sym("np"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("sz")))
    ),
    sexp(al_sym("hp-set"), al_sym("np")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc_p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc"))),
          sexp(al_sym("nhl"), al_sym("i64"), sexp(al_sym("hl-get"))),
          sexp(
            al_sym("mlft2"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("tc_p"), int64_t{336})
          ),
          sexp(al_sym("avail2"), al_sym("i64"), sexp(al_sym("-"), al_sym("nhl"), al_sym("np")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{368}, al_sym("nhl")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{408}, al_sym("np")),
        sexp(al_sym("store"), al_sym("i64"), al_sym("tc_p"), int64_t{416}, al_sym("np")),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("mlft2"), al_sym("avail2")),
          sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("np"), al_sym("mlft2")))
        )
      )
    ),
    sexp(al_sym("ret"), al_sym("p"))
  ))));
}

/// Part 06 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_large_old_p .. rt_w2s_rem_push_obj.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_guard_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_large_old_p",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nsz"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-size")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("nsz"), int64_t{0}),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("nursery-start")), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("lim"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{122888})),
                      int64_t{0}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("-"), al_sym("nsz"), sexp(al_sym("shr"), al_sym("nsz"), int64_t{2})),
                sexp(al_sym("shr"), al_sym("nsz"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("sz"), al_sym("lim")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<"), al_sym("nsz"), int64_t{4194304}),
              sexp(al_sym("u>"), al_sym("sz"), sexp(al_sym("shl"), al_sym("nsz"), int64_t{2}))
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_alloc_old_large",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_old_alloc", al_sym("sz")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2}),
          sexp(
            al_sym("memset"),
            sexp(al_sym("i64->ptr"), al_sym("p")),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            al_sym("sz")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("sz"), int64_t{8}), int64_t{16})
        ),
        sexp(al_sym("call-void"), "rt_w2s_rem_push_obj", al_sym("p")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("ad"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("ad"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("ent"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{63424}),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("ad"), int64_t{1}), int64_t{5})
                  )
                ),
                sexp(
                  al_sym("fl"),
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
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ent")),
                int64_t{16},
                sexp(al_sym("or"), al_sym("fl"), int64_t{2})
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("p"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_rem_push_obj",
      sexp(sexp(al_sym("obj"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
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
            al_sym("or"),
            sexp(al_sym("=="), al_sym("buf"), int64_t{0}),
            sexp(al_sym(">="), al_sym("cnt"), al_sym("cap"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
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
              sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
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
            sexp(al_sym("set!"), al_sym("buf"), al_sym("m")),
            sexp(al_sym("tc-store"), al_sym("remset-buf"), al_sym("m")),
            sexp(al_sym("tc-store"), al_sym("remset-cap"), al_sym("ncap"))
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("buf")),
          al_sym("cnt"),
          int64_t{8},
          int64_t{0},
          sexp(al_sym("or"), al_sym("obj"), int64_t{1})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("remset-count"),
          sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
        )
      )
    )
  );
}

/// Returns Wave 2 Sandbox abort/unwind guards (lock cleanup, rt_fatal_str, rt_b_error),
/// fuel/stack/memory-budget traps, capability checks, and sandbox-aware rt_alloc_slow.
[[nodiscard]] AlVal xa_air_rt_w2s_guard_routines() {
  return xa_air_rt_w2s_concat(
    al_list(
      xa_air_rt_w2s_guard_part_01(),
      xa_air_rt_w2s_guard_part_02(),
      xa_air_rt_w2s_guard_part_03(),
      xa_air_rt_w2s_guard_part_04(),
      xa_air_rt_w2s_guard_part_05(),
      xa_air_rt_w2s_guard_part_06()
    )
  );
}

/// Part 01 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_charge .. jev_memo_sync.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jev_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_jev_charge",
      sexp(sexp(al_sym("nbytes"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("left"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65528})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("left"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("nbytes"), al_sym("left")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"),
              sexp(al_sym("call-void"), "rt_sandbox_mem_err")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65528})),
              int64_t{0},
              sexp(al_sym("-"), al_sym("left"), al_sym("nbytes"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jev_depth_inc",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
                int64_t{0}
              ),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("d"), int64_t{256}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_depth")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
          int64_t{0},
          al_sym("d")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jev_depth_dec",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("d"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
            int64_t{0},
            sexp(al_sym("-"), al_sym("d"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jev_memo_end",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("ht"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("hbytes"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
          int64_t{0},
          sexp(nullptr)
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ht"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ht"), al_sym("hbytes"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jev_memo_sync",
      sexp(sexp(al_sym("ht"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("ep"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
              sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            al_sym("ep"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{32})
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("cap"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{0})
            ),
            sexp(
              al_sym("vlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{16})
            ),
            sexp(al_sym("slots"), al_sym("i64"), sexp(al_sym("+"), al_sym("ht"), int64_t{48})),
            sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("cap"), int64_t{1})),
            sexp(
              al_sym("vv"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("vv_p"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("vv")), int64_t{5})
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("memset"),
            sexp(al_sym("i64->ptr"), al_sym("slots")),
            int64_t{0},
            sexp(al_sym("shl"), al_sym("cap"), int64_t{4})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("vlen")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("orig"),
                  al_sym("val"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("vv_p")),
                    sexp(al_sym("shl"), al_sym("i"), int64_t{1}),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(al_sym("ek"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("orig"))),
                sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ek"), int64_t{3})),
                sexp(
                  al_sym("j"),
                  al_sym("i64"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("*"),
                      sexp(al_sym("xor"), al_sym("k"), sexp(al_sym("shr"), al_sym("k"), int64_t{30})),
                      int64_t{-7046029254386353131LL}
                    ),
                    al_sym("mask")
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("slots")),
                    sexp(al_sym("shl"), al_sym("j"), int64_t{4})
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("j"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("j"), int64_t{1}), al_sym("mask"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{4}))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slots")),
                  al_sym("off"),
                  al_sym("ek")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slots")),
                  sexp(al_sym("+"), al_sym("off"), int64_t{8}),
                  sexp(al_sym("+"), al_sym("i"), int64_t{1})
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ht")),
            int64_t{32},
            al_sym("ep")
          )
        )
      )
    )
  );
}

/// Part 02 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_memo_get, jev_memo_put.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jev_part_02() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w2s_jev_memo_get",
    sexp(sexp(al_sym("src_val"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val"), al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
        sexp(
          al_sym("ht"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ht"), int64_t{0}),
        sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_w2s_jev_memo_sync", al_sym("ht")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("key"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src_val"))),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{0})
          ),
          sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("cap"), int64_t{1})),
          sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("key"), int64_t{3})),
          sexp(
            al_sym("idx"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("*"),
                sexp(al_sym("xor"), al_sym("k"), sexp(al_sym("shr"), al_sym("k"), int64_t{30})),
                int64_t{-7046029254386353131LL}
              ),
              al_sym("mask")
            )
          ),
          sexp(al_sym("slots"), al_sym("i64"), sexp(al_sym("+"), al_sym("ht"), int64_t{48}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("idx"), int64_t{4})),
              sexp(
                al_sym("ek"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slots")),
                  al_sym("off")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ek"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("ek"), al_sym("key")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sidx"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("slots")),
                        sexp(al_sym("+"), al_sym("off"), int64_t{8})
                      ),
                      int64_t{1}
                    )
                  ),
                  sexp(
                    al_sym("vv"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("vv")), int64_t{5})
                    ),
                    sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("sidx"), int64_t{1}), int64_t{1}),
                    int64_t{8},
                    int64_t{16}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("idx"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), al_sym("mask"))
            )
          )
        ),
        sexp(al_sym("ret"), sexp(nullptr), int64_t{0})
      )
    )
  ), sexp(al_sym("routine"), "rt_w2s_jev_memo_put", sexp(sexp(al_sym("src_val"), al_sym("val")), sexp(al_sym("ev_val"), al_sym("val"))), al_sym("->"), nullptr, sexp(al_sym("let*"), sexp(
    sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
    sexp(
      al_sym("ht"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("ht"), int64_t{0}),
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
            int64_t{4096},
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
        sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_gc_oom"), sexp(al_sym("ret")))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("m")),
        int64_t{0},
        int64_t{128}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("m")),
        int64_t{8},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("m")),
        int64_t{16},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("m")),
        int64_t{24},
        int64_t{64}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("m")),
        int64_t{32},
        sexp(
          al_sym("+"),
          sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
          sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("m")),
        int64_t{40},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
        int64_t{0},
        al_sym("m")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
        int64_t{0},
        int64_t{4096}
      ),
      sexp(al_sym("set!"), al_sym("ht"), al_sym("m")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{1040})),
          sexp(al_sym("vpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("vpp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), int64_t{1040}, int64_t{8}), int64_t{104})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("vpp"), int64_t{8}, int64_t{128}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{128}),
          sexp(
            al_sym("storex"),
            al_sym("val"),
            al_sym("vpp"),
            al_sym("i"),
            int64_t{8},
            int64_t{16},
            sexp(nullptr)
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
          int64_t{0},
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("vp"), int64_t{5}))
        )
      )
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("cap"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{0})
      ),
      sexp(
        al_sym("cnt"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{8})
      ),
      sexp(
        al_sym("vlen"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{16})
      ),
      sexp(
        al_sym("vcap"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{24})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), al_sym("vlen"), al_sym("vcap")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("nvcap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("vcap"), int64_t{1})),
          sexp(al_sym("nlen"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nvcap"), int64_t{1})),
          sexp(
            al_sym("ntot"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("nvcap"), int64_t{4}))
          ),
          sexp(al_sym("nvp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("ntot"))),
          sexp(al_sym("nvpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("nvp"))),
          sexp(
            al_sym("old_vv"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("old_p"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("old_vv")), int64_t{5})
          ),
          sexp(al_sym("copy_cnt"), al_sym("i64"), sexp(al_sym("shl"), al_sym("vlen"), int64_t{1})),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("nvpp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("ntot"), int64_t{8}), int64_t{104})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("nvpp"), int64_t{8}, al_sym("nlen")),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("nlen")),
          sexp(
            al_sym("storex"),
            al_sym("val"),
            al_sym("nvpp"),
            al_sym("i"),
            int64_t{8},
            int64_t{16},
            sexp(nullptr)
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("copy_cnt")),
          sexp(
            al_sym("call-void"),
            "rt_rem_slot",
            sexp(
              al_sym("+"),
              al_sym("nvp"),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
            ),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("old_p")),
                al_sym("i"),
                int64_t{8},
                int64_t{16}
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
          int64_t{0},
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("nvp"), int64_t{5}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ht")),
          int64_t{24},
          al_sym("nvcap")
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_w2s_jev_memo_sync", al_sym("ht")),
    sexp(
      al_sym("if"),
      sexp(al_sym(">="), sexp(al_sym("shl"), al_sym("cnt"), int64_t{1}), al_sym("cap")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("old_bytes"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("new_bytes"),
            al_sym("i64"),
            sexp(al_sym("shl"), al_sym("old_bytes"), int64_t{1})
          ),
          sexp(al_sym("new_cap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1})),
          sexp(al_sym("nmask"), al_sym("i64"), sexp(al_sym("-"), al_sym("new_cap"), int64_t{1})),
          sexp(
            al_sym("nht"),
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
            sexp(al_sym("<="), al_sym("nht"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("nht"), int64_t{-4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"),
            sexp(al_sym("call-void"), "rt_gc_oom"),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nht")),
          int64_t{0},
          al_sym("new_cap")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nht")),
          int64_t{8},
          al_sym("cnt")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nht")),
          int64_t{16},
          al_sym("vlen")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nht")),
          int64_t{24},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{24})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nht")),
          int64_t{32},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ht")), int64_t{32})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("nht")),
          int64_t{40},
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("oslots"), al_sym("i64"), sexp(al_sym("+"), al_sym("ht"), int64_t{48})),
            sexp(al_sym("nslots"), al_sym("i64"), sexp(al_sym("+"), al_sym("nht"), int64_t{48})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("cap")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("i"), int64_t{4})),
                sexp(
                  al_sym("ek"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("oslots")),
                    al_sym("off")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ek"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("ev"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("oslots")),
                        sexp(al_sym("+"), al_sym("off"), int64_t{8})
                      )
                    ),
                    sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ek"), int64_t{3})),
                    sexp(
                      al_sym("j"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("*"),
                          sexp(al_sym("xor"), al_sym("k"), sexp(al_sym("shr"), al_sym("k"), int64_t{30})),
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
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("nslots")),
                        sexp(al_sym("shl"), al_sym("j"), int64_t{4})
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("j"),
                      sexp(al_sym("and"), sexp(al_sym("+"), al_sym("j"), int64_t{1}), al_sym("nmask"))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("noff"), al_sym("i64"), sexp(al_sym("shl"), al_sym("j"), int64_t{4}))),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("nslots")),
                      al_sym("noff"),
                      al_sym("ek")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("nslots")),
                      sexp(al_sym("+"), al_sym("noff"), int64_t{8}),
                      al_sym("ev")
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ht"), al_sym("old_bytes")),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
          int64_t{0},
          al_sym("nht")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
          int64_t{0},
          al_sym("new_bytes")
        ),
        sexp(al_sym("set!"), al_sym("ht"), al_sym("nht")),
        sexp(al_sym("set!"), al_sym("cap"), al_sym("new_cap"))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("sk"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("src_val"))),
        sexp(al_sym("mask"), al_sym("i64"), sexp(al_sym("-"), al_sym("cap"), int64_t{1})),
        sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("shr"), al_sym("sk"), int64_t{3})),
        sexp(
          al_sym("idx"),
          al_sym("i64"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("*"),
              sexp(al_sym("xor"), al_sym("k"), sexp(al_sym("shr"), al_sym("k"), int64_t{30})),
              int64_t{-7046029254386353131LL}
            ),
            al_sym("mask")
          )
        ),
        sexp(al_sym("slots"), al_sym("i64"), sexp(al_sym("+"), al_sym("ht"), int64_t{48})),
        sexp(
          al_sym("vv"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("vp"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("vv")), int64_t{5})
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("off"), al_sym("i64"), sexp(al_sym("shl"), al_sym("idx"), int64_t{4})),
            sexp(
              al_sym("ek"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slots")),
                al_sym("off")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ek"), al_sym("sk")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sidx"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("slots")),
                      sexp(al_sym("+"), al_sym("off"), int64_t{8})
                    ),
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  al_sym("vp"),
                  sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("sidx"), int64_t{4}))
                ),
                sexp(al_sym("val->i64"), al_sym("ev_val"))
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("ek"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  al_sym("vp"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("vlen"), int64_t{4}))
                ),
                al_sym("sk")
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  al_sym("vp"),
                  sexp(al_sym("+"), int64_t{24}, sexp(al_sym("shl"), al_sym("vlen"), int64_t{4}))
                ),
                sexp(al_sym("val->i64"), al_sym("ev_val"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ht")),
                int64_t{16},
                sexp(al_sym("+"), al_sym("vlen"), int64_t{1})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slots")),
                al_sym("off"),
                al_sym("sk")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("slots")),
                sexp(al_sym("+"), al_sym("off"), int64_t{8}),
                sexp(al_sym("+"), al_sym("vlen"), int64_t{1})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("ht")),
                int64_t{8},
                sexp(al_sym("+"), al_sym("cnt"), int64_t{1})
              ),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("idx"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}), al_sym("mask"))
          )
        )
      )
    )
  ))));
}

/// Part 03 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rawbox, jev_tagbox1, jev_map.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jev_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2s_jev_rawbox",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7})),
          sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), al_sym("tg")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("obj"), al_sym("lo")),
            sexp(al_sym("u>="), al_sym("obj"), al_sym("hi"))
          ),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
            ),
            sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr"), int64_t{8}))
          ),
          sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("totb")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), al_sym("tg"))
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("dst")),
              sexp(al_sym("i64->ptr"), al_sym("src")),
              al_sym("totb")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), al_sym("tg")))
                )
              ),
              sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("res")),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jev_tagbox1",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w2s_jev_depth_inc"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w0"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("obj0"), al_sym("i64"), sexp(al_sym("-"), al_sym("w0"), int64_t{5})),
          sexp(
            al_sym("in_jit"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("obj0"), al_sym("lo")),
                sexp(al_sym("u<"), al_sym("obj0"), al_sym("hi"))
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("in_jit"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("hdr0"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("obj0")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr0"), int64_t{8}))
            ),
            sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("totb")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                sexp(
                  al_sym("dv"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{5}))
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                sexp(al_sym("i64->ptr"), al_sym("obj0")),
                al_sym("totb")
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                int64_t{8},
                sexp(nullptr)
              ),
              sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("dv")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("f0"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("obj0")),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("f1"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("f0"), al_sym("lo"), al_sym("hi"))
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dv")), int64_t{5}),
                    int64_t{8}
                  ),
                  sexp(al_sym("val->i64"), al_sym("f1"))
                ),
                sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
                sexp(al_sym("ret"), al_sym("dv"))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("f0"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("obj0")),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("f1"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("f0"), al_sym("lo"), al_sym("hi"))
            ),
            sexp(
              al_sym("obj"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("val->i64"), al_sym("f1")),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("v")),
              sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
              sexp(al_sym("ret"), al_sym("v"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0}),
                  int64_t{8}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("totb")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                sexp(
                  al_sym("src"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                sexp(al_sym("i64->ptr"), al_sym("src")),
                al_sym("totb")
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(al_sym("+"), al_sym("dst"), int64_t{8}),
                sexp(al_sym("val->i64"), al_sym("f1"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("res"),
                    al_sym("val"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{5}))
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("res")),
                sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
                sexp(al_sym("ret"), al_sym("res"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2s_jev_map",
      sexp(
        sexp(al_sym("v"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w2s_jev_depth_inc"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("obj0"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
          ),
          sexp(
            al_sym("in_jit"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("obj0"), al_sym("lo")),
                sexp(al_sym("u<"), al_sym("obj0"), al_sym("hi"))
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("in_jit"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2s_jev_charge", int64_t{24}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24})),
                sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
                sexp(
                  al_sym("dv"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{5}))
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, int64_t{6312}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dp"),
                int64_t{8},
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("obj0")),
                  int64_t{8}
                )
              ),
              sexp(al_sym("store"), al_sym("val"), al_sym("dp"), int64_t{16}, sexp(nullptr)),
              sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("dv")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("r0"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), al_sym("obj0")),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("r1"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("r0"), al_sym("lo"), al_sym("hi"))
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dv")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("val->i64"), al_sym("r1"))
                ),
                sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
                sexp(al_sym("ret"), al_sym("dv"))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("r0"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("obj0")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("r1"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("r0"), al_sym("lo"), al_sym("hi"))
            ),
            sexp(
              al_sym("obj"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("val->i64"), al_sym("r1")),
              sexp(
                al_sym("val->i64"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("obj")),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("v")),
              sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
              sexp(al_sym("ret"), al_sym("v"))
            )
          ),
          sexp(al_sym("call-void"), "rt_w2s_jev_charge", int64_t{24}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24})),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
              ),
              sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, int64_t{6312}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("dp"),
              int64_t{8},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("src")), int64_t{8})
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(al_sym("+"), al_sym("dst"), int64_t{16}),
              sexp(al_sym("val->i64"), al_sym("r1"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{5}))
                )
              ),
              sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("res")),
              sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      )
    )
  );
}

/// Part 04 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_hnode, jev_vec.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jev_part_04() {
  return sexp(sexp(al_sym("routine"), "rt_w2s_jev_hnode", sexp(
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("lo"), al_sym("i64")),
    sexp(al_sym("hi"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w2s_jev_depth_inc"), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("obj0"),
        al_sym("i64"),
        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
      ),
      sexp(
        al_sym("hdr0"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("obj0")),
          int64_t{0}
        )
      ),
      sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("shr"), al_sym("hdr0"), int64_t{8})),
      sexp(
        al_sym("nslots"),
        al_sym("i64"),
        sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("totb"), int64_t{16}), int64_t{3})
      ),
      sexp(
        al_sym("in_jit"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("obj0"), al_sym("lo")),
            sexp(al_sym("u<"), al_sym("obj0"), al_sym("hi"))
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(al_sym("dv"), al_sym("val"), al_sym("v")),
      sexp(al_sym("cloned"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("k"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("in_jit"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("totb")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(
              al_sym("obj"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
            ),
            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dp"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dp"),
            int64_t{8},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nslots")),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              al_sym("dp"),
              al_sym("i"),
              int64_t{8},
              int64_t{16},
              sexp(nullptr)
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("dv"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{5}))
          ),
          sexp(al_sym("set!"), al_sym("cloned"), int64_t{1}),
          sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("dv"))
        )
      )
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("k"), al_sym("nslots")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("src_i"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
          ),
          sexp(
            al_sym("ov"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("src_i")),
              al_sym("k"),
              int64_t{8},
              int64_t{16}
            )
          ),
          sexp(
            al_sym("nv"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("ov"), al_sym("lo"), al_sym("hi"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cloned"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ov2"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  ),
                  al_sym("k"),
                  int64_t{8},
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("val->i64"), al_sym("nv")),
                sexp(al_sym("val->i64"), al_sym("ov2"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("totb")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                    sexp(
                      al_sym("src2"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                    ),
                    sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
                    sexp(al_sym("j"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("src2")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    int64_t{8},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("src2")),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("nslots")),
                    sexp(
                      al_sym("storex"),
                      al_sym("val"),
                      al_sym("dp"),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{16},
                      sexp(nullptr)
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("dv"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{5}))
                  ),
                  sexp(al_sym("set!"), al_sym("cloned"), int64_t{1}),
                  sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("k")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("el_j"),
                          al_sym("val"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("src2")),
                            al_sym("j"),
                            int64_t{8},
                            int64_t{16}
                          )
                        ),
                        sexp(
                          al_sym("dst_j"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dv")), int64_t{5})
                        )
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_rem_slot",
                        sexp(
                          al_sym("+"),
                          al_sym("dst_j"),
                          int64_t{16},
                          sexp(al_sym("*"), al_sym("j"), int64_t{8})
                        ),
                        sexp(al_sym("val->i64"), al_sym("el_j"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cloned"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dst_i"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dv")), int64_t{5})
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                al_sym("dst_i"),
                int64_t{16},
                sexp(al_sym("*"), al_sym("k"), int64_t{8})
              ),
              sexp(al_sym("val->i64"), al_sym("nv"))
            )
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("in_jit"), int64_t{0}),
      sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("dv"))
    ),
    sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
    sexp(al_sym("ret"), al_sym("dv"))
  )), sexp(al_sym("routine"), "rt_w2s_jev_vec", sexp(
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("lo"), al_sym("i64")),
    sexp(al_sym("hi"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w2s_jev_depth_inc"), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("obj0"),
        al_sym("i64"),
        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
      ),
      sexp(
        al_sym("n"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("obj0")),
          int64_t{8}
        )
      ),
      sexp(
        al_sym("totb"),
        al_sym("i64"),
        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
      ),
      sexp(
        al_sym("in_jit"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("obj0"), al_sym("lo")),
            sexp(al_sym("u<"), al_sym("obj0"), al_sym("hi"))
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(al_sym("dv"), al_sym("val"), al_sym("v")),
      sexp(al_sym("cloned"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("k"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("in_jit"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("totb")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("dp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("n")),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              al_sym("dp"),
              al_sym("i"),
              int64_t{8},
              int64_t{16},
              sexp(nullptr)
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("dv"),
            sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{5}))
          ),
          sexp(al_sym("set!"), al_sym("cloned"), int64_t{1}),
          sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("dv"))
        )
      )
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("k"), al_sym("n")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("src_i"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
          ),
          sexp(
            al_sym("ov"),
            al_sym("val"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("src_i")),
              al_sym("k"),
              int64_t{8},
              int64_t{16}
            )
          ),
          sexp(
            al_sym("nv"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("ov"), al_sym("lo"), al_sym("hi"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("cloned"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ov2"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  ),
                  al_sym("k"),
                  int64_t{8},
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("val->i64"), al_sym("nv")),
                sexp(al_sym("val->i64"), al_sym("ov2"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("totb")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                    sexp(
                      al_sym("src2"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                    ),
                    sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dst"))),
                    sexp(al_sym("j"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{104})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("n")),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("n")),
                    sexp(
                      al_sym("storex"),
                      al_sym("val"),
                      al_sym("dp"),
                      al_sym("j"),
                      int64_t{8},
                      int64_t{16},
                      sexp(nullptr)
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("dv"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("dst"), int64_t{5}))
                  ),
                  sexp(al_sym("set!"), al_sym("cloned"), int64_t{1}),
                  sexp(al_sym("set!"), al_sym("j"), int64_t{0}),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("j"), al_sym("k")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("el_j"),
                          al_sym("val"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(al_sym("i64->ptr"), al_sym("src2")),
                            al_sym("j"),
                            int64_t{8},
                            int64_t{16}
                          )
                        ),
                        sexp(
                          al_sym("dst_j"),
                          al_sym("i64"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dv")), int64_t{5})
                        )
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_rem_slot",
                        sexp(
                          al_sym("+"),
                          al_sym("dst_j"),
                          int64_t{16},
                          sexp(al_sym("*"), al_sym("j"), int64_t{8})
                        ),
                        sexp(al_sym("val->i64"), al_sym("el_j"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cloned"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dst_i"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dv")), int64_t{5})
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                al_sym("dst_i"),
                int64_t{16},
                sexp(al_sym("*"), al_sym("k"), int64_t{8})
              ),
              sexp(al_sym("val->i64"), al_sym("nv"))
            )
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("in_jit"), int64_t{0}),
      sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("dv"))
    ),
    sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
    sexp(al_sym("ret"), al_sym("dv"))
  )));
}

/// Part 05 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_pair_mark_clean .. jev_pair.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jev_part_05() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w2s_jev_pair_mark_clean",
    sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("clean_cnt"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("p"), al_sym("val"), al_sym("v")),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("clean_cnt")),
        sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("p"), al_sym("p")),
        sexp(
          al_sym("set!"),
          al_sym("p"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("p")), int64_t{1})
            ),
            int64_t{16}
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    ),
    sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
    sexp(al_sym("ret"), al_sym("v"))
  ), sexp(
    al_sym("routine"),
    "rt_w2s_jev_pair_copy_prefix",
    sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("clean_cnt"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("val"), al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("head_res"), al_sym("val"), sexp(nullptr)),
        sexp(al_sym("prev"), al_sym("val"), sexp(nullptr)),
        sexp(al_sym("p"), al_sym("val"), al_sym("v")),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("clean_cnt")),
        sexp(al_sym("call-void"), "rt_w2s_jev_charge", int64_t{24}),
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
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("p")), int64_t{1})
                ),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("nc"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("hd"), sexp(nullptr))
            )
          ),
          sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("p"), al_sym("nc")),
          sexp(
            al_sym("set!"),
            al_sym("p"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("p")), int64_t{1})
              ),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{7}),
            sexp(al_sym("set!"), al_sym("head_res"), al_sym("nc")),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{1}),
                int64_t{16}
              ),
              sexp(al_sym("val->i64"), al_sym("nc"))
            )
          ),
          sexp(al_sym("set!"), al_sym("prev"), al_sym("nc"))
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("head_res"), al_sym("prev"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_w2s_jev_pair_finish_prefix",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("clean_cnt"), al_sym("i64")),
      sexp(al_sym("tail"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("head_res"), al_sym("val"), sexp(nullptr)),
        sexp(al_sym("prev"), al_sym("val"), sexp(nullptr))
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("hp"), al_sym("val")), sexp(al_sym("pv"), al_sym("val"))),
        sexp(al_sym("call"), "rt_w2s_jev_pair_copy_prefix", al_sym("v"), al_sym("clean_cnt")),
        sexp(al_sym("set!"), al_sym("head_res"), al_sym("hp")),
        sexp(al_sym("set!"), al_sym("prev"), al_sym("pv"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{7}),
        sexp(al_sym("set!"), al_sym("head_res"), al_sym("tail")),
        sexp(
          al_sym("call-void"),
          "rt_rem_slot",
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{1}),
            int64_t{16}
          ),
          sexp(al_sym("val->i64"), al_sym("tail"))
        )
      ),
      sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
      sexp(al_sym("ret"), al_sym("head_res"))
    )
  ), sexp(al_sym("routine"), "rt_w2s_jev_pair", sexp(
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("lo"), al_sym("i64")),
    sexp(al_sym("hi"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w2s_jev_depth_inc"), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("cur"), al_sym("val"), al_sym("v")),
      sexp(al_sym("clean_cnt"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("dirty_has_eh"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("first_eh"), al_sym("val"), sexp(nullptr))
    ),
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
            al_sym("obj"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("obj"), al_sym("lo")),
            sexp(al_sym("u<"), al_sym("obj"), al_sym("hi"))
          ),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("cached"), al_sym("val")), sexp(al_sym("hit"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2s_jev_memo_get", al_sym("cur")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("val->i64"), al_sym("cached")),
                sexp(al_sym("val->i64"), al_sym("cur"))
              ),
              sexp(al_sym("tailcall"), "rt_w2s_jev_pair_mark_clean", al_sym("v"), al_sym("clean_cnt")),
              sexp(
                al_sym("tailcall"),
                "rt_w2s_jev_pair_finish_prefix",
                al_sym("v"),
                al_sym("clean_cnt"),
                al_sym("cached")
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
              sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
            ),
            sexp(
              al_sym("eh"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("hd"), al_sym("lo"), al_sym("hi"))
            ),
            sexp(
              al_sym("hd2"),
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
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("val->i64"), al_sym("eh")),
              sexp(al_sym("val->i64"), al_sym("hd2"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("first_eh"), al_sym("eh")),
              sexp(al_sym("set!"), al_sym("dirty_has_eh"), int64_t{1}),
              sexp(al_sym("break"))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("clean_cnt"),
            sexp(al_sym("+"), al_sym("clean_cnt"), int64_t{1})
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
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
        int64_t{1}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("acc"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("cur"), al_sym("lo"), al_sym("hi"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("val->i64"), al_sym("acc")),
            sexp(al_sym("val->i64"), al_sym("cur"))
          ),
          sexp(al_sym("tailcall"), "rt_w2s_jev_pair_mark_clean", al_sym("v"), al_sym("clean_cnt")),
          sexp(
            al_sym("tailcall"),
            "rt_w2s_jev_pair_finish_prefix",
            al_sym("v"),
            al_sym("clean_cnt"),
            al_sym("acc")
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("head_res"), al_sym("val"), sexp(nullptr)),
        sexp(al_sym("prev"), al_sym("val"), sexp(nullptr))
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("hp"), al_sym("val")), sexp(al_sym("pv"), al_sym("val"))),
        sexp(al_sym("call"), "rt_w2s_jev_pair_copy_prefix", al_sym("v"), al_sym("clean_cnt")),
        sexp(al_sym("set!"), al_sym("head_res"), al_sym("hp")),
        sexp(al_sym("set!"), al_sym("prev"), al_sym("pv"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("dirty_has_eh"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w2s_jev_charge", int64_t{24}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nc"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("first_eh"), sexp(nullptr))
              )
            ),
            sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("cur"), al_sym("nc")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{7}),
              sexp(al_sym("set!"), al_sym("head_res"), al_sym("nc")),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{1}),
                  int64_t{16}
                ),
                sexp(al_sym("val->i64"), al_sym("nc"))
              )
            ),
            sexp(al_sym("set!"), al_sym("prev"), al_sym("nc")),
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
          al_sym("let-mv"),
          sexp(sexp(al_sym("cached"), al_sym("val")), sexp(al_sym("hit"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2s_jev_memo_get", al_sym("cur")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{7}),
                sexp(al_sym("set!"), al_sym("head_res"), al_sym("cached")),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{1}),
                    int64_t{16}
                  ),
                  sexp(al_sym("val->i64"), al_sym("cached"))
                )
              ),
              sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
              sexp(al_sym("ret"), al_sym("head_res"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w2s_jev_charge", int64_t{24}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nc"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", sexp(nullptr), sexp(nullptr))
            )
          ),
          sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("cur"), al_sym("nc")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{7}),
            sexp(al_sym("set!"), al_sym("head_res"), al_sym("nc")),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{1}),
                int64_t{16}
              ),
              sexp(al_sym("val->i64"), al_sym("nc"))
            )
          ),
          sexp(al_sym("set!"), al_sym("prev"), al_sym("nc")),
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
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{1})
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("eh"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("hd"), al_sym("lo"), al_sym("hi"))
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("nc")), int64_t{1}),
                int64_t{8}
              ),
              sexp(al_sym("val->i64"), al_sym("eh"))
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
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("acc"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("cur"), al_sym("lo"), al_sym("hi"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{7}),
          sexp(al_sym("set!"), al_sym("head_res"), al_sym("acc")),
          sexp(
            al_sym("call-void"),
            "rt_rem_slot",
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("prev")), int64_t{1}),
              int64_t{16}
            ),
            sexp(al_sym("val->i64"), al_sym("acc"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w2s_jev_depth_dec"),
        sexp(al_sym("ret"), al_sym("head_res"))
      )
    )
  )));
}

/// Part 06 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rec, jit_evacuate_val, cleanup_jit_chain.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_jev_part_06() {
  return sexp(sexp(al_sym("routine"), "rt_w2s_jev_rec", sexp(
    sexp(al_sym("v"), al_sym("val")),
    sexp(al_sym("lo"), al_sym("i64")),
    sexp(al_sym("hi"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let*"), sexp(
    sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
    sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
      sexp(al_sym("=="), al_sym("w"), int64_t{7})
    ),
    sexp(al_sym("ret"), al_sym("v"))
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
      sexp(
        al_sym("bud"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{472})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("bud"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("-"), al_sym("bud"), int64_t{1}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"),
            sexp(al_sym("call-void"), "rt_sandbox_mem_err")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{472})),
          int64_t{0},
          al_sym("nb")
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("tg"), int64_t{4}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_clo_jit")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), al_sym("tg"))),
      sexp(
        al_sym("in_jit"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u>="), al_sym("obj"), al_sym("lo")),
            sexp(al_sym("u<"), al_sym("obj"), al_sym("hi"))
          ),
          int64_t{1},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{3}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sv"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
          ),
          sexp(
            al_sym("so"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sv")), int64_t{2})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("in_jit"), int64_t{0}),
            sexp(
              al_sym("and"),
              sexp(al_sym("u>="), al_sym("so"), al_sym("lo")),
              sexp(al_sym("u<"), al_sym("so"), al_sym("hi"))
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("cached"), al_sym("val")), sexp(al_sym("hit"), al_sym("i64"))),
              sexp(al_sym("call"), "rt_w2s_jev_memo_get", al_sym("v")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("cached"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("slen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
                ),
                sexp(
                  al_sym("chgb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    int64_t{32},
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("slen"), int64_t{24}), int64_t{-8})
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("chgb")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("res"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_b_string_to_symbol", al_sym("sv"))
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("res")),
                sexp(al_sym("ret"), al_sym("res"))
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("v"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{6}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("in_jit"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("cached"), al_sym("val")), sexp(al_sym("hit"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2s_jev_memo_get", al_sym("v")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("cached"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2s_jev_rawbox", al_sym("v"), al_sym("lo"), al_sym("hi"))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("in_jit"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("v"))
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("cached"), al_sym("val")), sexp(al_sym("hit"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2s_jev_memo_get", al_sym("v")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("cached"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
            ),
            sexp(
              al_sym("chgb"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("slen"), int64_t{24}), int64_t{-8})
            )
          ),
          sexp(al_sym("call-void"), "rt_w2s_jev_charge", al_sym("chgb")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("res"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_w2s_str_from_buf",
                  sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                  al_sym("slen")
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w2s_jev_memo_put", al_sym("v"), al_sym("res")),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("tg"), int64_t{1}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("cached"), al_sym("val")), sexp(al_sym("hit"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2s_jev_memo_get", al_sym("v")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("cached"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_w2s_jev_pair", al_sym("v"), al_sym("lo"), al_sym("hi"))
      )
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
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0}),
              int64_t{248}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{72}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{208}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{216}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{248})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("in_jit"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("v"))
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("cached"), al_sym("val")), sexp(al_sym("hit"), al_sym("i64"))),
              sexp(al_sym("call"), "rt_w2s_jev_memo_get", al_sym("v")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("cached"))
              )
            ),
            sexp(al_sym("tailcall"), "rt_w2s_jev_rawbox", al_sym("v"), al_sym("lo"), al_sym("hi"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{40}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{64}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{120}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{152}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{176}),
            sexp(al_sym("=="), al_sym("sub"), int64_t{200})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("cached"), al_sym("val")), sexp(al_sym("hit"), al_sym("i64"))),
              sexp(al_sym("call"), "rt_w2s_jev_memo_get", al_sym("v")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("cached"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(al_sym("tailcall"), "rt_w2s_jev_vec", al_sym("v"), al_sym("lo"), al_sym("hi"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{232}),
              sexp(al_sym("tailcall"), "rt_w2s_jev_hnode", al_sym("v"), al_sym("lo"), al_sym("hi"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{168}),
              sexp(al_sym("tailcall"), "rt_w2s_jev_map", al_sym("v"), al_sym("lo"), al_sym("hi"))
            ),
            sexp(al_sym("tailcall"), "rt_w2s_jev_tagbox1", al_sym("v"), al_sym("lo"), al_sym("hi"))
          )
        )
      )
    ),
    sexp(al_sym("ret"), al_sym("v"))
  ))), sexp(
    al_sym("routine"),
    "rt_jit_evacuate_val",
    sexp(
      sexp(al_sym("v"), al_sym("val")),
      sexp(al_sym("lo"), al_sym("i64")),
      sexp(al_sym("hi"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("call"),
          "rt_ext_bytes_prescan_no_host_chk",
          sexp(al_sym("val->i64"), al_sym("v"))
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(al_sym("=="), al_sym("w"), int64_t{7})
        ),
        sexp(al_sym("ret"), al_sym("v"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("res"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2s_jev_rec", al_sym("v"), al_sym("lo"), al_sym("hi"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w2s_jev_memo_end"),
        sexp(al_sym("ret"), al_sym("res"))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_w2s_cleanup_jit_chain",
    sexp(sexp(al_sym("stop_node"), al_sym("i64")), sexp(al_sym("kept_in"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
        sexp(al_sym("kept"), al_sym("val"), al_sym("kept_in"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("node"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("node"), int64_t{0}),
              sexp(al_sym("=="), al_sym("node"), al_sym("stop_node"))
            ),
            sexp(al_sym("break"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{472})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65528})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("set!"),
            al_sym("kept"),
            sexp(
              al_sym("call"),
              "rt_jit_evacuate_val",
              al_sym("kept"),
              al_sym("node"),
              sexp(al_sym("+"), al_sym("node"), int64_t{33554432})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
              int64_t{0},
              al_sym("nxt")
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("node"), int64_t{33554432})
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("kept"))
    )
  ));
}

/// Returns Wave 2 Sandbox JIT-result evacuation helpers (memoization, raw/tagged boxing,
/// map/hnode/vec/pair/record copying) and the JIT-unit cleanup chain walker.
[[nodiscard]] AlVal xa_air_rt_w2s_jev_routines() {
  return xa_air_rt_w2s_concat(
    al_list(
      xa_air_rt_w2s_jev_part_01(),
      xa_air_rt_w2s_jev_part_02(),
      xa_air_rt_w2s_jev_part_03(),
      xa_air_rt_w2s_jev_part_04(),
      xa_air_rt_w2s_jev_part_05(),
      xa_air_rt_w2s_jev_part_06()
    )
  );
}

/// Part 01 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_parse_cap_tok .. sb_parse_caps.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_sb_part_01() {
  return sexp(sexp(al_sym("routine"), "rt_sb_parse_cap_tok", sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("buf")))),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("n"), int64_t{2}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("c1"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{105}),
            sexp(al_sym("=="), al_sym("c1"), int64_t{111})
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{102}),
            sexp(al_sym("=="), al_sym("c1"), int64_t{115})
          ),
          sexp(al_sym("ret"), int64_t{6})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("n"), int64_t{3}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("c0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
            )
          ),
          sexp(
            al_sym("c1"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{1})
            )
          ),
          sexp(
            al_sym("c2"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{2})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{110}),
            sexp(al_sym("=="), al_sym("c1"), int64_t{101}),
            sexp(al_sym("=="), al_sym("c2"), int64_t{116})
          ),
          sexp(al_sym("ret"), int64_t{8})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{106}),
            sexp(al_sym("=="), al_sym("c1"), int64_t{105}),
            sexp(al_sym("=="), al_sym("c2"), int64_t{116})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{102}),
            sexp(al_sym("=="), al_sym("c1"), int64_t{102}),
            sexp(al_sym("=="), al_sym("c2"), int64_t{105})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{116}),
            sexp(al_sym("=="), al_sym("c1"), int64_t{114}),
            sexp(al_sym("=="), al_sym("c2"), int64_t{121})
          ),
          sexp(al_sym("ret"), int64_t{128})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("c0"), int64_t{100}),
            sexp(al_sym("=="), al_sym("c1"), int64_t{121}),
            sexp(al_sym("=="), al_sym("c2"), int64_t{110})
          ),
          sexp(al_sym("ret"), int64_t{256})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("n"), int64_t{4}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
            ),
            int64_t{101}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{1})
            ),
            int64_t{120}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{2})
            ),
            int64_t{101}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{3})
            ),
            int64_t{99}
          )
        ),
        sexp(al_sym("ret"), int64_t{16}),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("n"), int64_t{5}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
              ),
              int64_t{102}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{1})
              ),
              int64_t{115}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{2})
              ),
              int64_t{45}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{3})
              ),
              int64_t{114}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("c4"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{4})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("c4"), int64_t{111}),
              sexp(al_sym("ret"), int64_t{2})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("c4"), int64_t{119}),
              sexp(al_sym("ret"), int64_t{6})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("n"), int64_t{6}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
            ),
            int64_t{97}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{1})
            ),
            int64_t{99}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{2})
            ),
            int64_t{116}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{3})
            ),
            int64_t{111}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{4})
            ),
            int64_t{114}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{5})
            ),
            int64_t{115}
          )
        ),
        sexp(al_sym("ret"), int64_t{32})
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  )), sexp(
    al_sym("routine"),
    "rt_w2s_sb_is_all_str",
    sexp(sexp(al_sym("s"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("obj"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
        ),
        sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("obj"))),
        sexp(
          al_sym("slen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("slen"), int64_t{1}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{16})
            ),
            int64_t{42}
          )
        ),
        sexp(al_sym("ret"), int64_t{191})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("slen"), int64_t{3}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{16})
            ),
            int64_t{97}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{17})
            ),
            int64_t{108}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{18})
            ),
            int64_t{108}
          )
        ),
        sexp(al_sym("ret"), int64_t{191})
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  ), sexp(
    al_sym("routine"),
    "rt_w2s_sb_parse_str_csv",
    sexp(sexp(al_sym("s"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("obj"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2})
        ),
        sexp(
          al_sym("slen"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
        ),
        sexp(al_sym("base_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("mask"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("start"), al_sym("i64"), al_sym("i"))),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("base_p")),
                    al_sym("i")
                  )
                ),
                int64_t{44}
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("mask"),
            sexp(
              al_sym("or"),
              al_sym("mask"),
              sexp(
                al_sym("call"),
                "rt_sb_parse_cap_tok",
                sexp(al_sym("+"), al_sym("base_p"), al_sym("start")),
                sexp(al_sym("-"), al_sym("i"), al_sym("start"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        )
      ),
      sexp(al_sym("ret"), al_sym("mask"))
    )
  ), sexp(
    al_sym("routine"),
    "rt_sb_parse_caps",
    sexp(sexp(al_sym("caps"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("caps"))),
        sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("w"), int64_t{7}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
          sexp(al_sym("=="), al_sym("tg"), int64_t{3})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sv"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                al_sym("caps"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{3})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("allm"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w2s_sb_is_all_str", al_sym("sv"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("allm"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("allm"))
          ),
          sexp(al_sym("tailcall"), "rt_w2s_sb_parse_str_csv", al_sym("sv"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("tg"), int64_t{1}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("hd"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1})),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("tl"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{1})),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("tl")), int64_t{7}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("hd"))),
              sexp(al_sym("htg"), al_sym("i64"), sexp(al_sym("and"), al_sym("hw"), int64_t{7}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("htg"), int64_t{2}),
                sexp(al_sym("=="), al_sym("htg"), int64_t{3})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("sv"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("htg"), int64_t{2}),
                      al_sym("hd"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("hw"), int64_t{3})),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("allm"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w2s_sb_is_all_str", al_sym("sv"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("allm"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("allm"))
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("call"),
                    "rt_sb_parse_cap_tok",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sv")), int64_t{2}),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sv")), int64_t{2})
                      ),
                      int64_t{8}
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("cur"), al_sym("val"), al_sym("caps")),
            sexp(al_sym("mask"), al_sym("i64"), int64_t{0})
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
                ),
                sexp(al_sym("ew"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("el"))),
                sexp(al_sym("etg"), al_sym("i64"), sexp(al_sym("and"), al_sym("ew"), int64_t{7}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("etg"), int64_t{2}),
                  sexp(al_sym("=="), al_sym("etg"), int64_t{3})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sv"),
                      al_sym("val"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("etg"), int64_t{2}),
                        al_sym("el"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("ew"), int64_t{3})),
                          int64_t{8}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("mask"),
                    sexp(
                      al_sym("or"),
                      al_sym("mask"),
                      sexp(
                        al_sym("call"),
                        "rt_sb_parse_cap_tok",
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sv")), int64_t{2}),
                          int64_t{16}
                        ),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("sv")), int64_t{2})
                          ),
                          int64_t{8}
                        )
                      )
                    )
                  )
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
            )
          ),
          sexp(al_sym("ret"), al_sym("mask"))
        )
      )
    )
  ));
}

/// Provide the original argument validation and diagnostics in standalone ELFs with no embedded JIT compiler.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_unbacked_jit_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_aot_jit_call",
    sexp(
      sexp(al_sym("forms"), al_sym("val")),
      sexp(al_sym("fn_name"), al_sym("val")),
      sexp(al_sym("args"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("call-void"),
          "rt_fatal_str",
          sexp(al_sym("data"), "rt_d_w2s_msg_sb_jitcall")
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn_name")), int64_t{7}),
        int64_t{2}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(al_sym("call-void"), "rt_w2s_check_no_nul", al_sym("fn_name")),
    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_nojit")),
    sexp(al_sym("ret"), sexp(nullptr))
  ), sexp(
    al_sym("routine"),
    "rt_aot_jit_cli_exec",
    sexp(
      sexp(al_sym("forms"), al_sym("val")),
      sexp(al_sym("fn_name"), al_sym("i64")),
      sexp(al_sym("args"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_nojit")),
    sexp(al_sym("ret"), sexp(nullptr))
  ), sexp(
    al_sym("routine"),
    "rt_aot_jit_unwind",
    sexp(sexp(al_sym("msg"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("ret"), al_sym("msg"))
  ), sexp(al_sym("routine"), "rt_sb_unlock_locks_nopar", sexp(sexp(al_sym("msg"), al_sym("val"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
      sexp(
        al_sym("locks"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{432})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("locks"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_perm_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_sym_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{4}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{8}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{16}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ux_fd_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{32}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_lock")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("locks"), int64_t{64}), int64_t{0}),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_peer_lock")),
            int64_t{0},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{432})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{440})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{456})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{464})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{472})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{496})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{504})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63400})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65528})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("jht"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("jhsz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69728})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69736})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69744})),
        int64_t{0},
        sexp(nullptr)
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("jht"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("jht"), al_sym("jhsz"))
      )
    ),
    sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
    sexp(al_sym("tc-store"), al_sym("mv-count"), int64_t{0}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("mv"),
          al_sym("ptr"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{232}))
        )
      ),
      sexp(al_sym("store"), al_sym("val"), al_sym("mv"), int64_t{0}, sexp(nullptr)),
      sexp(al_sym("store"), al_sym("val"), al_sym("mv"), int64_t{8}, sexp(nullptr)),
      sexp(al_sym("store"), al_sym("val"), al_sym("mv"), int64_t{16}, sexp(nullptr)),
      sexp(al_sym("store"), al_sym("val"), al_sym("mv"), int64_t{24}, sexp(nullptr))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("maddr"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("msz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("maddr"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("maddr"), al_sym("msz"))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ebuf"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("esz"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("ebuf"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("ebuf"), al_sym("esz"))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("fdp1"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("fdp1"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("close"), sexp(al_sym("-"), al_sym("fdp1"), int64_t{1}))
        )
      )
    )
  )));
}

/// Part 02 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: rt_b_xa_jit_call.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_sb_part_02() {
  return sexp(sexp(al_sym("routine"), "rt_b_xa_jit_call", sexp(
    sexp(al_sym("forms"), al_sym("val")),
    sexp(al_sym("fn_name"), al_sym("val")),
    sexp(al_sym("args"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("call-void"),
        "rt_fatal_str",
        sexp(al_sym("data"), "rt_d_w2s_msg_sb_jitcall")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn_name")), int64_t{7}),
      int64_t{2}
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_err_not_str"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("call-void"), "rt_w2s_check_no_nul", al_sym("fn_name")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("comp_clo"),
      al_sym("val"),
      sexp(
        al_sym("call"),
        "rt_w2s_host_export_cached",
        int64_t{8},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("-"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_jit_comp")),
            int64_t{2}
          ),
          int64_t{16}
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("comp_clo")), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_nojit")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
    sexp(al_sym("sb0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
    sexp(
      al_sym("saved_jrs"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_jre"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_exp"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_ini"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_480"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_488"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_chain"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
        int64_t{0}
      )
    ),
    sexp(al_sym("jit_buf"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_jit_acquire"))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("jit_buf"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554352})),
    int64_t{0},
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("sb0"), int64_t{3}),
      int64_t{1},
      int64_t{0}
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554360})),
    int64_t{0},
    al_sym("saved_jrs")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554368})),
    int64_t{0},
    al_sym("saved_jre")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554376})),
    int64_t{0},
    al_sym("saved_exp")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554384})),
    int64_t{0},
    al_sym("saved_ini")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554392})),
    int64_t{0},
    al_sym("saved_480")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554400})),
    int64_t{0},
    al_sym("saved_488")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554408})),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554416})),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554424})),
    int64_t{0},
    al_sym("saved_chain")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
    int64_t{0},
    al_sym("jit_buf")
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("symalist"), al_sym("val"), sexp(al_sym("call"), "rt_build_jit_symalist")),
    sexp(
      al_sym("cargs"),
      al_sym("val"),
      sexp(
        al_sym("call"),
        "rt_b_cons",
        al_sym("forms"),
        sexp(
          al_sym("call"),
          "rt_b_cons",
          al_sym("symalist"),
          sexp(
            al_sym("call"),
            "rt_b_cons",
            sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("jit_buf"), int64_t{3})),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("pkg"),
      al_sym("val"),
      sexp(al_sym("call"), "rt_apply_list", al_sym("comp_clo"), al_sym("cargs"))
    )
  ), sexp(al_sym("let-mv"), sexp(
    sexp(al_sym("init_fn"), al_sym("i64")),
    sexp(al_sym("jit_exp"), al_sym("i64")),
    sexp(al_sym("r_start"), al_sym("i64")),
    sexp(al_sym("r_end"), al_sym("i64"))
  ), sexp(al_sym("call"), "rt_w2s_install_jit", al_sym("jit_buf"), al_sym("pkg")), sexp(
    al_sym("if"),
    sexp(al_sym("=="), al_sym("init_fn"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
        int64_t{0},
        al_sym("saved_chain")
      ),
      sexp(al_sym("call-void"), "rt_w2s_jit_release", al_sym("jit_buf")),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(al_sym("saved_ct"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("catch-top"))),
      sexp(
        al_sym("saved_224"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{224})),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("saved_ct"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("rec"), al_sym("i64"), sexp(al_sym("+"), al_sym("saved_ct"), int64_t{32}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{63392})),
          sexp(al_sym("set!"), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{66624})),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
                int64_t{0},
                al_sym("saved_chain")
              ),
              sexp(al_sym("call-void"), "rt_w2s_jit_release", al_sym("jit_buf")),
              sexp(al_sym("call-void"), "rt_err_catch_depth"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rec")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{0}, al_sym("saved_ct")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("rp"), int64_t{8}, sexp(al_sym("fp-get"))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("rp"),
            int64_t{16},
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("rp"),
            int64_t{24},
            sexp(al_sym("sym-addr"), "rt_bad_ret")
          ),
          sexp(al_sym("tc-store"), al_sym("catch-top"), al_sym("rec"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("saved_480"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
          int64_t{0},
          al_sym("saved_jrs")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
          int64_t{0},
          al_sym("saved_jre")
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
      int64_t{0},
      al_sym("r_start")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
      int64_t{0},
      al_sym("r_end")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
      int64_t{0},
      al_sym("jit_exp")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
      int64_t{0},
      al_sym("init_fn")
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("_init_ign"),
          al_sym("val"),
          sexp(
            al_sym("call-rt"),
            "rt_jit_invoke_tramp",
            al_sym("init_fn"),
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fn_clo"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_find_export",
              al_sym("jit_exp"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fn_name")), int64_t{2}),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("fn_clo")), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("catch-top"), al_sym("saved_ct")),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{224})),
              int64_t{0},
              al_sym("saved_224")
            ),
            sexp(al_sym("tc-store"), al_sym("mv-count"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
              int64_t{0},
              al_sym("saved_jrs")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
              int64_t{0},
              al_sym("saved_jre")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
              int64_t{0},
              al_sym("saved_exp")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
              int64_t{0},
              al_sym("saved_ini")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
              int64_t{0},
              al_sym("saved_480")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
              int64_t{0},
              al_sym("saved_488")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
              int64_t{0},
              al_sym("saved_chain")
            ),
            sexp(al_sym("call-void"), "rt_w2s_jit_release", al_sym("jit_buf")),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_notfound")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("raw_res"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_apply_list", al_sym("fn_clo"), al_sym("args"))
            )
          ),
          sexp(al_sym("tc-store"), al_sym("catch-top"), al_sym("saved_ct")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{224})),
            int64_t{0},
            al_sym("saved_224")
          ),
          sexp(al_sym("tc-store"), al_sym("mv-count"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ev_res"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_jit_evacuate_val",
                  al_sym("raw_res"),
                  al_sym("jit_buf"),
                  sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554432})
                )
              ),
              sexp(al_sym("stash0"), al_sym("val"), sexp(al_sym("tc-load"), al_sym("root-stash")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("stash0")), int64_t{7}),
              sexp(
                al_sym("tc-store"),
                al_sym("root-stash"),
                sexp(
                  al_sym("call"),
                  "rt_jit_evacuate_val",
                  al_sym("stash0"),
                  al_sym("jit_buf"),
                  sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554432})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
              int64_t{0},
              al_sym("saved_jrs")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
              int64_t{0},
              al_sym("saved_jre")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
              int64_t{0},
              al_sym("saved_exp")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
              int64_t{0},
              al_sym("saved_ini")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
              int64_t{0},
              al_sym("saved_480")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
              int64_t{0},
              al_sym("saved_488")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
              int64_t{0},
              al_sym("saved_chain")
            ),
            sexp(al_sym("call-void"), "rt_w2s_jit_release", al_sym("jit_buf")),
            sexp(al_sym("ret"), al_sym("ev_res"))
          )
        )
      )
    )
  )))))));
}

/// Part 03 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: jit_cli_cleanup, jit_cli_exec.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_sb_part_03() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w2s_jit_cli_cleanup",
    nullptr,
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
        sexp(
          al_sym("node"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("node"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554352})),
              int64_t{0}
            ),
            int64_t{2}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554360})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554368})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554376})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554384})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554392})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554400})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("nxt"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
              int64_t{0},
              al_sym("nxt")
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_multicore_active")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("node"), int64_t{33554432})
            )
          )
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_w2s_jit_cli_exec", sexp(
    sexp(al_sym("forms"), al_sym("val")),
    sexp(al_sym("call_name_cstr"), al_sym("i64")),
    sexp(al_sym("call_args"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("comp_clo"),
      al_sym("val"),
      sexp(
        al_sym("call"),
        "rt_w2s_host_export_cached",
        int64_t{8},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("-"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_jit_comp")),
            int64_t{2}
          ),
          int64_t{16}
        )
      )
    ),
    sexp(al_sym("dem_clo"), al_sym("val"), sexp(al_sym("i64->val"), int64_t{0}))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("comp_clo")), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_nojit")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("call_name_cstr"), int64_t{0}),
    sexp(
      al_sym("set!"),
      al_sym("dem_clo"),
      sexp(
        al_sym("call"),
        "rt_find_export",
        sexp(al_sym("sym-addr"), "xa_exports_table"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("-"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_jit_dem")),
            int64_t{2}
          ),
          int64_t{16}
        )
      )
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
      sexp(
        al_sym("saved_jrs"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("saved_jre"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("saved_exp"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("saved_ini"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("saved_480"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("saved_488"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("saved_chain"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
          int64_t{0}
        )
      ),
      sexp(al_sym("jit_buf"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_jit_mmap"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("jit_buf"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554352})),
      int64_t{0},
      int64_t{2}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554360})),
      int64_t{0},
      al_sym("saved_jrs")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554368})),
      int64_t{0},
      al_sym("saved_jre")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554376})),
      int64_t{0},
      al_sym("saved_exp")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554384})),
      int64_t{0},
      al_sym("saved_ini")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554392})),
      int64_t{0},
      al_sym("saved_480")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554400})),
      int64_t{0},
      al_sym("saved_488")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554408})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554416})),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554424})),
      int64_t{0},
      al_sym("saved_chain")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
      int64_t{0},
      al_sym("jit_buf")
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("symalist"), al_sym("val"), sexp(al_sym("call"), "rt_build_jit_symalist")),
        sexp(al_sym("pkg"), al_sym("val"), sexp(nullptr))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("dem_clo")), int64_t{0}),
        sexp(
          al_sym("set!"),
          al_sym("pkg"),
          sexp(
            al_sym("call"),
            "rt_apply_list",
            al_sym("dem_clo"),
            sexp(
              al_sym("call"),
              "rt_b_cons",
              al_sym("forms"),
              sexp(
                al_sym("call"),
                "rt_b_cons",
                al_sym("symalist"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("jit_buf"), int64_t{3})),
                  sexp(
                    al_sym("call"),
                    "rt_b_cons",
                    sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("call_name_cstr")),
                    sexp(nullptr)
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("pkg"),
          sexp(
            al_sym("call"),
            "rt_apply_list",
            al_sym("comp_clo"),
            sexp(
              al_sym("call"),
              "rt_b_cons",
              al_sym("forms"),
              sexp(
                al_sym("call"),
                "rt_b_cons",
                al_sym("symalist"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("jit_buf"), int64_t{3})),
                  sexp(nullptr)
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(
          sexp(al_sym("init_fn"), al_sym("i64")),
          sexp(al_sym("jit_exp"), al_sym("i64")),
          sexp(al_sym("r_start"), al_sym("i64")),
          sexp(al_sym("r_end"), al_sym("i64"))
        ),
        sexp(al_sym("call"), "rt_w2s_install_jit", al_sym("jit_buf"), al_sym("pkg")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("init_fn"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
              int64_t{0},
              al_sym("saved_chain")
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("jit_buf"), int64_t{33554432}),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("saved_480"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
              int64_t{0},
              al_sym("saved_jrs")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
              int64_t{0},
              al_sym("saved_jre")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
          int64_t{0},
          al_sym("r_start")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
          int64_t{0},
          al_sym("r_end")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
          int64_t{0},
          al_sym("jit_exp")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
          int64_t{0},
          al_sym("init_fn")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("_init_ign"),
              al_sym("val"),
              sexp(
                al_sym("call-rt"),
                "rt_jit_invoke_tramp",
                al_sym("init_fn"),
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w2s_cli_freeze", int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("call_name_cstr"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2s_jit_cli_cleanup"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fn_clo"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_find_export", al_sym("jit_exp"), al_sym("call_name_cstr"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("fn_clo")), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2s_jit_cli_cleanup"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_notfound")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("raw_res"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_apply_list", al_sym("fn_clo"), al_sym("call_args"))
                )
              ),
              sexp(al_sym("ret"), al_sym("raw_res"))
            )
          )
        )
      )
    )
  ))));
}

/// Part 04 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: capture_sb_stats, sb_runner.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_sb_part_04() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w2s_capture_sb_stats",
    sexp(sexp(al_sym("stats_ptr"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("stats_ptr"))),
        sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_now_ns")),
        sexp(
          al_sym("t0"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
        ),
        sexp(al_sym("ns_el"), al_sym("i64"), sexp(al_sym("-"), al_sym("now"), al_sym("t0")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("ns_el"), int64_t{0}),
        sexp(al_sym("set!"), al_sym("ns_el"), int64_t{0})
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{40}, al_sym("ns_el")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8}),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{32}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, int64_t{1}),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("max_s"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{56})
          ),
          sexp(
            al_sym("rem_s"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("st_used"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("max_s"), al_sym("rem_s"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("st_used"), int64_t{0}),
          sexp(al_sym("set!"), al_sym("st_used"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("st_used"), al_sym("max_s")),
          sexp(al_sym("set!"), al_sym("st_used"), al_sym("max_s"))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, al_sym("st_used")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("mem_b"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{64})
            ),
            sexp(
              al_sym("oom_f"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{424})),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("oom_f"), int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{32}, al_sym("mem_b")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hwm"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
                    int64_t{0}
                  )
                ),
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
                  al_sym("rem_m"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("cur_used"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("hwm"), al_sym("sbhp")),
                    sexp(al_sym("-"), al_sym("hwm"), al_sym("sbhp")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("m_used"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    al_sym("mem_b"),
                    sexp(al_sym("-"), al_sym("rem_m"), al_sym("cur_used"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("m_used"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("m_used"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("m_used"), al_sym("mem_b")),
                sexp(al_sym("set!"), al_sym("m_used"), al_sym("mem_b"))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{32}, al_sym("m_used"))
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, int64_t{1})
      )
    )
  ), sexp(al_sym("routine"), "rt_w2s_sb_runner", sexp(sexp(al_sym("req"), al_sym("val")), sexp(al_sym("stats_ptr"), al_sym("i64"))), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("rp"),
      al_sym("ptr"),
      sexp(
        al_sym("i64->ptr"),
        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("req")), int64_t{5})
      )
    ),
    sexp(
      al_sym("forms"),
      al_sym("val"),
      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{16})
    ),
    sexp(
      al_sym("fn_name"),
      al_sym("val"),
      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{24})
    ),
    sexp(
      al_sym("fn_args"),
      al_sym("val"),
      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{32})
    ),
    sexp(
      al_sym("caps"),
      al_sym("val"),
      sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{40})
    ),
    sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("stats_ptr"))),
    sexp(
      al_sym("want_stats"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{48})
    ),
    sexp(
      al_sym("max_steps"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{56})
    ),
    sexp(
      al_sym("mem_bytes"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{64})
    ),
    sexp(
      al_sym("caps_mask"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{72})
    ),
    sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
    sexp(
      al_sym("saved_chain"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("want_stats"), int64_t{0}),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("stats_ptr")),
      int64_t{0},
      sexp(al_sym("call"), "rt_w2s_now_ns")
    )
  ), sexp(al_sym("let"), sexp(sexp(al_sym("jit_buf"), al_sym("i64"), sexp(al_sym("call"), "rt_w2s_jit_mmap"))), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("jit_buf"), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554376})),
    int64_t{0},
    sexp(
      al_sym("load"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
      int64_t{0}
    )
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554408})),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554416})),
    int64_t{0},
    int64_t{0}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554424})),
    int64_t{0},
    al_sym("saved_chain")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
    int64_t{0},
    al_sym("jit_buf")
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("symalist"), al_sym("val"), sexp(al_sym("call"), "rt_build_jit_symalist")),
    sexp(
      al_sym("cargs"),
      al_sym("val"),
      sexp(
        al_sym("call"),
        "rt_b_cons",
        al_sym("forms"),
        sexp(
          al_sym("call"),
          "rt_b_cons",
          al_sym("symalist"),
          sexp(
            al_sym("call"),
            "rt_b_cons",
            sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("jit_buf"), int64_t{3})),
            sexp(al_sym("call"), "rt_b_cons", al_sym("caps"), sexp(nullptr))
          )
        )
      )
    ),
    sexp(
      al_sym("comp_clo"),
      al_sym("val"),
      sexp(
        al_sym("call"),
        "rt_w2s_host_export_cached",
        int64_t{16},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("-"),
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_jit_sb")),
            int64_t{2}
          ),
          int64_t{16}
        )
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("comp_clo")), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_nojit")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("pkg"),
      al_sym("val"),
      sexp(al_sym("call"), "rt_apply_list", al_sym("comp_clo"), al_sym("cargs"))
    )
  ), sexp(
    al_sym("let-mv"),
    sexp(
      sexp(al_sym("init_fn"), al_sym("i64")),
      sexp(al_sym("jit_exp"), al_sym("i64")),
      sexp(al_sym("r_start"), al_sym("i64")),
      sexp(al_sym("r_end"), al_sym("i64"))
    ),
    sexp(al_sym("call"), "rt_w2s_install_jit", al_sym("jit_buf"), al_sym("pkg")),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("init_fn"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
          int64_t{0}
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
      int64_t{0},
      al_sym("r_start")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
      int64_t{0},
      al_sym("r_end")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
      int64_t{0},
      al_sym("jit_exp")
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
      int64_t{0},
      al_sym("init_fn")
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("cur_hp"), al_sym("i64"), sexp(al_sym("hp-get"))),
        sexp(al_sym("cur_hl"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_nursery_unsoft"))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{328})),
        int64_t{0},
        al_sym("max_steps")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{336})),
        int64_t{0},
        al_sym("mem_bytes")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
        int64_t{0},
        al_sym("cur_hl")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
        int64_t{0},
        al_sym("cur_hp")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
        int64_t{0},
        al_sym("cur_hp")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{424})),
        int64_t{0},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{496})),
        int64_t{0},
        al_sym("caps_mask")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("u<"),
          al_sym("mem_bytes"),
          sexp(al_sym("-"), al_sym("cur_hl"), al_sym("cur_hp"))
        ),
        sexp(al_sym("hl-set"), sexp(al_sym("+"), al_sym("cur_hp"), al_sym("mem_bytes")))
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("stats_ptr")),
      int64_t{8},
      int64_t{1}
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("want_stats"), int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("stats_ptr")),
        int64_t{0},
        sexp(al_sym("call"), "rt_w2s_now_ns")
      )
    ),
    sexp(al_sym("tc-store"), al_sym("sandbox"), int64_t{2}),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("_init_ign"),
          al_sym("val"),
          sexp(
            al_sym("call-rt"),
            "rt_jit_invoke_tramp",
            al_sym("init_fn"),
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fn_clo"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_find_export",
              al_sym("jit_exp"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fn_name")), int64_t{2}),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("fn_clo")), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_notfound")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("raw_res"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_apply_list", al_sym("fn_clo"), al_sym("fn_args"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{416})),
            int64_t{0},
            sexp(al_sym("hp-get"))
          ),
          sexp(
            al_sym("hl-set"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{368})),
              int64_t{0}
            )
          ),
          sexp(al_sym("tc-store"), al_sym("caps-mask"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("sandbox"), int64_t{1}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("stats_ptr")),
            int64_t{16},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{448})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bud0"),
                al_sym("i64"),
                sexp(al_sym("shr"), al_sym("mem_bytes"), int64_t{3})
              ),
              sexp(
                al_sym("bud1"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("bud0"), int64_t{65536}),
                  int64_t{65536},
                  al_sym("bud0")
                )
              ),
              sexp(
                al_sym("bud2"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("bud1"), int64_t{4194304}),
                  int64_t{4194304},
                  al_sym("bud1")
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{472})),
              int64_t{0},
              al_sym("bud2")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cap_b"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("mem_bytes"), int64_t{16777216}),
                  al_sym("mem_bytes"),
                  int64_t{16777216}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65528})),
              int64_t{0},
              sexp(al_sym("+"), al_sym("cap_b"), int64_t{1})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ev_res"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_jit_evacuate_val",
                  al_sym("raw_res"),
                  al_sym("jit_buf"),
                  sexp(al_sym("+"), al_sym("jit_buf"), int64_t{33554432})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{472})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65528})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("want_stats"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_w2s_capture_sb_stats", al_sym("stats_ptr"))
            ),
            sexp(al_sym("ret"), al_sym("ev_res"))
          )
        )
      )
    )
  )))))));
}

/// Part 05 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_early_err, sb_common, b_xa_jit_sandbox, b_xa_jit_sandbox_stats.
// local
[[nodiscard]] AlVal xa_air_rt_w2s_sb_part_05() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_w2s_sb_early_err",
    sexp(
      sexp(al_sym("msg"), al_sym("val")),
      sexp(al_sym("want_stats"), al_sym("i64")),
      sexp(al_sym("t0"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("esym"),
          al_sym("val"),
          sexp(
            al_sym("call"),
            "rt_intern_buf",
            sexp(
              al_sym("+"),
              sexp(
                al_sym("-"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2s_err")),
                int64_t{2}
              ),
              int64_t{16}
            ),
            int64_t{3}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("want_stats"), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_w2s_iso_mk_pair", al_sym("esym"), al_sym("msg"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("el0"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("call"), "rt_w2s_now_ns"), al_sym("t0"))
          ),
          sexp(
            al_sym("el"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("el0"), int64_t{0}),
              int64_t{0},
              al_sym("el0")
            )
          ),
          sexp(
            al_sym("nv"),
            al_sym("val"),
            sexp(al_sym("call-rt"), "rt_u64_to_val", al_sym("el"))
          ),
          sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{56})),
          sexp(al_sym("vpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp")))
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("vpp"), int64_t{0}, int64_t{14440}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("vpp"), int64_t{8}, int64_t{5}),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          al_sym("vpp"),
          int64_t{0},
          int64_t{8},
          int64_t{16},
          al_sym("esym")
        ),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          al_sym("vpp"),
          int64_t{1},
          int64_t{8},
          int64_t{16},
          al_sym("msg")
        ),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          al_sym("vpp"),
          int64_t{2},
          int64_t{8},
          int64_t{16},
          sexp(al_sym("i64->val"), int64_t{0})
        ),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          al_sym("vpp"),
          int64_t{3},
          int64_t{8},
          int64_t{16},
          sexp(al_sym("i64->val"), int64_t{0})
        ),
        sexp(
          al_sym("storex"),
          al_sym("val"),
          al_sym("vpp"),
          int64_t{4},
          int64_t{8},
          int64_t{16},
          al_sym("nv")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("vp"), int64_t{5}))
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_w2s_sb_common", sexp(
    sexp(al_sym("argc"), al_sym("i64")),
    sexp(al_sym("argv"), al_sym("ptr")),
    sexp(al_sym("want_stats"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("argc"), int64_t{6}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_sb_arity")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
    sexp(
      al_sym("progn"),
      sexp(
        al_sym("call-void"),
        "rt_fatal_str",
        sexp(al_sym("data"), "rt_d_w2s_msg_sb_nested")
      ),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("av"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("argv"))),
    sexp(
      al_sym("t0"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("want_stats"), int64_t{0}),
        sexp(al_sym("call"), "rt_w2s_now_ns"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("forms"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("av")),
        int64_t{0},
        int64_t{8},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("fn_name"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("av")),
        int64_t{1},
        int64_t{8},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("fn_args"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("av")),
        int64_t{2},
        int64_t{8},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("caps"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("av")),
        int64_t{3},
        int64_t{8},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("mem_v"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("av")),
        int64_t{4},
        int64_t{8},
        int64_t{0}
      )
    ),
    sexp(
      al_sym("steps_v"),
      al_sym("val"),
      sexp(
        al_sym("loadx"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), al_sym("av")),
        int64_t{5},
        int64_t{8},
        int64_t{0}
      )
    ),
    sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mem_v"))),
    sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("steps_v")))
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{0}),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("call"),
        "rt_w2s_sb_early_err",
        sexp(al_sym("data"), "rt_d_msg_not_num"),
        al_sym("want_stats"),
        al_sym("t0")
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("mw"), int64_t{0}),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("call"),
        "rt_w2s_sb_early_err",
        sexp(al_sym("data"), "rt_d_w2s_msg_sb_lim"),
        al_sym("want_stats"),
        al_sym("t0")
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{0}),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("call"),
        "rt_w2s_sb_early_err",
        sexp(al_sym("data"), "rt_d_msg_not_num"),
        al_sym("want_stats"),
        al_sym("t0")
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<="), al_sym("sw"), int64_t{0}),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("call"),
        "rt_w2s_sb_early_err",
        sexp(al_sym("data"), "rt_d_w2s_msg_sb_lim"),
        al_sym("want_stats"),
        al_sym("t0")
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn_name")), int64_t{7}),
      int64_t{2}
    ),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("call"),
        "rt_w2s_sb_early_err",
        sexp(al_sym("data"), "rt_d_msg_not_str"),
        al_sym("want_stats"),
        al_sym("t0")
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("!="),
      sexp(al_sym("call"), "rt_w2s_str_has_nul", al_sym("fn_name")),
      int64_t{0}
    ),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("call"),
        "rt_w2s_sb_early_err",
        sexp(al_sym("data"), "rt_d_w1s_io"),
        al_sym("want_stats"),
        al_sym("t0")
      )
    )
  ), sexp(al_sym("let"), sexp(
    sexp(al_sym("mem_b0"), al_sym("i64"), sexp(al_sym("sar"), al_sym("mw"), int64_t{3})),
    sexp(al_sym("steps0"), al_sym("i64"), sexp(al_sym("sar"), al_sym("sw"), int64_t{3}))
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("mem_bytes"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("mem_b0"), int64_t{67108864}),
        int64_t{67108864},
        al_sym("mem_b0")
      )
    ),
    sexp(
      al_sym("max_steps"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("steps0"), int64_t{1000000000}),
        int64_t{1000000000},
        al_sym("steps0")
      )
    ),
    sexp(
      al_sym("caps_mask"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_sb_parse_caps", al_sym("caps"))
    ),
    sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
    sexp(
      al_sym("saved_jrs"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_jre"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_exp"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_ini"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_480"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_488"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_chain"),
      al_sym("i64"),
      sexp(
        al_sym("load"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("saved_stash"),
      al_sym("val"),
      sexp(al_sym("tc-load"), al_sym("root-stash"))
    ),
    sexp(
      al_sym("stats_i"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{96}))
    ),
    sexp(
      al_sym("sb_stk"),
      al_sym("i64"),
      sexp(
        al_sym("sys"),
        al_sym("mmap"),
        int64_t{0},
        int64_t{16777216},
        int64_t{3},
        int64_t{16418},
        int64_t{-1},
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("<="), al_sym("sb_stk"), int64_t{0}),
      sexp(al_sym("u>"), al_sym("sb_stk"), int64_t{-4096})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("<"),
      sexp(al_sym("sys"), al_sym("mprotect"), al_sym("sb_stk"), int64_t{65536}, int64_t{0}),
      int64_t{0}
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("sb_stk"), int64_t{16777216}),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2s_msg_jit_oom")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("tc-store"), al_sym("root-stash"), sexp(nullptr)), sexp(
    al_sym("tc-store"),
    al_sym("sb-stack-limit"),
    sexp(al_sym("+"), al_sym("sb_stk"), int64_t{131072})
  ), sexp(
    al_sym("memset"),
    sexp(al_sym("i64->ptr"), al_sym("stats_i")),
    int64_t{0},
    int64_t{96}
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("stats_i")),
    int64_t{48},
    al_sym("want_stats")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("stats_i")),
    int64_t{56},
    al_sym("max_steps")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("stats_i")),
    int64_t{64},
    al_sym("mem_bytes")
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    sexp(al_sym("i64->ptr"), al_sym("stats_i")),
    int64_t{72},
    al_sym("caps_mask")
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("req_p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{48})),
      sexp(al_sym("req_pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("req_p")))
    ),
    sexp(al_sym("store"), al_sym("i64"), al_sym("req_pp"), int64_t{0}, int64_t{12392}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("req_pp"), int64_t{8}, int64_t{4}),
    sexp(
      al_sym("storex"),
      al_sym("val"),
      al_sym("req_pp"),
      int64_t{0},
      int64_t{8},
      int64_t{16},
      al_sym("forms")
    ),
    sexp(
      al_sym("storex"),
      al_sym("val"),
      al_sym("req_pp"),
      int64_t{1},
      int64_t{8},
      int64_t{16},
      al_sym("fn_name")
    ),
    sexp(
      al_sym("storex"),
      al_sym("val"),
      al_sym("req_pp"),
      int64_t{2},
      int64_t{8},
      int64_t{16},
      al_sym("fn_args")
    ),
    sexp(
      al_sym("storex"),
      al_sym("val"),
      al_sym("req_pp"),
      int64_t{3},
      int64_t{8},
      int64_t{16},
      al_sym("caps")
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("req"),
          al_sym("val"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("req_p"), int64_t{5}))
        ),
        sexp(al_sym("rav"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
      ),
      sexp(al_sym("store"), al_sym("val"), al_sym("rav"), int64_t{0}, al_sym("req")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("rav"), int64_t{8}, al_sym("stats_i")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("res_pair"),
            al_sym("val"),
            sexp(
              al_sym("call-rt"),
              "rt_jit_invoke_tramp",
              sexp(al_sym("sym-addr"), "rt_w2s_sb_runner"),
              int64_t{2},
              sexp(al_sym("ptr->i64"), al_sym("rav")),
              int64_t{1},
              al_sym("max_steps"),
              al_sym("mem_bytes"),
              al_sym("caps_mask")
            )
          )
        ),
        sexp(al_sym("tc-store"), al_sym("sb-stack-limit"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("sb_stk"), int64_t{16777216}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("want_stats"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("stats_i")),
                int64_t{16}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_w2s_capture_sb_stats", al_sym("stats_i"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("rp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res_pair")), int64_t{5})
              )
            ),
            sexp(
              al_sym("tag_s"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{16})
            ),
            sexp(
              al_sym("payload"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{24})
            ),
            sexp(
              al_sym("ev_pl"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_w2s_cleanup_jit_chain",
                al_sym("saved_chain"),
                al_sym("payload")
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
            int64_t{0},
            al_sym("saved_jrs")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
            int64_t{0},
            al_sym("saved_jre")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
            int64_t{0},
            al_sym("saved_exp")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
            int64_t{0},
            al_sym("saved_ini")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
            int64_t{0},
            al_sym("saved_480")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
            int64_t{0},
            al_sym("saved_488")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
            int64_t{0},
            al_sym("saved_chain")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{424})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("tc-store"), al_sym("root-stash"), al_sym("saved_stash")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("want_stats"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_w2s_iso_mk_pair", al_sym("tag_s"), al_sym("ev_pl"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sv"),
                al_sym("val"),
                sexp(
                  al_sym("call-rt"),
                  "rt_u64_to_val",
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("stats_i")),
                    int64_t{24}
                  )
                )
              ),
              sexp(
                al_sym("mv"),
                al_sym("val"),
                sexp(
                  al_sym("call-rt"),
                  "rt_u64_to_val",
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("stats_i")),
                    int64_t{32}
                  )
                )
              ),
              sexp(
                al_sym("nv"),
                al_sym("val"),
                sexp(
                  al_sym("call-rt"),
                  "rt_u64_to_val",
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("stats_i")),
                    int64_t{40}
                  )
                )
              ),
              sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{56})),
              sexp(al_sym("vpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("vpp"), int64_t{0}, int64_t{14440}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("vpp"), int64_t{8}, int64_t{5}),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              al_sym("vpp"),
              int64_t{0},
              int64_t{8},
              int64_t{16},
              al_sym("tag_s")
            ),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              al_sym("vpp"),
              int64_t{1},
              int64_t{8},
              int64_t{16},
              al_sym("ev_pl")
            ),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              al_sym("vpp"),
              int64_t{2},
              int64_t{8},
              int64_t{16},
              al_sym("sv")
            ),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              al_sym("vpp"),
              int64_t{3},
              int64_t{8},
              int64_t{16},
              al_sym("mv")
            ),
            sexp(
              al_sym("storex"),
              al_sym("val"),
              al_sym("vpp"),
              int64_t{4},
              int64_t{8},
              int64_t{16},
              al_sym("nv")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("vp"), int64_t{5}))
            )
          )
        )
      )
    )
  ))))), sexp(
    al_sym("routine"),
    "rt_b_xa_jit_sandbox",
    sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("tailcall"), "rt_w2s_sb_common", al_sym("argc"), al_sym("argv"), int64_t{0})
  ), sexp(
    al_sym("routine"),
    "rt_b_xa_jit_sandbox_stats",
    sexp(sexp(al_sym("argc"), al_sym("i64")), sexp(al_sym("argv"), al_sym("ptr"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("tailcall"), "rt_w2s_sb_common", al_sym("argc"), al_sym("argv"), int64_t{1})
  ));
}

/// Returns Wave 2 Sandbox capability parsing, the W^X xa-jit-call builtin,
/// xa-jit-sandbox entry/common runner, and per-sandbox stats capture.
[[nodiscard]] AlVal xa_air_rt_w2s_sb_routines() {
  return xa_air_rt_w2s_concat(
    al_list(
      xa_air_rt_w2s_sb_part_01(),
      xa_air_rt_w2s_unbacked_jit_routines(),
      xa_air_rt_w2s_sb_part_02(),
      xa_air_rt_w2s_sb_part_03(),
      xa_air_rt_w2s_sb_part_04(),
      xa_air_rt_w2s_sb_part_05()
    )
  );
}

