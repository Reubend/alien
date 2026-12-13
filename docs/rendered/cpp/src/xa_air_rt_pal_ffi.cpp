// [Alien pure view (cpp) | 34 fns, 0 structs | 0 effectful]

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

/// Enforce the foreign-memory capability gate and marshal scalar values.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_scalars() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_sb_cap_val",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_sb_cap_err"),
      sexp(al_sym("ret"), sexp(nullptr))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_sb_cap_i64",
      nullptr,
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("noreturn")),
      sexp(al_sym("call-void"), "rt_sb_cap_err"),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_trap_msg",
      sexp(sexp(al_sym("msg"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_fatal_str", al_sym("msg"))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_i64_to_val",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_i64_to_val", al_sym("x"))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_u64_to_val",
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_u64_to_val", al_sym("x"))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_i64",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_val_to_raw_i64", al_sym("v"))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_u64",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v"))),
          sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("tg"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("w"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("ret"), al_sym("n"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("tg"), int64_t{6}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_num"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{6})),
            sexp(
              al_sym("sign"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
            ),
            sexp(
              al_sym("nl"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("obj")),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("sign"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("nl"), int64_t{2})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("u"), al_sym("i64"), int64_t{0})),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("nl"), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("lp"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{24}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("u"),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("nl"), int64_t{2}),
                  sexp(
                    al_sym("set!"),
                    al_sym("u"),
                    sexp(
                      al_sym("or"),
                      al_sym("u"),
                      sexp(
                        al_sym("shl"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), al_sym("lp"), int64_t{4})
                        ),
                        int64_t{32}
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("u"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_i32",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("x"), int64_t{-2147483648}),
            sexp(al_sym(">"), al_sym("x"), int64_t{2147483647})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("x"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_u32",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("x"), int64_t{4294967295LL}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("x"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_f64",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_f64_unbox", al_sym("v"))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_f32",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("f32")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("d"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("v")))),
        sexp(al_sym("ret"), sexp(al_sym("f64->f32"), al_sym("d")))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_bool",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("val->i64"), al_sym("v")), int64_t{7}),
        sexp(al_sym("ret"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{1})
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_box_f64",
      sexp(sexp(al_sym("x"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("tailcall"), "rt_f64_box", al_sym("x"))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_bool_to_val",
      sexp(sexp(al_sym("b"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("b"), int64_t{0}),
        sexp(al_sym("ret"), sexp(nullptr)),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_val_t")),
            int64_t{0}
          )
        )
      )
    )
  );
}

/// Marshal C strings and unwind temporary allocations.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_strings_and_cleanup() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_cstr_to_val",
      sexp(sexp(al_sym("p"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("p"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
          sexp(al_sym("found"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("wasm32"),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(al_sym("shl"), sexp(al_sym("call"), "rt_wasm_memory_size"), int64_t{16})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("p"), al_sym("top")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("n"), int64_t{16777216}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u>="), al_sym("n"), sexp(al_sym("-"), al_sym("top"), al_sym("p"))),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                    sexp(al_sym("ret"), sexp(nullptr))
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
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("n"))),
                        int64_t{0}
                      )
                    ),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("found"), int64_t{1}),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("n"), int64_t{16777216}),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<"), sexp(al_sym("+"), al_sym("p"), al_sym("n")), al_sym("p")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_ptr_ovf")),
                  sexp(al_sym("ret"), sexp(nullptr))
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
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), al_sym("n"))),
                      int64_t{0}
                    )
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("found"), int64_t{1}),
                  sexp(al_sym("break"))
                )
              ),
              sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("found"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_cstr_term")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))),
            sexp(
              al_sym("dst"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("memcpy"),
              sexp(al_sym("i64->ptr"), al_sym("dst")),
              sexp(al_sym("i64->ptr"), al_sym("p")),
              al_sym("n")
            )
          ),
          sexp(al_sym("ret"), al_sym("s"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_cbytes_to_val",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("n"), int64_t{0}),
          sexp(al_sym(">"), al_sym("n"), int64_t{1073741824})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("n"), int64_t{0}),
        sexp(al_sym("tailcall"), "rt_str_alloc", int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("p"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))),
          sexp(
            al_sym("dst"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
              int64_t{16}
            )
          )
        ),
        sexp(
          al_sym("memcpy"),
          sexp(al_sym("i64->ptr"), al_sym("dst")),
          sexp(al_sym("i64->ptr"), al_sym("p")),
          al_sym("n")
        ),
        sexp(al_sym("ret"), al_sym("s"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_val_to_cstr_buf",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_i64")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), int64_t{0})
          )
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
            sexp(al_sym("src"), al_sym("i64"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
            sexp(al_sym("i"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("slen"), int64_t{268435456}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
              sexp(al_sym("ret"), int64_t{0})
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), al_sym("i"))),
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
                      sexp(al_sym("-"), al_sym("x"), int64_t{72340172838076673LL}),
                      sexp(al_sym("xor"), al_sym("x"), int64_t{-1})
                    ),
                    int64_t{-9187201950435737472LL}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_cstr_nul")),
                  sexp(al_sym("ret"), int64_t{0})
                )
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
            )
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
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("src"), al_sym("i"))),
                    int64_t{0}
                  )
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_cstr_nul")),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("slen"), int64_t{1024}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70080})),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("need"),
                  al_sym("i64"),
                  sexp(al_sym("and"), sexp(al_sym("+"), al_sym("slen"), int64_t{32}), int64_t{-16})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("top"), int64_t{0}),
                  sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("top"), al_sym("need")), int64_t{2048})
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("node"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("tc"), int64_t{70144}), al_sym("top"))
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("node")),
                    int64_t{0},
                    sexp(al_sym("tc-load"), al_sym("ffi-cleanup-top"))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("node")),
                    int64_t{8},
                    int64_t{0}
                  ),
                  sexp(al_sym("tc-store"), al_sym("ffi-cleanup-top"), al_sym("node")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70080})),
                    int64_t{0},
                    sexp(al_sym("+"), al_sym("top"), al_sym("need"))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("node"), int64_t{16})),
                      sexp(al_sym("i64->ptr"), al_sym("src")),
                      al_sym("slen")
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(al_sym("+"), sexp(al_sym("+"), al_sym("node"), int64_t{16}), al_sym("slen"))
                    ),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("node"), int64_t{16}))
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("tot"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("slen"), int64_t{17}), int64_t{4095}),
                  int64_t{-4096}
                )
              ),
              sexp(
                al_sym("m"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_pal_mmap_anon", al_sym("tot"))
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
                sexp(al_sym("call-void"), "rt_gc_oom"),
                sexp(al_sym("ret"), int64_t{0})
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("prev"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("ffi-cleanup-top")))),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("m")),
                int64_t{0},
                al_sym("prev")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("m")),
                int64_t{8},
                al_sym("tot")
              ),
              sexp(al_sym("tc-store"), al_sym("ffi-cleanup-top"), al_sym("m"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("slen"), int64_t{0}),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("m"), int64_t{16})),
                sexp(al_sym("i64->ptr"), al_sym("src")),
                al_sym("slen")
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), sexp(al_sym("+"), al_sym("m"), int64_t{16}), al_sym("slen"))
              ),
              int64_t{0},
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
            ),
            sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("m"), int64_t{16}))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_cleanup_free_node",
      sexp(sexp(al_sym("node"), al_sym("i64")), sexp(al_sym("sz"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{70080})),
            int64_t{0},
            sexp(al_sym("-"), al_sym("node"), sexp(al_sym("+"), al_sym("tc"), int64_t{70144}))
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("sz"), int64_t{1}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("np"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("node"))),
            sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base")))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{16}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{24}, int64_t{0}),
          sexp(al_sym("store"), al_sym("i64"), al_sym("np"), int64_t{32}, int64_t{0}),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("tc"), int64_t{74224})),
            int64_t{0},
            sexp(al_sym("load"), al_sym("i64"), al_sym("np"), int64_t{40})
          ),
          sexp(al_sym("ret"))
        )
      ),
      sexp(al_sym("call-void"), "rt_pal_munmap_raw", al_sym("node"), al_sym("sz"))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_cleanup_pop_one",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("ffi-cleanup-top")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("prev"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(
                al_sym("sz"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(al_sym("tc-store"), al_sym("ffi-cleanup-top"), al_sym("prev")),
            sexp(al_sym("call-void"), "rt_ffi_cleanup_free_node", al_sym("cur"), al_sym("sz"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_cleanup_unwind",
      sexp(sexp(al_sym("target_top"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("cur"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("ffi-cleanup-top")))),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("cur"), int64_t{0}),
            sexp(al_sym("!="), al_sym("cur"), al_sym("target_top"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("prev"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{0})
              ),
              sexp(
                al_sym("sz"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("cur")), int64_t{8})
              )
            ),
            sexp(al_sym("tc-store"), al_sym("ffi-cleanup-top"), al_sym("prev")),
            sexp(al_sym("call-void"), "rt_ffi_cleanup_free_node", al_sym("cur"), al_sym("sz")),
            sexp(al_sym("set!"), al_sym("cur"), al_sym("prev"))
          )
        ),
        sexp(al_sym("tc-store"), al_sym("ffi-cleanup-top"), al_sym("target_top"))
      )
    )
  );
}

/// Track FFI errors and implement checked pointer arithmetic.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_errors_and_pointers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_lib_err_active_add",
      sexp(sexp(al_sym("delta"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard"), al_sym("no-tc")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("static"), sexp(al_sym("ret"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("xadd"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_lib_err_active")),
            int64_t{0},
            al_sym("delta")
          ),
          sexp(al_sym("ret"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_set_last_err",
      sexp(sexp(al_sym("msg_ptr"), al_sym("i64")), sexp(al_sym("msg_len"), al_sym("i64"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("tc"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("base"))),
          sexp(al_sym("dst"), al_sym("i64"), sexp(al_sym("+"), al_sym("tc"), int64_t{65536})),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("msg_len"), int64_t{0}),
              int64_t{0},
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("msg_len"), int64_t{1023}),
                int64_t{1023},
                al_sym("msg_len")
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("!="), al_sym("msg_ptr"), int64_t{0}),
            sexp(al_sym(">"), al_sym("n"), int64_t{0})
          ),
          sexp(
            al_sym("memcpy"),
            sexp(al_sym("i64->ptr"), al_sym("dst")),
            sexp(al_sym("i64->ptr"), al_sym("msg_ptr")),
            al_sym("n")
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("dst"), al_sym("n"))),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("ffi-last-err")), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("tc-store"), al_sym("ffi-last-err"), int64_t{1}),
            sexp(al_sym("call-void"), "rt_lib_err_active_add", int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_clear_last_err",
      nullptr,
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("ffi-last-err")), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("tc-store"), al_sym("ffi-last-err"), int64_t{0}),
          sexp(al_sym("call-void"), "rt_lib_err_active_add", int64_t{-1})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_set_last_err_val",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      nullptr,
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("call-void"), "rt_ffi_handle_poison_busy"),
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
            al_sym("let*"),
            sexp(
              sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
              sexp(
                al_sym("slen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
              )
            ),
            sexp(
              al_sym("call-void"),
              "rt_ffi_set_last_err",
              sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
              al_sym("slen")
            ),
            sexp(al_sym("ret"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("fb"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ffi_generic_err")),
                int64_t{2}
              )
            ),
            sexp(
              al_sym("fblen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("fb")), int64_t{8})
            )
          ),
          sexp(
            al_sym("call-void"),
            "rt_ffi_set_last_err",
            sexp(al_sym("+"), al_sym("fb"), int64_t{16}),
            al_sym("fblen")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_ptr_add_raw",
      sexp(sexp(al_sym("p"), al_sym("i64")), sexp(al_sym("off"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("p"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("top"),
                al_sym("i64"),
                sexp(al_sym("shl"), sexp(al_sym("call"), "rt_wasm_memory_size"), int64_t{16})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("p"), al_sym("top")),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("off"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("off"), sexp(al_sym("-"), al_sym("top"), al_sym("p")))
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("off"), int64_t{0}),
                  sexp(al_sym("u>"), sexp(al_sym("-"), int64_t{0}, al_sym("off")), al_sym("p"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                sexp(al_sym("ret"), int64_t{0})
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("progn")))
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("res"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("off")))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("off"), int64_t{0}),
            sexp(al_sym("u<"), al_sym("res"), al_sym("p"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_ptr_ovf")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<"), al_sym("off"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("res"), al_sym("p"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_ptr_ovf")),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(al_sym("ret"), al_sym("res"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_ptr_add",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(al_sym("wasm32"), sexp(al_sym("progn"))),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
              sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
                  int64_t{0}
                ),
                sexp(al_sym(">"), al_sym("wp"), int64_t{0})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym(">="), al_sym("sum"), int64_t{0}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                      sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                      sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                    )
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("sum")))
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
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("res"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_ffi_u64_to_val", al_sym("res"))
      )
    )
  );
}

/// Read and write foreign byte buffers and decode foreign strings.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_bytes_and_strings() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_bytes",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("n")), int64_t{7}),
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
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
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
                al_sym("impl"),
                sexp(
                  al_sym("aarch64"),
                  sexp(
                    al_sym("call"),
                    "rt_ffi_memcpy_raw",
                    sexp(al_sym("+"), al_sym("raw"), int64_t{16}),
                    al_sym("p"),
                    al_sym("n")
                  )
                ),
                sexp(
                  al_sym("portable"),
                  sexp(
                    al_sym("memcpy"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("raw"), int64_t{16})),
                    sexp(al_sym("i64->ptr"), al_sym("p")),
                    al_sym("n")
                  )
                )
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
      al_sym("routine"),
      "rt_ffi_write_bytes",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("capv"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("wasm32"),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_bytes_slow",
            al_sym("pv"),
            al_sym("capv"),
            al_sym("b")
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
              sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("capv"))),
              sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b")))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("=="),
                  sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wc")), int64_t{7}),
                  int64_t{0}
                ),
                sexp(al_sym(">"), al_sym("wp"), int64_t{0}),
                sexp(al_sym("u<="), al_sym("wc"), int64_t{2147483648LL})
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("wb"), int64_t{7}))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("tg"), int64_t{2}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{2})),
                      sexp(
                        al_sym("n"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<="), al_sym("n"), sexp(al_sym("shr"), al_sym("wc"), int64_t{3})),
                      sexp(
                        al_sym("tailcall"),
                        "rt_ffi_memcpy_raw",
                        sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
                        sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                        al_sym("n")
                      )
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
                    sexp(
                      al_sym("let*"),
                      sexp(
                        sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("wb"), int64_t{5})),
                        sexp(
                          al_sym("hdr"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{248}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("n"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                            )
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("u<="), al_sym("n"), sexp(al_sym("shr"), al_sym("wc"), int64_t{3})),
                            sexp(
                              al_sym("tailcall"),
                              "rt_ffi_memcpy_raw",
                              sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
                              sexp(al_sym("+"), al_sym("obj"), int64_t{16}),
                              al_sym("n")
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
      ),
      sexp(
        al_sym("tailcall"),
        "rt_ffi_write_bytes_slow",
        al_sym("pv"),
        al_sym("capv"),
        al_sym("b")
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_bytes_slow",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("capv"), al_sym("val")),
        sexp(al_sym("b"), al_sym("val"))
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
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("capv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("b"))),
            sexp(al_sym("tg"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{7}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("tg"), int64_t{5}),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
                sexp(
                  al_sym("hdr"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{248}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call-void"),
                    "rt_ffi_trap_msg",
                    sexp(al_sym("data"), "rt_d_ffi_not_u8v_or_str")
                  ),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("n"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("<"), al_sym("cap"), int64_t{0}),
                    sexp(al_sym("u>"), al_sym("n"), al_sym("cap"))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n")),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), al_sym("p")),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
                      al_sym("n")
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("tg"), int64_t{2}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("call-void"),
                "rt_ffi_trap_msg",
                sexp(al_sym("data"), "rt_d_ffi_not_u8v_or_str")
              ),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("obj"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{2})),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("obj")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("cap"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("n"), al_sym("cap"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n")),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("obj"), int64_t{16})),
                  al_sym("n")
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_str",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))),
            sexp(
              al_sym("dst"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                int64_t{16}
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("aarch64"),
                sexp(al_sym("call"), "rt_ffi_memcpy_raw", al_sym("dst"), al_sym("p"), al_sym("n"))
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  al_sym("n")
                )
              )
            )
          ),
          sexp(al_sym("ret"), al_sym("s"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_cstr",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("maxv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("max_n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("maxv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(al_sym("ret"), sexp(nullptr))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("max_n"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("lim"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("max_n"), int64_t{16777216}),
                int64_t{16777216},
                al_sym("max_n")
              )
            ),
            sexp(al_sym("top"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("n"), al_sym("i64"), int64_t{0}),
            sexp(al_sym("found"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("wasm32"),
              sexp(
                al_sym("set!"),
                al_sym("top"),
                sexp(al_sym("shl"), sexp(al_sym("call"), "rt_wasm_memory_size"), int64_t{16})
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("p"), al_sym("top")),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              )
            ),
            sexp(al_sym("portable"), sexp(al_sym("progn")))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("n"), al_sym("lim")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("addr"), al_sym("i64"), sexp(al_sym("+"), al_sym("p"), al_sym("n")))),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                  sexp(al_sym("u<"), al_sym("addr"), al_sym("p"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_ptr_ovf")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("impl"),
                sexp(
                  al_sym("wasm32"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u>="), al_sym("addr"), al_sym("top")),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  )
                ),
                sexp(al_sym("portable"), sexp(al_sym("progn")))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("addr")), int64_t{0})
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("found"), int64_t{1}),
                  sexp(al_sym("break"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("+"), al_sym("n"), int64_t{1}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("found"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_cstr_term")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("s"), al_sym("val"), sexp(al_sym("call"), "rt_str_alloc", al_sym("n"))),
              sexp(
                al_sym("dst"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("s")), int64_t{2}),
                  int64_t{16}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("memcpy"),
                sexp(al_sym("i64->ptr"), al_sym("dst")),
                sexp(al_sym("i64->ptr"), al_sym("p")),
                al_sym("n")
              )
            ),
            sexp(al_sym("ret"), al_sym("s"))
          )
        )
      )
    )
  );
}

/// Read and write foreign i64 and f64 values.
/// Non-allocating (nogc) fixed-width scalar FFI reads/writes (`ffi-read-i64-fx`, `ffi-read-i32`, `ffi-read-u32`, `ffi-write-i32`).
/// Unlike `rt_ffi_read_i64`, `rt_ffi_read_i64_fx` traps on 61-bit fixnum overflow instead of allocating a BigInt,
/// preserving `nogc` and `no-heap-regs` across FFI callers.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_i32_and_fx_scalars() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_i64_fx",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("sar"), al_sym("s"), int64_t{3}), al_sym("x")),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("s")))
                ),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{8}),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("addr")),
                int64_t{0}
              )
            ),
            sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("sar"), al_sym("s"), int64_t{3}), al_sym("x")),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("s")))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_i32",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i32"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("i64->val"),
                    sexp(al_sym("shl"), sexp(al_sym("sext"), al_sym("i64"), al_sym("w")), int64_t{3})
                  )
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
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{4}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i32"),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("addr")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("i64->val"),
              sexp(al_sym("shl"), sexp(al_sym("sext"), al_sym("i64"), al_sym("w")), int64_t{3})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_u32",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i32"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("i64->val"),
                    sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), al_sym("w")), int64_t{3})
                  )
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
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{4}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("w"),
              al_sym("i32"),
              sexp(
                al_sym("load"),
                al_sym("i32"),
                sexp(al_sym("i64->ptr"), al_sym("addr")),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("i64->val"),
              sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), al_sym("w")), int64_t{3})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_i32",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), al_sym("wv")),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo"))),
              sexp(al_sym("iv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                ),
                sexp(
                  al_sym("u<="),
                  sexp(al_sym("+"), al_sym("iv"), int64_t{2147483648LL}),
                  int64_t{6442450943LL}
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i32"), al_sym("iv"))
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          ),
          sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("v")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{4}),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("x"), int64_t{-2147483648}),
            sexp(al_sym(">"), al_sym("x"), int64_t{4294967295LL})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("addr")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("x"))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Builtin (ffi-read-i64 p off): signed 64-bit load.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_wide_scalars() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_i64",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                      int64_t{0}
                    )
                  ),
                  sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), sexp(al_sym("sar"), al_sym("s"), int64_t{3}), al_sym("x")),
                  sexp(al_sym("ret"), sexp(al_sym("i64->val"), al_sym("s")))
                ),
                sexp(al_sym("tailcall"), "rt_i64_to_val", al_sym("x"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{8}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("addr")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("x"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_i64",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), al_sym("wv")),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                  int64_t{0},
                  sexp(al_sym("sar"), al_sym("wv"), int64_t{3})
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{8}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("v")))),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("addr")),
            int64_t{0},
            al_sym("x")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_f64",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_f64_box",
                sexp(
                  al_sym("load"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                  int64_t{0}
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
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{8}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("x"),
              al_sym("f64"),
              sexp(
                al_sym("load"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("addr")),
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_f64_box", al_sym("x"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_f64",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("x"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("v")))),
                sexp(
                  al_sym("store"),
                  al_sym("f64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                  int64_t{0},
                  al_sym("x")
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{8}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("x"), al_sym("f64"), sexp(al_sym("call"), "rt_f64_unbox", al_sym("v")))),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("addr")),
            int64_t{0},
            al_sym("x")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    )
  );
}

/// Secret key storage outside the moving GC heap: a page-aligned anonymous mapping excluded from core dumps and
/// dropped from fork children, plus a wipe that the optimizer can never merge, sink or delete.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_secret_memory() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_secret_alloc",
      sexp(sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          ),
          sexp(al_sym("lk"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("-"), int64_t{0}, al_sym("n"))),
            sexp(al_sym("set!"), al_sym("lk"), int64_t{1})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sz"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{4095}), int64_t{-4096})
            ),
            sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_mmap_anon", al_sym("sz")))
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
              sexp(al_sym("call-void"), "rt_gc_oom"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("call"), "rt_pal_madvise", al_sym("m"), al_sym("sz"), int64_t{16}),
          sexp(al_sym("call"), "rt_pal_madvise", al_sym("m"), al_sym("sz"), int64_t{18}),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("lk"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("m")),
              int64_t{0},
              sexp(al_sym("call"), "rt_pal_mlock", al_sym("m"), al_sym("sz"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_u64_to_val", al_sym("m"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_zeroize",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("d"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("d"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                  sexp(
                    al_sym("!="),
                    sexp(al_sym("and"), sexp(al_sym("+"), al_sym("d"), al_sym("i")), int64_t{7}),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("i"))),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("n")),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("i"))),
                  int64_t{0},
                  int64_t{0}
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("store-rel"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("d"), al_sym("i"))),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            ),
            sexp(al_sym("fence"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("n"))
      )
    )
  );
}

/// Read and write foreign u8 values and provide byte copy and fill.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_byte_memory() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_u8",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("b"),
                    al_sym("i8"),
                    sexp(
                      al_sym("load"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("i64->val"),
                    sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), al_sym("b")), int64_t{3})
                  )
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
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("b"),
              al_sym("i8"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("addr")), int64_t{0})
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("i64->val"),
              sexp(al_sym("shl"), sexp(al_sym("zext"), al_sym("i64"), al_sym("b")), int64_t{3})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_u8",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("bv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), al_sym("wb")),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo"))),
              sexp(al_sym("bi"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                    sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                    sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                  )
                ),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("bi"), int64_t{0}),
                  sexp(al_sym("<="), al_sym("bi"), int64_t{255})
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                  int64_t{0},
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("bi"))
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          ),
          sexp(
            al_sym("bi"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("bv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("bi"), int64_t{0}),
            sexp(al_sym(">"), al_sym("bi"), int64_t{255})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          sexp(al_sym("i64->ptr"), al_sym("addr")),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("bi"))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_memcpy",
      sexp(
        sexp(al_sym("dstv"), al_sym("val")),
        sexp(al_sym("srcv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dstv"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("srcv"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wd"), al_sym("ws")), al_sym("wn")),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("wd"), int64_t{0}),
            sexp(al_sym("<="), al_sym("ws"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("wn"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_memcpy_slow",
            al_sym("dstv"),
            al_sym("srcv"),
            al_sym("nv")
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_memcpy_raw",
          sexp(al_sym("shr"), al_sym("wd"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("ws"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wn"), int64_t{3})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_memset",
      sexp(
        sexp(al_sym("dstv"), al_sym("val")),
        sexp(al_sym("bv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("dstv"))
          ),
          sexp(
            al_sym("bi"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("bv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("d"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("bi"), int64_t{0}),
            sexp(al_sym(">"), al_sym("bi"), int64_t{255})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_int_ovf")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("d"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("i"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
                sexp(al_sym("bb"), al_sym("i8"), sexp(al_sym("trunc"), al_sym("i8"), al_sym("bi")))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                sexp(al_sym("store"), al_sym("i8"), al_sym("dp"), al_sym("i"), al_sym("bb")),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          )
        ),
        sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("n"))
      )
    )
  );
}

/// Copy foreign f64 arrays to and from runtime vectors.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_f64_vectors() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_f64_vec",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{33554432})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("call"),
            "rt_ffi_ptr_add_raw",
            al_sym("p"),
            sexp(al_sym("shl"), al_sym("n"), int64_t{3})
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
            sexp(al_sym("raw"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("raw")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("call"),
                  "rt_ffi_memcpy_raw",
                  sexp(al_sym("+"), al_sym("raw"), int64_t{16}),
                  al_sym("p"),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("raw"), int64_t{16})),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                )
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
      al_sym("routine"),
      "rt_ffi_read_f64_vec_into",
      sexp(
        sexp(al_sym("dstv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dstv")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wd"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wd"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("wd"), int64_t{5})),
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{56}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wd"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("nchk"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
              ),
              sexp(
                al_sym("dlen0"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("nchk"), int64_t{0}),
                sexp(al_sym("!="), al_sym("nchk"), al_sym("dlen0"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_read_f64_vec", al_sym("pv"), al_sym("nv"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_fbip_ffi_read_f64_vec_into",
      sexp(
        sexp(al_sym("dstv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dstv")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wd"), int64_t{7}), int64_t{5}),
          sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wd"))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("wd"), int64_t{5})),
            sexp(
              al_sym("hdr"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{56}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("wd"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("nchk"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
              ),
              sexp(
                al_sym("dlen0"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wd"), int64_t{5})),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("nchk"), int64_t{0}),
                sexp(al_sym("!="), al_sym("nchk"), al_sym("dlen0"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ns"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-start"))),
              sexp(al_sym("ab"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-base"))),
              sexp(al_sym("ne"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("nursery-end"))),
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
                al_sym("and"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u<"), al_sym("ov"), al_sym("lo")),
                  sexp(al_sym("u>="), al_sym("ov"), al_sym("ne"))
                ),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("!="), al_sym("ab"), int64_t{0}),
                  sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("arena-depth")), int64_t{0}),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
                    sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{3})
                  ),
                  sexp(al_sym("u<"), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-start"))),
                  sexp(al_sym("u>="), al_sym("ov"), sexp(al_sym("tc-load"), al_sym("old-bump")))
                )
              ),
              sexp(al_sym("tailcall"), "rt_ffi_read_f64_vec", al_sym("pv"), al_sym("nv"))
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("p"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
              ),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
              ),
              sexp(
                al_sym("dlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("p"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("!="), al_sym("n"), al_sym("dlen"))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("call"),
                  "rt_ffi_ptr_add_raw",
                  al_sym("p"),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                ),
                sexp(
                  al_sym("impl"),
                  sexp(
                    al_sym("aarch64"),
                    sexp(
                      al_sym("call"),
                      "rt_ffi_memcpy_raw",
                      sexp(al_sym("+"), al_sym("ov"), int64_t{16}),
                      al_sym("p"),
                      sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                    )
                  ),
                  sexp(
                    al_sym("portable"),
                    sexp(
                      al_sym("memcpy"),
                      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{16})),
                      sexp(al_sym("i64->ptr"), al_sym("p")),
                      sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("dstv"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_f64_vec",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("capv"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("capv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{56}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_f64v_val", al_sym("w"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("cap"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("n"), al_sym("cap"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call"),
                    "rt_ffi_ptr_add_raw",
                    al_sym("p"),
                    sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                  ),
                  sexp(
                    al_sym("impl"),
                    sexp(
                      al_sym("aarch64"),
                      sexp(
                        al_sym("call"),
                        "rt_ffi_memcpy_raw",
                        al_sym("p"),
                        sexp(al_sym("+"), al_sym("ov"), int64_t{16}),
                        sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                      )
                    ),
                    sexp(
                      al_sym("portable"),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), al_sym("p")),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{16})),
                        sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("n"))
            )
          )
        )
      )
    )
  );
}

/// Copy foreign i64 arrays to and from runtime vectors.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_i64_vectors() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_i64_vec",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{33554432})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("call"),
            "rt_ffi_ptr_add_raw",
            al_sym("p"),
            sexp(al_sym("shl"), al_sym("n"), int64_t{3})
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
            sexp(al_sym("raw"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("raw")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{136})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("call"),
                  "rt_ffi_memcpy_raw",
                  sexp(al_sym("+"), al_sym("raw"), int64_t{16}),
                  al_sym("p"),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("raw"), int64_t{16})),
                  sexp(al_sym("i64->ptr"), al_sym("p")),
                  sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                )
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
      al_sym("routine"),
      "rt_ffi_write_i64_vec",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("capv"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("capv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("w"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), sexp(al_sym("and"), al_sym("w"), int64_t{7}), int64_t{5}),
            sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ov"), al_sym("i64"), sexp(al_sym("-"), al_sym("w"), int64_t{5})),
              sexp(
                al_sym("hdr"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}), int64_t{136}),
              sexp(al_sym("tailcall"), "rt_w1d_err_not_i64v_val", al_sym("w"))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("n"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("ov")), int64_t{8})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("<"), al_sym("cap"), int64_t{0}),
                  sexp(al_sym("u>"), al_sym("n"), al_sym("cap"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("call"),
                    "rt_ffi_ptr_add_raw",
                    al_sym("p"),
                    sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                  ),
                  sexp(
                    al_sym("impl"),
                    sexp(
                      al_sym("aarch64"),
                      sexp(
                        al_sym("call"),
                        "rt_ffi_memcpy_raw",
                        al_sym("p"),
                        sexp(al_sym("+"), al_sym("ov"), int64_t{16}),
                        sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                      )
                    ),
                    sexp(
                      al_sym("portable"),
                      sexp(
                        al_sym("memcpy"),
                        sexp(al_sym("i64->ptr"), al_sym("p")),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("ov"), int64_t{16})),
                        sexp(al_sym("shl"), al_sym("n"), int64_t{3})
                      )
                    )
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("n"))
            )
          )
        )
      )
    )
  );
}

/// Supply the AVX2 and NEON variants of the foreign f64 dot kernel.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_dot_avx() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_f64_dot_avx",
      sexp(
        sexp(al_sym("pa"), al_sym("ptr")),
        sexp(al_sym("pb"), al_sym("ptr")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("y0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("y3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("lim32"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-32})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim32")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("y0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{32}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{32}
                  ),
                  al_sym("y1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{64}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{64}
                  ),
                  al_sym("y2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{96}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{96}
                  ),
                  al_sym("y3")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{128}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{128}
                  ),
                  al_sym("y0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{160}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{160}
                  ),
                  al_sym("y1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{192}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{192}
                  ),
                  al_sym("y2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("y3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{224}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{224}
                  ),
                  al_sym("y3")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{256})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{256})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{32}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("y0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{0}
                    ),
                    al_sym("y0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y1"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{32}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{32}
                    ),
                    al_sym("y1")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y2"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{64}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{64}
                    ),
                    al_sym("y2")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("y3"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{96}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{96}
                    ),
                    al_sym("y3")
                  )
                ),
                sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{128})),
                sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{128})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
              )
            ),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y1"))),
            sexp(al_sym("set!"), al_sym("y2"), sexp(al_sym("vadd"), al_sym("y2"), al_sym("y3"))),
            sexp(al_sym("set!"), al_sym("y0"), sexp(al_sym("vadd"), al_sym("y0"), al_sym("y2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("y0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("y0")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("hi"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("y0"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("vzeroupper")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("x"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vadd"), al_sym("lo"), al_sym("hi"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("x"),
                      sexp(
                        al_sym("vadd"),
                        al_sym("x"),
                        sexp(
                          al_sym("vmul"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            al_sym("ca"),
                            int64_t{0}
                          ),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            al_sym("cb"),
                            int64_t{0}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("res"),
                  sexp(
                    al_sym("fadd"),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{0}),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("set!"),
                    al_sym("res"),
                    sexp(
                      al_sym("fadd"),
                      al_sym("res"),
                      sexp(
                        al_sym("fmul"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                      )
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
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
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{16}
                  ),
                  al_sym("b0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{32}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{32}
                  ),
                  al_sym("a1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{48}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{48}
                  ),
                  al_sym("b1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{64}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{64}
                  ),
                  al_sym("a2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{80}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{80}
                  ),
                  al_sym("b2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{96}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{96}
                  ),
                  al_sym("a3")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{112}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{112}
                  ),
                  al_sym("b3")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b1"))),
            sexp(al_sym("set!"), al_sym("a2"), sexp(al_sym("vadd"), al_sym("a2"), al_sym("a3"))),
            sexp(al_sym("set!"), al_sym("b2"), sexp(al_sym("vadd"), al_sym("b2"), al_sym("b3"))),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a2"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{16}
                  ),
                  al_sym("b0")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("a0"), al_sym("b0"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("x"),
                    sexp(
                      al_sym("vadd"),
                      al_sym("x"),
                      sexp(
                        al_sym("vmul"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("ca"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("cb"),
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                sexp(
                  al_sym("set!"),
                  al_sym("res"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("res"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  al_sym("res"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    )
  );
}

/// Supply the SSE and portable variants of the foreign f64 dot kernel.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_dot_sse() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_f64_dot_sse",
      sexp(
        sexp(al_sym("pa"), al_sym("ptr")),
        sexp(al_sym("pb"), al_sym("ptr")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("x0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("x3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-8})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
              sexp(
                al_sym("set!"),
                al_sym("x0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x0"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x1"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x1"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{16}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{16}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x2"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x2"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{32}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{32}
                    )
                  )
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("x3"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x3"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{48}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{48}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            ),
            sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("vadd"), al_sym("x0"), al_sym("x1"))),
            sexp(al_sym("set!"), al_sym("x2"), sexp(al_sym("vadd"), al_sym("x2"), al_sym("x3"))),
            sexp(al_sym("set!"), al_sym("x0"), sexp(al_sym("vadd"), al_sym("x0"), al_sym("x2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("x0"),
                sexp(
                  al_sym("vadd"),
                  al_sym("x0"),
                  sexp(
                    al_sym("vmul"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("res"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("x0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("x0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  al_sym("res"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("a0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("a3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("b3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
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
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{16}
                  ),
                  al_sym("b0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{32}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{32}
                  ),
                  al_sym("a1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b1"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{48}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{48}
                  ),
                  al_sym("b1")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{64}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{64}
                  ),
                  al_sym("a2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b2"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{80}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{80}
                  ),
                  al_sym("b2")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("a3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{96}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{96}
                  ),
                  al_sym("a3")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b3"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{112}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{112}
                  ),
                  al_sym("b3")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a1"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b1"))),
            sexp(al_sym("set!"), al_sym("a2"), sexp(al_sym("vadd"), al_sym("a2"), al_sym("a3"))),
            sexp(al_sym("set!"), al_sym("b2"), sexp(al_sym("vadd"), al_sym("b2"), al_sym("b3"))),
            sexp(al_sym("set!"), al_sym("a0"), sexp(al_sym("vadd"), al_sym("a0"), al_sym("a2"))),
            sexp(al_sym("set!"), al_sym("b0"), sexp(al_sym("vadd"), al_sym("b0"), al_sym("b2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("a0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{0}
                  ),
                  al_sym("a0")
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("b0"),
                sexp(
                  al_sym("vfma"),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("ca"),
                    int64_t{16}
                  ),
                  sexp(
                    al_sym("vload"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("cb"),
                    int64_t{16}
                  ),
                  al_sym("b0")
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("x"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(al_sym("vadd"), al_sym("a0"), al_sym("b0"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("set!"),
                    al_sym("x"),
                    sexp(
                      al_sym("vadd"),
                      al_sym("x"),
                      sexp(
                        al_sym("vmul"),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("ca"),
                          int64_t{0}
                        ),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("cb"),
                          int64_t{0}
                        )
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                )
              ),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("vget"), al_sym("f64"), al_sym("x"), int64_t{1})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                sexp(
                  al_sym("set!"),
                  al_sym("res"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("res"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("res"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("set!"),
                al_sym("res"),
                sexp(
                  al_sym("fadd"),
                  al_sym("res"),
                  sexp(
                    al_sym("fmul"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("res"))
          )
        )
      )
    )
  );
}

/// Single-pass AVX2+FMA3 (x86-64) / NEON (AArch64) fused dot(a,b) and norm2(b) kernel (m >= 4).
/// Loads b[i] once into vector registers and drives 4 independent FMA chains for dot and 4 for norm2.
/// Win64 allocates only xmm0..xmm5, too few for those eight live 256-bit accumulators, so it runs the 4-chain
/// rt_pal_f64_dot_avx twice (dot(a,b), then dot(b,b)): same lane split and summation order, bit-identical results.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_dot_norm_avx() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_f64_dot_norm_avx",
      sexp(
        sexp(al_sym("pa"), al_sym("ptr")),
        sexp(al_sym("pb"), al_sym("ptr")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64"), al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64-pc-windows-msvc"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("dres"),
                al_sym("f64"),
                sexp(al_sym("call"), "rt_pal_f64_dot_avx", al_sym("pa"), al_sym("pb"), al_sym("m"))
              ),
              sexp(
                al_sym("nres"),
                al_sym("f64"),
                sexp(al_sym("call"), "rt_pal_f64_dot_avx", al_sym("pb"), al_sym("pb"), al_sym("m"))
              )
            ),
            sexp(al_sym("ret"), al_sym("dres"), al_sym("nres"))
          )
        ),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("d1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("d2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("d3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("n0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("n1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("n2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(
                al_sym("n3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{4}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim16"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-16})),
              sexp(al_sym("dres"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("nres"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim16")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    al_sym("vb0"),
                    al_sym("d0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("vb0"), al_sym("vb0"), al_sym("n0"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d1"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{32}
                    ),
                    al_sym("vb1"),
                    al_sym("d1")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n1"),
                  sexp(al_sym("vfma"), al_sym("vb1"), al_sym("vb1"), al_sym("n1"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb2"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{64}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d2"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{64}
                    ),
                    al_sym("vb2"),
                    al_sym("d2")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n2"),
                  sexp(al_sym("vfma"), al_sym("vb2"), al_sym("vb2"), al_sym("n2"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb3"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{96}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d3"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{96}
                    ),
                    al_sym("vb3"),
                    al_sym("d3")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n3"),
                  sexp(al_sym("vfma"), al_sym("vb3"), al_sym("vb3"), al_sym("n3"))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{128})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{16}))
            ),
            sexp(al_sym("set!"), al_sym("d0"), sexp(al_sym("vadd"), al_sym("d0"), al_sym("d1"))),
            sexp(al_sym("set!"), al_sym("d2"), sexp(al_sym("vadd"), al_sym("d2"), al_sym("d3"))),
            sexp(al_sym("set!"), al_sym("d0"), sexp(al_sym("vadd"), al_sym("d0"), al_sym("d2"))),
            sexp(al_sym("set!"), al_sym("n0"), sexp(al_sym("vadd"), al_sym("n0"), al_sym("n1"))),
            sexp(al_sym("set!"), al_sym("n2"), sexp(al_sym("vadd"), al_sym("n2"), al_sym("n3"))),
            sexp(al_sym("set!"), al_sym("n0"), sexp(al_sym("vadd"), al_sym("n0"), al_sym("n2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{4}), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{4}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    al_sym("vb"),
                    al_sym("d0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("vb"), al_sym("vb"), al_sym("n0"))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("dhi"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("d0"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("dlo"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("d0"),
                    int64_t{0}
                  )
                ),
                sexp(
                  al_sym("nhi"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("n0"),
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("nlo"),
                  sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                  sexp(
                    al_sym("vget"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    al_sym("n0"),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("vzeroupper")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dx"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vadd"), al_sym("dlo"), al_sym("dhi"))
                  ),
                  sexp(
                    al_sym("nx"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(al_sym("vadd"), al_sym("nlo"), al_sym("nhi"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("vb"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                          al_sym("cb"),
                          int64_t{0}
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("dx"),
                      sexp(
                        al_sym("vadd"),
                        al_sym("dx"),
                        sexp(
                          al_sym("vmul"),
                          sexp(
                            al_sym("vload"),
                            sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                            al_sym("ca"),
                            int64_t{0}
                          ),
                          al_sym("vb")
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("nx"),
                      sexp(al_sym("vadd"), al_sym("nx"), sexp(al_sym("vmul"), al_sym("vb"), al_sym("vb")))
                    ),
                    sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                    sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("dres"),
                  sexp(
                    al_sym("fadd"),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("dx"), int64_t{0}),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("dx"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("nres"),
                  sexp(
                    al_sym("fadd"),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("nx"), int64_t{0}),
                    sexp(al_sym("vget"), al_sym("f64"), al_sym("nx"), int64_t{1})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("k"), al_sym("m")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("sb"),
                        al_sym("f64"),
                        sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("dres"),
                      sexp(
                        al_sym("fadd"),
                        al_sym("dres"),
                        sexp(
                          al_sym("fmul"),
                          sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                          al_sym("sb")
                        )
                      )
                    ),
                    sexp(
                      al_sym("set!"),
                      al_sym("nres"),
                      sexp(al_sym("fadd"), al_sym("nres"), sexp(al_sym("fmul"), al_sym("sb"), al_sym("sb")))
                    )
                  )
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("dres"), al_sym("nres"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("d1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("d2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("d3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-8})),
              sexp(al_sym("dres"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("nres"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    al_sym("vb0"),
                    al_sym("d0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("vb0"), al_sym("vb0"), al_sym("n0"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d1"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{16}
                    ),
                    al_sym("vb1"),
                    al_sym("d1")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n1"),
                  sexp(al_sym("vfma"), al_sym("vb1"), al_sym("vb1"), al_sym("n1"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb2"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d2"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{32}
                    ),
                    al_sym("vb2"),
                    al_sym("d2")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n2"),
                  sexp(al_sym("vfma"), al_sym("vb2"), al_sym("vb2"), al_sym("n2"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb3"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{48}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d3"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{48}
                    ),
                    al_sym("vb3"),
                    al_sym("d3")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n3"),
                  sexp(al_sym("vfma"), al_sym("vb3"), al_sym("vb3"), al_sym("n3"))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            ),
            sexp(al_sym("set!"), al_sym("d0"), sexp(al_sym("vadd"), al_sym("d0"), al_sym("d1"))),
            sexp(al_sym("set!"), al_sym("d2"), sexp(al_sym("vadd"), al_sym("d2"), al_sym("d3"))),
            sexp(al_sym("set!"), al_sym("d0"), sexp(al_sym("vadd"), al_sym("d0"), al_sym("d2"))),
            sexp(al_sym("set!"), al_sym("n0"), sexp(al_sym("vadd"), al_sym("n0"), al_sym("n1"))),
            sexp(al_sym("set!"), al_sym("n2"), sexp(al_sym("vadd"), al_sym("n2"), al_sym("n3"))),
            sexp(al_sym("set!"), al_sym("n0"), sexp(al_sym("vadd"), al_sym("n0"), al_sym("n2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    al_sym("vb"),
                    al_sym("d0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("vb"), al_sym("vb"), al_sym("n0"))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("dres"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("d0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("d0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("nres"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("n0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("n0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("dres"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("dres"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      al_sym("sb")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("nres"),
                  sexp(al_sym("fadd"), al_sym("nres"), sexp(al_sym("fmul"), al_sym("sb"), al_sym("sb")))
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("dres"), al_sym("nres"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("dres"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("nres"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("dres"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("dres"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      al_sym("sb")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("nres"),
                  sexp(al_sym("fadd"), al_sym("nres"), sexp(al_sym("fmul"), al_sym("sb"), al_sym("sb")))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("dres"), al_sym("nres"))
          )
        )
      )
    )
  );
}

/// Supply the SSE and portable fused dot and norm kernel and its result boxing.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_dot_norm_sse() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_pal_f64_dot_norm_sse",
      sexp(
        sexp(al_sym("pa"), al_sym("ptr")),
        sexp(al_sym("pb"), al_sym("ptr")),
        sexp(al_sym("m"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("f64"), al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("impl"),
        sexp(
          al_sym("x86-64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("d1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim4"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-4})),
              sexp(al_sym("dres"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("nres"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim4")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d0"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("d0"),
                    sexp(
                      al_sym("vmul"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        al_sym("ca"),
                        int64_t{0}
                      ),
                      al_sym("vb0")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vadd"), al_sym("n0"), sexp(al_sym("vmul"), al_sym("vb0"), al_sym("vb0")))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d1"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("d1"),
                    sexp(
                      al_sym("vmul"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        al_sym("ca"),
                        int64_t{16}
                      ),
                      al_sym("vb1")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n1"),
                  sexp(al_sym("vadd"), al_sym("n1"), sexp(al_sym("vmul"), al_sym("vb1"), al_sym("vb1")))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{32})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{4}))
            ),
            sexp(al_sym("set!"), al_sym("d0"), sexp(al_sym("vadd"), al_sym("d0"), al_sym("d1"))),
            sexp(al_sym("set!"), al_sym("n0"), sexp(al_sym("vadd"), al_sym("n0"), al_sym("n1"))),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d0"),
                  sexp(
                    al_sym("vadd"),
                    al_sym("d0"),
                    sexp(
                      al_sym("vmul"),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                        al_sym("ca"),
                        int64_t{0}
                      ),
                      al_sym("vb")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vadd"), al_sym("n0"), sexp(al_sym("vmul"), al_sym("vb"), al_sym("vb")))
                ),
                sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
                sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("dres"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("d0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("d0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("nres"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("n0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("n0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("dres"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("dres"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      al_sym("sb")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("nres"),
                  sexp(al_sym("fadd"), al_sym("nres"), sexp(al_sym("fmul"), al_sym("sb"), al_sym("sb")))
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("dres"), al_sym("nres"))
          )
        ),
        sexp(
          al_sym("aarch64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("d1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("d2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("d3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n0"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n1"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n2"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(
                al_sym("n3"),
                sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                sexp(al_sym("vzero"), sexp(al_sym("vec"), al_sym("f64"), int64_t{2}))
              ),
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("lim8"), al_sym("i64"), sexp(al_sym("and"), al_sym("m"), int64_t{-8})),
              sexp(al_sym("dres"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("nres"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("lim8")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb0"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    al_sym("vb0"),
                    al_sym("d0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("vb0"), al_sym("vb0"), al_sym("n0"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb1"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d1"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{16}
                    ),
                    al_sym("vb1"),
                    al_sym("d1")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n1"),
                  sexp(al_sym("vfma"), al_sym("vb1"), al_sym("vb1"), al_sym("n1"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb2"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{32}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d2"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{32}
                    ),
                    al_sym("vb2"),
                    al_sym("d2")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n2"),
                  sexp(al_sym("vfma"), al_sym("vb2"), al_sym("vb2"), al_sym("n2"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb3"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{48}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d3"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{48}
                    ),
                    al_sym("vb3"),
                    al_sym("d3")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n3"),
                  sexp(al_sym("vfma"), al_sym("vb3"), al_sym("vb3"), al_sym("n3"))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{64})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            ),
            sexp(al_sym("set!"), al_sym("d0"), sexp(al_sym("vadd"), al_sym("d0"), al_sym("d1"))),
            sexp(al_sym("set!"), al_sym("d2"), sexp(al_sym("vadd"), al_sym("d2"), al_sym("d3"))),
            sexp(al_sym("set!"), al_sym("d0"), sexp(al_sym("vadd"), al_sym("d0"), al_sym("d2"))),
            sexp(al_sym("set!"), al_sym("n0"), sexp(al_sym("vadd"), al_sym("n0"), al_sym("n1"))),
            sexp(al_sym("set!"), al_sym("n2"), sexp(al_sym("vadd"), al_sym("n2"), al_sym("n3"))),
            sexp(al_sym("set!"), al_sym("n0"), sexp(al_sym("vadd"), al_sym("n0"), al_sym("n2"))),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("k"), int64_t{2}), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("vb"),
                    sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("cb"),
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("d0"),
                  sexp(
                    al_sym("vfma"),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("f64"), int64_t{2}),
                      al_sym("ca"),
                      int64_t{0}
                    ),
                    al_sym("vb"),
                    al_sym("d0")
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("n0"),
                  sexp(al_sym("vfma"), al_sym("vb"), al_sym("vb"), al_sym("n0"))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{16})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{2}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("dres"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("d0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("d0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("set!"),
              al_sym("nres"),
              sexp(
                al_sym("fadd"),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("n0"), int64_t{0}),
                sexp(al_sym("vget"), al_sym("f64"), al_sym("n0"), int64_t{1})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("dres"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("dres"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      al_sym("sb")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("nres"),
                  sexp(al_sym("fadd"), al_sym("nres"), sexp(al_sym("fmul"), al_sym("sb"), al_sym("sb")))
                )
              )
            ),
            sexp(al_sym("ret"), al_sym("dres"), al_sym("nres"))
          )
        ),
        sexp(
          al_sym("portable"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("ca"), al_sym("ptr"), al_sym("pa")),
              sexp(al_sym("cb"), al_sym("ptr"), al_sym("pb")),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("dres"), al_sym("f64"), sexp(al_sym("f"), 0.0)),
              sexp(al_sym("nres"), al_sym("f64"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), al_sym("m")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sb"),
                    al_sym("f64"),
                    sexp(al_sym("load"), al_sym("f64"), al_sym("cb"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("dres"),
                  sexp(
                    al_sym("fadd"),
                    al_sym("dres"),
                    sexp(
                      al_sym("fmul"),
                      sexp(al_sym("load"), al_sym("f64"), al_sym("ca"), int64_t{0}),
                      al_sym("sb")
                    )
                  )
                ),
                sexp(
                  al_sym("set!"),
                  al_sym("nres"),
                  sexp(al_sym("fadd"), al_sym("nres"), sexp(al_sym("fmul"), al_sym("sb"), al_sym("sb")))
                )
              ),
              sexp(al_sym("set!"), al_sym("ca"), sexp(al_sym("ptr+"), al_sym("ca"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("cb"), sexp(al_sym("ptr+"), al_sym("cb"), int64_t{8})),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{1}))
            ),
            sexp(al_sym("ret"), al_sym("dres"), al_sym("nres"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_pal_f64_box2",
      sexp(sexp(al_sym("x"), al_sym("f64")), sexp(al_sym("y"), al_sym("f64"))),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("val")),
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
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{4312}),
              sexp(al_sym("store"), al_sym("f64"), al_sym("pp"), int64_t{8}, al_sym("x")),
              sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, int64_t{4312}),
              sexp(al_sym("store"), al_sym("f64"), al_sym("pp"), int64_t{24}, al_sym("y")),
              sexp(
                al_sym("ret"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("cur"), int64_t{5})),
                sexp(
                  al_sym("i64->val"),
                  sexp(al_sym("or"), sexp(al_sym("+"), al_sym("cur"), int64_t{16}), int64_t{5})
                )
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("xb"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("x"))),
              sexp(al_sym("yb"), al_sym("i64"), sexp(al_sym("f64->bits"), al_sym("y"))),
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", int64_t{32})),
              sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
            ),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{0}, int64_t{4312}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("xb")),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{16}, int64_t{4312}),
            sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{24}, al_sym("yb")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5})),
              sexp(
                al_sym("i64->val"),
                sexp(al_sym("or"), sexp(al_sym("+"), al_sym("p"), int64_t{16}), int64_t{5})
              )
            )
          )
        )
      )
    )
  );
}

/// Expose pointer-based dot operations and foreign buffer allocation.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_dot_and_allocation() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_f64_dot_ptr_u",
      sexp(
        sexp(al_sym("ap"), al_sym("val")),
        sexp(al_sym("bp"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("f64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
        sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{512})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ap"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bp"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), al_sym("wa"), sexp(al_sym("or"), al_sym("wb"), al_sym("wn"))),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym(">="), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{0}),
              sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3})),
                sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("a"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("b"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
                  sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{4}),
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
                  "rt_pal_f64_dot_avx",
                  sexp(al_sym("i64->ptr"), al_sym("a")),
                  sexp(al_sym("i64->ptr"), al_sym("b")),
                  al_sym("n")
                ),
                sexp(
                  al_sym("tailcall"),
                  "rt_pal_f64_dot_sse",
                  sexp(al_sym("i64->ptr"), al_sym("a")),
                  sexp(al_sym("i64->ptr"), al_sym("b")),
                  al_sym("n")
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
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ap"))
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("bp"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("a"), int64_t{0}),
            sexp(al_sym("=="), al_sym("b"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(al_sym("f"), 0.0))
          )
        ),
        sexp(
          al_sym("call"),
          "rt_ffi_ptr_add_raw",
          al_sym("a"),
          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
        ),
        sexp(
          al_sym("call"),
          "rt_ffi_ptr_add_raw",
          al_sym("b"),
          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("n"), int64_t{4}),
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
            "rt_pal_f64_dot_avx",
            sexp(al_sym("i64->ptr"), al_sym("a")),
            sexp(al_sym("i64->ptr"), al_sym("b")),
            al_sym("n")
          ),
          sexp(
            al_sym("tailcall"),
            "rt_pal_f64_dot_sse",
            sexp(al_sym("i64->ptr"), al_sym("a")),
            sexp(al_sym("i64->ptr"), al_sym("b")),
            al_sym("n")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_f64_dot_ptr",
      sexp(
        sexp(al_sym("ap"), al_sym("val")),
        sexp(al_sym("bp"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("tailcall"),
        "rt_f64_box",
        sexp(al_sym("call"), "rt_ffi_f64_dot_ptr_u", al_sym("ap"), al_sym("bp"), al_sym("nv"))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_f64_dot_norm_ptr",
      sexp(
        sexp(al_sym("ap"), al_sym("val")),
        sexp(al_sym("bp"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val"), al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{0}),
        sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{512})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wa"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ap"))),
          sexp(al_sym("wb"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("bp"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), al_sym("wa"), sexp(al_sym("or"), al_sym("wb"), al_sym("wn"))),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym(">="), sexp(al_sym("or"), al_sym("wa"), al_sym("wb")), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wn"), int64_t{3}))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("n"), int64_t{0}),
                sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                sexp(al_sym("ret"), sexp(nullptr), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("n"), int64_t{0}),
              sexp(
                al_sym("tailcall"),
                "rt_pal_f64_box2",
                sexp(al_sym("f"), 0.0),
                sexp(al_sym("f"), 0.0)
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("a"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wa"), int64_t{3})),
                sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wb"), int64_t{3}))
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("=="), al_sym("a"), int64_t{0}),
                  sexp(al_sym("=="), al_sym("b"), int64_t{0})
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
                  sexp(al_sym("ret"), sexp(nullptr), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym(">="), al_sym("n"), int64_t{4}),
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
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("d"), al_sym("f64")), sexp(al_sym("n2"), al_sym("f64"))),
                  sexp(
                    al_sym("call"),
                    "rt_pal_f64_dot_norm_avx",
                    sexp(al_sym("i64->ptr"), al_sym("a")),
                    sexp(al_sym("i64->ptr"), al_sym("b")),
                    al_sym("n")
                  ),
                  sexp(al_sym("tailcall"), "rt_pal_f64_box2", al_sym("d"), al_sym("n2"))
                ),
                sexp(
                  al_sym("let-mv"),
                  sexp(sexp(al_sym("d"), al_sym("f64")), sexp(al_sym("n2"), al_sym("f64"))),
                  sexp(
                    al_sym("call"),
                    "rt_pal_f64_dot_norm_sse",
                    sexp(al_sym("i64->ptr"), al_sym("a")),
                    sexp(al_sym("i64->ptr"), al_sym("b")),
                    al_sym("n")
                  ),
                  sexp(al_sym("tailcall"), "rt_pal_f64_box2", al_sym("d"), al_sym("n2"))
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
            al_sym("a"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ap"))
          ),
          sexp(
            al_sym("b"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("bp"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("tailcall"),
            "rt_pal_f64_box2",
            sexp(al_sym("f"), 0.0),
            sexp(al_sym("f"), 0.0)
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("a"), int64_t{0}),
            sexp(al_sym("=="), al_sym("b"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("call"),
          "rt_ffi_ptr_add_raw",
          al_sym("a"),
          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
        ),
        sexp(
          al_sym("call"),
          "rt_ffi_ptr_add_raw",
          al_sym("b"),
          sexp(al_sym("shl"), al_sym("n"), int64_t{3})
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">="), al_sym("n"), int64_t{4}),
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
            al_sym("let-mv"),
            sexp(sexp(al_sym("d"), al_sym("f64")), sexp(al_sym("n2"), al_sym("f64"))),
            sexp(
              al_sym("call"),
              "rt_pal_f64_dot_norm_avx",
              sexp(al_sym("i64->ptr"), al_sym("a")),
              sexp(al_sym("i64->ptr"), al_sym("b")),
              al_sym("n")
            ),
            sexp(al_sym("tailcall"), "rt_pal_f64_box2", al_sym("d"), al_sym("n2"))
          ),
          sexp(
            al_sym("let-mv"),
            sexp(sexp(al_sym("d"), al_sym("f64")), sexp(al_sym("n2"), al_sym("f64"))),
            sexp(
              al_sym("call"),
              "rt_pal_f64_dot_norm_sse",
              sexp(al_sym("i64->ptr"), al_sym("a")),
              sexp(al_sym("i64->ptr"), al_sym("b")),
              al_sym("n")
            ),
            sexp(al_sym("tailcall"), "rt_pal_f64_box2", al_sym("d"), al_sym("n2"))
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_alloc_buf",
      sexp(sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sz"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{4095}), int64_t{-4096})
            ),
            sexp(al_sym("m"), al_sym("i64"), sexp(al_sym("call"), "rt_pal_mmap_anon", al_sym("sz")))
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
              sexp(al_sym("call-void"), "rt_gc_oom"),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_u64_to_val", al_sym("m"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_free_buf",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("nv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<="), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("sz"),
              al_sym("i64"),
              sexp(al_sym("and"), sexp(al_sym("+"), al_sym("n"), int64_t{4095}), int64_t{-4096})
            )
          ),
          sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("sz")),
          sexp(al_sym("call"), "rt_pal_munmap", al_sym("p"), al_sym("sz")),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    )
  );
}

/// Read and write file descriptors directly into foreign memory.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_fd_buffers() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_b_sys_fd_read_ptr",
      sexp(
        sexp(al_sym("fdv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("fdv"))
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym(">"), al_sym("fd"), int64_t{2147483647})
          ),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{-9})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{0})
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("r"), al_sym("i64"), int64_t{-4})),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), al_sym("r"), int64_t{-4}),
            sexp(
              al_sym("set!"),
              al_sym("r"),
              sexp(al_sym("call"), "rt_pal_read", al_sym("fd"), al_sym("p"), al_sym("n"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("r"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_fd_read_exact_ptr",
      sexp(
        sexp(al_sym("fdv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("fdv"))
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym(">"), al_sym("fd"), int64_t{2147483647})
          ),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{-9})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{0})
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n")),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("got"), al_sym("i64"), int64_t{0})),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("got"), al_sym("n")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("r"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_read",
                    al_sym("fd"),
                    sexp(al_sym("+"), al_sym("p"), al_sym("got")),
                    sexp(al_sym("-"), al_sym("n"), al_sym("got"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("r"), int64_t{-4}),
                sexp(al_sym("continue"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("r"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("r"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("r"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("got"), int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{0}),
                  sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{-1})
                )
              ),
              sexp(al_sym("set!"), al_sym("got"), sexp(al_sym("+"), al_sym("got"), al_sym("r")))
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("got"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_b_sys_fd_write_ptr",
      sexp(
        sexp(al_sym("fdv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("fdv"))
          ),
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("fd"), int64_t{0}),
            sexp(al_sym(">"), al_sym("fd"), int64_t{2147483647})
          ),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{-9})
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{0})
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("n")),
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
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_pal_write",
                    al_sym("fd"),
                    sexp(al_sym("+"), al_sym("p"), al_sym("sent")),
                    sexp(al_sym("-"), al_sym("n"), al_sym("sent"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("w"), int64_t{-4}),
                sexp(al_sym("continue"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("w"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("w"))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("w"), int64_t{0}),
                sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", int64_t{-5})
              ),
              sexp(al_sym("set!"), al_sym("sent"), sexp(al_sym("+"), al_sym("sent"), al_sym("w")))
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_i64_to_val", al_sym("sent"))
        )
      )
    )
  );
}

/// GC-rooted single-instance FFI state cell (rt_ffi_state_root in rt_static_roots_start..end).
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_state() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_state_get",
      nullptr,
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_ffi_trap_msg",
            sexp(al_sym("data"), "rt_d_ffi_state_thread")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("load"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ffi_state_root")),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_state_set",
      sexp(sexp(al_sym("v"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), sexp(al_sym("tc-load"), al_sym("non-main")), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("call-void"),
            "rt_ffi_trap_msg",
            sexp(al_sym("data"), "rt_d_ffi_state_thread")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("depth"), al_sym("i64"), sexp(al_sym("tc-load"), al_sym("arena-depth")))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("depth"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("arr"),
                al_sym("i64"),
                sexp(al_sym("+"), sexp(al_sym("tc-load"), al_sym("base")), int64_t{63424})
              ),
              sexp(al_sym("i"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("i"), al_sym("depth")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ent"),
                    al_sym("i64"),
                    sexp(al_sym("+"), al_sym("arr"), sexp(al_sym("shl"), al_sym("i"), int64_t{5}))
                  )
                ),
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
              ),
              sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
            )
          )
        )
      ),
      sexp(
        al_sym("store"),
        al_sym("val"),
        sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_ffi_state_root")),
        int64_t{0},
        al_sym("v")
      ),
      sexp(al_sym("ret"), al_sym("v"))
    )
  );
}

/// Return FFI value marshaling, cleanup unwind, error buffer, and foreign-memory builtins (§3.2). Every builtin that
/// reads, writes, copies, allocates or frees foreign memory (and the raw-pointer sys-fd-*-ptr ones) starts with the
/// Tier-1 gate (sandbox == 2 tail-calls rt_ffi_sb_cap_val): a host closure handed to a sandbox reaches these entries
/// past every static check. So do the c-str marshalers (rt_ffi_val_to_cstr_buf, rt_ffi_cstr_to_val), behind the gate
/// air-lower emits ahead of every extern-c call and ffi-callback address. ffi-ptr-add, ffi-null-ptr, ffi-ptr-null?
/// and the scalar marshalers only compute, compare or convert integers and floats.
[[nodiscard]] AlVal xa_air_rt_pal_ffi_routines() {
  [[maybe_unused]] const auto _x_th_1 = xa_air_rt_pal_ffi_fd_buffers();
  [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_pal_ffi_state(), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_pal_ffi_dot_and_allocation(), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_pal_ffi_dot_norm_sse(), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_pal_ffi_dot_norm_avx(), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_pal_ffi_dot_sse(), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_pal_ffi_dot_avx(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_pal_ffi_i64_vectors(), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = xa_append_fast(xa_air_rt_pal_ffi_f64_vectors(), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = xa_append_fast(xa_air_rt_pal_ffi_byte_memory(), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = xa_append_fast(xa_air_rt_pal_ffi_secret_memory(), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_append_fast(xa_air_rt_pal_ffi_i32_and_fx_scalars(), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_append_fast(xa_air_rt_pal_ffi_wide_scalars(), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_append_fast(xa_air_rt_pal_ffi_bytes_and_strings(), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_append_fast(xa_air_rt_pal_ffi_errors_and_pointers(), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = xa_append_fast(xa_air_rt_pal_ffi_strings_and_cleanup(), _x_th_15);
  return xa_append_fast(xa_air_rt_pal_ffi_scalars(), _x_th_16);
}

/// Scan the remaining JSON string with bounded word loads, then copy only after validation.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_json_long() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_scan_copy_json_str_long",
      sexp(
        sexp(al_sym("d"), al_sym("i64")),
        sexp(al_sym("room"), al_sym("i64")),
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("start"), al_sym("i64")),
        sexp(al_sym("end"), al_sym("i64")),
        sexp(al_sym("j"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s")))),
        sexp(
          al_sym("impl"),
          sexp(
            al_sym("x86-64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{16}), al_sym("end")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v32"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{32})
                  ),
                  sexp(
                    al_sym("q"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                  ),
                  sexp(
                    al_sym("b"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{92})
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{16}), al_sym("end")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("w"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          al_sym("j")
                        )
                      ),
                      sexp(
                        al_sym("hit"),
                        al_sym("i64"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("w"), al_sym("q")),
                              sexp(al_sym("veq"), al_sym("w"), al_sym("b"))
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(
                          al_sym("set!"),
                          al_sym("j"),
                          sexp(al_sym("+"), al_sym("j"), sexp(al_sym("ctz"), al_sym("hit")))
                        ),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{16}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("portable"),
            sexp(
              al_sym("while"),
              sexp(al_sym("<="), sexp(al_sym("+"), al_sym("j"), int64_t{8}), al_sym("end")),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(
                    al_sym("w"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("j"))
                  ),
                  sexp(
                    al_sym("q"),
                    al_sym("i64"),
                    sexp(al_sym("xor"), al_sym("w"), int64_t{2459565876494606882LL})
                  ),
                  sexp(
                    al_sym("b"),
                    al_sym("i64"),
                    sexp(al_sym("xor"), al_sym("w"), int64_t{6655295901103053916LL})
                  ),
                  sexp(
                    al_sym("low"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      al_sym("w"),
                      sexp(al_sym("-"), al_sym("w"), int64_t{2314885530818453536LL})
                    )
                  ),
                  sexp(
                    al_sym("m"),
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      al_sym("low"),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("-"), al_sym("q"), int64_t{72340172838076673LL}),
                          sexp(al_sym("xor"), al_sym("q"), int64_t{-1})
                        ),
                        sexp(
                          al_sym("and"),
                          sexp(al_sym("-"), al_sym("b"), int64_t{72340172838076673LL}),
                          sexp(al_sym("xor"), al_sym("b"), int64_t{-1})
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("hit"),
                    al_sym("i64"),
                    sexp(al_sym("and"), al_sym("m"), int64_t{-9187201950435737472LL})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("j"),
                      sexp(
                        al_sym("+"),
                        al_sym("j"),
                        sexp(al_sym("shr"), sexp(al_sym("ctz"), al_sym("hit")), int64_t{3})
                      )
                    ),
                    sexp(al_sym("break"))
                  )
                ),
                sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{8}))
              )
            )
          )
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("j"), al_sym("end")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("j"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<"), al_sym("b"), int64_t{32}),
                sexp(al_sym(">="), al_sym("b"), int64_t{128}),
                sexp(al_sym("=="), al_sym("b"), int64_t{34}),
                sexp(al_sym("=="), al_sym("b"), int64_t{92})
              ),
              sexp(al_sym("break"))
            )
          ),
          sexp(al_sym("set!"), al_sym("j"), sexp(al_sym("+"), al_sym("j"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("j"), al_sym("end")),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("j"))
            ),
            int64_t{34}
          ),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("-"), al_sym("j"), al_sym("start")))),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), al_sym("room")),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-32}))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_json_copy_span",
            al_sym("d"),
            sexp(al_sym("+"), al_sym("s"), al_sym("start")),
            al_sym("n"),
            sexp(al_sym("+"), al_sym("j"), int64_t{1})
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_json_copy_span",
      sexp(
        sexp(al_sym("d"), al_sym("i64")),
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64")),
        sexp(al_sym("next"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(al_sym("=="), al_sym("d"), al_sym("s"))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("next"), int64_t{3}))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
          sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("s"), al_sym("n")), al_sym("d")),
            sexp(al_sym("u<="), sexp(al_sym("+"), al_sym("d"), al_sym("n")), al_sym("s"))
          ),
          sexp(al_sym("memcpy"), al_sym("dp"), al_sym("sp"), al_sym("n")),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("d"), al_sym("s")),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("while"),
                sexp(al_sym(">="), al_sym("n"), int64_t{8}),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("-"), al_sym("n"), int64_t{8})),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  al_sym("n"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("n"))
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("n"), sexp(al_sym("-"), al_sym("n"), int64_t{1})),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dp"),
                  al_sym("n"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("n"))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("i"), al_sym("i64"), int64_t{0})),
              sexp(
                al_sym("while"),
                sexp(al_sym("<="), sexp(al_sym("+"), al_sym("i"), int64_t{8}), al_sym("n")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{8}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("i"), al_sym("n")),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  al_sym("dp"),
                  al_sym("i"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("i"))
                ),
                sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("next"), int64_t{3}))
      )
    )
  );
}

/// Emit the gated JSON scan-copy entry and its cold checked BigInt path.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_json_entry() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_scan_copy_json_str",
      sexp(
        sexp(al_sym("dpv"), al_sym("val")),
        sexp(al_sym("dov"), al_sym("val")),
        sexp(al_sym("dcv"), al_sym("val")),
        sexp(al_sym("spv"), al_sym("val")),
        sexp(al_sym("sov"), al_sym("val")),
        sexp(al_sym("sev"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dpv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dov"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dcv"))),
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("spv"))),
          sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sov"))),
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sev")))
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
                  sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wd"), al_sym("wo")), al_sym("wc")),
                  sexp(al_sym("or"), sexp(al_sym("or"), al_sym("ws"), al_sym("wl")), al_sym("we"))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("or"),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("wd"), int64_t{8}), al_sym("wd")),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("ws"), int64_t{8}), al_sym("ws"))
              ),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("wo"), al_sym("wc")),
            sexp(
              al_sym("u>="),
              sexp(al_sym("or"), al_sym("wc"), al_sym("we")),
              int64_t{2147483648LL}
            ),
            sexp(al_sym("u>"), al_sym("wl"), al_sym("we"))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_scan_copy_json_str_slow",
            al_sym("dpv"),
            al_sym("dov"),
            al_sym("dcv"),
            al_sym("spv"),
            al_sym("sov"),
            al_sym("sev")
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("wl"), al_sym("we")),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("s_cur"),
              al_sym("i64"),
              sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("ws"), al_sym("wl")), int64_t{3})
            ),
            sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s_cur")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{0})
              ),
              int64_t{34}
            ),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("+"), al_sym("wd"), al_sym("wo")), int64_t{3})
              ),
              sexp(
                al_sym("room"),
                al_sym("i64"),
                sexp(al_sym("shr"), sexp(al_sym("-"), al_sym("wc"), al_sym("wo")), int64_t{3})
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), sexp(al_sym("-"), al_sym("we"), al_sym("wl")), int64_t{136}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("w"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sp"),
                          int64_t{1}
                        )
                      ),
                      sexp(
                        al_sym("v32"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{32})
                      ),
                      sexp(
                        al_sym("q"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                      ),
                      sexp(
                        al_sym("b"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{92})
                      ),
                      sexp(
                        al_sym("hit"),
                        al_sym("i64"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("w"), al_sym("q")),
                              sexp(al_sym("veq"), al_sym("w"), al_sym("b"))
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("hit"), int64_t{0}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ws"), int64_t{3})),
                          sexp(
                            al_sym("start"),
                            al_sym("i64"),
                            sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("wl"), int64_t{3}), int64_t{1})
                          )
                        ),
                        sexp(
                          al_sym("tailcall"),
                          "rt_ffi_scan_copy_json_str_long",
                          al_sym("d"),
                          al_sym("room"),
                          al_sym("s"),
                          al_sym("start"),
                          sexp(al_sym("shr"), al_sym("we"), int64_t{3}),
                          sexp(al_sym("+"), al_sym("start"), int64_t{16})
                        )
                      )
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("ctz"), al_sym("hit")))),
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
                              al_sym("sp"),
                              sexp(al_sym("+"), al_sym("n"), int64_t{1})
                            )
                          ),
                          int64_t{34}
                        ),
                        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("n"), al_sym("room")),
                        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-32}))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym(">"), al_sym("n"), int64_t{0}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
                            sexp(al_sym("p"), al_sym("ptr"), sexp(al_sym("ptr+"), al_sym("sp"), int64_t{1}))
                          ),
                          sexp(
                            al_sym("if"),
                            sexp(al_sym("=="), al_sym("n"), int64_t{1}),
                            sexp(
                              al_sym("store"),
                              al_sym("i8"),
                              al_sym("dp"),
                              int64_t{0},
                              sexp(al_sym("load"), al_sym("i8"), al_sym("p"), int64_t{0})
                            ),
                            sexp(
                              al_sym("if"),
                              sexp(al_sym("<"), al_sym("n"), int64_t{4}),
                              sexp(
                                al_sym("let"),
                                sexp(
                                  sexp(
                                    al_sym("a"),
                                    al_sym("i16"),
                                    sexp(al_sym("load"), al_sym("i16"), al_sym("p"), int64_t{0})
                                  ),
                                  sexp(
                                    al_sym("z"),
                                    al_sym("i16"),
                                    sexp(
                                      al_sym("load"),
                                      al_sym("i16"),
                                      al_sym("p"),
                                      sexp(al_sym("-"), al_sym("n"), int64_t{2})
                                    )
                                  )
                                ),
                                sexp(al_sym("store"), al_sym("i16"), al_sym("dp"), int64_t{0}, al_sym("a")),
                                sexp(
                                  al_sym("store"),
                                  al_sym("i16"),
                                  al_sym("dp"),
                                  sexp(al_sym("-"), al_sym("n"), int64_t{2}),
                                  al_sym("z")
                                )
                              ),
                              sexp(
                                al_sym("if"),
                                sexp(al_sym("<"), al_sym("n"), int64_t{8}),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("a"),
                                      al_sym("i32"),
                                      sexp(al_sym("load"), al_sym("i32"), al_sym("p"), int64_t{0})
                                    ),
                                    sexp(
                                      al_sym("z"),
                                      al_sym("i32"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i32"),
                                        al_sym("p"),
                                        sexp(al_sym("-"), al_sym("n"), int64_t{4})
                                      )
                                    )
                                  ),
                                  sexp(al_sym("store"), al_sym("i32"), al_sym("dp"), int64_t{0}, al_sym("a")),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i32"),
                                    al_sym("dp"),
                                    sexp(al_sym("-"), al_sym("n"), int64_t{4}),
                                    al_sym("z")
                                  )
                                ),
                                sexp(
                                  al_sym("let"),
                                  sexp(
                                    sexp(
                                      al_sym("a"),
                                      al_sym("i64"),
                                      sexp(al_sym("load"), al_sym("i64"), al_sym("p"), int64_t{0})
                                    ),
                                    sexp(
                                      al_sym("z"),
                                      al_sym("i64"),
                                      sexp(
                                        al_sym("load"),
                                        al_sym("i64"),
                                        al_sym("p"),
                                        sexp(al_sym("-"), al_sym("n"), int64_t{8})
                                      )
                                    )
                                  ),
                                  sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("a")),
                                  sexp(
                                    al_sym("store"),
                                    al_sym("i64"),
                                    al_sym("dp"),
                                    sexp(al_sym("-"), al_sym("n"), int64_t{8}),
                                    al_sym("z")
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
                          al_sym("fix-word"),
                          sexp(
                            al_sym("+"),
                            al_sym("wl"),
                            sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("n"), int64_t{2}), int64_t{3})
                          )
                        )
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ws"), int64_t{3})),
                    sexp(
                      al_sym("start"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("wl"), int64_t{3}), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_ffi_scan_copy_json_str_long",
                    al_sym("d"),
                    al_sym("room"),
                    al_sym("s"),
                    al_sym("start"),
                    sexp(al_sym("shr"), al_sym("we"), int64_t{3}),
                    al_sym("start")
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ws"), int64_t{3})),
                    sexp(
                      al_sym("start"),
                      al_sym("i64"),
                      sexp(al_sym("+"), sexp(al_sym("shr"), al_sym("wl"), int64_t{3}), int64_t{1})
                    )
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_ffi_scan_copy_json_str_long",
                    al_sym("d"),
                    al_sym("room"),
                    al_sym("s"),
                    al_sym("start"),
                    sexp(al_sym("shr"), al_sym("we"), int64_t{3}),
                    al_sym("start")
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
      "rt_ffi_scan_copy_json_str_slow",
      sexp(
        sexp(al_sym("dpv"), al_sym("val")),
        sexp(al_sym("dov"), al_sym("val")),
        sexp(al_sym("dcv"), al_sym("val")),
        sexp(al_sym("spv"), al_sym("val")),
        sexp(al_sym("sov"), al_sym("val")),
        sexp(al_sym("sev"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("dpv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("dov"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("dcv"))
          ),
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("spv"))
          ),
          sexp(
            al_sym("lo"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("sov"))
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("sev"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("d"), int64_t{0}),
            sexp(al_sym("=="), al_sym("s"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("off"), al_sym("cap")),
            sexp(al_sym("u>"), al_sym("cap"), int64_t{268435456}),
            sexp(al_sym("u>"), al_sym("lo"), al_sym("end")),
            sexp(al_sym("u>"), al_sym("end"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("d"), al_sym("cap")),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("s"), al_sym("end")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("lo"), al_sym("end")),
            sexp(
              al_sym("!="),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("lo"))
              ),
              int64_t{34}
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_scan_copy_json_str_long",
          sexp(al_sym("+"), al_sym("d"), al_sym("off")),
          sexp(al_sym("-"), al_sym("cap"), al_sym("off")),
          al_sym("s"),
          sexp(al_sym("+"), al_sym("lo"), int64_t{1}),
          al_sym("end"),
          sexp(al_sym("+"), al_sym("lo"), int64_t{1})
        )
      )
    )
  );
}

/// Share the unchecked decimal loop after both fast and cold paths have validated the spans.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_parse_i64_body() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("pos"), al_sym("end")),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s"))),
        sexp(
          al_sym("b"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
          )
        ),
        sexp(al_sym("neg"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("acc"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("b"), int64_t{45}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("neg"), int64_t{1}),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pos"), al_sym("end")),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("b"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
            )
          )
        )
      ),
      sexp(al_sym("set!"), al_sym("b"), sexp(al_sym("-"), al_sym("b"), int64_t{48})),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), al_sym("b"), int64_t{9}),
        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("u<="), al_sym("b"), int64_t{9}),
        sexp(
          al_sym("set!"),
          al_sym("acc"),
          sexp(al_sym("+"), sexp(al_sym("*"), al_sym("acc"), int64_t{10}), al_sym("b"))
        ),
        sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("pos"), al_sym("end")),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("set!"),
          al_sym("b"),
          sexp(
            al_sym("-"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
            ),
            int64_t{48}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
        sexp(al_sym("set!"), al_sym("acc"), sexp(al_sym("-"), int64_t{0}, al_sym("acc")))
      ),
      sexp(
        al_sym("store"),
        al_sym("i64"),
        sexp(al_sym("i64->ptr"), al_sym("out")),
        int64_t{0},
        al_sym("acc")
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
      )
    )
  );
}

/// Emit the gated decimal parser with no calls on the fixnum path and checked pointer math otherwise.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_parse_i64_routines() {
  return al_list(
    xa_append_fast(
      sexp(
        al_sym("routine"),
        "rt_ffi_parse_i64_to",
        sexp(
          sexp(al_sym("sv"), al_sym("val")),
          sexp(al_sym("pv"), al_sym("val")),
          sexp(al_sym("ev"), al_sym("val")),
          sexp(al_sym("ov"), al_sym("val")),
          sexp(al_sym("ofv"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
        )
      ),
      al_list(
        xa_append_fast(
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
              sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
              sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ev"))),
              sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
              sexp(al_sym("wf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ofv")))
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
                      sexp(al_sym("or"), al_sym("ws"), al_sym("wp")),
                      sexp(al_sym("or"), al_sym("we"), sexp(al_sym("or"), al_sym("wo"), al_sym("wf")))
                    ),
                    int64_t{7}
                  ),
                  int64_t{0}
                ),
                sexp(
                  al_sym("<"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("or"), sexp(al_sym("-"), al_sym("ws"), int64_t{8}), al_sym("ws")),
                    sexp(al_sym("or"), sexp(al_sym("-"), al_sym("wo"), int64_t{8}), al_sym("wo"))
                  ),
                  int64_t{0}
                ),
                sexp(al_sym("u>"), al_sym("wp"), al_sym("we")),
                sexp(al_sym("u>"), al_sym("we"), int64_t{2147483648LL}),
                sexp(al_sym("<="), al_sym("wf"), sexp(al_sym("-"), int64_t{0}, al_sym("wo")))
              ),
              sexp(
                al_sym("tailcall"),
                "rt_ffi_parse_i64_to_slow",
                al_sym("sv"),
                al_sym("pv"),
                al_sym("ev"),
                al_sym("ov"),
                al_sym("ofv")
              )
            )
          ),
          al_list(
            xa_append_fast(
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ws"), int64_t{3})),
                  sexp(al_sym("pos"), al_sym("i64"), sexp(al_sym("shr"), al_sym("wp"), int64_t{3})),
                  sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("shr"), al_sym("we"), int64_t{3})),
                  sexp(
                    al_sym("out"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
                      sexp(al_sym("sar"), al_sym("wf"), int64_t{3})
                    )
                  )
                )
              ),
              xa_air_rt_pal_ffi_parse_i64_body()
            )
          )
        )
      )
    ),
    xa_append_fast(
      sexp(
        al_sym("routine"),
        "rt_ffi_parse_i64_to_slow",
        sexp(
          sexp(al_sym("sv"), al_sym("val")),
          sexp(al_sym("pv"), al_sym("val")),
          sexp(al_sym("ev"), al_sym("val")),
          sexp(al_sym("ov"), al_sym("val")),
          sexp(al_sym("ofv"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard"))
      ),
      al_list(
        xa_append_fast(
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("s"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("sv"))
              ),
              sexp(
                al_sym("pos"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("pv"))
              ),
              sexp(
                al_sym("end"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("ev"))
              ),
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ov"))
              ),
              sexp(
                al_sym("off"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("ofv"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("s"), int64_t{0}),
                sexp(al_sym("=="), al_sym("base"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("pos"), al_sym("end")),
                sexp(al_sym("u>"), al_sym("end"), int64_t{268435456})
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("s"), al_sym("end"))
          ),
          al_list(
            xa_append_fast(
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("out"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("base"), al_sym("off"))
                  )
                ),
                sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("out"), int64_t{8})
              ),
              xa_air_rt_pal_ffi_parse_i64_body()
            )
          )
        )
      )
    )
  );
}

/// Shared JSON float parser kernel reached via `tailcall` from both the fast and cold entrypoints.
/// Validates `[-]DIGITS[.DIGITS][(e|E)[+|-]DIGITS]`, accumulates up to 18 significant digits into
/// an unboxed i64 mantissa, scales by 10^|e10| computed inline via IEEE-754 square-and-multiply with
/// saturating short-circuit to +/-Inf or +/-0.0, and stores raw 8 bytes at `out`. Returns `(fix-word -16)`
/// (user-visible `-2`) on any syntax error without writing to `out`, else `(fix-word (shl pos 3))`.
/// Kept in an out-of-line helper so the fast/slow entrypoints compile 100% frameless.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_parse_f64_core_body() {
  return sexp(
    sexp(
      al_sym("if"),
      sexp(al_sym("=="), al_sym("pos"), al_sym("end")),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s"))),
        sexp(
          al_sym("b"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
          )
        ),
        sexp(al_sym("neg"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("m"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("ndig"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("e10"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("b"), int64_t{45}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("set!"), al_sym("neg"), int64_t{1}),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pos"), al_sym("end")),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
          ),
          sexp(
            al_sym("set!"),
            al_sym("b"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("b"), int64_t{48}), int64_t{9}),
        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("pos"), al_sym("end")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("d"),
              al_sym("i64"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                ),
                int64_t{48}
              )
            )
          ),
          sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("d"), int64_t{9}), sexp(al_sym("break"))),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("ndig"), int64_t{18}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                sexp(al_sym("!="), al_sym("d"), int64_t{0})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("m"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("m"), int64_t{10}), al_sym("d"))
                ),
                sexp(al_sym("set!"), al_sym("ndig"), sexp(al_sym("+"), al_sym("ndig"), int64_t{1}))
              )
            ),
            sexp(al_sym("set!"), al_sym("e10"), sexp(al_sym("+"), al_sym("e10"), int64_t{1}))
          ),
          sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("pos"), al_sym("end")),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
            ),
            int64_t{46}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("frac_start"), al_sym("i64"), al_sym("pos"))),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("end")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                        ),
                        int64_t{48}
                      )
                    )
                  ),
                  sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("d"), int64_t{9}), sexp(al_sym("break"))),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("ndig"), int64_t{18}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym("!="), al_sym("m"), int64_t{0}),
                          sexp(al_sym("!="), al_sym("d"), int64_t{0})
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("set!"),
                            al_sym("m"),
                            sexp(al_sym("+"), sexp(al_sym("*"), al_sym("m"), int64_t{10}), al_sym("d"))
                          ),
                          sexp(al_sym("set!"), al_sym("ndig"), sexp(al_sym("+"), al_sym("ndig"), int64_t{1}))
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("e10"), sexp(al_sym("-"), al_sym("e10"), int64_t{1}))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pos"), al_sym("frac_start")),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("pos"), al_sym("end")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ec"),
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
              al_sym("or"),
              sexp(al_sym("=="), al_sym("ec"), int64_t{101}),
              sexp(al_sym("=="), al_sym("ec"), int64_t{69})
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("es"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("ev"), al_sym("i64"), int64_t{0}),
                sexp(al_sym("esaw"), al_sym("i64"), int64_t{0})
              ),
              sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pos"), al_sym("end")),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("eb"),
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
                  sexp(al_sym("=="), al_sym("eb"), int64_t{45}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("es"), int64_t{1}),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("eb"), int64_t{43}),
                    sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("pos"), al_sym("end")),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("pos"), al_sym("end")),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("d"),
                      al_sym("i64"),
                      sexp(
                        al_sym("-"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), al_sym("pos"))
                        ),
                        int64_t{48}
                      )
                    )
                  ),
                  sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("d"), int64_t{9}), sexp(al_sym("break"))),
                  sexp(al_sym("set!"), al_sym("esaw"), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<="), al_sym("ev"), int64_t{1000000000}),
                    sexp(
                      al_sym("set!"),
                      al_sym("ev"),
                      sexp(al_sym("+"), sexp(al_sym("*"), al_sym("ev"), int64_t{10}), al_sym("d"))
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("pos"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("esaw"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("es"), int64_t{0}),
                sexp(al_sym("set!"), al_sym("ev"), sexp(al_sym("-"), int64_t{0}, al_sym("ev")))
              ),
              sexp(al_sym("set!"), al_sym("e10"), sexp(al_sym("+"), al_sym("e10"), al_sym("ev")))
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("m"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("f64"),
            sexp(al_sym("i64->ptr"), al_sym("out")),
            int64_t{0},
            sexp(
              al_sym("bits->f64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                int64_t{-9223372036854775807LL-1},
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("val"), al_sym("f64"), sexp(al_sym("i64->f64"), al_sym("m")))),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("e10"), int64_t{309}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              int64_t{0},
              sexp(
                al_sym("bits->f64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  int64_t{-4503599627370496LL},
                  int64_t{9218868437227405312LL}
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("e10"), int64_t{-342}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("store"),
              al_sym("f64"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              int64_t{0},
              sexp(
                al_sym("bits->f64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  int64_t{-9223372036854775807LL-1},
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("e10"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("ae"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("e10"), int64_t{0}),
                  sexp(al_sym("-"), int64_t{0}, al_sym("e10")),
                  al_sym("e10")
                )
              ),
              sexp(
                al_sym("pow"),
                al_sym("f64"),
                sexp(al_sym("bits->f64"), int64_t{4607182418800017408LL})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("e10"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("ae"), int64_t{256}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("set!"),
                      al_sym("val"),
                      sexp(
                        al_sym("fdiv"),
                        al_sym("val"),
                        sexp(al_sym("bits->f64"), int64_t{8436737289693151036LL})
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("ae"), sexp(al_sym("-"), al_sym("ae"), int64_t{256}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4621819117588971520LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{2}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4636737291354636288LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4666723172467343360LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{8}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4726483295884279808LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{16}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4846369599423283200LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{32}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{5085611494797045271LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{64}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{5564284217833028085LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{128}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{6521906365687930162LL})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("val"), sexp(al_sym("fdiv"), al_sym("val"), al_sym("pow")))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("big256"),
                    al_sym("i64"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">"), al_sym("ae"), int64_t{256}),
                      int64_t{1},
                      int64_t{0}
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("big256"), int64_t{0}),
                  sexp(al_sym("set!"), al_sym("ae"), sexp(al_sym("-"), al_sym("ae"), int64_t{256}))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{1}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4621819117588971520LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{2}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4636737291354636288LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{4}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4666723172467343360LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{8}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4726483295884279808LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{16}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{4846369599423283200LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{32}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{5085611494797045271LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{64}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{5564284217833028085LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{128}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{6521906365687930162LL})
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), sexp(al_sym("and"), al_sym("ae"), int64_t{256}), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("pow"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("pow"),
                      sexp(al_sym("bits->f64"), int64_t{8436737289693151036LL})
                    )
                  )
                ),
                sexp(al_sym("set!"), al_sym("val"), sexp(al_sym("fmul"), al_sym("val"), al_sym("pow"))),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("big256"), int64_t{0}),
                  sexp(
                    al_sym("set!"),
                    al_sym("val"),
                    sexp(
                      al_sym("fmul"),
                      al_sym("val"),
                      sexp(al_sym("bits->f64"), int64_t{8436737289693151036LL})
                    )
                  )
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
          sexp(
            al_sym("set!"),
            al_sym("val"),
            sexp(
              al_sym("bits->f64"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("f64->bits"), al_sym("val")),
                int64_t{-9223372036854775807LL-1}
              )
            )
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("f64"),
          sexp(al_sym("i64->ptr"), al_sym("out")),
          int64_t{0},
          al_sym("val")
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("pos"), int64_t{3}))
        )
      )
    )
  );
}

/// Emit the gated f64 decimal parser: a frameless common-case inline fast path (1..15 digits,
/// optional fraction, no exponent, 1-load `rt_d_pow10_16` scaling), a cold slow path, and the
/// full-range out-of-line parse kernel (`rt_ffi_parse_f64_core`).
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_parse_f64_routines() {
  return al_list(
    sexp(
      al_sym("routine"),
      "rt_ffi_parse_f64_to",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("ev"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("ofv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ev"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
          sexp(al_sym("wf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ofv")))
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
                  sexp(al_sym("or"), al_sym("ws"), al_sym("wp")),
                  sexp(al_sym("or"), al_sym("we"), sexp(al_sym("or"), al_sym("wo"), al_sym("wf")))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(
              al_sym("<"),
              sexp(
                al_sym("or"),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("ws"), int64_t{8}), al_sym("ws")),
                sexp(al_sym("or"), sexp(al_sym("-"), al_sym("wo"), int64_t{8}), al_sym("wo"))
              ),
              int64_t{0}
            ),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("we")),
            sexp(al_sym("u>"), al_sym("we"), int64_t{2147483648LL}),
            sexp(al_sym("<="), al_sym("wf"), sexp(al_sym("-"), int64_t{0}, al_sym("wo")))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_parse_f64_to_slow",
            al_sym("sv"),
            al_sym("pv"),
            al_sym("ev"),
            al_sym("ov"),
            al_sym("ofv")
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("s"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ws"), int64_t{3})),
            sexp(al_sym("pos0"), al_sym("i64"), sexp(al_sym("shr"), al_sym("wp"), int64_t{3})),
            sexp(al_sym("end"), al_sym("i64"), sexp(al_sym("shr"), al_sym("we"), int64_t{3})),
            sexp(
              al_sym("out"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
                sexp(al_sym("sar"), al_sym("wf"), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("pos0"), al_sym("end")),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("cur"), al_sym("i64"), al_sym("pos0")),
              sexp(al_sym("m"), al_sym("i64"), int64_t{0}),
              sexp(al_sym("nf"), al_sym("i64"), int64_t{0})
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
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("cur"))
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("b"), int64_t{45}),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("nf"), int64_t{1}),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{1})),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("=="), al_sym("cur"), al_sym("end")),
                    sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
                  ),
                  sexp(
                    al_sym("set!"),
                    al_sym("b"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("cur"))
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), sexp(al_sym("-"), al_sym("b"), int64_t{48}), int64_t{9}),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
              )
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("cur"), al_sym("end")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("d"),
                    al_sym("i64"),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("cur"))
                      ),
                      int64_t{48}
                    )
                  )
                ),
                sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("d"), int64_t{9}), sexp(al_sym("break"))),
                sexp(
                  al_sym("set!"),
                  al_sym("m"),
                  sexp(al_sym("+"), sexp(al_sym("*"), al_sym("m"), int64_t{10}), al_sym("d"))
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("m"), int64_t{1000000000000000LL}),
                  sexp(
                    al_sym("tailcall"),
                    "rt_ffi_parse_f64_core",
                    al_sym("s"),
                    al_sym("pos0"),
                    al_sym("end"),
                    al_sym("out")
                  )
                ),
                sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cur"), al_sym("end")),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("cur"))
                  ),
                  int64_t{46}
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{1})),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("cur"), al_sym("end")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("d"),
                          al_sym("i64"),
                          sexp(
                            al_sym("-"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("cur"))
                            ),
                            int64_t{48}
                          )
                        )
                      ),
                      sexp(al_sym("if"), sexp(al_sym("u>"), al_sym("d"), int64_t{9}), sexp(al_sym("break"))),
                      sexp(
                        al_sym("set!"),
                        al_sym("m"),
                        sexp(al_sym("+"), sexp(al_sym("*"), al_sym("m"), int64_t{10}), al_sym("d"))
                      ),
                      sexp(al_sym("set!"), al_sym("nf"), sexp(al_sym("+"), al_sym("nf"), int64_t{2})),
                      sexp(
                        al_sym("if"),
                        sexp(
                          al_sym("or"),
                          sexp(al_sym(">="), al_sym("m"), int64_t{1000000000000000LL}),
                          sexp(al_sym(">="), al_sym("nf"), int64_t{32})
                        ),
                        sexp(
                          al_sym("tailcall"),
                          "rt_ffi_parse_f64_core",
                          al_sym("s"),
                          al_sym("pos0"),
                          al_sym("end"),
                          al_sym("out")
                        )
                      ),
                      sexp(al_sym("set!"), al_sym("cur"), sexp(al_sym("+"), al_sym("cur"), int64_t{1}))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("nf"), int64_t{2}),
                    sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-16}))
                  )
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cur"), al_sym("end")),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("ec"),
                    al_sym("i64"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("cur"))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("=="), al_sym("ec"), int64_t{101}),
                    sexp(al_sym("=="), al_sym("ec"), int64_t{69})
                  ),
                  sexp(
                    al_sym("tailcall"),
                    "rt_ffi_parse_f64_core",
                    al_sym("s"),
                    al_sym("pos0"),
                    al_sym("end"),
                    al_sym("out")
                  )
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("val"), al_sym("f64"), sexp(al_sym("i64->f64"), al_sym("m"))),
                sexp(al_sym("fdig"), al_sym("i64"), sexp(al_sym("shr"), al_sym("nf"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("fdig"), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("val"),
                  sexp(
                    al_sym("fdiv"),
                    al_sym("val"),
                    sexp(
                      al_sym("load"),
                      al_sym("f64"),
                      sexp(
                        al_sym("i64->ptr"),
                        sexp(
                          al_sym("+"),
                          sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_pow10_16")),
                          sexp(al_sym("shl"), al_sym("fdig"), int64_t{3})
                        )
                      ),
                      int64_t{0}
                    )
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), sexp(al_sym("and"), al_sym("nf"), int64_t{1}), int64_t{0}),
                sexp(
                  al_sym("set!"),
                  al_sym("val"),
                  sexp(
                    al_sym("bits->f64"),
                    sexp(
                      al_sym("xor"),
                      sexp(al_sym("f64->bits"), al_sym("val")),
                      int64_t{-9223372036854775807LL-1}
                    )
                  )
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("f64"),
                sexp(al_sym("i64->ptr"), al_sym("out")),
                int64_t{0},
                al_sym("val")
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("cur"), int64_t{3}))
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_parse_f64_to_slow",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("ev"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("ofv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("sv"))
          ),
          sexp(
            al_sym("pos"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("pv"))
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("ev"))
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ov"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("ofv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("s"), int64_t{0}),
            sexp(al_sym("=="), al_sym("base"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("u>"), al_sym("pos"), al_sym("end")),
            sexp(al_sym("u>"), al_sym("end"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("s"), al_sym("end")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("out"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("base"), al_sym("off"))
            )
          ),
          sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("out"), int64_t{8}),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_parse_f64_core",
            al_sym("s"),
            al_sym("pos"),
            al_sym("end"),
            al_sym("out")
          )
        )
      )
    ),
    xa_append_fast(
      sexp(
        al_sym("routine"),
        "rt_ffi_parse_f64_core",
        sexp(
          sexp(al_sym("s"), al_sym("i64")),
          sexp(al_sym("pos"), al_sym("i64")),
          sexp(al_sym("end"), al_sym("i64")),
          sexp(al_sym("out"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard"))
      ),
      xa_air_rt_pal_ffi_parse_f64_core_body()
    )
  );
}

/// Cold slow paths for the zero-copy FFI scan, span-eq, copy-at, and memcpy entrypoints.
/// Kept out-of-line so the hot entrypoints contain zero calls and compile 100% frameless.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_scan_slow_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_scan_slow",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("ev"), al_sym("val")),
        sexp(al_sym("mode"), al_sym("i64"))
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
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("lo"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("sv"))
          ),
          sexp(
            al_sym("hi"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("ev"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("p"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("lo"), int64_t{0}),
              sexp(al_sym("<"), al_sym("hi"), al_sym("lo"))
            ),
            sexp(al_sym("u>"), al_sym("hi"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("hi"), int64_t{0}),
          sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("hi"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("mode"), int64_t{0}),
          sexp(al_sym("tailcall"), "rt_w1d_json_special", al_sym("p"), al_sym("lo"), al_sym("hi")),
          sexp(al_sym("tailcall"), "rt_w1d_skip_ws_rest", al_sym("p"), al_sym("lo"), al_sym("hi"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_span_eq_slow",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("litv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("litv")))),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wl"), int64_t{7}), int64_t{2}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_err_not_str"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("n"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("-"), al_sym("wl"), int64_t{2})),
                int64_t{8}
              )
            ),
            sexp(
              al_sym("p"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
            ),
            sexp(
              al_sym("off"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("p"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("<"), al_sym("off"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("addr"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), al_sym("n"), int64_t{0}),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), al_sym("n"))
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_bytes_val",
              al_sym("addr"),
              al_sym("n"),
              sexp(
                al_sym("+"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("litv")), int64_t{2}),
                int64_t{16}
              ),
              al_sym("n")
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_copy_at_slow",
      sexp(
        sexp(al_sym("dpv"), al_sym("val")),
        sexp(al_sym("dov"), al_sym("val")),
        sexp(al_sym("spv"), al_sym("val")),
        sexp(al_sym("sov"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("dp"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("dpv"))
          ),
          sexp(
            al_sym("doff"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("dov"))
          ),
          sexp(
            al_sym("sp"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("spv"))
          ),
          sexp(
            al_sym("soff"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("sov"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("dp"), int64_t{0}),
            sexp(al_sym("=="), al_sym("sp"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("d"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("dp"), al_sym("doff"))
            ),
            sexp(
              al_sym("s"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("sp"), al_sym("soff"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("d"), int64_t{0}),
              sexp(al_sym("=="), al_sym("s"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("d"), al_sym("n")),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("s"), al_sym("n"))
            )
          ),
          sexp(al_sym("tailcall"), "rt_ffi_memcpy_raw", al_sym("d"), al_sym("s"), al_sym("n"))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_memcpy_slow",
      sexp(
        sexp(al_sym("dstv"), al_sym("val")),
        sexp(al_sym("srcv"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("d"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("dstv"))
          ),
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("srcv"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("d"), int64_t{0}),
            sexp(al_sym("=="), al_sym("s"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("d"), al_sym("n")),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("s"), al_sym("n"))
          )
        ),
        sexp(al_sym("tailcall"), "rt_ffi_memcpy_raw", al_sym("d"), al_sym("s"), al_sym("n"))
      )
    )
  );
}

/// Zero-copy FFI scan, span-eq & short-span memcpy routines (tier-1 sandbox=2 gated, bounds/wrap checked).
/// Frameless foreign-buffer byte-equality comparison (`ffi-memeq p1 o1 p2 o2 n`) delegating to SIMD `rt_w1d_eq_bytes_val`.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_memeq_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_memeq_slow",
      sexp(
        sexp(al_sym("p1v"), al_sym("val")),
        sexp(al_sym("o1v"), al_sym("val")),
        sexp(al_sym("p2v"), al_sym("val")),
        sexp(al_sym("o2v"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p1"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("p1v"))
          ),
          sexp(
            al_sym("o1"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("o1v"))
          ),
          sexp(
            al_sym("p2"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("p2v"))
          ),
          sexp(
            al_sym("o2"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("o2v"))
          ),
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("nv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("p1"), int64_t{0}),
            sexp(al_sym("=="), al_sym("p2"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("n"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("n"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("a1"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p1"), al_sym("o1"))
            ),
            sexp(
              al_sym("a2"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p2"), al_sym("o2"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("=="), al_sym("a1"), int64_t{0}),
              sexp(al_sym("=="), al_sym("a2"), int64_t{0})
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("n"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("a1"), al_sym("n")),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("a2"), al_sym("n"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_eq_bytes_val",
            al_sym("a1"),
            al_sym("n"),
            al_sym("a2"),
            al_sym("n")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_memeq",
      sexp(
        sexp(al_sym("p1v"), al_sym("val")),
        sexp(al_sym("o1v"), al_sym("val")),
        sexp(al_sym("p2v"), al_sym("val")),
        sexp(al_sym("o2v"), al_sym("val")),
        sexp(al_sym("nv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("p1v"))),
          sexp(al_sym("wo1"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("o1v"))),
          sexp(al_sym("wp2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("p2v"))),
          sexp(al_sym("wo2"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("o2v"))),
          sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nv")))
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
                  sexp(al_sym("or"), al_sym("wp1"), al_sym("wo1")),
                  sexp(al_sym("or"), al_sym("wp2"), sexp(al_sym("or"), al_sym("wo2"), al_sym("wn")))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("wp1"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wp2"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wo1"), sexp(al_sym("-"), int64_t{0}, al_sym("wp1"))),
            sexp(al_sym("<="), al_sym("wo2"), sexp(al_sym("-"), int64_t{0}, al_sym("wp2"))),
            sexp(al_sym("u>"), al_sym("wn"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_memeq_slow",
            al_sym("p1v"),
            al_sym("o1v"),
            al_sym("p2v"),
            al_sym("o2v"),
            al_sym("nv")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("shr"), al_sym("wn"), int64_t{3})),
            sexp(
              al_sym("a1"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shr"), al_sym("wp1"), int64_t{3}),
                sexp(al_sym("sar"), al_sym("wo1"), int64_t{3})
              )
            ),
            sexp(
              al_sym("a2"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("shr"), al_sym("wp2"), int64_t{3}),
                sexp(al_sym("sar"), al_sym("wo2"), int64_t{3})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{0}),
            sexp(al_sym("ret"), sexp(al_sym("true")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("n"), int64_t{4}),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("=="),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("a1")), int64_t{0})
                  ),
                  sexp(
                    al_sym("zext"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("a2")), int64_t{0})
                  )
                ),
                sexp(al_sym("true")),
                sexp(nullptr)
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("n"), int64_t{8}),
            sexp(
              al_sym("progn"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("n"), int64_t{4}),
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
                          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("a1")), int64_t{0})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i32"), sexp(al_sym("i64->ptr"), al_sym("a2")), int64_t{0})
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
                            sexp(al_sym("i64->ptr"), al_sym("a1")),
                            sexp(al_sym("-"), al_sym("n"), int64_t{4})
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i32"),
                            sexp(al_sym("i64->ptr"), al_sym("a2")),
                            sexp(al_sym("-"), al_sym("n"), int64_t{4})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("true")),
                    sexp(nullptr)
                  )
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("n"), int64_t{2}),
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
                          sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("a1")), int64_t{0})
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i16"), sexp(al_sym("i64->ptr"), al_sym("a2")), int64_t{0})
                        )
                      ),
                      sexp(
                        al_sym("=="),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i16"),
                            sexp(al_sym("i64->ptr"), al_sym("a1")),
                            sexp(al_sym("-"), al_sym("n"), int64_t{2})
                          )
                        ),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(
                            al_sym("load"),
                            al_sym("i16"),
                            sexp(al_sym("i64->ptr"), al_sym("a2")),
                            sexp(al_sym("-"), al_sym("n"), int64_t{2})
                          )
                        )
                      )
                    ),
                    sexp(al_sym("true")),
                    sexp(nullptr)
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
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("a1")), int64_t{0})
                    ),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("a2")), int64_t{0})
                    )
                  ),
                  sexp(al_sym("true")),
                  sexp(nullptr)
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("n"), int64_t{32}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(al_sym("p1"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("a1"))),
                sexp(al_sym("p2"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("a2")))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("n"), int64_t{16}),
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
                          sexp(al_sym("load"), al_sym("i64"), al_sym("p1"), int64_t{0}),
                          sexp(al_sym("load"), al_sym("i64"), al_sym("p2"), int64_t{0})
                        ),
                        sexp(
                          al_sym("xor"),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            al_sym("p1"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{8})
                          ),
                          sexp(
                            al_sym("load"),
                            al_sym("i64"),
                            al_sym("p2"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{8})
                          )
                        )
                      ),
                      int64_t{0}
                    ),
                    sexp(al_sym("true")),
                    sexp(nullptr)
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(
                        al_sym("or"),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("p1"), int64_t{0}),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("p2"), int64_t{0})
                          ),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("p1"), int64_t{8}),
                            sexp(al_sym("load"), al_sym("i64"), al_sym("p2"), int64_t{8})
                          )
                        ),
                        sexp(
                          al_sym("or"),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              al_sym("p1"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{16})
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              al_sym("p2"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{16})
                            )
                          ),
                          sexp(
                            al_sym("xor"),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              al_sym("p1"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{8})
                            ),
                            sexp(
                              al_sym("load"),
                              al_sym("i64"),
                              al_sym("p2"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{8})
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
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_w1d_eq_bytes_val",
            al_sym("a1"),
            al_sym("n"),
            al_sym("a2"),
            al_sym("n")
          )
        )
      )
    )
  );
}

/// Portable stubs for the x86-64 BMI1/BMI2 LEB128/ZigZag hardware leaves on non-x86-64-SysV targets.
[[nodiscard]] AlVal xa_air_rt_pal_ffi_bmi2_nonx64_stubs() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_bmi2_probe",
      sexp(sexp(al_sym("dummy"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("i64")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), int64_t{2})
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_leb128_dec_bmi2",
      sexp(
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("end"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("mc"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_leb128_enc_bmi2",
      sexp(
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("mc"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("cap"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
    )
  );
}

/// Frameless LEB128 and ZigZag varint decoders writing full 64-bit words directly to foreign memory. Every
/// `(data "rt_d_ffi_bmi2_flags")` site lowers to its own 8-byte cell, so only the `_core` routines read the BMI2 flag
/// (each probes once and keeps its own copy); the builtins tail-call them instead of testing a cell nothing writes.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_leb128_read_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_leb128_core",
      sexp(
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("end"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("i64")),
        sexp(al_sym("zz"), al_sym("i64"))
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
              sexp(
                al_sym("fp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ffi_bmi2_flags"))
                )
              ),
              sexp(
                al_sym("bf"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bf"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("bf"),
                  sexp(al_sym("call"), "rt_ffi_bmi2_probe", int64_t{0})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{0}, al_sym("bf"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bf"), int64_t{1}),
              sexp(
                al_sym("tailcall"),
                "rt_ffi_leb128_dec_bmi2",
                al_sym("s"),
                al_sym("pos"),
                al_sym("end"),
                al_sym("out"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("zz"), int64_t{0}),
                  int64_t{-1},
                  int64_t{-2}
                )
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("progn")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("pos"), al_sym("end")),
        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("b0"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("pos"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("b0"), int64_t{128}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v0"),
                al_sym("i64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("zz"), int64_t{0}),
                  al_sym("b0"),
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("shr"), al_sym("b0"), int64_t{1}),
                    sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("b0"), int64_t{1}))
                  )
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              int64_t{0},
              al_sym("v0")
            ),
            sexp(
              al_sym("ret"),
              sexp(
                al_sym("fix-word"),
                sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}), int64_t{3})
              )
            )
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("acc"), al_sym("i64"), sexp(al_sym("and"), al_sym("b0"), int64_t{127})),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("+"), al_sym("pos"), int64_t{1})),
            sexp(al_sym("sh"), al_sym("i64"), int64_t{7})
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), sexp(al_sym("-"), al_sym("end"), al_sym("pos")), int64_t{10}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("w"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      sexp(al_sym("i64->ptr"), al_sym("s")),
                      al_sym("pos")
                    ),
                    int64_t{8}
                  )
                )
              ),
              sexp(
                al_sym("while"),
                sexp(al_sym("<"), al_sym("sh"), int64_t{56}),
                sexp(
                  al_sym("let"),
                  sexp(sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{255}))),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                  sexp(
                    al_sym("set!"),
                    al_sym("acc"),
                    sexp(
                      al_sym("or"),
                      al_sym("acc"),
                      sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("b"), int64_t{127}), al_sym("sh"))
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("b"), int64_t{128}),
                    sexp(
                      al_sym("progn"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("!="), al_sym("zz"), int64_t{0}),
                        sexp(
                          al_sym("set!"),
                          al_sym("acc"),
                          sexp(
                            al_sym("xor"),
                            sexp(al_sym("shr"), al_sym("acc"), int64_t{1}),
                            sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("acc"), int64_t{1}))
                          )
                        )
                      ),
                      sexp(
                        al_sym("store"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), al_sym("out")),
                        int64_t{0},
                        al_sym("acc")
                      ),
                      sexp(
                        al_sym("ret"),
                        sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p"), int64_t{3}))
                      )
                    )
                  ),
                  sexp(al_sym("set!"), al_sym("w"), sexp(al_sym("shr"), al_sym("w"), int64_t{8})),
                  sexp(al_sym("set!"), al_sym("sh"), sexp(al_sym("+"), al_sym("sh"), int64_t{7}))
                )
              )
            )
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("sh"), int64_t{63}),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("p"), al_sym("end")),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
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
                    sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("p"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("or"),
                  al_sym("acc"),
                  sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("b"), int64_t{127}), al_sym("sh"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), sexp(al_sym("and"), al_sym("b"), int64_t{128}), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("zz"), int64_t{0}),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(
                        al_sym("xor"),
                        sexp(al_sym("shr"), al_sym("acc"), int64_t{1}),
                        sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("acc"), int64_t{1}))
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("out")),
                    int64_t{0},
                    al_sym("acc")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p"), int64_t{3}))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("sh"), sexp(al_sym("+"), al_sym("sh"), int64_t{7}))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("p"), al_sym("end")),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b9"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("p"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("b9"), int64_t{1}),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
            ),
            sexp(
              al_sym("set!"),
              al_sym("acc"),
              sexp(al_sym("or"), al_sym("acc"), sexp(al_sym("shl"), al_sym("b9"), int64_t{63}))
            ),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("zz"), int64_t{0}),
              sexp(
                al_sym("set!"),
                al_sym("acc"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("shr"), al_sym("acc"), int64_t{1}),
                  sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("acc"), int64_t{1}))
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              int64_t{0},
              al_sym("acc")
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p"), int64_t{3}))
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_leb128_slow",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("ev"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("ofv"), al_sym("val")),
        sexp(al_sym("zz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("sv"))
          ),
          sexp(
            al_sym("pos"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("pv"))
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("ev"))
          ),
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ov"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("ofv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("s"), int64_t{0}),
            sexp(al_sym("=="), al_sym("base"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("pos"), al_sym("end")),
            sexp(al_sym("u>"), al_sym("end"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("s"), al_sym("end")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("out"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("base"), al_sym("off"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("out"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("out"), int64_t{8}),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_read_leb128_core",
            al_sym("s"),
            al_sym("pos"),
            al_sym("end"),
            al_sym("out"),
            al_sym("zz")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_leb128_to",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("ev"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("ofv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ev"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
          sexp(al_sym("wf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ofv")))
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
                  sexp(al_sym("or"), al_sym("ws"), al_sym("wp")),
                  sexp(al_sym("or"), al_sym("we"), sexp(al_sym("or"), al_sym("wo"), al_sym("wf")))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("ws"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wo"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wf"), sexp(al_sym("-"), int64_t{0}, al_sym("wo"))),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("we")),
            sexp(al_sym("u>"), al_sym("we"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_read_leb128_slow",
            al_sym("sv"),
            al_sym("pv"),
            al_sym("ev"),
            al_sym("ov"),
            al_sym("ofv"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_read_leb128_core",
          sexp(al_sym("shr"), al_sym("ws"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("we"), int64_t{3}),
          sexp(
            al_sym("+"),
            sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
            sexp(al_sym("sar"), al_sym("wf"), int64_t{3})
          ),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_zigzag_to",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("ev"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("ofv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ev"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
          sexp(al_sym("wf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ofv")))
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
                  sexp(al_sym("or"), al_sym("ws"), al_sym("wp")),
                  sexp(al_sym("or"), al_sym("we"), sexp(al_sym("or"), al_sym("wo"), al_sym("wf")))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("ws"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wo"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wf"), sexp(al_sym("-"), int64_t{0}, al_sym("wo"))),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("we")),
            sexp(al_sym("u>"), al_sym("we"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_read_leb128_slow",
            al_sym("sv"),
            al_sym("pv"),
            al_sym("ev"),
            al_sym("ov"),
            al_sym("ofv"),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_read_leb128_core",
          sexp(al_sym("shr"), al_sym("ws"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("we"), int64_t{3}),
          sexp(
            al_sym("+"),
            sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
            sexp(al_sym("sar"), al_sym("wf"), int64_t{3})
          ),
          int64_t{1}
        )
      )
    )
  );
}

/// Frameless LEB128 and ZigZag varint encoders writing directly to foreign buffers (atomic on buffer full).
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_leb128_write_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_write_leb128_core",
      sexp(
        sexp(al_sym("out"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("cap"), al_sym("i64")),
        sexp(al_sym("u"), al_sym("i64"))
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
              sexp(
                al_sym("fp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ffi_bmi2_flags"))
                )
              ),
              sexp(
                al_sym("bf"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bf"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("bf"),
                  sexp(al_sym("call"), "rt_ffi_bmi2_probe", int64_t{0})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{0}, al_sym("bf"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bf"), int64_t{1}),
              sexp(
                al_sym("tailcall"),
                "rt_ffi_leb128_enc_bmi2",
                al_sym("u"),
                int64_t{-1},
                al_sym("out"),
                al_sym("pos"),
                al_sym("cap")
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("progn")))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("pos"), al_sym("cap")),
        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u<"), al_sym("u"), int64_t{128}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("out")),
            al_sym("pos"),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("u"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), int64_t{1}), int64_t{3})
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), sexp(al_sym("-"), al_sym("cap"), al_sym("pos")), int64_t{10}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("p"), al_sym("i64"), al_sym("pos")),
            sexp(al_sym("v"), al_sym("i64"), al_sym("u"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("v"), int64_t{128}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              al_sym("p"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("or"), sexp(al_sym("and"), al_sym("v"), int64_t{127}), int64_t{128})
              )
            ),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("v"), sexp(al_sym("shr"), al_sym("v"), int64_t{7}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("out")),
            al_sym("p"),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("v"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("p"), int64_t{1}), int64_t{3})
            )
          )
        )
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(true, al_sym("i64"), al_sym("u")),
          sexp(al_sym("need"), al_sym("i64"), int64_t{1})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("u>="), true, int64_t{128}),
          sexp(al_sym("set!"), true, sexp(al_sym("shr"), true, int64_t{7})),
          sexp(al_sym("set!"), al_sym("need"), sexp(al_sym("+"), al_sym("need"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), sexp(al_sym("+"), al_sym("pos"), al_sym("need")), al_sym("cap")),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("p"), al_sym("i64"), al_sym("pos")),
            sexp(al_sym("v"), al_sym("i64"), al_sym("u"))
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("u>="), al_sym("v"), int64_t{128}),
            sexp(
              al_sym("store"),
              al_sym("i8"),
              sexp(al_sym("i64->ptr"), al_sym("out")),
              al_sym("p"),
              sexp(
                al_sym("trunc"),
                al_sym("i8"),
                sexp(al_sym("or"), sexp(al_sym("and"), al_sym("v"), int64_t{127}), int64_t{128})
              )
            ),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
            sexp(al_sym("set!"), al_sym("v"), sexp(al_sym("shr"), al_sym("v"), int64_t{7}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i8"),
            sexp(al_sym("i64->ptr"), al_sym("out")),
            al_sym("p"),
            sexp(al_sym("trunc"), al_sym("i8"), al_sym("v"))
          ),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("fix-word"),
              sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("p"), int64_t{1}), int64_t{3})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_leb128_slow",
      sexp(
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val")),
        sexp(al_sym("vv"), al_sym("val")),
        sexp(al_sym("zz"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ov"))
          ),
          sexp(
            al_sym("pos"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("pv"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("cv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("out"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("pos"), al_sym("cap")),
            sexp(al_sym("u>"), al_sym("cap"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("out"), al_sym("cap")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("zz"), int64_t{0}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("u"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("vv"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_ffi_write_leb128_core",
              al_sym("out"),
              al_sym("pos"),
              al_sym("cap"),
              al_sym("u")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("vv"))
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_ffi_write_leb128_core",
              al_sym("out"),
              al_sym("pos"),
              al_sym("cap"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("shl"), al_sym("v"), int64_t{1}),
                sexp(al_sym("sar"), al_sym("v"), int64_t{63})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_leb128",
      sexp(
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val")),
        sexp(al_sym("vv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cv"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vv")))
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
                  sexp(al_sym("or"), al_sym("wo"), al_sym("wp")),
                  sexp(al_sym("or"), al_sym("wc"), al_sym("wv"))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("wo"), int64_t{0}),
            sexp(al_sym("<"), al_sym("wv"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("wc")),
            sexp(al_sym("u>"), al_sym("wc"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_leb128_slow",
            al_sym("ov"),
            al_sym("pv"),
            al_sym("cv"),
            al_sym("vv"),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_write_leb128_core",
          sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wc"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wv"), int64_t{3})
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_zigzag",
      sexp(
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val")),
        sexp(al_sym("vv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cv"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vv")))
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
                  sexp(al_sym("or"), al_sym("wo"), al_sym("wp")),
                  sexp(al_sym("or"), al_sym("wc"), al_sym("wv"))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("wo"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("wc")),
            sexp(al_sym("u>"), al_sym("wc"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_leb128_slow",
            al_sym("ov"),
            al_sym("pv"),
            al_sym("cv"),
            al_sym("vv"),
            int64_t{1}
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("v"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3}))),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_leb128_core",
            sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
            sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
            sexp(al_sym("shr"), al_sym("wc"), int64_t{3}),
            sexp(
              al_sym("xor"),
              sexp(al_sym("shl"), al_sym("v"), int64_t{1}),
              sexp(al_sym("sar"), al_sym("v"), int64_t{63})
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_zigzag_from_slow",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("sfv"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("sv"))
          ),
          sexp(
            al_sym("sf"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("sfv"))
          ),
          sexp(
            al_sym("out"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ov"))
          ),
          sexp(
            al_sym("pos"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("pv"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("cv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("s"), int64_t{0}),
            sexp(al_sym("=="), al_sym("out"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("pos"), al_sym("cap")),
            sexp(al_sym("u>"), al_sym("cap"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("out"), al_sym("cap")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("saddr"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("s"), al_sym("sf"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("saddr"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
              sexp(al_sym("ret"), sexp(nullptr))
            )
          ),
          sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("saddr"), int64_t{8}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("v"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("saddr")),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_ffi_write_leb128_core",
              al_sym("out"),
              al_sym("pos"),
              al_sym("cap"),
              sexp(
                al_sym("xor"),
                sexp(al_sym("shl"), al_sym("v"), int64_t{1}),
                sexp(al_sym("sar"), al_sym("v"), int64_t{63})
              )
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_zigzag_from",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("sfv"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
          sexp(al_sym("wsf"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sfv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cv")))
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
                  sexp(al_sym("or"), al_sym("ws"), al_sym("wsf")),
                  sexp(al_sym("or"), al_sym("wo"), sexp(al_sym("or"), al_sym("wp"), al_sym("wc")))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("ws"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wo"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wsf"), sexp(al_sym("-"), int64_t{0}, al_sym("ws"))),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("wc")),
            sexp(al_sym("u>"), al_sym("wc"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_zigzag_from_slow",
            al_sym("sv"),
            al_sym("sfv"),
            al_sym("ov"),
            al_sym("pv"),
            al_sym("cv")
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("shr"), al_sym("ws"), int64_t{3}),
                    sexp(al_sym("sar"), al_sym("wsf"), int64_t{3})
                  )
                ),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_leb128_core",
            sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
            sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
            sexp(al_sym("shr"), al_sym("wc"), int64_t{3}),
            sexp(
              al_sym("xor"),
              sexp(al_sym("shl"), al_sym("v"), int64_t{1}),
              sexp(al_sym("sar"), al_sym("v"), int64_t{63})
            )
          )
        )
      )
    )
  );
}

/// Bulk frameless non-overlapping ZigZag LEB128 array decoder (`ffi-read-zigzag-array`).
/// Source and destination buffers must not overlap (same contract as `ffi-memcpy` / `ffi-copy-at`).
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_leb128_read_array_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_zigzag_arr_core",
      sexp(
        sexp(al_sym("s"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("end"), al_sym("i64")),
        sexp(al_sym("dst"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64"))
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
              sexp(
                al_sym("fp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ffi_bmi2_flags"))
                )
              ),
              sexp(
                al_sym("bf"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bf"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("bf"),
                  sexp(al_sym("call"), "rt_ffi_bmi2_probe", int64_t{0})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{0}, al_sym("bf"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bf"), int64_t{1}),
              sexp(
                al_sym("tailcall"),
                "rt_ffi_leb128_dec_bmi2",
                al_sym("s"),
                al_sym("pos"),
                al_sym("end"),
                al_sym("dst"),
                al_sym("cnt")
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("progn")))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("p"), al_sym("i64"), al_sym("pos")),
          sexp(al_sym("d"), al_sym("i64"), al_sym("dst")),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("cnt")),
          sexp(al_sym("safe"), al_sym("i64"), sexp(al_sym("-"), al_sym("end"), int64_t{10}))
        ),
        sexp(
          al_sym("while"),
          sexp(
            al_sym("and"),
            sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
            sexp(al_sym("<="), al_sym("p"), al_sym("safe"))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("w"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("p"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), sexp(al_sym("and"), al_sym("w"), int64_t{128}), int64_t{0}),
              sexp(
                al_sym("let"),
                sexp(sexp(al_sym("b0"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{127}))),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("d")),
                  int64_t{0},
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("shr"), al_sym("b0"), int64_t{1}),
                    sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("b0"), int64_t{1}))
                  )
                ),
                sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("acc"), al_sym("i64"), sexp(al_sym("and"), al_sym("w"), int64_t{127})),
                  sexp(al_sym("rw"), al_sym("i64"), sexp(al_sym("shr"), al_sym("w"), int64_t{8})),
                  sexp(al_sym("sh"), al_sym("i64"), int64_t{7}),
                  sexp(al_sym("done"), al_sym("i64"), int64_t{0})
                ),
                sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<"), al_sym("sh"), int64_t{56}),
                    sexp(al_sym("=="), al_sym("done"), int64_t{0})
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(sexp(al_sym("b"), al_sym("i64"), sexp(al_sym("and"), al_sym("rw"), int64_t{255}))),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(
                        al_sym("or"),
                        al_sym("acc"),
                        sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("b"), int64_t{127}), al_sym("sh"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("b"), int64_t{128}),
                      sexp(al_sym("set!"), al_sym("done"), int64_t{1}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("set!"), al_sym("rw"), sexp(al_sym("shr"), al_sym("rw"), int64_t{8})),
                        sexp(al_sym("set!"), al_sym("sh"), sexp(al_sym("+"), al_sym("sh"), int64_t{7}))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("done"), int64_t{0}),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("b8"),
                        al_sym("i64"),
                        sexp(
                          al_sym("zext"),
                          al_sym("i64"),
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("p"))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(
                        al_sym("or"),
                        al_sym("acc"),
                        sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("b8"), int64_t{127}), int64_t{56})
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("b8"), int64_t{128}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("b9"),
                            al_sym("i64"),
                            sexp(
                              al_sym("zext"),
                              al_sym("i64"),
                              sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("p"))
                            )
                          )
                        ),
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("u>"), al_sym("b9"), int64_t{1}),
                          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
                        ),
                        sexp(
                          al_sym("set!"),
                          al_sym("acc"),
                          sexp(al_sym("or"), al_sym("acc"), sexp(al_sym("shl"), al_sym("b9"), int64_t{63}))
                        ),
                        sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("d")),
                  int64_t{0},
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("shr"), al_sym("acc"), int64_t{1}),
                    sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("acc"), int64_t{1}))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
          sexp(
            al_sym("if"),
            sexp(al_sym(">="), al_sym("p"), al_sym("end")),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("b0"),
                al_sym("i64"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("p"))
                )
              )
            ),
            sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("b0"), int64_t{128}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("d")),
                int64_t{0},
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("shr"), al_sym("b0"), int64_t{1}),
                  sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("b0"), int64_t{1}))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("acc"), al_sym("i64"), sexp(al_sym("and"), al_sym("b0"), int64_t{127})),
                  sexp(al_sym("sh"), al_sym("i64"), int64_t{7}),
                  sexp(al_sym("done"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("while"),
                  sexp(
                    al_sym("and"),
                    sexp(al_sym("<"), al_sym("sh"), int64_t{63}),
                    sexp(al_sym("=="), al_sym("done"), int64_t{0})
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">="), al_sym("p"), al_sym("end")),
                    sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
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
                          sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("p"))
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                    sexp(
                      al_sym("set!"),
                      al_sym("acc"),
                      sexp(
                        al_sym("or"),
                        al_sym("acc"),
                        sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("b"), int64_t{127}), al_sym("sh"))
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), sexp(al_sym("and"), al_sym("b"), int64_t{128}), int64_t{0}),
                      sexp(al_sym("set!"), al_sym("done"), int64_t{1}),
                      sexp(al_sym("set!"), al_sym("sh"), sexp(al_sym("+"), al_sym("sh"), int64_t{7}))
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("done"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym(">="), al_sym("p"), al_sym("end")),
                      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
                    ),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("b9"),
                          al_sym("i64"),
                          sexp(
                            al_sym("zext"),
                            al_sym("i64"),
                            sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("s")), al_sym("p"))
                          )
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>"), al_sym("b9"), int64_t{1}),
                        sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
                      ),
                      sexp(
                        al_sym("set!"),
                        al_sym("acc"),
                        sexp(al_sym("or"), al_sym("acc"), sexp(al_sym("shl"), al_sym("b9"), int64_t{63}))
                      ),
                      sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("d")),
                  int64_t{0},
                  sexp(
                    al_sym("xor"),
                    sexp(al_sym("shr"), al_sym("acc"), int64_t{1}),
                    sexp(al_sym("-"), int64_t{0}, sexp(al_sym("and"), al_sym("acc"), int64_t{1}))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("d"), sexp(al_sym("+"), al_sym("d"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_zigzag_arr_slow",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("ev"), al_sym("val")),
        sexp(al_sym("dv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("sv"))
          ),
          sexp(
            al_sym("pos"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("pv"))
          ),
          sexp(
            al_sym("end"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("ev"))
          ),
          sexp(
            al_sym("dst"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("dv"))
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("cv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("s"), int64_t{0}),
            sexp(al_sym("=="), al_sym("dst"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("pos"), al_sym("end")),
            sexp(al_sym("u>"), al_sym("end"), int64_t{268435456}),
            sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("cnt"), int64_t{33554432})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("s"), al_sym("end")),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
          sexp(
            al_sym("call"),
            "rt_ffi_ptr_add_raw",
            al_sym("dst"),
            sexp(al_sym("shl"), al_sym("cnt"), int64_t{3})
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_read_zigzag_arr_core",
          al_sym("s"),
          al_sym("pos"),
          al_sym("end"),
          al_sym("dst"),
          al_sym("cnt")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_zigzag_array",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("ev"), al_sym("val")),
        sexp(al_sym("dv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ev"))),
          sexp(al_sym("wd"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dv"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cv")))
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
                  sexp(al_sym("or"), al_sym("ws"), al_sym("wp")),
                  sexp(al_sym("or"), al_sym("we"), sexp(al_sym("or"), al_sym("wd"), al_sym("wc")))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("ws"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wd"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("we")),
            sexp(al_sym("u>"), al_sym("we"), int64_t{2147483648LL}),
            sexp(al_sym("u>"), al_sym("wc"), int64_t{268435456})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_read_zigzag_arr_slow",
            al_sym("sv"),
            al_sym("pv"),
            al_sym("ev"),
            al_sym("dv"),
            al_sym("cv")
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_read_zigzag_arr_core",
          sexp(al_sym("shr"), al_sym("ws"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("we"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wd"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wc"), int64_t{3})
        )
      )
    )
  );
}

/// Bulk frameless non-overlapping ZigZag LEB128 array encoder (`ffi-write-zigzag-array`).
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_leb128_write_array_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_write_zigzag_arr_core",
      sexp(
        sexp(al_sym("src"), al_sym("i64")),
        sexp(al_sym("cnt"), al_sym("i64")),
        sexp(al_sym("out"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("cap"), al_sym("i64"))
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
              sexp(
                al_sym("fp"),
                al_sym("ptr"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("val->i64"), sexp(al_sym("data"), "rt_d_ffi_bmi2_flags"))
                )
              ),
              sexp(
                al_sym("bf"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("fp"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bf"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("set!"),
                  al_sym("bf"),
                  sexp(al_sym("call"), "rt_ffi_bmi2_probe", int64_t{0})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("fp"), int64_t{0}, al_sym("bf"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("bf"), int64_t{1}),
              sexp(
                al_sym("tailcall"),
                "rt_ffi_leb128_enc_bmi2",
                al_sym("src"),
                al_sym("cnt"),
                al_sym("out"),
                al_sym("pos"),
                al_sym("cap")
              )
            )
          )
        ),
        sexp(al_sym("portable"), sexp(al_sym("progn")))
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("s"), al_sym("i64"), al_sym("src")),
          sexp(al_sym("rem"), al_sym("i64"), al_sym("cnt")),
          sexp(al_sym("p"), al_sym("i64"), al_sym("pos"))
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("sv"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("s")), int64_t{0})
              ),
              sexp(
                al_sym("u"),
                al_sym("i64"),
                sexp(
                  al_sym("xor"),
                  sexp(al_sym("shl"), al_sym("sv"), int64_t{1}),
                  sexp(al_sym("sar"), al_sym("sv"), int64_t{63})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("<"), al_sym("p"), al_sym("cap")),
                sexp(al_sym("u<"), al_sym("u"), int64_t{128})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i8"),
                  sexp(al_sym("i64->ptr"), al_sym("out")),
                  al_sym("p"),
                  sexp(al_sym("trunc"), al_sym("i8"), al_sym("u"))
                ),
                sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">="), sexp(al_sym("-"), al_sym("cap"), al_sym("p")), int64_t{10}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u>="), al_sym("u"), int64_t{128}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("out")),
                      al_sym("p"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(al_sym("or"), sexp(al_sym("and"), al_sym("u"), int64_t{127}), int64_t{128})
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                    sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("shr"), al_sym("u"), int64_t{7}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("out")),
                    al_sym("p"),
                    sexp(al_sym("trunc"), al_sym("i8"), al_sym("u"))
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(true, al_sym("i64"), al_sym("u")),
                    sexp(al_sym("need"), al_sym("i64"), int64_t{1})
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u>="), true, int64_t{128}),
                    sexp(al_sym("set!"), true, sexp(al_sym("shr"), true, int64_t{7})),
                    sexp(al_sym("set!"), al_sym("need"), sexp(al_sym("+"), al_sym("need"), int64_t{1}))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym(">"), sexp(al_sym("+"), al_sym("p"), al_sym("need")), al_sym("cap")),
                    sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
                  ),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("u>="), al_sym("u"), int64_t{128}),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      sexp(al_sym("i64->ptr"), al_sym("out")),
                      al_sym("p"),
                      sexp(
                        al_sym("trunc"),
                        al_sym("i8"),
                        sexp(al_sym("or"), sexp(al_sym("and"), al_sym("u"), int64_t{127}), int64_t{128})
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1})),
                    sexp(al_sym("set!"), al_sym("u"), sexp(al_sym("shr"), al_sym("u"), int64_t{7}))
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    sexp(al_sym("i64->ptr"), al_sym("out")),
                    al_sym("p"),
                    sexp(al_sym("trunc"), al_sym("i8"), al_sym("u"))
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("+"), al_sym("p"), int64_t{1}))
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("s"), sexp(al_sym("+"), al_sym("s"), int64_t{8})),
          sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{1}))
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("p"), int64_t{3}))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_zigzag_arr_slow",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("capv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("s"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("sv"))
          ),
          sexp(
            al_sym("cnt"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("cv"))
          ),
          sexp(
            al_sym("out"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ov"))
          ),
          sexp(
            al_sym("pos"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("pv"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("capv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("=="), al_sym("s"), int64_t{0}),
            sexp(al_sym("=="), al_sym("out"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("cnt"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("cnt"), int64_t{33554432}),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("pos"), al_sym("cap")),
            sexp(al_sym("u>"), al_sym("cap"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">"), al_sym("cnt"), int64_t{0}),
          sexp(
            al_sym("call"),
            "rt_ffi_ptr_add_raw",
            al_sym("s"),
            sexp(al_sym("shl"), al_sym("cnt"), int64_t{3})
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("out"), al_sym("cap")),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_write_zigzag_arr_core",
          al_sym("s"),
          al_sym("cnt"),
          al_sym("out"),
          al_sym("pos"),
          al_sym("cap")
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_zigzag_array",
      sexp(
        sexp(al_sym("sv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val")),
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("capv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wcap"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("capv")))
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
                  sexp(al_sym("or"), al_sym("ws"), al_sym("wc")),
                  sexp(al_sym("or"), al_sym("wo"), sexp(al_sym("or"), al_sym("wp"), al_sym("wcap")))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("ws"), int64_t{0}),
            sexp(al_sym("<="), al_sym("wo"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("wc"), int64_t{268435456}),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("wcap")),
            sexp(al_sym("u>"), al_sym("wcap"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_zigzag_arr_slow",
            al_sym("sv"),
            al_sym("cv"),
            al_sym("ov"),
            al_sym("pv"),
            al_sym("capv")
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_write_zigzag_arr_core",
          sexp(al_sym("shr"), al_sym("ws"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wc"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wcap"), int64_t{3})
        )
      )
    )
  );
}

/// Zero-division SWAR8 decimal i64 formatter writing signed 64-bit ASCII digits into foreign memory (`ffi-write-i64-dec`).
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_write_i64_dec_routines() {
  return al_list(
    al_list(
      al_sym("routine"),
      "rt_ffi_write_i64_dec_core",
      sexp(
        sexp(al_sym("out"), al_sym("i64")),
        sexp(al_sym("pos"), al_sym("i64")),
        sexp(al_sym("cap"), al_sym("i64")),
        sexp(al_sym("v"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      al_list(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("neg"),
            al_sym("i64"),
            sexp(al_sym("if"), sexp(al_sym("<"), al_sym("v"), int64_t{0}), int64_t{1}, int64_t{0})
          ),
          sexp(
            al_sym("m"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("v"), int64_t{0}),
              sexp(al_sym("-"), int64_t{0}, al_sym("v")),
              al_sym("v")
            )
          )
        ),
        al_list(
          al_sym("if"),
          sexp(al_sym("u<"), al_sym("m"), int64_t{100000000}),
          al_list(
            al_sym("let*"),
            al_list(
              al_list(al_sym("d"), al_sym("i64"), xa_air_rt_w1n_dlen8(al_sym("m"))),
              sexp(al_sym("need"), al_sym("i64"), sexp(al_sym("+"), al_sym("d"), al_sym("neg")))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">"), sexp(al_sym("+"), al_sym("pos"), al_sym("need")), al_sym("cap")),
              sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
            ),
            al_list(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("p"),
                  al_sym("ptr"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("out"), al_sym("pos")))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("p"),
                    int64_t{0},
                    sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                  ),
                  sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{1}))
                )
              ),
              xa_air_rt_w1n_put_d8(al_sym("p"), al_sym("m"), al_sym("d")),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("fix-word"),
                  sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), al_sym("need")), int64_t{3})
                )
              )
            )
          ),
          al_list(
            al_sym("if"),
            sexp(al_sym("u<"), al_sym("m"), int64_t{10000000000000000LL}),
            al_list(
              al_sym("let*"),
              al_list(
                sexp(
                  al_sym("hi"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("m"), int64_t{-6067343680855748867LL}),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("m"), sexp(al_sym("*"), al_sym("hi"), int64_t{100000000}))
                ),
                al_list(al_sym("hd"), al_sym("i64"), xa_air_rt_w1n_dlen8(al_sym("hi"))),
                sexp(
                  al_sym("need"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("hd"), int64_t{8}), al_sym("neg"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), sexp(al_sym("+"), al_sym("pos"), al_sym("need")), al_sym("cap")),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
              ),
              al_list(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("out"), al_sym("pos")))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("p"),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{1}))
                  )
                ),
                xa_air_rt_w1n_put_d8(al_sym("p"), al_sym("hi"), al_sym("hd")),
                al_list(
                  al_sym("let*"),
                  xa_air_rt_w1n_swar8_binds(al_sym("lo"), al_sym("dw_lo")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), al_sym("hd"), al_sym("dw_lo"))
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), al_sym("need")), int64_t{3})
                  )
                )
              )
            ),
            al_list(
              al_sym("let*"),
              al_list(
                sexp(
                  al_sym("q1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("m"), int64_t{-6067343680855748867LL}),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("lo"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("m"), sexp(al_sym("*"), al_sym("q1"), int64_t{100000000}))
                ),
                sexp(
                  al_sym("top"),
                  al_sym("i64"),
                  sexp(
                    al_sym("shr"),
                    sexp(al_sym("umulh"), al_sym("q1"), int64_t{-6067343680855748867LL}),
                    int64_t{26}
                  )
                ),
                sexp(
                  al_sym("mid"),
                  al_sym("i64"),
                  sexp(al_sym("-"), al_sym("q1"), sexp(al_sym("*"), al_sym("top"), int64_t{100000000}))
                ),
                sexp(
                  al_sym("td"),
                  al_sym("i64"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<"), al_sym("top"), int64_t{100}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("top"), int64_t{10}),
                      int64_t{1},
                      int64_t{2}
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u<"), al_sym("top"), int64_t{1000}),
                      int64_t{3},
                      int64_t{4}
                    )
                  )
                ),
                sexp(
                  al_sym("need"),
                  al_sym("i64"),
                  sexp(al_sym("+"), sexp(al_sym("+"), al_sym("td"), int64_t{16}), al_sym("neg"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym(">"), sexp(al_sym("+"), al_sym("pos"), al_sym("need")), al_sym("cap")),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{-8}))
              ),
              al_list(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("p"),
                    al_sym("ptr"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("out"), al_sym("pos")))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("neg"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(
                      al_sym("store"),
                      al_sym("i8"),
                      al_sym("p"),
                      int64_t{0},
                      sexp(al_sym("trunc"), al_sym("i8"), int64_t{45})
                    ),
                    sexp(al_sym("set!"), al_sym("p"), sexp(al_sym("ptr+"), al_sym("p"), int64_t{1}))
                  )
                ),
                xa_air_rt_w1n_put_d8(al_sym("p"), al_sym("top"), al_sym("td")),
                al_list(
                  al_sym("let*"),
                  xa_air_rt_w1n_swar8_binds(al_sym("mid"), al_sym("dw_mid")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("p"), al_sym("td"), al_sym("dw_mid"))
                ),
                al_list(
                  al_sym("let*"),
                  xa_air_rt_w1n_swar8_binds(al_sym("lo"), al_sym("dw_lo")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("p"),
                    sexp(al_sym("+"), al_sym("td"), int64_t{8}),
                    al_sym("dw_lo")
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(al_sym("shl"), sexp(al_sym("+"), al_sym("pos"), al_sym("need")), int64_t{3})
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
      "rt_ffi_write_i64_dec_slow",
      sexp(
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val")),
        sexp(al_sym("vv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("out"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("ov"))
          ),
          sexp(
            al_sym("pos"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("pv"))
          ),
          sexp(
            al_sym("cap"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("cv"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("out"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("pos"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("pos"), al_sym("cap")),
            sexp(al_sym("u>"), al_sym("cap"), int64_t{268435456})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_oob")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("out"), al_sym("cap")),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("v"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("vv"))
            )
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_i64_dec_core",
            al_sym("out"),
            al_sym("pos"),
            al_sym("cap"),
            al_sym("v")
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_i64_dec",
      sexp(
        sexp(al_sym("ov"), al_sym("val")),
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("cv"), al_sym("val")),
        sexp(al_sym("vv"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ov"))),
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wc"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("cv"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("vv")))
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
                  sexp(al_sym("or"), al_sym("wo"), al_sym("wp")),
                  sexp(al_sym("or"), al_sym("wc"), al_sym("wv"))
                ),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym("<="), al_sym("wo"), int64_t{0}),
            sexp(al_sym("u>"), al_sym("wp"), al_sym("wc")),
            sexp(al_sym("u>"), al_sym("wc"), int64_t{2147483648LL})
          ),
          sexp(
            al_sym("tailcall"),
            "rt_ffi_write_i64_dec_slow",
            al_sym("ov"),
            al_sym("pv"),
            al_sym("cv"),
            al_sym("vv")
          )
        ),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_write_i64_dec_core",
          sexp(al_sym("shr"), al_sym("wo"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
          sexp(al_sym("shr"), al_sym("wc"), int64_t{3}),
          sexp(al_sym("sar"), al_sym("wv"), int64_t{3})
        )
      )
    )
  );
}

/// Builtins (ffi-read/write-f32, ffi-read/write-u32-be, ffi-read/write-u64-be): IEEE-754 binary32 & big-endian scalar FFI.
// local
[[nodiscard]] AlVal xa_air_rt_pal_ffi_be_f32_routines() {
  return sexp(
    sexp(
      al_sym("routine"),
      "rt_ffi_read_f32",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("tailcall"),
                "rt_f64_box",
                sexp(
                  al_sym("f32->f64"),
                  sexp(
                    al_sym("load"),
                    al_sym("f32"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                    int64_t{0}
                  )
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
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{4}),
        sexp(
          al_sym("tailcall"),
          "rt_f64_box",
          sexp(
            al_sym("f32->f64"),
            sexp(
              al_sym("load"),
              al_sym("f32"),
              sexp(al_sym("i64->ptr"), al_sym("addr")),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_f32",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("bits"),
                    al_sym("i32"),
                    sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("v"))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                  int64_t{0},
                  al_sym("bits")
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{4}),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("bits"),
              al_sym("i32"),
              sexp(al_sym("call"), "rt_w1d_val_to_f32_bits", al_sym("v"))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i32"),
            sexp(al_sym("i64->ptr"), al_sym("addr")),
            int64_t{0},
            al_sym("bits")
          ),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_u32_be",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("ret"),
                sexp(
                  al_sym("i64->val"),
                  sexp(
                    al_sym("shl"),
                    sexp(
                      al_sym("zext"),
                      al_sym("i64"),
                      sexp(
                        al_sym("bswap32"),
                        sexp(
                          al_sym("load"),
                          al_sym("i32"),
                          sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                          int64_t{0}
                        )
                      )
                    ),
                    int64_t{3}
                  )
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
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{4}),
        sexp(
          al_sym("ret"),
          sexp(
            al_sym("i64->val"),
            sexp(
              al_sym("shl"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(
                  al_sym("bswap32"),
                  sexp(
                    al_sym("load"),
                    al_sym("i32"),
                    sexp(al_sym("i64->ptr"), al_sym("addr")),
                    int64_t{0}
                  )
                )
              ),
              int64_t{3}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_u32_be",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), al_sym("wv")),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo"))),
              sexp(al_sym("iv"), al_sym("i64"), sexp(al_sym("sar"), al_sym("wv"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                ),
                sexp(al_sym("u<="), al_sym("iv"), int64_t{4294967295LL})
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                  int64_t{0},
                  sexp(al_sym("bswap32"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("iv")))
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          ),
          sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("call"), "rt_ffi_val_to_u32", al_sym("v")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{4}),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(al_sym("i64->ptr"), al_sym("addr")),
          int64_t{0},
          sexp(al_sym("bswap32"), sexp(al_sym("trunc"), al_sym("i32"), al_sym("x")))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_read_u64_be",
      sexp(sexp(al_sym("pv"), al_sym("val")), sexp(al_sym("offv"), al_sym("val"))),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("x"),
                    al_sym("i64"),
                    sexp(
                      al_sym("bswap64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                        int64_t{0}
                      )
                    )
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("u<"), al_sym("x"), int64_t{1152921504606846976LL}),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("i64->val"), sexp(al_sym("shl"), al_sym("x"), int64_t{3}))
                  )
                ),
                sexp(al_sym("tailcall"), "rt_u64_to_val", al_sym("x"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{8}),
        sexp(
          al_sym("tailcall"),
          "rt_ffi_u64_to_val",
          sexp(
            al_sym("bswap64"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("addr")),
              int64_t{0}
            )
          )
        )
      )
    ),
    sexp(
      al_sym("routine"),
      "rt_ffi_write_u64_be",
      sexp(
        sexp(al_sym("pv"), al_sym("val")),
        sexp(al_sym("offv"), al_sym("val")),
        sexp(al_sym("v"), al_sym("val"))
      ),
      al_sym("->"),
      sexp(al_sym("val")),
      sexp(al_sym("attrs"), al_sym("noguard")),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
        sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
          sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv"))),
          sexp(al_sym("wv"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("v")))
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(
              al_sym("=="),
              sexp(
                al_sym("and"),
                sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), al_sym("wv")),
                int64_t{7}
              ),
              int64_t{0}
            ),
            sexp(al_sym(">"), al_sym("wp"), int64_t{0}),
            sexp(al_sym(">="), al_sym("wv"), int64_t{0})
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("sum"), al_sym("i64"), sexp(al_sym("+"), al_sym("wp"), al_sym("wo")))),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">"), al_sym("sum"), int64_t{0}),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">="), al_sym("wo"), int64_t{0}),
                  sexp(al_sym(">="), al_sym("sum"), al_sym("wp")),
                  sexp(al_sym("<="), al_sym("sum"), al_sym("wp"))
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("sar"), al_sym("sum"), int64_t{3})),
                  int64_t{0},
                  sexp(al_sym("bswap64"), sexp(al_sym("shr"), al_sym("wv"), int64_t{3}))
                ),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("p"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("pv"))
          ),
          sexp(
            al_sym("off"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_val_to_i64", al_sym("offv"))
          ),
          sexp(
            al_sym("addr"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("p"), al_sym("off"))
          ),
          sexp(al_sym("x"), al_sym("i64"), sexp(al_sym("call"), "rt_ffi_val_to_u64", al_sym("v")))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("addr"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_ffi_trap_msg", sexp(al_sym("data"), "rt_d_ffi_null_ptr")),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(al_sym("call"), "rt_ffi_ptr_add_raw", al_sym("addr"), int64_t{8}),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("addr")),
          int64_t{0},
          sexp(al_sym("bswap64"), al_sym("x"))
        ),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    )
  );
}

/// Scan routines for foreign-memory JSON parsing, copy-at, memeq, and LEB128/ZigZag codecs.
[[nodiscard]] AlVal xa_air_rt_pal_ffi_scan_routines() {
  return xa_append_fast(
    sexp(
      sexp(
        al_sym("routine"),
        "rt_ffi_memcpy_raw",
        sexp(
          sexp(al_sym("d"), al_sym("i64")),
          sexp(al_sym("s"), al_sym("i64")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("n"), int64_t{64}),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(al_sym("dp"), al_sym("i64"), al_sym("d")),
                  sexp(al_sym("sp"), al_sym("i64"), al_sym("s")),
                  sexp(al_sym("rem"), al_sym("i64"), al_sym("n"))
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("u>="), al_sym("rem"), int64_t{64}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(al_sym("sv"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("sp"))),
                      sexp(al_sym("dv"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("dp"))),
                      sexp(
                        al_sym("v0"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sv"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("v1"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sv"),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("v2"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sv"),
                          int64_t{32}
                        )
                      ),
                      sexp(
                        al_sym("v3"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sv"),
                          int64_t{48}
                        )
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dv"),
                      int64_t{0},
                      al_sym("v0")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dv"),
                      int64_t{16},
                      al_sym("v1")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dv"),
                      int64_t{32},
                      al_sym("v2")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dv"),
                      int64_t{48},
                      al_sym("v3")
                    ),
                    sexp(al_sym("set!"), al_sym("sp"), sexp(al_sym("+"), al_sym("sp"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("dp"), sexp(al_sym("+"), al_sym("dp"), int64_t{64})),
                    sexp(al_sym("set!"), al_sym("rem"), sexp(al_sym("-"), al_sym("rem"), int64_t{64}))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("rem"), int64_t{0}),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("sv"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("+"), al_sym("s"), al_sym("n")), int64_t{64})
                        )
                      ),
                      sexp(
                        al_sym("dv"),
                        al_sym("ptr"),
                        sexp(
                          al_sym("i64->ptr"),
                          sexp(al_sym("-"), sexp(al_sym("+"), al_sym("d"), al_sym("n")), int64_t{64})
                        )
                      ),
                      sexp(
                        al_sym("v0"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sv"),
                          int64_t{0}
                        )
                      ),
                      sexp(
                        al_sym("v1"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sv"),
                          int64_t{16}
                        )
                      ),
                      sexp(
                        al_sym("v2"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sv"),
                          int64_t{32}
                        )
                      ),
                      sexp(
                        al_sym("v3"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          al_sym("sv"),
                          int64_t{48}
                        )
                      )
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dv"),
                      int64_t{0},
                      al_sym("v0")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dv"),
                      int64_t{16},
                      al_sym("v1")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dv"),
                      int64_t{32},
                      al_sym("v2")
                    ),
                    sexp(
                      al_sym("vstore"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("dv"),
                      int64_t{48},
                      al_sym("v3")
                    )
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("d")),
                  sexp(al_sym("i64->ptr"), al_sym("s")),
                  al_sym("n")
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<="), al_sym("n"), int64_t{0}),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
            sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s")))
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("n"), int64_t{8}),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>="), al_sym("n"), int64_t{4}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("a0"),
                    al_sym("i32"),
                    sexp(al_sym("load"), al_sym("i32"), al_sym("sp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("a1"),
                    al_sym("i32"),
                    sexp(
                      al_sym("load"),
                      al_sym("i32"),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{4})
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("i32"), al_sym("dp"), int64_t{0}, al_sym("a0")),
                sexp(
                  al_sym("store"),
                  al_sym("i32"),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{4}),
                  al_sym("a1")
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>="), al_sym("n"), int64_t{2}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("a0"),
                      al_sym("i16"),
                      sexp(al_sym("load"), al_sym("i16"), al_sym("sp"), int64_t{0})
                    ),
                    sexp(
                      al_sym("a1"),
                      al_sym("i16"),
                      sexp(
                        al_sym("load"),
                        al_sym("i16"),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("n"), int64_t{2})
                      )
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i16"), al_sym("dp"), int64_t{0}, al_sym("a0")),
                  sexp(
                    al_sym("store"),
                    al_sym("i16"),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{2}),
                    al_sym("a1")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("store"),
                    al_sym("i8"),
                    al_sym("dp"),
                    int64_t{0},
                    sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{0})
                  ),
                  sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{8}))
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("n"), int64_t{16}),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("b0"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
                ),
                sexp(
                  al_sym("b1"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    al_sym("sp"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{8})
                  )
                )
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("b0")),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("dp"),
                sexp(al_sym("-"), al_sym("n"), int64_t{8}),
                al_sym("b1")
              ),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("u<="), al_sym("n"), int64_t{32}),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("v0"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("v1"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("n"), int64_t{16})
                      )
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{0},
                    al_sym("v0")
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{16}),
                    al_sym("v1")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                  )
                )
              ),
              sexp(
                al_sym("aarch64"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("v0"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        int64_t{0}
                      )
                    ),
                    sexp(
                      al_sym("v1"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      sexp(
                        al_sym("vload"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("n"), int64_t{16})
                      )
                    )
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    int64_t{0},
                    al_sym("v0")
                  ),
                  sexp(
                    al_sym("vstore"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{16}),
                    al_sym("v1")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                  )
                )
              ),
              sexp(
                al_sym("portable"),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("q0"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
                    ),
                    sexp(
                      al_sym("q1"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                    ),
                    sexp(
                      al_sym("q2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("n"), int64_t{16})
                      )
                    ),
                    sexp(
                      al_sym("q3"),
                      al_sym("i64"),
                      sexp(
                        al_sym("load"),
                        al_sym("i64"),
                        al_sym("sp"),
                        sexp(al_sym("-"), al_sym("n"), int64_t{8})
                      )
                    )
                  ),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("q0")),
                  sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("q1")),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{16}),
                    al_sym("q2")
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    al_sym("dp"),
                    sexp(al_sym("-"), al_sym("n"), int64_t{8}),
                    al_sym("q3")
                  ),
                  sexp(
                    al_sym("ret"),
                    sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                  )
                )
              )
            )
          ),
          sexp(
            al_sym("impl"),
            sexp(
              al_sym("x86-64"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v0"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("v1"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("v2"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("v3"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{16})
                    )
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  int64_t{0},
                  al_sym("v0")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  int64_t{16},
                  al_sym("v1")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{32}),
                  al_sym("v2")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{16}),
                  al_sym("v3")
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("aarch64"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("v0"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{0}
                    )
                  ),
                  sexp(
                    al_sym("v1"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      int64_t{16}
                    )
                  ),
                  sexp(
                    al_sym("v2"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("v3"),
                    sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                    sexp(
                      al_sym("vload"),
                      sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{16})
                    )
                  )
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  int64_t{0},
                  al_sym("v0")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  int64_t{16},
                  al_sym("v1")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{32}),
                  al_sym("v2")
                ),
                sexp(
                  al_sym("vstore"),
                  sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{16}),
                  al_sym("v3")
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("portable"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("q0"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
                  ),
                  sexp(
                    al_sym("q1"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{8})
                  ),
                  sexp(
                    al_sym("q2"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{16})
                  ),
                  sexp(
                    al_sym("q3"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{24})
                  ),
                  sexp(
                    al_sym("q4"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{32})
                    )
                  ),
                  sexp(
                    al_sym("q5"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{24})
                    )
                  ),
                  sexp(
                    al_sym("q6"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{16})
                    )
                  ),
                  sexp(
                    al_sym("q7"),
                    al_sym("i64"),
                    sexp(
                      al_sym("load"),
                      al_sym("i64"),
                      al_sym("sp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{8})
                    )
                  )
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("q0")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{8}, al_sym("q1")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{16}, al_sym("q2")),
                sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{24}, al_sym("q3")),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{32}),
                  al_sym("q4")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{24}),
                  al_sym("q5")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{16}),
                  al_sym("q6")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("dp"),
                  sexp(al_sym("-"), al_sym("n"), int64_t{8}),
                  al_sym("q7")
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                )
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_ffi_find_json_special",
        sexp(
          sexp(al_sym("pv"), al_sym("val")),
          sexp(al_sym("sv"), al_sym("val")),
          sexp(al_sym("ev"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
            sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ev")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wp"), al_sym("ws")), al_sym("we")),
                  int64_t{7}
                ),
                int64_t{0}
              ),
              sexp(al_sym("<="), al_sym("wp"), int64_t{0}),
              sexp(al_sym("<"), al_sym("ws"), int64_t{0}),
              sexp(al_sym("<"), al_sym("we"), al_sym("ws")),
              sexp(al_sym("u>"), al_sym("we"), int64_t{2147483648LL})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_ffi_scan_slow",
              al_sym("pv"),
              al_sym("sv"),
              al_sym("ev"),
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("shr"), al_sym("wp"), int64_t{3})),
              sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ws"), int64_t{3})),
              sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("shr"), al_sym("we"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("lo"), al_sym("hi")),
              sexp(al_sym("ret"), al_sym("ev"))
            ),
            sexp(
              al_sym("impl"),
              sexp(
                al_sym("x86-64"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<="), sexp(al_sym("+"), al_sym("lo"), int64_t{16}), al_sym("hi")),
                  sexp(
                    al_sym("let*"),
                    sexp(
                      sexp(
                        al_sym("w"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(
                          al_sym("vload"),
                          sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                          sexp(al_sym("i64->ptr"), al_sym("p")),
                          al_sym("lo")
                        )
                      ),
                      sexp(
                        al_sym("v32"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{32})
                      ),
                      sexp(
                        al_sym("qv"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{34})
                      ),
                      sexp(
                        al_sym("sv2"),
                        sexp(al_sym("vec"), al_sym("i8"), int64_t{16}),
                        sexp(al_sym("vbcast"), sexp(al_sym("vec"), al_sym("i8"), int64_t{16}), int64_t{92})
                      ),
                      sexp(
                        al_sym("hit"),
                        al_sym("i64"),
                        sexp(
                          al_sym("vmask"),
                          sexp(
                            al_sym("vor"),
                            sexp(al_sym("vgt"), al_sym("v32"), al_sym("w")),
                            sexp(
                              al_sym("vor"),
                              sexp(al_sym("veq"), al_sym("w"), al_sym("qv")),
                              sexp(al_sym("veq"), al_sym("w"), al_sym("sv2"))
                            )
                          )
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("!="), al_sym("hit"), int64_t{0}),
                      sexp(
                        al_sym("ret"),
                        sexp(
                          al_sym("fix-word"),
                          sexp(
                            al_sym("shl"),
                            sexp(al_sym("+"), al_sym("lo"), sexp(al_sym("ctz"), al_sym("hit"))),
                            int64_t{3}
                          )
                        )
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("lo"), sexp(al_sym("+"), al_sym("lo"), int64_t{16})),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("=="), al_sym("lo"), al_sym("hi")),
                      sexp(al_sym("ret"), al_sym("ev"))
                    )
                  )
                ),
                sexp(al_sym("tailcall"), "rt_w1d_json_special", al_sym("p"), al_sym("lo"), al_sym("hi"))
              ),
              sexp(
                al_sym("portable"),
                sexp(al_sym("tailcall"), "rt_w1d_json_special", al_sym("p"), al_sym("lo"), al_sym("hi"))
              )
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_ffi_skip_json_ws",
        sexp(
          sexp(al_sym("pv"), al_sym("val")),
          sexp(al_sym("sv"), al_sym("val")),
          sexp(al_sym("ev"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
            sexp(al_sym("ws"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sv"))),
            sexp(al_sym("we"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("ev")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("or"), sexp(al_sym("or"), al_sym("wp"), al_sym("ws")), al_sym("we")),
                  int64_t{7}
                ),
                int64_t{0}
              ),
              sexp(al_sym("<="), al_sym("wp"), int64_t{0}),
              sexp(al_sym("<"), al_sym("ws"), int64_t{0}),
              sexp(al_sym("<"), al_sym("we"), al_sym("ws")),
              sexp(al_sym("u>"), al_sym("we"), int64_t{2147483648LL})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_ffi_scan_slow",
              al_sym("pv"),
              al_sym("sv"),
              al_sym("ev"),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("shr"), al_sym("wp"), int64_t{3})),
              sexp(al_sym("lo"), al_sym("i64"), sexp(al_sym("shr"), al_sym("ws"), int64_t{3})),
              sexp(al_sym("hi"), al_sym("i64"), sexp(al_sym("shr"), al_sym("we"), int64_t{3}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("lo"), al_sym("hi")),
              sexp(al_sym("ret"), al_sym("sv"))
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym(">"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i8"), sexp(al_sym("i64->ptr"), al_sym("p")), al_sym("lo"))
                ),
                int64_t{32}
              ),
              sexp(al_sym("ret"), al_sym("sv"))
            ),
            sexp(al_sym("tailcall"), "rt_w1d_skip_ws_rest", al_sym("p"), al_sym("lo"), al_sym("hi"))
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_ffi_span_eq",
        sexp(
          sexp(al_sym("pv"), al_sym("val")),
          sexp(al_sym("offv"), al_sym("val")),
          sexp(al_sym("litv"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("pv"))),
            sexp(al_sym("wo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("offv"))),
            sexp(al_sym("wl"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("litv")))
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), sexp(al_sym("and"), al_sym("wl"), int64_t{7}), int64_t{2}),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("or"), al_sym("wp"), al_sym("wo")), int64_t{7}),
                int64_t{0}
              ),
              sexp(al_sym("<="), al_sym("wp"), int64_t{0}),
              sexp(al_sym("<"), al_sym("wo"), int64_t{0})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_ffi_span_eq_slow",
              al_sym("pv"),
              al_sym("offv"),
              al_sym("litv")
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("lobj"), al_sym("i64"), sexp(al_sym("-"), al_sym("wl"), int64_t{2})),
              sexp(
                al_sym("n"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("lobj")),
                  int64_t{8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("u>"), al_sym("n"), int64_t{268435456}),
              sexp(
                al_sym("tailcall"),
                "rt_ffi_span_eq_slow",
                al_sym("pv"),
                al_sym("offv"),
                al_sym("litv")
              )
            ),
            sexp(
              al_sym("tailcall"),
              "rt_w1d_eq_bytes_val",
              sexp(
                al_sym("+"),
                sexp(al_sym("shr"), al_sym("wp"), int64_t{3}),
                sexp(al_sym("shr"), al_sym("wo"), int64_t{3})
              ),
              al_sym("n"),
              sexp(al_sym("+"), al_sym("lobj"), int64_t{16}),
              al_sym("n")
            )
          )
        )
      ),
      sexp(
        al_sym("routine"),
        "rt_ffi_copy_at",
        sexp(
          sexp(al_sym("dpv"), al_sym("val")),
          sexp(al_sym("dov"), al_sym("val")),
          sexp(al_sym("spv"), al_sym("val")),
          sexp(al_sym("sov"), al_sym("val")),
          sexp(al_sym("nv"), al_sym("val"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs"), al_sym("noguard")),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), sexp(al_sym("tc-load"), al_sym("sandbox")), int64_t{2}),
          sexp(al_sym("tailcall"), "rt_ffi_sb_cap_val")
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(al_sym("wdp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dpv"))),
            sexp(al_sym("wdo"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("dov"))),
            sexp(al_sym("wsp"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("spv"))),
            sexp(al_sym("wso"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("sov"))),
            sexp(al_sym("wn"), al_sym("i64"), sexp(al_sym("val->i64"), al_sym("nv")))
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
                      sexp(al_sym("or"), al_sym("wdp"), al_sym("wdo")),
                      sexp(al_sym("or"), al_sym("wsp"), al_sym("wso"))
                    ),
                    al_sym("wn")
                  ),
                  int64_t{7}
                ),
                int64_t{0}
              ),
              sexp(
                al_sym("<"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("or"), sexp(al_sym("-"), al_sym("wdp"), int64_t{8}), al_sym("wdp")),
                  sexp(al_sym("or"), sexp(al_sym("-"), al_sym("wsp"), int64_t{8}), al_sym("wsp"))
                ),
                int64_t{0}
              ),
              sexp(al_sym("u>"), al_sym("wn"), int64_t{2147483648LL})
            ),
            sexp(
              al_sym("tailcall"),
              "rt_ffi_copy_at_slow",
              al_sym("dpv"),
              al_sym("dov"),
              al_sym("spv"),
              al_sym("sov"),
              al_sym("nv")
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("d"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shr"), al_sym("wdp"), int64_t{3}),
                  sexp(al_sym("sar"), al_sym("wdo"), int64_t{3})
                )
              ),
              sexp(
                al_sym("s"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("shr"), al_sym("wsp"), int64_t{3}),
                  sexp(al_sym("sar"), al_sym("wso"), int64_t{3})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("<="), al_sym("d"), int64_t{0}),
                sexp(al_sym("<="), al_sym("s"), int64_t{0})
              ),
              sexp(
                al_sym("tailcall"),
                "rt_ffi_copy_at_slow",
                al_sym("dpv"),
                al_sym("dov"),
                al_sym("spv"),
                al_sym("sov"),
                al_sym("nv")
              )
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("n"), al_sym("i64"), sexp(al_sym("shr"), al_sym("wn"), int64_t{3}))),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("n"), int64_t{0}),
                sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("u<="), al_sym("n"), int64_t{16}),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("dp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("d"))),
                    sexp(al_sym("sp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("s")))
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("u<="), al_sym("n"), int64_t{8}),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("u>="), al_sym("n"), int64_t{4}),
                      sexp(
                        al_sym("let"),
                        sexp(
                          sexp(
                            al_sym("a0"),
                            al_sym("i32"),
                            sexp(al_sym("load"), al_sym("i32"), al_sym("sp"), int64_t{0})
                          ),
                          sexp(
                            al_sym("a1"),
                            al_sym("i32"),
                            sexp(
                              al_sym("load"),
                              al_sym("i32"),
                              al_sym("sp"),
                              sexp(al_sym("-"), al_sym("n"), int64_t{4})
                            )
                          )
                        ),
                        sexp(al_sym("store"), al_sym("i32"), al_sym("dp"), int64_t{0}, al_sym("a0")),
                        sexp(
                          al_sym("store"),
                          al_sym("i32"),
                          al_sym("dp"),
                          sexp(al_sym("-"), al_sym("n"), int64_t{4}),
                          al_sym("a1")
                        ),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("u>="), al_sym("n"), int64_t{2}),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("a0"),
                              al_sym("i16"),
                              sexp(al_sym("load"), al_sym("i16"), al_sym("sp"), int64_t{0})
                            ),
                            sexp(
                              al_sym("a1"),
                              al_sym("i16"),
                              sexp(
                                al_sym("load"),
                                al_sym("i16"),
                                al_sym("sp"),
                                sexp(al_sym("-"), al_sym("n"), int64_t{2})
                              )
                            )
                          ),
                          sexp(al_sym("store"), al_sym("i16"), al_sym("dp"), int64_t{0}, al_sym("a0")),
                          sexp(
                            al_sym("store"),
                            al_sym("i16"),
                            al_sym("dp"),
                            sexp(al_sym("-"), al_sym("n"), int64_t{2}),
                            al_sym("a1")
                          ),
                          sexp(
                            al_sym("ret"),
                            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                          )
                        ),
                        sexp(
                          al_sym("progn"),
                          sexp(
                            al_sym("store"),
                            al_sym("i8"),
                            al_sym("dp"),
                            int64_t{0},
                            sexp(al_sym("load"), al_sym("i8"), al_sym("sp"), int64_t{0})
                          ),
                          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{8}))
                        )
                      )
                    )
                  ),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("b0"),
                        al_sym("i64"),
                        sexp(al_sym("load"), al_sym("i64"), al_sym("sp"), int64_t{0})
                      ),
                      sexp(
                        al_sym("b1"),
                        al_sym("i64"),
                        sexp(
                          al_sym("load"),
                          al_sym("i64"),
                          al_sym("sp"),
                          sexp(al_sym("-"), al_sym("n"), int64_t{8})
                        )
                      )
                    ),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("dp"), int64_t{0}, al_sym("b0")),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("dp"),
                      sexp(al_sym("-"), al_sym("n"), int64_t{8}),
                      al_sym("b1")
                    ),
                    sexp(
                      al_sym("ret"),
                      sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("n"), int64_t{3}))
                    )
                  )
                )
              ),
              sexp(al_sym("tailcall"), "rt_ffi_memcpy_raw", al_sym("d"), al_sym("s"), al_sym("n"))
            )
          )
        )
      )
    ),
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = xa_air_rt_pal_ffi_be_f32_routines();
      [[maybe_unused]] const auto _x_th_2 = xa_append_fast(xa_air_rt_pal_ffi_write_i64_dec_routines(), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_append_fast(xa_air_rt_pal_ffi_leb128_write_array_routines(), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_append_fast(xa_air_rt_pal_ffi_leb128_read_array_routines(), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_append_fast(xa_air_rt_pal_ffi_leb128_write_routines(), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_append_fast(xa_air_rt_pal_ffi_leb128_read_routines(), _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_append_fast(xa_air_rt_pal_ffi_memeq_routines(), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_append_fast(xa_air_rt_pal_ffi_parse_i64_routines(), _x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_append_fast(xa_air_rt_pal_ffi_parse_f64_routines(), _x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_append_fast(xa_air_rt_pal_ffi_json_long(), _x_th_9);
      [[maybe_unused]] const auto _x_th_11 = xa_append_fast(xa_air_rt_pal_ffi_json_entry(), _x_th_10);
      return xa_append_fast(xa_air_rt_pal_ffi_scan_slow_routines(), _x_th_11);
    }()
  );
}

