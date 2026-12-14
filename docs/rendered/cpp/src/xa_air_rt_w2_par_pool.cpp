// [Alien pure view (cpp) | 33 fns, 0 structs | 0 effectful]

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

/// Part 1 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_in_jit_call_p .. rt_w2p_call_clo_barrier (8 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_in_jit_call_p",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("node"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{400})
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("node"), int64_t{0}),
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
              int64_t{2}
            ),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("set!"),
            al_sym("node"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424})),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_run_fresh_arena",
      sexp(sexp(al_sym("th"), al_sym("val")), sexp(al_sym("direct"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("d"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("direct"), int64_t{0}),
              sexp(al_sym("call"), "rt_w2p_call_clo_barrier", al_sym("th"), int64_t{0}, int64_t{0}),
              sexp(al_sym("call-rt"), "rt_b_xa_try", al_sym("th"))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("cd"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("d"), int64_t{64}),
                int64_t{64},
                al_sym("d")
              )
            ),
            sexp(al_sym("nb"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cd"), int64_t{5})),
            sexp(
              al_sym("sbuf"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2560}))
            ),
            sexp(al_sym("abase"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
            sexp(al_sym("aep"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-epoch"))),
            sexp(
              al_sym("ep0"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
              )
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("sbuf")),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
            al_sym("nb")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("cd"), int64_t{1}),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), int64_t{2048})),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
              sexp(al_sym("shl"), al_sym("cd"), int64_t{3})
            )
          ),
          sexp(al_sym("tc-store"), al_sym("arena-depth"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("arena-base"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("arena-epoch"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("res"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("direct"), int64_t{0}),
                  sexp(al_sym("call"), "rt_w2p_call_clo_barrier", al_sym("th"), int64_t{0}, int64_t{0}),
                  sexp(al_sym("call-rt"), "rt_b_xa_try", al_sym("th"))
                )
              )
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
              sexp(al_sym("i64->ptr"), al_sym("sbuf")),
              al_sym("nb")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("cd"), int64_t{1}),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), int64_t{2048})),
                sexp(al_sym("shl"), al_sym("cd"), int64_t{3})
              )
            ),
            sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("cd")),
            sexp(al_sym("tc-store"), al_sym("arena-epoch"), al_sym("aep")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                  sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                ),
                al_sym("ep0")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("cd")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                        sexp(al_sym("shl"), al_sym("i"), int64_t{5})
                      )
                    ),
                    int64_t{0},
                    al_sym("ns")
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("ns"))
              ),
              sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("abase"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("cd"), int64_t{1}), int64_t{5})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("top")),
                int64_t{16},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("top")),
                    int64_t{16}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_try_fresh_arena",
      sexp(sexp(al_sym("th"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("tailcall"), "rt_w2p_run_fresh_arena", al_sym("th"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_task_fresh_arena",
      sexp(sexp(al_sym("th"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_w2p_run_fresh_arena", al_sym("th"), int64_t{1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("res"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_run_fresh_arena", al_sym("th"), int64_t{0})
          ),
          sexp(
            al_sym("rp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5})
            )
          ),
          sexp(
            al_sym("tag"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{16})
          ),
          sexp(
            al_sym("payload"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{24})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_is_ok_sym", al_sym("tag")), int64_t{0}),
          sexp(al_sym("ret"), al_sym("payload"))
        ),
        sexp(al_sym("call-void"), "rt_fatal_str", al_sym("payload")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_task_vec_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("self"), al_sym("val"), sexp(al_sym("clo-self"))),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("self")), int64_t{4})
            )
          ),
          sexp(
            al_sym("fn"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{40})
          ),
          sexp(
            al_sym("av"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{48})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call-rt"), "rt_call_clo_vec", al_sym("fn"), al_sym("av"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_task_fresh_p",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("sb"), int64_t{0}),
              sexp(al_sym("=="), al_sym("sb"), int64_t{3})
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_call_clo_task",
      sexp(
        sexp(al_sym("clo"), al_sym("val")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv_i"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("argc"), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_task_fresh_p"), int64_t{0})
        ),
        sexp(al_sym("tailcall"), "rt_w2p_task_fresh_arena", al_sym("clo"))
      ),
      sexp(
        al_sym("tailcall"),
        "rt_w2p_call_clo_barrier",
        al_sym("clo"),
        al_sym("argc"),
        al_sym("argv_i")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_call_clo_barrier",
      sexp(
        sexp(al_sym("clo"), al_sym("val")),
        sexp(al_sym("argc"), al_sym("i64")),
        sexp(al_sym("argv_i"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("saved_ct"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("catch-top")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("saved_ct"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call-rt"), "rt_call_clo", al_sym("clo"), al_sym("argc"), al_sym("argv_i"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(al_sym("rec"), al_sym("i64"), sexp(al_sym("+"), al_sym("saved_ct"), int64_t{32}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{63392})),
            sexp(al_sym("set!"), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{66624})),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
              sexp(
                al_sym("progn"),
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
            sexp(al_sym("tc-store"), al_sym("catch-top"), al_sym("rec")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("call-rt"), "rt_call_clo", al_sym("clo"), al_sym("argc"), al_sym("argv_i"))
                )
              ),
              sexp(al_sym("tc-store"), al_sym("catch-top"), al_sym("saved_ct")),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      )
    )
  );
}

/// Part 2 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_call_clo_task_vec .. rt_w2p_actor_reclaim_heap (3 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_call_clo_task_vec",
      sexp(sexp(al_sym("clo"), al_sym("val")), sexp(al_sym("args_vec"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_task_fresh_p"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("th"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_alloc_clo",
                sexp(al_sym("sym-addr"), "rt_w2p_task_vec_entry"),
                int64_t{0},
                int64_t{2},
                sexp(nullptr)
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("th")), int64_t{4})
            ),
            int64_t{40},
            al_sym("clo")
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("th")), int64_t{4})
            ),
            int64_t{48},
            al_sym("args_vec")
          ),
          sexp(al_sym("tailcall"), "rt_w2p_task_fresh_arena", al_sym("th"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("saved_ct"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("catch-top")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("saved_ct"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call-rt"), "rt_call_clo_vec", al_sym("clo"), al_sym("args_vec"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(al_sym("rec"), al_sym("i64"), sexp(al_sym("+"), al_sym("saved_ct"), int64_t{32}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{63392})),
            sexp(al_sym("set!"), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{66624})),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("rec"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
              sexp(
                al_sym("progn"),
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
            sexp(al_sym("tc-store"), al_sym("catch-top"), al_sym("rec")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("call-rt"), "rt_call_clo_vec", al_sym("clo"), al_sym("args_vec"))
                )
              ),
              sexp(al_sym("tc-store"), al_sym("catch-top"), al_sym("saved_ct")),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_apply1_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("self"), al_sym("val"), sexp(al_sym("clo-self"))),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("self")), int64_t{4})
            )
          ),
          sexp(
            al_sym("fn"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{40})
          ),
          sexp(
            al_sym("arg"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{48})
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("call-clo"), al_sym("fn"), al_sym("arg")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_reclaim_heap",
      sexp(sexp(al_sym("tc"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_w2p_pool_reset_scratch"),
      sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
            sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end"))),
            sexp(al_sym("alt_s"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
            sexp(al_sym("alt_e"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end"))),
            sexp(al_sym("rb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-buf"))),
            sexp(al_sym("rc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("remset-cap"))),
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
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
              al_sym("munmap"),
              al_sym("os"),
              sexp(al_sym("-"), al_sym("oe"), al_sym("os"))
            )
          ),
          sexp(al_sym("tc-store"), al_sym("old-start"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("old-end"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("old-bump"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("alt_s"), int64_t{0}),
              sexp(al_sym("!="), al_sym("alt_s"), al_sym("os")),
              sexp(al_sym("!="), al_sym("alt_s"), al_sym("ns")),
              sexp(al_sym("u>"), al_sym("alt_e"), al_sym("alt_s"))
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("alt_s"),
              sexp(al_sym("-"), al_sym("alt_e"), al_sym("alt_s"))
            )
          ),
          sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("rb"), int64_t{0}),
              sexp(al_sym(">"), al_sym("rc"), int64_t{0})
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("rb"),
              sexp(al_sym("shl"), al_sym("rc"), int64_t{3})
            )
          ),
          sexp(al_sym("tc-store"), al_sym("remset-buf"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
          sexp(al_sym("tc-store"), al_sym("remset-cap"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("ne"), al_sym("ns")),
              sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("ne"), al_sym("ns")), int64_t{65536})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("nend"), al_sym("i64"), sexp(al_sym("+"), al_sym("ns"), int64_t{65536}))),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                al_sym("nend"),
                sexp(al_sym("-"), al_sym("ne"), al_sym("nend"))
              ),
              sexp(al_sym("tc-store"), al_sym("nursery-end"), al_sym("nend")),
              sexp(al_sym("tc-store"), al_sym("nursery-size"), int64_t{65536}),
              sexp(al_sym("hl-set"), al_sym("nend"))
            )
          ),
          sexp(al_sym("tc-store"), al_sym("semi-size"), int64_t{65536})
        )
      )
    )
  );
}

/// Part 3 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_actor_catch (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_actor_catch",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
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
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{264})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sv"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("act"), int64_t{0}),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{96}
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("cur_msg"), al_sym("val"), al_sym("msg"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63392})),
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
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sv"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "rt_d_err_pfx")
            ),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, al_sym("cur_msg")),
            sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
            sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{1}),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{344})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{352})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{8})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{360})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{16})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{376})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{24})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{384})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{32})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{392})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sv")), int64_t{40})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_sb_unlock_locks", al_sym("cur_msg")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sb_ptr"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("is_n"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb_ptr")),
                  int64_t{2376}
                )
              ),
              sexp(
                al_sym("in_sblim"),
                al_sym("i64"),
                sexp(al_sym("tc-load"), al_sym("sb-stack-limit"))
              ),
              sexp(
                al_sym("out_sblim"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sb_ptr")),
                  int64_t{216}
                )
              ),
              sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cur_msg"))),
              sexp(al_sym("mobj"), al_sym("i64"), sexp(al_sym("and"), al_sym("mw"), int64_t{-8})),
              sexp(al_sym("ns0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
              sexp(al_sym("os0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
              sexp(al_sym("oe0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("in_sblim"), int64_t{0}),
                sexp(al_sym("!="), al_sym("in_sblim"), al_sym("out_sblim"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("tc-store"), al_sym("sb-stack-limit"), int64_t{0}),
                sexp(
                  al_sym("sys-void"),
                  al_sym("munmap"),
                  sexp(al_sym("-"), al_sym("in_sblim"), int64_t{131072}),
                  int64_t{16777216}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("ns0"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("mobj"), al_sym("ns0")),
                  sexp(al_sym("u<"), al_sym("mobj"), al_sym("ne0"))
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("os0"), int64_t{0}),
                  sexp(al_sym("u>="), al_sym("mobj"), al_sym("os0")),
                  sexp(al_sym("u<"), al_sym("mobj"), al_sym("oe0"))
                )
              ),
              sexp(al_sym("set!"), al_sym("cur_msg"), sexp(al_sym("data"), "rt_d_msg_user"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("is_n"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("j0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_job")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("j0"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("jn"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("j0")), int64_t{8})
                      ),
                      sexp(
                        al_sym("nw"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("done_p"),
                        al_sym("ptr"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_done"))
                      )
                    ),
                    sexp(
                      al_sym("xchg"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("j0")),
                      int64_t{16},
                      al_sym("jn")
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("d"),
                            al_sym("i64"),
                            sexp(al_sym("load-acq"), al_sym("i64"), al_sym("done_p"), int64_t{0})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u>="), al_sym("d"), al_sym("nw")),
                          sexp(al_sym("break"))
                        ),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("futex"),
                          sexp(al_sym("sym-addr"), "rt_pool_l0_done"),
                          int64_t{128},
                          al_sym("d"),
                          int64_t{0},
                          int64_t{0},
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_job")),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("out_a"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("j0")), int64_t{40})
                        ),
                        sexp(
                          al_sym("mbytes"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("j0")), int64_t{48})
                        ),
                        sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("out_a"), int64_t{0}),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("jn")),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("e"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("loadx"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("out_a")),
                                  al_sym("k"),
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
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("j0"), al_sym("mbytes"))
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("j1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xchg"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_job")),
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("j1"), int64_t{0}),
                  sexp(
                    al_sym("xchg"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("j1")),
                    int64_t{16},
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("j1")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("h"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_helpers")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("if"), sexp(al_sym("=="), al_sym("h"), int64_t{0}), sexp(al_sym("break"))),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("futex"),
                      sexp(al_sym("sym-addr"), "rt_pool_l1_helpers"),
                      int64_t{128},
                      al_sym("h"),
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("j1"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("jn1"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("j1")), int64_t{8})
                      ),
                      sexp(
                        al_sym("out_a"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("j1")), int64_t{40})
                      ),
                      sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("out_a"), int64_t{0}),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("k"), al_sym("jn1")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("e"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("out_a")),
                                al_sym("k"),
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
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_pool_exit_steal", al_sym("sb_ptr"))
          )
        ),
        sexp(al_sym("call-void"), "rt_sb_unlock_locks", al_sym("cur_msg")),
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
              sexp(al_sym("=="), al_sym("node"), int64_t{0}),
              sexp(al_sym("break"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{400})),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{33554424})),
                int64_t{0}
              )
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("node"), int64_t{33554432})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{280})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{288})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{296})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{304})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{480})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{488})),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sblim"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sb-stack-limit")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("sblim"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("tc-store"), al_sym("sb-stack-limit"), int64_t{0}),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                sexp(al_sym("-"), al_sym("sblim"), int64_t{131072}),
                int64_t{16777216}
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_actor_reclaim_heap", al_sym("tc")),
        sexp(al_sym("call-void"), "rt_sb_longjmp", sexp(nullptr)),
        sexp(al_sym("ret"))
      )
    )
  );
}

/// Part 4 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_apply_list_entry .. rt_w2p_coll_elem (3 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_apply_list_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("act"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{264})),
              int64_t{0}
            )
          ),
          sexp(al_sym("sv"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{344})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{8},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{352})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{16},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{360})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{24},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{376})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{32},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{384})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sv"),
          int64_t{40},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{392})),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("act")),
          int64_t{96},
          sexp(al_sym("ptr->i64"), al_sym("sv"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{63392})),
          int64_t{0},
          sexp(al_sym("sym-addr"), "rt_w2p_actor_catch")
        ),
        sexp(al_sym("tc-store"), al_sym("sandbox"), int64_t{0}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("fn"),
              al_sym("val"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{80}
              )
            ),
            sexp(
              al_sym("amsg"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("act")),
                int64_t{88}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("act")),
            int64_t{80},
            sexp(nullptr)
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("args"), al_sym("val"), sexp(nullptr))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("amsg"), int64_t{0}),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("dec"), al_sym("val")), sexp(al_sym("ok"), al_sym("i64"))),
                sexp(al_sym("call"), "rt_wire_decode", al_sym("amsg")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("act")),
                  int64_t{88},
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("amsg")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("args"), al_sym("dec"))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("_ign"),
                  al_sym("val"),
                  sexp(al_sym("call-rt"), "rt_apply_list", al_sym("fn"), al_sym("args"))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tc1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                  sexp(
                    al_sym("act1"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{264})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{63392})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("act1"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("act1")),
                    int64_t{96},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2p_actor_reclaim_heap", al_sym("tc1"))
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pmap_chunk_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("self"), al_sym("val"), sexp(al_sym("clo-self"))),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("self")), int64_t{4})
            )
          ),
          sexp(
            al_sym("fn"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{40})
          ),
          sexp(
            al_sym("v"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{48})
          ),
          sexp(
            al_sym("lo"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{56})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{64})),
              int64_t{3}
            )
          ),
          sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo"))),
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("cnt"))
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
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
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  ),
                  sexp(al_sym("+"), al_sym("lo"), al_sym("i")),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("res"), al_sym("val"), sexp(al_sym("call-clo"), al_sym("fn"), al_sym("el"))),
              sexp(
                al_sym("oobj"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5})
              ),
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("u>="), al_sym("oobj"), al_sym("ns")),
                sexp(al_sym("u<"), al_sym("oobj"), al_sym("ne"))
              ),
              sexp(
                al_sym("storex"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("oobj")),
                al_sym("i"),
                int64_t{8},
                int64_t{16},
                al_sym("res")
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  al_sym("oobj"),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                ),
                sexp(al_sym("val->i64"), al_sym("res"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_coll_elem",
      sexp(sexp(al_sym("coll"), al_sym("val")), sexp(al_sym("idx"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("coll"))),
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
          ),
          sexp(
            al_sym("iv"),
            al_sym("val"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("loadx"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              al_sym("idx"),
              int64_t{8},
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_b_i64_vec_ref", al_sym("coll"), al_sym("iv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{56}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_b_f64_vec_ref", al_sym("coll"), al_sym("iv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{88}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_b_f32_vec_ref", al_sym("coll"), al_sym("iv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("call"), "rt_b_i32_vec_ref", al_sym("coll"), al_sym("iv"))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_b_u8_vec_ref", al_sym("coll"), al_sym("iv"))
        )
      )
    )
  );
}

/// Part 5 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pfold_chunk_entry .. rt_w2p_count_allowed_cpus (3 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pfold_chunk_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("self"), al_sym("val"), sexp(al_sym("clo-self"))),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("self")), int64_t{4})
            )
          ),
          sexp(
            al_sym("map_fn"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{40})
          ),
          sexp(
            al_sym("comb"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{48})
          ),
          sexp(
            al_sym("acc"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{56})
          ),
          sexp(
            al_sym("xs"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{64})
          ),
          sexp(
            al_sym("lo"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{72})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{80})),
              int64_t{3}
            )
          ),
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
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{5})
                ),
                int64_t{0}
              ),
              int64_t{248}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), al_sym("lo"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("comb")), int64_t{4})
                ),
                int64_t{8}
              ),
              sexp(al_sym("sym-addr"), "rt_b_add")
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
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
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{5})
                      ),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("mv"),
                    al_sym("val"),
                    sexp(al_sym("call-clo"), al_sym("map_fn"), al_sym("el"))
                  ),
                  sexp(al_sym("aw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("acc"))),
                  sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("mv")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), sexp(al_sym("or"), al_sym("aw"), al_sym("mw")), int64_t{7}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("sw"), al_sym("i64")), sexp(al_sym("ov"), al_sym("b1"))),
                    sexp(al_sym("add-ovf"), al_sym("aw"), al_sym("mw")),
                    sexp(
                      al_sym("if"),
                      al_sym("ov"),
                      sexp(
                        al_sym("set!"),
                        al_sym("acc"),
                        sexp(al_sym("call-clo"), al_sym("comb"), al_sym("acc"), al_sym("mv"))
                      ),
                      sexp(al_sym("set!"), al_sym("acc"), sexp(al_sym("i64->val"), al_sym("sw")))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(al_sym("call-clo"), al_sym("comb"), al_sym("acc"), al_sym("mv"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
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
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("mv"),
                  al_sym("val"),
                  sexp(al_sym("call-clo"), al_sym("map_fn"), al_sym("el"))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("call-clo"), al_sym("comb"), al_sym("acc"), al_sym("mv"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sub"), int64_t{136}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("raw"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{5})
                      ),
                      al_sym("i"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("el"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("sar"), sexp(al_sym("shl"), al_sym("raw"), int64_t{3}), int64_t{3}),
                        al_sym("raw")
                      ),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("raw"), int64_t{3})),
                      sexp(al_sym("call"), "rt_i64_to_val", al_sym("raw"))
                    )
                  ),
                  sexp(
                    al_sym("mv"),
                    al_sym("val"),
                    sexp(al_sym("call-clo"), al_sym("map_fn"), al_sym("el"))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("call-clo"), al_sym("comb"), al_sym("acc"), al_sym("mv"))
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{248}),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("el"),
                      al_sym("val"),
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
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(
                                  al_sym("+"),
                                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{5}),
                                  int64_t{16}
                                )
                              ),
                              al_sym("i")
                            )
                          ),
                          int64_t{3}
                        )
                      )
                    ),
                    sexp(
                      al_sym("mv"),
                      al_sym("val"),
                      sexp(al_sym("call-clo"), al_sym("map_fn"), al_sym("el"))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(al_sym("call-clo"), al_sym("comb"), al_sym("acc"), al_sym("mv"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sub"), int64_t{184}),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("el"),
                        al_sym("val"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(
                              al_sym("sext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i32"),
                                sexp(
                                  al_sym("i64->ptr"),
                                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{5})
                                ),
                                al_sym("i"),
                                int64_t{4},
                                int64_t{16}
                              )
                            ),
                            int64_t{3}
                          )
                        )
                      ),
                      sexp(
                        al_sym("mv"),
                        al_sym("val"),
                        sexp(al_sym("call-clo"), al_sym("map_fn"), al_sym("el"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(al_sym("call-clo"), al_sym("comb"), al_sym("acc"), al_sym("mv"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("el"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w2p_coll_elem", al_sym("xs"), al_sym("i"))
                      ),
                      sexp(
                        al_sym("mv"),
                        al_sym("val"),
                        sexp(al_sym("call-clo"), al_sym("map_fn"), al_sym("el"))
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(al_sym("call-clo"), al_sym("comb"), al_sym("acc"), al_sym("mv"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_alloc_vec_nil",
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("n"), int64_t{0}),
          sexp(al_sym(">"), al_sym("n"), int64_t{33554432})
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
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("n"), int64_t{8}))
          ),
          sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p"))),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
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
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("storex"),
            al_sym("val"),
            al_sym("pp"),
            al_sym("i"),
            int64_t{8},
            int64_t{16},
            sexp(nullptr)
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_count_allowed_cpus",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              int64_t{-100},
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2p_thread_status")),
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4096})),
            sexp(
              al_sym("nr"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("read"),
                al_sym("fd"),
                sexp(al_sym("ptr->i64"), al_sym("buf")),
                int64_t{4096}
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{13}), al_sym("nr")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("buf"), al_sym("i")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0}),
                    int64_t{7812726516167831619LL}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{8})
                    ),
                    int64_t{1684371311}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{12})
                    ),
                    int64_t{58}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{13})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("nr")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("c"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                          )
                        ),
                        sexp(al_sym("lc"), al_sym("i64"), sexp(al_sym("or"), al_sym("c"), int64_t{32}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("c"), int64_t{10}),
                        sexp(al_sym("ret"), al_sym("cnt"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym(">="), al_sym("c"), int64_t{48}),
                          sexp(al_sym("<="), al_sym("c"), int64_t{57})
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("cnt"),
                          sexp(
                            al_sym("+"),
                            al_sym("cnt"),
                            sexp(al_sym("popcnt"), sexp(al_sym("-"), al_sym("c"), int64_t{48}))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym(">="), al_sym("lc"), int64_t{97}),
                            sexp(al_sym("<="), al_sym("lc"), int64_t{102})
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("cnt"),
                            sexp(
                              al_sym("+"),
                              al_sym("cnt"),
                              sexp(al_sym("popcnt"), sexp(al_sym("-"), al_sym("lc"), int64_t{87}))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym("!="), al_sym("c"), int64_t{44}),
                              sexp(al_sym("!="), al_sym("c"), int64_t{9}),
                              sexp(al_sym("!="), al_sym("c"), int64_t{32})
                            ),
                            sexp(al_sym("ret"), int64_t{0})
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("i"), al_sym("nr")),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                  ),
                  int64_t{10}
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    )
  );
}

/// Part 6 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_count_online_cpus .. rt_w2p_pool_alloc_scratch (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_count_online_cpus",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              int64_t{-100},
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2p_cpu_online")),
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{4})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{128})),
            sexp(
              al_sym("nr"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("read"),
                al_sym("fd"),
                sexp(al_sym("ptr->i64"), al_sym("buf")),
                int64_t{127}
              )
            )
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("nr"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{4})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cnt"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("nr")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("c"), int64_t{48}),
                    sexp(al_sym("<="), al_sym("c"), int64_t{57})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("a"), al_sym("i64"), int64_t{0})),
                    sexp(
                      al_sym("while"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("<"), al_sym("i"), al_sym("nr")),
                        sexp(
                          al_sym(">="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                          ),
                          int64_t{48}
                        ),
                        sexp(
                          al_sym("<="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                          ),
                          int64_t{57}
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("a"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("*"), al_sym("a"), int64_t{10}),
                          sexp(
                            al_sym("-"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                            ),
                            int64_t{48}
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("<"), al_sym("i"), al_sym("nr")),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                          ),
                          int64_t{45}
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("b"), al_sym("i64"), int64_t{0})),
                        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1})),
                        sexp(
                          al_sym("while"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("<"), al_sym("i"), al_sym("nr")),
                            sexp(
                              al_sym(">="),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                              ),
                              int64_t{48}
                            ),
                            sexp(
                              al_sym("<="),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                              ),
                              int64_t{57}
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("b"),
                            sexp(
                              al_sym("+"),
                              sexp(al_sym("*"), al_sym("b"), int64_t{10}),
                              sexp(
                                al_sym("-"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), al_sym("i"))
                                ),
                                int64_t{48}
                              )
                            )
                          ),
                          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">="), al_sym("b"), al_sym("a")),
                          sexp(
                            al_sym("set!"),
                            al_sym("cnt"),
                            sexp(
                              al_sym("+"),
                              al_sym("cnt"),
                              sexp(al_sym("+"), sexp(al_sym("-"), al_sym("b"), al_sym("a")), int64_t{1})
                            )
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
                al_sym("cnt"),
                int64_t{4}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_env_max_workers",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("vp"), al_sym("i64")), sexp(al_sym("vl"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_w2p_env_get",
          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w2p_env_max_workers")),
          int64_t{23}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("vp"), int64_t{0}),
            sexp(al_sym("=="), al_sym("vl"), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("acc"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("vl")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ch"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("vp")), al_sym("i"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("ch"), int64_t{48}),
                  sexp(al_sym(">"), al_sym("ch"), int64_t{57})
                ),
                sexp(al_sym("ret"), int64_t{1})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("-"), al_sym("ch"), int64_t{48}))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("acc"), int64_t{922337203685477580LL}),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("acc"), int64_t{922337203685477580LL}),
                      sexp(al_sym(">"), al_sym("d"), int64_t{7})
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("acc"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("acc"), int64_t{10}), al_sym("d"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("acc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{1})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("acc"), int64_t{1024}),
              int64_t{1024},
              al_sym("acc")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_worker_count",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ncpu0"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_count_allowed_cpus")),
          sexp(
            al_sym("ncpu"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("ncpu0"), int64_t{0}),
              sexp(al_sym("call"), "rt_w2p_count_online_cpus"),
              al_sym("ncpu0")
            )
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2p_pool_cap_of", al_sym("ncpu"))
          ),
          sexp(al_sym("env_tot"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_env_max_workers"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("env_tot"), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ecap"), al_sym("i64"), sexp(al_sym("-"), al_sym("env_tot"), int64_t{1}))),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("ecap"), al_sym("base")),
                al_sym("ecap"),
                al_sym("base")
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("base"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_nursery_sz",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("semi"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_semi_sz")),
          sexp(
            al_sym("wsz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("semi"), int64_t{16777216}),
              int64_t{16777216},
              al_sym("semi")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("semi"), int64_t{16777216}),
          sexp(al_sym("ret"), al_sym("wsz"), int64_t{34})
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
            sexp(al_sym("!="), sexp(al_sym("call"), "rt_w1s_rlim_ge2", int64_t{-1}), int64_t{0})
          ),
          sexp(al_sym("ret"), al_sym("wsz"), int64_t{16418})
        ),
        sexp(al_sym("ret"), al_sym("wsz"), int64_t{34})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_alloc_scratch",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sc"), al_sym("i64"), sexp(al_sym("call"), "rt_perm_alloc", int64_t{2688}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sc"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("ssz0"), al_sym("i64")), sexp(al_sym("mfl0"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2p_pool_nursery_sz"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ssz"), al_sym("i64"), al_sym("ssz0")),
              sexp(al_sym("mfl"), al_sym("i64"), al_sym("mfl0")),
              sexp(
                al_sym("ns"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("ssz"),
                  int64_t{3},
                  al_sym("mfl"),
                  int64_t{-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("ns"), int64_t{-4096})
                ),
                sexp(al_sym("!="), al_sym("mfl"), int64_t{34})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("ssz"), int64_t{16777216}),
                sexp(al_sym("set!"), al_sym("mfl"), int64_t{34}),
                sexp(
                  al_sym("set!"),
                  al_sym("ns"),
                  sexp(
                    al_sym("sys"),
                    al_sym("mmap"),
                    int64_t{0},
                    al_sym("ssz"),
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
                sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("ns"), int64_t{-4096})
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mfl"), int64_t{16418}),
              sexp(al_sym("call-void"), "rt_w1s_thp_hint", al_sym("ns"), al_sym("ssz"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("os"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("oe"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("mfl"), int64_t{16418}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("osz"), al_sym("i64"), sexp(al_sym("shl"), al_sym("ssz"), int64_t{1})),
                    sexp(
                      al_sym("om"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("mmap"),
                        int64_t{0},
                        al_sym("osz"),
                        int64_t{3},
                        int64_t{16418},
                        int64_t{-1},
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">"), al_sym("om"), int64_t{0}),
                      sexp(al_sym("u<="), al_sym("om"), int64_t{-4096})
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("os"), al_sym("om")),
                      sexp(al_sym("set!"), al_sym("oe"), sexp(al_sym("+"), al_sym("om"), al_sym("osz")))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sc")))),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, al_sym("ns")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("sp"),
                  int64_t{8},
                  sexp(al_sym("+"), al_sym("ns"), al_sym("ssz"))
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, al_sym("ssz")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, al_sym("os")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{32}, al_sym("oe")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{40}, al_sym("os")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{48}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{56}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{64}, al_sym("ssz")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("sp"),
                  int64_t{72},
                  sexp(al_sym("+"), al_sym("sc"), int64_t{80})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2128})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2136})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2144})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2152})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2672})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sc"), int64_t{2680})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("ret"), al_sym("sc"))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 7 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_reset_scratch (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_reset_scratch",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("sc"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648}))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sc"), int64_t{0}),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_w2p_sbin_release_all", int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sc"), int64_t{56}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("sc"), int64_t{64}, int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sc"), int64_t{72}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc"))
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sc"), int64_t{104}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sc"), int64_t{112}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sc"), int64_t{120}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sc"), int64_t{128}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sc"), int64_t{136}, int64_t{0}),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sc"), int64_t{144}, int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
          sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
          sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start")))
        ),
        sexp(al_sym("hp-set"), al_sym("ns")),
        sexp(al_sym("hl-set"), al_sym("ne")),
        sexp(al_sym("tc-store"), al_sym("old-bump"), al_sym("os")),
        sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
        sexp(al_sym("tc-store"), al_sym("arena-depth"), int64_t{0}),
        sexp(al_sym("tc-store"), al_sym("arena-base"), int64_t{0}),
        sexp(al_sym("tc-store"), al_sym("mv-count"), int64_t{0}),
        sexp(al_sym("tc-store"), al_sym("mv-marker"), int64_t{0}),
        sexp(al_sym("tc-store"), al_sym("catch-top"), int64_t{0}),
        sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{0}, sexp(nullptr)),
        sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{1}, sexp(nullptr)),
        sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{2}, sexp(nullptr)),
        sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{3}, sexp(nullptr)),
        sexp(al_sym("tc-store"), al_sym("root-stash"), sexp(nullptr))
      )
    )
  );
}

/// Part 8 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_enter_steal (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_enter_steal",
      sexp(sexp(al_sym("save_buf"), al_sym("i64")), sexp(al_sym("is_nest"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("sc"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("is_nest"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sc0"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("sc"), al_sym("sc0")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sc"), sexp(al_sym("call"), "rt_w2p_pool_alloc_scratch")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sc"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_scratch")),
                  int64_t{0},
                  al_sym("sc")
                )
              )
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("sc"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69640})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("sc"), sexp(al_sym("call"), "rt_w2p_pool_alloc_scratch")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sc"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69640})),
                  int64_t{0},
                  al_sym("sc")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("save_buf")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sb"), int64_t{0}, sexp(al_sym("hp-get"))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sb"), int64_t{8}, sexp(al_sym("hl-get"))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{16},
            sexp(al_sym("tc-load"), al_sym("nursery-start"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{24},
            sexp(al_sym("tc-load"), al_sym("nursery-end"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{32},
            sexp(al_sym("tc-load"), al_sym("nursery-size"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{40},
            sexp(al_sym("tc-load"), al_sym("old-start"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{48},
            sexp(al_sym("tc-load"), al_sym("old-end"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{56},
            sexp(al_sym("tc-load"), al_sym("old-bump"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{64},
            sexp(al_sym("tc-load"), al_sym("old-alt-start"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{72},
            sexp(al_sym("tc-load"), al_sym("old-alt-end"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{80},
            sexp(al_sym("tc-load"), al_sym("semi-size"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{88},
            sexp(al_sym("tc-load"), al_sym("remset-buf"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{96},
            sexp(al_sym("tc-load"), al_sym("remset-count"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{104},
            sexp(al_sym("tc-load"), al_sym("remset-cap"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{112},
            sexp(al_sym("tc-load"), al_sym("arena-base"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{120},
            sexp(al_sym("tc-load"), al_sym("arena-depth"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{128},
            sexp(al_sym("tc-load"), al_sym("non-main"))
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            al_sym("sb"),
            int64_t{136},
            sexp(al_sym("tc-load"), al_sym("mv-roots"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            al_sym("sb"),
            int64_t{144},
            sexp(al_sym("tc-load"), al_sym("mv-roots"), int64_t{1})
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            al_sym("sb"),
            int64_t{152},
            sexp(al_sym("tc-load"), al_sym("mv-roots"), int64_t{2})
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            al_sym("sb"),
            int64_t{160},
            sexp(al_sym("tc-load"), al_sym("mv-roots"), int64_t{3})
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            al_sym("sb"),
            int64_t{168},
            sexp(al_sym("tc-load"), al_sym("root-stash"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{176},
            sexp(al_sym("tc-load"), al_sym("catch-top"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{184},
            sexp(al_sym("tc-load"), al_sym("mv-count"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{192},
            sexp(al_sym("tc-load"), al_sym("mv-marker"))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sb"), int64_t{200}, al_sym("sc")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{208},
            sexp(al_sym("tc-load"), al_sym("sandbox"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{216},
            sexp(al_sym("tc-load"), al_sym("sb-stack-limit"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{224},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{232},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{432})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{240},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{248},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69696})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2304},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2312},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2320},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2328},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69752})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2336},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69760})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2344},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69768})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2352},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69776})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2360},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69784})),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2368},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69792})),
              int64_t{0}
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sb"), int64_t{2376}, al_sym("is_nest")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("sb"),
            int64_t{2384},
            sexp(al_sym("tc-load"), al_sym("arena-epoch"))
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
                    al_sym("cad"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("ad"), int64_t{64}),
                      int64_t{64},
                      al_sym("ad")
                    )
                  )
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("save_buf"), int64_t{256})),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
                  sexp(al_sym("shl"), al_sym("cad"), int64_t{5})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("cad"), int64_t{1}),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("save_buf"), int64_t{2392})),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                    sexp(al_sym("shl"), al_sym("cad"), int64_t{3})
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("scp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sc")))),
            sexp(al_sym("hp-set"), sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{0})),
            sexp(al_sym("hl-set"), sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{8})),
            sexp(
              al_sym("tc-store"),
              al_sym("nursery-start"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{0})
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("nursery-end"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{8})
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("nursery-size"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{16})
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("old-start"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{24})
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("old-end"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{32})
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("old-bump"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{40})
            ),
            sexp(al_sym("tc-store"), al_sym("old-alt-start"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("old-alt-end"), int64_t{0}),
            sexp(
              al_sym("tc-store"),
              al_sym("remset-buf"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{48})
            ),
            sexp(al_sym("tc-store"), al_sym("remset-count"), int64_t{0}),
            sexp(
              al_sym("tc-store"),
              al_sym("remset-cap"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{56})
            ),
            sexp(
              al_sym("tc-store"),
              al_sym("semi-size"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("scp"), int64_t{64})
            ),
            sexp(al_sym("tc-store"), al_sym("arena-base"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("arena-depth"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("arena-epoch"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("non-main"), int64_t{2}),
            sexp(al_sym("tc-store"), al_sym("sandbox"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
              int64_t{0},
              al_sym("save_buf")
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
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69696})),
              int64_t{0},
              int64_t{0}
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
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69752})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69760})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69768})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69776})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69784})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69792})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("tc-store"), al_sym("catch-top"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("mv-count"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("mv-marker"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{0}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{1}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{2}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("mv-roots"), int64_t{3}, sexp(nullptr)),
            sexp(al_sym("tc-store"), al_sym("root-stash"), sexp(nullptr))
          )
        )
      )
    )
  );
}

/// Part 9 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_exit_steal .. rt_w2p_pool_dec_out (3 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_exit_steal",
      sexp(sexp(al_sym("save_buf"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sb"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("save_buf"))),
          sexp(
            al_sym("sc"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{200})
          ),
          sexp(al_sym("scp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sc"))),
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_w2p_sbin_release_all", int64_t{1}),
          sexp(
            al_sym("progn"),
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
        ),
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
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
            sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{0},
          sexp(al_sym("tc-load"), al_sym("nursery-start"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{8},
          sexp(al_sym("tc-load"), al_sym("nursery-end"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{16},
          sexp(al_sym("tc-load"), al_sym("nursery-size"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{24},
          sexp(al_sym("tc-load"), al_sym("old-start"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{32},
          sexp(al_sym("tc-load"), al_sym("old-end"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{40},
          sexp(al_sym("tc-load"), al_sym("old-start"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{48},
          sexp(al_sym("tc-load"), al_sym("remset-buf"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{56},
          sexp(al_sym("tc-load"), al_sym("remset-cap"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("scp"),
          int64_t{64},
          sexp(al_sym("tc-load"), al_sym("semi-size"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("sa"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-start"))),
            sexp(al_sym("se"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-alt-end")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("sa"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("se"), al_sym("sa")),
              sexp(al_sym("!="), al_sym("sa"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("!="), al_sym("sa"), sexp(al_sym("tc-load"), al_sym("old-start")))
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("sa"),
              sexp(al_sym("-"), al_sym("se"), al_sym("sa"))
            )
          )
        ),
        sexp(al_sym("hp-set"), sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{0})),
        sexp(al_sym("hl-set"), sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{8})),
        sexp(
          al_sym("tc-store"),
          al_sym("nursery-start"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{16})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("nursery-end"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{24})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("nursery-size"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{32})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("old-start"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{40})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("old-end"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{48})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("old-bump"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{56})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("old-alt-start"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{64})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("old-alt-end"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{72})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("semi-size"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{80})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("remset-buf"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{88})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("remset-count"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{96})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("remset-cap"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{104})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("arena-base"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{112})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("arena-epoch"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2384})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ad"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{120})
            )
          ),
          sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("ad")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("ad"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cad"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("ad"), int64_t{64}),
                    int64_t{64},
                    al_sym("ad")
                  )
                )
              ),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("save_buf"), int64_t{256})),
                sexp(al_sym("shl"), al_sym("cad"), int64_t{5})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("cad"), int64_t{1}),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("save_buf"), int64_t{2392})),
                  sexp(al_sym("shl"), al_sym("cad"), int64_t{3})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("non-main"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{128})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("mv-roots"),
          int64_t{0},
          sexp(al_sym("load"), al_sym("val"), al_sym("sb"), int64_t{136})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("mv-roots"),
          int64_t{1},
          sexp(al_sym("load"), al_sym("val"), al_sym("sb"), int64_t{144})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("mv-roots"),
          int64_t{2},
          sexp(al_sym("load"), al_sym("val"), al_sym("sb"), int64_t{152})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("mv-roots"),
          int64_t{3},
          sexp(al_sym("load"), al_sym("val"), al_sym("sb"), int64_t{160})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("root-stash"),
          sexp(al_sym("load"), al_sym("val"), al_sym("sb"), int64_t{168})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("catch-top"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{176})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("mv-count"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{184})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("mv-marker"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{192})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("sandbox"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{208})
        ),
        sexp(
          al_sym("tc-store"),
          al_sym("sb-stack-limit"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{216})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{224})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{432})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{232})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69648})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{240})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69696})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{248})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69704})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2304})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69712})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2312})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69720})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2320})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69752})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2328})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69760})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2336})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69768})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2344})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69776})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2352})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69784})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2360})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69792})),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), al_sym("sb"), int64_t{2368})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_enc_out",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{0}),
            sexp(al_sym("=="), al_sym("w"), int64_t{7})
          ),
          sexp(al_sym("ret"), al_sym("w"))
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("m"), al_sym("i64")), sexp(al_sym("st"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2p_xfer_pack", al_sym("v")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("m"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w2p_xfer_raise", al_sym("st"))
          ),
          sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("m"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_dec_out",
      sexp(sexp(al_sym("enc"), al_sym("i64")), sexp(al_sym("keep"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("enc"), int64_t{7}), int64_t{0}),
          sexp(al_sym("=="), al_sym("enc"), int64_t{7})
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("enc")))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("msg"), al_sym("i64"), sexp(al_sym("and"), al_sym("enc"), int64_t{-8})),
          sexp(
            al_sym("v"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_xfer_unpack", al_sym("msg"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("keep"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg"))
        ),
        sexp(al_sym("ret"), al_sym("v"))
      )
    )
  );
}

/// Part 10 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_check_traps .. rt_w2p_is_ok_sym (5 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_check_traps",
      sexp(
        sexp(al_sym("out_arr"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("free_job"), al_sym("i64")),
        sexp(al_sym("job"), al_sym("i64")),
        sexp(al_sym("lock_addr"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("found"), al_sym("i64"), int64_t{-1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("out_arr"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("e"), int64_t{7}), int64_t{3}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("found"), al_sym("i")),
                sexp(al_sym("break"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("if"), sexp(al_sym("<"), al_sym("found"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("err_enc"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("out_arr")),
                al_sym("found"),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(al_sym("j"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("j"), al_sym("n")),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("j"), al_sym("found")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("e"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("out_arr")),
                      al_sym("j"),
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
              )
            ),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("free_job"), int64_t{0}),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("job"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{48}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("lock_addr"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{12}),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lock_addr"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("one"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(al_sym("tcr"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("one")),
              int64_t{0},
              al_sym("err_enc")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69656})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69664})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69672})),
              int64_t{0},
              al_sym("one")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69680})),
              int64_t{0},
              int64_t{1}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69688})),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("err_msg"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w2p_pool_dec_out", al_sym("err_enc"), int64_t{0})
              ),
              sexp(al_sym("_clr"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_pool_rec_clear")),
              sexp(
                al_sym("emsg"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("err_msg")), int64_t{7}),
                    int64_t{2}
                  ),
                  al_sym("err_msg"),
                  sexp(al_sym("call"), "rt_b_format_sexp", al_sym("err_msg"))
                )
              ),
              sexp(al_sym("av"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
            ),
            sexp(al_sym("store"), al_sym("val"), al_sym("av"), int64_t{0}, al_sym("emsg")),
            sexp(al_sym("call-void"), "rt_b_error", int64_t{1}, al_sym("av"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pfold_take_err",
      sexp(
        sexp(al_sym("res_arr"), al_sym("i64")),
        sexp(al_sym("errj"), al_sym("i64")),
        sexp(al_sym("nchunks"), al_sym("i64")),
        sexp(al_sym("mbytes"), al_sym("i64")),
        sexp(al_sym("job"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("err_enc"),
            al_sym("i64"),
            sexp(
              al_sym("loadx"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("res_arr")),
              al_sym("errj"),
              int64_t{8},
              int64_t{0}
            )
          ),
          sexp(al_sym("j"), al_sym("i64"), sexp(al_sym("+"), al_sym("errj"), int64_t{1}))
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("res_arr")),
          al_sym("errj"),
          int64_t{8},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("nchunks")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("res_arr")),
                  al_sym("j"),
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
            ),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("res_arr")),
              al_sym("j"),
              int64_t{8},
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("job"), al_sym("mbytes"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("one"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
            ),
            sexp(al_sym("tcr"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("one")),
            int64_t{0},
            al_sym("err_enc")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69656})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69664})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69672})),
            int64_t{0},
            al_sym("one")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69680})),
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tcr"), int64_t{69688})),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("err_msg"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2p_pool_dec_out", al_sym("err_enc"), int64_t{0})
            ),
            sexp(al_sym("_clr"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_pool_rec_clear"))
          ),
          sexp(al_sym("ret"), al_sym("err_msg"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_rec_clear",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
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
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_prep_job",
      sexp(
        sexp(al_sym("kind"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("lock_to_unlk"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("in_a"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("out_a"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("mbytes"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("n"), int64_t{126}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("sym-addr"), "rt_pool_l0_inline_job")),
            sexp(al_sym("set!"), al_sym("in_a"), sexp(al_sym("+"), al_sym("j"), int64_t{64})),
            sexp(al_sym("set!"), al_sym("out_a"), sexp(al_sym("+"), al_sym("j"), int64_t{1088}))
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("n"), int64_t{1048576}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("lock_to_unlk"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{4}),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lock_to_unlk"))
                  )
                ),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("mbytes"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("shl"), al_sym("n"), int64_t{4}), int64_t{4159}),
                int64_t{-4096}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("j"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                al_sym("mbytes"),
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
                sexp(al_sym("<="), al_sym("j"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("j"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("lock_to_unlk"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{4}),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lock_to_unlk"))
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_fatal_str",
                  sexp(al_sym("data"), "rt_d_w2p_msg_clone_err")
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("set!"), al_sym("in_a"), sexp(al_sym("+"), al_sym("j"), int64_t{64})),
            sexp(
              al_sym("set!"),
              al_sym("out_a"),
              sexp(al_sym("+"), al_sym("in_a"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("jp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("j")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{0}, al_sym("kind")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{8}, al_sym("n")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{16}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{24}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{32}, al_sym("in_a")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{40}, al_sym("out_a")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("jp"), int64_t{48}, al_sym("mbytes")),
          sexp(al_sym("store"), al_sym("val"), al_sym("jp"), int64_t{56}, sexp(nullptr)),
          sexp(
            al_sym("memset"),
            sexp(al_sym("i64->ptr"), al_sym("out_a")),
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
            sexp(al_sym("shl"), al_sym("n"), int64_t{3})
          ),
          sexp(al_sym("ret"), al_sym("j"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_enc_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("self"), al_sym("val"), sexp(al_sym("clo-self"))),
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("self")), int64_t{4})
            )
          ),
          sexp(
            al_sym("payload"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{40})
          ),
          sexp(
            al_sym("is_err"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{48})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("enc_box"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{56})
          ),
          sexp(al_sym("enc"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("enc"),
            sexp(al_sym("call"), "rt_w2p_pool_enc_out", al_sym("payload"))
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("e"), al_sym("i64")), sexp(al_sym("eok"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_w2p_pool_try_enc", al_sym("payload"), int64_t{1}),
            sexp(al_sym("set!"), al_sym("enc"), al_sym("e"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("enc_box")), int64_t{5})
          ),
          int64_t{16},
          al_sym("enc")
        ),
        sexp(al_sym("ret"), sexp(al_sym("true")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_is_ok_sym",
      sexp(sexp(al_sym("x"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("x")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{3}),
          sexp(al_sym("ret"), int64_t{0})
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{3})),
                int64_t{8}
              )
            ),
            sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sn")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{2}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("ptr"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("sw"), int64_t{2}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8}),
                int64_t{2}
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i16"), al_sym("sp"), int64_t{16})
                  ),
                  int64_t{27503}
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        )
      )
    )
  );
}

/// Part 11 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_try_enc_opt .. rt_w2p_fut_build_clo (5 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_try_enc_opt",
      sexp(
        sexp(al_sym("payload"), al_sym("val")),
        sexp(al_sym("is_err"), al_sym("i64")),
        sexp(al_sym("allow_small"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("payload")))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{0}),
              sexp(al_sym("=="), al_sym("pw"), int64_t{7})
            ),
            sexp(al_sym("ret"), al_sym("pw"), int64_t{1})
          )
        )
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("msg"), al_sym("i64")), sexp(al_sym("st"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_w2p_xfer_pack_opt", al_sym("payload"), al_sym("allow_small")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("msg"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("or"),
              al_sym("msg"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                int64_t{1},
                int64_t{3}
              )
            ),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("st"), int64_t{2}),
          sexp(al_sym("ret"), int64_t{3}, int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("why"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2p_xfer_fail_msg", al_sym("st"))
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("fmsg"), al_sym("i64")), sexp(al_sym("fst"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_w2p_xfer_pack_opt", al_sym("why"), al_sym("allow_small")),
            sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("fmsg"), int64_t{3}), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_try_enc",
      sexp(sexp(al_sym("payload"), al_sym("val")), sexp(al_sym("is_err"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(
        al_sym("tailcall"),
        "rt_w2p_pool_try_enc_opt",
        al_sym("payload"),
        al_sym("is_err"),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pool_exec_task",
      sexp(sexp(al_sym("job"), al_sym("i64")), sexp(al_sym("idx"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("jp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("job"))),
          sexp(
            al_sym("kind"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{0})
          ),
          sexp(
            al_sym("in_a"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{32})
          ),
          sexp(al_sym("wclo"), al_sym("val"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{5}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("msg"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("in_a")),
                  al_sym("idx"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("msg"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dst"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{40})),
                      al_sym("idx"),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("msg")),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("msg"), int64_t{48})),
                  al_sym("n")
                ),
                sexp(al_sym("call"), "rt_w2p_xf_reloc_range", al_sym("dst"), al_sym("n"))
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fn"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("jp"), int64_t{56})
              ),
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("in_a")),
                  al_sym("idx"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("wclo"),
              sexp(
                al_sym("call"),
                "rt_alloc_clo",
                sexp(al_sym("sym-addr"), "rt_w2p_apply1_entry"),
                int64_t{0},
                int64_t{2},
                sexp(nullptr)
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
              ),
              int64_t{40},
              al_sym("fn")
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
              ),
              int64_t{48},
              al_sym("el")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{1}),
            sexp(
              al_sym("set!"),
              al_sym("wclo"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(al_sym("i64->ptr"), al_sym("in_a")),
                al_sym("idx"),
                int64_t{8},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("kind"), int64_t{3}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("bounds"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("in_a")),
                      al_sym("idx"),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("shr"), al_sym("bounds"), int64_t{32})),
                  sexp(
                    al_sym("hi"),
                    al_sym("i64"),
                    sexp(al_sym("and"), al_sym("bounds"), int64_t{4294967295LL})
                  ),
                  sexp(
                    al_sym("fn"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("jp"), int64_t{56})
                  ),
                  sexp(
                    al_sym("vv"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("jp"), int64_t{24})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("wclo"),
                  sexp(
                    al_sym("call"),
                    "rt_alloc_clo",
                    sexp(al_sym("sym-addr"), "rt_w2p_pmap_chunk_entry"),
                    int64_t{0},
                    int64_t{4},
                    sexp(nullptr)
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{40},
                  al_sym("fn")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{48},
                  al_sym("vv")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{56},
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{64},
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("hi"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("bounds"),
                    al_sym("i64"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("in_a")),
                      al_sym("idx"),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("shr"), al_sym("bounds"), int64_t{32})),
                  sexp(
                    al_sym("hi"),
                    al_sym("i64"),
                    sexp(al_sym("and"), al_sym("bounds"), int64_t{4294967295LL})
                  ),
                  sexp(
                    al_sym("mfn"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("jp"), int64_t{56})
                  ),
                  sexp(
                    al_sym("ctxp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("load"), al_sym("i64"), al_sym("jp"), int64_t{24}))
                  ),
                  sexp(
                    al_sym("xs"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("ctxp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("comb"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("ctxp"), int64_t{8})
                  ),
                  sexp(
                    al_sym("init_v"),
                    al_sym("val"),
                    sexp(al_sym("load"), al_sym("val"), al_sym("ctxp"), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("wclo"),
                  sexp(
                    al_sym("call"),
                    "rt_alloc_clo",
                    sexp(al_sym("sym-addr"), "rt_w2p_pfold_chunk_entry"),
                    int64_t{0},
                    int64_t{6},
                    sexp(nullptr)
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{40},
                  al_sym("mfn")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{48},
                  al_sym("comb")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{56},
                  al_sym("init_v")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{64},
                  al_sym("xs")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{72},
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("lo"), int64_t{3}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
                  ),
                  int64_t{80},
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("hi"), int64_t{3}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("res"),
              al_sym("val"),
              sexp(al_sym("call-rt"), "rt_b_xa_try", al_sym("wclo"))
            ),
            sexp(
              al_sym("rp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5})
              )
            ),
            sexp(
              al_sym("tag"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{16})
            ),
            sexp(
              al_sym("payload"),
              al_sym("val"),
              sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{24})
            ),
            sexp(
              al_sym("is_err"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_is_ok_sym", al_sym("tag")), int64_t{0}),
                int64_t{0},
                int64_t{1}
              )
            ),
            sexp(al_sym("pw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("payload")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("pw"), int64_t{7}), int64_t{0}),
                sexp(al_sym("=="), al_sym("pw"), int64_t{7})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("out_a"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{40}
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("out_a"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                ),
                int64_t{0},
                al_sym("pw")
              ),
              sexp(al_sym("call-void"), "rt_w2p_pool_reset_scratch")
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("enc"), al_sym("i64")), sexp(al_sym("eok"), al_sym("i64"))),
              sexp(
                al_sym("call"),
                "rt_w2p_pool_try_enc_opt",
                al_sym("payload"),
                al_sym("is_err"),
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("out_a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("job")),
                      int64_t{40}
                    )
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("out_a"), sexp(al_sym("shl"), al_sym("idx"), int64_t{3}))
                  ),
                  int64_t{0},
                  al_sym("enc")
                )
              ),
              sexp(al_sym("call-void"), "rt_w2p_pool_reset_scratch")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_fut_release_blk",
      sexp(sexp(al_sym("blk"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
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
                sexp(al_sym("!="), al_sym("enc"), int64_t{7})
              ),
              sexp(
                al_sym("call-void"),
                "rt_w2p_msg_free",
                sexp(al_sym("and"), al_sym("enc"), int64_t{-8})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("blk")),
              int64_t{8},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                int64_t{16384},
                int64_t{4096}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("blk")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("blk"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_fut_build_clo",
      sexp(sexp(al_sym("blk"), al_sym("i64")), sexp(al_sym("clear_env_first"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("blk"))),
          sexp(
            al_sym("env_msg"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("clear_env_first"), int64_t{0}),
              sexp(al_sym("xchg"), al_sym("i64"), al_sym("bp"), int64_t{32}, int64_t{0}),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp"), int64_t{32})
            )
          ),
          sexp(al_sym("env_lst"), al_sym("val"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("env_msg"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ev"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w2p_xfer_unpack", al_sym("env_msg"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("clear_env_first"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{32},
                int64_t{0}
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("env_msg")),
            sexp(al_sym("set!"), al_sym("env_lst"), al_sym("ev"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("bp2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("blk"))),
            sexp(
              al_sym("fn_p"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp2"), int64_t{8})
            ),
            sexp(
              al_sym("ar"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp2"), int64_t{16})
            ),
            sexp(
              al_sym("nenv"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bp2"), int64_t{24})
            ),
            sexp(
              al_sym("sv"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("env_lst")), int64_t{7}),
                  int64_t{1}
                ),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("env_lst")), int64_t{1})
                  ),
                  int64_t{8}
                ),
                sexp(nullptr)
              )
            ),
            sexp(
              al_sym("clo"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_alloc_clo",
                al_sym("fn_p"),
                al_sym("ar"),
                al_sym("nenv"),
                al_sym("sv")
              )
            ),
            sexp(
              al_sym("cur"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("env_lst")), int64_t{7}),
                  int64_t{1}
                ),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("env_lst")), int64_t{1})
                  ),
                  int64_t{16}
                ),
                sexp(nullptr)
              )
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("nenv")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ev"),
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
                    al_sym("nx"),
                    al_sym("val"),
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
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("clo")), int64_t{4}),
                    sexp(al_sym("+"), int64_t{40}, sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                  ),
                  sexp(al_sym("val->i64"), al_sym("ev"))
                ),
                sexp(al_sym("set!"), al_sym("cur"), al_sym("nx"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(al_sym("ret"), al_sym("clo"))
        )
      )
    )
  );
}

/// Part 12 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_run_entry .. rt_w2p_exec_future_inline_try (3 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_12() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_fut_run_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("self"), al_sym("val"), sexp(al_sym("clo-self"))),
          sexp(
            al_sym("blk"),
            al_sym("i64"),
            sexp(
              al_sym("val->i64"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("self")), int64_t{4})
                ),
                int64_t{40}
              )
            )
          ),
          sexp(
            al_sym("clo"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_fut_build_clo", al_sym("blk"), int64_t{0})
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call-rt"), "rt_call_clo", al_sym("clo"), int64_t{0}, int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pool_exec_future",
      sexp(sexp(al_sym("blk"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("wclo"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_alloc_clo",
              sexp(al_sym("sym-addr"), "rt_w2p_fut_run_entry"),
              int64_t{0},
              int64_t{1},
              sexp(nullptr)
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4})
          ),
          int64_t{40},
          sexp(al_sym("i64->val"), al_sym("blk"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("res"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2p_try_fresh_arena", al_sym("wclo"))
            ),
            sexp(
              al_sym("left"),
              al_sym("i64"),
              sexp(
                al_sym("xchg"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{32},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("left"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("left"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("rp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5})
                )
              ),
              sexp(
                al_sym("tag"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{16})
              ),
              sexp(
                al_sym("payload"),
                al_sym("val"),
                sexp(al_sym("load"), al_sym("val"), al_sym("rp"), int64_t{24})
              ),
              sexp(
                al_sym("is_err"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_is_ok_sym", al_sym("tag")), int64_t{0}),
                  int64_t{0},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("enc"), al_sym("i64")), sexp(al_sym("eok"), al_sym("i64"))),
              sexp(al_sym("call"), "rt_w2p_pool_try_enc", al_sym("payload"), al_sym("is_err")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("eok"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("blk")),
                    int64_t{40},
                    al_sym("enc")
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("blk")),
                    int64_t{0},
                    int64_t{2}
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("futex"),
                    al_sym("blk"),
                    int64_t{129},
                    int64_t{2147483647},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("blk")),
                  sexp(al_sym("ret"), al_sym("payload"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("blk")),
                    int64_t{40},
                    al_sym("enc")
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("blk")),
                    int64_t{0},
                    int64_t{3}
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("futex"),
                    al_sym("blk"),
                    int64_t{129},
                    int64_t{2147483647},
                    int64_t{0},
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("blk")),
                  sexp(al_sym("ret"), al_sym("payload"))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_exec_future_inline_try",
      sexp(sexp(al_sym("blk"), al_sym("i64")), sexp(al_sym("prev_blk"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("clo"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_fut_build_clo", al_sym("blk"), int64_t{0})
          ),
          sexp(
            al_sym("payload"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_call_clo_task", al_sym("clo"), int64_t{0}, int64_t{0})
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("enc"), al_sym("i64")), sexp(al_sym("eok"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2p_pool_try_enc", al_sym("payload"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69696})
            ),
            int64_t{0},
            al_sym("prev_blk")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("blk")),
            int64_t{72},
            int64_t{0}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("eok"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{40},
                al_sym("enc")
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{0},
                int64_t{2}
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                al_sym("blk"),
                int64_t{129},
                int64_t{2147483647},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("blk")),
              sexp(al_sym("ret"), al_sym("payload"))
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{40},
                al_sym("enc")
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("blk")),
                int64_t{0},
                int64_t{3}
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                al_sym("blk"),
                int64_t{129},
                int64_t{2147483647},
                int64_t{0},
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("blk")),
              sexp(al_sym("ret"), al_sym("payload"))
            )
          )
        )
      )
    )
  );
}

/// Part 13 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_pool_worker_entry (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_13() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pool_worker_entry",
      sexp(sexp(al_sym("arg"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("l0_gen_seen"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("trim_gen"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("old-start")), int64_t{0}),
              int64_t{0},
              int64_t{-1}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("impl"),
            sexp(al_sym("static"), sexp(al_sym("progn"))),
            sexp(
              al_sym("linux"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("android"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("break"))
              )
            ),
            sexp(
              al_sym("apple"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("break"))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("l0_gen"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_gen")),
                  int64_t{0}
                )
              ),
              sexp(al_sym("did_work"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("l0_gen"), al_sym("l0_gen_seen")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("j0"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_job")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("l0_gen_seen"), al_sym("l0_gen")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("j0"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("jn"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("j0")), int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("idx"),
                            al_sym("i64"),
                            sexp(
                              al_sym("xadd"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("j0")),
                              int64_t{16},
                              int64_t{1}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u>="), al_sym("idx"), al_sym("jn")),
                          sexp(al_sym("break"))
                        ),
                        sexp(al_sym("call-void"), "rt_pool_exec_task", al_sym("j0"), al_sym("idx")),
                        sexp(al_sym("set!"), al_sym("did_work"), int64_t{1})
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("done_p"),
                          al_sym("ptr"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_done"))
                        ),
                        sexp(
                          al_sym("prev"),
                          al_sym("i64"),
                          sexp(al_sym("xadd"), al_sym("i64"), al_sym("done_p"), int64_t{0}, int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("u>="),
                          sexp(al_sym("+"), al_sym("prev"), int64_t{1}),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                            int64_t{0}
                          )
                        ),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("futex"),
                          sexp(al_sym("sym-addr"), "rt_pool_l0_done"),
                          int64_t{129},
                          int64_t{2147483647},
                          int64_t{0},
                          int64_t{0},
                          int64_t{0}
                        )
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
                  al_sym("j1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_job")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("j1"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("xadd"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_helpers")),
                    int64_t{0},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("j1b"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_job")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("j1b"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("jn1"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("j1b")), int64_t{8})
                          )
                        ),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("idx"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("xadd"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("j1b")),
                                  int64_t{16},
                                  int64_t{1}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("u>="), al_sym("idx"), al_sym("jn1")),
                              sexp(al_sym("break"))
                            ),
                            sexp(al_sym("call-void"), "rt_pool_exec_task", al_sym("j1b"), al_sym("idx")),
                            sexp(al_sym("set!"), al_sym("did_work"), int64_t{1}),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("p1"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("xadd"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_done")),
                                    int64_t{0},
                                    int64_t{1}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>="), sexp(al_sym("+"), al_sym("p1"), int64_t{1}), al_sym("jn1")),
                                sexp(
                                  al_sym("sys-void"),
                                  al_sym("futex"),
                                  sexp(al_sym("sym-addr"), "rt_pool_l1_done"),
                                  int64_t{129},
                                  int64_t{2147483647},
                                  int64_t{0},
                                  int64_t{0},
                                  int64_t{0}
                                )
                              )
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
                        al_sym("hp"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_helpers")),
                          int64_t{0},
                          int64_t{-1}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("hp"), int64_t{1}),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("futex"),
                        sexp(al_sym("sym-addr"), "rt_pool_l1_helpers"),
                        int64_t{129},
                        int64_t{2147483647},
                        int64_t{0},
                        int64_t{0},
                        int64_t{0}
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
                  al_sym("ring"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_ring")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("hd"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_head")),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("tl"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_tail")),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("hd"), al_sym("tl")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("flk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_fut_lock")),
                        sexp(al_sym("blk"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("flk")),
                      sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{32}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("hd2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_head")),
                              int64_t{0}
                            )
                          ),
                          sexp(
                            al_sym("tl2"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_tail")),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("hd2"), al_sym("tl2")),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("set!"),
                              al_sym("blk"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("ring")),
                                sexp(al_sym("and"), al_sym("hd2"), int64_t{255}),
                                int64_t{8},
                                int64_t{0}
                              )
                            ),
                            sexp(
                              al_sym("store-rel"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_head")),
                              int64_t{0},
                              sexp(al_sym("+"), al_sym("hd2"), int64_t{1})
                            )
                          )
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{32}),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("flk")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("blk"), int64_t{0}),
                        sexp(
                          al_sym("let-mv"),
                          sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                          sexp(
                            al_sym("cas"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("blk")),
                            int64_t{0},
                            int64_t{0},
                            int64_t{1}
                          ),
                          sexp(
                            al_sym("if"),
                            al_sym("ok"),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("call"), "rt_pool_exec_future", al_sym("blk")),
                              sexp(al_sym("call-void"), "rt_w2p_pool_reset_scratch"),
                              sexp(al_sym("set!"), al_sym("did_work"), int64_t{1})
                            ),
                            sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("blk"))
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
              sexp(al_sym("=="), al_sym("did_work"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("sp"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("got_w"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("sp"), int64_t{256}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_gen")),
                        int64_t{0}
                      ),
                      al_sym("l0_gen_seen")
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("got_w"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_job")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("got_w"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("r2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_ring")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("r2"), int64_t{0}),
                        sexp(
                          al_sym("!="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_head")),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_tail")),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("got_w"), int64_t{1}),
                        sexp(al_sym("break"))
                      )
                    )
                  ),
                  sexp(al_sym("spin-hint")),
                  sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("sp"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("got_w"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ws2"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_wake_seq")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_gen")),
                            int64_t{0}
                          ),
                          al_sym("l0_gen_seen")
                        ),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_job")),
                            int64_t{0}
                          ),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("r3"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_ring")),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("=="), al_sym("r3"), int64_t{0}),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("load-acq"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_head")),
                                int64_t{0}
                              ),
                              sexp(
                                al_sym("load-acq"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_tail")),
                                int64_t{0}
                              )
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("trim_gen"),
                            sexp(
                              al_sym("call"),
                              "rt_w2p_pool_park",
                              al_sym("ws2"),
                              al_sym("trim_gen"),
                              al_sym("l0_gen_seen")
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
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_poa_drop",
          sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69952})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_park",
      sexp(
        sexp(al_sym("ws2"), al_sym("i64")),
        sexp(al_sym("trim_gen"), al_sym("i64")),
        sexp(al_sym("gen"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("trim_gen"), int64_t{0}),
          sexp(al_sym("!="), al_sym("trim_gen"), al_sym("gen"))
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_w2p_pool_park_grace", al_sym("ws2")),
              int64_t{0}
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("call"), "rt_w2p_pool_park_trim", al_sym("trim_gen"), al_sym("gen"))
            )
          ),
          sexp(al_sym("ret"), al_sym("trim_gen"))
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("sys-void"),
            al_sym("futex"),
            sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
            int64_t{128},
            al_sym("ws2"),
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("linux"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("futex"),
              sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
              int64_t{128},
              al_sym("ws2"),
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("futex"),
              sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
              int64_t{128},
              al_sym("ws2"),
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_stop")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("sys-void"),
              al_sym("futex"),
              sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
              int64_t{128},
              al_sym("ws2"),
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("sys-void"),
            al_sym("futex"),
            sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
            int64_t{128},
            al_sym("ws2"),
            int64_t{0},
            int64_t{0},
            int64_t{0}
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("trim_gen"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_park_grace",
      sexp(sexp(al_sym("ws"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("static"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{50000000}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("select"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("sys"),
                    al_sym("futex"),
                    sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
                    int64_t{128},
                    al_sym("ws"),
                    sexp(al_sym("ptr->i64"), al_sym("ts")),
                    int64_t{0},
                    int64_t{0}
                  ),
                  int64_t{-110}
                ),
                int64_t{1},
                int64_t{0}
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{1}))
      )
    )
  );
}

/// Part 14 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_init_abort (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_14() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_init_abort",
      sexp(sexp(al_sym("spawned"), al_sym("i64")), sexp(al_sym("plk"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(
        al_sym("store-rel"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
        int64_t{0},
        al_sym("spawned")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("spawned"), int64_t{0}),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
          int64_t{0},
          sexp(al_sym("or"), int64_t{1}, sexp(al_sym("shl"), al_sym("spawned"), int64_t{8}))
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("plk")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_clone_err"))
    )
  );
}

/// Piece 1 of rt_pool_ensure_init: worker slot allocation and TC setup loop.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_init_piece_1() {
  return sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("cap"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_pool_worker_count")),
      sexp(
        al_sym("nw"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cap"), int64_t{7}),
          int64_t{7},
          al_sym("cap")
        )
      ),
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
        al_sym("descs"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{280}))
      ),
      sexp(al_sym("i"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("cap"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("plk")),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
      int64_t{0},
      al_sym("nw")
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("blk"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              int64_t{2228224},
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
            sexp(al_sym("<="), al_sym("blk"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("blk"), int64_t{-4096})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("i")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("k"), int64_t{40}))
                    )
                  ),
                  sexp(
                    al_sym("kb"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("kn"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{8})
                  ),
                  sexp(
                    al_sym("kw"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{16})
                  ),
                  sexp(
                    al_sym("ko"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{24})
                  ),
                  sexp(
                    al_sym("ke"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{32})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ko"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("ke"), al_sym("ko"))
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("ko"),
                    sexp(al_sym("-"), al_sym("ke"), al_sym("ko"))
                  )
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kn"), al_sym("kw")),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kb"), int64_t{2228224})
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("call-void"), "rt_w2p_pool_init_abort", int64_t{0}, al_sym("plk"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("<"),
            sexp(al_sym("sys"), al_sym("mprotect"), al_sym("blk"), int64_t{4096}, int64_t{0}),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("blk"), int64_t{2228224}),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("i")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("dp"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("k"), int64_t{40}))
                    )
                  ),
                  sexp(
                    al_sym("kb"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("kn"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{8})
                  ),
                  sexp(
                    al_sym("kw"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{16})
                  ),
                  sexp(
                    al_sym("ko"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{24})
                  ),
                  sexp(
                    al_sym("ke"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{32})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), al_sym("ko"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("ke"), al_sym("ko"))
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("munmap"),
                    al_sym("ko"),
                    sexp(al_sym("-"), al_sym("ke"), al_sym("ko"))
                  )
                ),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kn"), al_sym("kw")),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kb"), int64_t{2228224})
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("call-void"), "rt_w2p_pool_init_abort", int64_t{0}, al_sym("plk"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("wsz"), al_sym("i64"), al_sym("wsz0")),
            sexp(al_sym("mfl"), al_sym("i64"), al_sym("mfl0")),
            sexp(
              al_sym("ns"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                al_sym("wsz"),
                int64_t{3},
                al_sym("mfl"),
                int64_t{-1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("ns"), int64_t{-4096})
              ),
              sexp(al_sym("!="), al_sym("mfl"), int64_t{34})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("wsz"), int64_t{16777216}),
              sexp(al_sym("set!"), al_sym("mfl"), int64_t{34}),
              sexp(
                al_sym("set!"),
                al_sym("ns"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("wsz"),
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
              sexp(al_sym("<="), al_sym("ns"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("ns"), int64_t{-4096})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("blk"), int64_t{2228224}),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("k"), al_sym("i")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("dp"),
                      al_sym("ptr"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("k"), int64_t{40}))
                      )
                    ),
                    sexp(
                      al_sym("kb"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0})
                    ),
                    sexp(
                      al_sym("kn"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{8})
                    ),
                    sexp(
                      al_sym("kw"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{16})
                    ),
                    sexp(
                      al_sym("ko"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{24})
                    ),
                    sexp(
                      al_sym("ke"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ko"), int64_t{0}),
                      sexp(al_sym("u>"), al_sym("ke"), al_sym("ko"))
                    ),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("munmap"),
                      al_sym("ko"),
                      sexp(al_sym("-"), al_sym("ke"), al_sym("ko"))
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kn"), al_sym("kw")),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kb"), int64_t{2228224})
                ),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
              ),
              sexp(al_sym("call-void"), "rt_w2p_pool_init_abort", int64_t{0}, al_sym("plk"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("mfl"), int64_t{16418}),
            sexp(al_sym("call-void"), "rt_w1s_thp_hint", al_sym("ns"), al_sym("wsz"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("os"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("oe"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mfl"), int64_t{16418}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("osz"), al_sym("i64"), sexp(al_sym("shl"), al_sym("wsz"), int64_t{1})),
                  sexp(
                    al_sym("om"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("mmap"),
                      int64_t{0},
                      al_sym("osz"),
                      int64_t{3},
                      int64_t{16418},
                      int64_t{-1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("om"), int64_t{0}),
                    sexp(al_sym("u<="), al_sym("om"), int64_t{-4096})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("os"), al_sym("om")),
                    sexp(al_sym("set!"), al_sym("oe"), sexp(al_sym("+"), al_sym("om"), al_sym("osz")))
                  )
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("lid"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_alloc_local_id")),
                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), int64_t{2097152})),
                sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc"))),
                sexp(
                  al_sym("dp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("i"), int64_t{40}))
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{0}, al_sym("tc")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("tp"),
                int64_t{8},
                sexp(
                  al_sym("or"),
                  sexp(al_sym("shl"), al_sym("nid"), int64_t{32}),
                  sexp(al_sym("and"), al_sym("lid"), int64_t{4294967295LL})
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{16}, al_sym("ns")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("tp"),
                int64_t{24},
                sexp(al_sym("+"), al_sym("ns"), al_sym("wsz"))
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{32}, al_sym("wsz")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{40}, al_sym("os")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{48}, al_sym("oe")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{56}, al_sym("os")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{64}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{72}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{80}, al_sym("wsz")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{120}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{136}, int64_t{0}),
              sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{232}, sexp(nullptr)),
              sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{240}, sexp(nullptr)),
              sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{248}, sexp(nullptr)),
              sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{256}, sexp(nullptr)),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{272}, int64_t{2}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("tp"),
                int64_t{504},
                sexp(al_sym("+"), al_sym("blk"), int64_t{131072})
              ),
              sexp(al_sym("store"), al_sym("val"), al_sym("tp"), int64_t{65480}, sexp(nullptr)),
              sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{69648}, int64_t{0}),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("blk")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("ns")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("wsz")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("os")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{32}, al_sym("oe"))
            )
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
    )
  );
}

/// Piece 2 of rt_pool_ensure_init: thread spawn loop and pool publication.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_init_piece_2() {
  return sexp(
    sexp(al_sym("set!"), al_sym("i"), int64_t{0}),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("i"), al_sym("nw")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("i"), int64_t{40}))
                )
              ),
              sexp(
                al_sym("blk"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0})
              ),
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), int64_t{2097152})),
              sexp(
                al_sym("hout"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("tid"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_thread_spawn_tc_lib",
                  sexp(al_sym("sym-addr"), "rt_pool_worker_entry"),
                  int64_t{0},
                  al_sym("tc"),
                  al_sym("hout"),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("tid"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_init_state")),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ep"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("sym-addr"), "rt_lib_pool_thr"),
                        sexp(al_sym("shl"), al_sym("i"), int64_t{4})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ep"),
                  int64_t{0},
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("hout")),
                      int64_t{0}
                    ),
                    sexp(al_sym("shl"), int64_t{1}, int64_t{63})
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{8}, al_sym("tc"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("k"), al_sym("i64"), al_sym("i"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("nw")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("dp2"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("k"), int64_t{40}))
                        )
                      ),
                      sexp(
                        al_sym("kb"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{0})
                      ),
                      sexp(
                        al_sym("kn"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{8})
                      ),
                      sexp(
                        al_sym("kw"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{16})
                      ),
                      sexp(
                        al_sym("ko"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{24})
                      ),
                      sexp(
                        al_sym("ke"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{32})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("ko"), int64_t{0}),
                        sexp(al_sym("u>"), al_sym("ke"), al_sym("ko"))
                      ),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("munmap"),
                        al_sym("ko"),
                        sexp(al_sym("-"), al_sym("ke"), al_sym("ko"))
                      )
                    ),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kn"), al_sym("kw")),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kb"), int64_t{2228224})
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(al_sym("call-void"), "rt_w2p_pool_init_abort", al_sym("i"), al_sym("plk"))
              )
            )
          )
        ),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("i"), int64_t{40}))
                )
              ),
              sexp(
                al_sym("blk"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0})
              ),
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), int64_t{2097152})),
              sexp(
                al_sym("hout"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
              ),
              sexp(
                al_sym("tid"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_thread_spawn_tc",
                  sexp(al_sym("sym-addr"), "rt_pool_worker_entry"),
                  int64_t{0},
                  al_sym("tc"),
                  al_sym("hout")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("tid"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ep"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("sym-addr"), "rt_lib_pool_thr"),
                        sexp(al_sym("shl"), al_sym("i"), int64_t{4})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ep"),
                  int64_t{0},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("hout")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{8}, al_sym("tc"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("tid"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("k"), al_sym("i64"), al_sym("i"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("nw")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("dp2"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("k"), int64_t{40}))
                        )
                      ),
                      sexp(
                        al_sym("kb"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{0})
                      ),
                      sexp(
                        al_sym("kn"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{8})
                      ),
                      sexp(
                        al_sym("kw"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{16})
                      ),
                      sexp(
                        al_sym("ko"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{24})
                      ),
                      sexp(
                        al_sym("ke"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{32})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("ko"), int64_t{0}),
                        sexp(al_sym("u>"), al_sym("ke"), al_sym("ko"))
                      ),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("munmap"),
                        al_sym("ko"),
                        sexp(al_sym("-"), al_sym("ke"), al_sym("ko"))
                      )
                    ),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kn"), al_sym("kw")),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kb"), int64_t{2228224})
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                  int64_t{0},
                  al_sym("i")
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
                  int64_t{0},
                  sexp(al_sym("or"), int64_t{1}, sexp(al_sym("shl"), al_sym("i"), int64_t{8}))
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("plk")),
                sexp(al_sym("ret"))
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("dp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("i"), int64_t{40}))
                )
              ),
              sexp(
                al_sym("blk"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("dp"), int64_t{0})
              ),
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("+"), al_sym("blk"), int64_t{2097152})),
              sexp(
                al_sym("tid"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_spawn_thread",
                  sexp(al_sym("sym-addr"), "rt_pool_worker_entry"),
                  int64_t{0},
                  al_sym("blk"),
                  int64_t{2097152},
                  al_sym("tc"),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(al_sym("static"), sexp(al_sym("progn"))),
              sexp(
                al_sym("linux"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<="), al_sym("tid"), int64_t{-4096}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("ep"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("sym-addr"), "rt_lib_pool_thr"),
                            sexp(al_sym("shl"), al_sym("i"), int64_t{4})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{0}, al_sym("tid")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ep"), int64_t{8}, al_sym("tc"))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("tid"), int64_t{-4096}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("k"), al_sym("i64"), al_sym("i"))),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("nw")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("dp2"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("descs"), sexp(al_sym("*"), al_sym("k"), int64_t{40}))
                        )
                      ),
                      sexp(
                        al_sym("kb"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{0})
                      ),
                      sexp(
                        al_sym("kn"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{8})
                      ),
                      sexp(
                        al_sym("kw"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{16})
                      ),
                      sexp(
                        al_sym("ko"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{24})
                      ),
                      sexp(
                        al_sym("ke"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("dp2"), int64_t{32})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("ko"), int64_t{0}),
                        sexp(al_sym("u>"), al_sym("ke"), al_sym("ko"))
                      ),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("munmap"),
                        al_sym("ko"),
                        sexp(al_sym("-"), al_sym("ke"), al_sym("ko"))
                      )
                    ),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kn"), al_sym("kw")),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("kb"), int64_t{2228224})
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(al_sym("call-void"), "rt_w2p_pool_init_abort", al_sym("i"), al_sym("plk"))
              )
            )
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
      int64_t{0},
      sexp(
        al_sym("or"),
        int64_t{1},
        sexp(
          al_sym("shl"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("mfl0"), int64_t{16418}),
            al_sym("cap"),
            al_sym("nw")
          ),
          int64_t{8}
        )
      )
    ),
    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("plk"))
  );
}

/// Rebuilds rt_pool_ensure_init from quoted pieces so every helper stays under the size cap.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_ensure_init_form() {
  return xa_air_rt_w2p_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_pool_ensure_init",
        nullptr,
        al_sym("->"),
        nullptr,
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        )
      ),
      al_list(
        xa_air_rt_w2p_concat(
          al_list(
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("plk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_lock"))),
              sexp(al_sym("call-void"), "rt_spin_lock", al_sym("plk")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_inited")),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("plk")),
                  sexp(al_sym("ret"))
                )
              )
            ),
            al_list(
              xa_air_rt_w2p_concat(
                al_list(
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("wsz0"), al_sym("i64")), sexp(al_sym("mfl0"), al_sym("i64"))),
                    sexp(al_sym("call"), "rt_w2p_pool_nursery_sz")
                  ),
                  al_list(xa_air_rt_w2p_concat(al_list(xa_air_rt_w2p_pool_init_piece_1(), xa_air_rt_w2p_pool_init_piece_2())))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 15 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_run_l0 .. rt_b_pmap (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_15() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_run_l0",
      sexp(sexp(al_sym("job"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("save_buf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{3088}))
          ),
          sexp(
            al_sym("jn"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("job")), int64_t{8})
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_pool_enter_steal", al_sym("save_buf"), int64_t{0}),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_done")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_job")),
          int64_t{0},
          al_sym("job")
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_gen")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("xadd"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_wake_seq")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("futex"),
          sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
          int64_t{129},
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
            int64_t{0}
          ),
          int64_t{0},
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("call-void"),
          "rt_w2p_pool_grow",
          sexp(al_sym("-"), al_sym("jn"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("idx"),
                al_sym("i64"),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{16},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("idx"), al_sym("jn")),
              sexp(al_sym("break"))
            ),
            sexp(al_sym("call-void"), "rt_pool_exec_task", al_sym("job"), al_sym("idx"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nw"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("done_p"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_done"))
            ),
            sexp(al_sym("sp"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("sp"), int64_t{1024}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("u>="),
                sexp(al_sym("load-acq"), al_sym("i64"), al_sym("done_p"), int64_t{0}),
                al_sym("nw")
              ),
              sexp(al_sym("break"))
            ),
            sexp(al_sym("spin-hint")),
            sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("sp"), int64_t{1}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("d"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i64"), al_sym("done_p"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("d"), al_sym("nw")),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("futex"),
                sexp(al_sym("sym-addr"), "rt_pool_l0_done"),
                int64_t{128},
                al_sym("d"),
                int64_t{0},
                int64_t{0},
                int64_t{0}
              )
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l0_job")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_w2p_pool_exit_steal", al_sym("save_buf"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_pmap",
      sexp(sexp(al_sym("fn"), al_sym("val")), sexp(al_sym("xs"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_sb_cap_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn")), int64_t{7}),
          int64_t{4}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_notfn"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("call-void"),
            "rt_ext_bytes_prescan_no_host",
            sexp(al_sym("val->i64"), al_sym("fn"))
          ),
          sexp(
            al_sym("call-void"),
            "rt_ext_bytes_prescan_no_host",
            sexp(al_sym("val->i64"), al_sym("xs"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{7}),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("cur"), al_sym("val"), al_sym("xs")),
          sexp(al_sym("cnt"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
              int64_t{1}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_err_pair"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("set!"), al_sym("cnt"), sexp(al_sym("+"), al_sym("cnt"), int64_t{1})),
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
          al_sym("impl"),
          sexp(
            al_sym("wasm32"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("racc"), al_sym("val"), sexp(nullptr)),
                sexp(al_sym("c3"), al_sym("val"), al_sym("xs"))
              ),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("c3")), int64_t{7}),
                  int64_t{1}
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
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c3")), int64_t{1})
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
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c3")), int64_t{1})
                        ),
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("c3"), al_sym("tl")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rv"),
                        al_sym("val"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                          sexp(al_sym("call-clo"), al_sym("fn"), al_sym("hd")),
                          sexp(al_sym("call"), "rt_w2p_wasm_call1", al_sym("fn"), al_sym("hd"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("racc"),
                      sexp(al_sym("call"), "rt_b_cons", al_sym("rv"), al_sym("racc"))
                    )
                  )
                )
              ),
              sexp(al_sym("ret"), sexp(al_sym("call"), "rt_b_reverse", al_sym("racc")))
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("cnt"), int64_t{1}),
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
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{1})
                      ),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("av"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{1})
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("val->i64"), al_sym("el"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("r"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("fn"), al_sym("av"))
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("call"), "rt_b_cons", al_sym("r"), sexp(nullptr)))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("use_pool"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("l0lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_l0_lock"))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2}),
                  sexp(al_sym("=="), sexp(al_sym("call"), "rt_w2p_in_jit_call_p"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
                  sexp(al_sym("call-void"), "rt_pool_ensure_init"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym(">"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let-mv"),
                      sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                      sexp(
                        al_sym("cas"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("l0lk")),
                        int64_t{0},
                        int64_t{0},
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("if"),
                        al_sym("ok"),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{4}),
                          sexp(al_sym("set!"), al_sym("use_pool"), int64_t{1})
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("use_pool"), int64_t{0}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("job"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w2p_pool_prep_job", int64_t{0}, al_sym("cnt"), al_sym("l0lk"))
                    ),
                    sexp(
                      al_sym("in_a"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{32}
                      )
                    ),
                    sexp(al_sym("c2"), al_sym("val"), al_sym("xs")),
                    sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("job")),
                    int64_t{56},
                    al_sym("fn")
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("cnt")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("hd"),
                          al_sym("val"),
                          sexp(
                            al_sym("load"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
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
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                            ),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("in_a")),
                        al_sym("i"),
                        int64_t{8},
                        int64_t{0},
                        al_sym("hd")
                      ),
                      sexp(al_sym("set!"), al_sym("c2"), al_sym("tl")),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_pool_run_l0", al_sym("job")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("out_a"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("job")),
                          int64_t{40}
                        )
                      ),
                      sexp(
                        al_sym("mbytes"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("job")),
                          int64_t{48}
                        )
                      ),
                      sexp(
                        al_sym("local_out"),
                        al_sym("i64"),
                        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1008}))
                      ),
                      sexp(al_sym("res_arr"), al_sym("i64"), al_sym("out_a"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("mbytes"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("memcpy"),
                          sexp(al_sym("i64->ptr"), al_sym("local_out")),
                          sexp(al_sym("i64->ptr"), al_sym("out_a")),
                          sexp(al_sym("shl"), al_sym("cnt"), int64_t{3})
                        ),
                        sexp(al_sym("set!"), al_sym("res_arr"), al_sym("local_out"))
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{4}),
                    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("l0lk")),
                    sexp(
                      al_sym("call-void"),
                      "rt_w2p_pool_check_traps",
                      al_sym("res_arr"),
                      al_sym("cnt"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                        int64_t{1},
                        int64_t{0}
                      ),
                      al_sym("job"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69656})),
                        int64_t{0},
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                          al_sym("job"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69664})),
                        int64_t{0},
                        al_sym("mbytes")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69672})),
                        int64_t{0},
                        al_sym("res_arr")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69680})),
                        int64_t{0},
                        al_sym("cnt")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69688})),
                        int64_t{0},
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("acc"), al_sym("val"), sexp(nullptr)),
                        sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym(">="), al_sym("k"), int64_t{0}),
                        sexp(
                          al_sym("let*"),
                          sexp(
                            sexp(
                              al_sym("enc"),
                              al_sym("i64"),
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("res_arr")),
                                al_sym("k"),
                                int64_t{8},
                                int64_t{0}
                              )
                            ),
                            sexp(
                              al_sym("dv"),
                              al_sym("val"),
                              sexp(al_sym("call"), "rt_w2p_pool_dec_out", al_sym("enc"), int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("storex"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("res_arr")),
                            al_sym("k"),
                            int64_t{8},
                            int64_t{0},
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("acc"),
                            sexp(al_sym("call"), "rt_b_cons", al_sym("dv"), al_sym("acc"))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("job"), al_sym("mbytes"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("tc1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69656})),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69664})),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69672})),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69680})),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69688})),
                          int64_t{0},
                          int64_t{0}
                        )
                      ),
                      sexp(al_sym("ret"), al_sym("acc"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("racc"), al_sym("val"), sexp(nullptr)),
                  sexp(al_sym("c3"), al_sym("val"), al_sym("xs")),
                  sexp(
                    al_sym("av"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{1})
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("c3")), int64_t{7}),
                    int64_t{1}
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_sb_tick"),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("hd"),
                        al_sym("val"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c3")), int64_t{1})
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
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c3")), int64_t{1})
                          ),
                          int64_t{16}
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("c3"), al_sym("tl")),
                    sexp(
                      al_sym("call-void"),
                      "rt_rem_slot",
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av")), int64_t{5}),
                        int64_t{16}
                      ),
                      sexp(al_sym("val->i64"), al_sym("hd"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("rv"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("fn"), al_sym("av"))
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("racc"),
                        sexp(al_sym("call"), "rt_b_cons", al_sym("rv"), al_sym("racc"))
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), sexp(al_sym("call"), "rt_b_reverse", al_sym("racc")))
              )
            )
          )
        )
      )
    )
  );
}

/// Part 16 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_pmap_vec (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_16() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_pmap_vec",
      sexp(sexp(al_sym("fn"), al_sym("val")), sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fn")), int64_t{7}),
          int64_t{4}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_notfn"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wv"), int64_t{7}), int64_t{5}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                  int64_t{0}
                ),
                int64_t{248}
              ),
              int64_t{104}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_type"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("call-void"),
              "rt_ext_bytes_prescan_no_host",
              sexp(al_sym("val->i64"), al_sym("fn"))
            ),
            sexp(al_sym("call-void"), "rt_ext_bytes_prescan_no_host", al_sym("wv"))
          )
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
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wv"), int64_t{5})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{0}))
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("wasm32"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                  ),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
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
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                          ),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("rv"),
                        al_sym("val"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                          sexp(al_sym("call-clo"), al_sym("fn"), al_sym("el")),
                          sexp(al_sym("call"), "rt_w2p_wasm_call1", al_sym("fn"), al_sym("el"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_rem_slot",
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                      ),
                      sexp(al_sym("val->i64"), al_sym("rv"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("use_pool"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("l0lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_l0_lock"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2}),
                    sexp(al_sym(">="), al_sym("n"), int64_t{4}),
                    sexp(al_sym("=="), sexp(al_sym("call"), "rt_w2p_in_jit_call_p"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
                    sexp(al_sym("call-void"), "rt_pool_ensure_init"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym(">"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                          int64_t{0}
                        ),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let-mv"),
                        sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                        sexp(
                          al_sym("cas"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("l0lk")),
                          int64_t{0},
                          int64_t{0},
                          int64_t{1}
                        ),
                        sexp(
                          al_sym("if"),
                          al_sym("ok"),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{4}),
                            sexp(al_sym("set!"), al_sym("use_pool"), int64_t{1})
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("use_pool"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("n"), int64_t{126}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("job"),
                          al_sym("i64"),
                          sexp(al_sym("call"), "rt_w2p_pool_prep_job", int64_t{0}, al_sym("n"), al_sym("l0lk"))
                        ),
                        sexp(
                          al_sym("in_a"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("job")),
                            int64_t{32}
                          )
                        ),
                        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{56},
                        al_sym("fn")
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                        sexp(
                          al_sym("storex"),
                          al_sym("val"),
                          sexp(al_sym("i64->ptr"), al_sym("in_a")),
                          al_sym("i"),
                          int64_t{8},
                          int64_t{0},
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                            ),
                            al_sym("i"),
                            int64_t{8},
                            int64_t{16}
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                      ),
                      sexp(al_sym("call-void"), "rt_w2p_pool_run_l0", al_sym("job")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("out_a"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("job")),
                              int64_t{40}
                            )
                          ),
                          sexp(
                            al_sym("local_out"),
                            al_sym("i64"),
                            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1008}))
                          )
                        ),
                        sexp(
                          al_sym("memcpy"),
                          sexp(al_sym("i64->ptr"), al_sym("local_out")),
                          sexp(al_sym("i64->ptr"), al_sym("out_a")),
                          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                        ),
                        sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{4}),
                        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("l0lk")),
                        sexp(
                          al_sym("call-void"),
                          "rt_w2p_pool_check_traps",
                          al_sym("local_out"),
                          al_sym("n"),
                          int64_t{0},
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("call"), "rt_w2p_pmap_vec_dec_direct", al_sym("local_out"), al_sym("n"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("nw"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_pool_chunk_workers")),
                        sexp(
                          al_sym("nchunks"),
                          al_sym("i64"),
                          sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("nw"), int64_t{1}), int64_t{1})
                        ),
                        sexp(
                          al_sym("job"),
                          al_sym("i64"),
                          sexp(
                            al_sym("call"),
                            "rt_w2p_pool_prep_job",
                            int64_t{3},
                            al_sym("nchunks"),
                            al_sym("l0lk")
                          )
                        ),
                        sexp(
                          al_sym("in_a"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("job")),
                            int64_t{32}
                          )
                        ),
                        sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{56},
                        al_sym("fn")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{24},
                        al_sym("v")
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("c"), al_sym("nchunks")),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("hi"),
                              al_sym("i64"),
                              sexp(
                                al_sym("udiv"),
                                sexp(al_sym("*"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                                al_sym("nchunks")
                              )
                            )
                          ),
                          sexp(
                            al_sym("storex"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("in_a")),
                            al_sym("c"),
                            int64_t{8},
                            int64_t{0},
                            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("prev"), int64_t{32}), al_sym("hi"))
                          ),
                          sexp(al_sym("set!"), al_sym("prev"), al_sym("hi"))
                        ),
                        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
                      ),
                      sexp(al_sym("call-void"), "rt_w2p_pool_run_l0", al_sym("job")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("out_a"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("job")),
                              int64_t{40}
                            )
                          ),
                          sexp(
                            al_sym("local_out"),
                            al_sym("i64"),
                            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{256}))
                          )
                        ),
                        sexp(
                          al_sym("memcpy"),
                          sexp(al_sym("i64->ptr"), al_sym("local_out")),
                          sexp(al_sym("i64->ptr"), al_sym("out_a")),
                          sexp(al_sym("shl"), al_sym("nchunks"), int64_t{3})
                        ),
                        sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{4}),
                        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("l0lk")),
                        sexp(
                          al_sym("call-void"),
                          "rt_w2p_pool_check_traps",
                          al_sym("local_out"),
                          al_sym("nchunks"),
                          int64_t{0},
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("call"),
                            "rt_w2p_pmap_vec_dec_chunks",
                            al_sym("local_out"),
                            al_sym("nchunks"),
                            al_sym("n")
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
                      al_sym("out"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                    ),
                    sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
                    sexp(
                      al_sym("av"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                    sexp(al_sym("call-void"), "rt_w1s_sb_tick"),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("el"),
                          al_sym("val"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                            ),
                            al_sym("i"),
                            int64_t{8},
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_rem_slot",
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av")), int64_t{5}),
                          int64_t{16}
                        ),
                        sexp(al_sym("val->i64"), al_sym("el"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("rv"),
                            al_sym("val"),
                            sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("fn"), al_sym("av"))
                          )
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_rem_slot",
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                          ),
                          sexp(al_sym("val->i64"), al_sym("rv"))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                  ),
                  sexp(al_sym("ret"), al_sym("out"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Part 16b of the work-steal pool routine bundle: parallel decode of pmap-vec task images into the caller's heap.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_16b() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_rec_set",
      sexp(sexp(al_sym("arr"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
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
          al_sym("arr")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69680})),
          int64_t{0},
          al_sym("m")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69688})),
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_dec_par_p",
      sexp(sexp(al_sym("e"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("e"), int64_t{7}), int64_t{1}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("msg"), al_sym("i64"), sexp(al_sym("and"), al_sym("e"), int64_t{-8}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("msg")),
              int64_t{40}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("select"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("msg")),
                int64_t{32}
              ),
              int64_t{0}
            ),
            int64_t{1},
            int64_t{0}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_decode_par",
      sexp(sexp(al_sym("arr"), al_sym("i64")), sexp(al_sym("m"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("<"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
            int64_t{0}
          ),
          int64_t{2}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("total"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("l0lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_l0_lock"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("m")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("arr")),
                  al_sym("k"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_w2p_pool_dec_par_p", al_sym("e")),
                int64_t{0}
              ),
              sexp(
                al_sym("set!"),
                al_sym("total"),
                sexp(
                  al_sym("+"),
                  al_sym("total"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("e"), int64_t{-8})),
                    int64_t{32}
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<"), al_sym("total"), int64_t{65536}),
            sexp(al_sym("u>"), al_sym("total"), int64_t{536870912})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("l0lk")),
            int64_t{0},
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("if"), sexp(al_sym("not"), al_sym("ok")), sexp(al_sym("ret"), int64_t{0}))
        ),
        sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{4}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("total"))),
            sexp(
              al_sym("job"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w2p_pool_prep_job", int64_t{5}, al_sym("m"), al_sym("l0lk"))
            ),
            sexp(
              al_sym("in_a"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{32}
              )
            ),
            sexp(
              al_sym("out_a"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{40}
              )
            ),
            sexp(al_sym("off"), al_sym("i64"), al_sym("base"))
          ),
          sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("m")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("arr")),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_w2p_pool_dec_par_p", al_sym("e")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("in_a")),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0},
                    sexp(al_sym("and"), al_sym("e"), int64_t{-8})
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("out_a")),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0},
                    al_sym("off")
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("off"),
                    sexp(
                      al_sym("+"),
                      al_sym("off"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("e"), int64_t{-8})),
                        int64_t{32}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("in_a")),
                  al_sym("k"),
                  int64_t{8},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          ),
          sexp(al_sym("call-void"), "rt_w2p_pool_run_l0", al_sym("job")),
          sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{4}),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("l0lk")),
          sexp(al_sym("ret"), al_sym("base"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pool_dec_at",
      sexp(sexp(al_sym("e"), al_sym("i64")), sexp(al_sym("dst"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("msg"), al_sym("i64"), sexp(al_sym("and"), al_sym("e"), int64_t{-8})),
          sexp(
            al_sym("root"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("msg")),
              int64_t{24}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("msg")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("root"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("root"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("i64->val"),
              sexp(
                al_sym("+"),
                al_sym("root"),
                sexp(al_sym("xor"), al_sym("dst"), int64_t{-9223372036854775807LL-1})
              )
            )
          )
        ),
        sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("root")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pmap_vec_dec_direct",
      sexp(sexp(al_sym("arr"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w2p_pool_rec_set", al_sym("arr"), al_sym("n")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2p_pool_decode_par", al_sym("arr"), al_sym("n"))
          ),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("off"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("k"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("arr")),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_w2p_pool_dec_par_p", al_sym("e")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sz"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("e"), int64_t{-8})),
                        int64_t{32}
                      )
                    )
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("arr")),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0},
                    int64_t{5}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("dv"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w2p_pool_dec_at", al_sym("e"), al_sym("off"))
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_rem_slot",
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("k"), int64_t{3}))
                      ),
                      sexp(al_sym("val->i64"), al_sym("dv"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("sz")))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("k"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("k"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("arr")),
                  al_sym("k"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("e"), int64_t{5}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dv"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2p_pool_dec_out", al_sym("e"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("arr")),
                  al_sym("k"),
                  int64_t{8},
                  int64_t{0},
                  int64_t{5}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                    sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("k"), int64_t{3}))
                  ),
                  sexp(al_sym("val->i64"), al_sym("dv"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
        ),
        sexp(al_sym("call"), "rt_w2p_pool_rec_clear"),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pmap_vec_put_chunk",
      sexp(
        sexp(al_sym("out"), al_sym("val")),
        sexp(al_sym("subv"), al_sym("val")),
        sexp(al_sym("lo"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sn"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("subv")), int64_t{5})
              ),
              int64_t{8}
            )
          ),
          sexp(al_sym("si"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("si"), al_sym("sn")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("subv")), int64_t{5})
                  ),
                  al_sym("si"),
                  int64_t{8},
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                sexp(
                  al_sym("+"),
                  int64_t{16},
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("lo"), al_sym("si")), int64_t{3})
                )
              ),
              sexp(al_sym("val->i64"), al_sym("el"))
            )
          ),
          sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_pmap_vec_dec_chunks",
      sexp(
        sexp(al_sym("arr"), al_sym("i64")),
        sexp(al_sym("nchunks"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w2p_pool_rec_set", al_sym("arr"), al_sym("nchunks")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w2p_pool_decode_par", al_sym("arr"), al_sym("nchunks"))
          ),
          sexp(al_sym("ci"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("off"), int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("ci"), al_sym("nchunks")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(
                    al_sym("loadx"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("arr")),
                    al_sym("ci"),
                    int64_t{8},
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("call"), "rt_w2p_pool_dec_par_p", al_sym("e")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sz"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("and"), al_sym("e"), int64_t{-8})),
                        int64_t{32}
                      )
                    )
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("arr")),
                    al_sym("ci"),
                    int64_t{8},
                    int64_t{0},
                    int64_t{5}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("subv"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w2p_pool_dec_at", al_sym("e"), al_sym("off"))
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_w2p_pmap_vec_put_chunk",
                      al_sym("out"),
                      al_sym("subv"),
                      sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("ci"), al_sym("n")), al_sym("nchunks"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("sz")))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
          )
        ),
        sexp(al_sym("set!"), al_sym("ci"), int64_t{0}),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("ci"), al_sym("nchunks")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(
                  al_sym("loadx"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("arr")),
                  al_sym("ci"),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("e"), int64_t{5}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("subv"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2p_pool_dec_out", al_sym("e"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("arr")),
                  al_sym("ci"),
                  int64_t{8},
                  int64_t{0},
                  int64_t{5}
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w2p_pmap_vec_put_chunk",
                  al_sym("out"),
                  al_sym("subv"),
                  sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("ci"), al_sym("n")), al_sym("nchunks"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
        ),
        sexp(al_sym("call"), "rt_w2p_pool_rec_clear"),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Piece 1 of rt_b_pfold: parallel chunk dispatch and work-steal execution.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pfold_piece_1() {
  return sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("k0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{5})),
      sexp(
        al_sym("nchunks"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("k0"), int64_t{1}),
          int64_t{1},
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("k0"), int64_t{4096}),
            int64_t{4096},
            al_sym("k0")
          )
        )
      ),
      sexp(al_sym("use_pool"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("l0lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_l0_lock"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2}),
        sexp(al_sym(">="), al_sym("nchunks"), int64_t{2}),
        sexp(al_sym("=="), sexp(al_sym("call"), "rt_w2p_in_jit_call_p"), int64_t{0})
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
        sexp(al_sym("call-void"), "rt_pool_ensure_init"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(
              al_sym("cas"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("l0lk")),
              int64_t{0},
              int64_t{0},
              int64_t{1}
            ),
            sexp(
              al_sym("if"),
              al_sym("ok"),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{4}),
                sexp(al_sym("set!"), al_sym("use_pool"), int64_t{1})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("use_pool"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("coll"), al_sym("val"), al_sym("xs"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_list"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
              ),
              sexp(al_sym("c2"), al_sym("val"), al_sym("xs")),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("n")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("hd"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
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
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                      ),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("storex"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16},
                  al_sym("hd")
                ),
                sexp(al_sym("set!"), al_sym("c2"), al_sym("tl"))
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            ),
            sexp(al_sym("set!"), al_sym("coll"), al_sym("v"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("ctx"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{24}))
            ),
            sexp(
              al_sym("job"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w2p_pool_prep_job",
                int64_t{4},
                al_sym("nchunks"),
                al_sym("l0lk")
              )
            ),
            sexp(
              al_sym("in_a"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("job")),
                int64_t{32}
              )
            ),
            sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("prev"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("ctx")),
            int64_t{0},
            al_sym("coll")
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("ctx")),
            int64_t{8},
            al_sym("combine")
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("ctx")),
            int64_t{16},
            al_sym("init")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{24},
            al_sym("ctx")
          ),
          sexp(
            al_sym("store"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("job")),
            int64_t{56},
            al_sym("map_fn")
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("c"), al_sym("nchunks")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("hi"),
                  al_sym("i64"),
                  sexp(
                    al_sym("udiv"),
                    sexp(al_sym("*"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                    al_sym("nchunks")
                  )
                )
              ),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("in_a")),
                al_sym("c"),
                int64_t{8},
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("prev"), int64_t{32}), al_sym("hi"))
              ),
              sexp(al_sym("set!"), al_sym("prev"), al_sym("hi"))
            ),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
          ),
          sexp(al_sym("call-void"), "rt_w2p_pool_run_l0", al_sym("job")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out_a"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{40}
                )
              ),
              sexp(
                al_sym("mbytes"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("job")),
                  int64_t{48}
                )
              ),
              sexp(
                al_sym("local_out"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1008}))
              ),
              sexp(al_sym("res_arr"), al_sym("i64"), al_sym("out_a"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mbytes"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("local_out")),
                  sexp(al_sym("i64->ptr"), al_sym("out_a")),
                  sexp(al_sym("shl"), al_sym("nchunks"), int64_t{3})
                ),
                sexp(al_sym("set!"), al_sym("res_arr"), al_sym("local_out"))
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{4}),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("l0lk")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69656})),
                int64_t{0},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                  al_sym("job"),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69664})),
                int64_t{0},
                al_sym("mbytes")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69672})),
                int64_t{0},
                al_sym("res_arr")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69680})),
                int64_t{0},
                al_sym("nchunks")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69688})),
                int64_t{0},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("cvec"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("nchunks"))
                ),
                sexp(al_sym("ci"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("errj"), al_sym("i64"), int64_t{-1}),
                sexp(al_sym("err_msg"), al_sym("val"), sexp(nullptr))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("ci"), al_sym("nchunks")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("res_arr"), sexp(al_sym("shl"), al_sym("ci"), int64_t{3}))
                        ),
                        int64_t{0}
                      ),
                      int64_t{7}
                    ),
                    int64_t{3}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("errj"), al_sym("ci")),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("dv"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_w2p_pool_dec_out",
                        sexp(
                          al_sym("loadx"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("res_arr")),
                          al_sym("ci"),
                          int64_t{8},
                          int64_t{0}
                        ),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("storex"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("res_arr")),
                    al_sym("ci"),
                    int64_t{8},
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69688})
                    ),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("ci"), int64_t{1})
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cvec")), int64_t{5}),
                      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("ci"), int64_t{8}))
                    ),
                    sexp(al_sym("val->i64"), al_sym("dv"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("errj"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("job"), al_sym("mbytes"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("_clr"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_pool_rec_clear"))),
                    sexp(al_sym("set!"), al_sym("_clr"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("err_msg"),
                  sexp(
                    al_sym("call"),
                    "rt_w2p_pfold_take_err",
                    al_sym("res_arr"),
                    al_sym("errj"),
                    al_sym("nchunks"),
                    al_sym("mbytes"),
                    al_sym("job")
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("acc"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cvec")), int64_t{5})
                      ),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("av2"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{2})
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{1}),
                  sexp(
                    al_sym("kend"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("errj"), int64_t{0}),
                      al_sym("nchunks"),
                      al_sym("errj")
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("kend")),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av2")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("val->i64"), al_sym("acc"))
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av2")), int64_t{5}),
                      int64_t{24}
                    ),
                    sexp(
                      al_sym("val->i64"),
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cvec")), int64_t{5})
                        ),
                        al_sym("k"),
                        int64_t{8},
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("combine"), al_sym("av2"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("errj"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("emsg"),
                        al_sym("val"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("err_msg")), int64_t{7}),
                            int64_t{2}
                          ),
                          al_sym("err_msg"),
                          sexp(al_sym("call"), "rt_b_format_sexp", al_sym("err_msg"))
                        )
                      ),
                      sexp(al_sym("av"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))
                    ),
                    sexp(al_sym("store"), al_sym("val"), al_sym("av"), int64_t{0}, al_sym("emsg")),
                    sexp(al_sym("call-void"), "rt_b_error", int64_t{1}, al_sym("av"))
                  )
                ),
                sexp(al_sym("ret"), al_sym("acc"))
              )
            )
          )
        )
      )
    )
  );
}

/// Piece 2 of rt_b_pfold: deterministic binary tree reduction of chunk results.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pfold_piece_2() {
  return sexp(
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("idx"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("cur"), al_sym("val"), al_sym("xs")),
        sexp(al_sym("total"), al_sym("val"), al_sym("init")),
        sexp(
          al_sym("av1"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{1})
        ),
        sexp(
          al_sym("av2"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{2})
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("c"), al_sym("nchunks")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hi"),
              al_sym("i64"),
              sexp(
                al_sym("udiv"),
                sexp(al_sym("*"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                al_sym("nchunks")
              )
            ),
            sexp(al_sym("cacc"), al_sym("val"), al_sym("init"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("idx"), al_sym("hi")),
            sexp(al_sym("call-void"), "rt_w1s_sb_tick"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("el"), al_sym("val"), sexp(nullptr))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("is_list"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("el"),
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
                  al_sym("set!"),
                  al_sym("el"),
                  sexp(al_sym("call"), "rt_w2p_coll_elem", al_sym("xs"), al_sym("idx"))
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av1")), int64_t{5}),
                  int64_t{16}
                ),
                sexp(al_sym("val->i64"), al_sym("el"))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mv"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("map_fn"), al_sym("av1"))
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av2")), int64_t{5}),
                    int64_t{16}
                  ),
                  sexp(al_sym("val->i64"), al_sym("cacc"))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av2")), int64_t{5}),
                    int64_t{24}
                  ),
                  sexp(al_sym("val->i64"), al_sym("mv"))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("cacc"),
                  sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("combine"), al_sym("av2"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("total"), al_sym("cacc")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av2")), int64_t{5}),
                  int64_t{16}
                ),
                sexp(al_sym("val->i64"), al_sym("total"))
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("av2")), int64_t{5}),
                  int64_t{24}
                ),
                sexp(al_sym("val->i64"), al_sym("cacc"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("total"),
                sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("combine"), al_sym("av2"))
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("total"))
    )
  );
}

/// Wasm32 single-threaded pfold body matching rt_b_pfold's exact chunk reduction tree and error precedence.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pfold_wasm_piece() {
  return sexp(
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("k0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("n"), int64_t{5})),
        sexp(
          al_sym("nchunks"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("k0"), int64_t{1}),
            int64_t{1},
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("k0"), int64_t{4096}),
              int64_t{4096},
              al_sym("k0")
            )
          )
        ),
        sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("idx"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("cur"), al_sym("val"), al_sym("xs")),
        sexp(al_sym("total"), al_sym("val"), al_sym("init"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("c"), al_sym("nchunks")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("hi"),
              al_sym("i64"),
              sexp(
                al_sym("udiv"),
                sexp(al_sym("*"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                al_sym("nchunks")
              )
            ),
            sexp(al_sym("cacc"), al_sym("val"), al_sym("init"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("idx"), al_sym("hi")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("el"), al_sym("val"), sexp(nullptr))),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("is_list"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("el"),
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
                  al_sym("set!"),
                  al_sym("el"),
                  sexp(al_sym("call"), "rt_w2p_coll_elem", al_sym("xs"), al_sym("idx"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("mv"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                      sexp(al_sym("call-clo"), al_sym("map_fn"), al_sym("el")),
                      sexp(al_sym("call"), "rt_w2p_wasm_call1", al_sym("map_fn"), al_sym("el"))
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("cacc"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                    sexp(al_sym("call-clo"), al_sym("combine"), al_sym("cacc"), al_sym("mv")),
                    sexp(
                      al_sym("call"),
                      "rt_w2p_wasm_call2",
                      al_sym("combine"),
                      al_sym("cacc"),
                      al_sym("mv")
                    )
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("idx"), sexp(al_sym("+"), al_sym("idx"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("c"), int64_t{0}),
            sexp(al_sym("set!"), al_sym("total"), al_sym("cacc")),
            sexp(
              al_sym("set!"),
              al_sym("total"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(al_sym("call-clo"), al_sym("combine"), al_sym("total"), al_sym("cacc")),
                sexp(
                  al_sym("call"),
                  "rt_w2p_wasm_call2",
                  al_sym("combine"),
                  al_sym("total"),
                  al_sym("cacc")
                )
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("total"))
    )
  );
}

/// Rebuilds rt_b_pfold from quoted pieces so every helper stays under the size cap.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pfold_form() {
  return xa_air_rt_w2p_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_b_pfold",
        sexp(
          sexp(al_sym("map_fn"), al_sym("val")),
          sexp(al_sym("combine"), al_sym("val")),
          sexp(al_sym("init"), al_sym("val")),
          sexp(al_sym("xs"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("map_fn")), int64_t{7}),
              int64_t{4}
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("combine")), int64_t{7}),
              int64_t{4}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_notfn"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("impl"),
          sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("call-void"),
              "rt_ext_bytes_prescan_no_host",
              sexp(al_sym("val->i64"), al_sym("map_fn"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_ext_bytes_prescan_no_host",
              sexp(al_sym("val->i64"), al_sym("combine"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_ext_bytes_prescan_no_host",
              sexp(al_sym("val->i64"), al_sym("init"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_ext_bytes_prescan_no_host",
              sexp(al_sym("val->i64"), al_sym("xs"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{7}),
          sexp(al_sym("ret"), al_sym("init"))
        )
      ),
      al_list(
        xa_air_rt_w2p_concat(
          al_list(
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("is_list"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("wx"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("xs")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wx"), int64_t{7}), int64_t{1}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("cur"), al_sym("val"), al_sym("xs"))),
                  sexp(al_sym("set!"), al_sym("is_list"), int64_t{1}),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_err_pair"),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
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
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("wx"), int64_t{7}), int64_t{5}),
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
                            sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wx"), int64_t{5})),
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
                        al_sym("set!"),
                        al_sym("n"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wx"), int64_t{5})),
                          int64_t{8}
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_err_type"),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_err_type"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("n"), int64_t{0}),
                sexp(al_sym("ret"), al_sym("init"))
              )
            ),
            al_list(
              al_list(
                al_sym("impl"),
                al_cons(al_sym("wasm32"), xa_air_rt_w2p_pfold_wasm_piece()),
                al_list(
                  al_sym("portable"),
                  xa_air_rt_w2p_concat(al_list(xa_air_rt_w2p_pfold_piece_1(), xa_air_rt_w2p_pfold_piece_2()))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Piece 1 of rt_b_par_run: L0 pool batch dispatch branch.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_par_run_piece_1() {
  return sexp(
    al_sym("if"),
    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{2}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("l0lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_l0_lock"))),
      sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
      sexp(al_sym("call-void"), "rt_pool_ensure_init"),
      sexp(
        al_sym("if"),
        sexp(
          al_sym(">"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("l0lk")),
            int64_t{0},
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("if"),
            al_sym("ok"),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{4}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("job"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w2p_pool_prep_job", int64_t{1}, al_sym("n"), al_sym("l0lk"))
                  ),
                  sexp(
                    al_sym("in_a"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("job")),
                      int64_t{32}
                    )
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                  sexp(
                    al_sym("storex"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("in_a")),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0},
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("thunks")), int64_t{5})
                      ),
                      al_sym("k"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(al_sym("call-void"), "rt_w2p_pool_run_l0", al_sym("job")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("out_a"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{40}
                      )
                    ),
                    sexp(
                      al_sym("mbytes"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("job")),
                        int64_t{48}
                      )
                    ),
                    sexp(
                      al_sym("local_out"),
                      al_sym("i64"),
                      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{1008}))
                    ),
                    sexp(al_sym("res_arr"), al_sym("i64"), al_sym("out_a"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("mbytes"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), al_sym("local_out")),
                        sexp(al_sym("i64->ptr"), al_sym("out_a")),
                        sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                      ),
                      sexp(al_sym("set!"), al_sym("res_arr"), al_sym("local_out"))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{4}),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("l0lk")),
                  sexp(
                    al_sym("call-void"),
                    "rt_w2p_pool_check_traps",
                    al_sym("res_arr"),
                    al_sym("n"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                      int64_t{1},
                      int64_t{0}
                    ),
                    al_sym("job"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69656})),
                      int64_t{0},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                        al_sym("job"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69664})),
                      int64_t{0},
                      al_sym("mbytes")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69672})),
                      int64_t{0},
                      al_sym("res_arr")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69680})),
                      int64_t{0},
                      al_sym("n")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69688})),
                      int64_t{0},
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("out"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                      ),
                      sexp(al_sym("m"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("m"), al_sym("n")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("dv"),
                            al_sym("val"),
                            sexp(
                              al_sym("call"),
                              "rt_w2p_pool_dec_out",
                              sexp(
                                al_sym("loadx"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("res_arr")),
                                al_sym("m"),
                                int64_t{8},
                                int64_t{0}
                              ),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("storex"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("res_arr")),
                          al_sym("m"),
                          int64_t{8},
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69688})
                          ),
                          int64_t{0},
                          sexp(al_sym("+"), al_sym("m"), int64_t{1})
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_rem_slot",
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("m"), int64_t{8}))
                          ),
                          sexp(al_sym("val->i64"), al_sym("dv"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("+"), al_sym("m"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("mbytes"), int64_t{0}),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("job"), al_sym("mbytes"))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("tc1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69656})),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69664})),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69672})),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69680})),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69688})),
                        int64_t{0},
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("ret"), al_sym("out"))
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

/// Piece 2 of rt_b_par_run: L1 nested pool dispatch branch.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_par_run_piece_2() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69632})
            ),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(al_sym("<="), al_sym("n"), int64_t{16})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("l1lk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_l1_lock"))),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
          sexp(
            al_sym("cas"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("l1lk")),
            int64_t{0},
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("if"),
            al_sym("ok"),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{8}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("j1"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_l1_inline_job")),
                  sexp(al_sym("j1p"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("j1"))),
                  sexp(al_sym("in_a"), al_sym("i64"), sexp(al_sym("+"), al_sym("j1"), int64_t{64})),
                  sexp(al_sym("out_a"), al_sym("i64"), sexp(al_sym("+"), al_sym("j1"), int64_t{192})),
                  sexp(
                    al_sym("save_buf"),
                    al_sym("i64"),
                    sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{3088}))
                  ),
                  sexp(
                    al_sym("local_out"),
                    al_sym("i64"),
                    sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{128}))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("j1p"), int64_t{0}, int64_t{1}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("j1p"), int64_t{8}, al_sym("n")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("j1p"), int64_t{16}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("j1p"), int64_t{24}, int64_t{0}),
                sexp(al_sym("store"), al_sym("i64"), al_sym("j1p"), int64_t{32}, al_sym("in_a")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("j1p"), int64_t{40}, al_sym("out_a")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("j1p"), int64_t{48}, int64_t{0}),
                sexp(al_sym("store"), al_sym("val"), al_sym("j1p"), int64_t{56}, sexp(nullptr)),
                sexp(
                  al_sym("memset"),
                  sexp(al_sym("i64->ptr"), al_sym("out_a")),
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                  sexp(
                    al_sym("storex"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), al_sym("in_a")),
                    al_sym("k"),
                    int64_t{8},
                    int64_t{0},
                    sexp(
                      al_sym("loadx"),
                      al_sym("val"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("thunks")), int64_t{5})
                      ),
                      al_sym("k"),
                      int64_t{8},
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(al_sym("call-void"), "rt_w2p_pool_enter_steal", al_sym("save_buf"), int64_t{1}),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_done")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_job")),
                  int64_t{0},
                  al_sym("j1")
                ),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_wake_seq")),
                  int64_t{0},
                  int64_t{1}
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("futex"),
                  sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
                  int64_t{129},
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                    int64_t{0}
                  ),
                  int64_t{0},
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("idx"),
                        al_sym("i64"),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("j1")),
                          int64_t{16},
                          int64_t{1}
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("idx"), al_sym("n")),
                      sexp(al_sym("break"))
                    ),
                    sexp(al_sym("call-void"), "rt_pool_exec_task", al_sym("j1"), al_sym("idx")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("p1"),
                          al_sym("i64"),
                          sexp(
                            al_sym("xadd"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_done")),
                            int64_t{0},
                            int64_t{1}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>="), sexp(al_sym("+"), al_sym("p1"), int64_t{1}), al_sym("n")),
                        sexp(
                          al_sym("sys-void"),
                          al_sym("futex"),
                          sexp(al_sym("sym-addr"), "rt_pool_l1_done"),
                          int64_t{129},
                          int64_t{2147483647},
                          int64_t{0},
                          int64_t{0},
                          int64_t{0}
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
                        al_sym("d"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_done")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("if"), sexp(al_sym("u>="), al_sym("d"), al_sym("n")), sexp(al_sym("break"))),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("futex"),
                      sexp(al_sym("sym-addr"), "rt_pool_l1_done"),
                      int64_t{128},
                      al_sym("d"),
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_job")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("h"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_l1_helpers")),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(al_sym("if"), sexp(al_sym("=="), al_sym("h"), int64_t{0}), sexp(al_sym("break"))),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("futex"),
                      sexp(al_sym("sym-addr"), "rt_pool_l1_helpers"),
                      int64_t{128},
                      al_sym("h"),
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_w2p_pool_exit_steal", al_sym("save_buf")),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("local_out")),
                  sexp(al_sym("i64->ptr"), al_sym("out_a")),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                ),
                sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{8}),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("l1lk")),
                sexp(
                  al_sym("call-void"),
                  "rt_w2p_pool_check_traps",
                  al_sym("local_out"),
                  al_sym("n"),
                  int64_t{0},
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("tc0"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69656})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69664})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69672})),
                    int64_t{0},
                    al_sym("local_out")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69680})),
                    int64_t{0},
                    al_sym("n")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc0"), int64_t{69688})),
                    int64_t{0},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("out"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                    ),
                    sexp(al_sym("m"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("m"), al_sym("n")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("dv"),
                          al_sym("val"),
                          sexp(
                            al_sym("call"),
                            "rt_w2p_pool_dec_out",
                            sexp(
                              al_sym("loadx"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("local_out")),
                              al_sym("m"),
                              int64_t{8},
                              int64_t{0}
                            ),
                            int64_t{0}
                          )
                        )
                      ),
                      sexp(
                        al_sym("storex"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("local_out")),
                        al_sym("m"),
                        int64_t{8},
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69688})
                        ),
                        int64_t{0},
                        sexp(al_sym("+"), al_sym("m"), int64_t{1})
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_rem_slot",
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                          sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("m"), int64_t{8}))
                        ),
                        sexp(al_sym("val->i64"), al_sym("dv"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("+"), al_sym("m"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("tc1"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69672})),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69680})),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc1"), int64_t{69688})),
                      int64_t{0},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("out"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Wasm32 single-threaded par-run body executing thunks[0..n-1] sequentially with fresh arena budgets and GC rooting.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_par_run_wasm_piece() {
  return sexp(
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("out"),
          al_sym("val"),
          sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
        ),
        sexp(al_sym("k"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("k"), al_sym("n")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("th"),
              al_sym("val"),
              sexp(
                al_sym("loadx"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("thunks")), int64_t{5})
                ),
                al_sym("k"),
                int64_t{8},
                int64_t{16}
              )
            ),
            sexp(
              al_sym("rv"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                sexp(al_sym("call-clo"), al_sym("th")),
                sexp(al_sym("call"), "rt_w2p_wasm_call0", al_sym("th"))
              )
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_rem_slot",
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("k"), int64_t{3}))
            ),
            sexp(al_sym("val->i64"), al_sym("rv"))
          )
        ),
        sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("out"))
    )
  );
}

/// Rebuilds rt_b_par_run from quoted pieces so every helper stays under the size cap.
// local
[[nodiscard]] AlVal xa_air_rt_w2p_par_run_form() {
  return xa_air_rt_w2p_concat(
    al_list(
      sexp(
        al_sym("routine"),
        "rt_b_par_run",
        sexp(sexp(al_sym("thunks"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val"))
      ),
      al_list(
        xa_air_rt_w2p_concat(
          al_list(
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("wt"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("thunks")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wt"), int64_t{7}), int64_t{5}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wt"), int64_t{5})),
                        int64_t{0}
                      ),
                      int64_t{248}
                    ),
                    int64_t{104}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_err_type"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
                sexp(
                  al_sym("portable"),
                  sexp(al_sym("call-void"), "rt_ext_bytes_prescan_no_host", al_sym("wt"))
                )
              )
            ),
            al_list(
              xa_air_rt_w2p_concat(
                al_list(
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("n"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wt"), int64_t{5})),
                          int64_t{8}
                        )
                      ),
                      sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("th"),
                            al_sym("val"),
                            sexp(
                              al_sym("loadx"),
                              al_sym("val"),
                              sexp(
                                al_sym("i64->ptr"),
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("thunks")), int64_t{5})
                              ),
                              al_sym("i"),
                              int64_t{8},
                              int64_t{16}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("!="),
                            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("th")), int64_t{7}),
                            int64_t{4}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("call-void"), "rt_err_notfn"),
                            sexp(al_sym("ret"), sexp(nullptr))
                          )
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("n"), int64_t{0}),
                      sexp(al_sym("ret"), sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{0}))
                    )
                  ),
                  al_list(
                    al_list(
                      al_sym("impl"),
                      al_cons(al_sym("wasm32"), xa_air_rt_w2p_par_run_wasm_piece()),
                      al_cons(al_sym("portable"), al_list(
                        xa_air_rt_w2p_concat(
                          al_list(
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                                sexp(al_sym(">"), al_sym("n"), int64_t{1}),
                                sexp(al_sym("=="), sexp(al_sym("call"), "rt_w2p_in_jit_call_p"), int64_t{0})
                              )
                            ),
                            al_list(xa_air_rt_w2p_concat(al_list(xa_air_rt_w2p_par_run_piece_1(), xa_air_rt_w2p_par_run_piece_2())))
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("out"),
                              al_sym("val"),
                              sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                            ),
                            sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                          ),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("<"), al_sym("k"), al_sym("n")),
                            sexp(al_sym("call-void"), "rt_w1s_sb_tick"),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(
                                  al_sym("th"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("loadx"),
                                    al_sym("val"),
                                    sexp(
                                      al_sym("i64->ptr"),
                                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("thunks")), int64_t{5})
                                    ),
                                    al_sym("k"),
                                    int64_t{8},
                                    int64_t{16}
                                  )
                                ),
                                sexp(
                                  al_sym("rv"),
                                  al_sym("val"),
                                  sexp(al_sym("call"), "rt_call_clo_task", al_sym("th"), int64_t{0}, int64_t{0})
                                )
                              ),
                              sexp(
                                al_sym("call-void"),
                                "rt_rem_slot",
                                sexp(
                                  al_sym("+"),
                                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("k"), int64_t{8}))
                                ),
                                sexp(al_sym("val->i64"), al_sym("rv"))
                              )
                            ),
                            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                          ),
                          sexp(al_sym("ret"), al_sym("out"))
                        )
                      ))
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

/// Part 17 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_future .. rt_b_futurep (2 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_17() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_future",
      sexp(sexp(al_sym("thunk"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("thunk")), int64_t{7}),
          int64_t{4}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_notfn"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24}))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fp")),
              int64_t{0},
              int64_t{6320}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fp")),
              int64_t{16},
              int64_t{1}
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(al_sym("+"), al_sym("fp"), int64_t{8}),
              sexp(al_sym("val->i64"), al_sym("thunk"))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("fp"), int64_t{5}))
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("call-void"),
            "rt_ext_bytes_prescan_no_host",
            sexp(al_sym("val->i64"), al_sym("thunk"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("!="), sexp(al_sym("call"), "rt_w2p_in_jit_call_p"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{0},
                int64_t{6320}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{16},
                int64_t{1}
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(al_sym("+"), al_sym("fp"), int64_t{8}),
                sexp(al_sym("val->i64"), al_sym("thunk"))
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("fp"), int64_t{5}))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w2p_enter_multicore"),
          sexp(al_sym("call-void"), "rt_pool_ensure_init"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_nworkers")),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("fp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24}))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{0},
                int64_t{6320}
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("fp")),
                int64_t{16},
                int64_t{1}
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(al_sym("+"), al_sym("fp"), int64_t{8}),
                sexp(al_sym("val->i64"), al_sym("thunk"))
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("fp"), int64_t{5}))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w2p_fut_gc_pressure"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("fp0"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{24})),
              sexp(
                al_sym("fval"),
                al_sym("val"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("fp0"), int64_t{5}))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fp0")),
              int64_t{0},
              int64_t{6320}
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("fp0")),
              int64_t{8},
              sexp(nullptr)
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("fp0")),
              int64_t{16},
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
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("thunk")), int64_t{4})
                  )
                ),
                sexp(
                  al_sym("fn_p"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{8})
                ),
                sexp(
                  al_sym("ar"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{16})
                ),
                sexp(
                  al_sym("nenv"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cp"), int64_t{24})
                ),
                sexp(
                  al_sym("sv"),
                  al_sym("val"),
                  sexp(al_sym("load"), al_sym("val"), al_sym("cp"), int64_t{32})
                ),
                sexp(al_sym("env_msg"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("nenv"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("sv")), int64_t{7})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("acc"), al_sym("val"), sexp(nullptr)),
                    sexp(al_sym("i"), al_sym("i64"), sexp(al_sym("-"), al_sym("nenv"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">="), al_sym("i"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("ev"),
                          al_sym("val"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("thunk")), int64_t{4})
                            ),
                            al_sym("i"),
                            int64_t{8},
                            int64_t{40}
                          )
                        )
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("acc"),
                        sexp(al_sym("call"), "rt_b_cons", al_sym("ev"), al_sym("acc"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("-"), al_sym("i"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(al_sym("call"), "rt_b_cons", al_sym("sv"), al_sym("acc"))
                  ),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("em"), al_sym("i64")), sexp(al_sym("es"), al_sym("i64"))),
                    sexp(al_sym("call"), "rt_w2p_xfer_pack", al_sym("acc")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("em"), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_w2p_xfer_raise", al_sym("es"))
                    ),
                    sexp(al_sym("set!"), al_sym("env_msg"), al_sym("em"))
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("blk"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_msg_alloc", int64_t{0}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("blk"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("env_msg"), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("env_msg"))
                    ),
                    sexp(al_sym("call-void"), "rt_gc_oom"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("blk")))),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{0}, int64_t{0}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{8}, al_sym("fn_p")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{16}, al_sym("ar")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{24}, al_sym("nenv")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{32}, al_sym("env_msg")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{40}, int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("bp"),
                    int64_t{48},
                    sexp(al_sym("tc-load"), al_sym("base"))
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{56}, int64_t{2}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{64}, int64_t{0}),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("bp"), int64_t{72}, int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("wreg"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1s_fut_weak_reg",
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fval")), int64_t{5}),
                        al_sym("blk"),
                        int64_t{0}
                      )
                    ),
                    sexp(al_sym("flk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_fut_lock")),
                    sexp(al_sym("pushed"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("wreg"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("flk")),
                      sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{32}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("ring"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_ring")),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("ring"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("set!"),
                              al_sym("ring"),
                              sexp(al_sym("call"), "rt_perm_alloc_try", int64_t{2048})
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
                              sexp(
                                al_sym("store-rel"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_ring")),
                                int64_t{0},
                                al_sym("ring")
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("ring"), int64_t{0}),
                          sexp(
                            al_sym("let*"),
                            sexp(
                              sexp(
                                al_sym("hd"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_head")),
                                  int64_t{0}
                                )
                              ),
                              sexp(
                                al_sym("tl"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_tail")),
                                  int64_t{0}
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<"), sexp(al_sym("-"), al_sym("tl"), al_sym("hd")), int64_t{256}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("storex"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("ring")),
                                  sexp(al_sym("and"), al_sym("tl"), int64_t{255}),
                                  int64_t{8},
                                  int64_t{0},
                                  al_sym("blk")
                                ),
                                sexp(
                                  al_sym("store-rel"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_fut_tail")),
                                  int64_t{0},
                                  sexp(al_sym("+"), al_sym("tl"), int64_t{1})
                                ),
                                sexp(al_sym("set!"), al_sym("pushed"), int64_t{1})
                              )
                            )
                          )
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{32}),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("flk"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("pushed"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fval")), int64_t{5})
                        ),
                        int64_t{16},
                        al_sym("blk")
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_pool_wake_seq")),
                        int64_t{0},
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("sys-void"),
                        al_sym("futex"),
                        sexp(al_sym("sym-addr"), "rt_pool_wake_seq"),
                        int64_t{129},
                        int64_t{1},
                        int64_t{0},
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(al_sym("ret"), al_sym("fval"))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("wreg"), int64_t{0}),
                        sexp(al_sym("call-void"), "rt_w1s_fut_weak_unreg", al_sym("blk"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("blk")),
                        int64_t{8},
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
                          int64_t{16384},
                          int64_t{4096}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("blk")),
                        int64_t{16},
                        int64_t{0}
                      ),
                      sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("blk")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("env_msg"), int64_t{0}),
                        sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("env_msg"))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("fp"),
                            al_sym("i64"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fval")), int64_t{5})
                          )
                        ),
                        sexp(
                          al_sym("call-void"),
                          "rt_rem_slot",
                          sexp(al_sym("+"), al_sym("fp"), int64_t{8}),
                          sexp(al_sym("val->i64"), al_sym("thunk"))
                        ),
                        sexp(
                          al_sym("store-rel"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("fp")),
                          int64_t{16},
                          int64_t{1}
                        ),
                        sexp(al_sym("ret"), al_sym("fval"))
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
    sexp(
      al_sym("routine"),
      "rt_b_futurep",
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
          al_sym("if"),
          sexp(
            al_sym("=="),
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
            int64_t{176}
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Part 18 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_gc_pressure .. rt_w2p_fut_cache_and_free (4 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_18() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_fut_gc_pressure",
      nullptr,
      al_sym("->"),
      nullptr,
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
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69720})
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("tab"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("flen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("tab")), int64_t{8})
            ),
            sexp(
              al_sym("fhd"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tab")),
                int64_t{24}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("sb"), int64_t{1}),
              sexp(al_sym("!="), al_sym("sb"), int64_t{2}),
              sexp(al_sym(">="), al_sym("flen"), int64_t{64}),
              sexp(
                al_sym(">="),
                al_sym("flen"),
                sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("fhd"), int64_t{32}), int64_t{1})
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{1}),
              sexp(al_sym("call-void"), "rt_gc_entry")
            )
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_w2p_fut_drain_dead",
        sexp(al_sym("tc-load"), al_sym("base"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_hold_gc_pressure",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("sb"), int64_t{1}),
            sexp(al_sym("!="), al_sym("sb"), int64_t{2})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("stats"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{69704})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("u>="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("stats"), int64_t{0}),
                  int64_t{134217728}
                ),
                sexp(
                  al_sym("u>="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("stats"), int64_t{8}),
                  int64_t{256}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("tc-store"), al_sym("is-major"), int64_t{1}),
                sexp(al_sym("call-void"), "rt_gc_entry")
              )
            )
          )
        )
      ),
      sexp(al_sym("tailcall"), "rt_w2p_fut_gc_pressure")
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_fut_can_cache",
      sexp(sexp(al_sym("fobj"), al_sym("i64")), sexp(al_sym("blk"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69632})),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("blk"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("blk")),
                  int64_t{48}
                ),
                al_sym("tc")
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("blk"), int64_t{64})),
                  int64_t{0}
                ),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
            sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
            sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
            sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("fobj"), al_sym("ns")),
                sexp(al_sym("u<"), al_sym("fobj"), al_sym("ne"))
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                sexp(al_sym("u>="), al_sym("fobj"), al_sym("os")),
                sexp(al_sym("u<"), al_sym("fobj"), al_sym("oe"))
              )
            ),
            sexp(al_sym("ret"), int64_t{1})
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_fut_cache_and_free",
      sexp(
        sexp(al_sym("fut"), al_sym("val")),
        sexp(al_sym("res"), al_sym("val")),
        sexp(al_sym("blk"), al_sym("i64")),
        sexp(al_sym("is_err"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fobj0"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fut")), int64_t{5})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_w2p_fut_can_cache", al_sym("fobj0"), al_sym("blk")),
            int64_t{0}
          ),
          sexp(al_sym("ret"), al_sym("res"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("flk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_fut_lock")),
            sexp(al_sym("freed"), al_sym("i64"), int64_t{0})
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("flk")),
          sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{32}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fobj"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fut")), int64_t{5})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("fobj")),
                    int64_t{16}
                  ),
                  al_sym("blk")
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("blk"), int64_t{64})),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(al_sym("+"), al_sym("fobj"), int64_t{8}),
                  sexp(al_sym("val->i64"), al_sym("res"))
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("fobj")),
                  int64_t{16},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                    int64_t{0},
                    int64_t{2}
                  )
                ),
                sexp(al_sym("set!"), al_sym("freed"), int64_t{1})
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{32}),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("flk")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("freed"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_fut_weak_unreg", al_sym("blk")),
              sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("blk"))
            )
          ),
          sexp(al_sym("ret"), al_sym("res"))
        )
      )
    )
  );
}

/// Part 19 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_force (1 routine).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_19() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_force",
      sexp(sexp(al_sym("fut"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fut")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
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
                  int64_t{176}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_not_fut")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("st"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("st"), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("st"), int64_t{2}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_fatal_str",
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{8}
                    )
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("th"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{8}
                    )
                  ),
                  sexp(
                    al_sym("rv"),
                    al_sym("val"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                      sexp(al_sym("call-clo"), al_sym("th")),
                      sexp(al_sym("call"), "rt_w2p_wasm_call0", al_sym("th"))
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("fobj"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fut")), int64_t{5})
                    ),
                    sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                    sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
                    sexp(al_sym("os"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                    sexp(al_sym("oe"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("old-end")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("ns"), int64_t{0}),
                        sexp(al_sym("u>="), al_sym("fobj"), al_sym("ns")),
                        sexp(al_sym("u<"), al_sym("fobj"), al_sym("ne"))
                      ),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("!="), al_sym("os"), int64_t{0}),
                        sexp(al_sym("u>="), al_sym("fobj"), al_sym("os")),
                        sexp(al_sym("u<"), al_sym("fobj"), al_sym("oe"))
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_rem_slot",
                        sexp(al_sym("+"), al_sym("fobj"), int64_t{8}),
                        sexp(al_sym("val->i64"), al_sym("rv"))
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("fobj")),
                        int64_t{16},
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("rv"))
              )
            )
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("call-void"),
            "rt_w2p_fut_drain_dead",
            sexp(al_sym("tc-load"), al_sym("base"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("fut")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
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
                  int64_t{176}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_not_fut")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("st"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{16}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("st"), int64_t{0}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("st"), int64_t{2}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("av"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
                  sexp(
                    al_sym("store"),
                    al_sym("val"),
                    al_sym("av"),
                    int64_t{0},
                    sexp(
                      al_sym("load"),
                      al_sym("val"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                      int64_t{8}
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_b_error", int64_t{1}, al_sym("av")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("st"), int64_t{1}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("th"),
                      al_sym("val"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                        int64_t{8}
                      )
                    ),
                    sexp(
                      al_sym("rv"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_call_clo_task", al_sym("th"), int64_t{0}, int64_t{0})
                    ),
                    sexp(
                      al_sym("fobj0"),
                      al_sym("i64"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fut")), int64_t{5})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("call"), "rt_w2p_fut_can_cache", al_sym("fobj0"), int64_t{0}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("flk"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_pool_fut_lock"))),
                      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("flk")),
                      sexp(al_sym("call-void"), "rt_w2p_tc_lock_set", int64_t{32}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("fobj"),
                            al_sym("i64"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fut")), int64_t{5})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("load-acq"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("fobj")),
                              int64_t{16}
                            ),
                            int64_t{1}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("call-void"),
                              "rt_rem_slot",
                              sexp(al_sym("+"), al_sym("fobj"), int64_t{8}),
                              sexp(al_sym("val->i64"), al_sym("rv"))
                            ),
                            sexp(
                              al_sym("store-rel"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("fobj")),
                              int64_t{16},
                              int64_t{0}
                            )
                          )
                        )
                      ),
                      sexp(al_sym("call-void"), "rt_w2p_tc_lock_clr", int64_t{32}),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("flk"))
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("rv"))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("blk"), al_sym("i64"), al_sym("st")),
                  sexp(
                    al_sym("bst"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("blk")),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("bst"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_sb_fut")),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    ),
                    sexp(
                      al_sym("let-mv"),
                      sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                      sexp(
                        al_sym("cas"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("blk")),
                        int64_t{0},
                        int64_t{0},
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("if"),
                        al_sym("ok"),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(al_sym("saved_sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
                            sexp(al_sym("rv"), al_sym("val"), sexp(nullptr))
                          ),
                          sexp(
                            al_sym("xadd"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("blk"), int64_t{56})),
                            int64_t{0},
                            int64_t{1}
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("saved_sb"), int64_t{3}),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                                sexp(
                                  al_sym("prev_blk"),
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
                                sexp(al_sym("i64->ptr"), al_sym("blk")),
                                int64_t{72},
                                al_sym("prev_blk")
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{69696})),
                                int64_t{0},
                                al_sym("blk")
                              ),
                              sexp(
                                al_sym("set!"),
                                al_sym("rv"),
                                sexp(al_sym("call"), "rt_w2p_exec_future_inline_try", al_sym("blk"), al_sym("prev_blk"))
                              )
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("tc-store"), al_sym("sandbox"), int64_t{0}),
                              sexp(
                                al_sym("set!"),
                                al_sym("rv"),
                                sexp(al_sym("call"), "rt_pool_exec_future", al_sym("blk"))
                              ),
                              sexp(al_sym("tc-store"), al_sym("sandbox"), al_sym("saved_sb"))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("=="),
                              sexp(
                                al_sym("load-acq"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), al_sym("blk")),
                                int64_t{0}
                              ),
                              int64_t{3}
                            ),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(
                                  al_sym("err_v"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("call"),
                                    "rt_w2p_pool_dec_out",
                                    sexp(
                                      al_sym("load-acq"),
                                      al_sym("i64"),
                                      sexp(al_sym("i64->ptr"), al_sym("blk")),
                                      int64_t{40}
                                    ),
                                    int64_t{1}
                                  )
                                ),
                                sexp(
                                  al_sym("emsg"),
                                  al_sym("val"),
                                  sexp(
                                    al_sym("if"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("err_v")), int64_t{7}),
                                      int64_t{2}
                                    ),
                                    al_sym("err_v"),
                                    sexp(al_sym("call"), "rt_b_format_sexp", al_sym("err_v"))
                                  )
                                )
                              ),
                              sexp(
                                al_sym("call"),
                                "rt_w2p_fut_cache_and_free",
                                al_sym("fut"),
                                al_sym("emsg"),
                                al_sym("blk"),
                                int64_t{1}
                              ),
                              sexp(
                                al_sym("let"),
                                sexp(sexp(al_sym("av"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
                                sexp(al_sym("store"), al_sym("val"), al_sym("av"), int64_t{0}, al_sym("emsg")),
                                sexp(al_sym("call-void"), "rt_b_error", int64_t{1}, al_sym("av")),
                                sexp(al_sym("ret"), sexp(nullptr))
                              )
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("dv"),
                                al_sym("val"),
                                sexp(
                                  al_sym("call"),
                                  "rt_w2p_pool_dec_out",
                                  sexp(
                                    al_sym("load-acq"),
                                    al_sym("i64"),
                                    sexp(al_sym("i64->ptr"), al_sym("blk")),
                                    int64_t{40}
                                  ),
                                  int64_t{1}
                                )
                              )
                            ),
                            sexp(
                              al_sym("tailcall"),
                              "rt_w2p_fut_cache_and_free",
                              al_sym("fut"),
                              al_sym("dv"),
                              al_sym("blk"),
                              int64_t{0}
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
                    al_sym("set!"),
                    al_sym("bst"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("blk")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("=="), al_sym("bst"), int64_t{2}),
                      sexp(al_sym("=="), al_sym("bst"), int64_t{3})
                    ),
                    sexp(al_sym("break"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w2p_msg_sb_fut")),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("sys-void"),
                    al_sym("futex"),
                    al_sym("blk"),
                    int64_t{128},
                    al_sym("bst"),
                    int64_t{0},
                    int64_t{0},
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("enc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("blk")),
                        int64_t{40}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("bst"), int64_t{2}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("dv"),
                          al_sym("val"),
                          sexp(al_sym("call"), "rt_w2p_pool_dec_out", al_sym("enc"), int64_t{1})
                        )
                      ),
                      sexp(
                        al_sym("tailcall"),
                        "rt_w2p_fut_cache_and_free",
                        al_sym("fut"),
                        al_sym("dv"),
                        al_sym("blk"),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("err_msg"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w2p_pool_dec_out", al_sym("enc"), int64_t{1})
                      ),
                      sexp(
                        al_sym("emsg"),
                        al_sym("val"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("err_msg")), int64_t{7}),
                            int64_t{2}
                          ),
                          al_sym("err_msg"),
                          sexp(al_sym("call"), "rt_b_format_sexp", al_sym("err_msg"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("call"),
                      "rt_w2p_fut_cache_and_free",
                      al_sym("fut"),
                      al_sym("emsg"),
                      al_sym("blk"),
                      int64_t{1}
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("av"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
                      sexp(al_sym("store"), al_sym("val"), al_sym("av"), int64_t{0}, al_sym("emsg")),
                      sexp(al_sym("call-void"), "rt_b_error", int64_t{1}, al_sym("av")),
                      sexp(al_sym("ret"), sexp(nullptr))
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

/// Part 20 of the work-steal pool routine bundle: wasm32 fresh-arena task helpers and unwind hooks (6 routines).
// local
[[nodiscard]] AlVal xa_air_rt_w2p_pool_part_20() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w2p_wasm_arena_save",
      sexp(sexp(al_sym("sbuf"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("sbuf"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w2p_wasm_arena_unwind", int64_t{0}),
              sexp(al_sym("ret"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(al_sym("d"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth"))),
              sexp(
                al_sym("cd"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("d"), int64_t{64}),
                  int64_t{64},
                  al_sym("d")
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sbuf")),
              int64_t{0},
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70088})),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sbuf")),
              int64_t{8},
              al_sym("cd")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sbuf")),
              int64_t{16},
              sexp(al_sym("tc-load"), al_sym("arena-base"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sbuf")),
              int64_t{24},
              sexp(
                al_sym("+"),
                sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sbuf")),
              int64_t{32},
              sexp(al_sym("tc-load"), al_sym("arena-epoch"))
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), int64_t{40})),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
              sexp(al_sym("shl"), al_sym("cd"), int64_t{5})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("cd"), int64_t{1}),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), int64_t{2088})),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                sexp(al_sym("shl"), al_sym("cd"), int64_t{3})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70088})),
              int64_t{0},
              al_sym("sbuf")
            ),
            sexp(al_sym("tc-store"), al_sym("arena-depth"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("arena-base"), int64_t{0}),
            sexp(al_sym("tc-store"), al_sym("arena-epoch"), int64_t{0}),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_wasm_arena_restore",
      sexp(sexp(al_sym("sbuf"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("prev"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sbuf")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("cd"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sbuf")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("abase"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sbuf")),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("ep0"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sbuf")),
                  int64_t{24}
                )
              ),
              sexp(
                al_sym("aep"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sbuf")),
                  int64_t{32}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70088})),
              int64_t{0},
              al_sym("prev")
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{63424})),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), int64_t{40})),
              sexp(al_sym("shl"), al_sym("cd"), int64_t{5})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("cd"), int64_t{1}),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{72192})),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sbuf"), int64_t{2088})),
                sexp(al_sym("shl"), al_sym("cd"), int64_t{3})
              )
            ),
            sexp(al_sym("tc-store"), al_sym("arena-depth"), al_sym("cd")),
            sexp(al_sym("tc-store"), al_sym("arena-epoch"), al_sym("aep")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("cd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("tc-store"), al_sym("arena-base"), int64_t{0}),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("tc-load"), al_sym("gc-minor-cnt")),
                  sexp(al_sym("tc-load"), al_sym("gc-major-cnt"))
                ),
                al_sym("ep0")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
                  sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("cd")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                        sexp(al_sym("shl"), al_sym("i"), int64_t{5})
                      )
                    ),
                    int64_t{0},
                    al_sym("ns")
                  ),
                  sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                ),
                sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("ns"))
              ),
              sexp(al_sym("tc-store"), al_sym("arena-base"), al_sym("abase"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("tc"), int64_t{63424}),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("cd"), int64_t{1}), int64_t{5})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("top")),
                int64_t{16},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("top")),
                    int64_t{16}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_wasm_arena_unwind",
      sexp(sexp(al_sym("limit_ssp"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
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
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70088})),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("node"), int64_t{0}),
                sexp(al_sym("u<"), al_sym("node"), al_sym("limit_ssp"))
              ),
              sexp(al_sym("call-void"), "rt_w2p_wasm_arena_restore", al_sym("node")),
              sexp(
                al_sym("set!"),
                al_sym("node"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70088})),
                  int64_t{0}
                )
              )
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_wasm_call0",
      sexp(sexp(al_sym("th"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sbuf"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2600}))
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_wasm_arena_save", al_sym("sbuf")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("res"), al_sym("val"), sexp(al_sym("call-clo"), al_sym("th")))),
              sexp(al_sym("call-void"), "rt_w2p_wasm_arena_restore", al_sym("sbuf")),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(nullptr)))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_wasm_call1",
      sexp(sexp(al_sym("fn"), al_sym("val")), sexp(al_sym("a"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sbuf"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2600}))
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_wasm_arena_save", al_sym("sbuf")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("res"), al_sym("val"), sexp(al_sym("call-clo"), al_sym("fn"), al_sym("a")))),
              sexp(al_sym("call-void"), "rt_w2p_wasm_arena_restore", al_sym("sbuf")),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(nullptr)))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w2p_wasm_call2",
      sexp(
        sexp(al_sym("fn"), al_sym("val")),
        sexp(al_sym("a"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sbuf"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2600}))
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_wasm_arena_save", al_sym("sbuf")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("call-clo"), al_sym("fn"), al_sym("a"), al_sym("b"))
                )
              ),
              sexp(al_sym("call-void"), "rt_w2p_wasm_arena_restore", al_sym("sbuf")),
              sexp(al_sym("ret"), al_sym("res"))
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), sexp(nullptr)))
      )
    )
  );
}

/// Returns Wave 2 Parallel work-stealing pool, pmap/pfold/par-run, and future routines.
[[nodiscard]] AlVal xa_air_rt_w2p_pool_routines() {
  return xa_air_rt_w2p_concat(
    al_list(
      xa_air_rt_w2p_pool_part_01(),
      xa_air_rt_w2p_pool_part_02(),
      xa_air_rt_w2p_pool_part_03(),
      xa_air_rt_w2p_pool_part_04(),
      xa_air_rt_w2p_pool_part_05(),
      xa_air_rt_w2p_pool_part_06(),
      xa_air_rt_w2p_pool_part_07(),
      xa_air_rt_w2p_pool_part_08(),
      xa_air_rt_w2p_pool_part_09(),
      xa_air_rt_w2p_pool_part_10(),
      xa_air_rt_w2p_pool_part_11(),
      xa_air_rt_w2p_pool_part_12(),
      xa_air_rt_w2p_pool_part_13(),
      xa_air_rt_w2p_pool_part_14(),
      al_list(xa_air_rt_w2p_pool_ensure_init_form()),
      xa_air_rt_w2p_pool_part_15(),
      xa_air_rt_w2p_pool_part_16(),
      xa_air_rt_w2p_pool_part_16b(),
      al_list(xa_air_rt_w2p_pfold_form()),
      al_list(xa_air_rt_w2p_par_run_form()),
      xa_air_rt_w2p_pool_part_17(),
      xa_air_rt_w2p_pool_part_18(),
      xa_air_rt_w2p_pool_part_19(),
      xa_air_rt_w2p_pool_part_20()
    )
  );
}

