// [Alien pure view (cpp) | 28 fns, 0 structs | 0 effectful]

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
inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }
template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) - AlVal(b); }
}
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

/// Return the environment key read once when the DEFER ring mode is chosen.
// local
[[nodiscard]] AlVal xa_acr_upb_data_forms() {
  return sexp(
    sexp(al_sym("data"), "acr_d_env_uring_pbuf", "raw", "ALIEN_ACR_URING_PBUF="),
    sexp(al_sym("data"), "acr_d_env_uring_send_all", "raw", "ALIEN_ACR_URING_SEND_ALL="),
    sexp(al_sym("data"), "acr_d_env_uring_accept", "raw", "ALIEN_ACR_URING_ACCEPT="),
    sexp(al_sym("data"), "acr_d_env_uring_batch", "raw", "ALIEN_ACR_URING_BATCH="),
    sexp(
      al_sym("data"),
      "acr_d_env_uring_send_pool_cap",
      "raw",
      "ALIEN_ACR_URING_SEND_POOL_CAP="
    ),
    sexp(al_sym("data"), "acr_d_env_uring_udp_mshot", "raw", "ALIEN_ACR_URING_UDP_MSHOT="),
    sexp(al_sym("data"), "acr_d_env_uring_send_zc", "raw", "ALIEN_ACR_URING_SEND_ZC=")
  );
}

/// Return the provided-buffer-ring lifecycle routines: mode choice, setup, teardown and
/// buffer return. Setup runs on the enabled ring owner under the shard lock.
// local
[[nodiscard]] AlVal xa_acr_upb_ring_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_choose",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("v"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_parse_env_u64",
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_pbuf")),
              int64_t{21},
              int64_t{1},
              int64_t{0},
              int64_t{256}
            )
          ),
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_parse_env_u64",
              sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_send_all")),
              int64_t{25},
              int64_t{0},
              int64_t{0},
              int64_t{1}
            )
          ),
          sexp(al_sym("n"), al_sym("i64"), int64_t{2})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("v"), int64_t{1}),
          sexp(al_sym("set!"), al_sym("v"), int64_t{256})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<="), sexp(al_sym("shl"), al_sym("n"), int64_t{1}), al_sym("v")),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("shl"), al_sym("n"), int64_t{1}))
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_pbuf_on")),
          int64_t{0},
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("v"), int64_t{2}),
            int64_t{0},
            sexp(al_sym("or"), al_sym("n"), sexp(al_sym("shl"), al_sym("sa"), int64_t{16}))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("batch"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_batch")),
                int64_t{22},
                int64_t{0},
                int64_t{0},
                int64_t{1}
              )
            ),
            sexp(
              al_sym("accept"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_acr_parse_env_u64",
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_accept")),
                    int64_t{23},
                    int64_t{1},
                    int64_t{0},
                    int64_t{1}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("call"), "rt_acr_upb_accept_probe"),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_batch_on")),
            int64_t{0},
            al_sym("batch")
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_accept_ok")),
            int64_t{0},
            al_sym("accept")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("pc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_parse_env_u64",
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring_send_pool_cap")),
                int64_t{30},
                int64_t{4194304},
                int64_t{0},
                int64_t{8388608}
              )
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_upb_stg_cap")),
            int64_t{0},
            sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("pc"), int64_t{16}), int64_t{1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("p3"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_p3_probe"))),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_p3_ok")),
            int64_t{0},
            sexp(
              al_sym("and"),
              al_sym("p3"),
              sexp(al_sym("if"), sexp(al_sym("<"), al_sym("v"), int64_t{2}), int64_t{2}, int64_t{6})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{12801})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_setup",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_pbuf_on")),
                int64_t{0}
              ),
              int64_t{65535}
            )
          ),
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("n"), int64_t{2}),
              int64_t{0},
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{2105344},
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
            sexp(al_sym("<="), al_sym("st"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("st"), int64_t{-4096})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                sexp(al_sym("shl"), al_sym("n"), int64_t{12}),
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("reg"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{40}))
            ),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("base"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("base"), int64_t{-4096})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("st"), int64_t{2105344}),
              sexp(al_sym("ret"), int64_t{0})
            )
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
                  sexp(al_sym("+"), al_sym("st"), sexp(al_sym("shl"), al_sym("i"), int64_t{4}))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("e")),
                int64_t{0},
                sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{12}))
              ),
              sexp(
                al_sym("store"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("e")),
                int64_t{8},
                sexp(al_sym("trunc"), al_sym("i32"), int64_t{4096})
              ),
              sexp(
                al_sym("store"),
                al_sym("i16"),
                sexp(al_sym("i64->ptr"), al_sym("e")),
                int64_t{12},
                sexp(al_sym("trunc"), al_sym("i16"), al_sym("i"))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i16"),
            sexp(al_sym("i64->ptr"), al_sym("st")),
            int64_t{14},
            sexp(al_sym("trunc"), al_sym("i16"), al_sym("n"))
          ),
          sexp(al_sym("memset"), sexp(al_sym("i64->ptr"), al_sym("reg")), int64_t{0}, int64_t{40}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("reg")),
            int64_t{0},
            al_sym("st")
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("reg")),
            int64_t{8},
            sexp(al_sym("trunc"), al_sym("i32"), al_sym("n"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i16"),
            sexp(al_sym("i64->ptr"), al_sym("reg")),
            int64_t{12},
            sexp(al_sym("trunc"), al_sym("i16"), int64_t{1})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_io_uring_register",
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0}),
                int64_t{22},
                al_sym("reg"),
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("sys-void"),
                al_sym("munmap"),
                al_sym("base"),
                sexp(al_sym("shl"), al_sym("n"), int64_t{12})
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("st"), int64_t{2105344}),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4072},
            al_sym("base")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4080},
            al_sym("n")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4088},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4208},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4216},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4064},
            al_sym("st")
          ),
          sexp(al_sym("ret"), al_sym("n"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_uring_dispose",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sq"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{8})
          ),
          sexp(
            al_sym("cq"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{16})
          ),
          sexp(
            al_sym("es"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{24})
          ),
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("st"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("reg"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{40}))
              )
            ),
            sexp(al_sym("memset"), sexp(al_sym("i64->ptr"), al_sym("reg")), int64_t{0}, int64_t{40}),
            sexp(
              al_sym("store"),
              al_sym("i16"),
              sexp(al_sym("i64->ptr"), al_sym("reg")),
              int64_t{12},
              sexp(al_sym("trunc"), al_sym("i16"), int64_t{1})
            ),
            sexp(
              al_sym("call"),
              "rt_acr_sys_io_uring_register",
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0}),
              int64_t{23},
              al_sym("reg"),
              int64_t{1}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("es"), int64_t{0}),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("es"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{48})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cq"), int64_t{0}),
            sexp(al_sym("!="), al_sym("cq"), al_sym("sq"))
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("cq"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{40})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sq"), int64_t{0}),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("sq"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{32})
          )
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("close"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("st"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4072}
              ),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{376}),
                int64_t{12}
              )
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("st"), int64_t{2105344})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_clear_queue", al_sym("r")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("m"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4096}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("m"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), int64_t{524288})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_udp_ring_dispose", al_sym("r")),
        sexp(al_sym("call-void"), "rt_acr_zc_abandon", al_sym("r")),
        sexp(al_sym("call-void"), "rt_acr_p3_stat_retire", al_sym("r")),
        sexp(al_sym("call-void"), "rt_acr_upb_stg_drain"),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("r"), int64_t{8192})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_recycle_locked",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("bid"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ring"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064}
            )
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4080}
            )
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("ring"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("and"),
                  al_sym("tail"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{376}),
                    int64_t{1}
                  )
                ),
                int64_t{4}
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{0},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4072}
            ),
            sexp(al_sym("shl"), al_sym("bid"), int64_t{12})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{4096})
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("bid"))
        ),
        sexp(
          al_sym("set!"),
          al_sym("tail"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tail"), int64_t{1}), int64_t{65535})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4080},
          al_sym("tail")
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i16"),
          sexp(al_sym("i64->ptr"), al_sym("ring")),
          int64_t{14},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("tail"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{344},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{344}),
            int64_t{1}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_ent",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064}
            ),
            int64_t{8192}
          ),
          sexp(al_sym("shl"), al_sym("fd"), int64_t{5})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_pinned",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
            int64_t{0}
          ),
          sexp(al_sym("u>="), al_sym("fd"), int64_t{65536})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("r"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_upb_accept_state", al_sym("r"), al_sym("fd")),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8})
                  ),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24})
                ),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{1})
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("idx"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4272}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("idx"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), al_sym("idx"), sexp(al_sym("shl"), al_sym("fd"), int64_t{3}))
                    ),
                    int64_t{0}
                  ),
                  int64_t{0}
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        )
      )
    )
  );
}

/// Emit the private live ACCEPT probe; no listener state is installed on its test ring.
// local
[[nodiscard]] AlVal xa_acr_upb_accept_probe_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_probe",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(al_sym("android"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_uring_open", int64_t{1}, int64_t{12800})
              ),
              sexp(al_sym("ok"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("r"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_uring_enable_locked", al_sym("r")),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("lfd"),
                    al_sym("i64"),
                    sexp(al_sym("sys"), al_sym("socket"), int64_t{2}, int64_t{526337}, int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("lfd"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("ok"),
                      sexp(al_sym("call"), "rt_acr_upb_accept_probe_connect", al_sym("r"), al_sym("lfd"))
                    ),
                    sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("lfd")),
                    sexp(al_sym("ret"), al_sym("ok"))
                  )
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_uring_dispose", al_sym("r")),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_probe_connect",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("lfd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(
            al_sym("alen"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(al_sym("ok"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{0},
          sexp(al_sym("or"), int64_t{2}, sexp(al_sym("shl"), int64_t{16777343}, int64_t{32}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("alen")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{16})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("<"),
              sexp(al_sym("sys"), al_sym("bind"), al_sym("lfd"), al_sym("sa"), int64_t{16}),
              int64_t{0}
            ),
            sexp(
              al_sym("<"),
              sexp(al_sym("sys"), al_sym("listen"), al_sym("lfd"), int64_t{1}),
              int64_t{0}
            ),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_getsockname",
                al_sym("lfd"),
                al_sym("sa"),
                al_sym("alen")
              ),
              int64_t{0}
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(al_sym("sys"), al_sym("socket"), int64_t{2}, int64_t{526337}, int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("connect"), al_sym("fd"), al_sym("sa"), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{-115})
                ),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_acr_uring_put_locked",
                    al_sym("r"),
                    int64_t{13},
                    al_sym("lfd"),
                    int64_t{1},
                    int64_t{1}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_uring_submit_wait",
                  al_sym("r"),
                  int64_t{1},
                  int64_t{100000000}
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("call"),
                      "rt_acr_uring_put_locked",
                      al_sym("r"),
                      int64_t{14},
                      int64_t{-1},
                      int64_t{1},
                      int64_t{-2}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_uring_submit_wait",
                    al_sym("r"),
                    sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r")),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("ok"),
                  sexp(al_sym("call"), "rt_acr_upb_accept_probe_drain", al_sym("r"))
                )
              )
            )
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
        ),
        sexp(al_sym("ret"), al_sym("ok"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_probe_drain",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("head"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{96})
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{104})
          ),
          sexp(
            al_sym("cq"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{112})
          ),
          sexp(
            al_sym("mask"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{120})
          ),
          sexp(al_sym("ok"), al_sym("i64"), int64_t{0})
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
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("head")),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("end"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("tail")),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("h"), al_sym("end")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("c"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        al_sym("cq"),
                        sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), al_sym("mask")), int64_t{4})
                      )
                    )
                  ),
                  sexp(
                    al_sym("fd"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{8})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("c"), int64_t{0}),
                      int64_t{1}
                    ),
                    sexp(al_sym(">="), al_sym("fd"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i32"), al_sym("c"), int64_t{12})
                          ),
                          int64_t{2}
                        ),
                        int64_t{0}
                      ),
                      sexp(al_sym("set!"), al_sym("ok"), int64_t{1})
                    ),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("h"),
                sexp(al_sym("and"), sexp(al_sym("+"), al_sym("h"), int64_t{1}), int64_t{4294967295LL})
              )
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("head")),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i32"), al_sym("h"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_uring_needs_enter", al_sym("r")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), al_sym("ok"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_uring_enter",
                  al_sym("r"),
                  int64_t{0},
                  int64_t{0},
                  int64_t{1},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-16}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-11})
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("ok"))
      )
    )
  );
}

/// Emit the listener table protected by each home shard's lock.
// local
[[nodiscard]] AlVal xa_acr_upb_accept_table_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_state",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4096}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("m"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("fd"), int64_t{65535})
            ),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("m"), sexp(al_sym("shl"), al_sym("fd"), int64_t{3}))
              ),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_new_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("h"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_upb_accept_state", al_sym("r"), al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("old"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("old"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4096}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("m"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("m"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{524288},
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
                sexp(al_sym("<="), al_sym("m"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("m"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4192},
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4192}
                    ),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4096},
              al_sym("m")
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("a"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{266240},
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("head"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4104}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("a"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("a"), int64_t{-4096})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4192},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{4192}
                  ),
                  int64_t{1}
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{0},
            al_sym("head")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("head"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("head")),
              int64_t{8},
              al_sym("a")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{16},
            al_sym("fd")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{56},
            al_sym("h")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4104},
            al_sym("a")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("m"), sexp(al_sym("shl"), al_sym("fd"), int64_t{3}))
            ),
            int64_t{0},
            al_sym("a")
          ),
          sexp(al_sym("ret"), al_sym("a"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_pop_locked",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("a"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("head"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40})
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("head"), al_sym("end")),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("+"), al_sym("head"), int64_t{1}), al_sym("end")),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{40},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{48},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{40},
            sexp(al_sym("+"), al_sym("head"), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("r"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4176},
            sexp(
              al_sym("-"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4176}
              ),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("a"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("head"), int64_t{65535}), int64_t{2})
                )
              ),
              int64_t{64}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_push_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("head"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40})
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), sexp(al_sym("-"), al_sym("tail"), al_sym("head")), int64_t{65536}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              al_sym("a"),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("tail"), int64_t{65535}), int64_t{2})
            )
          ),
          int64_t{64},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("a")),
          int64_t{48},
          sexp(al_sym("+"), al_sym("tail"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("r"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4176},
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4176}
              ),
              int64_t{1}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_detach_locked",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("a"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("next"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
          ),
          sexp(
            al_sym("prev"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{8})
          ),
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{16})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4104},
            al_sym("next")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("prev")),
            int64_t{0},
            al_sym("next")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("next"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("next")),
            int64_t{8},
            al_sym("prev")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4096}
              ),
              sexp(al_sym("shl"), al_sym("fd"), int64_t{3})
            )
          ),
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_clear_locked",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("a"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cfd"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_upb_accept_pop_locked", al_sym("r"), al_sym("a"))
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("<"), al_sym("cfd"), int64_t{0}), sexp(al_sym("ret"))),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("cfd"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_drop_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_acr_upb_accept_detach_locked", al_sym("r"), al_sym("a")),
      sexp(al_sym("call-void"), "rt_acr_upb_accept_clear_locked", al_sym("r"), al_sym("a")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
            int64_t{8}
          ),
          int64_t{0}
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("a"), int64_t{266240}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{56})
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{56},
            al_sym("a")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_release",
      sexp(sexp(al_sym("sb"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{56}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"))
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{56})
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{56},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("next"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
              ),
              sexp(
                al_sym("h"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{56})
              )
            ),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("a"), int64_t{266240}),
            sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("h")),
            sexp(al_sym("set!"), al_sym("a"), al_sym("next"))
          )
        )
      )
    )
  );
}

/// Emit listener token publication and CQE delivery. A waiter owns a raw fd only after unlinking.
// local
[[nodiscard]] AlVal xa_acr_upb_accept_cqe_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_arm_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("a"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
        int64_t{0}
      ),
      sexp(al_sym("ret"), int64_t{1})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(
          al_sym("and"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
          int64_t{2}
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("id"),
          al_sym("i64"),
          sexp(
            al_sym("or"),
            int64_t{65536},
            sexp(
              al_sym("call"),
              "rt_acr_upb_token_locked",
              al_sym("r"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{16}),
              int64_t{0}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("id"), int64_t{65536}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_uring_enqueue_locked",
              al_sym("r"),
              al_sym("id"),
              int64_t{0}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("a")),
        int64_t{24},
        al_sym("id")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_sqe_locked",
    sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("id"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("fd"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{65537})
        ),
        sexp(
          al_sym("a"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_upb_accept_state", al_sym("r"), al_sym("fd"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
            al_sym("id")
          ),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
              int64_t{2}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{1})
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
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4232}
            )
          ),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_uring_put_locked",
              al_sym("r"),
              int64_t{13},
              al_sym("fd"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
                int64_t{1},
                int64_t{0}
              ),
              al_sym("id")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("mode"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4232},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{4}), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4144},
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4144}
              ),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("a")),
          int64_t{32},
          sexp(
            al_sym("or"),
            al_sym("f"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("mode"), int64_t{2}),
              int64_t{69},
              int64_t{5}
            )
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{4120},
        sexp(
          al_sym("+"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4120}
          ),
          int64_t{1}
        )
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_disarm_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("a"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("id"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24})
        ),
        sexp(
          al_sym("f"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("id"), int64_t{0}),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{18}), int64_t{0})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{1}), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{24},
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("call"), "rt_acr_uring_cancel_token_locked", al_sym("r"), al_sym("id")),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{32},
            sexp(al_sym("or"), al_sym("f"), int64_t{16})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4152},
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4152}
              ),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_has_waiter",
    sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("backend"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("w"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_acr_reactor_fdwt_ptr", al_sym("fd"))),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("!="), al_sym("w"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
            al_sym("backend")
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("set!"),
          al_sym("w"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{120})
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{0})
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_idle_locked",
    sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("r"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4200}
        ),
        int64_t{0}
      ),
      sexp(al_sym("ret"))
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{4200},
      int64_t{0}
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("a"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4104}
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("!="), al_sym("a"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_acr_upb_accept_has_waiter",
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{16}),
                int64_t{6}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_upb_accept_disarm_locked",
            al_sym("sb"),
            al_sym("r"),
            al_sym("a")
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("a"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_deliver_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("res"), al_sym("i64")),
      sexp(al_sym("all"), al_sym("i64")),
      sexp(al_sym("wake0"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64"), al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("c0"), al_sym("i64")), sexp(al_sym("off"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_acr_reactor_fd_iter",
          sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
          al_sym("fd")
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("w"), al_sym("i64"), al_sym("c0"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("next"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("off"))),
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
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16}),
                    al_sym("fd")
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                    int64_t{6}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_reactor_unlink_locked",
                    sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
                    al_sym("w")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{48},
                    al_sym("res")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{0},
                    al_sym("wake")
                  ),
                  sexp(al_sym("set!"), al_sym("wake"), al_sym("w")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("all"), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("wake"), int64_t{1})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("w"), al_sym("next"))
            )
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("wake"), int64_t{0})
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_offer_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("a"), al_sym("i64")),
      sexp(al_sym("cfd"), al_sym("i64")),
      sexp(al_sym("wake0"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let-mv"),
      sexp(sexp(al_sym("wake"), al_sym("i64")), sexp(al_sym("taken"), al_sym("i64"))),
      sexp(
        al_sym("call"),
        "rt_acr_upb_accept_deliver_locked",
        al_sym("sb"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{16}),
        sexp(al_sym("+"), al_sym("cfd"), int64_t{1}),
        int64_t{0},
        al_sym("wake0")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("taken"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_acr_upb_accept_push_locked",
            al_sym("r"),
            al_sym("a"),
            al_sym("cfd")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym(">="),
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48}),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40})
              ),
              int64_t{128}
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_upb_accept_disarm_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("a")
            )
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("wake"))
    )
  ), sexp(al_sym("routine"), "rt_acr_upb_accept_cqe_locked", sexp(
    sexp(al_sym("sb"), al_sym("i64")),
    sexp(al_sym("r"), al_sym("i64")),
    sexp(al_sym("id"), al_sym("i64")),
    sexp(al_sym("result"), al_sym("i64")),
    sexp(al_sym("flags"), al_sym("i64")),
    sexp(al_sym("wake0"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("fd"),
        al_sym("i64"),
        sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{65537})
      ),
      sexp(
        al_sym("a"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_acr_upb_accept_state", al_sym("r"), al_sym("fd"))
      ),
      sexp(
        al_sym("terminal"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("=="), al_sym("a"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
          al_sym("id")
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("result"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("result"))
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("f"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32})
        ),
        sexp(al_sym("res"), al_sym("i64"), al_sym("result"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("terminal"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{24},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{32},
            sexp(al_sym("and"), al_sym("f"), int64_t{-114})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{64}), int64_t{0}),
              sexp(al_sym(">="), al_sym("res"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("res")),
              sexp(al_sym("set!"), al_sym("res"), int64_t{-24})
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{2}), int64_t{0}),
          sexp(al_sym("=="), al_sym("res"), int64_t{-9}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_tcp_fd_live_p",
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{56})
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("res"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("res"))
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("_taken"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_acr_upb_accept_deliver_locked",
              al_sym("sb"),
              al_sym("fd"),
              int64_t{-9},
              int64_t{1},
              al_sym("wake")
            ),
            sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("terminal"), int64_t{0}),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{8}), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_acr_upb_accept_drop_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("a")
            )
          ),
          sexp(al_sym("ret"), al_sym("wake"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("res"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4128},
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4128}
              ),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("terminal"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4224},
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4224}
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{272},
            int64_t{1}
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>="), al_sym("res"), int64_t{1048576}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("res")),
            sexp(
              al_sym("set!"),
              al_sym("wake"),
              sexp(
                al_sym("call"),
                "rt_acr_upb_accept_offer_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("a"),
                al_sym("res"),
                al_sym("wake")
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("terminal"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{216}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym(">="), al_sym("res"), int64_t{0}),
            sexp(al_sym("=="), al_sym("res"), int64_t{-11}),
            sexp(al_sym("=="), al_sym("res"), int64_t{-103}),
            sexp(al_sym("=="), al_sym("res"), int64_t{-4}),
            sexp(al_sym("=="), al_sym("res"), int64_t{-125})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_upb_accept_has_waiter", al_sym("fd"), int64_t{6}),
                int64_t{0}
              ),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{32}), int64_t{0}),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40})
                  ),
                  int64_t{64}
                )
              )
            ),
            sexp(
              al_sym("call"),
              "rt_acr_upb_accept_arm_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("a")
            )
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("_taken"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_acr_upb_accept_deliver_locked",
              al_sym("sb"),
              al_sym("fd"),
              al_sym("res"),
              int64_t{0},
              al_sym("wake")
            ),
            sexp(
              al_sym("let-mv"),
              sexp(sexp(al_sym("retry"), al_sym("i64")), sexp(al_sym("_taken"), al_sym("i64"))),
              sexp(
                al_sym("call"),
                "rt_acr_upb_accept_deliver_locked",
                al_sym("sb"),
                al_sym("fd"),
                int64_t{-1000},
                int64_t{1},
                al_sym("w")
              ),
              sexp(al_sym("set!"), al_sym("wake"), al_sym("retry"))
            )
          )
        )
      )
    ),
    sexp(al_sym("ret"), al_sym("wake"))
  )), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_stat_locked",
    sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("which"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("off"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("which"), int64_t{32}),
            sexp(
              al_sym("+"),
              int64_t{4120},
              sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("which"), int64_t{27}), int64_t{3})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("which"), int64_t{32}),
              int64_t{4176},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("which"), int64_t{33}),
                int64_t{4192},
                sexp(
                  al_sym("+"),
                  int64_t{4160},
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("which"), int64_t{34}), int64_t{3})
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
          sexp(al_sym("=="), al_sym("which"), int64_t{38}),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4224}
          ),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            al_sym("off")
          )
        )
      )
    )
  ));
}

/// Emit listener registration and the accept entry point, both using the handle's existing borrow.
// local
[[nodiscard]] AlVal xa_acr_upb_accept_actor_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_kind",
    sexp(sexp(al_sym("h"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("tbl"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("tbl"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{1048575}), int64_t{6})
                )
              ),
              int64_t{24}
            ),
            int64_t{0}
          ),
          int64_t{1},
          int64_t{0}
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_ring_locked",
    sexp(sexp(al_sym("sb"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64}),
        int64_t{0}
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("r"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("r"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{240}),
                int64_t{8192}
              ),
              int64_t{0}
            )
          ),
          al_sym("r"),
          int64_t{0}
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept",
    sexp(
      sexp(al_sym("h"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("tmo"), al_sym("i64")),
      sexp(al_sym("dp"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("u>="), al_sym("fd"), int64_t{65535}),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_upb_accept_kind", al_sym("h")),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"), int64_t{-1000})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("tmo"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("call"),
            "rt_acr_parse_env_u64",
            sexp(al_sym("val->i64"), sexp(al_sym("data"), "acr_d_env_uring")),
            int64_t{19},
            int64_t{0},
            int64_t{0},
            int64_t{1}
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("call-void"), "rt_acr_reactor_ensure")
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_accept_ok")),
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"), int64_t{-1000})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("tbl"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("slot"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            al_sym("tbl"),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{1048575}), int64_t{6})
          )
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("=="), int64_t{1}, int64_t{1}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("slot")),
              int64_t{32}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{-1000})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_reactor_lock_route", al_sym("fd"), int64_t{1})
            ),
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_upb_accept_ring_locked", al_sym("sb"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_tcp_fd_live_p", al_sym("h")),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
              sexp(al_sym("ret"), int64_t{-9})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("r"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{32}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
              sexp(al_sym("ret"), int64_t{-1000})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_upb_accept_wait_locked",
                  al_sym("sb"),
                  al_sym("r"),
                  al_sym("h"),
                  al_sym("fd"),
                  al_sym("tmo"),
                  al_sym("dp")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{-1001}),
              sexp(al_sym("ret"), al_sym("rc"))
            )
          )
        )
      )
    ),
    sexp(al_sym("ret"), int64_t{-1000})
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_resume_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("a"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("f"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("-"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48}),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40})
          ),
          int64_t{63}
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{16}), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{32},
              sexp(al_sym("or"), al_sym("f"), int64_t{32})
            ),
            sexp(
              al_sym("call"),
              "rt_acr_upb_accept_arm_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("a")
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4200},
            int64_t{1}
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_wait_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("h"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("tmo"), al_sym("i64")),
      sexp(al_sym("dp"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("a"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_upb_accept_state", al_sym("r"), al_sym("fd"))
        ),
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
        ),
        sexp(al_sym("cfd"), al_sym("i64"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("act"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{192}
            ),
            int64_t{2}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
          sexp(al_sym("ret"), int64_t{-4})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("a"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("set!"),
            al_sym("cfd"),
            sexp(al_sym("call"), "rt_acr_upb_accept_pop_locked", al_sym("r"), al_sym("a"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("cfd"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4136},
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{4136}
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("call-void"),
                "rt_acr_upb_accept_resume_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("a")
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("cfd"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("set!"),
            al_sym("cfd"),
            sexp(
              al_sym("sys"),
              al_sym("accept4"),
              al_sym("fd"),
              int64_t{0},
              int64_t{0},
              int64_t{526336}
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), al_sym("cfd"), int64_t{-4}),
            sexp(
              al_sym("set!"),
              al_sym("cfd"),
              sexp(
                al_sym("sys"),
                al_sym("accept4"),
                al_sym("fd"),
                int64_t{0},
                int64_t{0},
                int64_t{526336}
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("!="), al_sym("cfd"), int64_t{-11}),
          sexp(al_sym("=="), al_sym("tmo"), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("cfd"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("cfd"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_acr_upb_accept_result",
            al_sym("act"),
            al_sym("h"),
            al_sym("fd"),
            sexp(al_sym("+"), al_sym("cfd"), int64_t{1})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{216}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_upb_accept_has_waiter", al_sym("fd"), int64_t{0}),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_upb_accept_has_waiter", al_sym("fd"), int64_t{2}),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
          sexp(al_sym("ret"), int64_t{-1000})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("a"), int64_t{0}),
        sexp(
          al_sym("set!"),
          al_sym("a"),
          sexp(
            al_sym("call"),
            "rt_acr_upb_accept_new_locked",
            al_sym("r"),
            al_sym("fd"),
            al_sym("h")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{216}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
          sexp(al_sym("ret"), int64_t{-1000})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{208}))
          ),
          sexp(al_sym("dl"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tmo"), int64_t{0}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("deadline"), al_sym("i64")), sexp(al_sym("end"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_acr_net_wait_dl",
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("dp")), int64_t{0}),
              al_sym("tmo")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("end"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
                sexp(al_sym("ret"), int64_t{-11})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("dp")),
              int64_t{0},
              al_sym("deadline")
            ),
            sexp(al_sym("set!"), al_sym("dl"), al_sym("end"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_upb_accept_arm_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("a")
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
            sexp(al_sym("ret"), int64_t{-1000})
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4200},
          int64_t{1}
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_upb_fill",
          al_sym("w"),
          al_sym("fd"),
          al_sym("h"),
          int64_t{13},
          int64_t{0},
          al_sym("dl")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{112},
          int64_t{6}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_upb_park", al_sym("sb"), al_sym("w"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-1000}),
            sexp(al_sym("ret"), int64_t{-1001})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_acr_upb_accept_result",
            al_sym("act"),
            al_sym("h"),
            al_sym("fd"),
            al_sym("rc")
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_result",
    sexp(
      sexp(al_sym("act"), al_sym("i64")),
      sexp(al_sym("h"), al_sym("i64")),
      sexp(al_sym("lfd"), al_sym("i64")),
      sexp(al_sym("rc"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
          int64_t{-11},
          al_sym("rc")
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("fd"), al_sym("i64"), sexp(al_sym("-"), al_sym("rc"), int64_t{1}))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("act"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("act")),
              int64_t{192}
            ),
            int64_t{2}
          )
        ),
        sexp(al_sym("ret"), al_sym("fd"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_reactor_lock_home", al_sym("lfd"))
          ),
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_upb_accept_ring_locked", al_sym("sb"))
          ),
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("r"), int64_t{0}),
              int64_t{0},
              sexp(al_sym("call"), "rt_acr_upb_accept_state", al_sym("r"), al_sym("lfd"))
            )
          ),
          sexp(al_sym("wake"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("u<"), al_sym("fd"), int64_t{1048576}),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_tcp_fd_live_p", al_sym("h")),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_upb_accept_saved", al_sym("h"), al_sym("fd")),
              int64_t{-1}
            ),
            sexp(al_sym("set!"), al_sym("fd"), int64_t{-1}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("a"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{216}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_upb_accept_has_waiter", al_sym("lfd"), int64_t{0}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_upb_accept_has_waiter", al_sym("lfd"), int64_t{2}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("a"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_upb_accept_new_locked",
                    al_sym("r"),
                    al_sym("lfd"),
                    al_sym("h")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("a"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("wake"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_upb_accept_offer_locked",
                      al_sym("sb"),
                      al_sym("r"),
                      al_sym("a"),
                      al_sym("fd"),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("fd"), int64_t{-1})
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wake")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
        )
      ),
      sexp(al_sym("ret"), int64_t{-4})
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_accept_saved",
    sexp(sexp(al_sym("h"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("tbl"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("ep"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            al_sym("tbl"),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("h"), int64_t{1048575}), int64_t{6})
          )
        ),
        sexp(al_sym("out"), al_sym("i64"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("ep")),
            int64_t{32}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lk"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_tcp_fd_lock_ptr", al_sym("h"))
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("a"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{32})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("a"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_tcp_fd_slot_locked", al_sym("h")),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{24}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("out"),
                  sexp(al_sym("call"), "rt_acr_upb_accept_pop_locked", int64_t{0}, al_sym("a"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("out"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store-rel"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("ep")),
                      int64_t{32},
                      int64_t{0}
                    ),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("a"), int64_t{266240})
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_upb_accept_push_locked",
                  int64_t{0},
                  al_sym("a"),
                  al_sym("fd")
                ),
                sexp(al_sym("set!"), al_sym("out"), al_sym("fd"))
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
      ),
      sexp(al_sym("ret"), al_sym("out"))
    )
  ));
}

/// Emit strict listener cancellation and retirement. Only terminal CQEs release active tokens.
// local
[[nodiscard]] AlVal xa_acr_upb_accept_close_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_close",
      sexp(sexp(al_sym("h"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_accept_ok")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_upb_accept_kind", al_sym("h")),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_reactor_lock_home", al_sym("fd"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_upb_accept_ring_locked", al_sym("sb"))
            ),
            sexp(
              al_sym("a"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                int64_t{0},
                sexp(al_sym("call"), "rt_acr_upb_accept_state", al_sym("r"), al_sym("fd"))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("a"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bits"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32})
              ),
              sexp(
                al_sym("id"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("id"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bits"), int64_t{1}), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_upb_accept_drop_locked",
                  al_sym("sb"),
                  al_sym("r"),
                  al_sym("a")
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{32},
              sexp(al_sym("or"), al_sym("bits"), int64_t{2})
            ),
            sexp(al_sym("call-void"), "rt_acr_upb_accept_clear_locked", al_sym("r"), al_sym("a")),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("bits"), int64_t{16}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4152},
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4152}
                    ),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("call"), "rt_acr_uring_cancel_token_locked", al_sym("r"), al_sym("id"))
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb"))
        ),
        sexp(
          al_sym("call-void"),
          "rt_acr_uring_close_sync",
          al_sym("sb"),
          int64_t{0},
          int64_t{1}
        ),
        sexp(al_sym("tailcall"), "rt_acr_upb_accept_await", al_sym("sb"), al_sym("fd"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_await",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cw"),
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
            al_sym("ts"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{16}))
          ),
          sexp(al_sym("tries"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ts")),
          int64_t{8},
          int64_t{20000}
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_upb_accept_ring_locked", al_sym("sb"))
              ),
              sexp(
                al_sym("a"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("call"), "rt_acr_upb_accept_state", al_sym("r"), al_sym("fd"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("a"), int64_t{0}),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("a"), int64_t{0}),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_upb_accept_drop_locked",
                    al_sym("sb"),
                    al_sym("r"),
                    al_sym("a")
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("tries"), int64_t{64}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("shutdown"), al_sym("fd"), int64_t{2}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("a")),
                  int64_t{32},
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb")),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
                sexp(al_sym("ret"), int64_t{1})
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("tries"), int64_t{15}), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cw"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_acr_reactor_poll_shard",
              al_sym("cw"),
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tries"), int64_t{8}),
            sexp(al_sym("sys-void"), al_sym("nanosleep"), al_sym("ts"), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("tries"), sexp(al_sym("+"), al_sym("tries"), int64_t{1}))
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_retire_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4104}
            )
          ),
          sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("a"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("wake"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tailp"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
            ),
            sexp(
              al_sym("headp"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{56})
            )
          ),
          sexp(
            al_sym("store-rel"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("tailp")),
            int64_t{0},
            sexp(
              al_sym("load-acq"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("headp")),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("a"), int64_t{0}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("fd"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{16})
                ),
                sexp(
                  al_sym("id"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24})
                ),
                sexp(
                  al_sym("tail"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("headp")),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("id"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
                      int64_t{1}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_uring_sqe",
                    al_sym("r"),
                    al_sym("tail"),
                    int64_t{14},
                    int64_t{-1},
                    al_sym("id"),
                    sexp(al_sym("xor"), al_sym("id"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("tailp")),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("tail"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("wake"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_upb_accept_retire_cancel_locked",
                      al_sym("sb"),
                      al_sym("r"),
                      al_sym("wake")
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("tailp")),
                    int64_t{0},
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), al_sym("headp")),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("w"), al_sym("i64")), sexp(al_sym("_taken"), al_sym("i64"))),
                sexp(
                  al_sym("call"),
                  "rt_acr_upb_accept_deliver_locked",
                  al_sym("sb"),
                  al_sym("fd"),
                  int64_t{-1000},
                  int64_t{1},
                  al_sym("wake")
                ),
                sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("a"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("wake"),
          sexp(
            al_sym("call"),
            "rt_acr_upb_accept_drain_locked",
            al_sym("sb"),
            al_sym("r"),
            al_sym("wake"),
            int64_t{6}
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4104}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("call-void"),
            "rt_acr_upb_accept_save_locked",
            al_sym("sb"),
            al_sym("r"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4104}
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_save_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("h"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{56})
          ),
          sexp(
            al_sym("lk"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_tcp_fd_lock_ptr", al_sym("h"))
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ep"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_tcp_fd_slot_locked", al_sym("h"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("ep"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{24}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_upb_accept_detach_locked", al_sym("r"), al_sym("a")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("old"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{32})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("old"), int64_t{0}),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{32},
                    al_sym("a")
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("fd"),
                          al_sym("i64"),
                          sexp(al_sym("call"), "rt_acr_upb_accept_pop_locked", al_sym("r"), al_sym("a"))
                        )
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
                        sexp(
                          al_sym("call-void"),
                          "rt_acr_upb_accept_push_locked",
                          int64_t{0},
                          al_sym("old"),
                          al_sym("fd")
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("fd"),
                          sexp(al_sym("call"), "rt_acr_upb_accept_pop_locked", al_sym("r"), al_sym("a"))
                        )
                      )
                    ),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("a"), int64_t{266240})
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
              sexp(al_sym("ret"))
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("call-void"),
          "rt_acr_upb_accept_drop_locked",
          al_sym("sb"),
          al_sym("r"),
          al_sym("a")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_retire_cancel_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r")),
            int64_t{0}
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_uring_enter",
                  al_sym("r"),
                  int64_t{1},
                  int64_t{0},
                  int64_t{1},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("wake"),
              sexp(
                al_sym("call"),
                "rt_acr_upb_accept_drain_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("wake"),
                int64_t{2}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-16}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-11})
              ),
              sexp(al_sym("break"))
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_accept_drain_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64")),
        sexp(al_sym("mask"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
              int64_t{0}
            ),
            sexp(
              al_sym("set!"),
              al_sym("wake"),
              sexp(
                al_sym("call"),
                "rt_acr_uring_harvest_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("wake")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("call"), "rt_acr_uring_needs_enter", al_sym("r")),
                al_sym("mask")
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), al_sym("wake"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_acr_uring_enter",
                  al_sym("r"),
                  int64_t{0},
                  int64_t{0},
                  int64_t{1},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-4}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-16}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-11})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("wake"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_uring_harvest_locked",
                      al_sym("sb"),
                      al_sym("r"),
                      al_sym("wake")
                    )
                  )
                ),
                sexp(al_sym("ret"), al_sym("wake"))
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    )
  );
}

/// Emit ordinary SEND/RECV SQE staging without touching SEND_ZC ownership or test state.
/// The zero-copy variant shares the same SQ layout but publishes an independent slab.
// local
[[nodiscard]] AlVal xa_acr_upb_put_sqe_form(auto zc) {
  return al_quasiquote(sexp(
    al_sym("routine"),
    al_unquote((al_truthy(zc) ? "rt_acr_upb_put_zc_sqe" : "rt_acr_upb_put_sqe")),
    sexp(
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("id"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("ms"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(
          al_sym(">="),
          sexp(al_sym("call"), "rt_acr_uring_pending", al_sym("r")),
          sexp(al_sym("call"), "rt_acr_uring_batch_limit", al_sym("r"))
        ),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_uring_flush_locked", al_sym("r")),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("st"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{64})
          )
        ),
        sexp(
          al_sym("tail"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), al_sym("st"), int64_t{0})
          )
        ),
        sexp(
          al_sym("slot"),
          al_sym("i64"),
          sexp(
            al_sym("and"),
            al_sym("tail"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{80})
          )
        ),
        sexp(
          al_sym("p"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{24}),
              sexp(al_sym("shl"), al_sym("slot"), int64_t{6})
            )
          )
        )
      ),
      al_unquote_splice(al_if(al_truthy(zc), [&]() { return sexp(sexp(al_sym("call-void"), "rt_acr_zc_publish", al_sym("r"), al_sym("id"), al_sym("w"))); }, [&]() { return nullptr; })),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("p"),
        int64_t{0},
        sexp(
          al_sym("or"),
          al_unquote([&]() -> AlVal {
            if (al_truthy(zc)) {
              return int64_t{524335};
            } else {
              return sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ms"), int64_t{0}),
                int64_t{204827},
                int64_t{26}
              );
            }
          }()),
          sexp(
            al_sym("shl"),
            sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1}),
            int64_t{32}
          )
        )
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{8}, int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("p"),
        int64_t{16},
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ms"), int64_t{0}),
          int64_t{0},
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        al_sym("p"),
        int64_t{24},
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("ms"), int64_t{0}),
          int64_t{0},
          sexp(
            al_sym("or"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{192}),
            sexp(al_sym("shl"), int64_t{16384}, int64_t{32})
          )
        )
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{32}, al_sym("id")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{40}, al_sym("ms")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{48}, int64_t{0}),
      sexp(al_sym("store"), al_sym("i64"), al_sym("p"), int64_t{56}, int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i32"),
        sexp(
          al_sym("i64->ptr"),
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{72}),
            sexp(al_sym("shl"), al_sym("slot"), int64_t{2})
          )
        ),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("slot"))
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i32"),
        al_sym("st"),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("tail"), int64_t{1}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("ms"), int64_t{0}),
              int64_t{320},
              int64_t{328}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          al_sym("off"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              al_sym("off")
            ),
            int64_t{1}
          )
        )
      ),
      al_unquote_splice([&]() -> AlVal {
        if (al_truthy(zc)) {
          return sexp(
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4320}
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
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4320}
                    ),
                    int64_t{3}
                  ),
                  sexp(al_sym("call"), "rt_acr_uring_flush_locked", al_sym("r"))
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216},
                  int64_t{1}
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          );
        } else {
          return nullptr;
        }
      }()),
      sexp(al_sym("ret"), int64_t{1})
    )
  ));
}

/// Return the SQE and stash routines, including the forget hook for a closing fd.
// local
[[nodiscard]] AlVal xa_acr_upb_stash_routines() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_sqe_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("kind"), al_sym("i64"), sexp(al_sym("shr"), al_sym("id"), int64_t{60}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{6}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_upb_ent",
                      al_sym("r"),
                      sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1})
                    )
                  ),
                  int64_t{0}
                ),
                al_sym("id")
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{192},
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{192}),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_acr_upb_put_sqe",
              al_sym("r"),
              al_sym("id"),
              al_sym("w"),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{4}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{65536}),
            sexp(al_sym("tailcall"), "rt_acr_upb_accept_sqe_locked", al_sym("r"), al_sym("id")),
            sexp(
              al_sym("tailcall"),
              "rt_acr_upb_put_sqe",
              al_sym("r"),
              al_sym("id"),
              al_sym("w"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_acr_udp_stage", al_sym("r"), al_sym("id"))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_acr_upb_put_zc_sqe",
          al_sym("r"),
          al_sym("id"),
          al_sym("w"),
          int64_t{0}
        )
      )
    ),
    al_unquote(xa_acr_upb_put_sqe_form(nullptr)),
    al_unquote(xa_acr_upb_put_sqe_form(true)),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_push_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("e"), al_sym("i64")),
        sexp(al_sym("bid"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("meta"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4064}
              ),
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("meta"), sexp(al_sym("shl"), al_sym("bid"), int64_t{3}))
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{12})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("m")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("m")),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("n"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tail"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                al_sym("meta"),
                sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("tail"), int64_t{1}), int64_t{3})
              )
            ),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("bid"), int64_t{1}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("e")),
            int64_t{8},
            sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("bid"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("bid"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_take_locked",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("e"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("max"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("got"), al_sym("i64"), int64_t{0}),
          sexp(
            al_sym("meta"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4064}
              ),
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4072}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("got"), al_sym("max")),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8}),
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bid"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8})
                  ),
                  int64_t{1}
                )
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("meta"), sexp(al_sym("shl"), al_sym("bid"), int64_t{3}))
              ),
              sexp(
                al_sym("off"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16})
              ),
              sexp(
                al_sym("left"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{4})
                  ),
                  al_sym("off")
                )
              ),
              sexp(
                al_sym("k"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("left"), sexp(al_sym("-"), al_sym("max"), al_sym("got"))),
                  sexp(al_sym("-"), al_sym("max"), al_sym("got")),
                  al_sym("left")
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("k"), int64_t{0}),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("got"))),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("bid"), int64_t{12})),
                    al_sym("off")
                  )
                ),
                al_sym("k")
              )
            ),
            sexp(al_sym("set!"), al_sym("got"), sexp(al_sym("+"), al_sym("got"), al_sym("k"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("k"), al_sym("left")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), al_sym("e")),
                  int64_t{8},
                  sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("m")), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8}),
                    sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("e")),
                    int64_t{12},
                    sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("e")),
                  int64_t{16},
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_acr_upb_recycle_locked", al_sym("r"), al_sym("bid"))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("e")),
                int64_t{16},
                sexp(al_sym("+"), al_sym("off"), al_sym("k"))
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("got"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_forget_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064}
            ),
            int64_t{0}
          ),
          sexp(al_sym("u>="), al_sym("fd"), int64_t{65536})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
          ),
          sexp(
            al_sym("id"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0})
          ),
          sexp(
            al_sym("meta"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4064}
              ),
              int64_t{4096}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8}),
            sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("bid"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8})
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("e")),
              int64_t{8},
              sexp(
                al_sym("load"),
                al_sym("i32"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("meta"), sexp(al_sym("shl"), al_sym("bid"), int64_t{3}))
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_upb_recycle_locked", al_sym("r"), al_sym("bid"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{16},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{24},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("id"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{208},
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{208}),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{360},
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{360}),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_uring_cancel_token_locked", al_sym("r"), al_sym("id")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{2})
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), int64_t{1})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{248},
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{248}),
                int64_t{1}
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  ));
}

/// Return the direct single-reader CQE->waiter fast-delivery form for rt_acr_upb_ms_cqe_locked.
// local
[[nodiscard]] AlVal xa_acr_upb_ms_cqe_fast_form() {
  return sexp(al_sym("if"), sexp(
    al_sym("and"),
    sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
    sexp(al_sym(">"), al_sym("res"), int64_t{0}),
    sexp(
      al_sym("=="),
      sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8}),
      sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("fdst"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_fdst")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("slot"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("fdst"), int64_t{0}),
          sexp(al_sym("+"), al_sym("fdst"), sexp(al_sym("shl"), al_sym("fd"), int64_t{6})),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("w"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("slot"), int64_t{0}),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("slot")),
            int64_t{8}
          ),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("w"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
          int64_t{4}
        ),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{120}),
          int64_t{0}
        ),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{88}),
          int64_t{0}
        ),
        sexp(
          al_sym("<="),
          al_sym("res"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{192})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4072}
            )
          ),
          sexp(
            al_sym("ring"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064}
            )
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4080}
            )
          ),
          sexp(
            al_sym("re"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("ring"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("and"),
                  al_sym("tail"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{376}),
                    int64_t{1}
                  )
                ),
                int64_t{4}
              )
            )
          ),
          sexp(
            al_sym("nxt"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
          ),
          sexp(
            al_sym("prv"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{8})
          ),
          sexp(
            al_sym("rem"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{32}),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184})
          ),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("bid"), int64_t{12}))
          ),
          al_sym("res")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("re")),
          int64_t{0},
          sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("bid"), int64_t{12}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("re")),
          int64_t{8},
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{4096})
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          sexp(al_sym("i64->ptr"), al_sym("re")),
          int64_t{12},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("bid"))
        ),
        sexp(
          al_sym("set!"),
          al_sym("tail"),
          sexp(al_sym("and"), sexp(al_sym("+"), al_sym("tail"), int64_t{1}), int64_t{65535})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4080},
          al_sym("tail")
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i16"),
          sexp(al_sym("i64->ptr"), al_sym("ring")),
          int64_t{14},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("tail"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{344},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{344}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("e")),
            int64_t{0},
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{272},
          int64_t{1}
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{200},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{200}),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("prv"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("prv")),
            int64_t{0},
            al_sym("nxt")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sb")),
            int64_t{24},
            al_sym("nxt")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("nxt"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("nxt")),
            int64_t{8},
            al_sym("prv")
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
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{8},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{120},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{128},
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{280}),
            al_sym("w")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{280},
            al_sym("nxt")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rem"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{80},
              int64_t{0}
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sb")),
              int64_t{40},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{32},
          al_sym("rem")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{48},
          al_sym("res")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{0},
          al_sym("wake0")
        ),
        sexp(al_sym("ret"), al_sym("w"))
      )
    )
  ));
}

/// Return the completion-side routines: multishot RECV and SEND CQE delivery, SEND
/// cancellation and ring teardown. Each keeps kernel-visible memory reserved until it is safe.
// local
[[nodiscard]] AlVal xa_acr_upb_cqe_routines() {
  return al_quasiquote(sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_dirty_mark_locked",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16}),
              int64_t{-4294967296LL}
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tail"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4216}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tail"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4208},
              sexp(al_sym("+"), al_sym("fd"), int64_t{1})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("te"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_upb_ent",
                    al_sym("r"),
                    sexp(al_sym("-"), al_sym("tail"), int64_t{1})
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("te")),
                int64_t{16},
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("te")), int64_t{16}),
                    int64_t{4294967295LL}
                  ),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("fd"), int64_t{2}), int64_t{32})
                )
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4216},
            sexp(al_sym("+"), al_sym("fd"), int64_t{1})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("e")),
            int64_t{16},
            sexp(
              al_sym("or"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16}),
                int64_t{4294967295LL}
              ),
              sexp(al_sym("shl"), int64_t{1}, int64_t{32})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_ms_cqe_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1})
          ),
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
          ),
          sexp(
            al_sym("bid"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("flags"), int64_t{16}), int64_t{65535})
          ),
          sexp(
            al_sym("buf"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{1}), int64_t{0}),
                sexp(al_sym("!="), al_sym("res"), int64_t{-105}),
                sexp(
                  al_sym("u<"),
                  al_sym("bid"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{376})
                )
              ),
              int64_t{1},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{336},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{336}),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
            al_sym("id")
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
              sexp(al_sym("call-void"), "rt_acr_upb_recycle_locked", al_sym("r"), al_sym("bid"))
            ),
            sexp(al_sym("ret"), al_sym("wake0"))
          )
        ),
        al_unquote(xa_acr_upb_ms_cqe_fast_form()),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("res"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_acr_upb_push_locked",
              al_sym("r"),
              al_sym("e"),
              al_sym("bid"),
              al_sym("res")
            ),
            sexp(al_sym("call-void"), "rt_acr_upb_recycle_locked", al_sym("r"), al_sym("bid"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("e")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("res"), int64_t{-105}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{352},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{352}),
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("res"), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("res"), int64_t{0}),
                  sexp(al_sym("!="), al_sym("res"), int64_t{-105}),
                  sexp(al_sym("!="), al_sym("res"), int64_t{-125})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("e")),
                int64_t{24},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("res"), int64_t{0}),
                  int64_t{1},
                  al_sym("res")
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("res"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{272},
            int64_t{1}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{200},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{200}),
              int64_t{1}
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_upb_dirty_mark_locked", al_sym("r"), al_sym("fd")),
        sexp(al_sym("ret"), al_sym("wake0"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_deliver_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("e"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
          ),
          sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{16},
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16}),
            int64_t{4294967295LL}
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("c0"), al_sym("i64")), sexp(al_sym("noff"), al_sym("i64"))),
          sexp(
            al_sym("call"),
            "rt_acr_reactor_fd_iter",
            sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
            al_sym("fd")
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("w"), al_sym("i64"), al_sym("c0"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("!="), al_sym("w"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("noff"))),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                    int64_t{4}
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("rc"),
                        al_sym("i64"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_upb_take_locked",
                          al_sym("r"),
                          al_sym("e"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184}),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{192})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("end"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24})
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("e")),
                          int64_t{24},
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("rc"),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("end"), int64_t{1}),
                            int64_t{-2000},
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("end"), int64_t{0}),
                              al_sym("end"),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("=="),
                                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
                                  int64_t{0}
                                ),
                                int64_t{-105},
                                int64_t{0}
                              )
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                      sexp(al_sym("ret"), al_sym("wake"))
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_acr_reactor_unlink_locked",
                      sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
                      al_sym("w")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("w")),
                      int64_t{48},
                      al_sym("rc")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("w")),
                      int64_t{0},
                      al_sym("wake")
                    ),
                    sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("w"), al_sym("n"))
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_flush_dirty_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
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
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4064}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), al_sym("wake0"))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4208}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("cur"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4208}
                )
              ),
              sexp(al_sym("fd"), al_sym("i64"), sexp(al_sym("-"), al_sym("cur"), int64_t{1})),
              sexp(
                al_sym("e"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
              ),
              sexp(
                al_sym("code"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16}),
                    int64_t{32}
                  ),
                  int64_t{4294967295LL}
                )
              ),
              sexp(
                al_sym("next"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("code"), int64_t{1}),
                  int64_t{0},
                  sexp(al_sym("-"), al_sym("code"), int64_t{1})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("e")),
              int64_t{16},
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16}),
                int64_t{4294967295LL}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4208},
              al_sym("next")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("next"), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4216},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("wake"),
              sexp(
                al_sym("call"),
                "rt_acr_upb_deliver_locked",
                al_sym("sb"),
                al_sym("r"),
                al_sym("fd"),
                al_sym("wake")
              )
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_find_locked",
      sexp(
        sexp(al_sym("whd"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("c0"), al_sym("i64")), sexp(al_sym("noff"), al_sym("i64"))),
        sexp(al_sym("call"), "rt_acr_reactor_fd_iter", al_sym("whd"), al_sym("fd")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("w"), al_sym("i64"), al_sym("c0"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104}),
                  al_sym("id")
                ),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                  int64_t{3}
                )
              ),
              sexp(al_sym("ret"), al_sym("w"))
            ),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("noff"))),
                int64_t{0}
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("+"), al_sym("r"), int64_t{4088}))),
        sexp(
          al_sym("while"),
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
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w"),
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
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104}),
                al_sym("id")
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("slot")),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
                ),
                sexp(al_sym("ret"), sexp(al_sym("-"), int64_t{0}, al_sym("w")))
              )
            ),
            sexp(al_sym("set!"), al_sym("slot"), al_sym("w"))
          )
        )
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_cqe_locked",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("kind"), al_sym("i64"), sexp(al_sym("shr"), al_sym("id"), int64_t{60})),
          sexp(al_sym("rc"), al_sym("i64"), al_sym("res"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{6}),
          sexp(
            al_sym("tailcall"),
            "rt_acr_upb_ms_cqe_locked",
            al_sym("sb"),
            al_sym("r"),
            al_sym("id"),
            al_sym("res"),
            al_sym("flags"),
            al_sym("wake0")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{4}),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{65536}),
            sexp(
              al_sym("tailcall"),
              "rt_acr_upb_accept_cqe_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("id"),
              al_sym("res"),
              al_sym("flags"),
              al_sym("wake0")
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{5}),
            sexp(
              al_sym("tailcall"),
              "rt_acr_udp_cqe",
              al_sym("sb"),
              al_sym("r"),
              al_sym("id"),
              al_sym("res"),
              al_sym("flags"),
              al_sym("wake0")
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("rc"),
                sexp(
                  al_sym("call"),
                  "rt_acr_zc_cqe",
                  al_sym("r"),
                  al_sym("id"),
                  al_sym("res"),
                  al_sym("flags")
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{8}), int64_t{0}),
                sexp(al_sym("ret"), al_sym("wake0"))
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{368},
          sexp(
            al_sym("-"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{368}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
            sexp(
              al_sym("w0"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_upb_find_locked",
                al_sym("whd"),
                al_sym("r"),
                sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1}),
                al_sym("id")
              )
            ),
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("w0"), int64_t{0}),
                sexp(al_sym("-"), int64_t{0}, al_sym("w0")),
                al_sym("w0")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("w"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("wake0"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("w0"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("w"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{48},
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("w0"), int64_t{0}),
                sexp(al_sym("<="), al_sym("rc"), int64_t{0})
              ),
              int64_t{-125},
              al_sym("rc")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{176},
            al_sym("flags")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{0},
            al_sym("wake0")
          ),
          sexp(al_sym("ret"), al_sym("w"))
        )
      )
    )
  ));
}

/// Return the cancellation and teardown routines: reserved-waiter cancellation (oneshot ADDs and SEND
/// ops), ring retirement, and the test counters. None releases memory the kernel may still touch.
// local
[[nodiscard]] AlVal xa_acr_upb_cancel_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_uring_cancel_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("res"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
        int64_t{3}
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("call-void"),
          "rt_acr_upb_cancel_locked",
          al_sym("sb"),
          al_sym("w"),
          al_sym("res")
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("id"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{48},
        al_sym("res")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{104},
        sexp(al_sym("xor"), al_sym("id"), int64_t{-1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("id"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{40})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{72},
            int64_t{7}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{144})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{144},
            al_sym("w")
          ),
          sexp(al_sym("call-void"), "rt_acr_uring_queue_locked", al_sym("sb"), al_sym("w"))
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_cancel_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("res"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("r"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
        )
      ),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("r"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{160},
        int64_t{1}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{168},
        al_sym("res")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{0},
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4088}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{4088},
        al_sym("w")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{360},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{360}),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("call"),
        "rt_acr_uring_cancel_token_locked",
        al_sym("r"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_retire_locked",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("wake0"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("r")),
      int64_t{4304},
      int64_t{1}
    ),
    sexp(al_sym("call-void"), "rt_acr_p3_discard_sq", al_sym("r")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("wake1"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_acr_upb_accept_retire_locked",
            al_sym("sb"),
            al_sym("r"),
            al_sym("wake0")
          )
        )
      ),
      sexp(
        al_sym("set!"),
        al_sym("wake1"),
        sexp(al_sym("call"), "rt_acr_p3_retire", al_sym("sb"), al_sym("r"), al_sym("wake1"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("whd"), al_sym("i64"), sexp(al_sym("+"), al_sym("sb"), int64_t{24})),
          sexp(
            al_sym("wake"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_uring_harvest_locked",
              al_sym("sb"),
              al_sym("r"),
              al_sym("wake1")
            )
          ),
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("whd")), int64_t{0})
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                int64_t{3}
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("e"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_upb_ent",
                      al_sym("r"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("kind"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112})
                  ),
                  sexp(
                    al_sym("got"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("kind"), int64_t{4}),
                      int64_t{0},
                      sexp(
                        al_sym("call"),
                        "rt_acr_upb_take_locked",
                        al_sym("r"),
                        al_sym("e"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184}),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{192})
                      )
                    )
                  ),
                  sexp(
                    al_sym("end"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym(">"), al_sym("got"), int64_t{0}),
                        sexp(al_sym("!="), al_sym("kind"), int64_t{4})
                      ),
                      int64_t{0},
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("end"), int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("e")),
                    int64_t{24},
                    int64_t{0}
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_reactor_unlink_locked", al_sym("whd"), al_sym("w")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{48},
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("=="), al_sym("kind"), int64_t{3}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{152}),
                        int64_t{47}
                      ),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("call"),
                          "rt_acr_zc_owned_p",
                          al_sym("r"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104})
                        ),
                        int64_t{0}
                      )
                    ),
                    int64_t{-5},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("got"), int64_t{0}),
                      al_sym("got"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("end"), int64_t{1}),
                        int64_t{-2000},
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("end"), int64_t{0}),
                          al_sym("end"),
                          int64_t{-1000}
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{0},
                  al_sym("wake")
                ),
                sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
              )
            ),
            sexp(al_sym("set!"), al_sym("w"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("w"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4088}
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("w"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{48},
              int64_t{-125}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("w")),
              int64_t{0},
              al_sym("wake")
            ),
            sexp(al_sym("set!"), al_sym("wake"), al_sym("w")),
            sexp(al_sym("set!"), al_sym("w"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4088},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{368},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_acr_upb_spill_all_locked", al_sym("r")),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_test_stat",
    sexp(sexp(al_sym("which"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("which"), int64_t{16}),
      sexp(al_sym("tailcall"), "rt_acr_uring_test_stat", al_sym("which"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("which"), int64_t{25}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_pbuf_on")),
            int64_t{0}
          ),
          int64_t{65535}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("which"), int64_t{36}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_accept_ok")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("which"), int64_t{40}),
      sexp(al_sym("tailcall"), "rt_acr_upb_stg_cached")
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("which"), int64_t{41}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_upb_stg_miss")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("which"), int64_t{42}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_msg_cnt")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">="), al_sym("which"), int64_t{43}),
          sexp(al_sym("<="), al_sym("which"), int64_t{52})
        ),
        sexp(al_sym("=="), al_sym("which"), int64_t{55}),
        sexp(al_sym("=="), al_sym("which"), int64_t{56})
      ),
      sexp(al_sym("tailcall"), "rt_acr_p3_stat_read", al_sym("which"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("u>"), al_sym("which"), int64_t{58}),
        sexp(
          al_sym("and"),
          sexp(al_sym("u>"), al_sym("which"), int64_t{39}),
          sexp(al_sym("u<"), al_sym("which"), int64_t{53})
        ),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_inited")),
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
        sexp(
          al_sym("ws"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_wshards")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("nw"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_reactor_nwshards")),
            int64_t{0}
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("n"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("ws"), int64_t{0}),
          sexp(al_sym("<"), al_sym("i"), al_sym("nw"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sb"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("ws"), sexp(al_sym("shl"), al_sym("i"), int64_t{7}))
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_lock", al_sym("sb")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("r"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("which"), int64_t{54}),
                  sexp(al_sym("=="), al_sym("which"), int64_t{57}),
                  sexp(al_sym("=="), al_sym("which"), int64_t{58})
                ),
                sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                sexp(
                  al_sym(">"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160}),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4320},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("which"), int64_t{54}),
                    int64_t{1},
                    sexp(al_sym("-"), al_sym("which"), int64_t{55})
                  )
                ),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("which"), int64_t{26}),
                  sexp(al_sym("=="), al_sym("which"), int64_t{53})
                ),
                sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                sexp(
                  al_sym(">"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160}),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("which"), int64_t{53}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{4312},
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216},
                  int64_t{1}
                ),
                sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb")),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("which"), int64_t{26}),
                sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{4064}
                  ),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("n"),
                sexp(
                  al_sym("+"),
                  al_sym("n"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("which"), int64_t{16}),
                    int64_t{1},
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      sexp(
                        al_sym("+"),
                        int64_t{320},
                        sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("which"), int64_t{17}), int64_t{3})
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
                sexp(al_sym(">="), al_sym("which"), int64_t{27}),
                sexp(al_sym("<"), al_sym("which"), int64_t{40}),
                sexp(al_sym("!="), al_sym("r"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("which"), int64_t{37}),
                  sexp(al_sym("=="), al_sym("which"), int64_t{39})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("r")),
                    int64_t{4232},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("which"), int64_t{39}),
                      int64_t{2},
                      int64_t{1}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n"),
                  sexp(
                    al_sym("+"),
                    al_sym("n"),
                    sexp(al_sym("call"), "rt_acr_upb_accept_stat_locked", al_sym("r"), al_sym("which"))
                  )
                )
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb"))
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(al_sym("ret"), al_sym("n"))
    )
  ));
}

/// Return the actor-side routing routines that acquire and enable the home ring.
// local
[[nodiscard]] AlVal xa_acr_upb_begin_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_begin",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_acr_upb_begin_mode", al_sym("fd"), int64_t{1})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_begin_mode",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("persist"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("fd"), int64_t{65536}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(al_sym("call-void"), "rt_acr_reactor_ensure"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sb"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_reactor_lock_route", al_sym("fd"), al_sym("persist"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("call"), "rt_acr_upb_pinned", al_sym("sb"), al_sym("fd")),
                int64_t{0}
              ),
              sexp(al_sym("ret"), al_sym("sb"))
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("r"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("r"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{232}),
                int64_t{0}
              ),
              sexp(
                al_sym(">="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{160}),
                int64_t{0}
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{240}),
                  int64_t{8192}
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("call"), "rt_acr_uring_enable_locked", al_sym("r"))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("r"), int64_t{0}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{216}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{232}),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{240}),
                  int64_t{8192}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("r"), int64_t{0}),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_acr_upb_pinned", al_sym("sb"), al_sym("fd")),
                    int64_t{0}
                  )
                ),
                sexp(al_sym("ret"), al_sym("sb"))
              ),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{376}),
              int64_t{0}
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_upb_setup", al_sym("r")))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{376},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("n"), int64_t{0}),
                  int64_t{-1},
                  al_sym("n")
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{376}),
              int64_t{0}
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("or"), al_sym("sb"), int64_t{1}))
        )
      )
    )
  );
}

/// Return the actor-side parking, token allocation, stream check and waiter fill routines.
// local
[[nodiscard]] AlVal xa_acr_upb_op_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_upb_park",
    sexp(
      sexp(al_sym("sb"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("subtype"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("tailcall"),
      "rt_acr_upb_park_wk",
      al_sym("sb"),
      al_sym("w"),
      al_sym("subtype"),
      int64_t{0}
    )
  ), sexp(al_sym("routine"), "rt_acr_upb_park_wk", sexp(
    sexp(al_sym("sb"), al_sym("i64")),
    sexp(al_sym("w"), al_sym("i64")),
    sexp(al_sym("subtype"), al_sym("i64")),
    sexp(al_sym("wk"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("r"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
      ),
      sexp(
        al_sym("act"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{40})
      ),
      sexp(
        al_sym("dl"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{32})
      ),
      sexp(
        al_sym("kind"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112})
      ),
      sexp(
        al_sym("op"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{3}),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("owner"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{64})
      ),
      sexp(
        al_sym("cw"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("op"), int64_t{0}),
            sexp(al_sym("!="), al_sym("owner"), int64_t{0})
          ),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{122896})
            ),
            int64_t{0}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("local"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cw"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{72}),
                int64_t{1}
              ),
              al_sym("owner")
            )
          ),
          int64_t{1},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("defer_rel"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("local"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("kind"), int64_t{4}),
              sexp(al_sym("=="), al_sym("kind"), int64_t{6})
            ),
            sexp(
              al_sym(">="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{144}),
              int64_t{50000000}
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
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{8}),
          sexp(
            al_sym("call-void"),
            "rt_acr_udp_wait_cancelled",
            al_sym("sb"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
        sexp(al_sym("ret"), int64_t{-4})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("call"),
          "rt_acr_tcp_fd_live_p",
          sexp(
            al_sym("-"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{64}),
            int64_t{1}
          )
        ),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{8}),
          sexp(
            al_sym("call-void"),
            "rt_acr_udp_wait_cancelled",
            al_sym("sb"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
        sexp(al_sym("ret"), int64_t{-9})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("defer_rel"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("set!"), al_sym("dl"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{32},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{48},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{56},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{72},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{80},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{88},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{104},
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("w")),
      int64_t{160},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("op"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("tok"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_upb_token_locked",
              al_sym("r"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16}),
              al_sym("subtype")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tok"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
            sexp(al_sym("ret"), int64_t{-1000})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{104},
          al_sym("tok")
        )
      )
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("act")),
      int64_t{216},
      int64_t{0}
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("dl"), int64_t{0}),
        sexp(
          al_sym("<"),
          sexp(al_sym("call"), "rt_acr_reactor_heap_push", al_sym("sb"), al_sym("w")),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("kind"), int64_t{8}),
          sexp(
            al_sym("call-void"),
            "rt_acr_udp_wait_cancelled",
            al_sym("sb"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
        sexp(al_sym("ret"), int64_t{-12})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("op"), int64_t{0}),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_acr_uring_enqueue_locked",
            al_sym("r"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{104}),
            al_sym("w")
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_acr_reactor_heap_remove", al_sym("sb"), al_sym("w")),
        sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
        sexp(al_sym("ret"), int64_t{-1000})
      )
    ),
    sexp(
      al_sym("call-void"),
      "rt_acr_reactor_link_locked",
      sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
      al_sym("w")
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("op"), int64_t{0}),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{368},
        sexp(
          al_sym("+"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{368}),
          int64_t{1}
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("defer_rel"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sbf"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{80})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sbf"), int64_t{2}), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("stc"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cw")), int64_t{48})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                    int64_t{0}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ln"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{126464})),
                        int64_t{0}
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("stc"), int64_t{127512})),
                    int64_t{0},
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("ln"), int64_t{0}),
                      al_sym("ln"),
                      int64_t{1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("store-rel"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sb")),
                int64_t{80},
                sexp(al_sym("or"), al_sym("sbf"), int64_t{2})
              )
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sb")),
          int64_t{0},
          int64_t{0}
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_reactor_publish_wait",
        al_sym("sb"),
        al_sym("owner"),
        al_sym("dl"),
        int64_t{2}
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("wk"), int64_t{0}),
      sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wk"))
    ),
    sexp(al_sym("call-void"), "rt_acr_park_wait_io", al_sym("act")),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("load-acq"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{56}
        ),
        int64_t{0}
      ),
      sexp(al_sym("call-void"), "rt_acr_park_wait_io", al_sym("act"))
    ),
    sexp(
      al_sym("ret"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{48})
    )
  )), sexp(
    al_sym("routine"),
    "rt_acr_upb_token_locked",
    sexp(
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("kind"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("gen"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{128}),
            int64_t{1}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("gen"), int64_t{8796093022208LL}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store-rel"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216},
            int64_t{1}
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{128},
        al_sym("gen")
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("or"),
            sexp(al_sym("shl"), sexp(al_sym("+"), int64_t{4}, al_sym("kind")), int64_t{60}),
            sexp(al_sym("shl"), al_sym("gen"), int64_t{17})
          ),
          sexp(al_sym("+"), al_sym("fd"), int64_t{1})
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_stream_p",
    sexp(sexp(al_sym("th"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("tbl"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("tbl"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("tbl"),
                    sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
                  )
                ),
                int64_t{24}
              ),
              int64_t{1}
            )
          ),
          int64_t{1},
          int64_t{0}
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_fill",
    sexp(
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("op"), al_sym("i64")),
      sexp(al_sym("rel"), al_sym("i64")),
      sexp(al_sym("dl"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor"))),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{16},
        al_sym("fd")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{24},
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{27}),
          int64_t{1},
          int64_t{4}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{32},
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("rel"), int64_t{0}),
          int64_t{1},
          al_sym("dl")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{40},
        al_sym("act")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{64},
        sexp(al_sym("+"), al_sym("th"), int64_t{1})
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{112},
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("op"), int64_t{27}),
          int64_t{4},
          int64_t{3}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{144},
        al_sym("rel")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{152},
        al_sym("op")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{168},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{176},
        int64_t{0}
      )
    )
  ));
}

/// Return the read routines: stash drain or RECV arm and park under the home shard lock, and the
/// rt_acr_tcp_read hook that turns the result into an Alien string or hands over to epoll.
// local
[[nodiscard]] AlVal xa_acr_upb_read_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_upb_unlock_wake",
    sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("wake"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sb")),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("wake"), int64_t{0}),
      sexp(al_sym("call-void"), "rt_acr_reactor_wake_list", al_sym("wake"))
    )
  ), sexp(al_sym("routine"), "rt_acr_upb_recv_locked", sexp(
    sexp(al_sym("sb"), al_sym("i64")),
    sexp(al_sym("w"), al_sym("i64")),
    sexp(al_sym("fd"), al_sym("i64")),
    sexp(al_sym("local"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("r"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
      ),
      sexp(
        al_sym("e"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
      ),
      sexp(
        al_sym("detach"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{168})
      ),
      sexp(al_sym("wk"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("!="), al_sym("local"), int64_t{0}),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
          int64_t{0}
        ),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8}),
          sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
        ),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24}),
          int64_t{0}
        ),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{216}
          ),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_uring_needs_enter", al_sym("r")),
              int64_t{0}
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_uring_wait", al_sym("r"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("!="),
              sexp(al_sym("call"), "rt_acr_uring_cq_ready", al_sym("r")),
              int64_t{0}
            ),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{216}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("wk"),
            sexp(
              al_sym("call"),
              "rt_acr_uring_harvest_locked",
              al_sym("sb"),
              al_sym("r"),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("got"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_acr_upb_take_locked",
            al_sym("r"),
            al_sym("e"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184}),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{192})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("got"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
          sexp(al_sym("ret"), al_sym("got"))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("end"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("e")),
              int64_t{24},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("end"), int64_t{1}),
                int64_t{-2000},
                al_sym("end")
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{32}),
          int64_t{-1}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
                int64_t{0}
              ),
              int64_t{-1000},
              int64_t{-11}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("detach"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
          sexp(al_sym("ret"), int64_t{-1000})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0}),
          int64_t{0}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("tok"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("local"), int64_t{0}),
                int64_t{0},
                sexp(al_sym("call"), "rt_acr_upb_token_locked", al_sym("r"), al_sym("fd"), int64_t{2})
              )
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_reactor_fdst_ptr", al_sym("fd"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("tok"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("call"),
                  "rt_acr_uring_enqueue_locked",
                  al_sym("r"),
                  al_sym("tok"),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_acr_upb_unlock_wake", al_sym("sb"), al_sym("wk")),
              sexp(al_sym("ret"), int64_t{-1000})
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("e")),
            int64_t{0},
            al_sym("tok")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24}),
                int64_t{0}
              ),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_acr_reactor_fdwt_ptr", al_sym("fd"))),
                  int64_t{0}
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("wid"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{24})
                ),
                sexp(
                  al_sym("armed"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sp")), int64_t{48})
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_uring_unwatch_locked", al_sym("r"), al_sym("sp")),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("armed"), int64_t{0}),
                sexp(al_sym("call"), "rt_acr_uring_cancel_token_locked", al_sym("r"), al_sym("wid"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("local"), int64_t{0}),
          sexp(al_sym("!="), al_sym("detach"), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call"),
            "rt_acr_uring_cancel_token_locked",
            al_sym("r"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("local"), int64_t{0}),
            sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb"))
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_upb_park_wk",
        al_sym("sb"),
        al_sym("w"),
        int64_t{0},
        al_sym("wk")
      )
    )
  )), sexp(
    al_sym("routine"),
    "rt_acr_upb_ring_read",
    sexp(
      sexp(al_sym("sbl"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("stg"), al_sym("i64")),
      sexp(al_sym("max_b"), al_sym("i64")),
      sexp(al_sym("tmo_ms"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("rel"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
            sexp(
              al_sym("*"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{86400000}),
                int64_t{86400000},
                al_sym("tmo_ms")
              ),
              int64_t{1000000}
            ),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_upb_fill",
        al_sym("w"),
        al_sym("fd"),
        al_sym("th"),
        int64_t{27},
        al_sym("rel"),
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{184},
        al_sym("stg")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{192},
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("max_b"), int64_t{65536}),
          int64_t{65536},
          al_sym("max_b")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("tmo_ms"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{32},
          int64_t{-1}
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sbl"), int64_t{1}), int64_t{0}),
          sexp(al_sym("!="), al_sym("rel"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{144},
            int64_t{0}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("w")),
            int64_t{32},
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("now"), int64_t{0}),
              int64_t{1},
              sexp(al_sym("+"), al_sym("now"), al_sym("rel"))
            )
          )
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_upb_recv_locked",
        sexp(al_sym("and"), al_sym("sbl"), int64_t{-2}),
        al_sym("w"),
        al_sym("fd"),
        sexp(al_sym("and"), al_sym("sbl"), int64_t{1})
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_read_result",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("rc0"), al_sym("i64")),
      sexp(al_sym("stg"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("rc"), al_sym("i64"), al_sym("rc0")),
        sexp(
          al_sym("tslot"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
              int64_t{0}
            ),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-2000}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tslot")),
                int64_t{8}
              ),
              int64_t{2097152}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("set!"), al_sym("rc"), int64_t{-1})
      ),
      sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("rc"), int64_t{-2000}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "acr_d_reactor_empty"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
        sexp(al_sym("ret"), sexp(nullptr))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("stg"), al_sym("rc"))
          )
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_read_staged",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("stg"), al_sym("i64")),
      sexp(al_sym("limit"), al_sym("i64")),
      sexp(al_sym("tmo_ms"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("rc"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_acr_upb_spill_take",
            al_sym("th"),
            al_sym("stg"),
            al_sym("limit")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_acr_upb_read_result",
          al_sym("th"),
          al_sym("rc"),
          al_sym("stg")
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sbl"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_upb_begin", al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("sbl"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{208}))
              ),
              sexp(
                al_sym("tslot"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
                    int64_t{0}
                  ),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tslot")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(
                al_sym("call"),
                "rt_acr_upb_ring_read",
                al_sym("sbl"),
                al_sym("w"),
                al_sym("fd"),
                al_sym("th"),
                al_sym("stg"),
                al_sym("limit"),
                al_sym("tmo_ms")
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-1000}),
                sexp(al_sym("!="), al_sym("rc"), int64_t{-105})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_acr_upb_read_result",
                al_sym("th"),
                al_sym("rc"),
                al_sym("stg")
              )
            )
          )
        )
      ),
      sexp(
        al_sym("set!"),
        al_sym("rc"),
        sexp(
          al_sym("call"),
          "rt_acr_upb_spill_take",
          al_sym("th"),
          al_sym("stg"),
          al_sym("limit")
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
        sexp(
          al_sym("tailcall"),
          "rt_acr_upb_read_result",
          al_sym("th"),
          al_sym("rc"),
          al_sym("stg")
        )
      ),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_read_large",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("limit"), al_sym("i64")),
      sexp(al_sym("tmo_ms"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("stg"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{65536}))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("call"),
          "rt_acr_upb_read_staged",
          al_sym("th"),
          al_sym("fd"),
          al_sym("stg"),
          al_sym("limit"),
          al_sym("tmo_ms")
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_read",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("max_b"), al_sym("i64")),
      sexp(al_sym("tmo_ms"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_pbuf_on")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_upb_stream_p", al_sym("th")),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sbuf"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("max_b"), int64_t{4096}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("floor"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("stack-limit"))),
            sexp(
              al_sym("limit"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("max_b"), int64_t{65536}),
                int64_t{65536},
                al_sym("max_b")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("floor"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("sbuf"), sexp(al_sym("+"), al_sym("floor"), int64_t{98304}))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_acr_upb_read_large",
              al_sym("th"),
              al_sym("fd"),
              al_sym("limit"),
              al_sym("tmo_ms")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_upb_stg_get"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_upb_read_staged",
                      al_sym("th"),
                      al_sym("fd"),
                      al_sym("m"),
                      al_sym("limit"),
                      al_sym("tmo_ms")
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_upb_stg_put", al_sym("m")),
                sexp(al_sym("ret"), al_sym("v"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("call"),
          "rt_acr_upb_read_staged",
          al_sym("th"),
          al_sym("fd"),
          al_sym("sbuf"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("max_b"), int64_t{4096}),
            int64_t{4096},
            al_sym("max_b")
          ),
          al_sym("tmo_ms")
        )
      )
    )
  ));
}

/// Return the spill routines: a retired ring hands every undelivered stash and end to its handle's
/// slot +32 so the next read (or splice) of that handle consumes them before the socket.
// local
[[nodiscard]] AlVal xa_acr_upb_spill_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_upb_spill_all_locked",
    sexp(sexp(al_sym("r"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("tbl"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("hi0"),
          al_sym("i64"),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_hi")),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("hi"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("hi0"), int64_t{1048576}),
            int64_t{1048576},
            al_sym("hi0")
          )
        ),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("tbl"), int64_t{0}),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064}
            ),
            int64_t{0}
          )
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("ep"),
              al_sym("i64"),
              sexp(al_sym("+"), al_sym("tbl"), sexp(al_sym("shl"), al_sym("i"), int64_t{6}))
            ),
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{8}
                  ),
                  int64_t{2097151}
                ),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
              sexp(al_sym("u<"), al_sym("fd"), int64_t{65536})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("e"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_acr_upb_ent", al_sym("r"), al_sym("fd"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8}),
                    sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_upb_spill_put_locked",
                  al_sym("r"),
                  al_sym("e"),
                  al_sym("i"),
                  al_sym("fd")
                )
              )
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_spill_put_locked",
    sexp(
      sexp(al_sym("r"), al_sym("i64")),
      sexp(al_sym("e"), al_sym("i64")),
      sexp(al_sym("i"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64"))
    ),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("meta"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4064}
            ),
            int64_t{4096}
          )
        ),
        sexp(
          al_sym("bid"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{8})
          )
        ),
        sexp(
          al_sym("n"),
          al_sym("i64"),
          sexp(
            al_sym("-"),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{16})
          )
        ),
        sexp(
          al_sym("ep"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
              int64_t{0}
            ),
            sexp(al_sym("shl"), al_sym("i"), int64_t{6})
          )
        ),
        sexp(
          al_sym("lk"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_tcp_fd_lock_ptr", al_sym("i"))
        ),
        sexp(
          al_sym("end"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("e")), int64_t{24})
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("!="), al_sym("bid"), int64_t{0}),
        sexp(
          al_sym("set!"),
          al_sym("n"),
          sexp(
            al_sym("+"),
            al_sym("n"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    al_sym("meta"),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("bid"), int64_t{1}), int64_t{3})
                  )
                ),
                int64_t{4}
              )
            )
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("bid"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i32"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  al_sym("meta"),
                  sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("bid"), int64_t{1}), int64_t{3})
                )
              ),
              int64_t{0}
            )
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{8}),
              int64_t{2097151}
            ),
            sexp(al_sym("+"), al_sym("fd"), int64_t{1})
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{24}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("old"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{32})
          ),
          sexp(
            al_sym("olen"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("old"), int64_t{1}),
              sexp(
                al_sym("-"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("old")), int64_t{8}),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("old")),
                  int64_t{16}
                )
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sz"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("n"), al_sym("olen")), int64_t{4127}),
              int64_t{-4096}
            )
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("old"), int64_t{1}),
              int64_t{0},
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
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("p"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("p"), int64_t{-4096})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ep")),
              int64_t{32},
              int64_t{1}
            ),
            sexp(al_sym("set!"), al_sym("p"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{0},
              al_sym("sz")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{8},
              sexp(al_sym("+"), al_sym("n"), al_sym("olen"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              int64_t{24},
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("end"), int64_t{0}),
                al_sym("end"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>"), al_sym("old"), int64_t{1}),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("old")),
                    int64_t{24}
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("olen"), int64_t{0}),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{32})),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("+"), al_sym("old"), int64_t{32}),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("old")),
                      int64_t{16}
                    )
                  )
                ),
                al_sym("olen")
              )
            ),
            sexp(
              al_sym("call"),
              "rt_acr_upb_take_locked",
              al_sym("r"),
              al_sym("e"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("p"), int64_t{32}), al_sym("olen")),
              al_sym("n")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ep")),
              int64_t{32},
              al_sym("p")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("e")),
          int64_t{24},
          int64_t{0}
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("old"), int64_t{1}),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("old"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("old")), int64_t{0})
          )
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_spill_take",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("dst"), al_sym("i64")),
      sexp(al_sym("max"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ep"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
              int64_t{0}
            ),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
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
            sexp(al_sym("i64->ptr"), al_sym("ep")),
            int64_t{32}
          ),
          int64_t{0}
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lk"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_tcp_fd_lock_ptr", al_sym("th"))
          ),
          sexp(al_sym("rc"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("dead"), al_sym("i64"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{32})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("p"), int64_t{1}),
            sexp(al_sym("set!"), al_sym("rc"), int64_t{-5})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("p"), int64_t{1}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("off"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{16})
                ),
                sexp(
                  al_sym("left"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8}),
                    al_sym("off")
                  )
                ),
                sexp(
                  al_sym("k"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("left"), al_sym("max")),
                    al_sym("max"),
                    al_sym("left")
                  )
                ),
                sexp(
                  al_sym("end"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("p"), int64_t{32}), al_sym("off"))
                  ),
                  al_sym("k")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                int64_t{16},
                sexp(al_sym("+"), al_sym("off"), al_sym("k"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("rc"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("k"), int64_t{0}),
                  al_sym("k"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("end"), int64_t{1}),
                    int64_t{-2000},
                    al_sym("end")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("k"), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("k"), al_sym("left")),
                    sexp(al_sym("=="), al_sym("end"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{32},
                    int64_t{0}
                  ),
                  sexp(al_sym("set!"), al_sym("dead"), al_sym("p"))
                )
              )
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("dead"), int64_t{0}),
          sexp(
            al_sym("sys-void"),
            al_sym("munmap"),
            al_sym("dead"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("dead")),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_spill_drop",
    sexp(sexp(al_sym("ep"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("kind"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{24})
        ),
        sexp(
          al_sym("p"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{32})
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ep")),
        int64_t{32},
        int64_t{0}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("ep")),
        int64_t{40},
        int64_t{0}
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("kind"), int64_t{0}),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_upb_accept_clear_locked", int64_t{0}, al_sym("p")),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("p"), int64_t{266240})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("p"), int64_t{1}),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("kind"), int64_t{2}),
            sexp(al_sym("call-void"), "rt_acr_udp_free_fifo", al_sym("p")),
            sexp(
              al_sym("sys-void"),
              al_sym("munmap"),
              al_sym("p"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
            )
          )
        )
      )
    )
  ));
}

/// Return the splice routines: rt_acr_tcp_xfer op 2's relay, which first hands the source's
/// completion-path bytes over and disarms its RECV so splice(2) never skips or races them.
// local
[[nodiscard]] AlVal xa_acr_upb_splice_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_upb_relay",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("sh"), al_sym("i64")),
      sexp(al_sym("stg"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("stp"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
        sexp(
          al_sym("tmo_ms"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{0})
        )
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("off"), al_sym("n")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("sendto"),
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("stg"), al_sym("off")),
                sexp(al_sym("-"), al_sym("n"), al_sym("off")),
                int64_t{16448},
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
            sexp(al_sym("continue"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tmo_ms"), int64_t{0}),
                sexp(al_sym("ret"), int64_t{0})
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("wr"), al_sym("i64")), sexp(al_sym("d2"), al_sym("i64"))),
                sexp(
                  al_sym("call"),
                  "rt_acr_reactor_wait_op",
                  al_sym("fd"),
                  int64_t{4},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{8}),
                  al_sym("tmo_ms"),
                  sexp(al_sym("+"), al_sym("th"), int64_t{1}),
                  sexp(al_sym("+"), al_sym("sh"), int64_t{1})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("stp")),
                  int64_t{8},
                  al_sym("d2")
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("wr"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(al_sym("continue"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
        )
      ),
      sexp(al_sym("ret"), int64_t{1})
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_detach_read",
    sexp(
      sexp(al_sym("sh"), al_sym("i64")),
      sexp(al_sym("sfd"), al_sym("i64")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("stg"), al_sym("i64")),
      sexp(al_sym("want"), al_sym("i64")),
      sexp(al_sym("stp"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("sbl"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_upb_begin", al_sym("sfd"))
        ),
        sexp(
          al_sym("dl"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{8})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sbl"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1000})
      ),
      sexp(
        al_sym("call-void"),
        "rt_acr_upb_fill",
        al_sym("w"),
        al_sym("sfd"),
        al_sym("sh"),
        int64_t{27},
        int64_t{0},
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("dl"), int64_t{0}),
          int64_t{0},
          al_sym("dl")
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{168},
        int64_t{1}
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{184},
        al_sym("stg")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("w")),
        int64_t{192},
        al_sym("want")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{0}),
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{32},
          int64_t{-1}
        )
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_upb_recv_locked",
        sexp(al_sym("and"), al_sym("sbl"), int64_t{-2}),
        al_sym("w"),
        al_sym("sfd"),
        sexp(al_sym("and"), al_sym("sbl"), int64_t{1})
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_upb_splice_pre",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("sh"), al_sym("i64")),
      sexp(al_sym("sfd"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64")),
      sexp(al_sym("stp"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64"), al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("load-acq"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_pbuf_on")),
            int64_t{0}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_upb_stream_p", al_sym("sh")),
          int64_t{0}
        )
      ),
      sexp(al_sym("ret"), int64_t{0}, int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("w"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{208}))
        ),
        sexp(
          al_sym("stg"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
        ),
        sexp(al_sym("act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor")),
        sexp(
          al_sym("ep"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
              int64_t{0}
            ),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("sh"), int64_t{1048575}), int64_t{6})
          )
        ),
        sexp(al_sym("tot"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
          sexp(al_sym("<"), al_sym("tot"), al_sym("cnt"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_xfer_live",
              al_sym("act"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{8})
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), al_sym("tot"), int64_t{2})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("want"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                  sexp(al_sym(">"), sexp(al_sym("-"), al_sym("cnt"), al_sym("tot")), int64_t{4096})
                ),
                int64_t{4096},
                sexp(al_sym("-"), al_sym("cnt"), al_sym("tot"))
              )
            ),
            sexp(
              al_sym("sp"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_upb_spill_take",
                al_sym("sh"),
                al_sym("stg"),
                al_sym("want")
              )
            ),
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sp"), int64_t{0}),
                al_sym("sp"),
                sexp(
                  al_sym("call"),
                  "rt_acr_upb_detach_read",
                  al_sym("sh"),
                  al_sym("sfd"),
                  al_sym("w"),
                  al_sym("stg"),
                  al_sym("want"),
                  al_sym("stp")
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-1000}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-105})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("ep")),
                    int64_t{32}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("ret"), al_sym("tot"), int64_t{0})
              ),
              sexp(al_sym("continue"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-2000}),
            sexp(
              al_sym("ret"),
              al_sym("tot"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_tcp_fd_live_p", al_sym("sh")),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("call"), "rt_acr_tcp_fd_live_p", al_sym("th")),
                    int64_t{0}
                  )
                ),
                int64_t{2},
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("tot"), int64_t{2})
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("call"),
                "rt_acr_upb_relay",
                al_sym("th"),
                al_sym("fd"),
                al_sym("sh"),
                al_sym("stg"),
                al_sym("rc"),
                al_sym("stp")
              ),
              int64_t{0}
            ),
            sexp(al_sym("ret"), al_sym("tot"), int64_t{2})
          ),
          sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), al_sym("rc")))
        )
      ),
      sexp(al_sym("ret"), al_sym("tot"), int64_t{1})
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_tcp_splice_impl",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("sh"), al_sym("i64")),
      sexp(al_sym("sfd"), al_sym("i64")),
      sexp(al_sym("cnt"), al_sym("i64")),
      sexp(al_sym("tmo_ms"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("stp"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{24}))
        ),
        sexp(
          al_sym("dl"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_acr_xfer_deadline", al_sym("tmo_ms"))
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("stp")),
        int64_t{0},
        al_sym("tmo_ms")
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("stp")),
        int64_t{8},
        al_sym("dl")
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("pre"), al_sym("i64")), sexp(al_sym("pst"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_acr_upb_splice_pre",
          al_sym("th"),
          al_sym("fd"),
          al_sym("sh"),
          al_sym("sfd"),
          al_sym("cnt"),
          al_sym("stp")
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("pst"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("pst"), int64_t{1}),
              al_sym("pre"),
              int64_t{-1}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("stp")),
          int64_t{16},
          al_sym("pre")
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("call"),
            "rt_acr_upb_splice_pipe",
            al_sym("th"),
            al_sym("fd"),
            al_sym("sh"),
            al_sym("sfd"),
            al_sym("cnt"),
            al_sym("stp")
          )
        )
      )
    )
  ), sexp(al_sym("routine"), "rt_acr_upb_splice_pipe", sexp(
    sexp(al_sym("th"), al_sym("i64")),
    sexp(al_sym("fd"), al_sym("i64")),
    sexp(al_sym("sh"), al_sym("i64")),
    sexp(al_sym("sfd"), al_sym("i64")),
    sexp(al_sym("cnt"), al_sym("i64")),
    sexp(al_sym("stp"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("pfds"),
      al_sym("i64"),
      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
    ),
    sexp(
      al_sym("tmo_ms"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{0})
    ),
    sexp(
      al_sym("deadline"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("stp")), int64_t{8})
    ),
    sexp(al_sym("act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor")),
    sexp(
      al_sym("prc"),
      al_sym("i64"),
      sexp(al_sym("sys"), al_sym("pipe2"), al_sym("pfds"), int64_t{526336})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("<"), al_sym("prc"), int64_t{0}),
    sexp(al_sym("ret"), int64_t{-1})
  ), sexp(
    al_sym("let"),
    sexp(
      sexp(
        al_sym("pr"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("pfds")),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("pw"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("pfds")),
            int64_t{4}
          )
        )
      ),
      sexp(
        al_sym("tot"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("stp")),
          int64_t{16}
        )
      ),
      sexp(al_sym("inpipe"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("eof"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("call"), "rt_acr_xfer_live", al_sym("act"), al_sym("deadline")),
          int64_t{0}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
          sexp(al_sym("break"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("inpipe"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("eof"), int64_t{0}),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("cnt"), int64_t{0}),
                sexp(al_sym(">="), al_sym("tot"), al_sym("cnt"))
              )
            ),
            sexp(al_sym("break"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("want"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
                    sexp(al_sym(">"), sexp(al_sym("-"), al_sym("cnt"), al_sym("tot")), int64_t{65536})
                  ),
                  int64_t{65536},
                  sexp(al_sym("-"), al_sym("cnt"), al_sym("tot"))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_sys_splice",
                    al_sym("sfd"),
                    int64_t{0},
                    al_sym("pw"),
                    int64_t{0},
                    al_sym("want"),
                    int64_t{3}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                sexp(al_sym("continue"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tmo_ms"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("wr"), al_sym("i64")), sexp(al_sym("d2"), al_sym("i64"))),
                    sexp(
                      al_sym("call"),
                      "rt_acr_reactor_wait_op",
                      al_sym("sfd"),
                      int64_t{1},
                      al_sym("deadline"),
                      al_sym("tmo_ms"),
                      sexp(al_sym("+"), al_sym("sh"), int64_t{1}),
                      sexp(al_sym("+"), al_sym("th"), int64_t{1})
                    ),
                    sexp(al_sym("set!"), al_sym("deadline"), al_sym("d2")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<="), al_sym("wr"), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                    )
                  ),
                  sexp(al_sym("continue"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_acr_tcp_fd_live_p", al_sym("sh")),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("call"), "rt_acr_tcp_fd_live_p", al_sym("th")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                    sexp(al_sym("break"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("eof"), int64_t{1}),
                    sexp(al_sym("continue"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                  sexp(al_sym("break"))
                )
              ),
              sexp(al_sym("set!"), al_sym("inpipe"), al_sym("rc"))
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_acr_sys_splice",
                al_sym("pr"),
                int64_t{0},
                al_sym("fd"),
                int64_t{0},
                al_sym("inpipe"),
                int64_t{3}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
            sexp(al_sym("continue"))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("tmo_ms"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                  sexp(al_sym("break"))
                )
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("wr"), al_sym("i64")), sexp(al_sym("d2"), al_sym("i64"))),
                sexp(
                  al_sym("call"),
                  "rt_acr_reactor_wait_op",
                  al_sym("fd"),
                  int64_t{4},
                  al_sym("deadline"),
                  al_sym("tmo_ms"),
                  sexp(al_sym("+"), al_sym("th"), int64_t{1}),
                  sexp(al_sym("+"), al_sym("sh"), int64_t{1})
                ),
                sexp(al_sym("set!"), al_sym("deadline"), al_sym("d2")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("wr"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("ok"), int64_t{0})
                )
              ),
              sexp(al_sym("continue"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
              sexp(al_sym("break"))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("inpipe"),
            sexp(al_sym("-"), al_sym("inpipe"), al_sym("rc"))
          ),
          sexp(al_sym("set!"), al_sym("tot"), sexp(al_sym("+"), al_sym("tot"), al_sym("rc")))
        )
      )
    ),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("pr")),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("pw")),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
        al_sym("tot"),
        int64_t{-1}
      )
    )
  ))));
}

/// Return the staging slab pool: a lock-free array of up to 128 cached 64 KiB mappings (default 4 MiB, set by
/// ALIEN_ACR_URING_SEND_POOL_CAP in bytes, 0 disables) so > 4 KiB io_uring writes and large reads map nothing per call.
// local
[[nodiscard]] AlVal xa_acr_upb_stg_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_stg_get",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_upb_stg_cap")),
                int64_t{0}
              ),
              int64_t{1}
            )
          ),
          sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_upb_stg_slots")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sp")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("i64"),
                    sexp(
                      al_sym("xchg"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("sp")),
                      int64_t{0},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("p"), int64_t{0}),
                  sexp(al_sym("ret"), al_sym("p"))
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
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_upb_stg_miss")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(al_sym("ret"), al_sym("m"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_stg_put",
      sexp(sexp(al_sym("p"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("p"), int64_t{0}), sexp(al_sym("ret"))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_upb_stg_cap")),
                int64_t{0}
              ),
              int64_t{1}
            )
          ),
          sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_upb_stg_slots")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("n")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sp"),
                al_sym("i64"),
                sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sp")),
                  int64_t{0}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("let-mv"),
                sexp(sexp(al_sym("_old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
                sexp(
                  al_sym("cas"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sp")),
                  int64_t{0},
                  int64_t{0},
                  al_sym("p")
                ),
                sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("ret")))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("p"), int64_t{65536})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_stg_drain",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_upb_stg_slots")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{128}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(
                  al_sym("xchg"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                  ),
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("p"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("p"), int64_t{65536})
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_stg_cached",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("sym-addr"), "acr_upb_stg_slots")),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("c"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), int64_t{128}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("base"), sexp(al_sym("shl"), al_sym("i"), int64_t{3}))
                ),
                int64_t{0}
              ),
              int64_t{0}
            ),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("c"))
      )
    )
  );
}

/// Return the SEND routines: staged chunk loop, the write hook and the synchronous tail
/// that finishes a write whose ring retired mid-transfer without resending any byte.
// local
[[nodiscard]] AlVal xa_acr_upb_send_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_upb_send_loop",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("th"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("tmo_ms"), al_sym("i64")),
        sexp(al_sym("stg"), al_sym("i64")),
        sexp(al_sym("off0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64"), al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), sexp(al_sym("-"), al_sym("slen"), al_sym("off0")), int64_t{4096}),
              int64_t{65536},
              int64_t{4096}
            )
          ),
          sexp(
            al_sym("w"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{208}))
          ),
          sexp(al_sym("lk"), al_sym("i64"), al_sym("sb")),
          sexp(al_sym("off"), al_sym("i64"), al_sym("off0")),
          sexp(al_sym("deadline"), al_sym("i64"), int64_t{-1}),
          sexp(al_sym("first"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("slen")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("chunk"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), sexp(al_sym("-"), al_sym("slen"), al_sym("off")), al_sym("cap")),
                  al_sym("cap"),
                  sexp(al_sym("-"), al_sym("slen"), al_sym("off"))
                )
              ),
              sexp(al_sym("sent"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("off"), al_sym("off0")),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), al_sym("stg")),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2}),
                      int64_t{16}
                    ),
                    al_sym("off")
                  )
                ),
                al_sym("chunk")
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("sent"), al_sym("chunk")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("rel"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("dl"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("first"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("rel"),
                      sexp(
                        al_sym("*"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{86400000}),
                          int64_t{86400000},
                          al_sym("tmo_ms")
                        ),
                        int64_t{1000000}
                      )
                    ),
                    sexp(
                      al_sym("let-mv"),
                      sexp(sexp(al_sym("d2"), al_sym("i64")), sexp(al_sym("w2"), al_sym("i64"))),
                      sexp(al_sym("call"), "rt_acr_net_wait_dl", al_sym("deadline"), al_sym("tmo_ms")),
                      sexp(al_sym("set!"), al_sym("deadline"), al_sym("d2")),
                      sexp(al_sym("set!"), al_sym("dl"), al_sym("w2"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("first"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("dl"), int64_t{0}),
                  sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("off"), al_sym("sent")), int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("lk"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("b"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_acr_upb_begin_mode", al_sym("fd"), int64_t{2})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("b"), int64_t{1}), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("b"), int64_t{0}),
                          sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("b"))
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("off"), al_sym("sent")), int64_t{2})
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("lk"), sexp(al_sym("and"), al_sym("b"), int64_t{-2}))
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_upb_fill",
                  al_sym("w"),
                  al_sym("fd"),
                  al_sym("th"),
                  int64_t{26},
                  al_sym("rel"),
                  al_sym("dl")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{184},
                  sexp(al_sym("+"), al_sym("stg"), al_sym("sent"))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{192},
                  sexp(al_sym("-"), al_sym("chunk"), al_sym("sent"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("rc"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_acr_upb_park", al_sym("lk"), al_sym("w"), int64_t{0})
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("lk"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("rel"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{144}),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("deadline"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("rc"), int64_t{-1000}),
                    sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("off"), al_sym("sent")), int64_t{2})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
                    sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("off"), al_sym("sent")), int64_t{1})
                  ),
                  sexp(al_sym("set!"), al_sym("sent"), sexp(al_sym("+"), al_sym("sent"), al_sym("rc")))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("chunk")))
          )
        ),
        sexp(al_sym("ret"), al_sym("off"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_send_sync",
      sexp(
        sexp(al_sym("th"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("off0"), al_sym("i64")),
        sexp(al_sym("tmo_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2})
              ),
              int64_t{8}
            )
          ),
          sexp(al_sym("off"), al_sym("i64"), al_sym("off0")),
          sexp(al_sym("deadline"), al_sym("i64"), int64_t{-1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("off"), al_sym("slen")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2}),
                    int64_t{16}
                  ),
                  al_sym("off")
                )
              ),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("sendto"),
                  al_sym("fd"),
                  al_sym("p"),
                  sexp(al_sym("-"), al_sym("slen"), al_sym("off")),
                  int64_t{16448},
                  int64_t{0},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("wdl"), al_sym("i64"), int64_t{-1})),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tmo_ms"), int64_t{0}),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
                  sexp(
                    al_sym("let-mv"),
                    sexp(sexp(al_sym("d2"), al_sym("i64")), sexp(al_sym("w2"), al_sym("i64"))),
                    sexp(al_sym("call"), "rt_acr_net_wait_dl", al_sym("deadline"), al_sym("tmo_ms")),
                    sexp(al_sym("set!"), al_sym("deadline"), al_sym("d2")),
                    sexp(al_sym("set!"), al_sym("wdl"), al_sym("w2"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">"), al_sym("tmo_ms"), int64_t{0}),
                    sexp(al_sym("<"), al_sym("wdl"), int64_t{0})
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("<="),
                    sexp(
                      al_sym("call"),
                      "rt_acr_reactor_wait_fd_dl",
                      al_sym("fd"),
                      int64_t{4},
                      al_sym("wdl"),
                      sexp(al_sym("+"), al_sym("th"), int64_t{1})
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                ),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
          )
        ),
        sexp(al_sym("ret"), al_sym("off"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_write_sync",
      sexp(
        sexp(al_sym("th"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("off0"), al_sym("i64")),
        sexp(al_sym("tmo_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("off0"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("total"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_acr_upb_send_sync",
              al_sym("th"),
              al_sym("fd"),
              al_sym("data"),
              al_sym("off0"),
              al_sym("tmo_ms")
            )
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("total"), int64_t{0}),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("total"), int64_t{3})),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_write_ops",
      sexp(
        sexp(al_sym("th"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("tmo_ms"), al_sym("i64")),
        sexp(al_sym("off0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("big"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), sexp(al_sym("-"), al_sym("slen"), al_sym("off0")), int64_t{4096}),
              int64_t{1},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("sbuf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
          ),
          sexp(
            al_sym("tslot"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
                int64_t{0}
              ),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
            )
          ),
          sexp(
            al_sym("stg"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("big"), int64_t{0}),
              sexp(al_sym("call"), "rt_acr_upb_stg_get"),
              al_sym("sbuf")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("stg"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_acr_upb_write_sync",
            al_sym("th"),
            al_sym("fd"),
            al_sym("data"),
            al_sym("off0"),
            al_sym("tmo_ms")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("chunk"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym(">"),
                  sexp(al_sym("-"), al_sym("slen"), al_sym("off0")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("big"), int64_t{0}),
                    int64_t{65536},
                    int64_t{4096}
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("big"), int64_t{0}),
                  int64_t{65536},
                  int64_t{4096}
                ),
                sexp(al_sym("-"), al_sym("slen"), al_sym("off0"))
              )
            )
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("stg")),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2}),
                  int64_t{16}
                ),
                al_sym("off0")
              )
            ),
            al_sym("chunk")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sbl"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_upb_begin_mode", al_sym("fd"), int64_t{2})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("and"), al_sym("sbl"), int64_t{1}), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("sbl"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("sbl"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("big"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_upb_stg_put", al_sym("stg"))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_acr_upb_write_sync",
                al_sym("th"),
                al_sym("fd"),
                al_sym("data"),
                al_sym("off0"),
                al_sym("tmo_ms")
              )
            )
          ),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("tslot")),
            int64_t{40},
            int64_t{1}
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("off"), al_sym("i64")), sexp(al_sym("status"), al_sym("i64"))),
            sexp(
              al_sym("call"),
              "rt_acr_upb_send_loop",
              sexp(al_sym("and"), al_sym("sbl"), int64_t{-2}),
              al_sym("th"),
              al_sym("fd"),
              al_sym("data"),
              al_sym("tmo_ms"),
              al_sym("stg"),
              al_sym("off0")
            ),
            sexp(
              al_sym("xadd"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("tslot")),
              int64_t{40},
              int64_t{-1}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("big"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("status"), int64_t{0}),
                sexp(al_sym("call-void"), "rt_acr_upb_stg_put", al_sym("stg")),
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("stg"), int64_t{65536})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("total"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("status"), int64_t{0}),
                    al_sym("off"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("status"), int64_t{2}),
                      sexp(
                        al_sym("call"),
                        "rt_acr_upb_send_sync",
                        al_sym("th"),
                        al_sym("fd"),
                        al_sym("data"),
                        al_sym("off"),
                        al_sym("tmo_ms")
                      ),
                      int64_t{-1}
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("total"), int64_t{0}),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("total"), int64_t{3})),
                  sexp(nullptr)
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_upb_write",
      sexp(
        sexp(al_sym("th"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("data"), al_sym("val")),
        sexp(al_sym("tmo_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("on"),
            al_sym("i64"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_pbuf_on")),
              int64_t{0}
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
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2})
              ),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("tslot"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
                int64_t{0}
              ),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("on"), int64_t{0}),
            sexp(al_sym("=="), al_sym("tmo_ms"), int64_t{0}),
            sexp(al_sym("=="), al_sym("slen"), int64_t{0}),
            sexp(al_sym(">"), al_sym("slen"), int64_t{1048576}),
            sexp(al_sym("u>="), al_sym("fd"), int64_t{65536}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tslot")),
                int64_t{24}
              ),
              int64_t{1}
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("slen"), int64_t{16384}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_uring_p3_ok")),
                  int64_t{0}
                ),
                int64_t{4}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_acr_zc_write",
            al_sym("th"),
            al_sym("fd"),
            al_sym("data"),
            al_sym("tmo_ms")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym(">"), al_sym("slen"), int64_t{65536}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("on"), int64_t{65536}), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("tslot")),
                int64_t{40}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_acr_upb_write_ops",
            al_sym("th"),
            al_sym("fd"),
            al_sym("data"),
            al_sym("tmo_ms"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("sendto"),
                al_sym("fd"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2}),
                  int64_t{16}
                ),
                al_sym("slen"),
                int64_t{16448},
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_acr_upb_write_ops",
              al_sym("th"),
              al_sym("fd"),
              al_sym("data"),
              al_sym("tmo_ms"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("<"), al_sym("rc"), al_sym("slen"))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_acr_upb_write_ops",
              al_sym("th"),
              al_sym("fd"),
              al_sym("data"),
              al_sym("tmo_ms"),
              al_sym("rc")
            )
          ),
          sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3})),
              sexp(nullptr)
            )
          )
        )
      )
    )
  );
}

/// Emit ring-owned SEND_ZC slab accounting. The first 32 bytes are reactor-only metadata.
// local
[[nodiscard]] AlVal xa_acr_upb_zc_cqe_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_zc_publish",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64")),
        sexp(al_sym("w"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184}),
              int64_t{32}
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{0},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4240}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{8},
          al_sym("id")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{16},
          int64_t{1}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          int64_t{24},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4240},
          al_sym("p")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4248},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4248}
            ),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("w")),
          int64_t{200},
          int64_t{1}
        ),
        sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{48}, int64_t{1}),
        sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{51}, int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_zc_cqe",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("link"), al_sym("i64"), sexp(al_sym("+"), al_sym("r"), int64_t{4240})),
          sexp(al_sym("rc"), al_sym("i64"), al_sym("res"))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("link")),
              int64_t{0}
            ),
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("link")),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("refs"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8}),
                al_sym("id")
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("link"), al_sym("p")),
                sexp(al_sym("continue"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{8}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("r")),
                        int64_t{4304}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("r")),
                        int64_t{4320}
                      ),
                      int64_t{2}
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("res"))
                ),
                sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{49}, int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), al_sym("res"), int64_t{2147483648LL}),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{50}, int64_t{1})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4304}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{55}, int64_t{1})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("refs"),
                  sexp(al_sym("or"), sexp(al_sym("and"), al_sym("refs"), int64_t{1}), int64_t{4})
                )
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
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4304}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
                      sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{56}, int64_t{1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("=="), al_sym("res"), int64_t{-125}),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{24}),
                          int64_t{1}
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("rc"), int64_t{-1000})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("refs"), int64_t{4}), int64_t{0})
                  ),
                  sexp(al_sym("set!"), al_sym("refs"), int64_t{2}),
                  sexp(al_sym("set!"), al_sym("refs"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("refs"), int64_t{3}), int64_t{0}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                int64_t{16},
                al_sym("refs")
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("link")),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4248},
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4248}
                    ),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{51}, int64_t{-1}),
                sexp(al_sym("call-void"), "rt_acr_upb_stg_put", al_sym("p"))
              )
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        ),
        sexp(al_sym("ret"), al_sym("rc"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_zc_owned_p",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4240}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8}),
              al_sym("id")
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{16}),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("p"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_zc_abandon",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4248}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("n"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{52}, al_sym("n"))
        )
      )
    )
  );
}

/// Emit the TCP write path that stages a different slab for each SEND_ZC attempt.
// local
[[nodiscard]] AlVal xa_acr_upb_zc_write_routines() {
  return sexp(sexp(
    al_sym("routine"),
    "rt_acr_zc_write",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("data"), al_sym("val")),
      sexp(al_sym("tmo"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("total"),
          al_sym("i64"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2})
            ),
            int64_t{8}
          )
        ),
        sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("deadline"), al_sym("i64"), int64_t{-1}),
        sexp(al_sym("dl"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("result"), al_sym("i64"), int64_t{-1}),
        sexp(
          al_sym("w"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{208}))
        ),
        sexp(
          al_sym("tslot"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load-acq"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
              int64_t{0}
            ),
            sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
          )
        )
      ),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("tslot")),
        int64_t{40},
        int64_t{1}
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("off"), al_sym("total")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("tmo"), int64_t{0}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("next"), al_sym("i64")), sexp(al_sym("wdl"), al_sym("i64"))),
            sexp(al_sym("call"), "rt_acr_net_wait_dl", al_sym("deadline"), al_sym("tmo")),
            sexp(al_sym("set!"), al_sym("deadline"), al_sym("next")),
            sexp(al_sym("set!"), al_sym("dl"), al_sym("wdl"))
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("<"), al_sym("dl"), int64_t{0}), sexp(al_sym("break"))),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), sexp(al_sym("-"), al_sym("total"), al_sym("off")), int64_t{65504}),
                int64_t{65504},
                sexp(al_sym("-"), al_sym("total"), al_sym("off"))
              )
            ),
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("n"), int64_t{16384}),
                int64_t{0},
                sexp(al_sym("call"), "rt_acr_upb_stg_get")
              )
            ),
            sexp(al_sym("rc"), al_sym("i64"), int64_t{-1000})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{32})),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("data")), int64_t{2}),
                      int64_t{16}
                    ),
                    al_sym("off")
                  )
                ),
                al_sym("n")
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_upb_begin_mode", al_sym("fd"), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("sb"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sb"), int64_t{1}), int64_t{0}),
                      sexp(
                        al_sym("<"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_zc_pressure",
                          sexp(al_sym("and"), al_sym("sb"), int64_t{-2})
                        ),
                        int64_t{128}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_upb_fill",
                        al_sym("w"),
                        al_sym("fd"),
                        al_sym("th"),
                        int64_t{47},
                        int64_t{0},
                        al_sym("dl")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{184},
                        sexp(al_sym("+"), al_sym("p"), int64_t{32})
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{192},
                        al_sym("n")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{200},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("rc"),
                        sexp(
                          al_sym("call"),
                          "rt_acr_upb_park",
                          sexp(al_sym("and"), al_sym("sb"), int64_t{-2}),
                          al_sym("w"),
                          int64_t{3}
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{200}),
                          int64_t{0}
                        ),
                        sexp(al_sym("set!"), al_sym("p"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_spin_unlock",
                      sexp(al_sym("and"), al_sym("sb"), int64_t{-2})
                    )
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_acr_upb_stg_put", al_sym("p"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-1000}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-11}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-12}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-22}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-95}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-105})
            ),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("result"),
                sexp(
                  al_sym("call"),
                  "rt_acr_zc_sync",
                  al_sym("th"),
                  al_sym("fd"),
                  al_sym("data"),
                  al_sym("off"),
                  al_sym("deadline")
                )
              ),
              sexp(al_sym("break"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
              sexp(al_sym(">"), al_sym("rc"), al_sym("n"))
            ),
            sexp(al_sym("break"))
          ),
          sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
        )
      ),
      sexp(
        al_sym("xadd"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("tslot")),
        int64_t{40},
        int64_t{-1}
      ),
      sexp(al_sym("call-void"), "rt_acr_tcp_fd_put", al_sym("th")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("off"), al_sym("total")),
        sexp(al_sym("set!"), al_sym("result"), al_sym("off"))
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("result"), int64_t{0}),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("result"), int64_t{3})),
          sexp(nullptr)
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_zc_pressure",
    sexp(sexp(al_sym("sb"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("r"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("+"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4248}
          ),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{368})
        )
      )
    )
  ), sexp(
    al_sym("routine"),
    "rt_acr_zc_sync",
    sexp(
      sexp(al_sym("th"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("data"), al_sym("val")),
      sexp(al_sym("off"), al_sym("i64")),
      sexp(al_sym("deadline"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("deadline"), int64_t{0}),
      sexp(
        al_sym("tailcall"),
        "rt_acr_upb_send_sync",
        al_sym("th"),
        al_sym("fd"),
        al_sym("data"),
        al_sym("off"),
        int64_t{-1}
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_now_ns"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("now"), int64_t{0}),
          sexp(al_sym(">="), al_sym("now"), al_sym("deadline"))
        ),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("tailcall"),
        "rt_acr_upb_send_sync",
        al_sym("th"),
        al_sym("fd"),
        al_sym("data"),
        al_sym("off"),
        sexp(
          al_sym("sdiv"),
          sexp(al_sym("+"), sexp(al_sym("-"), al_sym("deadline"), al_sym("now")), int64_t{999999}),
          int64_t{1000000}
        )
      )
    )
  ));
}

/// Emit UDP socket records and cancellation transitions under the shard lock.
// local
[[nodiscard]] AlVal xa_acr_upb_udp_state_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_udp_state",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("idx"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4272}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("idx"), int64_t{0}),
              sexp(al_sym("u>="), al_sym("fd"), int64_t{65536})
            ),
            int64_t{0},
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("idx"), sexp(al_sym("shl"), al_sym("fd"), int64_t{3}))
              ),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_new",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("th"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("fd"), int64_t{65536}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("idx"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4272}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("idx"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("set!"),
              al_sym("idx"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{524288},
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("idx"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4272},
              al_sym("idx")
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("a"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                int64_t{4460544},
                int64_t{3},
                int64_t{34},
                int64_t{-1},
                int64_t{0}
              )
            ),
            sexp(
              al_sym("first"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4256}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("a"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{0})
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
              sexp(al_sym("<="), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_acr_udp_free_fifo", al_sym("a")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i32"),
              sexp(al_sym("i64->ptr"), al_sym("m")),
              int64_t{8},
              sexp(al_sym("trunc"), al_sym("i32"), int64_t{28})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{64},
              al_sym("m")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{0},
            al_sym("first")
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("first"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("first")),
              int64_t{8},
              al_sym("a")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{16},
            al_sym("fd")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("a")),
            int64_t{56},
            al_sym("th")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4256},
            al_sym("a")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("idx"), sexp(al_sym("shl"), al_sym("fd"), int64_t{3}))
            ),
            int64_t{0},
            al_sym("a")
          ),
          sexp(al_sym("ret"), al_sym("a"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_unlink",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("a"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("next"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
          ),
          sexp(
            al_sym("prev"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("prev"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4256},
            al_sym("next")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("prev")),
            int64_t{0},
            al_sym("next")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("next"), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("next")),
            int64_t{8},
            al_sym("prev")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_drop",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("a"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_acr_udp_unlink", al_sym("r"), al_sym("a")),
      sexp(al_sym("call-void"), "rt_acr_udp_release_msg", al_sym("a")),
      sexp(al_sym("call-void"), "rt_acr_udp_free_fifo", al_sym("a"))
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_free_fifo",
      sexp(sexp(al_sym("a"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("a"), int64_t{4460544})
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_release_msg",
      sexp(sexp(al_sym("a"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
            int64_t{1}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("munmap"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{64}),
          int64_t{4096}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_cancel",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("id"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24})
          ),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("id"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{2}), int64_t{0})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{24},
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_uring_cancel_token_locked", al_sym("r"), al_sym("id")),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb")),
            sexp(al_sym("ret"), int64_t{2})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("a")),
          int64_t{32},
          sexp(al_sym("or"), al_sym("f"), int64_t{2})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{208},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{208}),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_acr_uring_local_p", al_sym("sb")),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{248},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{248}),
            int64_t{1}
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_uring_kick", al_sym("sb")),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_forget",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_udp_state", al_sym("r"), al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("a"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("r")),
                int64_t{4272}
              ),
              sexp(al_sym("shl"), al_sym("fd"), int64_t{3})
            )
          ),
          int64_t{0},
          int64_t{0}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("a")),
          int64_t{32},
          sexp(
            al_sym("or"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
            int64_t{4}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("q"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_udp_cancel", al_sym("sb"), al_sym("r"), al_sym("a"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_acr_udp_drop", al_sym("r"), al_sym("a"))
          ),
          sexp(al_sym("ret"), al_sym("q"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_wait_cancelled",
      sexp(sexp(al_sym("sb"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("r"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sb")), int64_t{48})
          )
        ),
        sexp(al_sym("if"), sexp(al_sym("=="), al_sym("r"), int64_t{0}), sexp(al_sym("ret"))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("a"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_acr_udp_state", al_sym("r"), al_sym("fd"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("and"),
              sexp(al_sym("!="), al_sym("a"), int64_t{0}),
              sexp(
                al_sym("=="),
                sexp(al_sym("call"), "rt_acr_upb_accept_has_waiter", al_sym("fd"), int64_t{8}),
                int64_t{0}
              )
            ),
            sexp(al_sym("call"), "rt_acr_udp_cancel", al_sym("sb"), al_sym("r"), al_sym("a"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_stage",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("id"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1})
          ),
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_udp_state", al_sym("r"), al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("a"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
              al_sym("id")
            )
          ),
          sexp(al_sym("ret"), int64_t{1})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("call"), "rt_acr_udp_ring_setup", al_sym("r")),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{32},
              int64_t{8}
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("call"),
                    "rt_acr_uring_put_locked",
                    al_sym("r"),
                    int64_t{0},
                    int64_t{-1},
                    int64_t{0},
                    al_sym("id")
                  ),
                  int64_t{0}
                ),
                int64_t{0},
                int64_t{1}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_acr_udp_sqe",
              al_sym("r"),
              al_sym("fd"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{64}),
              al_sym("id")
            ),
            int64_t{0}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("a")),
          int64_t{32},
          int64_t{1}
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4264},
          sexp(
            al_sym("+"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4264}
            ),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{192},
          sexp(
            al_sym("+"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{192}),
            int64_t{1}
          )
        ),
        sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{43}, int64_t{1}),
        sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{46}, int64_t{1}),
        sexp(al_sym("ret"), int64_t{1})
      )
    )
  );
}

/// Emit UDP completion handlers that validate bounds and preserve whole datagrams in FIFO order.
// local
[[nodiscard]] AlVal xa_acr_upb_udp_cqe_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_udp_stash",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64")),
        sexp(al_sym("src"), al_sym("ptr")),
        sexp(al_sym("res"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("res"), int64_t{44}),
          sexp(al_sym(">"), al_sym("res"), int64_t{69632})
        ),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("name"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{0})
            )
          ),
          sexp(
            al_sym("control"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{4})
            )
          ),
          sexp(
            al_sym("payload"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{8})
            )
          ),
          sexp(
            al_sym("flags"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("src"), int64_t{12})
            )
          ),
          sexp(
            al_sym("family"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i16"), al_sym("src"), int64_t{16})
            )
          ),
          sexp(
            al_sym("tail"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("not"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("name"), int64_t{16}),
                  sexp(al_sym("=="), al_sym("family"), int64_t{2})
                )
              ),
              sexp(
                al_sym("not"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("=="), al_sym("name"), int64_t{28}),
                  sexp(al_sym("=="), al_sym("family"), int64_t{10})
                )
              )
            ),
            sexp(al_sym("!="), al_sym("control"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{40}), int64_t{0}),
            sexp(al_sym(">"), al_sym("payload"), sexp(al_sym("-"), al_sym("res"), int64_t{44}))
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(al_sym("call-void"), "rt_acr_udp_mark", al_sym("sb"), al_sym("r"), al_sym("a")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{80})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{176})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  al_sym("n"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{192})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_udp_copy_msg",
                    al_sym("src"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{184}),
                        sexp(al_sym("shl"), al_sym("n"), int64_t{6})
                      )
                    ),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{168})
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{176},
                    sexp(al_sym("+"), al_sym("n"), int64_t{1})
                  ),
                  sexp(al_sym("ret"), int64_t{1})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym(">="),
            sexp(
              al_sym("-"),
              al_sym("tail"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40})
            ),
            int64_t{64}
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("off"),
              al_sym("i64"),
              sexp(al_sym("*"), sexp(al_sym("and"), al_sym("tail"), int64_t{63}), int64_t{69632})
            ),
            sexp(al_sym("bytes"), al_sym("i64"), sexp(al_sym("+"), int64_t{44}, al_sym("payload"))),
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("+"), al_sym("off"), al_sym("bytes")))
          ),
          sexp(
            al_sym("memcpy"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("+"), al_sym("a"), int64_t{4096}), al_sym("off"))
            ),
            al_sym("src"),
            al_sym("bytes")
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym(">"),
              al_sym("hi"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{88})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{88},
              al_sym("hi")
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("a")),
          int64_t{48},
          sexp(al_sym("+"), al_sym("tail"), int64_t{1})
        ),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_cqe_record",
      sexp(
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_udp_state", al_sym("r"), al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("a"), int64_t{0}),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
              al_sym("id")
            )
          ),
          sexp(al_sym("ret"), al_sym("a"))
        ),
        sexp(
          al_sym("set!"),
          al_sym("a"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4256}
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
              al_sym("id")
            ),
            sexp(al_sym("ret"), al_sym("a"))
          ),
          sexp(
            al_sym("set!"),
            al_sym("a"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_mark",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("a"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{72}),
          int64_t{0}
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("a")),
        int64_t{72},
        sexp(
          al_sym("or"),
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{4328}
          ),
          int64_t{1}
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("r")),
        int64_t{4328},
        al_sym("a")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40}),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48})
        ),
        sexp(al_sym("ret"))
      ),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("first"), al_sym("i64")), sexp(al_sym("noff"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_acr_reactor_fd_iter",
          sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{16})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("w"), al_sym("i64"), al_sym("first"))),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                int64_t{8}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("a")),
                  int64_t{80},
                  al_sym("w")
                ),
                sexp(al_sym("ret"))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("noff"))),
                int64_t{0}
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_flush",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4328}
            )
          ),
          sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("r")),
          int64_t{4328},
          int64_t{0}
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("next"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{72}),
                  int64_t{-2}
                )
              ),
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{80})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{72},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{80},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("w"), int64_t{0}),
                sexp(
                  al_sym(">"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{176}),
                  int64_t{0}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_reactor_unlink_locked",
                  sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
                  al_sym("w")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{48},
                  int64_t{1}
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("w")),
                  int64_t{0},
                  al_sym("wake")
                ),
                sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("queued"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48}),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("queued"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4304}
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{216}
                    ),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("a")),
                    int64_t{32},
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("call"), "rt_acr_udp_cancel", al_sym("sb"), al_sym("r"), al_sym("a"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("queued"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{24}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("wake"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_udp_wake",
                    al_sym("sb"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{16}),
                    al_sym("wake")
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("a"), al_sym("next"))
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_wake",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("wake0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let-mv"),
        sexp(sexp(al_sym("first"), al_sym("i64")), sexp(al_sym("noff"), al_sym("i64"))),
        sexp(
          al_sym("call"),
          "rt_acr_reactor_fd_iter",
          sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
          al_sym("fd")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("w"), al_sym("i64"), al_sym("first")),
            sexp(al_sym("wake"), al_sym("i64"), al_sym("wake0"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("next"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("w"), al_sym("noff"))),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                  int64_t{8}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_acr_reactor_unlink_locked",
                    sexp(al_sym("+"), al_sym("sb"), int64_t{24}),
                    al_sym("w")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{48},
                    int64_t{1}
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("w")),
                    int64_t{0},
                    al_sym("wake")
                  ),
                  sexp(al_sym("set!"), al_sym("wake"), al_sym("w"))
                )
              ),
              sexp(al_sym("set!"), al_sym("w"), al_sym("next"))
            )
          ),
          sexp(al_sym("ret"), al_sym("wake"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_cqe",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("id"), al_sym("i64")),
        sexp(al_sym("res"), al_sym("i64")),
        sexp(al_sym("flags"), al_sym("i64")),
        sexp(al_sym("wake"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("and"), al_sym("id"), int64_t{131071}), int64_t{1})
          ),
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_udp_cqe_record", al_sym("r"), al_sym("fd"), al_sym("id"))
          ),
          sexp(
            al_sym("f"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("a"), int64_t{0}),
              int64_t{0},
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32})
            )
          ),
          sexp(al_sym("bid"), al_sym("i64"), sexp(al_sym("shr"), al_sym("flags"), int64_t{16}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{1}), int64_t{0}),
            sexp(al_sym("u<"), al_sym("bid"), int64_t{256}),
            sexp(al_sym("!="), al_sym("res"), int64_t{-105})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{47}, int64_t{1}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("a"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("f"), int64_t{4}), int64_t{0})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("src"),
                    al_sym("ptr"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("r")),
                          int64_t{4288}
                        ),
                        sexp(al_sym("*"), al_sym("bid"), int64_t{69632})
                      )
                    )
                  ),
                  sexp(
                    al_sym("taken"),
                    al_sym("i64"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_udp_stash",
                      al_sym("sb"),
                      al_sym("r"),
                      al_sym("a"),
                      al_sym("src"),
                      al_sym("res")
                    )
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_acr_p3_stat",
                  al_sym("r"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("taken"), int64_t{0}),
                    int64_t{45},
                    int64_t{44}
                  ),
                  int64_t{1}
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_udp_recycle", al_sym("r"), al_sym("bid")),
            sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{47}, int64_t{-1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("a"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("wake"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("r")),
            int64_t{200},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("r")), int64_t{200}),
              int64_t{1}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("flags"), int64_t{2}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{24},
              int64_t{0}
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{1}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("r")),
                  int64_t{4264},
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4264}
                    ),
                    int64_t{1}
                  )
                ),
                sexp(al_sym("call-void"), "rt_acr_p3_stat", al_sym("r"), int64_t{46}, int64_t{-1})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("a")),
              int64_t{32},
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("f"), int64_t{28}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<"), al_sym("res"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("res"), int64_t{-105}),
                    sexp(al_sym("!="), al_sym("res"), int64_t{-125})
                  ),
                  int64_t{8},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("f"), int64_t{4}), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("r")),
                      int64_t{4304}
                    ),
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_udp_drop", al_sym("r"), al_sym("a"))
                ),
                sexp(al_sym("ret"), al_sym("wake"))
              )
            ),
            sexp(al_sym("call-void"), "rt_acr_udp_mark", al_sym("sb"), al_sym("r"), al_sym("a"))
          )
        ),
        sexp(al_sym("ret"), al_sym("wake"))
      )
    )
  );
}

/// Emit the UDP FIFO transfer to a live handle and safe stalled-owner fallback.
// local
[[nodiscard]] AlVal xa_acr_upb_udp_spill_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_udp_spill_all",
      sexp(sexp(al_sym("r"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("r")),
              int64_t{4256}
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("!="), al_sym("a"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("next"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
                    int64_t{4}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40}),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48})
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("th"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{56})
                  ),
                  sexp(
                    al_sym("lk"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_acr_tcp_fd_lock_ptr", al_sym("th"))
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("ep"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_acr_tcp_fd_slot_locked", al_sym("th"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("ep"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ep")), int64_t{24}),
                        int64_t{2}
                      )
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_acr_udp_unlink", al_sym("r"), al_sym("a")),
                      sexp(al_sym("call-void"), "rt_acr_udp_release_msg", al_sym("a")),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("a")),
                        int64_t{64},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(
                            al_sym("+"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              sexp(al_sym("i64->ptr"), al_sym("r")),
                              int64_t{4272}
                            ),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{16}),
                              int64_t{3}
                            )
                          )
                        ),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        int64_t{32},
                        al_sym("a")
                      ),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("ep")),
                        int64_t{16},
                        int64_t{1}
                      )
                    )
                  )
                ),
                sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk"))
              )
            ),
            sexp(al_sym("set!"), al_sym("a"), al_sym("next"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_peer_p",
      sexp(sexp(al_sym("r"), al_sym("i64")), sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_acr_udp_state", al_sym("r"), al_sym("fd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("a"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{32}),
                int64_t{1}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("!="),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{40}),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("a")), int64_t{48})
            )
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("call"), "rt_acr_reactor_fdwt_ptr", al_sym("fd"))),
                int64_t{0}
              )
            ),
            sexp(al_sym("n"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("!="), al_sym("w"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{112}),
                int64_t{8}
              ),
              sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{1}),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(
              al_sym("set!"),
              al_sym("w"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{120})
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("n"), int64_t{1}), int64_t{1}, int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_udp_peer_fallback",
      sexp(
        sexp(al_sym("sb"), al_sym("i64")),
        sexp(al_sym("r"), al_sym("i64")),
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("th"), al_sym("i64"))
      ),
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
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_tcp_fd_tbl")),
                int64_t{0}
              ),
              sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("th"), int64_t{1048575}), int64_t{6})
            )
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("ep")),
          int64_t{16},
          int64_t{1}
        ),
        sexp(al_sym("call"), "rt_acr_udp_forget", al_sym("sb"), al_sym("r"), al_sym("fd"))
      )
    )
  );
}

/// Return every completion I/O Alien-S v2 form, appended to the reactor's form list.
[[nodiscard]] AlVal xa_acr_upb_routines() {
  return xa_acr_reactor_concat(
    al_list(
      xa_acr_upb_data_forms(),
      xa_acr_upb_ring_routines(),
      xa_acr_upb_accept_probe_routines(),
      xa_acr_upb_accept_table_routines(),
      xa_acr_upb_accept_cqe_routines(),
      xa_acr_upb_accept_actor_routines(),
      xa_acr_upb_accept_close_routines(),
      xa_acr_upb_stash_routines(),
      xa_acr_upb_cqe_routines(),
      xa_acr_upb_cancel_routines(),
      xa_acr_upb_begin_routines(),
      xa_acr_upb_op_routines(),
      xa_acr_upb_read_routines(),
      xa_acr_upb_spill_routines(),
      xa_acr_upb_splice_routines(),
      xa_acr_upb_stg_routines(),
      xa_acr_upb_send_routines(),
      xa_acr_upb_zc_cqe_routines(),
      xa_acr_upb_zc_write_routines(),
      xa_acr_upb_udp_state_routines(),
      xa_acr_upb_udp_cqe_routines(),
      xa_acr_upb_udp_spill_routines()
    )
  );
}

/// Return the exact signature allowlist for every routine in xa-acr-upb-routines.
[[nodiscard]] AlVal xa_acr_upb_expected_sigs() {
  return al_list(
    al_list("rt_acr_upb_choose", nullptr, al_list("i64")),
    al_list("rt_acr_upb_setup", al_list("i64"), al_list("i64")),
    al_list("rt_acr_uring_dispose", al_list("i64"), nullptr),
    al_list("rt_acr_upb_recycle_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_upb_ent", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_pinned", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_probe", nullptr, al_list("i64")),
    al_list("rt_acr_upb_accept_probe_connect", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_probe_drain", al_list("i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_state", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_new_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_pop_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_push_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_upb_accept_detach_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_upb_accept_clear_locked", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_upb_accept_drop_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_upb_accept_release", al_list("i64"), nullptr),
    al_list("rt_acr_upb_accept_arm_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_sqe_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_disarm_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_upb_accept_has_waiter", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_idle_locked", al_list("i64", "i64"), nullptr),
    al_list(
      "rt_acr_upb_accept_deliver_locked",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64", "i64")
    ),
    al_list(
      "rt_acr_upb_accept_offer_locked",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_upb_accept_cqe_locked",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_upb_accept_stat_locked", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_kind", al_list("i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_ring_locked", al_list("i64"), al_list("i64")),
    al_list("rt_acr_upb_accept", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_resume_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list(
      "rt_acr_upb_accept_wait_locked",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_upb_accept_result", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_saved", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_close", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_await", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_retire_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_accept_save_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list(
      "rt_acr_upb_accept_retire_cancel_locked",
      al_list("i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_upb_accept_drain_locked",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_upb_sqe_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_put_sqe", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_put_zc_sqe", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_push_locked", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_upb_take_locked", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_forget_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_dirty_mark_locked", al_list("i64", "i64"), nullptr),
    al_list(
      "rt_acr_upb_ms_cqe_locked",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_upb_deliver_locked",
      al_list("i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_upb_flush_dirty_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_find_locked", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_upb_cqe_locked",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_upb_cancel_locked", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_upb_retire_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_test_stat", al_list("i64"), al_list("i64")),
    al_list("rt_acr_upb_begin", al_list("i64"), al_list("i64")),
    al_list("rt_acr_upb_begin_mode", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_park", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_park_wk", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_token_locked", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_stream_p", al_list("i64"), al_list("i64")),
    al_list("rt_acr_upb_fill", al_list("i64", "i64", "i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_upb_unlock_wake", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_upb_recv_locked", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_upb_ring_read",
      al_list("i64", "i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_upb_read_result", al_list("i64", "i64", "i64"), al_list("val")),
    al_list(
      "rt_acr_upb_read_staged",
      al_list("i64", "i64", "i64", "i64", "i64"),
      al_list("val")
    ),
    al_list("rt_acr_upb_read_large", al_list("i64", "i64", "i64", "i64"), al_list("val")),
    al_list("rt_acr_upb_read", al_list("i64", "i64", "i64", "i64"), al_list("val")),
    al_list("rt_acr_upb_spill_all_locked", al_list("i64"), nullptr),
    al_list("rt_acr_upb_spill_put_locked", al_list("i64", "i64", "i64", "i64"), nullptr),
    al_list("rt_acr_upb_spill_take", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_upb_spill_drop", al_list("i64"), nullptr),
    al_list(
      "rt_acr_upb_relay",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_upb_detach_read",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_upb_splice_pre",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64", "i64")
    ),
    al_list(
      "rt_acr_tcp_splice_impl",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_upb_splice_pipe",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_upb_stg_get", nullptr, al_list("i64")),
    al_list("rt_acr_upb_stg_put", al_list("i64"), nullptr),
    al_list("rt_acr_upb_stg_drain", nullptr, nullptr),
    al_list("rt_acr_upb_stg_cached", nullptr, al_list("i64")),
    al_list(
      "rt_acr_upb_send_loop",
      al_list("i64", "i64", "i64", "val", "i64", "i64", "i64"),
      al_list("i64", "i64")
    ),
    al_list(
      "rt_acr_upb_send_sync",
      al_list("i64", "i64", "val", "i64", "i64"),
      al_list("i64")
    ),
    al_list(
      "rt_acr_upb_write_sync",
      al_list("i64", "i64", "val", "i64", "i64"),
      al_list("val")
    ),
    al_list(
      "rt_acr_upb_write_ops",
      al_list("i64", "i64", "val", "i64", "i64"),
      al_list("val")
    ),
    al_list("rt_acr_upb_write", al_list("i64", "i64", "val", "i64"), al_list("val")),
    al_list("rt_acr_zc_publish", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_zc_cqe", al_list("i64", "i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_zc_owned_p", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_zc_abandon", al_list("i64"), nullptr),
    al_list("rt_acr_zc_write", al_list("i64", "i64", "val", "i64"), al_list("val")),
    al_list("rt_acr_zc_pressure", al_list("i64"), al_list("i64")),
    al_list("rt_acr_zc_sync", al_list("i64", "i64", "val", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_state", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_new", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_unlink", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_udp_drop", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_udp_free_fifo", al_list("i64"), nullptr),
    al_list("rt_acr_udp_release_msg", al_list("i64"), nullptr),
    al_list("rt_acr_udp_cancel", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_forget", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_wait_cancelled", al_list("i64", "i64"), nullptr),
    al_list("rt_acr_udp_stage", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_stash", al_list("i64", "i64", "i64", "ptr", "i64"), al_list("i64")),
    al_list("rt_acr_udp_mark", al_list("i64", "i64", "i64"), nullptr),
    al_list("rt_acr_udp_flush", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_cqe_record", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_wake", al_list("i64", "i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_udp_cqe",
      al_list("i64", "i64", "i64", "i64", "i64", "i64"),
      al_list("i64")
    ),
    al_list("rt_acr_udp_spill_all", al_list("i64"), nullptr),
    al_list("rt_acr_udp_peer_p", al_list("i64", "i64"), al_list("i64")),
    al_list("rt_acr_udp_peer_fallback", al_list("i64", "i64", "i64", "i64"), nullptr)
  );
}

/// Prepend n zero quads to the reversed data IR acc (the staging slab pool slots).
// local
[[nodiscard]] AlVal xa_acr_upb_zero_quads(auto acc, auto n) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_acr_upb_zero_quads(xa_asm(acc, quad_data(int64_t{0})), al_fx_sub(n, int64_t{1}));
  }
}

/// Return the trailing uring-only .data IR: the issuer-rejection counter, the requested buffer count, and the
/// staging slab pool (slot count + 1, map count, 128 slots). Emitters place it after all other data so no epoll
/// offset moves.
[[nodiscard]] AlVal xa_acr_upb_uring_data_ir() {
  return al_reverse(xa_acr_upb_zero_quads(
    xa_asm(
      nullptr,
      label("acr_uring_eexist"),
      quad_data(int64_t{0}),
      label("acr_uring_pbuf_on"),
      quad_data(int64_t{0}),
      label("acr_uring_batch_on"),
      quad_data(int64_t{0}),
      label("acr_uring_accept_ok"),
      quad_data(int64_t{0}),
      label("acr_upb_stg_cap"),
      quad_data(int64_t{0}),
      label("acr_upb_stg_miss"),
      quad_data(int64_t{0}),
      label("acr_uring_p3_ok"),
      quad_data(int64_t{0}),
      label("acr_uring_p3_stats"),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      quad_data(int64_t{0}),
      label("acr_upb_stg_slots")
    ),
    int64_t{128}
  ));
}

