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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

/// Tail-recursively reverse-prepend elements of rxs onto acc.
// local
[[nodiscard]] AlVal xa_acr_par_rev_prepend(auto rxs, auto acc) {
  if (al_is_null(rxs)) {
    return acc;
  } else {
    return xa_acr_par_rev_prepend(al_tail(rxs), al_cons(al_head(rxs), acc));
  }
}

/// Tail-recursively fold a list of form groups into a single reversed accumulator.
// local
[[nodiscard]] AlVal xa_acr_par_concat_rev(auto groups, auto acc) {
  if (al_is_null(groups)) {
    return acc;
  } else {
    return xa_acr_par_concat_rev(al_tail(groups), xa_acr_par_rev_prepend(al_head(groups), acc));
  }
}

/// Flatten a list of Alien-S v2 form groups preserving declaration order.
// local
[[nodiscard]] AlVal xa_acr_par_concat(auto groups) {
  return al_reverse(xa_acr_par_concat_rev(groups, nullptr));
}

/// Emit forward normalized x86-64 .data IR for the 6 ACR parallel builtin closures.
[[nodiscard]] AlVal xa_acr_par_data_ir() {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_asm(nullptr, align8());
    [[maybe_unused]] const auto _x_th_2 = xa_rt_data_bclo("rt_acr_clo_future", "rt_acr_future", int64_t{1}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_rt_data_bclo("rt_acr_clo_force", "rt_acr_force", int64_t{1}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_rt_data_bclo("rt_acr_clo_pmap", "rt_acr_pmap", int64_t{2}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_rt_data_bclo("rt_acr_clo_pmap_vec", "rt_acr_pmap_vec", int64_t{2}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_rt_data_bclo("rt_acr_clo_pfold", "rt_acr_pfold", int64_t{4}, _x_th_5);
    return xa_rt_data_bclo("rt_acr_clo_par_run", "rt_acr_par_run", int64_t{1}, _x_th_6);
  }());
}

/// Return the exact list of static .data labels defined by xa-acr-par-data-ir.
[[nodiscard]] AlVal xa_acr_par_data_labels() {
  return al_list(
    "rt_acr_clo_future",
    "rt_acr_clo_force",
    "rt_acr_clo_pmap",
    "rt_acr_clo_pmap_vec",
    "rt_acr_clo_pfold",
    "rt_acr_clo_par_run"
  );
}

/// Return the exact quad-label relocation targets referenced by xa-acr-par-data-ir.
[[nodiscard]] AlVal xa_acr_par_reloc_targets() {
  return al_list(
    "rt_acr_future",
    "rt_acr_force",
    "rt_acr_pmap",
    "rt_acr_pmap_vec",
    "rt_acr_pfold",
    "rt_acr_par_run"
  );
}

/// Return Alien-S v2 static string data forms for ACR parallel error messages.
// local
[[nodiscard]] AlVal xa_acr_par_data_forms() {
  return sexp(
    sexp(al_sym("data"), "acr_d_par_msg_not_fut", "string", "Expected future\n"),
    sexp(
      al_sym("data"),
      "acr_d_par_msg_sb_fut",
      "string",
      "Cannot force pending future inside sandbox"
    ),
    sexp(
      al_sym("data"),
      "acr_d_par_msg_xfer_cell",
      "string",
      "Task value holds a mutable cell and cannot be transferred between threads\n"
    )
  );
}

/// Provide green-worker startup without requiring the public actor capability.
// local
[[nodiscard]] AlVal xa_acr_par_spawn_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_par_spawn_green",
      sexp(sexp(al_sym("fn"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("fn_keep"), al_sym("val"), al_sym("fn")),
          sexp(al_sym("lid"), al_sym("i64"), sexp(al_sym("call"), "rt_w2p_alloc_local_id"))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("lid"), int64_t{0}),
            sexp(al_sym("u>="), al_sym("lid"), int64_t{4294967295LL})
          ),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("max_l"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_max_live")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("<"),
              sexp(al_sym("call"), "rt_acr_live_take", int64_t{0}, al_sym("max_l")),
              int64_t{0}
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_desc_alloc"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("act"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("xadd"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                  int64_t{0},
                  int64_t{-1}
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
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
                ),
                sexp(al_sym("widx"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("nw"), int64_t{1}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("s"),
                      al_sym("i64"),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_rr_seed")),
                        int64_t{0},
                        int64_t{1}
                      )
                    ),
                    sexp(al_sym("i1"), al_sym("i64"), sexp(al_sym("urem"), al_sym("s"), al_sym("nw"))),
                    sexp(
                      al_sym("h"),
                      al_sym("i64"),
                      sexp(al_sym("shr"), sexp(al_sym("*"), al_sym("s"), int64_t{2654435761LL}), int64_t{16})
                    ),
                    sexp(
                      al_sym("i2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("urem"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("+"), al_sym("i1"), int64_t{1}),
                          sexp(al_sym("urem"), al_sym("h"), sexp(al_sym("-"), al_sym("nw"), int64_t{1}))
                        ),
                        al_sym("nw")
                      )
                    ),
                    sexp(
                      al_sym("l1"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i1"), int64_t{192}))
                        ),
                        int64_t{56}
                      )
                    ),
                    sexp(
                      al_sym("l2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("i2"), int64_t{192}))
                        ),
                        int64_t{56}
                      )
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("widx"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<="), al_sym("l1"), al_sym("l2")),
                      al_sym("i1"),
                      al_sym("i2")
                    )
                  )
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("warr"), sexp(al_sym("*"), al_sym("widx"), int64_t{192}))
                  ),
                  sexp(
                    al_sym("stk_bytes"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_stack_bytes")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("nur_bytes"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_nursery_bytes")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("slab"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_slab_enabled")),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("stk"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("tc"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("ns0"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("rb0"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("slab"), int64_t{0}),
                    sexp(
                      al_sym(">"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_pool_cap")),
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym(">"),
                      sexp(
                        al_sym("load-acq"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("w")),
                        int64_t{136}
                      ),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("let-mv"),
                    sexp(
                      sexp(al_sym("ptc"), al_sym("i64")),
                      sexp(al_sym("psb"), al_sym("i64")),
                      sexp(al_sym("pns"), al_sym("i64")),
                      sexp(al_sym("prb"), al_sym("i64"))
                    ),
                    sexp(al_sym("call"), "rt_acr_pool_pop", al_sym("w"), al_sym("stk_bytes")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("ptc"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("tc"), al_sym("ptc")),
                        sexp(al_sym("set!"), al_sym("stk"), al_sym("psb")),
                        sexp(al_sym("set!"), al_sym("ns0"), al_sym("pns")),
                        sexp(al_sym("set!"), al_sym("rb0"), al_sym("prb"))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
                  sexp(
                    al_sym("let-mv"),
                    sexp(
                      sexp(al_sym("astk"), al_sym("i64")),
                      sexp(al_sym("atc"), al_sym("i64")),
                      sexp(al_sym("ans"), al_sym("i64")),
                      sexp(al_sym("arb"), al_sym("i64"))
                    ),
                    sexp(al_sym("call"), "rt_acr_alloc_actor_region"),
                    sexp(al_sym("set!"), al_sym("stk"), al_sym("astk")),
                    sexp(al_sym("set!"), al_sym("tc"), al_sym("atc")),
                    sexp(al_sym("set!"), al_sym("ns0"), al_sym("ans")),
                    sexp(al_sym("set!"), al_sym("rb0"), al_sym("arb")),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("stk"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act")),
                        sexp(
                          al_sym("xadd"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                          int64_t{0},
                          int64_t{-1}
                        ),
                        sexp(al_sym("ret"), int64_t{0})
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("slab"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("ns0"), sexp(al_sym("+"), al_sym("tc"), int64_t{123008})),
                    sexp(
                      al_sym("set!"),
                      al_sym("rb0"),
                      sexp(al_sym("+"), al_sym("ns0"), al_sym("nur_bytes"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(al_sym("call"), "rt_acr_fn_needs_tc", al_sym("fn_keep")),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("tc"), sexp(al_sym("call"), "rt_acr_tc_fresh")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("tc"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("call-void"),
                            "rt_acr_free_actor_region",
                            al_sym("stk"),
                            int64_t{0},
                            al_sym("ns0"),
                            al_sym("rb0"),
                            al_sym("stk_bytes")
                          ),
                          sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act")),
                          sexp(
                            al_sym("xadd"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                            int64_t{0},
                            int64_t{-1}
                          ),
                          sexp(al_sym("ret"), int64_t{0})
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(
                    sexp(al_sym("c_fn"), al_sym("val")),
                    sexp(al_sym("cap_b"), al_sym("i64")),
                    sexp(al_sym("cap_bump"), al_sym("i64")),
                    sexp(al_sym("cap_e"), al_sym("i64"))
                  ),
                  sexp(al_sym("call"), "rt_acr_copy_capture", al_sym("fn_keep"), al_sym("tc")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("cap_b"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("tc"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("call-void"), "rt_w2p_sbin_release_all_tc", al_sym("tc"), int64_t{1}),
                          sexp(al_sym("call-void"), "rt_w1s_fut_weak_release_all", al_sym("tc"), int64_t{0}),
                          sexp(al_sym("call-void"), "rt_w2p_fut_drain_dead", al_sym("tc")),
                          sexp(al_sym("call-void"), "rt_w1s_fut_weak_unmap_tab", al_sym("tc")),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), al_sym("slab"), int64_t{0}),
                            sexp(al_sym("call-void"), "rt_acr_tc_put", al_sym("tc"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_acr_free_actor_region",
                        al_sym("stk"),
                        al_sym("tc"),
                        al_sym("ns0"),
                        al_sym("rb0"),
                        al_sym("stk_bytes")
                      ),
                      sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("act")),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "acr_live_actors")),
                        int64_t{0},
                        int64_t{-1}
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("cap_b"), int64_t{-3}),
                          int64_t{0},
                          int64_t{-2}
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("cap_b"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("tp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("tc")))),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{40}, al_sym("cap_b")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{48}, al_sym("cap_e")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{56}, al_sym("cap_bump")),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{64}, int64_t{0}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("tp"), int64_t{72}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("ap"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("act")))),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{0}, al_sym("lid")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{8}, al_sym("widx")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{16}, int64_t{0}),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{32}, al_sym("tc")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{40}, al_sym("stk")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{48}, al_sym("stk_bytes")),
                    sexp(al_sym("store-rel"), al_sym("i64"), al_sym("ap"), int64_t{88}, int64_t{1}),
                    sexp(al_sym("store"), al_sym("val"), al_sym("ap"), int64_t{104}, al_sym("c_fn")),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{112}, int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("slab"), int64_t{0}),
                      sexp(al_sym("store"), al_sym("i64"), al_sym("ap"), int64_t{24}, int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("srsp"),
                            al_sym("i64"),
                            sexp(
                              al_sym("call"),
                              "rt_acr_init_tc",
                              al_sym("act"),
                              al_sym("w"),
                              al_sym("ns0"),
                              al_sym("rb0")
                            )
                          )
                        ),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("act")),
                          int64_t{24},
                          al_sym("srsp")
                        )
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_acr_tbl_insert", al_sym("act")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("wake_peer"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("need_wake"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(al_sym("call-void"), "rt_spin_lock", al_sym("w")),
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
                        al_sym("if"),
                        sexp(
                          al_sym("!="),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{8}),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("w")), int64_t{16})
                        ),
                        sexp(al_sym("set!"), al_sym("wake_peer"), int64_t{1})
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("need_wake"),
                        sexp(al_sym("call"), "rt_acr_claim_worker_wake_ex", al_sym("w"))
                      ),
                      sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("w")),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("need_wake"), int64_t{0}),
                        sexp(al_sym("call-void"), "rt_acr_signal_worker", al_sym("w"), al_sym("need_wake"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), al_sym("wake_peer"), int64_t{0}),
                          sexp(al_sym("=="), al_sym("need_wake"), int64_t{0})
                        ),
                        sexp(al_sym("call-void"), "rt_acr_wake_sleeping_peer", al_sym("w"))
                      )
                    ),
                    sexp(al_sym("ret"), int64_t{1})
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

/// Collect future completion, ownership and result-caching helpers.
// local
[[nodiscard]] AlVal xa_acr_par_worker_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_par_fut_worker",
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
            al_sym("thunk"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{40})
          ),
          sexp(
            al_sym("lo32"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{48})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("hi32"),
            al_sym("i64"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{56})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("cell"),
            al_sym("i64"),
            sexp(
              al_sym("or"),
              sexp(al_sym("and"), al_sym("lo32"), int64_t{4294967295LL}),
              sexp(al_sym("shl"), al_sym("hi32"), int64_t{32})
            )
          ),
          sexp(
            al_sym("res"),
            al_sym("val"),
            sexp(al_sym("call-rt"), "rt_b_xa_try", al_sym("thunk"))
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
          )
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("enc"), al_sym("i64")), sexp(al_sym("eok"), al_sym("i64"))),
          sexp(al_sym("call"), "rt_w2p_pool_try_enc", al_sym("payload"), al_sym("is_err")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("final_st"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("=="), al_sym("is_err"), int64_t{0}),
                    sexp(al_sym("!="), al_sym("eok"), int64_t{0})
                  ),
                  int64_t{1},
                  int64_t{2}
                )
              ),
              sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("cell"), int64_t{8})),
              sexp(al_sym("whead"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cell")),
              int64_t{40},
              al_sym("enc")
            ),
            sexp(
              al_sym("store-rel"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cell")),
              int64_t{0},
              al_sym("final_st")
            ),
            sexp(
              al_sym("set!"),
              al_sym("whead"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cell")),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("cell")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("cur"), al_sym("i64"), al_sym("whead"))),
              sexp(
                al_sym("while"),
                sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("wact"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
                    ),
                    sexp(
                      al_sym("nxt"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
                    )
                  ),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cur")),
                    int64_t{16},
                    int64_t{1}
                  ),
                  sexp(al_sym("call-void"), "rt_acr_wake_from_io", al_sym("wact")),
                  sexp(al_sym("call-void"), "rt_acr_desc_release", al_sym("wact")),
                  sexp(al_sym("set!"), al_sym("cur"), al_sym("nxt"))
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("cell")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_par_owner_key",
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
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("act"), int64_t{0}),
            al_sym("tc"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("shl"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("act")), int64_t{0}),
                int64_t{1}
              ),
              int64_t{1}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_par_can_cache",
      sexp(sexp(al_sym("fobj"), al_sym("i64")), sexp(al_sym("cell"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
          sexp(al_sym("ret"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cell"), int64_t{0}),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cell")),
                  int64_t{24}
                ),
                sexp(al_sym("call"), "rt_acr_par_owner_key")
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cell"), int64_t{64})),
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
      "rt_acr_par_cache_and_free",
      sexp(
        sexp(al_sym("fut"), al_sym("val")),
        sexp(al_sym("res"), al_sym("val")),
        sexp(al_sym("cell"), al_sym("i64")),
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
            sexp(al_sym("call"), "rt_acr_par_can_cache", al_sym("fobj0"), al_sym("cell")),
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
                  al_sym("cell")
                ),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cell"), int64_t{64})),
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
              sexp(al_sym("call-void"), "rt_w1s_fut_weak_unreg", al_sym("cell")),
              sexp(al_sym("call-void"), "rt_w2p_fut_release_blk", al_sym("cell"))
            )
          ),
          sexp(al_sym("ret"), al_sym("res"))
        )
      )
    )
  );
}

/// Collect the chunk entry and vector slicing helpers for parallel thunk execution.
// local
[[nodiscard]] AlVal xa_acr_par_chunk_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_par_run_chunk_entry",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("self"), al_sym("val"), sexp(al_sym("clo-self"))),
          sexp(
            al_sym("subv"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("self")), int64_t{4})
              ),
              int64_t{40}
            )
          ),
          sexp(
            al_sym("cnt"),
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
                al_sym("th"),
                al_sym("val"),
                sexp(
                  al_sym("loadx"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("subv")), int64_t{5})
                  ),
                  al_sym("i"),
                  int64_t{8},
                  int64_t{16}
                )
              ),
              sexp(al_sym("rv"), al_sym("val"), sexp(al_sym("call-clo"), al_sym("th")))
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
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_par_slice_vec",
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
                  sexp(al_sym("+"), al_sym("lo"), al_sym("i")),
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
                sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("i"), int64_t{8}))
              ),
              sexp(al_sym("val->i64"), al_sym("el"))
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    )
  );
}

/// Return the internal parallel worker and future support routines in manifest order.
// local
[[nodiscard]] AlVal xa_acr_par_helper_routines() {
  return xa_append_fast(
    xa_acr_par_spawn_routines(),
    xa_append_fast(xa_acr_par_worker_routines(), xa_acr_par_chunk_routines())
  );
}

/// Collect the public future creation and force routines.
// local
[[nodiscard]] AlVal xa_acr_par_future_abi() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_future",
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
        al_sym("call-void"),
        "rt_ext_bytes_prescan_no_host",
        sexp(al_sym("val->i64"), al_sym("thunk"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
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
      sexp(al_sym("call-void"), "rt_acr_ensure_sched"),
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
          al_sym("let"),
          sexp(
            sexp(
              al_sym("cell"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w2p_msg_alloc", int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("cell"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_gc_oom"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("owner"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_par_owner_key")),
              sexp(al_sym("cp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cell")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{0}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{8}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{16}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{24}, al_sym("owner")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{32}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{40}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{48}, int64_t{0}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{56}, int64_t{2}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("cp"), int64_t{64}, int64_t{0})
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
                  al_sym("cell"),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("wreg"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("wclo"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_alloc_clo",
                      sexp(al_sym("sym-addr"), "rt_acr_par_fut_worker"),
                      int64_t{0},
                      int64_t{3},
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
                  int64_t{48},
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("shl"),
                      sexp(al_sym("and"), al_sym("cell"), int64_t{4294967295LL}),
                      int64_t{3}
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
                  int64_t{56},
                  sexp(
                    al_sym("fix-word"),
                    sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("cell"), int64_t{32}), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("wclo")), int64_t{4}),
                    int64_t{40}
                  ),
                  sexp(al_sym("val->i64"), al_sym("thunk"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("sp_rc"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_acr_par_spawn_green", al_sym("wclo"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sp_rc"), int64_t{1}),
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
                        al_sym("cell")
                      ),
                      sexp(al_sym("ret"), al_sym("fval"))
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_fut_weak_unreg", al_sym("cell")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cell")),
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
                    sexp(al_sym("i64->ptr"), al_sym("cell")),
                    int64_t{16},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("cell")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("sp_rc"), int64_t{-2}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("call-void"),
                        "rt_fatal_str",
                        sexp(al_sym("data"), "acr_d_par_msg_xfer_cell")
                      ),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cell")),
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
                  sexp(al_sym("i64->ptr"), al_sym("cell")),
                  int64_t{16},
                  int64_t{0}
                ),
                sexp(al_sym("call-void"), "rt_w2p_msg_free", al_sym("cell"))
              )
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
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_force",
      sexp(sexp(al_sym("fut"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_par_msg_not_fut")),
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
              sexp(
                sexp(
                  al_sym("emsg"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                    int64_t{8}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_fatal_str", al_sym("emsg")),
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
                  sexp(al_sym("call"), "rt_acr_par_can_cache", al_sym("fobj0"), int64_t{0}),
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
              sexp(al_sym("cell"), al_sym("i64"), al_sym("st")),
              sexp(
                al_sym("cst"),
                al_sym("i64"),
                sexp(
                  al_sym("load-acq"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("cell")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("cst"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "acr_d_par_msg_sb_fut")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("act"), al_sym("i64"), sexp(al_sym("call"), "rt_acr_current_actor")),
                    sexp(
                      al_sym("wnode"),
                      al_sym("i64"),
                      sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{24}))
                    ),
                    sexp(al_sym("lk"), al_sym("i64"), sexp(al_sym("+"), al_sym("cell"), int64_t{8})),
                    sexp(al_sym("enqueued"), al_sym("i64"), int64_t{0})
                  ),
                  sexp(al_sym("call-void"), "rt_spin_lock", al_sym("lk")),
                  sexp(
                    al_sym("set!"),
                    al_sym("cst"),
                    sexp(
                      al_sym("load-acq"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("cell")),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("cst"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store-rel"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{216},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("xadd"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("act")),
                        int64_t{208},
                        int64_t{1}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("wnode")),
                        int64_t{0},
                        al_sym("act")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("wnode")),
                        int64_t{8},
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cell")),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("wnode")),
                        int64_t{16},
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("cell")),
                        int64_t{16},
                        al_sym("wnode")
                      ),
                      sexp(al_sym("set!"), al_sym("enqueued"), int64_t{1})
                    )
                  ),
                  sexp(al_sym("call-void"), "rt_spin_unlock", al_sym("lk")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("enqueued"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("while"),
                        sexp(
                          al_sym("=="),
                          sexp(
                            al_sym("load-acq"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("wnode")),
                            int64_t{16}
                          ),
                          int64_t{0}
                        ),
                        sexp(al_sym("call-void"), "rt_acr_park_wait_io", al_sym("act"))
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("cst"),
                        sexp(
                          al_sym("load-acq"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("cell")),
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
                  al_sym("enc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load-acq"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("cell")),
                    int64_t{40}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("cst"), int64_t{1}),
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
                    "rt_acr_par_cache_and_free",
                    al_sym("fut"),
                    al_sym("dv"),
                    al_sym("cell"),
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
                  "rt_acr_par_cache_and_free",
                  al_sym("fut"),
                  al_sym("emsg"),
                  al_sym("cell"),
                  int64_t{1}
                ),
                sexp(al_sym("call-void"), "rt_fatal_str", al_sym("emsg")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      )
    )
  );
}

/// Collect the vector and list parallel mapping entry points.
// local
[[nodiscard]] AlVal xa_acr_par_map_abi() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_pmap_vec",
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
          al_sym("call-void"),
          "rt_ext_bytes_prescan_no_host",
          sexp(al_sym("val->i64"), al_sym("fn"))
        ),
        sexp(al_sym("call-void"), "rt_ext_bytes_prescan_no_host", al_sym("wv")),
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
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("<"), al_sym("n"), int64_t{4})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                ),
                sexp(
                  al_sym("av"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{1})
                ),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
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
          ),
          sexp(al_sym("call-void"), "rt_acr_ensure_sched"),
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
              sexp(al_sym("nc0"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nw"), int64_t{2})),
              sexp(
                al_sym("nc1"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("nc0"), int64_t{2}),
                  int64_t{2},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("nc0"), int64_t{256}),
                    int64_t{256},
                    al_sym("nc0")
                  )
                )
              ),
              sexp(
                al_sym("nchunks"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("nc1"), al_sym("n")),
                  al_sym("n"),
                  al_sym("nc1")
                )
              ),
              sexp(
                al_sym("cfuts"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("nchunks"))
              ),
              sexp(al_sym("c"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("c"), al_sym("nchunks")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("lo"),
                    al_sym("i64"),
                    sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("c"), al_sym("n")), al_sym("nchunks"))
                  ),
                  sexp(
                    al_sym("hi"),
                    al_sym("i64"),
                    sexp(
                      al_sym("udiv"),
                      sexp(al_sym("*"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                      al_sym("nchunks")
                    )
                  ),
                  sexp(
                    al_sym("subv"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_acr_par_slice_vec", al_sym("v"), al_sym("lo"), al_sym("hi"))
                  ),
                  sexp(
                    al_sym("cclo"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_alloc_clo",
                      sexp(al_sym("sym-addr"), "rt_w2p_pmap_chunk_entry"),
                      int64_t{0},
                      int64_t{4},
                      sexp(nullptr)
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4})
                  ),
                  int64_t{56},
                  sexp(al_sym("fix-word"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("val"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4})
                  ),
                  int64_t{64},
                  sexp(
                    al_sym("fix-word"),
                    sexp(al_sym("shl"), sexp(al_sym("-"), al_sym("hi"), al_sym("lo")), int64_t{3})
                  )
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4}),
                    int64_t{40}
                  ),
                  sexp(al_sym("val->i64"), al_sym("fn"))
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4}),
                    int64_t{48}
                  ),
                  sexp(al_sym("val->i64"), al_sym("subv"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("f"), al_sym("val"), sexp(al_sym("call"), "rt_acr_future", al_sym("cclo")))),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cfuts")), int64_t{5}),
                      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("c"), int64_t{8}))
                    ),
                    sexp(al_sym("val->i64"), al_sym("f"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("hi0"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("n"), al_sym("nchunks"))),
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                ),
                sexp(
                  al_sym("av"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{1})
                ),
                sexp(al_sym("i"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("hi0")),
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
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("wp"), al_sym("i64"), al_sym("hi0")),
                  sexp(al_sym("ci"), al_sym("i64"), int64_t{1})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("ci"), al_sym("nchunks")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("f"),
                        al_sym("val"),
                        sexp(
                          al_sym("loadx"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cfuts")), int64_t{5})
                          ),
                          al_sym("ci"),
                          int64_t{8},
                          int64_t{16}
                        )
                      ),
                      sexp(al_sym("subres"), al_sym("val"), sexp(al_sym("call"), "rt_acr_force", al_sym("f"))),
                      sexp(
                        al_sym("sn"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("subres")), int64_t{5})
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
                                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("subres")), int64_t{5})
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
                            sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("wp"), int64_t{8}))
                          ),
                          sexp(al_sym("val->i64"), al_sym("el"))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1})),
                      sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
                )
              ),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_pmap",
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
        al_sym("call-void"),
        "rt_ext_bytes_prescan_no_host",
        sexp(al_sym("val->i64"), al_sym("fn"))
      ),
      sexp(
        al_sym("call-void"),
        "rt_ext_bytes_prescan_no_host",
        sexp(al_sym("val->i64"), al_sym("xs"))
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
          al_sym("if"),
          sexp(al_sym("<"), al_sym("cnt"), int64_t{4}),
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
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("cnt"))
            ),
            sexp(al_sym("c2"), al_sym("val"), al_sym("xs")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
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
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
                  sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                sexp(al_sym("val->i64"), al_sym("hd"))
              ),
              sexp(al_sym("set!"), al_sym("c2"), al_sym("tl"))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rv"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_acr_pmap_vec", al_sym("fn"), al_sym("v"))
              ),
              sexp(al_sym("acc"), al_sym("val"), sexp(nullptr)),
              sexp(al_sym("k"), al_sym("i64"), sexp(al_sym("-"), al_sym("cnt"), int64_t{1}))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">="), al_sym("k"), int64_t{0}),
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
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rv")), int64_t{5})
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
                  sexp(al_sym("call"), "rt_b_cons", al_sym("el"), al_sym("acc"))
                )
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("-"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("acc"))
          )
        )
      )
    )
  );
}

/// Provide the parallel map-reduce entry point.
// local
[[nodiscard]] AlVal xa_acr_par_fold_abi() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_pfold",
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
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("xs")), int64_t{7}),
        sexp(al_sym("ret"), al_sym("init"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("is_list"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("sub"), al_sym("i64"), int64_t{0}),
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
              al_sym("progn"),
              sexp(
                al_sym("set!"),
                al_sym("sub"),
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
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(al_sym("<"), al_sym("n"), int64_t{64})
          ),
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
        ),
        sexp(al_sym("call-void"), "rt_acr_ensure_sched"),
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
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5}),
                      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                    ),
                    sexp(al_sym("val->i64"), al_sym("hd"))
                  ),
                  sexp(al_sym("set!"), al_sym("c2"), al_sym("tl"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(al_sym("set!"), al_sym("coll"), al_sym("v")),
              sexp(al_sym("set!"), al_sym("sub"), int64_t{104})
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_acr_pfold_par",
            al_sym("map_fn"),
            al_sym("combine"),
            al_sym("init"),
            al_sym("coll"),
            al_sym("n"),
            al_sym("sub")
          )
        )
      )
    )
  );
}

/// Provide the chunk-group distribution of a large pfold.
// local
[[nodiscard]] AlVal xa_acr_par_fold_par() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_pfold_par",
      sexp(
        sexp(al_sym("map_fn"), al_sym("val")),
        sexp(al_sym("combine"), al_sym("val")),
        sexp(al_sym("init"), al_sym("val")),
        sexp(al_sym("coll"), al_sym("val")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("sub"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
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
          sexp(al_sym("max_g0"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nw"), int64_t{2})),
          sexp(
            al_sym("max_g"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("max_g0"), int64_t{2}),
              int64_t{2},
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("max_g0"), int64_t{256}),
                int64_t{256},
                al_sym("max_g0")
              )
            )
          ),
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
          sexp(
            al_sym("ngroups"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nchunks"), al_sym("max_g")),
              al_sym("max_g"),
              al_sym("nchunks")
            )
          ),
          sexp(
            al_sym("gfuts"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("ngroups"))
          ),
          sexp(al_sym("g"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("g"), al_sym("ngroups")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("c_lo"),
                al_sym("i64"),
                sexp(
                  al_sym("udiv"),
                  sexp(al_sym("*"), al_sym("g"), al_sym("nchunks")),
                  al_sym("ngroups")
                )
              ),
              sexp(
                al_sym("c_hi"),
                al_sym("i64"),
                sexp(
                  al_sym("udiv"),
                  sexp(al_sym("*"), sexp(al_sym("+"), al_sym("g"), int64_t{1}), al_sym("nchunks")),
                  al_sym("ngroups")
                )
              ),
              sexp(
                al_sym("e_lo"),
                al_sym("i64"),
                sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("c_lo"), al_sym("n")), al_sym("nchunks"))
              ),
              sexp(al_sym("g_coll"), al_sym("val"), al_sym("coll")),
              sexp(al_sym("base"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("g_coll"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_par_slice_vec",
                    al_sym("coll"),
                    al_sym("e_lo"),
                    sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("c_hi"), al_sym("n")), al_sym("nchunks"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("base"), al_sym("e_lo"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("gclo"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_alloc_clo",
                    sexp(al_sym("sym-addr"), "rt_acr_pfold_group_entry"),
                    int64_t{0},
                    int64_t{9},
                    sexp(nullptr)
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4})
                ),
                int64_t{72},
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("c_lo"), int64_t{3}))
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4})
                ),
                int64_t{80},
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("c_hi"), int64_t{3}))
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4})
                ),
                int64_t{88},
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4})
                ),
                int64_t{96},
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("nchunks"), int64_t{3}))
              ),
              sexp(
                al_sym("store"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4})
                ),
                int64_t{104},
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("base"), int64_t{3}))
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4}),
                  int64_t{40}
                ),
                sexp(al_sym("val->i64"), al_sym("map_fn"))
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4}),
                  int64_t{48}
                ),
                sexp(al_sym("val->i64"), al_sym("combine"))
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4}),
                  int64_t{56}
                ),
                sexp(al_sym("val->i64"), al_sym("init"))
              ),
              sexp(
                al_sym("call-void"),
                "rt_rem_slot",
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gclo")), int64_t{4}),
                  int64_t{64}
                ),
                sexp(al_sym("val->i64"), al_sym("g_coll"))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("f"), al_sym("val"), sexp(al_sym("call"), "rt_acr_future", al_sym("gclo")))),
                sexp(
                  al_sym("call-void"),
                  "rt_rem_slot",
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gfuts")), int64_t{5}),
                    sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("g"), int64_t{8}))
                  ),
                  sexp(al_sym("val->i64"), al_sym("f"))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("g"), sexp(al_sym("+"), al_sym("g"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("acc"), al_sym("val"), al_sym("init")),
            sexp(
              al_sym("av2"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{2})
            ),
            sexp(al_sym("c"), al_sym("i64"), int64_t{0}),
            sexp(
              al_sym("c0_hi"),
              al_sym("i64"),
              sexp(al_sym("udiv"), al_sym("nchunks"), al_sym("ngroups"))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("c"), al_sym("c0_hi")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("r"),
                  al_sym("val"),
                  sexp(
                    al_sym("call"),
                    "rt_acr_pfold_chunk_inline",
                    al_sym("map_fn"),
                    al_sym("combine"),
                    al_sym("init"),
                    al_sym("coll"),
                    al_sym("sub"),
                    sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("c"), al_sym("n")), al_sym("nchunks")),
                    sexp(
                      al_sym("udiv"),
                      sexp(al_sym("*"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                      al_sym("nchunks")
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("c"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("acc"), al_sym("r")),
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
                    sexp(al_sym("val->i64"), al_sym("r"))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("combine"), al_sym("av2"))
                  )
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("gi"), al_sym("i64"), int64_t{1})),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("gi"), al_sym("ngroups")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("rv"),
                    al_sym("val"),
                    sexp(
                      al_sym("call"),
                      "rt_acr_force",
                      sexp(
                        al_sym("loadx"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("gfuts")), int64_t{5})
                        ),
                        al_sym("gi"),
                        int64_t{8},
                        int64_t{16}
                      )
                    )
                  ),
                  sexp(
                    al_sym("k"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sar"),
                      sexp(
                        al_sym("val->i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rv")), int64_t{5})
                          ),
                          int64_t{16}
                        )
                      ),
                      int64_t{3}
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("udiv"),
                        sexp(al_sym("*"), sexp(al_sym("+"), al_sym("gi"), int64_t{1}), al_sym("nchunks")),
                        al_sym("ngroups")
                      ),
                      sexp(
                        al_sym("udiv"),
                        sexp(al_sym("*"), al_sym("gi"), al_sym("nchunks")),
                        al_sym("ngroups")
                      )
                    )
                  ),
                  sexp(al_sym("j"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("j"), al_sym("k")),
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
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rv")), int64_t{5})
                        ),
                        sexp(al_sym("+"), al_sym("j"), int64_t{2}),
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
                  sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("err"),
                        al_sym("val"),
                        sexp(
                          al_sym("load"),
                          al_sym("val"),
                          sexp(
                            al_sym("i64->ptr"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("rv")), int64_t{5})
                          ),
                          int64_t{24}
                        )
                      ),
                      sexp(
                        al_sym("emsg"),
                        al_sym("val"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("err")), int64_t{7}),
                            int64_t{2}
                          ),
                          al_sym("err"),
                          sexp(al_sym("call"), "rt_b_format_sexp", al_sym("err"))
                        )
                      )
                    ),
                    sexp(al_sym("call-void"), "rt_fatal_str", al_sym("emsg")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("gi"), sexp(al_sym("+"), al_sym("gi"), int64_t{1}))
            )
          ),
          sexp(al_sym("ret"), al_sym("acc"))
        )
      )
    )
  );
}

/// Provide the per-chunk folds of a large pfold.
// local
[[nodiscard]] AlVal xa_acr_par_fold_chunks() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_pfold_group_entry",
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
            al_sym("init"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{56})
          ),
          sexp(
            al_sym("coll"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{64})
          ),
          sexp(
            al_sym("c_lo"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{72})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("c_hi"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{80})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{88})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("nchunks"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(al_sym("val->i64"), sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{96})),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(
              al_sym("sar"),
              sexp(
                al_sym("val->i64"),
                sexp(al_sym("load"), al_sym("val"), al_sym("sp"), int64_t{104})
              ),
              int64_t{3}
            )
          ),
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_w2p_alloc_vec_nil",
              sexp(al_sym("+"), sexp(al_sym("-"), al_sym("c_hi"), al_sym("c_lo")), int64_t{2})
            )
          ),
          sexp(al_sym("c"), al_sym("i64"), al_sym("c_lo")),
          sexp(al_sym("k"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("c"), al_sym("c_hi")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("cclo"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_alloc_clo",
                  sexp(al_sym("sym-addr"), "rt_w2p_pfold_chunk_entry"),
                  int64_t{0},
                  int64_t{6},
                  sexp(nullptr)
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4})
              ),
              int64_t{72},
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("c"), al_sym("n")), al_sym("nchunks")),
                    al_sym("base")
                  ),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("val"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4})
              ),
              int64_t{80},
              sexp(
                al_sym("fix-word"),
                sexp(
                  al_sym("shl"),
                  sexp(
                    al_sym("-"),
                    sexp(
                      al_sym("udiv"),
                      sexp(al_sym("*"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                      al_sym("nchunks")
                    ),
                    al_sym("base")
                  ),
                  int64_t{3}
                )
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4}),
                int64_t{40}
              ),
              sexp(al_sym("val->i64"), al_sym("map_fn"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4}),
                int64_t{48}
              ),
              sexp(al_sym("val->i64"), al_sym("comb"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4}),
                int64_t{56}
              ),
              sexp(al_sym("val->i64"), al_sym("init"))
            ),
            sexp(
              al_sym("call-void"),
              "rt_rem_slot",
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4}),
                int64_t{64}
              ),
              sexp(al_sym("val->i64"), al_sym("coll"))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("res"),
                  al_sym("val"),
                  sexp(al_sym("call-rt"), "rt_b_xa_try", al_sym("cclo"))
                ),
                sexp(
                  al_sym("tag"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5})
                    ),
                    int64_t{16}
                  )
                ),
                sexp(
                  al_sym("payload"),
                  al_sym("val"),
                  sexp(
                    al_sym("load"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("res")), int64_t{5})
                    ),
                    int64_t{24}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("call"), "rt_w2p_is_ok_sym", al_sym("tag")), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                      int64_t{24}
                    ),
                    sexp(al_sym("val->i64"), al_sym("payload"))
                  ),
                  sexp(al_sym("set!"), al_sym("c"), al_sym("c_hi"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                      sexp(al_sym("+"), int64_t{32}, sexp(al_sym("*"), al_sym("k"), int64_t{8}))
                    ),
                    sexp(al_sym("val->i64"), al_sym("payload"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1})),
                  sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5})
          ),
          int64_t{16},
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("k"), int64_t{3}))
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_acr_pfold_chunk_inline",
      sexp(
        sexp(al_sym("map_fn"), al_sym("val")),
        sexp(al_sym("combine"), al_sym("val")),
        sexp(al_sym("init"), al_sym("val")),
        sexp(al_sym("coll"), al_sym("val")),
        sexp(al_sym("sub"), al_sym("i64")),
        sexp(al_sym("lo"), al_sym("i64")),
        sexp(al_sym("hi"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("acc"), al_sym("val"), al_sym("init")),
          sexp(
            al_sym("av1"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{1})
          ),
          sexp(
            al_sym("av2"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", int64_t{2})
          ),
          sexp(al_sym("i"), al_sym("i64"), al_sym("lo"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("hi")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("val"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sub"), int64_t{104}),
                  sexp(
                    al_sym("loadx"),
                    al_sym("val"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("coll")), int64_t{5})
                    ),
                    al_sym("i"),
                    int64_t{8},
                    int64_t{16}
                  ),
                  sexp(al_sym("call"), "rt_w2p_coll_elem", al_sym("coll"), al_sym("i"))
                )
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
                sexp(al_sym("val->i64"), al_sym("mv"))
              ),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(al_sym("call"), "rt_call_clo_task_vec", al_sym("combine"), al_sym("av2"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(al_sym("ret"), al_sym("acc"))
      )
    )
  );
}

/// Provide the parallel thunk-vector entry point.
// local
[[nodiscard]] AlVal xa_acr_par_run_abi() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_acr_par_run",
      sexp(sexp(al_sym("thunks"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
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
        sexp(al_sym("call-void"), "rt_ext_bytes_prescan_no_host", al_sym("wt")),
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
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(al_sym("=="), al_sym("n"), int64_t{1})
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
          ),
          sexp(al_sym("call-void"), "rt_acr_ensure_sched"),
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
              sexp(al_sym("max_dir0"), al_sym("i64"), sexp(al_sym("shl"), al_sym("nw"), int64_t{2})),
              sexp(
                al_sym("max_dir"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("max_dir0"), int64_t{16}),
                  int64_t{16},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("max_dir0"), int64_t{256}),
                    int64_t{256},
                    al_sym("max_dir0")
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("n"), al_sym("max_dir")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{1})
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
                      sexp(al_sym("f"), al_sym("val"), sexp(al_sym("call"), "rt_acr_future", al_sym("th")))
                    ),
                    sexp(
                      al_sym("call-void"),
                      "rt_rem_slot",
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("k"), int64_t{8}))
                      ),
                      sexp(al_sym("val->i64"), al_sym("f"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("th0"),
                      al_sym("val"),
                      sexp(
                        al_sym("load"),
                        al_sym("val"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("thunks")), int64_t{5})
                        ),
                        int64_t{16}
                      )
                    ),
                    sexp(
                      al_sym("r0"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_call_clo_task", al_sym("th0"), int64_t{0}, int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                      int64_t{16}
                    ),
                    sexp(al_sym("val->i64"), al_sym("r0"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("m"), al_sym("i64"), int64_t{1})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("m"), al_sym("n")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("f"),
                          al_sym("val"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5})
                            ),
                            al_sym("m"),
                            int64_t{8},
                            int64_t{16}
                          )
                        ),
                        sexp(al_sym("rm"), al_sym("val"), sexp(al_sym("call"), "rt_acr_force", al_sym("f")))
                      ),
                      sexp(
                        al_sym("call-void"),
                        "rt_rem_slot",
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{5}),
                          sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("m"), int64_t{8}))
                        ),
                        sexp(al_sym("val->i64"), al_sym("rm"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("m"), sexp(al_sym("+"), al_sym("m"), int64_t{1}))
                  )
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("nchunks"), al_sym("i64"), al_sym("max_dir")),
                sexp(
                  al_sym("cfuts"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("nchunks"))
                ),
                sexp(al_sym("c"), al_sym("i64"), int64_t{1})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("c"), al_sym("nchunks")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("lo"),
                      al_sym("i64"),
                      sexp(al_sym("udiv"), sexp(al_sym("*"), al_sym("c"), al_sym("n")), al_sym("nchunks"))
                    ),
                    sexp(
                      al_sym("hi"),
                      al_sym("i64"),
                      sexp(
                        al_sym("udiv"),
                        sexp(al_sym("*"), sexp(al_sym("+"), al_sym("c"), int64_t{1}), al_sym("n")),
                        al_sym("nchunks")
                      )
                    ),
                    sexp(
                      al_sym("subv"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_acr_par_slice_vec",
                        al_sym("thunks"),
                        al_sym("lo"),
                        al_sym("hi")
                      )
                    ),
                    sexp(
                      al_sym("cclo"),
                      al_sym("val"),
                      sexp(
                        al_sym("call"),
                        "rt_alloc_clo",
                        sexp(al_sym("sym-addr"), "rt_acr_par_run_chunk_entry"),
                        int64_t{0},
                        int64_t{1},
                        sexp(nullptr)
                      )
                    )
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cclo")), int64_t{4}),
                      int64_t{40}
                    ),
                    sexp(al_sym("val->i64"), al_sym("subv"))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("f"), al_sym("val"), sexp(al_sym("call"), "rt_acr_future", al_sym("cclo")))),
                    sexp(
                      al_sym("call-void"),
                      "rt_rem_slot",
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cfuts")), int64_t{5}),
                        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("c"), int64_t{8}))
                      ),
                      sexp(al_sym("val->i64"), al_sym("f"))
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("c"), sexp(al_sym("+"), al_sym("c"), int64_t{1}))
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("hi0"), al_sym("i64"), sexp(al_sym("udiv"), al_sym("n"), al_sym("nchunks"))),
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w2p_alloc_vec_nil", al_sym("n"))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("hi0")),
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
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("wp"), al_sym("i64"), al_sym("hi0")),
                    sexp(al_sym("ci"), al_sym("i64"), int64_t{1})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("ci"), al_sym("nchunks")),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(
                          al_sym("f"),
                          al_sym("val"),
                          sexp(
                            al_sym("loadx"),
                            al_sym("val"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("cfuts")), int64_t{5})
                            ),
                            al_sym("ci"),
                            int64_t{8},
                            int64_t{16}
                          )
                        ),
                        sexp(al_sym("subres"), al_sym("val"), sexp(al_sym("call"), "rt_acr_force", al_sym("f"))),
                        sexp(
                          al_sym("sn"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(
                              al_sym("i64->ptr"),
                              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("subres")), int64_t{5})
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
                                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("subres")), int64_t{5})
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
                              sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("wp"), int64_t{8}))
                            ),
                            sexp(al_sym("val->i64"), al_sym("el"))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("wp"), sexp(al_sym("+"), al_sym("wp"), int64_t{1})),
                        sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
                  )
                ),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          )
        )
      )
    )
  );
}

/// Return the public structured-parallelism ABI routines in manifest order.
// local
[[nodiscard]] AlVal xa_acr_par_abi_routines() {
  return xa_append_fast(
    xa_acr_par_future_abi(),
    xa_append_fast(
      xa_acr_par_map_abi(),
      xa_append_fast(
        xa_acr_par_fold_abi(),
        xa_append_fast(
          xa_acr_par_fold_par(),
          xa_append_fast(xa_acr_par_fold_chunks(), xa_acr_par_run_abi())
        )
      )
    )
  );
}

/// Return the complete list of trusted Alien-S v2 forms for the ACR structured parallelism module.
[[nodiscard]] AlVal xa_acr_par_forms() {
  return xa_acr_par_concat(
    al_list(
      xa_acr_par_data_forms(),
      xa_acr_par_helper_routines(),
      xa_acr_par_abi_routines()
    )
  );
}

/// Return the exact signature allowlist matching every (routine ...) in xa-acr-par-forms.
[[nodiscard]] AlVal xa_acr_par_expected_sigs() {
  return al_list(
    al_list("rt_acr_par_spawn_green", al_list("val"), al_list("i64")),
    al_list("rt_acr_par_fut_worker", nullptr, al_list("val")),
    al_list("rt_acr_par_owner_key", nullptr, al_list("i64")),
    al_list("rt_acr_par_can_cache", al_list("i64", "i64"), al_list("i64")),
    al_list(
      "rt_acr_par_cache_and_free",
      al_list("val", "val", "i64", "i64"),
      al_list("val")
    ),
    al_list("rt_acr_par_run_chunk_entry", nullptr, al_list("val")),
    al_list("rt_acr_par_slice_vec", al_list("val", "i64", "i64"), al_list("val")),
    al_list("rt_acr_future", al_list("val"), al_list("val")),
    al_list("rt_acr_force", al_list("val"), al_list("val")),
    al_list("rt_acr_pmap_vec", al_list("val", "val"), al_list("val")),
    al_list("rt_acr_pmap", al_list("val", "val"), al_list("val")),
    al_list("rt_acr_pfold", al_list("val", "val", "val", "val"), al_list("val")),
    al_list(
      "rt_acr_pfold_par",
      al_list("val", "val", "val", "val", "i64", "i64"),
      al_list("val")
    ),
    al_list("rt_acr_pfold_group_entry", nullptr, al_list("val")),
    al_list(
      "rt_acr_pfold_chunk_inline",
      al_list("val", "val", "val", "val", "i64", "i64", "i64"),
      al_list("val")
    ),
    al_list("rt_acr_par_run", al_list("val"), al_list("val"))
  );
}

/// Extend fn-lbl-map with first-class ACR parallel builtin closure mappings.
[[nodiscard]] AlVal xa_acr_par_bclo_fn_lbls(auto fn_lbl_map) {
  [[maybe_unused]] const auto _x_th_1 = fn_lbl_map;
  [[maybe_unused]] const auto _x_th_2 = xa_sb_put(
    "__acr_b_future",
    al_list("rt_acr_future", "rt_acr_clo_future", int64_t{1}),
    _x_th_1
  );
  [[maybe_unused]] const auto _x_th_3 = xa_sb_put(
    "__acr_b_force",
    al_list("rt_acr_force", "rt_acr_clo_force", int64_t{1}),
    _x_th_2
  );
  [[maybe_unused]] const auto _x_th_4 = xa_sb_put(
    "__acr_b_pmap",
    al_list("rt_acr_pmap", "rt_acr_clo_pmap", int64_t{2}),
    _x_th_3
  );
  [[maybe_unused]] const auto _x_th_5 = xa_sb_put(
    "__acr_b_pmap_vec",
    al_list("rt_acr_pmap_vec", "rt_acr_clo_pmap_vec", int64_t{2}),
    _x_th_4
  );
  [[maybe_unused]] const auto _x_th_6 = xa_sb_put(
    "__acr_b_pfold",
    al_list("rt_acr_pfold", "rt_acr_clo_pfold", int64_t{4}),
    _x_th_5
  );
  return xa_sb_put(
    "__acr_b_par_run",
    al_list("rt_acr_par_run", "rt_acr_clo_par_run", int64_t{1}),
    _x_th_6
  );
}

