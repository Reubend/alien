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

[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_pipes_form();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_fd_form();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_parent_state_form();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form();
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_result_form();

/// Piece 1 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_piece_1() {
  return sexp(
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{16}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("stdin_str")), int64_t{7}),
        int64_t{2}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_str"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("argv")), int64_t{7}),
        int64_t{1}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_pair"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Piece 2 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form; builds the char*[] argv (rt_w1s_argv_build) and constructs the top-level `(let* ...)` with same-shard sub-helpers for the pipe setup, fd/fork, parent I/O loop and result-build so each `def-` stays <= 140 LOC.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_piece_2() {
  return al_list(
    al_list(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("av_stk"),
          al_sym("i64"),
          sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{2064}))
        ),
        sexp(
          al_sym("av_buf"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w1s_argv_build", al_sym("argv"), al_sym("av_stk"))
        )
      ),
      xa_air_rt_w1s_rt_b_sys_exec_pipes_form()
    )
  );
}

/// `rt_b_sys_exec` pipes form: allocates p1/p2/p3 + r1, checks each `pipe2` result (cleaning up earlier fds on failure), then delegates the fd/fork/parent sequence to `-fd-form`.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_pipes_form() {
  return al_list(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("p1"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
      ),
      sexp(
        al_sym("p2"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
      ),
      sexp(
        al_sym("p3"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
      ),
      sexp(
        al_sym("r1"),
        al_sym("i64"),
        sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p1"), int64_t{524288})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("r1"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_w1s_io_err"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("r2"),
          al_sym("i64"),
          sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p2"), int64_t{524288})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("r2"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("sys-void"),
            al_sym("close"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{0})
            )
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("close"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{4})
            )
          ),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("r3"),
          al_sym("i64"),
          sexp(al_sym("sys"), al_sym("pipe2"), al_sym("p3"), int64_t{524288})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("r3"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("sys-void"),
            al_sym("close"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{0})
            )
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("close"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{4})
            )
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("close"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p2")), int64_t{0})
            )
          ),
          sexp(
            al_sym("sys-void"),
            al_sym("close"),
            sexp(
              al_sym("sext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p2")), int64_t{4})
            )
          ),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    xa_air_rt_w1s_rt_b_sys_exec_fd_form()
  );
}

/// `rt_b_sys_exec` fd/fork form: destructures the 6 fds from p1/p2/p3, clones a child (or posix_spawns on macOS), runs the full child path inline, and after the child case closes the three inherited fds and hands off to `-parent-state-form`.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_fd_form() {
  return al_list(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("in_rd"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{0})
        )
      ),
      sexp(
        al_sym("in_wr"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p1")), int64_t{4})
        )
      ),
      sexp(
        al_sym("out_rd"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p2")), int64_t{0})
        )
      ),
      sexp(
        al_sym("out_wr"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p2")), int64_t{4})
        )
      ),
      sexp(
        al_sym("err_rd"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p3")), int64_t{0})
        )
      ),
      sexp(
        al_sym("err_wr"),
        al_sym("i64"),
        sexp(
          al_sym("sext"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("p3")), int64_t{4})
        )
      ),
      sexp(
        al_sym("pid"),
        al_sym("i64"),
        sexp(
          al_sym("sys"),
          al_sym("clone"),
          int64_t{17},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("impl"),
      sexp(
        al_sym("darwin"),
        sexp(
          al_sym("set!"),
          al_sym("pid"),
          sexp(
            al_sym("call"),
            "rt_pal_spawn_exec_search",
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("av_buf")),
              int64_t{0}
            ),
            al_sym("av_buf"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_cli_envp")),
              int64_t{0}
            ),
            al_sym("in_rd"),
            al_sym("out_wr"),
            al_sym("err_wr")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("call"), "rt_w1s_exec_fail_p", al_sym("pid")),
            int64_t{0}
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("mb"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4608}))
              ),
              sexp(
                al_sym("ml"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1s_exec_fail_text",
                  al_sym("mb"),
                  int64_t{4608},
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("av_buf")),
                    int64_t{0}
                  )
                )
              )
            ),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd")),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_rd")),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_wr")),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("err_s"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("mb"), al_sym("ml"))
                ),
                sexp(
                  al_sym("l1"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_b_cons", al_sym("err_s"), sexp(nullptr))
                ),
                sexp(
                  al_sym("l2"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_b_cons", sexp(al_sym("data"), "rt_d_empty"), al_sym("l1"))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("call"),
                  "rt_b_cons",
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{127}, int64_t{3})),
                  al_sym("l2")
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("portable"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("pid"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_rd")),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_wr")),
        sexp(al_sym("call-void"), "rt_w1s_io_err"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("pid"), int64_t{0}),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("cmd0"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("av_buf")),
              int64_t{0}
            )
          ),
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
          sexp(
            al_sym("pbuf"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{512}))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_sig_dfl_child"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("in_rd"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{0}, int64_t{2}, int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("sys"), al_sym("dup3"), al_sym("in_rd"), int64_t{0}, int64_t{0}),
              int64_t{-4}
            ),
            sexp(al_sym("set!"), al_sym("in_rd"), al_sym("in_rd"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("out_wr"), int64_t{1}),
          sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{1}, int64_t{2}, int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("sys"), al_sym("dup3"), al_sym("out_wr"), int64_t{1}, int64_t{0}),
              int64_t{-4}
            ),
            sexp(al_sym("set!"), al_sym("out_wr"), al_sym("out_wr"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("err_wr"), int64_t{2}),
          sexp(al_sym("sys-void"), al_sym("fcntl"), int64_t{2}, int64_t{2}, int64_t{0}),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("=="),
              sexp(al_sym("sys"), al_sym("dup3"), al_sym("err_wr"), int64_t{2}, int64_t{0}),
              int64_t{-4}
            ),
            sexp(al_sym("set!"), al_sym("err_wr"), al_sym("err_wr"))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("in_rd")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("in_wr")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("out_rd")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("out_wr")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("err_rd")),
        sexp(al_sym("call-void"), "rt_w1s_close_gt2", al_sym("err_wr")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("has_slash"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("clen"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(
              al_sym("and"),
              sexp(al_sym("<"), al_sym("clen"), int64_t{480}),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                    al_sym("clen")
                  )
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                    al_sym("clen")
                  )
                ),
                int64_t{47}
              ),
              sexp(al_sym("set!"), al_sym("has_slash"), int64_t{1})
            ),
            sexp(al_sym("set!"), al_sym("clen"), sexp(al_sym("+"), al_sym("clen"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
            sexp(
              al_sym("sys-void"),
              al_sym("execve"),
              al_sym("cmd0"),
              al_sym("av_buf"),
              al_sym("envp")
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("clen"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "rt_d_w1s_usrbin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "rt_d_w1s_bin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                ),
                sexp(
                  al_sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  sexp(al_sym("data"), "rt_d_w1s_usrlocbin"),
                  al_sym("cmd0"),
                  al_sym("pbuf"),
                  al_sym("av_buf"),
                  al_sym("envp")
                )
              )
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_write_cstr",
            int64_t{2},
            sexp(al_sym("data"), "rt_d_w1s_sexec_pre")
          ),
          sexp(al_sym("call-void"), "rt_write_all", int64_t{2}, al_sym("cmd0"), al_sym("clen")),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "rt_d_w1s_sexec_post2")
            ),
            sexp(
              al_sym("call-void"),
              "rt_write_cstr",
              int64_t{2},
              sexp(al_sym("data"), "rt_d_w1s_sexec_post")
            )
          ),
          sexp(al_sym("call-void"), "rt_write_cstr", int64_t{2}, sexp(al_sym("data"), "rt_d_nl")),
          sexp(al_sym("sys-void"), al_sym("exit_group"), int64_t{127})
        )
      )
    ),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_rd")),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_wr")),
    sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_wr")),
    xa_air_rt_w1s_rt_b_sys_exec_parent_state_form()
  );
}

/// `rt_b_sys_exec` parent-state form: binds every parent-side state slot (stdin cursor, open flags, mmapped out/err buffers, grow_rc, pfd/wst), runs the poll pump, cleans leftover fds, handles grow_rc<0, reaps the child, and hands off to `-result-form`.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_parent_state_form() {
  return al_list(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("sobj0"),
        al_sym("i64"),
        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("stdin_str")), int64_t{2})
      ),
      sexp(
        al_sym("sin_len"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sobj0")),
          int64_t{8}
        )
      ),
      sexp(al_sym("sin_off"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("in_open"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("out_open"), al_sym("i64"), int64_t{1}),
      sexp(al_sym("err_open"), al_sym("i64"), int64_t{1}),
      sexp(
        al_sym("out_buf"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
      ),
      sexp(al_sym("out_used"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("out_cap"), al_sym("i64"), int64_t{65536}),
      sexp(
        al_sym("err_buf"),
        al_sym("i64"),
        sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
      ),
      sexp(al_sym("err_used"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("err_cap"), al_sym("i64"), int64_t{65536}),
      sexp(al_sym("grow_rc"), al_sym("i64"), int64_t{0}),
      sexp(
        al_sym("pfd"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{24}))
      ),
      sexp(
        al_sym("wst"),
        al_sym("i64"),
        sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym(">"), al_sym("sin_len"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("fcntl"), al_sym("in_wr"), int64_t{4}, int64_t{2048}),
        sexp(al_sym("set!"), al_sym("in_open"), int64_t{1})
      ),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr"))
    ),
    al_list(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<="), al_sym("out_buf"), int64_t{0}),
        sexp(al_sym("<="), al_sym("err_buf"), int64_t{0})
      ),
      sexp(al_sym("set!"), al_sym("grow_rc"), int64_t{-1}),
      xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form()
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("in_open"), int64_t{0}),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("out_open"), int64_t{0}),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("err_open"), int64_t{0}),
      sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_rd"))
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("grow_rc"), int64_t{0}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("sys-void"), al_sym("kill"), al_sym("pid"), int64_t{9}),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("sys"),
              al_sym("wait4"),
              al_sym("pid"),
              al_sym("wst"),
              int64_t{0},
              int64_t{0}
            ),
            int64_t{-4}
          ),
          sexp(al_sym("set!"), al_sym("grow_rc"), al_sym("grow_rc"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("out_buf"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out_buf"), al_sym("out_cap"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("err_buf"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("err_buf"), al_sym("err_cap"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("grow_rc"), int64_t{-2}),
          sexp(al_sym("call-void"), "rt_w1s_fatal_sb_mem"),
          sexp(al_sym("call-void"), "rt_w1s_io_err")
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), al_sym("wst")),
      int64_t{0},
      int64_t{0}
    ),
    sexp(
      al_sym("while"),
      sexp(
        al_sym("=="),
        sexp(
          al_sym("sys"),
          al_sym("wait4"),
          al_sym("pid"),
          al_sym("wst"),
          int64_t{0},
          int64_t{0}
        ),
        int64_t{-4}
      ),
      sexp(al_sym("set!"), al_sym("pid"), al_sym("pid"))
    ),
    xa_air_rt_w1s_rt_b_sys_exec_result_form()
  );
}

/// `rt_b_sys_exec` poll-pump form: drains stdin into `in_wr`, reads stdout/stderr through `rt_w1s_grow_buf`-backed buffers until all three fds are closed, and records a negative `grow_rc` on allocator failure.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form() {
  return sexp(
    al_sym("while"),
    sexp(
      al_sym("!="),
      sexp(al_sym("or"), al_sym("out_open"), al_sym("err_open"), al_sym("in_open")),
      int64_t{0}
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{0},
      sexp(
        al_sym("trunc"),
        al_sym("i32"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("out_open"), int64_t{0}),
          al_sym("out_rd"),
          int64_t{-1}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i16"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{4},
      sexp(
        al_sym("trunc"),
        al_sym("i16"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("out_open"), int64_t{0}),
          int64_t{1},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i16"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{6},
      sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{8},
      sexp(
        al_sym("trunc"),
        al_sym("i32"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("err_open"), int64_t{0}),
          al_sym("err_rd"),
          int64_t{-1}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i16"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{12},
      sexp(
        al_sym("trunc"),
        al_sym("i16"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("err_open"), int64_t{0}),
          int64_t{1},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i16"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{14},
      sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
    ),
    sexp(
      al_sym("store"),
      al_sym("i32"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{16},
      sexp(
        al_sym("trunc"),
        al_sym("i32"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("in_open"), int64_t{0}),
          al_sym("in_wr"),
          int64_t{-1}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i16"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{20},
      sexp(
        al_sym("trunc"),
        al_sym("i16"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("in_open"), int64_t{0}),
          int64_t{4},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("store"),
      al_sym("i16"),
      sexp(al_sym("i64->ptr"), al_sym("pfd")),
      int64_t{22},
      sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("prc"),
          al_sym("i64"),
          sexp(
            al_sym("sys"),
            al_sym("ppoll"),
            al_sym("pfd"),
            int64_t{3},
            int64_t{0},
            int64_t{0},
            int64_t{8}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
        sexp(al_sym("continue"))
      ),
      sexp(al_sym("if"), sexp(al_sym("<"), al_sym("prc"), int64_t{0}), sexp(al_sym("break"))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("in_open"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), al_sym("pfd")),
                  int64_t{22}
                )
              ),
              int64_t{65535}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rem_in"),
              al_sym("i64"),
              sexp(al_sym("-"), al_sym("sin_len"), al_sym("sin_off"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("rem_in"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
              sexp(al_sym("set!"), al_sym("in_open"), int64_t{0})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("wrc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("write"),
                    al_sym("in_wr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("stdin_str")), int64_t{2}),
                      int64_t{16},
                      al_sym("sin_off")
                    ),
                    al_sym("rem_in")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("!="), al_sym("wrc"), int64_t{-4}),
                  sexp(al_sym("!="), al_sym("wrc"), int64_t{-11})
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), al_sym("wrc"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
                    sexp(al_sym("set!"), al_sym("in_open"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("sin_off"),
                      sexp(al_sym("+"), al_sym("sin_off"), al_sym("wrc"))
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("sin_off"), al_sym("sin_len")),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("sys-void"), al_sym("close"), al_sym("in_wr")),
                        sexp(al_sym("set!"), al_sym("in_open"), int64_t{0})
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
          al_sym("and"),
          sexp(al_sym("!="), al_sym("out_open"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("pfd")), int64_t{6})
              ),
              int64_t{65535}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("out_used"), int64_t{4096}),
              al_sym("out_cap")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_grow_buf",
                    al_sym("out_buf"),
                    al_sym("out_used"),
                    al_sym("out_cap"),
                    al_sym("err_cap")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("grow_rc"), al_sym("nb")),
                  sexp(al_sym("break"))
                )
              ),
              sexp(al_sym("set!"), al_sym("out_buf"), al_sym("nb")),
              sexp(
                al_sym("set!"),
                al_sym("out_cap"),
                sexp(al_sym("shl"), al_sym("out_cap"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rrc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("read"),
                  al_sym("out_rd"),
                  sexp(al_sym("+"), al_sym("out_buf"), al_sym("out_used")),
                  int64_t{4096}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rrc"), int64_t{-4}),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("rrc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("out_rd")),
                  sexp(al_sym("set!"), al_sym("out_open"), int64_t{0})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("out_used"),
                  sexp(al_sym("+"), al_sym("out_used"), al_sym("rrc"))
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
          sexp(al_sym("!="), al_sym("err_open"), int64_t{0}),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i16"),
                  sexp(al_sym("i64->ptr"), al_sym("pfd")),
                  int64_t{14}
                )
              ),
              int64_t{65535}
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("u>"),
              sexp(al_sym("+"), al_sym("err_used"), int64_t{4096}),
              al_sym("err_cap")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_grow_buf",
                    al_sym("err_buf"),
                    al_sym("err_used"),
                    al_sym("err_cap"),
                    al_sym("out_cap")
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("nb"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("grow_rc"), al_sym("nb")),
                  sexp(al_sym("break"))
                )
              ),
              sexp(al_sym("set!"), al_sym("err_buf"), al_sym("nb")),
              sexp(
                al_sym("set!"),
                al_sym("err_cap"),
                sexp(al_sym("shl"), al_sym("err_cap"), int64_t{1})
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rrc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("read"),
                  al_sym("err_rd"),
                  sexp(al_sym("+"), al_sym("err_buf"), al_sym("err_used")),
                  int64_t{4096}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rrc"), int64_t{-4}),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("rrc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("err_rd")),
                  sexp(al_sym("set!"), al_sym("err_open"), int64_t{0})
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("err_used"),
                  sexp(al_sym("+"), al_sym("err_used"), al_sym("rrc"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// `rt_b_sys_exec` result form: decodes the wait4 status into (status, sig, code), enforces output-size/sandbox caps, publishes the mmapped out/err buffers to the tc GC slots, and tail-cons-returns `(code out_s err_s)`.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_result_form() {
  return sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("status"),
        al_sym("i64"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("sext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("wst")), int64_t{0})
          ),
          int64_t{65535}
        )
      ),
      sexp(al_sym("sig"), al_sym("i64"), sexp(al_sym("and"), al_sym("status"), int64_t{127})),
      sexp(
        al_sym("code"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sig"), int64_t{0}),
          sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("status"), int64_t{8}), int64_t{255}),
          sexp(al_sym("-"), int64_t{0}, al_sym("sig"))
        )
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("u>"), al_sym("out_used"), int64_t{536870880}),
        sexp(al_sym("u>"), al_sym("err_used"), int64_t{536870880})
      ),
      sexp(
        al_sym("progn"),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("out_buf"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out_buf"), al_sym("out_cap"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("err_buf"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("err_buf"), al_sym("err_cap"))
        ),
        sexp(al_sym("call-void"), "rt_prim_oob"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("need"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("out_used"), al_sym("err_used"), int64_t{256})
          ),
          sexp(
            al_sym("used_sb"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("hp-get")),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                int64_t{0}
              )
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
            sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
            sexp(al_sym("u>"), al_sym("need"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb")))
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("out_buf"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out_buf"), al_sym("out_cap"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("err_buf"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("err_buf"), al_sym("err_cap"))
            ),
            sexp(al_sym("call-void"), "rt_w1s_fatal_sb_mem"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("=="), al_sym("err_used"), int64_t{0}),
          sexp(al_sym(">"), al_sym("err_buf"), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("err_buf"), al_sym("err_cap")),
          sexp(al_sym("set!"), al_sym("err_buf"), int64_t{0})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("out_buf"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
            int64_t{0},
            al_sym("out_buf")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
            int64_t{0},
            al_sym("out_cap")
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("err_buf"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65504})),
            int64_t{0},
            al_sym("err_buf")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65512})),
            int64_t{0},
            al_sym("err_cap")
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("out_s"),
            al_sym("val"),
            sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("out_buf"), al_sym("out_used"))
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
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("out_buf"), int64_t{0}),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("out_buf"), al_sym("out_cap"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("err_s"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("err_used"), int64_t{0}),
                sexp(al_sym("data"), "rt_d_empty"),
                sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("err_buf"), al_sym("err_used"))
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
            sexp(al_sym(">"), al_sym("err_buf"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("err_buf"), al_sym("err_cap"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("l1"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("err_s"), sexp(nullptr))
              ),
              sexp(
                al_sym("l2"),
                al_sym("val"),
                sexp(al_sym("call"), "rt_b_cons", al_sym("out_s"), al_sym("l1"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_b_cons",
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("code"), int64_t{3})),
              al_sym("l2")
            )
          )
        )
      )
    )
  );
}

/// Rebuilds the oversized `rt_b_sys_exec` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_rt_b_sys_exec_form() {
  return al_append(al_append(sexp(
    al_sym("routine"),
    "rt_b_sys_exec",
    sexp(sexp(al_sym("argv"), al_sym("val")), sexp(al_sym("stdin_str"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val"))
  ), xa_air_rt_w1s_rt_b_sys_exec_piece_1()), xa_air_rt_w1s_rt_b_sys_exec_piece_2());
}

/// Part 1 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 10 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_io_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("tailcall"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_io"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_chk_cap",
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
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sb_tick",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_sandbox_tick")
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_str_check_no_nul",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
          sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_err_not_str"), sexp(al_sym("ret")))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
            ),
            sexp(al_sym("base"), al_sym("i64"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("q"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("i"))),
                    int64_t{0}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("-"), al_sym("q"), int64_t{72340172838076673LL}),
                      sexp(al_sym("xor"), al_sym("q"), int64_t{-1})
                    ),
                    int64_t{-9187201950435737472LL}
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_w1s_io_err"), sexp(al_sym("ret")))
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("slen")),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("base")),
                    al_sym("i")
                  )
                ),
                int64_t{0}
              ),
              sexp(al_sym("progn"), sexp(al_sym("call-void"), "rt_w1s_io_err"), sexp(al_sym("ret")))
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_file_str_storage",
      sexp(sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_w1s_pfree_large_alloc", al_sym("sz"))
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_str_alloc_large",
      sexp(
        sexp(al_sym("nbytes"), al_sym("i64")),
        sexp(al_sym("file_snapshot"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("nbytes"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("nbytes"), int64_t{536870888})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_prim_oob"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("nbytes"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("totb"),
            al_sym("i64"),
            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("nbytes"), int64_t{24}), int64_t{-8})
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("file_snapshot"), int64_t{0}),
              sexp(al_sym("call"), "rt_w1s_file_str_storage", al_sym("totb")),
              sexp(al_sym("call"), "rt_alloc", al_sym("totb"))
            )
          ),
          sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("pp"),
          int64_t{0},
          sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{16})
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("nbytes")),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("pp"),
          sexp(al_sym("+"), int64_t{16}, al_sym("nbytes")),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{2}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_str_from_buf",
      sexp(sexp(al_sym("buf"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("n"), int64_t{0}),
        sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("val"),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("n"), int64_t{67108864}),
              sexp(al_sym("call"), "rt_w1s_str_alloc_large", al_sym("n"), int64_t{0}),
              sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))
            )
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(al_sym("i64->ptr"), al_sym("buf")),
          al_sym("n")
        ),
        sexp(al_sym("ret"), al_sym("out"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_str_from_cstr",
      sexp(sexp(al_sym("p"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("n"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("n"))
            ),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
        ),
        sexp(al_sym("tailcall"), "rt_w1s_str_from_buf", al_sym("p"), al_sym("n"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_write_all_chk",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("off"), al_sym("i64"), int64_t{0})),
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
                  al_sym("write"),
                  al_sym("fd"),
                  sexp(al_sym("+"), al_sym("buf"), al_sym("off")),
                  sexp(al_sym("-"), al_sym("n"), al_sym("off"))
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
              sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{-1})
            ),
            sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
          )
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_out_oflags",
      sexp(sexp(al_sym("sb"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
        sexp(al_sym("ret"), int64_t{526913})
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("linux-kernel"), sexp(al_sym("ret"), int64_t{524353})),
        sexp(al_sym("portable"), sexp(al_sym("ret"), int64_t{524865}))
      )
    )
  );
}

/// Part 2 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_trunc_tail",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("wrc"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("linux-kernel"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("wrc"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("zrc"), al_sym("i64"), int64_t{-4})),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), al_sym("zrc"), int64_t{-4}),
                sexp(
                  al_sym("set!"),
                  al_sym("zrc"),
                  sexp(al_sym("sys"), al_sym("ftruncate"), al_sym("fd"), int64_t{0})
                )
              ),
              sexp(al_sym("ret"), al_sym("wrc"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(
                al_sym("set!"),
                al_sym("rc"),
                sexp(al_sym("sys"), al_sym("ftruncate"), al_sym("fd"), al_sym("n"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("src"), int64_t{0}),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0}),
                    int64_t{61440}
                  ),
                  int64_t{32768}
                )
              ),
              sexp(al_sym("ret"), int64_t{0})
            ),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("ret"), al_sym("wrc")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_mmap_anon",
      sexp(sexp(al_sym("nbytes"), al_sym("i64")), sexp(al_sym("noreserve"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("flags"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("noreserve"), int64_t{0}),
              int64_t{16418},
              int64_t{34}
            )
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mmap"),
              int64_t{0},
              al_sym("nbytes"),
              int64_t{3},
              al_sym("flags"),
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
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(al_sym("ret"), al_sym("m"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_grow_buf",
      sexp(
        sexp(al_sym("old_p"), al_sym("i64")),
        sexp(al_sym("used"), al_sym("i64")),
        sexp(al_sym("cap"), al_sym("i64")),
        sexp(al_sym("other_cap"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("ncap"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(
                al_sym("used_sb"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("hp-get")),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                    int64_t{0}
                  )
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
              sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
              sexp(al_sym("ret"), int64_t{-2})
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>"), al_sym("ncap"), al_sym("rem")),
                  sexp(al_sym("u>"), al_sym("other_cap"), al_sym("rem")),
                  sexp(
                    al_sym("u>"),
                    sexp(al_sym("+"), al_sym("ncap"), al_sym("other_cap")),
                    al_sym("rem")
                  )
                ),
                sexp(al_sym("ret"), int64_t{-2})
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("nbuf"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1s_mmap_anon", al_sym("ncap"), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("used"), int64_t{0}),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("nbuf")),
              sexp(al_sym("i64->ptr"), al_sym("old_p")),
              al_sym("used")
            )
          ),
          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("old_p"), al_sym("cap")),
          sexp(al_sym("ret"), al_sym("nbuf"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_read_stream",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("sbuf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4096})),
          sexp(al_sym("off"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
          int64_t{0},
          sexp(al_sym("+"), al_sym("fd"), int64_t{1})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("sb_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("sbuf")))),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("off"), int64_t{4096}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("read"),
                    al_sym("fd"),
                    sexp(al_sym("+"), al_sym("sb_i"), al_sym("off")),
                    sexp(al_sym("-"), int64_t{4096}, al_sym("off"))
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
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                    int64_t{0},
                    int64_t{0}
                  ),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("off"), int64_t{0}),
                    sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty")),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("sb_i"), al_sym("off"))
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{67112960}, int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), al_sym("m"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
              int64_t{0},
              al_sym("m")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
              int64_t{0},
              int64_t{67112960}
            ),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("m")),
              al_sym("sbuf"),
              al_sym("off")
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("rem"), al_sym("i64"), sexp(al_sym("-"), int64_t{67108865}, al_sym("off"))),
                  sexp(
                    al_sym("chunk"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("rem"), int64_t{65536}),
                      int64_t{65536},
                      al_sym("rem")
                    )
                  ),
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("read"),
                      al_sym("fd"),
                      sexp(al_sym("+"), al_sym("m"), al_sym("off")),
                      al_sym("chunk")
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
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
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
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), int64_t{67112960}),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                    sexp(al_sym("call-void"), "rt_w1s_io_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
                sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("off"), int64_t{67108864}),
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
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), int64_t{67112960}),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                    sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_rf_toolarge")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
              int64_t{0},
              int64_t{0}
            ),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("s"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("m"), al_sym("off"))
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
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("m"), int64_t{67112960}),
              sexp(al_sym("ret"), al_sym("s"))
            )
          )
        )
      )
    )
  );
}

/// Part 3 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_stat_at",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("cpath"), al_sym("i64")),
        sexp(al_sym("stx_flags"), al_sym("i64")),
        sexp(al_sym("fstat_flags"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("android"),
          sexp(
            al_sym("tailcall"),
            "rt_w1s_fstatat_out",
            al_sym("dirfd"),
            al_sym("cpath"),
            al_sym("fstat_flags"),
            al_sym("out")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{256})),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("statx"),
                  al_sym("dirfd"),
                  al_sym("cpath"),
                  al_sym("stx_flags"),
                  int64_t{2047},
                  sexp(al_sym("ptr->i64"), al_sym("buf"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("out"),
                  int64_t{0},
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i16"), al_sym("buf"), int64_t{28})
                    ),
                    int64_t{65535}
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("out"),
                  int64_t{8},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{40})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("out"),
                  int64_t{16},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{112})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("out"),
                  int64_t{24},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{32})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("out"),
                  int64_t{32},
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("buf"), int64_t{136})
                      ),
                      int64_t{32}
                    ),
                    sexp(
                      al_sym("and"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i32"), al_sym("buf"), int64_t{140})
                      ),
                      int64_t{4294967295LL}
                    )
                  )
                ),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{-38}),
                sexp(al_sym("=="), al_sym("rc"), int64_t{-1})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_w1s_fstatat_out",
                al_sym("dirfd"),
                al_sym("cpath"),
                al_sym("fstat_flags"),
                al_sym("out")
              )
            ),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fstatat_out",
      sexp(
        sexp(al_sym("dirfd"), al_sym("i64")),
        sexp(al_sym("cpath"), al_sym("i64")),
        sexp(al_sym("fstat_flags"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{256})),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("newfstatat"),
              al_sym("dirfd"),
              al_sym("cpath"),
              sexp(al_sym("ptr->i64"), al_sym("buf")),
              al_sym("fstat_flags")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("rc"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("st_dev"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{0})
            ),
            sexp(
              al_sym("maj"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), sexp(al_sym("shr"), al_sym("st_dev"), int64_t{8}), int64_t{4095}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), al_sym("st_dev"), int64_t{32}),
                  int64_t{4294963200LL}
                )
              )
            ),
            sexp(
              al_sym("min"),
              al_sym("i64"),
              sexp(
                al_sym("or"),
                sexp(al_sym("and"), al_sym("st_dev"), int64_t{255}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("shr"), al_sym("st_dev"), int64_t{12}),
                  int64_t{4294967040LL}
                )
              )
            ),
            sexp(
              al_sym("mode"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("buf"), int64_t{24})
                  ),
                  int64_t{4294967295LL}
                ),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("buf"), int64_t{16})
                  ),
                  int64_t{4294967295LL}
                )
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("out"), int64_t{0}, al_sym("mode")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("out"),
            int64_t{8},
            sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{48})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("out"),
            int64_t{16},
            sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{88})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("out"),
            int64_t{24},
            sexp(al_sym("load"), al_sym("i64"), al_sym("buf"), int64_t{8})
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("out"),
            int64_t{32},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("maj"), int64_t{32}), al_sym("min"))
          ),
          sexp(al_sym("ret"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_stat_fd",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("out"), al_sym("ptr"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ps"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_fstat",
                  al_sym("fd"),
                  sexp(al_sym("ptr->i64"), al_sym("ps"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("rc"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{0},
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("ps"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{8},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ps"), int64_t{8})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ps"), int64_t{16})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{24},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ps"), int64_t{32})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{32},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ps"), int64_t{40})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("emp_c"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_empty")),
                    int64_t{2}
                  ),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1s_stat_at",
              al_sym("fd"),
              al_sym("emp_c"),
              int64_t{4096},
              int64_t{4096},
              al_sym("out")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_stat_path",
      sexp(
        sexp(al_sym("cpath"), al_sym("i64")),
        sexp(al_sym("nofollow"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("ptr"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ps"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_pal_stat",
                  al_sym("cpath"),
                  al_sym("nofollow"),
                  sexp(al_sym("ptr->i64"), al_sym("ps"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("rc"))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{0},
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("ps"), int64_t{0})
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{8},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ps"), int64_t{8})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{16},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ps"), int64_t{16})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{24},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ps"), int64_t{32})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("out"),
              int64_t{32},
              sexp(al_sym("load"), al_sym("i64"), al_sym("ps"), int64_t{40})
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("stx_fl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("nofollow"), int64_t{0}),
                  int64_t{2304},
                  int64_t{2048}
                )
              ),
              sexp(
                al_sym("fstat_fl"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("nofollow"), int64_t{0}),
                  int64_t{256},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1s_stat_at",
              int64_t{-100},
              al_sym("cpath"),
              al_sym("stx_fl"),
              al_sym("fstat_fl"),
              al_sym("out")
            )
          )
        )
      )
    )
  );
}

/// Part 4 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_read_file",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{2}),
              int64_t{2}
            ),
            sexp(al_sym("call-void"), "rt_sb_cap_err")
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("oflags"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                int64_t{524288},
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                  int64_t{2048},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("openat"),
                int64_t{-100},
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                  int64_t{16}
                ),
                al_sym("oflags"),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
              ),
              sexp(
                al_sym("mode"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                )
              ),
              sexp(
                al_sym("fsize"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{16384})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{32768}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                    sexp(al_sym("call-void"), "rt_w1s_io_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(al_sym("tailcall"), "rt_w1s_read_stream", al_sym("fd"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("fsize"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                    sexp(al_sym("ret"), sexp(al_sym("data"), "rt_d_empty"))
                  )
                ),
                sexp(al_sym("tailcall"), "rt_w1s_read_stream", al_sym("fd"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("fsize"), int64_t{268435456}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("fsize"), int64_t{24}), int64_t{-8})
                  ),
                  sexp(
                    al_sym("used_sb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("hp-get")),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0}
                      )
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
                    sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
                    sexp(al_sym("u>"), al_sym("totb"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb")))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                    sexp(al_sym("call-void"), "rt_w1s_fatal_sb_mem"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                int64_t{0},
                sexp(al_sym("+"), al_sym("fd"), int64_t{1})
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("out"),
                    al_sym("val"),
                    sexp(al_sym("call"), "rt_w1s_str_alloc_large", al_sym("fsize"), int64_t{1})
                  ),
                  sexp(al_sym("off"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("off"), al_sym("fsize")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("buf"),
                        al_sym("i64"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                          int64_t{16},
                          al_sym("off")
                        )
                      ),
                      sexp(
                        al_sym("rc"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sys"),
                          al_sym("read"),
                          al_sym("fd"),
                          al_sym("buf"),
                          sexp(al_sym("-"), al_sym("fsize"), al_sym("off"))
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
                      sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                          int64_t{0},
                          int64_t{0}
                        ),
                        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                        sexp(al_sym("call-void"), "rt_w1s_io_err"),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    ),
                    sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
                    sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("off"), al_sym("fsize")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("oo"),
                        al_sym("i64"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                      )
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("oo")),
                      int64_t{8},
                      al_sym("off")
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                      al_sym("off"),
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(al_sym("ret"), al_sym("out"))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_write_file",
      sexp(sexp(al_sym("path"), al_sym("val")), sexp(al_sym("content"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{7}),
          int64_t{2}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("content")), int64_t{7}),
          int64_t{2}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(
            al_sym("oflags"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              int64_t{524865},
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                int64_t{2048},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              int64_t{-100},
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("oflags"),
              int64_t{420}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
              ),
              sexp(
                al_sym("mode"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{32768})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("co"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("content")), int64_t{2})
            ),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("co")), int64_t{8})
            ),
            sexp(
              al_sym("wrc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_write_all_chk",
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("co"), int64_t{16}),
                al_sym("slen")
              )
            )
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("wrc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_append_file",
      sexp(sexp(al_sym("path"), al_sym("val")), sexp(al_sym("content"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{7}),
          int64_t{2}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("content")), int64_t{7}),
          int64_t{2}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_str"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
          sexp(
            al_sym("base_flags"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
              int64_t{656449},
              int64_t{558145}
            )
          ),
          sexp(
            al_sym("oflags"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              al_sym("base_flags"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                int64_t{2048},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              int64_t{-100},
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("oflags"),
              int64_t{420}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
              sexp(
                al_sym("src"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
              ),
              sexp(
                al_sym("mode"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                  int64_t{0},
                  sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{32768})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("co"),
              al_sym("i64"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("content")), int64_t{2})
            ),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("co")), int64_t{8})
            ),
            sexp(
              al_sym("wrc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_write_all_chk",
                al_sym("fd"),
                sexp(al_sym("+"), al_sym("co"), int64_t{16}),
                al_sym("slen")
              )
            )
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("wrc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        )
      )
    )
  );
}

/// Part 5 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_mmap_file",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_sb_mmap")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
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
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                int64_t{16}
              ),
              int64_t{526336},
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
            sexp(
              al_sym("src"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
            ),
            sexp(
              al_sym("mode"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
              )
            ),
            sexp(
              al_sym("fsize"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                int64_t{0},
                sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("src"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{32768}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_mmf_notreg")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("fsize"), int64_t{536870888}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("fsize"), int64_t{0}),
            sexp(al_sym("tailcall"), "rt_w1s_read_stream", al_sym("fd"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
              int64_t{0},
              sexp(al_sym("+"), al_sym("fd"), int64_t{1})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("out"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w1s_str_alloc_large", al_sym("fsize"), int64_t{1})
                ),
                sexp(al_sym("off"), al_sym("i64"), int64_t{0})
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("off"), al_sym("fsize")),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(
                      al_sym("buf"),
                      al_sym("i64"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                        int64_t{16},
                        al_sym("off")
                      )
                    ),
                    sexp(
                      al_sym("rc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("sys"),
                        al_sym("read"),
                        al_sym("fd"),
                        al_sym("buf"),
                        sexp(al_sym("-"), al_sym("fsize"), al_sym("off"))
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
                    sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                      sexp(al_sym("call-void"), "rt_w1s_io_err"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
                  sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("rc")))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("oo"),
                    al_sym("i64"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2})
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("oo")),
                  int64_t{8},
                  al_sym("off")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("oo"), int64_t{16})),
                  al_sym("off"),
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
              sexp(al_sym("ret"), al_sym("out"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_rl_lookahead",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("bp"),
            al_sym("i64"),
            sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{8}))
          ),
          sexp(al_sym("seen_cr"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("read"), al_sym("fd"), al_sym("bp"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
              sexp(al_sym("continue"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("seen_cr"), int64_t{0}),
                  int64_t{2},
                  int64_t{1}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("ret"), int64_t{4})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b"),
                  al_sym("i64"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("bp")), int64_t{0})
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("b"), int64_t{10}),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("seen_cr"), int64_t{0}),
                    int64_t{2},
                    int64_t{1}
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("b"), int64_t{13}),
                  sexp(al_sym("!="), al_sym("seen_cr"), int64_t{0})
                ),
                sexp(al_sym("ret"), int64_t{3})
              ),
              sexp(al_sym("set!"), al_sym("seen_cr"), int64_t{1})
            )
          )
        ),
        sexp(al_sym("ret"), int64_t{3})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_rl_poison",
      sexp(sexp(al_sym("ctx"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("call-void"), "rt_w1s_proc_lock"),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("ctx"), int64_t{0}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_rl_stdin_poison")),
          int64_t{0},
          int64_t{1}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sp"),
              al_sym("ptr"),
              sexp(
                al_sym("i64->ptr"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("sym-addr"), "rt_proc_tab"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("ctx"), int64_t{63}), int64_t{5})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("=="),
              sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
              al_sym("ctx")
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ofd"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("ofd"), int64_t{0}),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("sp"),
                  int64_t{24},
                  sexp(al_sym("or"), al_sym("ofd"), int64_t{4294967296LL})
                )
              )
            )
          )
        )
      ),
      sexp(al_sym("call-void"), "rt_w1s_proc_unlock")
    )
  );
}

/// Part 6 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_fd_read_line",
      sexp(sexp(al_sym("fd"), al_sym("i64")), sexp(al_sym("ctx"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("=="), al_sym("ctx"), int64_t{0}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_rl_stdin_poison")),
                int64_t{0}
              ),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_rl_toolarge")),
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
                al_sym("used_sb"),
                al_sym("i64"),
                sexp(
                  al_sym("-"),
                  sexp(al_sym("hp-get")),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                    int64_t{0}
                  )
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
                sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
                sexp(al_sym("u>"), int64_t{65536}, sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("buf"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{65536}, int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cap"), al_sym("i64"), int64_t{65536}),
              sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("got"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
              int64_t{0},
              al_sym("buf")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
              int64_t{0},
              al_sym("cap")
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), int64_t{1}, int64_t{1}),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("n"), al_sym("cap")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("cap"), int64_t{16777216}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("set!"),
                        al_sym("lim"),
                        sexp(al_sym("call"), "rt_w1s_rl_lookahead", al_sym("fd"))
                      ),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("ncap"), al_sym("i64"), sexp(al_sym("shl"), al_sym("cap"), int64_t{1}))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(
                            al_sym("used_sb"),
                            al_sym("i64"),
                            sexp(
                              al_sym("-"),
                              sexp(al_sym("hp-get")),
                              sexp(
                                al_sym("load"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                                int64_t{0}
                              )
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
                            sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
                            sexp(
                              al_sym("u>"),
                              sexp(al_sym("+"), al_sym("cap"), al_sym("ncap")),
                              sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb"))
                            )
                          ),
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
                            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                            sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                            sexp(al_sym("ret"), sexp(nullptr))
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("nbuf"),
                          al_sym("i64"),
                          sexp(al_sym("call"), "rt_w1s_mmap_anon", al_sym("ncap"), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<="), al_sym("nbuf"), int64_t{0}),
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
                          sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                          sexp(al_sym("call-void"), "rt_w1s_io_err"),
                          sexp(al_sym("ret"), sexp(nullptr))
                        )
                      ),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), al_sym("nbuf")),
                        sexp(al_sym("i64->ptr"), al_sym("buf")),
                        al_sym("n")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
                        int64_t{0},
                        al_sym("nbuf")
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
                        int64_t{0},
                        al_sym("ncap")
                      ),
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                      sexp(al_sym("set!"), al_sym("buf"), al_sym("nbuf")),
                      sexp(al_sym("set!"), al_sym("cap"), al_sym("ncap"))
                    )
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
                      al_sym("sys"),
                      al_sym("read"),
                      al_sym("fd"),
                      sexp(al_sym("+"), al_sym("buf"), al_sym("n")),
                      int64_t{1}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                  sexp(al_sym("continue"))
                ),
                sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("got"), int64_t{0}),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("got"), int64_t{1}),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("buf")), al_sym("n"))
                    ),
                    int64_t{10}
                  ),
                  sexp(al_sym("break"))
                ),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("lim"), int64_t{3}),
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
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                sexp(al_sym("call-void"), "rt_w1s_rl_poison", al_sym("ctx")),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_rl_toolarge")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("lim"), int64_t{4}),
              sexp(al_sym("set!"), al_sym("got"), int64_t{0})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("got"), int64_t{0}),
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
                sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("lim"), int64_t{2}),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i8"),
                        sexp(al_sym("i64->ptr"), al_sym("buf")),
                        sexp(al_sym("-"), al_sym("n"), int64_t{1})
                      )
                    ),
                    int64_t{13}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2})
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("used_sb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("hp-get")),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0}
                      )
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
                    sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
                    sexp(
                      al_sym("u>"),
                      sexp(
                        al_sym("+"),
                        al_sym("cap"),
                        sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{24}), int64_t{-8})
                      ),
                      sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb"))
                    )
                  ),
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
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                    sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("s"),
                  al_sym("val"),
                  sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("buf"), al_sym("n"))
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
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
              sexp(al_sym("ret"), al_sym("s"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_read_line",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
      sexp(al_sym("tailcall"), "rt_w1s_fd_read_line", int64_t{0}, int64_t{0})
    )
  );
}

/// Part 7 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_unpack_i64pair",
      sexp(
        sexp(al_sym("p_in"), al_sym("i64")),
        sexp(al_sym("dst_end"), al_sym("i64")),
        sexp(al_sym("pobj"), al_sym("i64")),
        sexp(al_sym("robj"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("pobj")),
              int64_t{8}
            )
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("robj")),
              int64_t{8}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("plen"), int64_t{0}),
            sexp(al_sym("<"), al_sym("rlen"), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rlen"), int64_t{1}), int64_t{0}),
            sexp(al_sym("u>"), al_sym("plen"), int64_t{67108864}),
            sexp(al_sym("u>"), al_sym("rlen"), int64_t{67108864})
          ),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("p"), al_sym("i64"), al_sym("p_in")),
            sexp(al_sym("pi"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("ri"), al_sym("i64"), int64_t{0}),
            sexp(
              al_sym("next_rel"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), int64_t{0}, al_sym("rlen")),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("robj")),
                  int64_t{16}
                ),
                int64_t{-1}
              )
            ),
            sexp(
              al_sym("pp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pobj"), int64_t{16}))
            ),
            sexp(
              al_sym("rp"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("robj"), int64_t{16}))
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("pi"), al_sym("plen")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("v"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pi"), al_sym("next_rel")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("v"),
                    sexp(
                      al_sym("loadx"),
                      al_sym("i64"),
                      al_sym("rp"),
                      sexp(al_sym("+"), al_sym("ri"), int64_t{1}),
                      int64_t{8},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ri"), sexp(al_sym("+"), al_sym("ri"), int64_t{2})),
                  sexp(
                    al_sym("set!"),
                    al_sym("next_rel"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("ri"), al_sym("rlen")),
                      sexp(al_sym("loadx"), al_sym("i64"), al_sym("rp"), al_sym("ri"), int64_t{8}, int64_t{0}),
                      int64_t{-1}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("v"),
                  sexp(al_sym("loadx"), al_sym("i64"), al_sym("pp"), al_sym("pi"), int64_t{8}, int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("pi"), sexp(al_sym("+"), al_sym("pi"), int64_t{1})),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("zc"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("v")))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("zc"), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p"))),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("zc")))
                ),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("shr"), al_sym("v"), int64_t{56}))),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u>"), al_sym("cnt"), int64_t{7}),
                      sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p")))
                    ),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("val_u"),
                        al_sym("i64"),
                        sexp(
                          al_sym("and"),
                          al_sym("v"),
                          sexp(
                            al_sym("-"),
                            sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("shl"), al_sym("cnt"), int64_t{3})),
                            int64_t{1}
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p")), int64_t{8}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("store"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("p")),
                          int64_t{0},
                          al_sym("val_u")
                        ),
                        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("cnt")))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), al_sym("cnt")),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("p")),
                            int64_t{0},
                            sexp(al_sym("trunc"), al_sym("i8"), al_sym("val_u"))
                          ),
                          sexp(al_sym("set!"), al_sym("val_u"), sexp(al_sym("shr"), al_sym("val_u"), int64_t{8})),
                          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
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
            sexp(al_sym("!="), al_sym("ri"), al_sym("rlen")),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(al_sym("ret"), al_sym("p"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_unpack_chunks",
      sexp(
        sexp(al_sym("dst_start"), al_sym("i64")),
        sexp(al_sym("chunks"), al_sym("val")),
        sexp(al_sym("dst_end"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), al_sym("dst_start")),
          sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("chunks")))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), sexp(al_sym("and"), al_sym("cur"), int64_t{7}), int64_t{1}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("el"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{7})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("cur"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("cur")),
                int64_t{15}
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("el"), int64_t{7}), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("el"), int64_t{3}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("v"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("zc"), al_sym("i64"), sexp(al_sym("-"), int64_t{0}, al_sym("v")))),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>"), al_sym("zc"), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p"))),
                      sexp(al_sym("ret"), int64_t{-1})
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("zc")))
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("cnt"), al_sym("i64"), sexp(al_sym("shr"), al_sym("v"), int64_t{56}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("u>"), al_sym("cnt"), int64_t{7}),
                        sexp(al_sym("u>"), al_sym("cnt"), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p")))
                      ),
                      sexp(al_sym("ret"), int64_t{-1})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("val_u"),
                          al_sym("i64"),
                          sexp(
                            al_sym("and"),
                            al_sym("v"),
                            sexp(
                              al_sym("-"),
                              sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("shl"), al_sym("cnt"), int64_t{3})),
                              int64_t{1}
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">="), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p")), int64_t{8}),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("p")),
                            int64_t{0},
                            al_sym("val_u")
                          ),
                          sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("cnt")))
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("<"), al_sym("k"), al_sym("cnt")),
                            sexp(
                              al_sym("store"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("p")),
                              int64_t{0},
                              sexp(al_sym("trunc"), al_sym("i8"), al_sym("val_u"))
                            ),
                            sexp(al_sym("set!"), al_sym("val_u"), sexp(al_sym("shr"), al_sym("val_u"), int64_t{8})),
                            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                            sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                          )
                        )
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("el"), int64_t{7}), int64_t{2}),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("sobj"), al_sym("i64"), sexp(al_sym("-"), al_sym("el"), int64_t{2})),
                    sexp(
                      al_sym("slen"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("sobj")),
                        int64_t{8}
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>"), al_sym("slen"), sexp(al_sym("-"), al_sym("dst_end"), al_sym("p"))),
                    sexp(al_sym("ret"), int64_t{-1})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), al_sym("p")),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sobj"), int64_t{16})),
                      al_sym("slen")
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("slen")))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("and"), al_sym("el"), int64_t{7}), int64_t{5}),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("vobj"), al_sym("i64"), sexp(al_sym("-"), al_sym("el"), int64_t{5}))),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("and"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("vobj")),
                            int64_t{0}
                          ),
                          int64_t{248}
                        ),
                        int64_t{104}
                      ),
                      sexp(al_sym("ret"), int64_t{-1})
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("!="),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          sexp(al_sym("i64->ptr"), al_sym("vobj")),
                          int64_t{8}
                        ),
                        int64_t{2}
                      ),
                      sexp(al_sym("ret"), int64_t{-1})
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pv"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("vobj")),
                            int64_t{16}
                          )
                        ),
                        sexp(
                          al_sym("rv"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("vobj")),
                            int64_t{24}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("pv"), int64_t{7}), int64_t{5}),
                          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rv"), int64_t{7}), int64_t{5})
                        ),
                        sexp(al_sym("ret"), int64_t{-1})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(al_sym("pobj"), al_sym("i64"), sexp(al_sym("-"), al_sym("pv"), int64_t{5})),
                          sexp(al_sym("robj"), al_sym("i64"), sexp(al_sym("-"), al_sym("rv"), int64_t{5}))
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
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("pobj")),
                                  int64_t{0}
                                ),
                                int64_t{248}
                              ),
                              int64_t{136}
                            ),
                            sexp(
                              al_sym("!="),
                              sexp(
                                al_sym("and"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), al_sym("robj")),
                                  int64_t{0}
                                ),
                                int64_t{248}
                              ),
                              int64_t{136}
                            )
                          ),
                          sexp(al_sym("ret"), int64_t{-1})
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("np"),
                              al_sym("i64"),
                              sexp(
                                al_sym("call"),
                                "rt_w1s_unpack_i64pair",
                                al_sym("p"),
                                al_sym("dst_end"),
                                al_sym("pobj"),
                                al_sym("robj")
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<"), al_sym("np"), int64_t{0}),
                            sexp(al_sym("ret"), int64_t{-1})
                          ),
                          sexp(al_sym("set!"), al_sym("p"), al_sym("np"))
                        )
                      )
                    )
                  ),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{7}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(al_sym("ret"), int64_t{0})
      )
    )
  );
}

/// Part 8 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_write_elf_raw",
      sexp(sexp(al_sym("path"), al_sym("val")), sexp(al_sym("chunks"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("chunks")), int64_t{7}),
          int64_t{1}
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_pair"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("co"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("chunks")), int64_t{1})
          ),
          sexp(
            al_sym("hdr_w"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("co")), int64_t{8})
          ),
          sexp(
            al_sym("tail"),
            al_sym("val"),
            sexp(al_sym("load"), al_sym("val"), sexp(al_sym("i64->ptr"), al_sym("co")), int64_t{16})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr_w"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tsz"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hdr_w"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("tsz"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("tsz"), int64_t{268435456})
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
              sexp(al_sym("msz"), al_sym("i64"), sexp(al_sym("+"), al_sym("tsz"), int64_t{4096})),
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("used_sb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(al_sym("hp-get")),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                        int64_t{0}
                      )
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
                    sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
                    sexp(al_sym("u>"), al_sym("msz"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb")))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("buf"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1s_mmap_anon", al_sym("msz"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
                int64_t{0},
                al_sym("buf")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
                int64_t{0},
                al_sym("msz")
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_unpack_chunks",
                    al_sym("buf"),
                    al_sym("tail"),
                    sexp(al_sym("+"), al_sym("buf"), al_sym("tsz"))
                  ),
                  int64_t{0}
                ),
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
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("msz")),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("sb"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("sandbox"))),
                  sexp(
                    al_sym("oflags"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1s_out_oflags", al_sym("sb"))
                  ),
                  sexp(
                    al_sym("fd"),
                    al_sym("i64"),
                    sexp(
                      al_sym("sys"),
                      al_sym("openat"),
                      int64_t{-100},
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                        int64_t{16}
                      ),
                      al_sym("oflags"),
                      int64_t{493}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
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
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("msz")),
                    sexp(al_sym("call-void"), "rt_w1s_io_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("sb"), int64_t{2}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
                      sexp(
                        al_sym("src"),
                        al_sym("i64"),
                        sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
                      ),
                      sexp(
                        al_sym("mode"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                          int64_t{0},
                          sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{32768})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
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
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("msz")),
                        sexp(al_sym("call-void"), "rt_w1s_io_err"),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("wrc"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w1s_write_all_chk", al_sym("fd"), al_sym("buf"), al_sym("tsz"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("and"), al_sym("oflags"), int64_t{512}), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("wrc"),
                      sexp(
                        al_sym("call"),
                        "rt_w1s_trunc_tail",
                        al_sym("fd"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), al_sym("wrc"), int64_t{0}),
                          al_sym("tsz"),
                          int64_t{0}
                        ),
                        al_sym("wrc")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("wrc"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("fchmod"), al_sym("fd"), int64_t{493})
                  ),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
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
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("msz")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("wrc"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_w1s_io_err"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("true")))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_stat",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{2}),
            int64_t{2}
          ),
          sexp(al_sym("call-void"), "rt_sb_cap_err")
        )
      ),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(
            al_sym("cpath"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_stat_path", al_sym("cpath"), int64_t{0}, al_sym("st"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-2}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-20}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-36})
            ),
            sexp(al_sym("ret"), sexp(nullptr)),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("mode"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
            ),
            sexp(
              al_sym("fsize"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
            ),
            sexp(
              al_sym("mtime"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16})
            ),
            sexp(
              al_sym("dir_v"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{16384}),
                sexp(al_sym("true")),
                sexp(nullptr)
              )
            ),
            sexp(
              al_sym("l1"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("dir_v"), sexp(nullptr))
            ),
            sexp(
              al_sym("l2"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_b_cons",
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("mode"), int64_t{3})),
                al_sym("l1")
              )
            ),
            sexp(
              al_sym("mt_v"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("mtime"), int64_t{-1152921504606846976LL}),
                  sexp(al_sym("<="), al_sym("mtime"), int64_t{1152921504606846975LL})
                ),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("mtime"), int64_t{3})),
                sexp(al_sym("call"), "rt_i64_to_val", al_sym("mtime"))
              )
            ),
            sexp(
              al_sym("l3"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("mt_v"), al_sym("l2"))
            ),
            sexp(
              al_sym("sz_v"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("fsize"), int64_t{-1152921504606846976LL}),
                  sexp(al_sym("<="), al_sym("fsize"), int64_t{1152921504606846975LL})
                ),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("fsize"), int64_t{3})),
                sexp(al_sym("call"), "rt_i64_to_val", al_sym("fsize"))
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_b_cons", al_sym("sz_v"), al_sym("l3"))
        )
      )
    )
  );
}

/// Part 9 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_09() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_sys_lstat",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("tc-load"), al_sym("caps-mask")), int64_t{2}),
            int64_t{2}
          ),
          sexp(al_sym("call-void"), "rt_sb_cap_err")
        )
      ),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
          sexp(
            al_sym("cpath"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_stat_path", al_sym("cpath"), int64_t{1}, al_sym("st"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-2}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-20}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-36})
            ),
            sexp(al_sym("ret"), sexp(nullptr)),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("mode"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
            ),
            sexp(
              al_sym("fsize"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
            ),
            sexp(
              al_sym("mtime"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{16})
            ),
            sexp(
              al_sym("dir_v"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{16384}),
                sexp(al_sym("true")),
                sexp(nullptr)
              )
            ),
            sexp(
              al_sym("l1"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("dir_v"), sexp(nullptr))
            ),
            sexp(
              al_sym("l2"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_b_cons",
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("mode"), int64_t{3})),
                al_sym("l1")
              )
            ),
            sexp(
              al_sym("mt_v"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("mtime"), int64_t{-1152921504606846976LL}),
                  sexp(al_sym("<="), al_sym("mtime"), int64_t{1152921504606846975LL})
                ),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("mtime"), int64_t{3})),
                sexp(al_sym("call"), "rt_i64_to_val", al_sym("mtime"))
              )
            ),
            sexp(
              al_sym("l3"),
              al_sym("val"),
              sexp(al_sym("call"), "rt_b_cons", al_sym("mt_v"), al_sym("l2"))
            ),
            sexp(
              al_sym("sz_v"),
              al_sym("val"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("fsize"), int64_t{-1152921504606846976LL}),
                  sexp(al_sym("<="), al_sym("fsize"), int64_t{1152921504606846975LL})
                ),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("fsize"), int64_t{3})),
                sexp(al_sym("call"), "rt_i64_to_val", al_sym("fsize"))
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_b_cons", al_sym("sz_v"), al_sym("l3"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_readlink",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4096})),
          sexp(al_sym("buf_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("buf"))),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("readlinkat"),
              int64_t{-100},
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("buf_i"),
              int64_t{4096}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym(">="), al_sym("rc"), int64_t{4096})
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("buf_i"), al_sym("rc"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_getcwd",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("buf"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{4096})),
          sexp(al_sym("buf_i"), al_sym("i64"), sexp(al_sym("ptr->i64"), al_sym("buf"))),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(al_sym("sys"), al_sym("getcwd"), al_sym("buf_i"), int64_t{4096})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{2}),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("buf"), int64_t{0})
              ),
              int64_t{47}
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("call"),
            "rt_w1s_str_from_buf",
            al_sym("buf_i"),
            sexp(al_sym("-"), al_sym("rc"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_write_stdout",
      sexp(sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{1}),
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
          al_sym("let*"),
          sexp(
            sexp(al_sym("so"), al_sym("i64"), sexp(al_sym("-"), al_sym("ws"), int64_t{2})),
            sexp(
              al_sym("slen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
            ),
            sexp(
              al_sym("wrc"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_write_all_chk",
                int64_t{1},
                sexp(al_sym("+"), al_sym("so"), int64_t{16}),
                al_sym("slen")
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("wrc"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_io_err"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        )
      )
    )
  );
}

/// Part 10 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_10() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_sys_fd_read_bytes",
      sexp(sexp(al_sym("fdv"), al_sym("val")), sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_val_to_raw_i64", al_sym("fdv"))
          ),
          sexp(
            al_sym("max_n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_val_to_raw_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1s_chk_cap",
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("fd"), int64_t{2}),
            int64_t{1},
            int64_t{3}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym(">"), al_sym("fd"), int64_t{2147483647})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("max_n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("max_n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_prim_oob"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("max_n"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("raw"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{16})),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("raw")))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("pp"),
              int64_t{0},
              sexp(al_sym("or"), sexp(al_sym("shl"), int64_t{16}, int64_t{8}), int64_t{248})
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, int64_t{0}),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("raw"), int64_t{5}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("max_n"), int64_t{4096}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sbuf"),
                al_sym("i64"),
                sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
              ),
              sexp(al_sym("r"), al_sym("i64"), int64_t{-4})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), al_sym("r"), int64_t{-4}),
              sexp(
                al_sym("set!"),
                al_sym("r"),
                sexp(al_sym("call"), "rt_pal_read", al_sym("fd"), al_sym("sbuf"), al_sym("max_n"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("r"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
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
                    sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("r")), int64_t{7}),
                    int64_t{-8}
                  )
                ),
                sexp(al_sym("raw"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("raw")))
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("pp"),
                int64_t{0},
                sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("r")),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("r"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("raw"), int64_t{16})),
                    sexp(al_sym("i64->ptr"), al_sym("sbuf")),
                    al_sym("r")
                  )
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("raw"), int64_t{5}))
              )
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sz"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("max_n"), int64_t{4095}), int64_t{-4096})
            ),
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("used_sb"),
                  al_sym("i64"),
                  sexp(
                    al_sym("-"),
                    sexp(al_sym("hp-get")),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                      int64_t{0}
                    )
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
                  sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
                  sexp(al_sym("u>"), al_sym("sz"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb")))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("buf"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_mmap_anon", al_sym("sz"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("buf"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("buf"), int64_t{-4096})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
              int64_t{0},
              al_sym("buf")
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
              int64_t{0},
              al_sym("sz")
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{-4})),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), al_sym("r"), int64_t{-4}),
                sexp(
                  al_sym("set!"),
                  al_sym("r"),
                  sexp(al_sym("call"), "rt_pal_read", al_sym("fd"), al_sym("buf"), al_sym("max_n"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("r"), int64_t{0}),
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
                  sexp(al_sym("call"), "rt_pal_munmap", al_sym("buf"), al_sym("sz")),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("totb"),
                    al_sym("i64"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("r")), int64_t{7}),
                      int64_t{-8}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("used_sb"),
                        al_sym("i64"),
                        sexp(
                          al_sym("-"),
                          sexp(al_sym("hp-get")),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                            int64_t{0}
                          )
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
                        sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
                        sexp(
                          al_sym("u>"),
                          sexp(al_sym("+"), al_sym("sz"), al_sym("totb")),
                          sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb"))
                        )
                      ),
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
                        sexp(al_sym("call"), "rt_pal_munmap", al_sym("buf"), al_sym("sz")),
                        sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("raw"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                    sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("raw")))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("pp"),
                    int64_t{0},
                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("r")),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("r"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        al_sym("pp"),
                        sexp(al_sym("-"), al_sym("totb"), int64_t{8}),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("raw"), int64_t{16})),
                        sexp(al_sym("i64->ptr"), al_sym("buf")),
                        al_sym("r")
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
                  sexp(al_sym("call"), "rt_pal_munmap", al_sym("buf"), al_sym("sz")),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("raw"), int64_t{5}))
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
      "rt_b_sys_fd_write_bytes",
      sexp(
        sexp(al_sym("fdv"), al_sym("val")),
        sexp(al_sym("buf"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("lenv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_val_to_raw_i64", al_sym("fdv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_val_to_raw_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_val_to_raw_i64", al_sym("lenv"))
          )
        ),
        sexp(
          al_sym("call-void"),
          "rt_w1s_chk_cap",
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("fd"), int64_t{2}),
            int64_t{1},
            int64_t{5}
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym(">"), al_sym("fd"), int64_t{2147483647})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("buf"))),
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7})),
            sexp(al_sym("obj"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
            sexp(al_sym("set!"), al_sym("obj"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("o5"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5}))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("o5")), int64_t{0}),
                      int64_t{248}
                    ),
                    int64_t{248}
                  ),
                  sexp(al_sym("set!"), al_sym("obj"), al_sym("o5")),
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
            al_sym("let"),
            sexp(
              sexp(
                al_sym("blen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym(">"), al_sym("off"), al_sym("blen")),
                sexp(al_sym(">"), al_sym("n"), sexp(al_sym("-"), al_sym("blen"), al_sym("off")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_prim_oob"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("sent"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("sent"), al_sym("n")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("wrc"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_pal_write",
                        al_sym("fd"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                          sexp(al_sym("+"), al_sym("off"), al_sym("sent"))
                        ),
                        sexp(al_sym("-"), al_sym("n"), al_sym("sent"))
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("wrc"), int64_t{-4}),
                    sexp(al_sym("continue"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("wrc"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_w1s_io_err"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("sent"), sexp(al_sym("+"), al_sym("sent"), al_sym("wrc")))
                )
              ),
              sexp(al_sym("tailcall"), "rt_i64_to_val", al_sym("sent"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_mkdir",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("mkdirat"),
              int64_t{-100},
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                int64_t{16}
              ),
              int64_t{493}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
              sexp(al_sym("=="), al_sym("rc"), int64_t{-17})
            ),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    )
  );
}

/// Part 11 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 7 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_11() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_sys_rename",
      sexp(sexp(al_sym("src"), al_sym("val")), sexp(al_sym("dst"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("src")),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("dst")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("renameat"),
              int64_t{-100},
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("src")), int64_t{2}),
                int64_t{16}
              ),
              int64_t{-100},
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("dst")), int64_t{2}),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_unlink",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("unlinkat"),
              int64_t{-100},
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                int64_t{16}
              ),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
            sexp(al_sym("true")),
            sexp(nullptr)
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_readdir",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
      sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("apple"),
          sexp(
            al_sym("tailcall"),
            "rt_pal_dir_list",
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
              int64_t{16}
            )
          )
        ),
        sexp(al_sym("portable"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("oflags"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{1}),
              int64_t{540672},
              int64_t{589824}
            )
          ),
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("openat"),
              int64_t{-100},
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("oflags"),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
            sexp(
              al_sym("buf_i"),
              al_sym("i64"),
              sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
            ),
            sexp(al_sym("acc"), al_sym("val"), sexp(nullptr))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
            int64_t{0},
            sexp(al_sym("+"), al_sym("fd"), int64_t{1})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("nread"),
                  al_sym("i64"),
                  sexp(al_sym("sys"), al_sym("getdents64"), al_sym("fd"), al_sym("buf_i"), int64_t{4096})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("nread"), int64_t{-4}),
                sexp(al_sym("continue"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("nread"), int64_t{0}),
                sexp(al_sym("break"))
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("pos"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("pos"), al_sym("nread")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("ent"), al_sym("i64"), sexp(al_sym("+"), al_sym("buf_i"), al_sym("pos"))),
                      sexp(
                        al_sym("b0"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{16})
                        )
                      ),
                      sexp(
                        al_sym("b1"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{17})
                        )
                      ),
                      sexp(
                        al_sym("reclen"),
                        al_sym("i64"),
                        sexp(al_sym("or"), al_sym("b0"), sexp(al_sym("shl"), al_sym("b1"), int64_t{8}))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<="), al_sym("reclen"), int64_t{0}),
                      sexp(al_sym("break"))
                    ),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), al_sym("reclen"))),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("name_p"), al_sym("i64"), sexp(al_sym("+"), al_sym("ent"), int64_t{19})),
                        sexp(
                          al_sym("c0"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(
                              al_sym("load"),
                              al_sym("i8"),
                              sexp(al_sym("i64->ptr"), al_sym("name_p")),
                              int64_t{0}
                            )
                          )
                        ),
                        sexp(al_sym("skip"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("c0"), int64_t{46}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("c1"),
                              al_sym("i64"),
                              sexp(
                                al_sym("zext"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("load"),
                                  al_sym("i8"),
                                  sexp(al_sym("i64->ptr"), al_sym("name_p")),
                                  int64_t{1}
                                )
                              )
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("c1"), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("skip"), int64_t{1}),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("and"),
                                sexp(al_sym("=="), al_sym("c1"), int64_t{46}),
                                sexp(
                                  al_sym("=="),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i8"),
                                      sexp(al_sym("i64->ptr"), al_sym("name_p")),
                                      int64_t{2}
                                    )
                                  ),
                                  int64_t{0}
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("skip"), int64_t{1})
                            )
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("skip"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("s"),
                              al_sym("val"),
                              sexp(al_sym("call"), "rt_w1s_str_from_cstr", al_sym("name_p"))
                            )
                          ),
                          sexp(
                            al_sym("set!"),
                            al_sym("acc"),
                            sexp(al_sym("call"), "rt_b_cons", al_sym("s"), al_sym("acc"))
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
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
            int64_t{0},
            int64_t{0}
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(al_sym("ret"), al_sym("acc"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_close_gt2",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("fd"), int64_t{2}),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_exec_fail_p",
      sexp(sexp(al_sym("rc"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-2}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-13}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-8}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-20}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-40})
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-36}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-21}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-7}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-26}),
          sexp(al_sym("=="), al_sym("rc"), int64_t{-5})
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_exec_fail_text",
      sexp(
        sexp(al_sym("buf"), al_sym("i64")),
        sexp(al_sym("cap"), al_sym("i64")),
        sexp(al_sym("cmd0"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("clen"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("has_slash"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("n"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("clen"), int64_t{4096}),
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
                    sexp(al_sym("i64->ptr"), al_sym("cmd0")),
                    al_sym("clen")
                  )
                )
              )
            ),
            sexp(al_sym("if"), sexp(al_sym("=="), al_sym("c"), int64_t{0}), sexp(al_sym("break"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("c"), int64_t{47}),
              sexp(al_sym("set!"), al_sym("has_slash"), int64_t{1})
            )
          ),
          sexp(al_sym("set!"), al_sym("clen"), sexp(al_sym("+"), al_sym("clen"), int64_t{1}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("pre"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_w1s_sexec_pre")),
                int64_t{2}
              )
            ),
            sexp(
              al_sym("post"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("val->i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("has_slash"), int64_t{0}),
                    sexp(al_sym("data"), "rt_d_w1s_sexec_post2"),
                    sexp(al_sym("data"), "rt_d_w1s_sexec_post")
                  )
                ),
                int64_t{2}
              )
            ),
            sexp(
              al_sym("prel"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("pre")), int64_t{8})
            ),
            sexp(
              al_sym("postl"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("post")),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym(">"),
              sexp(
                al_sym("+"),
                sexp(al_sym("+"), al_sym("prel"), al_sym("clen")),
                sexp(al_sym("+"), al_sym("postl"), int64_t{1})
              ),
              al_sym("cap")
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("buf")),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pre"), int64_t{16})),
            al_sym("prel")
          ),
          sexp(al_sym("set!"), al_sym("n"), al_sym("prel")),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("n"))),
            sexp(al_sym("i64->ptr"), al_sym("cmd0")),
            al_sym("clen")
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), al_sym("clen"))),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("n"))),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("post"), int64_t{16})),
            al_sym("postl")
          ),
          sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), al_sym("postl"))),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("buf"), al_sym("n"))),
            int64_t{0},
            sexp(al_sym("trunc"), al_sym("i8"), int64_t{10})
          ),
          sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_exec_try_pfx",
      sexp(
        sexp(al_sym("pfx"), al_sym("val")),
        sexp(al_sym("cmd_cstr"), al_sym("i64")),
        sexp(al_sym("pbuf"), al_sym("i64")),
        sexp(al_sym("av_ptr"), al_sym("i64")),
        sexp(al_sym("envp"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("po"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("pfx")), int64_t{2})
          ),
          sexp(
            al_sym("plen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("po")), int64_t{8})
          ),
          sexp(al_sym("clen"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i8"),
                sexp(al_sym("i64->ptr"), al_sym("cmd_cstr")),
                al_sym("clen")
              )
            ),
            int64_t{0}
          ),
          sexp(al_sym("set!"), al_sym("clen"), sexp(al_sym("+"), al_sym("clen"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("u>="),
            sexp(al_sym("+"), al_sym("plen"), al_sym("clen"), int64_t{1}),
            int64_t{512}
          ),
          sexp(al_sym("ret"))
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("pbuf")),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("po"), int64_t{16})),
          al_sym("plen")
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("pbuf"), al_sym("plen"))),
          sexp(al_sym("i64->ptr"), al_sym("cmd_cstr")),
          sexp(al_sym("+"), al_sym("clen"), int64_t{1})
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("execve"),
          al_sym("pbuf"),
          al_sym("av_ptr"),
          al_sym("envp")
        )
      )
    )
  );
}

/// Part 12 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: the argv builder shared by sys-exec and
/// proc-spawn, then the oversized `rt_b_sys_exec` factored via xa-air-rt-w1s-rt-b-sys-exec-form.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines_part_12() {
  return al_cons(sexp(
    al_sym("routine"),
    "rt_w1s_argv_build",
    sexp(sexp(al_sym("argv"), al_sym("val")), sexp(al_sym("stk"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(
      al_sym("let"),
      sexp(
        sexp(al_sym("cur"), al_sym("val"), al_sym("argv")),
        sexp(al_sym("argc"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("tot"), al_sym("i64"), int64_t{0})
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
          sexp(al_sym(">="), al_sym("argc"), int64_t{1048576}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_argv_big")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("elem"),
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
          sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("elem")),
          sexp(
            al_sym("set!"),
            al_sym("tot"),
            sexp(
              al_sym("+"),
              sexp(
                al_sym("+"),
                al_sym("tot"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("elem")), int64_t{2})
                  ),
                  int64_t{8}
                )
              ),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("tot"), int64_t{16777216}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1s_argv_bytes")),
              sexp(al_sym("ret"), int64_t{0})
            )
          )
        ),
        sexp(al_sym("set!"), al_sym("argc"), sexp(al_sym("+"), al_sym("argc"), int64_t{1})),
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
        sexp(al_sym("!="), sexp(al_sym("val->i64"), al_sym("cur")), int64_t{7}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_pair"),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("buf"), al_sym("i64"), al_sym("stk"))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("argc"), int64_t{256}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("hb"),
                al_sym("val"),
                sexp(
                  al_sym("call"),
                  "rt_str_alloc",
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("argc"), int64_t{1}), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("buf"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("hb")), int64_t{2}),
                int64_t{16}
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("c2"), al_sym("val"), al_sym("argv")),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("i"), al_sym("argc")),
            sexp(
              al_sym("storex"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("buf")),
              al_sym("i"),
              int64_t{8},
              int64_t{0},
              sexp(
                al_sym("+"),
                sexp(
                  al_sym("-"),
                  sexp(
                    al_sym("val->i64"),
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
                  int64_t{2}
                ),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("c2"),
              sexp(
                al_sym("load"),
                al_sym("val"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("c2")), int64_t{1})
                ),
                int64_t{16}
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          )
        ),
        sexp(
          al_sym("storex"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("buf")),
          al_sym("argc"),
          int64_t{8},
          int64_t{0},
          int64_t{0}
        ),
        sexp(al_sym("ret"), al_sym("buf"))
      )
    )
  ), al_list(xa_air_rt_w1s_rt_b_sys_exec_form()));
}

/// Assembles the os-io-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
[[nodiscard]] AlVal xa_air_rt_w1s_os_io_routines() {
  return al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(al_append(xa_air_rt_w1s_os_io_routines_part_01(), xa_air_rt_w1s_os_io_routines_part_02()), xa_air_rt_w1s_os_io_routines_part_03()), xa_air_rt_w1s_os_io_routines_part_04()), xa_air_rt_w1s_os_io_routines_part_05()), xa_air_rt_w1s_os_io_routines_part_06()), xa_air_rt_w1s_os_io_routines_part_07()), xa_air_rt_w1s_os_io_routines_part_08()), xa_air_rt_w1s_os_io_routines_part_09()), xa_air_rt_w1s_os_io_routines_part_10()), xa_air_rt_w1s_os_io_routines_part_11()), xa_air_rt_w1s_os_io_routines_part_12());
}

/// Part 1 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 8 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines_part_01() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_ux_sb_chk",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_w1s_chk_cap", int64_t{8})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_sb_fits",
      sexp(sexp(al_sym("need"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(
            al_sym("used_sb"),
            al_sym("i64"),
            sexp(
              al_sym("-"),
              sexp(al_sym("hp-get")),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{408})),
                int64_t{0}
              )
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
          al_sym("ret"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u>"), al_sym("used_sb"), al_sym("mlft")),
              sexp(al_sym("u>"), al_sym("need"), sexp(al_sym("-"), al_sym("mlft"), al_sym("used_sb")))
            ),
            int64_t{0},
            int64_t{1}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ux_lock",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ux_fd_lock"))
          ),
          sexp(
            al_sym("lkp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("old"), al_sym("i64")), sexp(al_sym("ok"), al_sym("b1"))),
            sexp(al_sym("cas"), al_sym("i64"), al_sym("lp"), int64_t{0}, int64_t{0}, int64_t{1}),
            sexp(al_sym("if"), al_sym("ok"), sexp(al_sym("break")))
          ),
          sexp(al_sym("spin-hint"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("lkp"),
          int64_t{0},
          sexp(
            al_sym("or"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lkp"), int64_t{0}),
            int64_t{16}
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ux_unlock",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("lkp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{432})
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("lkp"),
          int64_t{0},
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("lkp"), int64_t{0}),
            int64_t{-17}
          )
        ),
        sexp(
          al_sym("store-rel"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ux_fd_lock")),
          int64_t{0},
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ux_fd_publish",
      sexp(sexp(al_sym("fd"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
          sexp(al_sym("u>="), al_sym("fd"), int64_t{4096})
        ),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("call-void"), "rt_w1s_ux_lock"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("gp"),
            al_sym("ptr"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ux_fd_generation"))
          ),
          sexp(
            al_sym("gen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("gen"), int64_t{281474976710655LL}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("set!"), al_sym("gen"), sexp(al_sym("+"), al_sym("gen"), int64_t{1})),
        sexp(al_sym("store"), al_sym("i64"), al_sym("gp"), int64_t{0}, al_sym("gen")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("handle"),
              al_sym("i64"),
              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{12}), al_sym("fd"))
            )
          ),
          sexp(
            al_sym("storex"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_unix_fd_tab")),
            al_sym("fd"),
            int64_t{8},
            int64_t{0},
            al_sym("handle")
          ),
          sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("handle"), int64_t{3}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ux_fd_get",
      sexp(sexp(al_sym("handle_i"), al_sym("i64")), sexp(al_sym("remove_p"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("handle_i"), int64_t{4096}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("handle_i"), int64_t{4095})
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_ux_lock"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("tab"),
              al_sym("ptr"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_unix_fd_tab"))
            ),
            sexp(
              al_sym("cur"),
              al_sym("i64"),
              sexp(
                al_sym("loadx"),
                al_sym("i64"),
                al_sym("tab"),
                al_sym("fd"),
                int64_t{8},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("cur"), al_sym("handle_i")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
              sexp(al_sym("ret"), int64_t{-1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("remove_p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("storex"),
                al_sym("i64"),
                al_sym("tab"),
                al_sym("fd"),
                int64_t{8},
                int64_t{0},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
              sexp(al_sym("ret"), al_sym("fd"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("dupfd"),
                  al_sym("i64"),
                  sexp(al_sym("sys"), al_sym("fcntl"), al_sym("fd"), int64_t{1030}, int64_t{0})
                )
              ),
              sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
              sexp(al_sym("ret"), al_sym("dupfd"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_fill_sockaddr",
      sexp(sexp(al_sym("addr"), al_sym("i64")), sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("memset"),
        sexp(al_sym("i64->ptr"), al_sym("addr")),
        int64_t{0},
        int64_t{112}
      ),
      sexp(
        al_sym("store"),
        al_sym("i16"),
        sexp(al_sym("i64->ptr"), al_sym("addr")),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i16"), int64_t{1})
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("po"),
            al_sym("i64"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2})
          ),
          sexp(
            al_sym("slen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("po")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("addr"), int64_t{2})),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("po"), int64_t{16})),
            al_sym("slen")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_now_ns",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(
            al_sym("rc"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("clock_gettime"),
              int64_t{1},
              sexp(al_sym("ptr->i64"), al_sym("ts"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("rc"))
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("+"),
            sexp(
              al_sym("*"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{0}),
              int64_t{1000000000}
            ),
            sexp(al_sym("load"), al_sym("i64"), al_sym("ts"), int64_t{8})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_ppoll_fd",
      sexp(
        sexp(al_sym("fd"), al_sym("i64")),
        sexp(al_sym("events"), al_sym("i64")),
        sexp(al_sym("tmo_ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("pfd"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
          sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("pfd"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("pfd"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i16"), al_sym("events"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i16"),
          al_sym("pfd"),
          int64_t{6},
          sexp(al_sym("trunc"), al_sym("i16"), int64_t{0})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("ts"),
          int64_t{0},
          sexp(al_sym("sdiv"), al_sym("tmo_ns"), int64_t{1000000000})
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("ts"),
          int64_t{8},
          sexp(al_sym("srem"), al_sym("tmo_ns"), int64_t{1000000000})
        ),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("sys"),
            al_sym("ppoll"),
            sexp(al_sym("ptr->i64"), al_sym("pfd")),
            int64_t{1},
            sexp(al_sym("ptr->i64"), al_sym("ts")),
            int64_t{0},
            int64_t{8}
          )
        )
      )
    )
  );
}

/// Part 2 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines_part_02() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_unix_listen",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_ux_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("path")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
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
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("slen"), int64_t{1}),
              sexp(al_sym(">"), al_sym("slen"), int64_t{107})
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sfd"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("socket"), int64_t{1}, int64_t{524289}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("sfd"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("sfd"), int64_t{4096}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("sfd")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sa"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{112}))
                ),
                sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
                sexp(
                  al_sym("path_cstr"),
                  al_sym("i64"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                    int64_t{16}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w1s_fill_sockaddr", al_sym("sa"), al_sym("path")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(al_sym("sys"), al_sym("bind"), al_sym("sfd"), al_sym("sa"), int64_t{110}),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("sfd")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("<"),
                  sexp(al_sym("call"), "rt_w1s_stat_path", al_sym("path_cstr"), int64_t{1}, al_sym("st")),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("sfd")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("mode"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                  ),
                  sexp(
                    al_sym("ino"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24})
                  ),
                  sexp(
                    al_sym("dev"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{49152}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("sfd")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(
                      al_sym("<"),
                      sexp(
                        al_sym("sys"),
                        al_sym("fchmodat"),
                        int64_t{-100},
                        al_sym("path_cstr"),
                        int64_t{384},
                        int64_t{0}
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("<"),
                      sexp(al_sym("sys"), al_sym("listen"), al_sym("sfd"), int64_t{16}),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("=="),
                        sexp(al_sym("call"), "rt_w1s_stat_path", al_sym("path_cstr"), int64_t{1}, al_sym("st")),
                        int64_t{0}
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("cur_mode"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                          ),
                          sexp(
                            al_sym("cur_ino"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24})
                          ),
                          sexp(
                            al_sym("cur_dev"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(
                              al_sym("=="),
                              sexp(al_sym("and"), al_sym("cur_mode"), int64_t{61440}),
                              int64_t{49152}
                            ),
                            sexp(al_sym("=="), al_sym("cur_ino"), al_sym("ino")),
                            sexp(al_sym("=="), al_sym("cur_dev"), al_sym("dev"))
                          ),
                          sexp(
                            al_sym("sys-void"),
                            al_sym("unlinkat"),
                            int64_t{-100},
                            al_sym("path_cstr"),
                            int64_t{0}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("sfd")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("pub"),
                      al_sym("val"),
                      sexp(al_sym("call"), "rt_w1s_ux_fd_publish", al_sym("sfd"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("pub")), int64_t{7}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("pc2"),
                          al_sym("i64"),
                          sexp(
                            al_sym("+"),
                            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                            int64_t{16}
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("=="),
                          sexp(al_sym("call"), "rt_w1s_stat_path", al_sym("pc2"), int64_t{1}, al_sym("st")),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("cur_mode"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
                            ),
                            sexp(
                              al_sym("cur_ino"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{24})
                            ),
                            sexp(
                              al_sym("cur_dev"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{32})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("and"),
                              sexp(
                                al_sym("=="),
                                sexp(al_sym("and"), al_sym("cur_mode"), int64_t{61440}),
                                int64_t{49152}
                              ),
                              sexp(al_sym("=="), al_sym("cur_ino"), al_sym("ino")),
                              sexp(al_sym("=="), al_sym("cur_dev"), al_sym("dev"))
                            ),
                            sexp(al_sym("sys-void"), al_sym("unlinkat"), int64_t{-100}, al_sym("pc2"), int64_t{0})
                          )
                        )
                      )
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("pub"))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_unix_connect",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_ux_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("path")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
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
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("slen"), int64_t{1}),
              sexp(al_sym(">"), al_sym("slen"), int64_t{107})
            ),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sfd"),
                al_sym("i64"),
                sexp(al_sym("sys"), al_sym("socket"), int64_t{1}, int64_t{524289}, int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("sfd"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("sfd"), int64_t{4096}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("sfd")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sa"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{112}))
                ),
                sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})
              ),
              sexp(al_sym("call-void"), "rt_w1s_fill_sockaddr", al_sym("sa"), al_sym("path")),
              sexp(
                al_sym("while"),
                sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
                sexp(
                  al_sym("set!"),
                  al_sym("rc"),
                  sexp(al_sym("sys"), al_sym("connect"), al_sym("sfd"), al_sym("sa"), int64_t{110})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("sfd")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(al_sym("tailcall"), "rt_w1s_ux_fd_publish", al_sym("sfd"))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_unix_accept",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_ux_sb_chk"),
      sexp(al_sym("call-void"), "rt_w1s_helper_reap", int64_t{100}),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("lfd"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_ux_fd_get",
                sexp(al_sym("sar"), al_sym("hw"), int64_t{3}),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("lfd"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("cfd"), al_sym("i64"), int64_t{-4})),
            sexp(
              al_sym("while"),
              sexp(al_sym("=="), al_sym("cfd"), int64_t{-4}),
              sexp(
                al_sym("set!"),
                al_sym("cfd"),
                sexp(
                  al_sym("sys"),
                  al_sym("accept4"),
                  al_sym("lfd"),
                  int64_t{0},
                  int64_t{0},
                  int64_t{524288}
                )
              )
            ),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("lfd")),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cfd"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(al_sym("tailcall"), "rt_w1s_ux_fd_publish", al_sym("cfd"))
          )
        )
      )
    )
  );
}

/// Part 3 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines_part_03() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_ux_read_line_impl",
      sexp(
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("max_b"), al_sym("i64")),
        sexp(al_sym("tmo_ms"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_ux_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_ux_fd_get",
                sexp(al_sym("sar"), al_sym("hw"), int64_t{3}),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
              sexp(al_sym("deadline"), al_sym("i64"), int64_t{-1})
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
              int64_t{0},
              sexp(al_sym("+"), al_sym("fd"), int64_t{1})
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("tmo_ms"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                      int64_t{0},
                      int64_t{0}
                    ),
                    sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("dl"), al_sym("i64")), sexp(al_sym("ovf"), al_sym("b1"))),
                  sexp(
                    al_sym("add-ovf"),
                    al_sym("now"),
                    sexp(al_sym("*"), al_sym("tmo_ms"), int64_t{1000000})
                  ),
                  sexp(
                    al_sym("if"),
                    al_sym("ovf"),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                        int64_t{0},
                        int64_t{0}
                      ),
                      sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("deadline"), al_sym("dl"))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("cap"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("tmo_ms"), int64_t{0}),
                    sexp(al_sym("+"), al_sym("max_b"), int64_t{1}),
                    al_sym("max_b")
                  )
                ),
                sexp(al_sym("buf"), al_sym("i64"), int64_t{0}),
                sexp(
                  al_sym("sbuf"),
                  al_sym("i64"),
                  sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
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
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("got"), al_sym("i64"), int64_t{0}),
                  sexp(al_sym("failed"), al_sym("i64"), int64_t{0}),
                  sexp(
                    al_sym("peek_buf"),
                    al_sym("i64"),
                    sexp(al_sym("ptr->i64"), sexp(al_sym("alloca"), int64_t{4096}))
                  ),
                  sexp(
                    al_sym("pflags"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("deadline"), int64_t{0}),
                      int64_t{66},
                      int64_t{2}
                    )
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), int64_t{1}, int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("deadline"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("left"),
                          al_sym("i64"),
                          sexp(al_sym("-"), al_sym("deadline"), sexp(al_sym("call"), "rt_w1s_now_ns"))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<="), al_sym("left"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                          sexp(al_sym("break"))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("n"), al_sym("cap")),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                      sexp(al_sym("break"))
                    )
                  ),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("rem_cap"), al_sym("i64"), sexp(al_sym("-"), al_sym("cap"), al_sym("n"))),
                      sexp(
                        al_sym("want"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">"), al_sym("rem_cap"), int64_t{4096}),
                          int64_t{4096},
                          al_sym("rem_cap")
                        )
                      ),
                      sexp(
                        al_sym("rc"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sys"),
                          al_sym("recvfrom"),
                          al_sym("fd"),
                          al_sym("peek_buf"),
                          al_sym("want"),
                          al_sym("pflags"),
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
                      sexp(
                        al_sym("and"),
                        sexp(al_sym(">="), al_sym("deadline"), int64_t{0}),
                        sexp(al_sym("=="), al_sym("rc"), int64_t{-11})
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("left"),
                            al_sym("i64"),
                            sexp(al_sym("-"), al_sym("deadline"), sexp(al_sym("call"), "rt_w1s_now_ns"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<="), al_sym("left"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                            sexp(al_sym("break"))
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("prc"),
                              al_sym("i64"),
                              sexp(al_sym("call"), "rt_w1s_ppoll_fd", al_sym("fd"), int64_t{1}, al_sym("left"))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("or"),
                              sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
                              sexp(al_sym(">"), al_sym("prc"), int64_t{0})
                            ),
                            sexp(al_sym("continue"))
                          ),
                          sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                          sexp(al_sym("break"))
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym(">="), al_sym("deadline"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("failed"), int64_t{1})
                        ),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(al_sym("j"), al_sym("i64"), int64_t{0}),
                        sexp(al_sym("found_nl"), al_sym("i64"), int64_t{0})
                      ),
                      sexp(
                        al_sym("while"),
                        sexp(al_sym("<"), al_sym("j"), al_sym("rc")),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("=="),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(
                                al_sym("load"),
                                al_sym("i8"),
                                sexp(al_sym("i64->ptr"), al_sym("peek_buf")),
                                al_sym("j")
                              )
                            ),
                            int64_t{10}
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("found_nl"), int64_t{1}),
                            sexp(al_sym("break"))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("consume"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("found_nl"), int64_t{0}),
                              sexp(al_sym("+"), al_sym("j"), int64_t{1}),
                              al_sym("rc")
                            )
                          ),
                          sexp(
                            al_sym("cflags"),
                            al_sym("i64"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">="), al_sym("deadline"), int64_t{0}),
                              int64_t{64},
                              int64_t{0}
                            )
                          ),
                          sexp(al_sym("off"), al_sym("i64"), int64_t{0}),
                          sexp(al_sym("c_err"), al_sym("i64"), int64_t{0})
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("and"),
                            sexp(al_sym("=="), al_sym("buf"), int64_t{0}),
                            sexp(al_sym(">"), sexp(al_sym("+"), al_sym("n"), al_sym("consume")), int64_t{4096})
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("=="), sexp(al_sym("call"), "rt_w1s_sb_fits", al_sym("cap")), int64_t{0}),
                              sexp(
                                al_sym("progn"),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                                  int64_t{0},
                                  int64_t{0}
                                ),
                                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                                sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                                sexp(al_sym("ret"), sexp(nullptr))
                              )
                            ),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("mb"),
                                  al_sym("i64"),
                                  sexp(al_sym("call"), "rt_w1s_mmap_anon", al_sym("cap"), int64_t{0})
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("<="), al_sym("mb"), int64_t{0}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                                  sexp(al_sym("break"))
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("buf"), al_sym("mb")),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{88})),
                                int64_t{0},
                                al_sym("buf")
                              ),
                              sexp(
                                al_sym("store"),
                                al_sym("i64"),
                                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{312})),
                                int64_t{0},
                                al_sym("cap")
                              ),
                              sexp(
                                al_sym("let"),
                                sexp(sexp(al_sym("ci"), al_sym("i64"), int64_t{0})),
                                sexp(
                                  al_sym("while"),
                                  sexp(al_sym("<"), al_sym("ci"), al_sym("n")),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i8"),
                                    sexp(al_sym("i64->ptr"), al_sym("buf")),
                                    al_sym("ci"),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i8"),
                                      sexp(al_sym("i64->ptr"), al_sym("sbuf")),
                                      al_sym("ci")
                                    )
                                  ),
                                  sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
                                )
                              )
                            )
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("dst"),
                              al_sym("i64"),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
                                al_sym("buf"),
                                al_sym("sbuf")
                              )
                            )
                          ),
                          sexp(
                            al_sym("while"),
                            sexp(al_sym("<"), al_sym("off"), al_sym("consume")),
                            sexp(
                              al_sym("let"),
                              sexp(
                                sexp(
                                  al_sym("crc"),
                                  al_sym("i64"),
                                  sexp(
                                    al_sym("sys"),
                                    al_sym("recvfrom"),
                                    al_sym("fd"),
                                    sexp(al_sym("+"), sexp(al_sym("+"), al_sym("dst"), al_sym("n")), al_sym("off")),
                                    sexp(al_sym("-"), al_sym("consume"), al_sym("off")),
                                    al_sym("cflags"),
                                    int64_t{0},
                                    int64_t{0}
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("=="), al_sym("crc"), int64_t{-4}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(
                                    al_sym("if"),
                                    sexp(
                                      al_sym("and"),
                                      sexp(al_sym(">="), al_sym("deadline"), int64_t{0}),
                                      sexp(
                                        al_sym("<="),
                                        sexp(al_sym("-"), al_sym("deadline"), sexp(al_sym("call"), "rt_w1s_now_ns")),
                                        int64_t{0}
                                      )
                                    ),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(al_sym("set!"), al_sym("c_err"), int64_t{1}),
                                      sexp(al_sym("break"))
                                    )
                                  ),
                                  sexp(al_sym("continue"))
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(
                                  al_sym("and"),
                                  sexp(al_sym(">="), al_sym("deadline"), int64_t{0}),
                                  sexp(al_sym("=="), al_sym("crc"), int64_t{-11})
                                ),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("left"),
                                      al_sym("i64"),
                                      sexp(al_sym("-"), al_sym("deadline"), sexp(al_sym("call"), "rt_w1s_now_ns"))
                                    )
                                  ),
                                  sexp(
                                    al_sym("if"),
                                    sexp(al_sym("<="), al_sym("left"), int64_t{0}),
                                    sexp(
                                      al_sym("progn"),
                                      sexp(al_sym("set!"), al_sym("c_err"), int64_t{1}),
                                      sexp(al_sym("break"))
                                    )
                                  ),
                                  sexp(
                                    al_sym("let"),
                                    sexp(
                                      sexp(
                                        al_sym("prc"),
                                        al_sym("i64"),
                                        sexp(al_sym("call"), "rt_w1s_ppoll_fd", al_sym("fd"), int64_t{1}, al_sym("left"))
                                      )
                                    ),
                                    sexp(
                                      al_sym("if"),
                                      sexp(
                                        al_sym("or"),
                                        sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
                                        sexp(al_sym(">"), al_sym("prc"), int64_t{0})
                                      ),
                                      sexp(al_sym("continue"))
                                    ),
                                    sexp(al_sym("set!"), al_sym("c_err"), int64_t{1}),
                                    sexp(al_sym("break"))
                                  )
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("<="), al_sym("crc"), int64_t{0}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("set!"), al_sym("c_err"), int64_t{1}),
                                  sexp(al_sym("break"))
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("off"), sexp(al_sym("+"), al_sym("off"), al_sym("crc")))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("c_err"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("failed"), int64_t{1}),
                            sexp(al_sym("break"))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("got"), int64_t{1}),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("!="), al_sym("found_nl"), int64_t{0}),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), al_sym("j"))),
                            sexp(al_sym("break"))
                          )
                        ),
                        sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), al_sym("consume")))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{65520})),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("!="), al_sym("failed"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("got"), int64_t{0})
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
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
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                      )
                    ),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("src"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
                        al_sym("buf"),
                        al_sym("sbuf")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i8"),
                            sexp(al_sym("i64->ptr"), al_sym("src")),
                            sexp(al_sym("-"), al_sym("n"), int64_t{1})
                          )
                        ),
                        int64_t{13}
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("-"), al_sym("n"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("and"),
                      sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
                      sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("call"),
                          "rt_w1s_sb_fits",
                          sexp(
                            al_sym("+"),
                            al_sym("cap"),
                            sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{24}), int64_t{-8})
                          )
                        ),
                        int64_t{0}
                      )
                    ),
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
                      sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap")),
                      sexp(al_sym("call-void"), "rt_sandbox_mem_err"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("s"),
                        al_sym("val"),
                        sexp(al_sym("call"), "rt_w1s_str_from_buf", al_sym("src"), al_sym("n"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("buf"), int64_t{0}),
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
                        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("buf"), al_sym("cap"))
                      )
                    ),
                    sexp(al_sym("ret"), al_sym("s"))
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

/// Part 4 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 7 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines_part_04() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_unix_read_line",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("tailcall"),
        "rt_w1s_ux_read_line_impl",
        al_sym("h"),
        int64_t{16777216},
        int64_t{-1}
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_unix_read_line_bounded",
      sexp(
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("max_bytes"), al_sym("val")),
        sexp(al_sym("timeout_ms"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_ux_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("mw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("max_bytes"))),
          sexp(al_sym("tw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("timeout_ms")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tw"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("mb"), al_sym("i64"), sexp(al_sym("sar"), al_sym("mw"), int64_t{3})),
            sexp(al_sym("tm"), al_sym("i64"), sexp(al_sym("sar"), al_sym("tw"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("mb"), int64_t{1}),
              sexp(al_sym(">"), al_sym("mb"), int64_t{16777216}),
              sexp(al_sym("<"), al_sym("tm"), int64_t{1}),
              sexp(al_sym(">"), al_sym("tm"), int64_t{60000})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1s_ux_read_line_impl",
            al_sym("h"),
            al_sym("mb"),
            al_sym("tm")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_unix_write",
      sexp(sexp(al_sym("h"), al_sym("val")), sexp(al_sym("s"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_ux_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h"))),
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{2}),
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
              al_sym("fd"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_ux_fd_get",
                sexp(al_sym("sar"), al_sym("hw"), int64_t{3}),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("so"), al_sym("i64"), sexp(al_sym("-"), al_sym("sw"), int64_t{2})),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
              ),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("+"), al_sym("so"), int64_t{16})),
              sexp(al_sym("rem"), al_sym("i64"), al_sym("slen")),
              sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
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
                      al_sym("p"),
                      al_sym("rem"),
                      int64_t{16384},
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
                  sexp(al_sym("<="), al_sym("rc"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("rc"))),
                sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), al_sym("rc")))
              )
            ),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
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
      "rt_b_unix_write_bounded",
      sexp(
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("s"), al_sym("val")),
        sexp(al_sym("timeout_ms"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_ux_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h"))),
          sexp(al_sym("sw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("s"))),
          sexp(al_sym("tw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("timeout_ms")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tw"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("sw"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tm"), al_sym("i64"), sexp(al_sym("sar"), al_sym("tw"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("tm"), int64_t{1}),
              sexp(al_sym(">"), al_sym("tm"), int64_t{60000})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_prim_oob"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fd"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1s_ux_fd_get",
                  sexp(al_sym("sar"), al_sym("hw"), int64_t{3}),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
              sexp(al_sym("ret"), sexp(nullptr))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("deadline"), al_sym("i64"), int64_t{0})),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("dl"), al_sym("i64")), sexp(al_sym("ovf"), al_sym("b1"))),
                  sexp(
                    al_sym("add-ovf"),
                    al_sym("now"),
                    sexp(al_sym("*"), al_sym("tm"), int64_t{1000000})
                  ),
                  sexp(
                    al_sym("if"),
                    al_sym("ovf"),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("deadline"), al_sym("dl"))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("so"), al_sym("i64"), sexp(al_sym("-"), al_sym("sw"), int64_t{2})),
                    sexp(
                      al_sym("rem"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("so")), int64_t{8})
                    ),
                    sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("+"), al_sym("so"), int64_t{16})),
                    sexp(al_sym("ok"), al_sym("i64"), int64_t{1})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("left"),
                          al_sym("i64"),
                          sexp(al_sym("-"), al_sym("deadline"), sexp(al_sym("call"), "rt_w1s_now_ns"))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<="), al_sym("left"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                          sexp(al_sym("break"))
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
                            al_sym("sys"),
                            al_sym("sendto"),
                            al_sym("fd"),
                            al_sym("p"),
                            al_sym("rem"),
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
                          sexp(
                            sexp(
                              al_sym("left"),
                              al_sym("i64"),
                              sexp(al_sym("-"), al_sym("deadline"), sexp(al_sym("call"), "rt_w1s_now_ns"))
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("<="), al_sym("left"), int64_t{0}),
                            sexp(
                              al_sym("progn"),
                              sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                              sexp(al_sym("break"))
                            )
                          ),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("prc"),
                                al_sym("i64"),
                                sexp(al_sym("call"), "rt_w1s_ppoll_fd", al_sym("fd"), int64_t{4}, al_sym("left"))
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(
                                al_sym("or"),
                                sexp(al_sym("=="), al_sym("prc"), int64_t{-4}),
                                sexp(al_sym(">"), al_sym("prc"), int64_t{0})
                              ),
                              sexp(al_sym("continue"))
                            ),
                            sexp(al_sym("set!"), al_sym("ok"), int64_t{0}),
                            sexp(al_sym("break"))
                          )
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
                      sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), al_sym("rc"))),
                      sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), al_sym("rc")))
                    )
                  ),
                  sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("ok"), int64_t{0}),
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
      al_sym("routine"),
      "rt_b_unix_close",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_ux_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("fd"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_ux_fd_get",
                sexp(al_sym("sar"), al_sym("hw"), int64_t{3}),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
          sexp(al_sym("ret"), sexp(al_sym("true")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_sb_chk",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{8}),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("call-void"), "rt_sb_cap_err")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_unmap",
      sexp(
        sexp(al_sym("base"), al_sym("i64")),
        sexp(al_sym("sz"), al_sym("i64")),
        sexp(al_sym("fd1"), al_sym("i64"))
      ),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym(">"), al_sym("base"), int64_t{0}),
          sexp(al_sym(">"), al_sym("sz"), int64_t{0})
        ),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("base"), al_sym("sz"))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("fd1"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("close"), sexp(al_sym("-"), al_sym("fd1"), int64_t{1}))
      )
    )
  );
}

/// Part 5 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 2 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines_part_05() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_peer_dead",
      sexp(sexp(al_sym("fd1"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("fd1"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("apple"), sexp(al_sym("ret"), int64_t{0})),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("sys"),
                  al_sym("flock"),
                  sexp(al_sym("-"), al_sym("fd1"), int64_t{1}),
                  int64_t{5}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("rc"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("sys-void"),
                  al_sym("flock"),
                  sexp(al_sym("-"), al_sym("fd1"), int64_t{1}),
                  int64_t{8}
                ),
                sexp(al_sym("ret"), int64_t{1})
              )
            ),
            sexp(al_sym("ret"), int64_t{0})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_release",
      sexp(sexp(al_sym("idx"), al_sym("i64")), sexp(al_sym("poison"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_w1s_ux_lock"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "rt_shm_tab"),
                sexp(al_sym("shl"), al_sym("idx"), int64_t{6})
              )
            )
          ),
          sexp(
            al_sym("st"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{1}), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
              ),
              sexp(
                al_sym("sz"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
              ),
              sexp(
                al_sym("fd1"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{48})
              )
            ),
            sexp(al_sym("memset"), al_sym("sp"), int64_t{0}, int64_t{64}),
            sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
            sexp(
              al_sym("call-void"),
              "rt_w1s_shm_unmap",
              al_sym("base"),
              al_sym("sz"),
              al_sym("fd1")
            )
          ),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              al_sym("sp"),
              int64_t{24},
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("poison"), int64_t{0}),
                int64_t{4},
                int64_t{0}
              )
            ),
            sexp(al_sym("call-void"), "rt_w1s_ux_unlock")
          )
        )
      )
    )
  );
}

/// Part 6 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines_part_06() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_shm_ring_attach",
      sexp(sexp(al_sym("path"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_shm_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("path")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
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
              al_sym("slen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
                int64_t{8}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("slen"), int64_t{1}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(al_sym("call-void"), "rt_w1s_str_check_no_nul", al_sym("path")),
          sexp(
            al_sym("impl"),
            sexp(al_sym("apple"), sexp(al_sym("ret"), sexp(nullptr))),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("oflags"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("arch-id")), int64_t{0}),
                      int64_t{655362},
                      int64_t{557058}
                    )
                  ),
                  sexp(
                    al_sym("p_cstr"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("path")), int64_t{2}),
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("fd"), al_sym("i64"), int64_t{-4})
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("=="), al_sym("fd"), int64_t{-4}),
                  sexp(
                    al_sym("set!"),
                    al_sym("fd"),
                    sexp(
                      al_sym("sys"),
                      al_sym("openat"),
                      int64_t{-100},
                      al_sym("p_cstr"),
                      al_sym("oflags"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
                  sexp(al_sym("ret"), sexp(nullptr))
                ),
                sexp(
                  al_sym("let*"),
                  sexp(
                    sexp(al_sym("stb"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48})),
                    sexp(
                      al_sym("src"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("stb"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("src"), int64_t{0}),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("mode"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("stb"), int64_t{0})
                      ),
                      sexp(
                        al_sym("fsize"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("stb"), int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("mode"), int64_t{61440}), int64_t{32768}),
                        sexp(al_sym("<"), al_sym("fsize"), int64_t{65536}),
                        sexp(al_sym(">"), al_sym("fsize"), int64_t{268435456})
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                        sexp(al_sym("ret"), sexp(nullptr))
                      )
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
                            al_sym("fsize"),
                            int64_t{3},
                            int64_t{1},
                            al_sym("fd"),
                            int64_t{0}
                          )
                        )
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
                          sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                          sexp(al_sym("ret"), sexp(nullptr))
                        )
                      ),
                      sexp(
                        al_sym("let*"),
                        sexp(
                          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("base"))),
                          sexp(
                            al_sym("m_lo"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{0})
                            )
                          ),
                          sexp(
                            al_sym("m_hi"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{4})
                            )
                          ),
                          sexp(
                            al_sym("ver"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("hflags"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{12})
                            )
                          ),
                          sexp(
                            al_sym("req_off"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{16})
                            )
                          ),
                          sexp(
                            al_sym("req_cap"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{20})
                            )
                          ),
                          sexp(
                            al_sym("resp_off"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{24})
                            )
                          ),
                          sexp(
                            al_sym("resp_cap"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i32"), al_sym("bp"), int64_t{28})
                            )
                          ),
                          sexp(
                            al_sym("rq_seq"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{32})
                            )
                          ),
                          sexp(
                            al_sym("rs_seq"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                            )
                          ),
                          sexp(
                            al_sym("req_end"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("req_off"), al_sym("req_cap"))
                          ),
                          sexp(
                            al_sym("resp_end"),
                            al_sym("i64"),
                            sexp(al_sym("+"), al_sym("resp_off"), al_sym("resp_cap"))
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            sexp(al_sym("!="), al_sym("m_lo"), int64_t{1313620312}),
                            sexp(al_sym("!="), al_sym("m_hi"), int64_t{827148371}),
                            sexp(al_sym("!="), al_sym("ver"), int64_t{2}),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hflags"), int64_t{1}), int64_t{0}),
                            sexp(al_sym("!="), al_sym("rs_seq"), al_sym("rq_seq")),
                            sexp(al_sym("u>"), al_sym("rq_seq"), int64_t{2147483647}),
                            sexp(al_sym("<"), al_sym("req_off"), int64_t{64}),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("req_off"), int64_t{63}), int64_t{0}),
                            sexp(al_sym("<"), al_sym("req_cap"), int64_t{4096}),
                            sexp(al_sym(">"), al_sym("req_end"), al_sym("fsize")),
                            sexp(al_sym("<"), al_sym("resp_off"), int64_t{64}),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("resp_off"), int64_t{63}), int64_t{0}),
                            sexp(al_sym("<"), al_sym("resp_cap"), int64_t{4096}),
                            sexp(al_sym(">"), al_sym("resp_end"), al_sym("fsize")),
                            sexp(
                              al_sym("and"),
                              sexp(al_sym(">"), al_sym("req_end"), al_sym("resp_off")),
                              sexp(al_sym(">"), al_sym("resp_end"), al_sym("req_off"))
                            )
                          ),
                          sexp(
                            al_sym("progn"),
                            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("base"), al_sym("fsize")),
                            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
                            sexp(al_sym("ret"), sexp(nullptr))
                          )
                        ),
                        sexp(
                          al_sym("let"),
                          sexp(sexp(al_sym("fd1"), al_sym("i64"), int64_t{0})),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hflags"), int64_t{2}), int64_t{0}),
                            sexp(al_sym("set!"), al_sym("fd1"), sexp(al_sym("+"), al_sym("fd"), int64_t{1})),
                            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd"))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(
                              al_sym("!="),
                              sexp(al_sym("call"), "rt_w1s_shm_peer_dead", al_sym("fd1")),
                              int64_t{0}
                            ),
                            sexp(
                              al_sym("progn"),
                              sexp(
                                al_sym("call-void"),
                                "rt_w1s_shm_unmap",
                                al_sym("base"),
                                al_sym("fsize"),
                                al_sym("fd1")
                              ),
                              sexp(al_sym("ret"), sexp(nullptr))
                            )
                          ),
                          sexp(al_sym("call-void"), "rt_w1s_ux_lock"),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(al_sym("tab"), al_sym("i64"), sexp(al_sym("sym-addr"), "rt_shm_tab")),
                              sexp(al_sym("idx"), al_sym("i64"), int64_t{-1}),
                              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
                            ),
                            sexp(
                              al_sym("while"),
                              sexp(al_sym("<"), al_sym("i"), int64_t{32}),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("ep"),
                                    al_sym("ptr"),
                                    sexp(
                                      al_sym("i64->ptr"),
                                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("i"), int64_t{6}))
                                    )
                                  )
                                ),
                                sexp(
                                  al_sym("if"),
                                  sexp(
                                    al_sym("and"),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{0}),
                                      int64_t{0}
                                    ),
                                    sexp(
                                      al_sym("=="),
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("ep"), int64_t{24}),
                                      int64_t{0}
                                    )
                                  ),
                                  sexp(
                                    al_sym("progn"),
                                    sexp(al_sym("set!"), al_sym("idx"), al_sym("i")),
                                    sexp(al_sym("break"))
                                  )
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<"), al_sym("idx"), int64_t{0}),
                              sexp(
                                al_sym("progn"),
                                sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
                                sexp(
                                  al_sym("call-void"),
                                  "rt_w1s_shm_unmap",
                                  al_sym("base"),
                                  al_sym("fsize"),
                                  al_sym("fd1")
                                ),
                                sexp(al_sym("ret"), sexp(nullptr))
                              )
                            ),
                            sexp(
                              al_sym("let*"),
                              sexp(
                                sexp(
                                  al_sym("gp"),
                                  al_sym("ptr"),
                                  sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_shm_generation"))
                                ),
                                sexp(
                                  al_sym("gen"),
                                  al_sym("i64"),
                                  sexp(al_sym("load"), al_sym("i64"), al_sym("gp"), int64_t{0})
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("u>="), al_sym("gen"), int64_t{18014398509481983LL}),
                                sexp(
                                  al_sym("progn"),
                                  sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
                                  sexp(
                                    al_sym("call-void"),
                                    "rt_w1s_shm_unmap",
                                    al_sym("base"),
                                    al_sym("fsize"),
                                    al_sym("fd1")
                                  ),
                                  sexp(al_sym("ret"), sexp(nullptr))
                                )
                              ),
                              sexp(al_sym("set!"), al_sym("gen"), sexp(al_sym("+"), al_sym("gen"), int64_t{1})),
                              sexp(al_sym("store"), al_sym("i64"), al_sym("gp"), int64_t{0}, al_sym("gen")),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("handle"),
                                    al_sym("i64"),
                                    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen"), int64_t{5}), al_sym("idx"))
                                  ),
                                  sexp(
                                    al_sym("sp"),
                                    al_sym("ptr"),
                                    sexp(
                                      al_sym("i64->ptr"),
                                      sexp(al_sym("+"), al_sym("tab"), sexp(al_sym("shl"), al_sym("idx"), int64_t{6}))
                                    )
                                  )
                                ),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, al_sym("handle")),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{8}, al_sym("base")),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{16}, al_sym("fsize")),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, int64_t{0}),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  al_sym("sp"),
                                  int64_t{32},
                                  sexp(
                                    al_sym("or"),
                                    al_sym("req_off"),
                                    sexp(al_sym("shl"), al_sym("req_cap"), int64_t{32})
                                  )
                                ),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i64"),
                                  al_sym("sp"),
                                  int64_t{40},
                                  sexp(
                                    al_sym("or"),
                                    al_sym("resp_off"),
                                    sexp(al_sym("shl"), al_sym("resp_cap"), int64_t{32})
                                  )
                                ),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{48}, al_sym("fd1")),
                                sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{56}, int64_t{0}),
                                sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
                                sexp(
                                  al_sym("ret"),
                                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("handle"), int64_t{3}))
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

/// Part 7 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 4 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines_part_07() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_classify",
      sexp(
        sexp(al_sym("bp"), al_sym("ptr")),
        sexp(al_sym("want"), al_sym("i64")),
        sexp(al_sym("rs"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("=="),
          sexp(al_sym("and"), al_sym("rs"), int64_t{2147483647}),
          al_sym("want")
        ),
        sexp(al_sym("ret"), int64_t{1})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rs"), int64_t{2147483648LL}), int64_t{0}),
        sexp(al_sym("ret"), int64_t{2})
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{12})
            ),
            int64_t{1}
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
              ),
              int64_t{2147483647}
            ),
            al_sym("want")
          ),
          sexp(al_sym("ret"), int64_t{1}),
          sexp(al_sym("ret"), int64_t{2})
        )
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_deadline",
      sexp(sexp(al_sym("tmo"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("tmo"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-1})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("now"), int64_t{0}),
          sexp(al_sym("ret"), int64_t{-1})
        ),
        sexp(
          al_sym("let-mv"),
          sexp(sexp(al_sym("dl"), al_sym("i64")), sexp(al_sym("ovf"), al_sym("b1"))),
          sexp(
            al_sym("add-ovf"),
            al_sym("now"),
            sexp(al_sym("*"), al_sym("tmo"), int64_t{1000000})
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("if"), al_sym("ovf"), int64_t{9223372036854775807LL}, al_sym("dl"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_call_begin",
      sexp(
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("req"), al_sym("val")),
        sexp(al_sym("timeout_ms"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("call-void"), "rt_w1s_shm_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h"))),
          sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("req"))),
          sexp(al_sym("tw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("timeout_ms")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("tw"), int64_t{7}), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("rw"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), int64_t{-1})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3})),
            sexp(al_sym("tmo"), al_sym("i64"), sexp(al_sym("sar"), al_sym("tw"), int64_t{3})),
            sexp(al_sym("ro"), al_sym("i64"), sexp(al_sym("-"), al_sym("rw"), int64_t{2}))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("hi"), int64_t{32}),
              sexp(al_sym("<"), al_sym("tmo"), int64_t{0}),
              sexp(al_sym(">"), al_sym("tmo"), int64_t{3600000})
            ),
            sexp(al_sym("ret"), int64_t{-1})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("and"), al_sym("hi"), int64_t{31})),
              sexp(
                al_sym("rlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ro")), int64_t{8})
              ),
              sexp(al_sym("base"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("reqw"), al_sym("i64"), int64_t{0})
            ),
            sexp(al_sym("call-void"), "rt_w1s_ux_lock"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "rt_shm_tab"),
                      sexp(al_sym("shl"), al_sym("idx"), int64_t{6})
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                    al_sym("hi")
                  ),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("reqw"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{32})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("rlen"), sexp(al_sym("shr"), al_sym("reqw"), int64_t{32})),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
                  sexp(al_sym("ret"), int64_t{-1})
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, int64_t{2}),
              sexp(
                al_sym("set!"),
                al_sym("base"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
              ),
              sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("base"))),
                  sexp(
                    al_sym("cur_req"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("rs"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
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
                        al_sym("and"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{12})
                        ),
                        int64_t{1}
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("u>"), al_sym("cur_req"), int64_t{2147483647}),
                    sexp(al_sym("!="), al_sym("rs"), al_sym("cur_req"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1s_shm_release", al_sym("idx"), int64_t{1}),
                    sexp(al_sym("ret"), int64_t{-1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("rlen"), int64_t{0}),
                  sexp(
                    al_sym("memcpy"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        al_sym("base"),
                        sexp(al_sym("and"), al_sym("reqw"), int64_t{4294967295LL})
                      )
                    ),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ro"), int64_t{16})),
                    al_sym("rlen")
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i32"),
                  al_sym("bp"),
                  int64_t{36},
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("rlen"))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("new_req"),
                      al_sym("i64"),
                      sexp(
                        al_sym("and"),
                        sexp(al_sym("+"), al_sym("cur_req"), int64_t{1}),
                        int64_t{2147483647}
                      )
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{56}, al_sym("new_req")),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i32"),
                    al_sym("bp"),
                    int64_t{32},
                    sexp(al_sym("trunc"), al_sym("i32"), al_sym("new_req"))
                  ),
                  sexp(al_sym("fence")),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("!="),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{40})
                      ),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("sys-void"),
                      al_sym("futex"),
                      sexp(al_sym("+"), al_sym("base"), int64_t{32}),
                      int64_t{1},
                      int64_t{1},
                      int64_t{0},
                      int64_t{0},
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("ret"), al_sym("idx"))
                )
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_call_wait",
      sexp(
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("spin_iters"), al_sym("i64")),
        sexp(al_sym("deadline_ns"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sp"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("sym-addr"), "rt_shm_tab"),
                sexp(al_sym("shl"), al_sym("idx"), int64_t{6})
              )
            )
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
          ),
          sexp(
            al_sym("fd1"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{48})
          ),
          sexp(
            al_sym("want"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{56})
          ),
          sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("base"))),
          sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16})),
          sexp(
            al_sym("fast_lim"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("deadline_ns"), int64_t{0}),
                sexp(al_sym(">"), al_sym("spin_iters"), int64_t{1024})
              ),
              int64_t{1024},
              al_sym("spin_iters")
            )
          ),
          sexp(al_sym("spin"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("spin"), al_sym("fast_lim")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("s0"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1s_shm_classify",
                  al_sym("bp"),
                  al_sym("want"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("s0"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("s0"))
            )
          ),
          sexp(al_sym("spin-hint")),
          sexp(al_sym("set!"), al_sym("spin"), sexp(al_sym("+"), al_sym("spin"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("s1"),
              al_sym("i64"),
              sexp(
                al_sym("call"),
                "rt_w1s_shm_classify",
                al_sym("bp"),
                al_sym("want"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("s1"), int64_t{0}),
              sexp(al_sym("<"), al_sym("deadline_ns"), int64_t{0})
            ),
            sexp(al_sym("ret"), al_sym("s1"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("spin_iters"), int64_t{4000}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("t0"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("t0"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), al_sym("t0"), al_sym("deadline_ns")),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("call"),
                    "rt_w1s_shm_classify",
                    al_sym("bp"),
                    al_sym("want"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                    )
                  )
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("spin_dl"), al_sym("i64")), sexp(al_sym("ovf"), al_sym("b1"))),
                  sexp(al_sym("add-ovf"), al_sym("t0"), int64_t{4000000}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("cap_dl"),
                        al_sym("i64"),
                        sexp(
                          al_sym("if"),
                          sexp(
                            al_sym("or"),
                            al_sym("ovf"),
                            sexp(al_sym(">="), al_sym("spin_dl"), al_sym("deadline_ns"))
                          ),
                          al_sym("deadline_ns"),
                          al_sym("spin_dl")
                        )
                      ),
                      sexp(al_sym("keep"), al_sym("i64"), int64_t{1})
                    ),
                    sexp(
                      al_sym("while"),
                      sexp(al_sym("=="), al_sym("keep"), int64_t{1}),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("k"), al_sym("i64"), int64_t{0})),
                        sexp(
                          al_sym("while"),
                          sexp(al_sym("<"), al_sym("k"), int64_t{1024}),
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(
                                al_sym("sk"),
                                al_sym("i64"),
                                sexp(
                                  al_sym("call"),
                                  "rt_w1s_shm_classify",
                                  al_sym("bp"),
                                  al_sym("want"),
                                  sexp(
                                    al_sym("zext"),
                                    al_sym("i64"),
                                    sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                                  )
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("!="), al_sym("sk"), int64_t{0}),
                              sexp(al_sym("ret"), al_sym("sk"))
                            )
                          ),
                          sexp(al_sym("spin-hint")),
                          sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
                        )
                      ),
                      sexp(
                        al_sym("let"),
                        sexp(sexp(al_sym("tn"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("<"), al_sym("tn"), int64_t{0}),
                          sexp(al_sym("set!"), al_sym("keep"), int64_t{0}),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym(">="), al_sym("tn"), al_sym("deadline_ns")),
                            sexp(
                              al_sym("ret"),
                              sexp(
                                al_sym("call"),
                                "rt_w1s_shm_classify",
                                al_sym("bp"),
                                al_sym("want"),
                                sexp(
                                  al_sym("zext"),
                                  al_sym("i64"),
                                  sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                                )
                              )
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym(">="), al_sym("tn"), al_sym("cap_dl")),
                              sexp(al_sym("set!"), al_sym("keep"), int64_t{0})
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
          al_sym("while"),
          sexp(al_sym("=="), int64_t{1}, int64_t{1}),
          sexp(
            al_sym("store-rel"),
            al_sym("i32"),
            al_sym("bp"),
            int64_t{52},
            sexp(al_sym("trunc"), al_sym("i32"), int64_t{1})
          ),
          sexp(al_sym("fence")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("rs"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                )
              ),
              sexp(
                al_sym("s2"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1s_shm_classify", al_sym("bp"), al_sym("want"), al_sym("rs"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("s2"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i32"),
                  al_sym("bp"),
                  int64_t{52},
                  sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                ),
                sexp(al_sym("ret"), al_sym("s2"))
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("now"), al_sym("i64"), sexp(al_sym("call"), "rt_w1s_now_ns"))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("now"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("now"), al_sym("deadline_ns"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store-rel"),
                    al_sym("i32"),
                    al_sym("bp"),
                    int64_t{52},
                    sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(
                      al_sym("call"),
                      "rt_w1s_shm_classify",
                      al_sym("bp"),
                      al_sym("want"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                      )
                    )
                  )
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("slice"),
                    al_sym("i64"),
                    sexp(al_sym("-"), al_sym("deadline_ns"), al_sym("now"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("slice"), int64_t{100000000}),
                  sexp(al_sym("set!"), al_sym("slice"), int64_t{100000000})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ts"),
                  int64_t{0},
                  sexp(al_sym("sdiv"), al_sym("slice"), int64_t{1000000000})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("ts"),
                  int64_t{8},
                  sexp(al_sym("srem"), al_sym("slice"), int64_t{1000000000})
                ),
                sexp(
                  al_sym("sys-void"),
                  al_sym("futex"),
                  sexp(al_sym("+"), al_sym("base"), int64_t{44}),
                  int64_t{0},
                  al_sym("rs"),
                  sexp(al_sym("ptr->i64"), al_sym("ts")),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i32"),
                  al_sym("bp"),
                  int64_t{52},
                  sexp(al_sym("trunc"), al_sym("i32"), int64_t{0})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("s3"),
                      al_sym("i64"),
                      sexp(
                        al_sym("call"),
                        "rt_w1s_shm_classify",
                        al_sym("bp"),
                        al_sym("want"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("s3"), int64_t{0}),
                    sexp(al_sym("ret"), al_sym("s3"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("call"), "rt_w1s_shm_peer_dead", al_sym("fd1")),
                    int64_t{0}
                  ),
                  sexp(al_sym("ret"), int64_t{3})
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

/// Part 8 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
// local
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines_part_08() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_w1s_shm_call_finish",
      sexp(
        sexp(al_sym("hi"), al_sym("i64")),
        sexp(al_sym("idx"), al_sym("i64")),
        sexp(al_sym("st"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("st"), int64_t{1}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_shm_release", al_sym("idx"), int64_t{1}),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("ent"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("sym-addr"), "rt_shm_tab"),
              sexp(al_sym("shl"), al_sym("idx"), int64_t{6})
            )
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ent")), int64_t{8})
          ),
          sexp(
            al_sym("want"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ent")),
              int64_t{56}
            )
          ),
          sexp(
            al_sym("respw"),
            al_sym("i64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("ent")),
              int64_t{40}
            )
          ),
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(
                al_sym("load-acq"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("base")),
                int64_t{48}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("rlen"), sexp(al_sym("shr"), al_sym("respw"), int64_t{32})),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_shm_release", al_sym("idx"), int64_t{1}),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1s_shm_release", al_sym("idx"), int64_t{0}),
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
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("rlen"), int64_t{67108864}),
                sexp(al_sym("call"), "rt_w1s_str_alloc_large", al_sym("rlen"), int64_t{0}),
                sexp(al_sym("call"), "rt_str_alloc", al_sym("rlen"))
              )
            ),
            sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("ent"))),
            sexp(al_sym("bp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("base")))
          ),
          sexp(al_sym("call-void"), "rt_w1s_ux_lock"),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0}),
                al_sym("hi")
              ),
              sexp(
                al_sym("!="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24}),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
              sexp(al_sym("ret"), sexp(nullptr))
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
                  sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{32})
                ),
                al_sym("want")
              ),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load-acq"), al_sym("i32"), al_sym("bp"), int64_t{44})
                  ),
                  int64_t{2147483647}
                ),
                al_sym("want")
              )
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{24}, int64_t{2}),
          sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
          sexp(
            al_sym("memcpy"),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out")), int64_t{2}),
                int64_t{16}
              )
            ),
            sexp(
              al_sym("i64->ptr"),
              sexp(
                al_sym("+"),
                al_sym("base"),
                sexp(al_sym("and"), al_sym("respw"), int64_t{4294967295LL})
              )
            ),
            al_sym("rlen")
          ),
          sexp(al_sym("call-void"), "rt_w1s_shm_release", al_sym("idx"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("out"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_shm_ring_call",
      sexp(
        sexp(al_sym("h"), al_sym("val")),
        sexp(al_sym("req"), al_sym("val")),
        sexp(al_sym("timeout_ms"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("idx"),
            al_sym("i64"),
            sexp(
              al_sym("call"),
              "rt_w1s_shm_call_begin",
              al_sym("h"),
              al_sym("req"),
              al_sym("timeout_ms")
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("idx"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("st"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1s_shm_call_wait", al_sym("idx"), int64_t{256}, int64_t{-1})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("st"), int64_t{0}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("tmo"),
                  al_sym("i64"),
                  sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("timeout_ms")), int64_t{3})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), al_sym("tmo"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("st"),
                  sexp(al_sym("call"), "rt_w1s_shm_call_wait", al_sym("idx"), int64_t{3744}, int64_t{-1})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("dl"),
                      al_sym("i64"),
                      sexp(al_sym("call"), "rt_w1s_shm_deadline", al_sym("tmo"))
                    )
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("st"),
                    sexp(al_sym("call"), "rt_w1s_shm_call_wait", al_sym("idx"), int64_t{4000}, al_sym("dl"))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1s_shm_call_finish",
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("h")), int64_t{3}),
            al_sym("idx"),
            al_sym("st")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_shm_ring_close",
      sexp(sexp(al_sym("h"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("call-void"), "rt_w1s_shm_sb_chk"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("hw"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("h")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hw"), int64_t{7}), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("hw"), int64_t{3}))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("hi"), int64_t{32}),
            sexp(al_sym("ret"), sexp(nullptr))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("idx"), al_sym("i64"), sexp(al_sym("and"), al_sym("hi"), int64_t{31}))),
            sexp(al_sym("call-void"), "rt_w1s_ux_lock"),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("sp"),
                  al_sym("ptr"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("sym-addr"), "rt_shm_tab"),
                      sexp(al_sym("shl"), al_sym("idx"), int64_t{6})
                    )
                  )
                ),
                sexp(
                  al_sym("cur"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
                ),
                sexp(
                  al_sym("st"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("cur"), al_sym("hi")),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{1}), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("st"), int64_t{2}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("sp"), int64_t{0}, int64_t{0}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("sp"),
                    int64_t{24},
                    sexp(al_sym("or"), al_sym("st"), int64_t{1})
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
                  sexp(al_sym("ret"), sexp(al_sym("true")))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("base"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                    ),
                    sexp(
                      al_sym("sz"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                    ),
                    sexp(
                      al_sym("fd1"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{48})
                    )
                  ),
                  sexp(al_sym("memset"), al_sym("sp"), int64_t{0}, int64_t{64}),
                  sexp(al_sym("call-void"), "rt_w1s_ux_unlock"),
                  sexp(
                    al_sym("call-void"),
                    "rt_w1s_shm_unmap",
                    al_sym("base"),
                    al_sym("sz"),
                    al_sym("fd1")
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("true")))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Assembles the unix-routines Alien-S v2 routine bundle by appending its 8 decomposed parts.
[[nodiscard]] AlVal xa_air_rt_w1s_unix_routines() {
  return al_append(al_append(al_append(al_append(al_append(al_append(al_append(xa_air_rt_w1s_unix_routines_part_01(), xa_air_rt_w1s_unix_routines_part_02()), xa_air_rt_w1s_unix_routines_part_03()), xa_air_rt_w1s_unix_routines_part_04()), xa_air_rt_w1s_unix_routines_part_05()), xa_air_rt_w1s_unix_routines_part_06()), xa_air_rt_w1s_unix_routines_part_07()), xa_air_rt_w1s_unix_routines_part_08());
}

