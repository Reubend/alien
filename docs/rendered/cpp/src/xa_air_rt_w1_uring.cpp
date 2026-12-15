// [Alien pure view (cpp) | 41 fns, 0 structs | 0 effectful]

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

/// Returns static data forms for uring/mmap error strings.
/// The 8208-byte (16B-aligned for .bss) spinlock-protected slot table (rt_mmap_tab) is emitted in xa_comp_mod/xa_be_a64_prog_a.
[[nodiscard]] AlVal xa_air_rt_w1u_data() {
  return al_list(
    sexp(al_sym("data"), "rt_d_w1u_bad_vec", "string", "uring: expected vec"),
    sexp(al_sym("data"), "rt_d_w1u_bad_strv", "string", "uring: expected vec of strings"),
    sexp(
      al_sym("data"),
      "rt_d_w1u_max_batch",
      "string",
      "uring: batch exceeds 1024 entries"
    )
  );
}

/// Acquire the mmap slot-table spinlock (matches rt_w1s_ux_lock pattern).
[[nodiscard]] AlVal xa_air_rt_w1u_lock_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_lock",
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
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_mmap_tab"))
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
      )
    )
  );
}

/// Release the mmap slot-table spinlock.
[[nodiscard]] AlVal xa_air_rt_w1u_unlock_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_unlock",
    nullptr,
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_mmap_tab")),
      int64_t{0},
      int64_t{0}
    )
  );
}

/// Slot base address: rt_mmap_tab + 8 + slot_idx * 32.
[[nodiscard]] AlVal xa_air_rt_w1u_slot_addr_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_slot_addr",
    sexp(sexp(al_sym("idx"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("+"),
        sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_mmap_tab"), int64_t{8}),
        sexp(al_sym("shl"), al_sym("idx"), int64_t{5})
      )
    )
  );
}

/// fd-mmap-ro: fstat-guarded read-only mmap into opaque handle (gen<<8|slot_idx).
[[nodiscard]] AlVal xa_air_rt_w1u_fd_mmap_ro_routine() {
  return sexp(al_sym("routine"), "rt_b_fd_mmap_ro", sexp(
    sexp(al_sym("fd_v"), al_sym("val")),
    sexp(al_sym("len_v"), al_sym("val")),
    sexp(al_sym("off_v"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
        int64_t{0}
      )
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_err_not_num"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("fd"),
        al_sym("i64"),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
      ),
      sexp(
        al_sym("mlen"),
        al_sym("i64"),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("len_v")), int64_t{3})
      ),
      sexp(
        al_sym("moff"),
        al_sym("i64"),
        sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-9}, int64_t{3}))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(al_sym("<="), al_sym("mlen"), int64_t{0}),
        sexp(al_sym("<"), al_sym("moff"), int64_t{0}),
        sexp(al_sym("!="), sexp(al_sym("and"), al_sym("moff"), int64_t{4095}), int64_t{0})
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("st"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{48}))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("src"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1s_stat_fd", al_sym("fd"), al_sym("st"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("src"), int64_t{0}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("st_mode"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{0})
            ),
            sexp(
              al_sym("st_size"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("st"), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), al_sym("st_mode"), int64_t{61440}),
                int64_t{32768}
              ),
              sexp(al_sym("<="), al_sym("st_size"), int64_t{0}),
              sexp(al_sym("u>"), al_sym("moff"), al_sym("st_size")),
              sexp(al_sym("u>"), al_sym("mlen"), sexp(al_sym("-"), al_sym("st_size"), al_sym("moff")))
            ),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
            )
          ),
          sexp(al_sym("call-void"), "rt_w1u_lock"),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(al_sym("slot_idx"), al_sym("i64"), int64_t{-1}),
              sexp(al_sym("si"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("si"), int64_t{256}),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sa"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1u_slot_addr", al_sym("si"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("=="),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{0}),
                    int64_t{0}
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("set!"), al_sym("slot_idx"), al_sym("si")),
                    sexp(al_sym("break"))
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("slot_idx"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1u_unlock"),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-24}, int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("sa"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1u_slot_addr", al_sym("slot_idx"))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sa")),
                int64_t{0},
                int64_t{1}
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("gen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{16})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("<"), al_sym("gen"), int64_t{1}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sa")),
                    int64_t{16},
                    int64_t{1}
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(
                      al_sym("gen2"),
                      al_sym("i64"),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("gen"), int64_t{1}),
                        int64_t{1},
                        al_sym("gen")
                      )
                    )
                  ),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("sa")),
                    int64_t{24},
                    int64_t{0}
                  ),
                  sexp(al_sym("call-void"), "rt_w1u_unlock"),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("addr"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sys"),
                          al_sym("mmap"),
                          int64_t{0},
                          al_sym("mlen"),
                          int64_t{1},
                          int64_t{2},
                          al_sym("fd"),
                          al_sym("moff")
                        )
                      )
                    ),
                    sexp(
                      al_sym("if"),
                      sexp(al_sym("<"), al_sym("addr"), int64_t{0}),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("call-void"), "rt_w1u_lock"),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("sa2"),
                              al_sym("i64"),
                              sexp(al_sym("call"), "rt_w1u_slot_addr", al_sym("slot_idx"))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sa2")),
                            int64_t{0},
                            int64_t{0}
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_w1u_unlock"),
                        sexp(
                          al_sym("ret"),
                          sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("addr"), int64_t{3}))
                        )
                      ),
                      sexp(
                        al_sym("progn"),
                        sexp(al_sym("sys-void"), al_sym("madvise"), al_sym("addr"), al_sym("mlen"), int64_t{3}),
                        sexp(al_sym("call-void"), "rt_w1u_lock"),
                        sexp(
                          al_sym("let"),
                          sexp(
                            sexp(
                              al_sym("sa3"),
                              al_sym("i64"),
                              sexp(al_sym("call"), "rt_w1u_slot_addr", al_sym("slot_idx"))
                            )
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sa3")),
                            int64_t{0},
                            al_sym("addr")
                          ),
                          sexp(
                            al_sym("store"),
                            al_sym("i64"),
                            sexp(al_sym("i64->ptr"), al_sym("sa3")),
                            int64_t{8},
                            al_sym("mlen")
                          )
                        ),
                        sexp(al_sym("call-void"), "rt_w1u_unlock"),
                        sexp(
                          al_sym("ret"),
                          sexp(
                            al_sym("fix-word"),
                            sexp(
                              al_sym("shl"),
                              sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("gen2"), int64_t{8}), al_sym("slot_idx")),
                              int64_t{3}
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
  ));
}

/// Decode and validate opaque mmap handle under lock. Returns base addr (0 if unmapped/reserved/stale).
[[nodiscard]] AlVal xa_air_rt_w1u_handle_decode_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_handle_decode",
    sexp(sexp(al_sym("handle"), al_sym("i64")), sexp(al_sym("out"), al_sym("ptr"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("slot_idx"),
          al_sym("i64"),
          sexp(al_sym("and"), al_sym("handle"), int64_t{255})
        ),
        sexp(
          al_sym("handle_gen"),
          al_sym("i64"),
          sexp(al_sym("shr"), al_sym("handle"), int64_t{8})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("u>="), al_sym("slot_idx"), int64_t{256}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1u_slot_addr", al_sym("slot_idx"))
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{0})
            ),
            sexp(
              al_sym("mlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{8})
            ),
            sexp(
              al_sym("gen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{16})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("u<="), al_sym("base"), int64_t{1}),
              sexp(al_sym("!="), al_sym("gen"), al_sym("handle_gen"))
            ),
            sexp(al_sym("ret"), int64_t{0})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("out"), int64_t{0}, al_sym("mlen")),
          sexp(al_sym("ret"), al_sym("base"))
        )
      )
    )
  );
}

/// fd-munmap: validate handle, require active_readers == 0, clear slot, bump gen, munmap.
[[nodiscard]] AlVal xa_air_rt_w1u_fd_munmap_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_munmap",
    sexp(sexp(al_sym("handle_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("handle"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("handle"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
        )
      ),
      sexp(al_sym("call-void"), "rt_w1u_lock"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1u_handle_decode", al_sym("handle"), al_sym("info"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("base"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1u_unlock"),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
              )
            )
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("slot_idx"),
                al_sym("i64"),
                sexp(al_sym("and"), al_sym("handle"), int64_t{255})
              ),
              sexp(
                al_sym("sa"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1u_slot_addr", al_sym("slot_idx"))
              ),
              sexp(
                al_sym("readers"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{24})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("readers"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1u_unlock"),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-16}, int64_t{3}))
                )
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("mlen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
                ),
                sexp(
                  al_sym("old_gen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{16})
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sa")),
                int64_t{0},
                int64_t{0}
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
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sa")),
                int64_t{16},
                sexp(al_sym("+"), al_sym("old_gen"), int64_t{1})
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), al_sym("sa")),
                int64_t{24},
                int64_t{0}
              ),
              sexp(al_sym("call-void"), "rt_w1u_unlock"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("rc"),
                    al_sym("i64"),
                    sexp(al_sym("sys"), al_sym("munmap"), al_sym("base"), al_sym("mlen"))
                  )
                ),
                sexp(
                  al_sym("ret"),
                  sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// fd-mmap-len: returns mapped byte length of handle or -EINVAL.
[[nodiscard]] AlVal xa_air_rt_w1u_fd_mmap_len_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_mmap_len",
    sexp(sexp(al_sym("handle_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("ret"),
        sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
      )
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("handle"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("handle"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
        )
      ),
      sexp(al_sym("call-void"), "rt_w1u_lock"),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1u_handle_decode", al_sym("handle"), al_sym("info"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("base"), int64_t{0}),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1u_unlock"),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
              )
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("mlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
              )
            ),
            sexp(al_sym("call-void"), "rt_w1u_unlock"),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("mlen"), int64_t{3}))
            )
          )
        )
      )
    )
  );
}

/// Internal: peek handle validity and bounds without holding active_readers (prevents leak across GC alloc).
[[nodiscard]] AlVal xa_air_rt_w1u_check_range_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_check_range",
    sexp(
      sexp(al_sym("handle"), al_sym("i64")),
      sexp(al_sym("off"), al_sym("i64")),
      sexp(al_sym("nbytes"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("call-void"), "rt_w1u_lock"),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("base"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1u_handle_decode", al_sym("handle"), al_sym("info"))
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("base"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1u_unlock"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("mlen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
            )
          ),
          sexp(al_sym("call-void"), "rt_w1u_unlock"),
          sexp(
            al_sym("ret"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("off"), al_sym("mlen")),
                sexp(al_sym("u>"), al_sym("nbytes"), sexp(al_sym("-"), al_sym("mlen"), al_sym("off")))
              ),
              int64_t{0},
              int64_t{1}
            )
          )
        )
      )
    )
  );
}

/// Internal: acquire reader refcount under lock, returning base (0 on failure). Writes mlen to out[0].
[[nodiscard]] AlVal xa_air_rt_w1u_acquire_reader_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_acquire_reader",
    sexp(sexp(al_sym("handle"), al_sym("i64")), sexp(al_sym("out"), al_sym("ptr"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(al_sym("call-void"), "rt_w1u_lock"),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("base"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w1u_handle_decode", al_sym("handle"), al_sym("out"))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("=="), al_sym("base"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1u_unlock"),
          sexp(al_sym("ret"), int64_t{0})
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slot_idx"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("handle"), int64_t{255})
          ),
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1u_slot_addr", al_sym("slot_idx"))
          ),
          sexp(
            al_sym("readers"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{24})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{24},
          sexp(al_sym("+"), al_sym("readers"), int64_t{1})
        ),
        sexp(al_sym("call-void"), "rt_w1u_unlock"),
        sexp(al_sym("ret"), al_sym("base"))
      )
    )
  );
}

/// Internal: release reader refcount under lock.
[[nodiscard]] AlVal xa_air_rt_w1u_release_reader_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_release_reader",
    sexp(sexp(al_sym("handle"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("slot_idx"),
          al_sym("i64"),
          sexp(al_sym("and"), al_sym("handle"), int64_t{255})
        ),
        sexp(
          al_sym("sa"),
          al_sym("i64"),
          sexp(al_sym("call"), "rt_w1u_slot_addr", al_sym("slot_idx"))
        )
      ),
      sexp(al_sym("call-void"), "rt_w1u_lock"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("readers"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{24})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{24},
          sexp(al_sym("-"), al_sym("readers"), int64_t{1})
        )
      ),
      sexp(al_sym("call-void"), "rt_w1u_unlock")
    )
  );
}

/// fd-mmap-read-u8: bounds-checked copy from mapped region into fresh u8-vec (allocates before acquiring reader).
[[nodiscard]] AlVal xa_air_rt_w1u_fd_mmap_read_u8_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_mmap_read_u8",
    sexp(
      sexp(al_sym("handle_v"), al_sym("val")),
      sexp(al_sym("off_v"), al_sym("val")),
      sexp(al_sym("rlen_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rlen_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("handle"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{3})
        ),
        sexp(
          al_sym("off"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("off_v")), int64_t{3})
        ),
        sexp(
          al_sym("rlen"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rlen_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("handle"), int64_t{0}),
          sexp(al_sym("<"), al_sym("off"), int64_t{0}),
          sexp(al_sym("<"), al_sym("rlen"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("rlen"), int64_t{67108864})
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
          al_sym("=="),
          sexp(
            al_sym("call"),
            "rt_w1u_check_range",
            al_sym("handle"),
            al_sym("off"),
            al_sym("rlen")
          ),
          int64_t{0}
        ),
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
            al_sym("u8v"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_b_u8_vec_make",
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rlen"), int64_t{3})),
              sexp(al_sym("fix-word"), int64_t{0})
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("rlen"), int64_t{0}),
          sexp(al_sym("ret"), al_sym("u8v"))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("base"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1u_acquire_reader", al_sym("handle"), al_sym("info"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("base"), int64_t{0}),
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
                  al_sym("mlen"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
                )
              ),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("or"),
                  sexp(al_sym("u>"), al_sym("off"), al_sym("mlen")),
                  sexp(al_sym("u>"), al_sym("rlen"), sexp(al_sym("-"), al_sym("mlen"), al_sym("off")))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("dst"),
                    al_sym("i64"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v")), int64_t{5}),
                      int64_t{16}
                    )
                  )
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(al_sym("i64->ptr"), al_sym("dst")),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("off"))),
                  al_sym("rlen")
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v")), int64_t{5})
                  ),
                  int64_t{8},
                  al_sym("rlen")
                ),
                sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                sexp(al_sym("ret"), al_sym("u8v"))
              )
            )
          )
        )
      )
    )
  );
}

/// fd-mmap-read-i64: bounds-checked 8-byte LE i64 load returning full 64-bit value via rt_i64_to_val.
[[nodiscard]] AlVal xa_air_rt_w1u_fd_mmap_read_i64_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_mmap_read_i64",
    sexp(sexp(al_sym("handle_v"), al_sym("val")), sexp(al_sym("boff_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("handle"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{3})
        ),
        sexp(
          al_sym("boff"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("handle"), int64_t{0}),
          sexp(al_sym("<"), al_sym("boff"), int64_t{0})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("base"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1u_acquire_reader", al_sym("handle"), al_sym("info"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("base"), int64_t{0}),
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
                al_sym("mlen"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("u>"), al_sym("boff"), al_sym("mlen")),
                sexp(al_sym("u>"), int64_t{8}, sexp(al_sym("-"), al_sym("mlen"), al_sym("boff")))
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                sexp(al_sym("call-void"), "rt_w1s_io_err"),
                sexp(al_sym("ret"), sexp(nullptr))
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
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("boff"))),
                    int64_t{0}
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
              sexp(al_sym("ret"), sexp(al_sym("call"), "rt_i64_to_val", al_sym("v")))
            )
          )
        )
      )
    )
  );
}

/// fd-mmap-read-i64-vec: bulk copy count i64s from mapped region into fresh i64-vec.
[[nodiscard]] AlVal xa_air_rt_w1u_fd_mmap_read_i64_vec_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_mmap_read_i64_vec",
    sexp(
      sexp(al_sym("handle_v"), al_sym("val")),
      sexp(al_sym("boff_v"), al_sym("val")),
      sexp(al_sym("count_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("count_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("handle"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{3})
        ),
        sexp(
          al_sym("boff"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{3})
        ),
        sexp(
          al_sym("count"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("count_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("handle"), int64_t{0}),
          sexp(al_sym("<"), al_sym("boff"), int64_t{0}),
          sexp(al_sym("<"), al_sym("count"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("count"), int64_t{8388608})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("count"), int64_t{3}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1u_check_range",
              al_sym("handle"),
              al_sym("boff"),
              al_sym("nbytes")
            ),
            int64_t{0}
          ),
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
              al_sym("iv"),
              al_sym("val"),
              sexp(
                al_sym("call"),
                "rt_b_i64_vec_make",
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("count"), int64_t{3})),
                sexp(al_sym("fix-word"), int64_t{0})
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("nbytes"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("iv"))
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("base"),
                  al_sym("i64"),
                  sexp(al_sym("call"), "rt_w1u_acquire_reader", al_sym("handle"), al_sym("info"))
                )
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("base"), int64_t{0}),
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
                    al_sym("mlen"),
                    al_sym("i64"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym("u>"), al_sym("boff"), al_sym("mlen")),
                    sexp(al_sym("u>"), al_sym("nbytes"), sexp(al_sym("-"), al_sym("mlen"), al_sym("boff")))
                  ),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                    sexp(al_sym("call-void"), "rt_w1s_io_err"),
                    sexp(al_sym("ret"), sexp(nullptr))
                  )
                ),
                sexp(
                  al_sym("memcpy"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("iv")), int64_t{5}),
                      int64_t{16}
                    )
                  ),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("boff"))),
                  al_sym("nbytes")
                ),
                sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                sexp(al_sym("ret"), al_sym("iv"))
              )
            )
          )
        )
      )
    )
  );
}

/// fd-mmap-read-f64-vec: bulk copy count IEEE-754 f64s from mapped region into fresh f64-vec (subtag 56).
[[nodiscard]] AlVal xa_air_rt_w1u_fd_mmap_read_f64_vec_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_mmap_read_f64_vec",
    sexp(
      sexp(al_sym("handle_v"), al_sym("val")),
      sexp(al_sym("boff_v"), al_sym("val")),
      sexp(al_sym("count_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("count_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("handle"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{3})
        ),
        sexp(
          al_sym("boff"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{3})
        ),
        sexp(
          al_sym("count"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("count_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("handle"), int64_t{0}),
          sexp(al_sym("<"), al_sym("boff"), int64_t{0}),
          sexp(al_sym("<"), al_sym("count"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("count"), int64_t{8388608})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("count"), int64_t{3}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1u_check_range",
              al_sym("handle"),
              al_sym("boff"),
              al_sym("nbytes")
            ),
            int64_t{0}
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
            sexp(al_sym("totb"), al_sym("i64"), sexp(al_sym("+"), int64_t{16}, al_sym("nbytes"))),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{56})
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("count")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("fv"),
                al_sym("val"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nbytes"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("fv"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("base"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1u_acquire_reader", al_sym("handle"), al_sym("info"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("base"), int64_t{0}),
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
                      al_sym("mlen"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u>"), al_sym("boff"), al_sym("mlen")),
                      sexp(al_sym("u>"), al_sym("nbytes"), sexp(al_sym("-"), al_sym("mlen"), al_sym("boff")))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                      sexp(al_sym("call-void"), "rt_w1s_io_err"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("fv")), int64_t{5}),
                        int64_t{16}
                      )
                    ),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("boff"))),
                    al_sym("nbytes")
                  ),
                  sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                  sexp(al_sym("ret"), al_sym("fv"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// Shared 4-byte-element bulk mmap reader into fresh i32-vec (subtag 184) or f32-vec (subtag 88).
[[nodiscard]] AlVal xa_air_rt_w1u_mmap_read_vec4_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_mmap_read_vec4",
    sexp(
      sexp(al_sym("handle_v"), al_sym("val")),
      sexp(al_sym("boff_v"), al_sym("val")),
      sexp(al_sym("count_v"), al_sym("val")),
      sexp(al_sym("subtag"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("count_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("handle"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{3})
        ),
        sexp(
          al_sym("boff"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("boff_v")), int64_t{3})
        ),
        sexp(
          al_sym("count"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("count_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("handle"), int64_t{0}),
          sexp(al_sym("<"), al_sym("boff"), int64_t{0}),
          sexp(al_sym("<"), al_sym("count"), int64_t{0}),
          sexp(al_sym("u>"), al_sym("count"), int64_t{16777216})
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("nbytes"), al_sym("i64"), sexp(al_sym("shl"), al_sym("count"), int64_t{2}))),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(
              al_sym("call"),
              "rt_w1u_check_range",
              al_sym("handle"),
              al_sym("boff"),
              al_sym("nbytes")
            ),
            int64_t{0}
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
            sexp(
              al_sym("totb"),
              al_sym("i64"),
              sexp(
                al_sym("and"),
                sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("nbytes")), int64_t{7}),
                int64_t{-8}
              )
            ),
            sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
            sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("pp"),
            int64_t{0},
            sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), al_sym("subtag"))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("count")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("nbytes"), int64_t{0}),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("p"), sexp(al_sym("-"), al_sym("totb"), int64_t{8}))
              ),
              int64_t{0},
              int64_t{0}
            )
          ),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("vv"),
                al_sym("val"),
                sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("nbytes"), int64_t{0}),
              sexp(al_sym("ret"), al_sym("vv"))
            ),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8}))),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("base"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1u_acquire_reader", al_sym("handle"), al_sym("info"))
                  )
                ),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("=="), al_sym("base"), int64_t{0}),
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
                      al_sym("mlen"),
                      al_sym("i64"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("info"), int64_t{0})
                    )
                  ),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("u>"), al_sym("boff"), al_sym("mlen")),
                      sexp(al_sym("u>"), al_sym("nbytes"), sexp(al_sym("-"), al_sym("mlen"), al_sym("boff")))
                    ),
                    sexp(
                      al_sym("progn"),
                      sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                      sexp(al_sym("call-void"), "rt_w1s_io_err"),
                      sexp(al_sym("ret"), sexp(nullptr))
                    )
                  ),
                  sexp(
                    al_sym("memcpy"),
                    sexp(
                      al_sym("i64->ptr"),
                      sexp(
                        al_sym("+"),
                        sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("vv")), int64_t{5}),
                        int64_t{16}
                      )
                    ),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("base"), al_sym("boff"))),
                    al_sym("nbytes")
                  ),
                  sexp(al_sym("call-void"), "rt_w1u_release_reader", al_sym("handle")),
                  sexp(al_sym("ret"), al_sym("vv"))
                )
              )
            )
          )
        )
      )
    )
  );
}

/// fd-mmap-read-i32-vec: bulk copy count little-endian i32s from mapped region into fresh i32-vec (subtag 184).
[[nodiscard]] AlVal xa_air_rt_w1u_fd_mmap_read_i32_vec_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_mmap_read_i32_vec",
    sexp(
      sexp(al_sym("handle_v"), al_sym("val")),
      sexp(al_sym("boff_v"), al_sym("val")),
      sexp(al_sym("count_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("tailcall"),
      "rt_w1u_mmap_read_vec4",
      al_sym("handle_v"),
      al_sym("boff_v"),
      al_sym("count_v"),
      int64_t{184}
    )
  );
}

/// fd-mmap-read-f32-vec: bulk copy count IEEE-754 f32s from mapped region into fresh f32-vec (subtag 88).
[[nodiscard]] AlVal xa_air_rt_w1u_fd_mmap_read_f32_vec_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_fd_mmap_read_f32_vec",
    sexp(
      sexp(al_sym("handle_v"), al_sym("val")),
      sexp(al_sym("boff_v"), al_sym("val")),
      sexp(al_sym("count_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(
      al_sym("tailcall"),
      "rt_w1u_mmap_read_vec4",
      al_sym("handle_v"),
      al_sym("boff_v"),
      al_sym("count_v"),
      int64_t{88}
    )
  );
}

/// uring-probe: test Linux io_uring availability by attempting io_uring_setup and closing.
[[nodiscard]] AlVal xa_air_rt_w1u_uring_probe_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_uring_probe",
    nullptr,
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("let"),
      sexp(sexp(al_sym("params"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{120}))),
      sexp(
        al_sym("memset"),
        al_sym("params"),
        sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
        int64_t{120}
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("fd"),
            al_sym("i64"),
            sexp(
              al_sym("sys"),
              al_sym("io_uring_setup"),
              int64_t{8},
              sexp(al_sym("ptr->i64"), al_sym("params"))
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym(">="), al_sym("fd"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("fd")),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{1}, int64_t{3}))
            )
          ),
          sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
        )
      )
    )
  );
}

/// Internal: perform pwrite64 batch with EINTR/short-write loops and optional fdatasync.
[[nodiscard]] AlVal xa_air_rt_w1u_pwrite_fallback_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_pwrite_fallback",
    sexp(
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("bufs_arr"), al_sym("i64")),
      sexp(al_sym("offs_arr"), al_sym("i64")),
      sexp(al_sym("lens_arr"), al_sym("i64")),
      sexp(al_sym("do_sync"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("total"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("while"),
        sexp(al_sym("<"), al_sym("i"), al_sym("n")),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("buf"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("bufs_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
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
                  sexp(al_sym("+"), al_sym("lens_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("foff"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("offs_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("done"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("done"), al_sym("slen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("pwrite64"),
                    al_sym("fd"),
                    sexp(al_sym("+"), al_sym("buf"), al_sym("done")),
                    sexp(al_sym("-"), al_sym("slen"), al_sym("done")),
                    sexp(al_sym("+"), al_sym("foff"), al_sym("done"))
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
                  al_sym("ret"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
                    al_sym("rc"),
                    int64_t{-5}
                  )
                )
              ),
              sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("rc")))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("total"),
            sexp(al_sym("+"), al_sym("total"), al_sym("done"))
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("do_sync"), int64_t{0}),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("rc"), al_sym("i64"), int64_t{-4})),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), al_sym("rc"), int64_t{-4}),
            sexp(
              al_sym("set!"),
              al_sym("rc"),
              sexp(al_sym("sys"), al_sym("fdatasync"), al_sym("fd"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        )
      ),
      sexp(al_sym("ret"), al_sym("total"))
    )
  );
}

/// Internal: perform pread64 batch with EINTR/short-read loops.
[[nodiscard]] AlVal xa_air_rt_w1u_pread_fallback_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_pread_fallback",
    sexp(
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("bufs_arr"), al_sym("i64")),
      sexp(al_sym("lens_arr"), al_sym("i64")),
      sexp(al_sym("offs_arr"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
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
              al_sym("buf"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("bufs_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("rlen"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("lens_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("foff"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("offs_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("done"), al_sym("i64"), int64_t{0})
          ),
          sexp(
            al_sym("while"),
            sexp(al_sym("<"), al_sym("done"), al_sym("rlen")),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("rc"),
                  al_sym("i64"),
                  sexp(
                    al_sym("sys"),
                    al_sym("pread64"),
                    al_sym("fd"),
                    sexp(al_sym("+"), al_sym("buf"), al_sym("done")),
                    sexp(al_sym("-"), al_sym("rlen"), al_sym("done")),
                    sexp(al_sym("+"), al_sym("foff"), al_sym("done"))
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
                sexp(al_sym("ret"), al_sym("rc"))
              ),
              sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rc"), int64_t{0}), sexp(al_sym("break"))),
              sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("rc")))
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("lens_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
            ),
            int64_t{0},
            al_sym("done")
          )
        ),
        sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
      ),
      sexp(al_sym("ret"), int64_t{0})
    )
  );
}

/// Internal: io_uring_setup(entries) plus its SQ ring, CQ ring and SQE array mappings. Returns the ring fd and fills the
/// 12-word info block at info, or a negative errno with nothing left open or mapped. info: [0]sqes [8]sq_entries
/// [16]sq_ring [24]sq tail|mask<<32 [32]sq array|cq head<<32 [40]cq_ring [48]cq tail|mask<<32 [56]cqes|sq head<<32
/// (ring offsets) [64]sq_ring size [72]cq_ring size [80]sqes size [88]single-mmap flag.
[[nodiscard]] AlVal xa_air_rt_w1u_ring_setup_routine() {
  return sexp(al_sym("routine"), "rt_w1u_ring_setup", sexp(sexp(al_sym("entries"), al_sym("i64")), sexp(al_sym("info"), al_sym("i64"))), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("params"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{120}))),
    sexp(
      al_sym("memset"),
      al_sym("params"),
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
      int64_t{120}
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("ring_fd"),
          al_sym("i64"),
          sexp(
            al_sym("sys"),
            al_sym("io_uring_setup"),
            al_sym("entries"),
            sexp(al_sym("ptr->i64"), al_sym("params"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("ring_fd"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("ring_fd"))
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sq_ent"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{0})
            )
          ),
          sexp(
            al_sym("cq_ent"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{4})
            )
          ),
          sexp(
            al_sym("smm"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{20})
              ),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("sq_arr"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{64})
            )
          ),
          sexp(
            al_sym("cq_cqes"),
            al_sym("i64"),
            sexp(
              al_sym("zext"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{100})
            )
          ),
          sexp(
            al_sym("ssz0"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("sq_arr"), sexp(al_sym("shl"), al_sym("sq_ent"), int64_t{2}))
          ),
          sexp(
            al_sym("csz"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("cq_cqes"), sexp(al_sym("shl"), al_sym("cq_ent"), int64_t{4}))
          ),
          sexp(
            al_sym("ssz"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym("!="), al_sym("smm"), int64_t{0}),
                sexp(al_sym(">"), al_sym("csz"), al_sym("ssz0"))
              ),
              al_sym("csz"),
              al_sym("ssz0")
            )
          ),
          sexp(al_sym("esz"), al_sym("i64"), sexp(al_sym("shl"), al_sym("sq_ent"), int64_t{6})),
          sexp(
            al_sym("sp"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(al_sym("=="), al_sym("sq_ent"), int64_t{0}),
                sexp(al_sym("u<"), al_sym("cq_ent"), al_sym("sq_ent"))
              ),
              int64_t{-22},
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                al_sym("ssz"),
                int64_t{3},
                int64_t{32769},
                al_sym("ring_fd"),
                int64_t{0}
              )
            )
          ),
          sexp(
            al_sym("cp"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("sp"), int64_t{0}),
              al_sym("sp"),
              sexp(
                al_sym("if"),
                sexp(al_sym("!="), al_sym("smm"), int64_t{0}),
                al_sym("sp"),
                sexp(
                  al_sym("sys"),
                  al_sym("mmap"),
                  int64_t{0},
                  al_sym("csz"),
                  int64_t{3},
                  int64_t{32769},
                  al_sym("ring_fd"),
                  int64_t{134217728}
                )
              )
            )
          ),
          sexp(
            al_sym("ep"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("cp"), int64_t{0}),
              al_sym("cp"),
              sexp(
                al_sym("sys"),
                al_sym("mmap"),
                int64_t{0},
                al_sym("esz"),
                int64_t{3},
                int64_t{32769},
                al_sym("ring_fd"),
                int64_t{268435456}
              )
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("ep"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("and"),
                sexp(al_sym(">="), al_sym("cp"), int64_t{0}),
                sexp(al_sym("=="), al_sym("smm"), int64_t{0})
              ),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("cp"), al_sym("csz"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym(">="), al_sym("sp"), int64_t{0}),
              sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("sp"), al_sym("ssz"))
            ),
            sexp(al_sym("sys-void"), al_sym("close"), al_sym("ring_fd")),
            sexp(al_sym("ret"), al_sym("ep"))
          )
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("o"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("info")))),
          sexp(al_sym("store"), al_sym("i64"), al_sym("o"), int64_t{0}, al_sym("ep")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("o"), int64_t{8}, al_sym("sq_ent")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("o"), int64_t{16}, al_sym("sp")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("o"),
            int64_t{24},
            sexp(
              al_sym("or"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{44})
              ),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{48})
                ),
                int64_t{32}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("o"),
            int64_t{32},
            sexp(
              al_sym("or"),
              al_sym("sq_arr"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{80})
                ),
                int64_t{32}
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("o"), int64_t{40}, al_sym("cp")),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("o"),
            int64_t{48},
            sexp(
              al_sym("or"),
              sexp(
                al_sym("zext"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{84})
              ),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{88})
                ),
                int64_t{32}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("o"),
            int64_t{56},
            sexp(
              al_sym("or"),
              al_sym("cq_cqes"),
              sexp(
                al_sym("shl"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load"), al_sym("i32"), al_sym("params"), int64_t{40})
                ),
                int64_t{32}
              )
            )
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("o"), int64_t{64}, al_sym("ssz")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("o"), int64_t{72}, al_sym("csz")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("o"), int64_t{80}, al_sym("esz")),
          sexp(al_sym("store"), al_sym("i64"), al_sym("o"), int64_t{88}, al_sym("smm")),
          sexp(al_sym("ret"), al_sym("ring_fd"))
        )
      )
    )
  ));
}

/// Internal: unmap a ring that rt_w1u_ring_setup mapped (info as it filled it) and close its fd.
[[nodiscard]] AlVal xa_air_rt_w1u_ring_unmap_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_ring_unmap",
    sexp(sexp(al_sym("ring_fd"), al_sym("i64")), sexp(al_sym("info"), al_sym("i64"))),
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("o"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("info"))),
        sexp(
          al_sym("ep"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("o"), int64_t{0})
        ),
        sexp(
          al_sym("sp"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("o"), int64_t{16})
        ),
        sexp(
          al_sym("cp"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("o"), int64_t{40})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("ep"), int64_t{0}),
        sexp(
          al_sym("sys-void"),
          al_sym("munmap"),
          al_sym("ep"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("o"), int64_t{80})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("o"), int64_t{88}),
            int64_t{0}
          ),
          sexp(al_sym(">"), al_sym("cp"), int64_t{0})
        ),
        sexp(
          al_sym("sys-void"),
          al_sym("munmap"),
          al_sym("cp"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("o"), int64_t{72})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">"), al_sym("sp"), int64_t{0}),
        sexp(
          al_sym("sys-void"),
          al_sym("munmap"),
          al_sym("sp"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("o"), int64_t{64})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("ring_fd"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("close"), al_sym("ring_fd"))
      )
    )
  );
}

/// Internal: one-shot io_uring batch (IORING_OP_WRITE=23 / IORING_OP_READ=22, then fdatasync when asked) on a ring set
/// up for this call alone, falling back to pwrite64/pread64 when io_uring is unavailable. rt_w1u_ring_exec_mapped
/// reaps every SQE the kernel consumed before the ring is unmapped, so no I/O on the caller's buffers outlives the call.
[[nodiscard]] AlVal xa_air_rt_w1u_uring_submit_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_uring_submit",
    sexp(
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("bufs_arr"), al_sym("i64")),
      sexp(al_sym("offs_arr"), al_sym("i64")),
      sexp(al_sym("lens_arr"), al_sym("i64")),
      sexp(al_sym("do_sync"), al_sym("i64")),
      sexp(al_sym("is_write"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
      sexp(al_sym("ret"), int64_t{-9})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
        sexp(
          al_sym("ring_fd"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_w1u_ring_setup",
            sexp(al_sym("if"), sexp(al_sym("<"), al_sym("n"), int64_t{8}), int64_t{8}, al_sym("n")),
            sexp(al_sym("ptr->i64"), al_sym("info"))
          )
        ),
        sexp(
          al_sym("rc"),
          al_sym("i64"),
          sexp(
            al_sym("call"),
            "rt_w1u_ring_exec_mapped",
            al_sym("ring_fd"),
            al_sym("fd"),
            al_sym("n"),
            al_sym("bufs_arr"),
            al_sym("offs_arr"),
            al_sym("lens_arr"),
            al_sym("do_sync"),
            al_sym("is_write"),
            sexp(al_sym("ptr->i64"), al_sym("info"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym(">="), al_sym("ring_fd"), int64_t{0}),
        sexp(
          al_sym("call-void"),
          "rt_w1u_ring_unmap",
          al_sym("ring_fd"),
          sexp(al_sym("ptr->i64"), al_sym("info"))
        )
      ),
      sexp(al_sym("ret"), al_sym("rc"))
    )
  );
}

/// Check vec tag (5) and header kind (104), returning payload pointer or 0 on mismatch.
[[nodiscard]] AlVal xa_air_rt_w1u_check_vec_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_check_vec",
    sexp(sexp(al_sym("v"), al_sym("val")), sexp(al_sym("out"), al_sym("ptr"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{7}),
        int64_t{5}
      ),
      sexp(al_sym("ret"), int64_t{0})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("p"),
          al_sym("i64"),
          sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("v")), int64_t{5})
        ),
        sexp(
          al_sym("hdr"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{0})
        ),
        sexp(al_sym("kind"), al_sym("i64"), sexp(al_sym("and"), al_sym("hdr"), int64_t{248}))
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("kind"), int64_t{104}),
        sexp(al_sym("ret"), int64_t{0})
      ),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            al_sym("n"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("p")), int64_t{8})
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("out"), int64_t{0}, al_sym("n")),
        sexp(al_sym("ret"), sexp(al_sym("+"), al_sym("p"), int64_t{16}))
      )
    )
  );
}

/// Internal shared pwrite implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
/// Validates all inputs and prepares stack/mmap scratch BEFORE acquiring persistent ring busy flag.
[[nodiscard]] AlVal xa_air_rt_w1u_pwrite_impl_routine() {
  return sexp(al_sym("routine"), "rt_w1u_pwrite_impl", sexp(
    sexp(al_sym("rh"), al_sym("i64")),
    sexp(al_sym("fd_v"), al_sym("val")),
    sexp(al_sym("bufs_v"), al_sym("val")),
    sexp(al_sym("offs_v"), al_sym("val")),
    sexp(al_sym("sync_v"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
    ),
    sexp(
      al_sym("do_sync"),
      al_sym("i64"),
      sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("sync_v")), int64_t{3})
    ),
    sexp(al_sym("binfo"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
    sexp(al_sym("oinfo"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
    sexp(
      al_sym("bufs_data"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_w1u_check_vec", al_sym("bufs_v"), al_sym("binfo"))
    ),
    sexp(
      al_sym("offs_data"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_w1u_check_vec", al_sym("offs_v"), al_sym("oinfo"))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("bufs_data"), int64_t{0}),
      sexp(al_sym("=="), al_sym("offs_data"), int64_t{0})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1u_bad_vec")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("bn"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("binfo"), int64_t{0})
      ),
      sexp(
        al_sym("on"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("oinfo"), int64_t{0})
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("!="), al_sym("bn"), al_sym("on")),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1u_bad_vec")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>"), al_sym("bn"), int64_t{1024}),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1u_max_batch")),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("=="), al_sym("bn"), int64_t{0}),
        sexp(al_sym("=="), al_sym("rh"), int64_t{0})
      ),
      sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("small_scr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{768})),
        sexp(
          al_sym("use_mm"),
          al_sym("i64"),
          sexp(al_sym("if"), sexp(al_sym(">"), al_sym("bn"), int64_t{32}), int64_t{1}, int64_t{0})
        ),
        sexp(
          al_sym("mm_ptr"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
            sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{24576}, int64_t{0}),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
          sexp(al_sym("<"), al_sym("mm_ptr"), int64_t{0})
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
          sexp(
            al_sym("base_s"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
              al_sym("mm_ptr"),
              sexp(al_sym("ptr->i64"), al_sym("small_scr"))
            )
          ),
          sexp(
            al_sym("stride"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
              int64_t{8192},
              int64_t{256}
            )
          ),
          sexp(al_sym("bufs_arr"), al_sym("i64"), al_sym("base_s")),
          sexp(
            al_sym("offs_arr"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("base_s"), al_sym("stride"))
          ),
          sexp(
            al_sym("lens_arr"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("base_s"), sexp(al_sym("*"), al_sym("stride"), int64_t{2}))
          ),
          sexp(
            al_sym("bp"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bufs_v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("op"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("offs_v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(al_sym("i"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("i"), al_sym("bn")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("bv"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("bp")),
                  sexp(al_sym("*"), al_sym("i"), int64_t{8})
                )
              ),
              sexp(
                al_sym("ov"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("op")),
                  sexp(al_sym("*"), al_sym("i"), int64_t{8})
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("bv")), int64_t{7}),
                int64_t{2}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("mm_ptr"), int64_t{24576})
                ),
                sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1u_bad_strv")),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("ov")), int64_t{7}),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
                  sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("mm_ptr"), int64_t{24576})
                ),
                sexp(al_sym("call-void"), "rt_err_not_num"),
                sexp(al_sym("ret"), sexp(nullptr))
              )
            ),
            sexp(
              al_sym("let*"),
              sexp(
                sexp(
                  al_sym("off_i"),
                  al_sym("i64"),
                  sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ov")), int64_t{3})
                ),
                sexp(
                  al_sym("s_obj"),
                  al_sym("i64"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("bv")), int64_t{2})
                ),
                sexp(
                  al_sym("s_len"),
                  al_sym("i64"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("s_obj")),
                    int64_t{8}
                  )
                ),
                sexp(al_sym("s_buf"), al_sym("i64"), sexp(al_sym("+"), al_sym("s_obj"), int64_t{16}))
              ),
              sexp(
                al_sym("if"),
                sexp(al_sym("<"), al_sym("off_i"), int64_t{0}),
                sexp(
                  al_sym("progn"),
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
                    sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("mm_ptr"), int64_t{24576})
                  ),
                  sexp(al_sym("call-void"), "rt_w1s_io_err"),
                  sexp(al_sym("ret"), sexp(nullptr))
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("bufs_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                int64_t{0},
                al_sym("s_buf")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("offs_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                int64_t{0},
                al_sym("off_i")
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(al_sym("+"), al_sym("lens_arr"), sexp(al_sym("*"), al_sym("i"), int64_t{8}))
                ),
                int64_t{0},
                al_sym("s_len")
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("i"), sexp(al_sym("+"), al_sym("i"), int64_t{1}))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("rc"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("=="), al_sym("rh"), int64_t{0}),
                sexp(
                  al_sym("call"),
                  "rt_w1u_uring_submit",
                  al_sym("fd"),
                  al_sym("bn"),
                  al_sym("bufs_arr"),
                  al_sym("offs_arr"),
                  al_sym("lens_arr"),
                  al_sym("do_sync"),
                  int64_t{1}
                ),
                sexp(
                  al_sym("call"),
                  "rt_w1u_ring_acquire_exec",
                  al_sym("rh"),
                  al_sym("fd"),
                  al_sym("bn"),
                  al_sym("bufs_arr"),
                  al_sym("offs_arr"),
                  al_sym("lens_arr"),
                  al_sym("do_sync"),
                  int64_t{1}
                )
              )
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("mm_ptr"), int64_t{24576})
          ),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rc"), int64_t{3}))
          )
        )
      )
    )
  )));
}

/// uring-batch-pwrite-sync: validates vec inputs, submits via real io_uring (with pwrite64 fallback).
[[nodiscard]] AlVal xa_air_rt_w1u_uring_batch_pwrite_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_uring_batch_pwrite_sync",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("bufs_v"), al_sym("val")),
      sexp(al_sym("offs_v"), al_sym("val")),
      sexp(al_sym("sync_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("sync_v")), int64_t{7}),
          int64_t{0}
        )
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("call"),
        "rt_w1u_pwrite_impl",
        int64_t{0},
        al_sym("fd_v"),
        al_sym("bufs_v"),
        al_sym("offs_v"),
        al_sym("sync_v")
      )
    )
  );
}

/// Internal shared pread implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
/// Pre-allocates all GC output u8-vec buffers BEFORE acquiring persistent ring busy flag (zero GC while busy=1).
[[nodiscard]] AlVal xa_air_rt_w1u_pread_impl_routine() {
  return sexp(al_sym("routine"), "rt_w1u_pread_impl", sexp(
    sexp(al_sym("rh"), al_sym("i64")),
    sexp(al_sym("fd_v"), al_sym("val")),
    sexp(al_sym("lens_v"), al_sym("val")),
    sexp(al_sym("offs_v"), al_sym("val"))
  ), al_sym("->"), sexp(al_sym("val")), sexp(al_sym("let*"), sexp(
    sexp(al_sym("linfo"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
    sexp(al_sym("oinfo"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{8})),
    sexp(
      al_sym("lens_data"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_w1u_check_vec", al_sym("lens_v"), al_sym("linfo"))
    ),
    sexp(
      al_sym("offs_data"),
      al_sym("i64"),
      sexp(al_sym("call"), "rt_w1u_check_vec", al_sym("offs_v"), al_sym("oinfo"))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("=="), al_sym("lens_data"), int64_t{0}),
      sexp(al_sym("=="), al_sym("offs_data"), int64_t{0})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1u_bad_vec")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{3})
    ),
    sexp(
      al_sym("ln"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("linfo"), int64_t{0})
    ),
    sexp(
      al_sym("on"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("oinfo"), int64_t{0})
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("!="), al_sym("ln"), al_sym("on")),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1u_bad_vec")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(al_sym("u>"), al_sym("ln"), int64_t{1024}),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_fatal_str", sexp(al_sym("data"), "rt_d_w1u_max_batch")),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("=="), al_sym("ln"), int64_t{0}),
      sexp(al_sym("=="), al_sym("rh"), int64_t{0})
    ),
    sexp(
      al_sym("ret"),
      sexp(al_sym("call"), "rt_b_vec", int64_t{0}, sexp(al_sym("i64->ptr"), int64_t{0}))
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("total"), al_sym("i64"), int64_t{0}),
    sexp(al_sym("vi"), al_sym("i64"), int64_t{0})
  ), sexp(
    al_sym("while"),
    sexp(al_sym("<"), al_sym("vi"), al_sym("ln")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("lp"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("lens_v")), int64_t{5}),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("op"),
          al_sym("i64"),
          sexp(
            al_sym("+"),
            sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("offs_v")), int64_t{5}),
            int64_t{16}
          )
        ),
        sexp(
          al_sym("lv"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("lp")),
            sexp(al_sym("*"), al_sym("vi"), int64_t{8})
          )
        ),
        sexp(
          al_sym("ov"),
          al_sym("val"),
          sexp(
            al_sym("load"),
            al_sym("val"),
            sexp(al_sym("i64->ptr"), al_sym("op")),
            sexp(al_sym("*"), al_sym("vi"), int64_t{8})
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("lv")), int64_t{7}),
            int64_t{0}
          ),
          sexp(
            al_sym("!="),
            sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("ov")), int64_t{7}),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("progn"),
          sexp(al_sym("call-void"), "rt_err_not_num"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("rlen"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("lv")), int64_t{3})
          ),
          sexp(
            al_sym("roff"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ov")), int64_t{3})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("<"), al_sym("rlen"), int64_t{0}),
            sexp(al_sym("<"), al_sym("roff"), int64_t{0})
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        ),
        sexp(
          al_sym("set!"),
          al_sym("total"),
          sexp(al_sym("+"), al_sym("total"), al_sym("rlen"))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>"), al_sym("total"), int64_t{67108864}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1s_io_err"),
            sexp(al_sym("ret"), sexp(nullptr))
          )
        )
      )
    ),
    sexp(al_sym("set!"), al_sym("vi"), sexp(al_sym("+"), al_sym("vi"), int64_t{1}))
  ), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("vtot"),
      al_sym("i64"),
      sexp(al_sym("+"), int64_t{16}, sexp(al_sym("shl"), al_sym("ln"), int64_t{3}))
    ),
    sexp(al_sym("vp"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("vtot"))),
    sexp(al_sym("vpp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("vp")))
  ), sexp(
    al_sym("store"),
    al_sym("i64"),
    al_sym("vpp"),
    int64_t{0},
    sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("vtot"), int64_t{8}), int64_t{104})
  ), sexp(al_sym("store"), al_sym("i64"), al_sym("vpp"), int64_t{8}, al_sym("ln")), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("ni"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("ni"), al_sym("ln")),
      sexp(
        al_sym("store"),
        al_sym("val"),
        al_sym("vpp"),
        sexp(al_sym("+"), int64_t{16}, sexp(al_sym("*"), al_sym("ni"), int64_t{8})),
        sexp(nullptr)
      ),
      sexp(al_sym("set!"), al_sym("ni"), sexp(al_sym("+"), al_sym("ni"), int64_t{1}))
    )
  ), sexp(al_sym("let"), sexp(
    sexp(
      al_sym("out_v"),
      al_sym("val"),
      sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("vp"), int64_t{5}))
    )
  ), sexp(
    al_sym("let"),
    sexp(sexp(al_sym("ai"), al_sym("i64"), int64_t{0})),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("ai"), al_sym("ln")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("lp2"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("lens_v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("lv2"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("lp2")),
              sexp(al_sym("*"), al_sym("ai"), int64_t{8})
            )
          ),
          sexp(
            al_sym("rlen2"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("lv2")), int64_t{3})
          ),
          sexp(
            al_sym("u8v"),
            al_sym("val"),
            sexp(
              al_sym("call"),
              "rt_b_u8_vec_make",
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), al_sym("rlen2"), int64_t{3})),
              sexp(al_sym("fix-word"), int64_t{0})
            )
          ),
          sexp(
            al_sym("out_p"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out_v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("slot_addr"),
            al_sym("i64"),
            sexp(al_sym("+"), al_sym("out_p"), sexp(al_sym("*"), al_sym("ai"), int64_t{8}))
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("val"),
          sexp(al_sym("i64->ptr"), al_sym("slot_addr")),
          int64_t{0},
          al_sym("u8v")
        ),
        sexp(
          al_sym("call-void"),
          "rt_rem_slot",
          al_sym("slot_addr"),
          sexp(al_sym("val->i64"), al_sym("u8v"))
        )
      ),
      sexp(al_sym("set!"), al_sym("ai"), sexp(al_sym("+"), al_sym("ai"), int64_t{1}))
    )
  ), sexp(al_sym("let*"), sexp(
    sexp(al_sym("small_scr"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{768})),
    sexp(
      al_sym("use_mm"),
      al_sym("i64"),
      sexp(al_sym("if"), sexp(al_sym(">"), al_sym("ln"), int64_t{32}), int64_t{1}, int64_t{0})
    ),
    sexp(
      al_sym("mm_ptr"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
        sexp(al_sym("call"), "rt_w1s_mmap_anon", int64_t{24576}, int64_t{0}),
        int64_t{0}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("and"),
      sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
      sexp(al_sym("<"), al_sym("mm_ptr"), int64_t{0})
    ),
    sexp(
      al_sym("progn"),
      sexp(al_sym("call-void"), "rt_w1s_io_err"),
      sexp(al_sym("ret"), sexp(nullptr))
    )
  ), sexp(
    al_sym("let*"),
    sexp(
      sexp(
        al_sym("base_s"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
          al_sym("mm_ptr"),
          sexp(al_sym("ptr->i64"), al_sym("small_scr"))
        )
      ),
      sexp(
        al_sym("stride"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
          int64_t{8192},
          int64_t{256}
        )
      ),
      sexp(al_sym("bufs_arr"), al_sym("i64"), al_sym("base_s")),
      sexp(
        al_sym("lens_arr"),
        al_sym("i64"),
        sexp(al_sym("+"), al_sym("base_s"), al_sym("stride"))
      ),
      sexp(
        al_sym("offs_arr"),
        al_sym("i64"),
        sexp(al_sym("+"), al_sym("base_s"), sexp(al_sym("*"), al_sym("stride"), int64_t{2}))
      ),
      sexp(al_sym("bi"), al_sym("i64"), int64_t{0})
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("bi"), al_sym("ln")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("out_p"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out_v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("u8v"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("out_p")),
              sexp(al_sym("*"), al_sym("bi"), int64_t{8})
            )
          ),
          sexp(
            al_sym("dst"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("lp3"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("lens_v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("op3"),
            al_sym("i64"),
            sexp(
              al_sym("+"),
              sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("offs_v")), int64_t{5}),
              int64_t{16}
            )
          ),
          sexp(
            al_sym("lv3"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("lp3")),
              sexp(al_sym("*"), al_sym("bi"), int64_t{8})
            )
          ),
          sexp(
            al_sym("ov3"),
            al_sym("val"),
            sexp(
              al_sym("load"),
              al_sym("val"),
              sexp(al_sym("i64->ptr"), al_sym("op3")),
              sexp(al_sym("*"), al_sym("bi"), int64_t{8})
            )
          ),
          sexp(
            al_sym("rlen3"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("lv3")), int64_t{3})
          ),
          sexp(
            al_sym("roff3"),
            al_sym("i64"),
            sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("ov3")), int64_t{3})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("bufs_arr"), sexp(al_sym("*"), al_sym("bi"), int64_t{8}))
          ),
          int64_t{0},
          al_sym("dst")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("lens_arr"), sexp(al_sym("*"), al_sym("bi"), int64_t{8}))
          ),
          int64_t{0},
          al_sym("rlen3")
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("offs_arr"), sexp(al_sym("*"), al_sym("bi"), int64_t{8}))
          ),
          int64_t{0},
          al_sym("roff3")
        )
      ),
      sexp(al_sym("set!"), al_sym("bi"), sexp(al_sym("+"), al_sym("bi"), int64_t{1}))
    ),
    sexp(
      al_sym("let"),
      sexp(
        sexp(
          al_sym("rc"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("=="), al_sym("rh"), int64_t{0}),
            sexp(
              al_sym("call"),
              "rt_w1u_uring_submit",
              al_sym("fd"),
              al_sym("ln"),
              al_sym("bufs_arr"),
              al_sym("offs_arr"),
              al_sym("lens_arr"),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("call"),
              "rt_w1u_ring_acquire_exec",
              al_sym("rh"),
              al_sym("fd"),
              al_sym("ln"),
              al_sym("bufs_arr"),
              al_sym("offs_arr"),
              al_sym("lens_arr"),
              int64_t{0},
              int64_t{0}
            )
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
        sexp(
          al_sym("progn"),
          sexp(
            al_sym("if"),
            sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
            sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("mm_ptr"), int64_t{24576})
          ),
          sexp(al_sym("call-void"), "rt_w1s_io_err"),
          sexp(al_sym("ret"), sexp(nullptr))
        )
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("ui"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("ui"), al_sym("ln")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out_p2"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out_v")), int64_t{5}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("u8v2"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("out_p2")),
                  sexp(al_sym("*"), al_sym("ui"), int64_t{8})
                )
              ),
              sexp(
                al_sym("actual"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(al_sym("+"), al_sym("lens_arr"), sexp(al_sym("*"), al_sym("ui"), int64_t{8}))
                  ),
                  int64_t{0}
                )
              )
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v2")), int64_t{5})
              ),
              int64_t{8},
              al_sym("actual")
            )
          ),
          sexp(al_sym("set!"), al_sym("ui"), sexp(al_sym("+"), al_sym("ui"), int64_t{1}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("!="), al_sym("use_mm"), int64_t{0}),
        sexp(al_sym("sys-void"), al_sym("munmap"), al_sym("mm_ptr"), int64_t{24576})
      ),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("si"), al_sym("i64"), int64_t{0})),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("si"), al_sym("ln")),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("out_p3"),
                al_sym("i64"),
                sexp(
                  al_sym("+"),
                  sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out_v")), int64_t{5}),
                  int64_t{16}
                )
              ),
              sexp(
                al_sym("u8v3"),
                al_sym("val"),
                sexp(
                  al_sym("load"),
                  al_sym("val"),
                  sexp(al_sym("i64->ptr"), al_sym("out_p3")),
                  sexp(al_sym("*"), al_sym("si"), int64_t{8})
                )
              ),
              sexp(
                al_sym("obj3"),
                al_sym("i64"),
                sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v3")), int64_t{5})
              ),
              sexp(
                al_sym("act"),
                al_sym("i64"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("obj3")),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("totb"),
                al_sym("i64"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("+"), sexp(al_sym("+"), int64_t{16}, al_sym("act")), int64_t{7}),
                  int64_t{-8}
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("!="),
                al_sym("totb"),
                sexp(
                  al_sym("shr"),
                  sexp(
                    al_sym("load"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), al_sym("obj3")),
                    int64_t{0}
                  ),
                  int64_t{8}
                )
              ),
              sexp(
                al_sym("let*"),
                sexp(
                  sexp(al_sym("p"), al_sym("i64"), sexp(al_sym("call"), "rt_alloc", al_sym("totb"))),
                  sexp(al_sym("pp"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("p")))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("pp"),
                  int64_t{0},
                  sexp(al_sym("or"), sexp(al_sym("shl"), al_sym("totb"), int64_t{8}), int64_t{248})
                ),
                sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), int64_t{8}, al_sym("act")),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("act"), int64_t{0}),
                  sexp(
                    al_sym("progn"),
                    sexp(al_sym("store"), al_sym("i64"), al_sym("pp"), sexp(al_sym("-"), al_sym("totb"), int64_t{8}), int64_t{0}),
                    sexp(al_sym("memcpy"), sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("p"), int64_t{16})), sexp(al_sym("i64->ptr"), sexp(al_sym("+"), sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("u8v3")), int64_t{5}), int64_t{16})), al_sym("act"))
                  )
                ),
                sexp(
                  al_sym("let"),
                  sexp(
                    sexp(al_sym("nv"), al_sym("val"), sexp(al_sym("i64->val"), sexp(al_sym("or"), al_sym("p"), int64_t{5}))),
                    sexp(al_sym("slot_addr"), al_sym("i64"), sexp(al_sym("+"), sexp(al_sym("+"), sexp(al_sym("-"), sexp(al_sym("val->i64"), al_sym("out_v")), int64_t{5}), int64_t{16}), sexp(al_sym("*"), al_sym("si"), int64_t{8})))
                  ),
                  sexp(
                    al_sym("call-void"),
                    "rt_rem_slot",
                    al_sym("slot_addr"),
                    sexp(al_sym("val->i64"), al_sym("nv"))
                  )
                )
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
        )
      ),
      sexp(al_sym("ret"), al_sym("out_v"))
    )
  ))))))));
}

/// uring-batch-pread-u8: GC-safe batch pread via real io_uring (with pread64 fallback).
[[nodiscard]] AlVal xa_air_rt_w1u_uring_batch_pread_u8_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_uring_batch_pread_u8",
    sexp(
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("lens_v"), al_sym("val")),
      sexp(al_sym("offs_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
        int64_t{0}
      ),
      sexp(
        al_sym("progn"),
        sexp(al_sym("call-void"), "rt_err_not_num"),
        sexp(al_sym("ret"), sexp(nullptr))
      )
    ),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("call"),
        "rt_w1u_pread_impl",
        int64_t{0},
        al_sym("fd_v"),
        al_sym("lens_v"),
        al_sym("offs_v")
      )
    )
  );
}

/// Acquire the uring slot-table spinlock.
[[nodiscard]] AlVal xa_air_rt_w1u_uring_lock_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_uring_lock",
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
          sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_uring_tab"))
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
      )
    )
  );
}

/// Release the uring slot-table spinlock.
[[nodiscard]] AlVal xa_air_rt_w1u_uring_unlock_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_uring_unlock",
    nullptr,
    al_sym("->"),
    nullptr,
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("store-rel"),
      al_sym("i64"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("sym-addr"), "rt_uring_tab")),
      int64_t{0},
      int64_t{0}
    )
  );
}

/// Uring slot base address: rt_uring_tab + 8 + slot * 128.
[[nodiscard]] AlVal xa_air_rt_w1u_uring_slot_addr_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_uring_slot_addr",
    sexp(sexp(al_sym("idx"), al_sym("i64"))),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("ret"),
      sexp(
        al_sym("+"),
        sexp(al_sym("+"), sexp(al_sym("sym-addr"), "rt_uring_tab"), int64_t{8}),
        sexp(al_sym("shl"), al_sym("idx"), int64_t{7})
      )
    )
  );
}

/// uring-open: set up and mmap a persistent io_uring ring once (with transparent fallback on ENOSYS/EPERM).
/// Slot layout (128B): [0]state [8]gen [16]busy [24]ring_fd (-1: pwrite64/pread64 fallback) [32..120] the
/// rt_w1u_ring_setup info block (all zero for a fallback slot).
[[nodiscard]] AlVal xa_air_rt_w1u_uring_open_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_uring_open",
    sexp(sexp(al_sym("entries_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("entries_v")), int64_t{7}),
        int64_t{0}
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
        sexp(
          al_sym("entries"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("entries_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<"), al_sym("entries"), int64_t{1}),
          sexp(al_sym(">"), al_sym("entries"), int64_t{1024})
        ),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
        )
      ),
      sexp(al_sym("call-void"), "rt_w1u_uring_lock"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(al_sym("slot_idx"), al_sym("i64"), int64_t{-1}),
          sexp(al_sym("si"), al_sym("i64"), int64_t{0})
        ),
        sexp(
          al_sym("while"),
          sexp(al_sym("<"), al_sym("si"), int64_t{64}),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("sa"),
                al_sym("i64"),
                sexp(al_sym("call"), "rt_w1u_uring_slot_addr", al_sym("si"))
              )
            ),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{0}),
                int64_t{0}
              ),
              sexp(
                al_sym("progn"),
                sexp(al_sym("set!"), al_sym("slot_idx"), al_sym("si")),
                sexp(al_sym("break"))
              )
            )
          ),
          sexp(al_sym("set!"), al_sym("si"), sexp(al_sym("+"), al_sym("si"), int64_t{1}))
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("slot_idx"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
            sexp(
              al_sym("ret"),
              sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-24}, int64_t{3}))
            )
          )
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sa"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1u_uring_slot_addr", al_sym("slot_idx"))
            ),
            sexp(
              al_sym("new_gen"),
              al_sym("i64"),
              sexp(
                al_sym("+"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{8}),
                int64_t{1}
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sa")),
            int64_t{0},
            int64_t{1}
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sa")),
            int64_t{8},
            al_sym("new_gen")
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sa")),
            int64_t{16},
            int64_t{0}
          ),
          sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96}))),
            sexp(
              al_sym("memset"),
              al_sym("info"),
              sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
              int64_t{96}
            ),
            sexp(
              al_sym("let"),
              sexp(
                sexp(
                  al_sym("ring_fd"),
                  al_sym("i64"),
                  sexp(
                    al_sym("call"),
                    "rt_w1u_ring_setup",
                    al_sym("entries"),
                    sexp(al_sym("ptr->i64"), al_sym("info"))
                  )
                )
              ),
              sexp(al_sym("call-void"), "rt_w1u_uring_lock"),
              sexp(
                al_sym("let"),
                sexp(
                  sexp(
                    al_sym("sa2"),
                    al_sym("i64"),
                    sexp(al_sym("call"), "rt_w1u_uring_slot_addr", al_sym("slot_idx"))
                  ),
                  sexp(al_sym("k"), al_sym("i64"), int64_t{0})
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sa2")),
                  int64_t{24},
                  sexp(
                    al_sym("if"),
                    sexp(al_sym("<"), al_sym("ring_fd"), int64_t{0}),
                    int64_t{-1},
                    al_sym("ring_fd")
                  )
                ),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("k"), int64_t{96}),
                  sexp(
                    al_sym("store"),
                    al_sym("i64"),
                    sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sa2"), int64_t{32})),
                    al_sym("k"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("info"), al_sym("k"))
                  ),
                  sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), al_sym("sa2")),
                  int64_t{0},
                  int64_t{2}
                ),
                sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
                sexp(
                  al_sym("ret"),
                  sexp(
                    al_sym("fix-word"),
                    sexp(
                      al_sym("shl"),
                      sexp(
                        al_sym("or"),
                        sexp(al_sym("shl"), al_sym("new_gen"), int64_t{8}),
                        al_sym("slot_idx")
                      ),
                      int64_t{3}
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

/// uring-close: transition state=3 (closing), wait for busy==0, preserve gen, unmap/close outside lock.
[[nodiscard]] AlVal xa_air_rt_w1u_uring_close_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_uring_close",
    sexp(sexp(al_sym("handle_v"), al_sym("val"))),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("!="),
        sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{7}),
        int64_t{0}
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
        sexp(
          al_sym("handle"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("handle_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("handle"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("slot_idx"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("handle"), int64_t{255})
          ),
          sexp(
            al_sym("handle_gen"),
            al_sym("i64"),
            sexp(al_sym("shr"), al_sym("handle"), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("u>="), al_sym("slot_idx"), int64_t{64}),
          sexp(
            al_sym("ret"),
            sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
          )
        ),
        sexp(al_sym("call-void"), "rt_w1u_uring_lock"),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(
              al_sym("sa"),
              al_sym("i64"),
              sexp(al_sym("call"), "rt_w1u_uring_slot_addr", al_sym("slot_idx"))
            ),
            sexp(
              al_sym("state"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{0})
            ),
            sexp(
              al_sym("gen"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{8})
            )
          ),
          sexp(
            al_sym("if"),
            sexp(
              al_sym("or"),
              sexp(al_sym("!="), al_sym("state"), int64_t{2}),
              sexp(al_sym("!="), al_sym("gen"), al_sym("handle_gen"))
            ),
            sexp(
              al_sym("progn"),
              sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
              sexp(
                al_sym("ret"),
                sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            sexp(al_sym("i64->ptr"), al_sym("sa")),
            int64_t{0},
            int64_t{3}
          ),
          sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), int64_t{1}, int64_t{1}),
            sexp(al_sym("call-void"), "rt_w1u_uring_lock"),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{16}),
                int64_t{0}
              ),
              sexp(al_sym("break"))
            ),
            sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
            sexp(al_sym("spin-hint"))
          ),
          sexp(
            al_sym("let*"),
            sexp(
              sexp(
                al_sym("ring_fd"),
                al_sym("i64"),
                sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{24})
              ),
              sexp(al_sym("info"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{96})),
              sexp(al_sym("k"), al_sym("i64"), int64_t{0})
            ),
            sexp(
              al_sym("while"),
              sexp(al_sym("<"), al_sym("k"), int64_t{96}),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                al_sym("info"),
                al_sym("k"),
                sexp(
                  al_sym("load"),
                  al_sym("i64"),
                  sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sa"), int64_t{32})),
                  al_sym("k")
                )
              ),
              sexp(
                al_sym("store"),
                al_sym("i64"),
                sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("sa"), int64_t{32})),
                al_sym("k"),
                int64_t{0}
              ),
              sexp(al_sym("set!"), al_sym("k"), sexp(al_sym("+"), al_sym("k"), int64_t{8}))
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sa")),
              int64_t{0},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sa")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sa")),
              int64_t{24},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
            sexp(
              al_sym("call-void"),
              "rt_w1u_ring_unmap",
              al_sym("ring_fd"),
              sexp(al_sym("ptr->i64"), al_sym("info"))
            ),
            sexp(al_sym("ret"), sexp(al_sym("fix-word"), int64_t{0}))
          )
        )
      )
    )
  );
}

/// Internal: drain every posted CQE into the chunk described by cx (layout at rt_w1u_ring_chunk). A CQE whose user_data
/// is not an unreaped ring position of this chunk is consumed but never credited and fails the batch with -EIO. A
/// credited write finishes a short completion with pwrite64; a read finishes a short read before EOF with pread64 and
/// stores its final length. Ring counters are u32, so the head wraps modulo 2^32.
[[nodiscard]] AlVal xa_air_rt_w1u_ring_reap_routine() {
  return sexp(al_sym("routine"), "rt_w1u_ring_reap", sexp(sexp(al_sym("rp"), al_sym("i64")), sexp(al_sym("cxp"), al_sym("i64"))), al_sym("->"), nullptr, sexp(al_sym("attrs"), al_sym("noguard")), sexp(al_sym("let*"), sexp(
    sexp(al_sym("r"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rp"))),
    sexp(al_sym("cx"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cxp"))),
    sexp(
      al_sym("cq_ptr"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{40})
    ),
    sexp(
      al_sym("pcq1"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{48})
    ),
    sexp(
      al_sym("head_p"),
      al_sym("ptr"),
      sexp(
        al_sym("i64->ptr"),
        sexp(
          al_sym("+"),
          al_sym("cq_ptr"),
          sexp(
            al_sym("shr"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{32}),
            int64_t{32}
          )
        )
      )
    ),
    sexp(
      al_sym("cqes"),
      al_sym("i64"),
      sexp(
        al_sym("+"),
        al_sym("cq_ptr"),
        sexp(
          al_sym("and"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{56}),
          int64_t{4294967295LL}
        )
      )
    ),
    sexp(
      al_sym("cq_msk"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(
          al_sym("load"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("cq_ptr"), sexp(al_sym("shr"), al_sym("pcq1"), int64_t{32}))
          ),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("cq_tl"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(
          al_sym("load-acq"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              al_sym("cq_ptr"),
              sexp(al_sym("and"), al_sym("pcq1"), int64_t{4294967295LL})
            )
          ),
          int64_t{0}
        )
      )
    ),
    sexp(
      al_sym("cq_hd"),
      al_sym("i64"),
      sexp(
        al_sym("zext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("head_p"), int64_t{0})
      )
    ),
    sexp(
      al_sym("fd"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{0})
    ),
    sexp(
      al_sym("is_write"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{8})
    ),
    sexp(
      al_sym("pos0"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{40})
    ),
    sexp(
      al_sym("cnt"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{48})
    )
  ), sexp(al_sym("while"), sexp(al_sym("!="), al_sym("cq_hd"), al_sym("cq_tl")), sexp(al_sym("let*"), sexp(
    sexp(
      al_sym("cqe"),
      al_sym("ptr"),
      sexp(
        al_sym("i64->ptr"),
        sexp(
          al_sym("+"),
          al_sym("cqes"),
          sexp(al_sym("shl"), sexp(al_sym("and"), al_sym("cq_hd"), al_sym("cq_msk")), int64_t{4})
        )
      )
    ),
    sexp(
      al_sym("ud"),
      al_sym("i64"),
      sexp(al_sym("load"), al_sym("i64"), al_sym("cqe"), int64_t{0})
    ),
    sexp(
      al_sym("res"),
      al_sym("i64"),
      sexp(
        al_sym("sext"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i32"), al_sym("cqe"), int64_t{8})
      )
    ),
    sexp(
      al_sym("rel"),
      al_sym("i64"),
      sexp(
        al_sym("and"),
        sexp(al_sym("-"), al_sym("ud"), al_sym("pos0")),
        int64_t{4294967295LL}
      )
    )
  ), sexp(
    al_sym("if"),
    sexp(
      al_sym("or"),
      sexp(al_sym("u>"), al_sym("ud"), int64_t{4294967295LL}),
      sexp(al_sym("u>="), al_sym("rel"), al_sym("cnt"))
    ),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("=="),
        sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{72}),
        int64_t{0}
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{72}, int64_t{-5})
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("bit_p"),
          al_sym("ptr"),
          sexp(
            al_sym("i64->ptr"),
            sexp(
              al_sym("+"),
              sexp(al_sym("+"), al_sym("cxp"), int64_t{80}),
              sexp(al_sym("shl"), sexp(al_sym("shr"), al_sym("rel"), int64_t{6}), int64_t{3})
            )
          )
        ),
        sexp(
          al_sym("bit"),
          al_sym("i64"),
          sexp(al_sym("shl"), int64_t{1}, sexp(al_sym("and"), al_sym("rel"), int64_t{63}))
        )
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("!="),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("bit_p"), int64_t{0}),
            al_sym("bit")
          ),
          int64_t{0}
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("=="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{72}),
            int64_t{0}
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{72}, int64_t{-5})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("slot"), al_sym("i64"), sexp(al_sym("shl"), al_sym("rel"), int64_t{3})),
            sexp(
              al_sym("want"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{32}),
                    al_sym("slot")
                  )
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("buf"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{16}),
                    al_sym("slot")
                  )
                ),
                int64_t{0}
              )
            ),
            sexp(
              al_sym("foff"),
              al_sym("i64"),
              sexp(
                al_sym("load"),
                al_sym("i64"),
                sexp(
                  al_sym("i64->ptr"),
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{24}),
                    al_sym("slot")
                  )
                ),
                int64_t{0}
              )
            ),
            sexp(al_sym("done"), al_sym("i64"), al_sym("res"))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("bit_p"),
            int64_t{0},
            sexp(
              al_sym("or"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("bit_p"), int64_t{0}),
              al_sym("bit")
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cx"),
            int64_t{56},
            sexp(
              al_sym("+"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{56}),
              int64_t{1}
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("res"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("=="),
                sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{72}),
                int64_t{0}
              ),
              sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{72}, al_sym("res"))
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("!="), al_sym("is_write"), int64_t{0}),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("while"),
                  sexp(al_sym("<"), al_sym("done"), al_sym("want")),
                  sexp(
                    al_sym("let"),
                    sexp(
                      sexp(
                        al_sym("wrc"),
                        al_sym("i64"),
                        sexp(
                          al_sym("sys"),
                          al_sym("pwrite64"),
                          al_sym("fd"),
                          sexp(al_sym("+"), al_sym("buf"), al_sym("done")),
                          sexp(al_sym("-"), al_sym("want"), al_sym("done")),
                          sexp(al_sym("+"), al_sym("foff"), al_sym("done"))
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
                        sexp(
                          al_sym("if"),
                          sexp(al_sym("=="), sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{72}), int64_t{0}),
                          sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{72}, sexp(al_sym("if"), sexp(al_sym("<"), al_sym("wrc"), int64_t{0}), al_sym("wrc"), int64_t{-5}))
                        ),
                        sexp(al_sym("break"))
                      )
                    ),
                    sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("wrc")))
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  al_sym("cx"),
                  int64_t{64},
                  sexp(
                    al_sym("+"),
                    sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{64}),
                    al_sym("done")
                  )
                )
              ),
              sexp(
                al_sym("progn"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("res"), int64_t{0}),
                  sexp(
                    al_sym("while"),
                    sexp(al_sym("<"), al_sym("done"), al_sym("want")),
                    sexp(
                      al_sym("let"),
                      sexp(
                        sexp(
                          al_sym("rrc"),
                          al_sym("i64"),
                          sexp(al_sym("sys"), al_sym("pread64"), al_sym("fd"), sexp(al_sym("+"), al_sym("buf"), al_sym("done")), sexp(al_sym("-"), al_sym("want"), al_sym("done")), sexp(al_sym("+"), al_sym("foff"), al_sym("done")))
                        )
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("=="), al_sym("rrc"), int64_t{-4}),
                        sexp(al_sym("continue"))
                      ),
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("rrc"), int64_t{0}),
                        sexp(
                          al_sym("progn"),
                          sexp(al_sym("if"), sexp(al_sym("=="), sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{72}), int64_t{0}), sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{72}, al_sym("rrc"))),
                          sexp(al_sym("break"))
                        )
                      ),
                      sexp(al_sym("if"), sexp(al_sym("=="), al_sym("rrc"), int64_t{0}), sexp(al_sym("break"))),
                      sexp(al_sym("set!"), al_sym("done"), sexp(al_sym("+"), al_sym("done"), al_sym("rrc")))
                    )
                  )
                ),
                sexp(
                  al_sym("store"),
                  al_sym("i64"),
                  sexp(
                    al_sym("i64->ptr"),
                    sexp(
                      al_sym("+"),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{32}),
                      al_sym("slot")
                    )
                  ),
                  int64_t{0},
                  al_sym("done")
                )
              )
            )
          )
        )
      )
    )
  )), sexp(
    al_sym("set!"),
    al_sym("cq_hd"),
    sexp(
      al_sym("and"),
      sexp(al_sym("+"), al_sym("cq_hd"), int64_t{1}),
      int64_t{4294967295LL}
    )
  )), sexp(
    al_sym("store-rel"),
    al_sym("i32"),
    al_sym("head_p"),
    int64_t{0},
    sexp(al_sym("trunc"), al_sym("i32"), al_sym("cq_hd"))
  )));
}

/// Internal: publish one chunk at the kernel's SQ head and settle it, so it never leaves a published SQE or I/O in
/// flight. user_data is the SQE's ring position, so only this chunk's CQEs are credited. Consumption is read from the
/// kernel SQ head, not trusted from the io_uring_enter count: a short submission is resubmitted, EINTR/EAGAIN/ENOMEM/
/// EBUSY or no progress is retried up to 16 times, and any other submit error (or an exhausted budget) stops submission
/// and withdraws the unconsumed SQEs (tail = head). A failed wait backs off 1 ms and waits again, since the buffers stay
/// the kernel's until every consumed SQE is reaped. Returns bytes written (writes), 0 (reads) or the first error.
/// cx: [0]fd [8]is_write [16]bufs [24]offs [32]lens (this chunk's slices) [40]first ring position [48]count [56]reaped
/// [64]bytes written [72]first error [80..208) reaped bitmap (count <= 1024).
[[nodiscard]] AlVal xa_air_rt_w1u_ring_chunk_routine() {
  return sexp(al_sym("routine"), "rt_w1u_ring_chunk", sexp(
    sexp(al_sym("ring_fd"), al_sym("i64")),
    sexp(al_sym("rp"), al_sym("i64")),
    sexp(al_sym("cxp"), al_sym("i64"))
  ), al_sym("->"), sexp(al_sym("i64")), sexp(al_sym("attrs"), al_sym("noguard")), sexp(
    al_sym("let*"),
    sexp(
      sexp(al_sym("r"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("rp"))),
      sexp(al_sym("cx"), al_sym("ptr"), sexp(al_sym("i64->ptr"), al_sym("cxp"))),
      sexp(
        al_sym("sqes_ptr"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{0})
      ),
      sexp(
        al_sym("sq_ptr"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{16})
      ),
      sexp(
        al_sym("tail_p"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(
            al_sym("+"),
            al_sym("sq_ptr"),
            sexp(
              al_sym("and"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{24}),
              int64_t{4294967295LL}
            )
          )
        )
      ),
      sexp(
        al_sym("head_p"),
        al_sym("ptr"),
        sexp(
          al_sym("i64->ptr"),
          sexp(
            al_sym("+"),
            al_sym("sq_ptr"),
            sexp(
              al_sym("shr"),
              sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{56}),
              int64_t{32}
            )
          )
        )
      ),
      sexp(
        al_sym("sq_mask"),
        al_sym("i64"),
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
                al_sym("sq_ptr"),
                sexp(
                  al_sym("shr"),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{24}),
                  int64_t{32}
                )
              )
            ),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("sq_arr"),
        al_sym("i64"),
        sexp(
          al_sym("+"),
          al_sym("sq_ptr"),
          sexp(
            al_sym("and"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("r"), int64_t{32}),
            int64_t{4294967295LL}
          )
        )
      ),
      sexp(
        al_sym("fd"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{0})
      ),
      sexp(
        al_sym("op_code"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{8}),
            int64_t{0}
          ),
          int64_t{23},
          int64_t{22}
        )
      ),
      sexp(
        al_sym("bufs"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{16})
      ),
      sexp(
        al_sym("offs"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{24})
      ),
      sexp(
        al_sym("lens"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{32})
      ),
      sexp(
        al_sym("cnt"),
        al_sym("i64"),
        sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{48})
      ),
      sexp(
        al_sym("pos0"),
        al_sym("i64"),
        sexp(
          al_sym("zext"),
          al_sym("i64"),
          sexp(al_sym("load-acq"), al_sym("i32"), al_sym("head_p"), int64_t{0})
        )
      ),
      sexp(al_sym("ci"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("tries"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("stop"), al_sym("i64"), int64_t{0}),
      sexp(al_sym("ts"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{16}))
    ),
    sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{40}, al_sym("pos0")),
    sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{56}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{64}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{72}, int64_t{0}),
    sexp(
      al_sym("memset"),
      sexp(al_sym("i64->ptr"), sexp(al_sym("+"), al_sym("cxp"), int64_t{80})),
      sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
      int64_t{128}
    ),
    sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{0}, int64_t{0}),
    sexp(al_sym("store"), al_sym("i64"), al_sym("ts"), int64_t{8}, int64_t{1000000}),
    sexp(
      al_sym("while"),
      sexp(al_sym("<"), al_sym("ci"), al_sym("cnt")),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("pos"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(al_sym("+"), al_sym("pos0"), al_sym("ci")),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("idx"),
            al_sym("i64"),
            sexp(al_sym("and"), al_sym("pos"), al_sym("sq_mask"))
          ),
          sexp(
            al_sym("sqe"),
            al_sym("ptr"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("sqes_ptr"), sexp(al_sym("shl"), al_sym("idx"), int64_t{6}))
            )
          )
        ),
        sexp(
          al_sym("memset"),
          al_sym("sqe"),
          sexp(al_sym("trunc"), al_sym("i8"), int64_t{0}),
          int64_t{64}
        ),
        sexp(
          al_sym("store"),
          al_sym("i8"),
          al_sym("sqe"),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i8"), al_sym("op_code"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("sqe"),
          int64_t{4},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("fd"))
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sqe"),
          int64_t{8},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("offs"), sexp(al_sym("shl"), al_sym("ci"), int64_t{3}))
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          al_sym("sqe"),
          int64_t{16},
          sexp(
            al_sym("load"),
            al_sym("i64"),
            sexp(
              al_sym("i64->ptr"),
              sexp(al_sym("+"), al_sym("bufs"), sexp(al_sym("shl"), al_sym("ci"), int64_t{3}))
            ),
            int64_t{0}
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          al_sym("sqe"),
          int64_t{24},
          sexp(
            al_sym("trunc"),
            al_sym("i32"),
            sexp(
              al_sym("load"),
              al_sym("i64"),
              sexp(
                al_sym("i64->ptr"),
                sexp(al_sym("+"), al_sym("lens"), sexp(al_sym("shl"), al_sym("ci"), int64_t{3}))
              ),
              int64_t{0}
            )
          )
        ),
        sexp(al_sym("store"), al_sym("i64"), al_sym("sqe"), int64_t{32}, al_sym("pos")),
        sexp(
          al_sym("store"),
          al_sym("i32"),
          sexp(
            al_sym("i64->ptr"),
            sexp(al_sym("+"), al_sym("sq_arr"), sexp(al_sym("shl"), al_sym("idx"), int64_t{2}))
          ),
          int64_t{0},
          sexp(al_sym("trunc"), al_sym("i32"), al_sym("idx"))
        )
      ),
      sexp(al_sym("set!"), al_sym("ci"), sexp(al_sym("+"), al_sym("ci"), int64_t{1}))
    ),
    sexp(
      al_sym("store-rel"),
      al_sym("i32"),
      al_sym("tail_p"),
      int64_t{0},
      sexp(al_sym("trunc"), al_sym("i32"), sexp(al_sym("+"), al_sym("pos0"), al_sym("cnt")))
    ),
    sexp(
      al_sym("while"),
      sexp(al_sym("=="), int64_t{1}, int64_t{1}),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("done0"),
            al_sym("i64"),
            sexp(
              al_sym("and"),
              sexp(
                al_sym("-"),
                sexp(
                  al_sym("zext"),
                  al_sym("i64"),
                  sexp(al_sym("load-acq"), al_sym("i32"), al_sym("head_p"), int64_t{0})
                ),
                al_sym("pos0")
              ),
              int64_t{4294967295LL}
            )
          ),
          sexp(
            al_sym("reaped0"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{56})
          ),
          sexp(
            al_sym("inflight"),
            al_sym("i64"),
            sexp(al_sym("-"), al_sym("done0"), al_sym("reaped0"))
          ),
          sexp(
            al_sym("to_sub"),
            al_sym("i64"),
            sexp(
              al_sym("if"),
              sexp(al_sym("=="), al_sym("stop"), int64_t{0}),
              sexp(al_sym("-"), al_sym("cnt"), al_sym("done0")),
              int64_t{0}
            )
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("and"),
            sexp(al_sym("<="), al_sym("inflight"), int64_t{0}),
            sexp(al_sym("=="), al_sym("to_sub"), int64_t{0})
          ),
          sexp(al_sym("break"))
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("erc"),
              al_sym("i64"),
              sexp(
                al_sym("sys"),
                al_sym("io_uring_enter"),
                al_sym("ring_fd"),
                al_sym("to_sub"),
                sexp(
                  al_sym("if"),
                  sexp(al_sym(">"), al_sym("to_sub"), int64_t{0}),
                  sexp(al_sym("-"), al_sym("cnt"), al_sym("reaped0")),
                  al_sym("inflight")
                ),
                int64_t{1},
                int64_t{0},
                int64_t{0}
              )
            )
          ),
          sexp(al_sym("call-void"), "rt_w1u_ring_reap", al_sym("rp"), al_sym("cxp")),
          sexp(
            al_sym("if"),
            sexp(al_sym(">"), al_sym("to_sub"), int64_t{0}),
            sexp(
              al_sym("if"),
              sexp(
                al_sym("or"),
                sexp(
                  al_sym("!="),
                  sexp(
                    al_sym("and"),
                    sexp(
                      al_sym("-"),
                      sexp(
                        al_sym("zext"),
                        al_sym("i64"),
                        sexp(al_sym("load-acq"), al_sym("i32"), al_sym("head_p"), int64_t{0})
                      ),
                      al_sym("pos0")
                    ),
                    int64_t{4294967295LL}
                  ),
                  al_sym("done0")
                ),
                sexp(
                  al_sym("!="),
                  sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{56}),
                  al_sym("reaped0")
                )
              ),
              sexp(al_sym("set!"), al_sym("tries"), int64_t{0}),
              sexp(
                al_sym("if"),
                sexp(
                  al_sym("and"),
                  sexp(al_sym("<"), al_sym("tries"), int64_t{16}),
                  sexp(
                    al_sym("or"),
                    sexp(al_sym(">="), al_sym("erc"), int64_t{0}),
                    sexp(al_sym("=="), al_sym("erc"), int64_t{-4}),
                    sexp(al_sym("=="), al_sym("erc"), int64_t{-11}),
                    sexp(al_sym("=="), al_sym("erc"), int64_t{-12}),
                    sexp(al_sym("=="), al_sym("erc"), int64_t{-16})
                  )
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("tries"), sexp(al_sym("+"), al_sym("tries"), int64_t{1})),
                  sexp(al_sym("sys-void"), al_sym("sched_yield"))
                ),
                sexp(
                  al_sym("progn"),
                  sexp(al_sym("set!"), al_sym("stop"), int64_t{1}),
                  sexp(
                    al_sym("if"),
                    sexp(
                      al_sym("=="),
                      sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{72}),
                      int64_t{0}
                    ),
                    sexp(
                      al_sym("store"),
                      al_sym("i64"),
                      al_sym("cx"),
                      int64_t{72},
                      sexp(
                        al_sym("if"),
                        sexp(al_sym("<"), al_sym("erc"), int64_t{0}),
                        al_sym("erc"),
                        int64_t{-11}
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
                sexp(al_sym("<"), al_sym("erc"), int64_t{0}),
                sexp(al_sym("!="), al_sym("erc"), int64_t{-4})
              ),
              sexp(
                al_sym("sys-void"),
                al_sym("nanosleep"),
                sexp(al_sym("ptr->i64"), al_sym("ts")),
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
          al_sym("khead"),
          al_sym("i64"),
          sexp(
            al_sym("zext"),
            al_sym("i64"),
            sexp(al_sym("load-acq"), al_sym("i32"), al_sym("head_p"), int64_t{0})
          )
        ),
        sexp(
          al_sym("err"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{72})
        )
      ),
      sexp(
        al_sym("store-rel"),
        al_sym("i32"),
        al_sym("tail_p"),
        int64_t{0},
        sexp(al_sym("trunc"), al_sym("i32"), al_sym("khead"))
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("<"), al_sym("err"), int64_t{0}),
          al_sym("err"),
          sexp(al_sym("load"), al_sym("i64"), al_sym("cx"), int64_t{64})
        )
      )
    )
  ));
}

/// Internal: run a batch on a mapped ring (rp: rt_w1u_ring_setup info block) in chunks of at most min(sq_entries, 1024)
/// SQEs, each settled by rt_w1u_ring_chunk, so a failed io_uring_enter leaves neither a stale SQE for the next batch
/// nor I/O in flight on the caller's buffers. ring_fd<0 falls back to pwrite64/pread64. Returns bytes written (writes),
/// 0 (reads) or a negative errno.
[[nodiscard]] AlVal xa_air_rt_w1u_ring_exec_mapped_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_ring_exec_mapped",
    sexp(
      sexp(al_sym("ring_fd"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("bufs_arr"), al_sym("i64")),
      sexp(al_sym("offs_arr"), al_sym("i64")),
      sexp(al_sym("lens_arr"), al_sym("i64")),
      sexp(al_sym("do_sync"), al_sym("i64")),
      sexp(al_sym("is_write"), al_sym("i64")),
      sexp(al_sym("rp"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("if"),
      sexp(al_sym("u>"), al_sym("fd"), int64_t{2147483647}),
      sexp(al_sym("ret"), int64_t{-9})
    ),
    sexp(
      al_sym("if"),
      sexp(al_sym("<"), al_sym("ring_fd"), int64_t{0}),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_write"), int64_t{0}),
          sexp(
            al_sym("call"),
            "rt_w1u_pwrite_fallback",
            al_sym("fd"),
            al_sym("n"),
            al_sym("bufs_arr"),
            al_sym("offs_arr"),
            al_sym("lens_arr"),
            al_sym("do_sync")
          ),
          sexp(
            al_sym("call"),
            "rt_w1u_pread_fallback",
            al_sym("fd"),
            al_sym("n"),
            al_sym("bufs_arr"),
            al_sym("lens_arr"),
            al_sym("offs_arr")
          )
        )
      )
    ),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(
          al_sym("sq_entries"),
          al_sym("i64"),
          sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("rp")), int64_t{8})
        ),
        sexp(
          al_sym("max_chunk"),
          al_sym("i64"),
          sexp(
            al_sym("if"),
            sexp(al_sym("u>"), al_sym("sq_entries"), int64_t{1024}),
            int64_t{1024},
            al_sym("sq_entries")
          )
        ),
        sexp(al_sym("cx"), al_sym("ptr"), sexp(al_sym("alloca"), int64_t{208})),
        sexp(al_sym("total"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("err_rc"), al_sym("i64"), int64_t{0}),
        sexp(al_sym("base_i"), al_sym("i64"), int64_t{0})
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("max_chunk"), int64_t{0}),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{0}, al_sym("fd")),
      sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{8}, al_sym("is_write")),
      sexp(
        al_sym("while"),
        sexp(
          al_sym("and"),
          sexp(al_sym("<"), al_sym("base_i"), al_sym("n")),
          sexp(al_sym("=="), al_sym("err_rc"), int64_t{0})
        ),
        sexp(
          al_sym("let*"),
          sexp(
            sexp(al_sym("chunk"), al_sym("i64"), sexp(al_sym("-"), al_sym("n"), al_sym("base_i"))),
            sexp(
              al_sym("cnt"),
              al_sym("i64"),
              sexp(
                al_sym("if"),
                sexp(al_sym("u>"), al_sym("chunk"), al_sym("max_chunk")),
                al_sym("max_chunk"),
                al_sym("chunk")
              )
            )
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cx"),
            int64_t{16},
            sexp(al_sym("+"), al_sym("bufs_arr"), sexp(al_sym("shl"), al_sym("base_i"), int64_t{3}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cx"),
            int64_t{24},
            sexp(al_sym("+"), al_sym("offs_arr"), sexp(al_sym("shl"), al_sym("base_i"), int64_t{3}))
          ),
          sexp(
            al_sym("store"),
            al_sym("i64"),
            al_sym("cx"),
            int64_t{32},
            sexp(al_sym("+"), al_sym("lens_arr"), sexp(al_sym("shl"), al_sym("base_i"), int64_t{3}))
          ),
          sexp(al_sym("store"), al_sym("i64"), al_sym("cx"), int64_t{48}, al_sym("cnt")),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1u_ring_chunk",
                  al_sym("ring_fd"),
                  al_sym("rp"),
                  sexp(al_sym("ptr->i64"), al_sym("cx"))
                )
              )
            ),
            sexp(
              al_sym("if"),
              sexp(al_sym("<"), al_sym("rc"), int64_t{0}),
              sexp(al_sym("set!"), al_sym("err_rc"), al_sym("rc")),
              sexp(al_sym("set!"), al_sym("total"), sexp(al_sym("+"), al_sym("total"), al_sym("rc")))
            )
          ),
          sexp(
            al_sym("set!"),
            al_sym("base_i"),
            sexp(al_sym("+"), al_sym("base_i"), al_sym("cnt"))
          )
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<"), al_sym("err_rc"), int64_t{0}),
        sexp(al_sym("ret"), al_sym("err_rc"))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("and"),
          sexp(al_sym("!="), al_sym("is_write"), int64_t{0}),
          sexp(al_sym("!="), al_sym("do_sync"), int64_t{0})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("frc"), al_sym("i64"), int64_t{-4})),
          sexp(
            al_sym("while"),
            sexp(al_sym("=="), al_sym("frc"), int64_t{-4}),
            sexp(
              al_sym("set!"),
              al_sym("frc"),
              sexp(al_sym("sys"), al_sym("fdatasync"), al_sym("fd"))
            )
          ),
          sexp(
            al_sym("if"),
            sexp(al_sym("<"), al_sym("frc"), int64_t{0}),
            sexp(al_sym("ret"), al_sym("frc"))
          )
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("if"),
          sexp(al_sym("!="), al_sym("is_write"), int64_t{0}),
          al_sym("total"),
          int64_t{0}
        )
      )
    )
  );
}

/// Internal: validate handle & gen, acquire busy=1 (rejecting -EBUSY if busy), execute mapped ring, release busy=0.
/// noguard: zero GC allocations and zero traps can ever occur while busy==1!
[[nodiscard]] AlVal xa_air_rt_w1u_ring_acquire_exec_routine() {
  return sexp(
    al_sym("routine"),
    "rt_w1u_ring_acquire_exec",
    sexp(
      sexp(al_sym("rh"), al_sym("i64")),
      sexp(al_sym("fd"), al_sym("i64")),
      sexp(al_sym("n"), al_sym("i64")),
      sexp(al_sym("bufs_arr"), al_sym("i64")),
      sexp(al_sym("offs_arr"), al_sym("i64")),
      sexp(al_sym("lens_arr"), al_sym("i64")),
      sexp(al_sym("do_sync"), al_sym("i64")),
      sexp(al_sym("is_write"), al_sym("i64"))
    ),
    al_sym("->"),
    sexp(al_sym("i64")),
    sexp(al_sym("attrs"), al_sym("noguard")),
    sexp(
      al_sym("let*"),
      sexp(
        sexp(al_sym("slot_idx"), al_sym("i64"), sexp(al_sym("and"), al_sym("rh"), int64_t{255})),
        sexp(al_sym("handle_gen"), al_sym("i64"), sexp(al_sym("shr"), al_sym("rh"), int64_t{8}))
      ),
      sexp(
        al_sym("if"),
        sexp(
          al_sym("or"),
          sexp(al_sym("<="), al_sym("rh"), int64_t{0}),
          sexp(al_sym("u>="), al_sym("slot_idx"), int64_t{64})
        ),
        sexp(al_sym("ret"), int64_t{-22})
      ),
      sexp(al_sym("call-void"), "rt_w1u_uring_lock"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            al_sym("sa"),
            al_sym("i64"),
            sexp(al_sym("call"), "rt_w1u_uring_slot_addr", al_sym("slot_idx"))
          ),
          sexp(
            al_sym("state"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{0})
          ),
          sexp(
            al_sym("gen"),
            al_sym("i64"),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{8})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("or"),
            sexp(al_sym("!="), al_sym("state"), int64_t{2}),
            sexp(al_sym("!="), al_sym("gen"), al_sym("handle_gen"))
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
            sexp(al_sym("ret"), int64_t{-22})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(
            al_sym("!="),
            sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{16}),
            int64_t{0}
          ),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
            sexp(al_sym("ret"), int64_t{-16})
          )
        ),
        sexp(
          al_sym("if"),
          sexp(al_sym("=="), al_sym("n"), int64_t{0}),
          sexp(
            al_sym("progn"),
            sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
            sexp(al_sym("ret"), int64_t{0})
          )
        ),
        sexp(
          al_sym("store"),
          al_sym("i64"),
          sexp(al_sym("i64->ptr"), al_sym("sa")),
          int64_t{16},
          int64_t{1}
        ),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              al_sym("ring_fd"),
              al_sym("i64"),
              sexp(al_sym("load"), al_sym("i64"), sexp(al_sym("i64->ptr"), al_sym("sa")), int64_t{24})
            )
          ),
          sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(
                al_sym("rc"),
                al_sym("i64"),
                sexp(
                  al_sym("call"),
                  "rt_w1u_ring_exec_mapped",
                  al_sym("ring_fd"),
                  al_sym("fd"),
                  al_sym("n"),
                  al_sym("bufs_arr"),
                  al_sym("offs_arr"),
                  al_sym("lens_arr"),
                  al_sym("do_sync"),
                  al_sym("is_write"),
                  sexp(al_sym("+"), al_sym("sa"), int64_t{32})
                )
              )
            ),
            sexp(al_sym("call-void"), "rt_w1u_uring_lock"),
            sexp(
              al_sym("store"),
              al_sym("i64"),
              sexp(al_sym("i64->ptr"), al_sym("sa")),
              int64_t{16},
              int64_t{0}
            ),
            sexp(al_sym("call-void"), "rt_w1u_uring_unlock"),
            sexp(al_sym("ret"), al_sym("rc"))
          )
        )
      )
    )
  );
}

/// uring-ring-pwrite-sync: submit batch writes directly on a persistent mapped io_uring ring handle.
[[nodiscard]] AlVal xa_air_rt_w1u_uring_ring_pwrite_sync_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_uring_ring_pwrite_sync",
    sexp(
      sexp(al_sym("rh_v"), al_sym("val")),
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("bufs_v"), al_sym("val")),
      sexp(al_sym("offs_v"), al_sym("val")),
      sexp(al_sym("sync_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{4}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rh_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("sync_v")), int64_t{7}),
          int64_t{0}
        )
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
        sexp(
          al_sym("rh"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rh_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("rh"), int64_t{0}),
        sexp(
          al_sym("ret"),
          sexp(al_sym("fix-word"), sexp(al_sym("shl"), int64_t{-22}, int64_t{3}))
        )
      ),
      sexp(
        al_sym("ret"),
        sexp(
          al_sym("call"),
          "rt_w1u_pwrite_impl",
          al_sym("rh"),
          al_sym("fd_v"),
          al_sym("bufs_v"),
          al_sym("offs_v"),
          al_sym("sync_v")
        )
      )
    )
  );
}

/// uring-ring-pread-u8: submit batch reads directly on a persistent mapped io_uring ring handle.
[[nodiscard]] AlVal xa_air_rt_w1u_uring_ring_pread_u8_routine() {
  return sexp(
    al_sym("routine"),
    "rt_b_uring_ring_pread_u8",
    sexp(
      sexp(al_sym("rh_v"), al_sym("val")),
      sexp(al_sym("fd_v"), al_sym("val")),
      sexp(al_sym("lens_v"), al_sym("val")),
      sexp(al_sym("offs_v"), al_sym("val"))
    ),
    al_sym("->"),
    sexp(al_sym("val")),
    sexp(al_sym("call-void"), "rt_w1s_chk_cap", int64_t{2}),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("or"),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("rh_v")), int64_t{7}),
          int64_t{0}
        ),
        sexp(
          al_sym("!="),
          sexp(al_sym("and"), sexp(al_sym("val->i64"), al_sym("fd_v")), int64_t{7}),
          int64_t{0}
        )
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
        sexp(
          al_sym("rh"),
          al_sym("i64"),
          sexp(al_sym("sar"), sexp(al_sym("val->i64"), al_sym("rh_v")), int64_t{3})
        )
      ),
      sexp(
        al_sym("if"),
        sexp(al_sym("<="), al_sym("rh"), int64_t{0}),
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
          "rt_w1u_pread_impl",
          al_sym("rh"),
          al_sym("fd_v"),
          al_sym("lens_v"),
          al_sym("offs_v")
        )
      )
    )
  );
}

/// Assembles all uring/mmap routines for the runtime linker.
[[nodiscard]] AlVal xa_air_rt_w1u_routines() {
  return al_list(
    xa_air_rt_w1u_lock_routine(),
    xa_air_rt_w1u_unlock_routine(),
    xa_air_rt_w1u_slot_addr_routine(),
    xa_air_rt_w1u_fd_mmap_ro_routine(),
    xa_air_rt_w1u_handle_decode_routine(),
    xa_air_rt_w1u_fd_munmap_routine(),
    xa_air_rt_w1u_fd_mmap_len_routine(),
    xa_air_rt_w1u_check_range_routine(),
    xa_air_rt_w1u_acquire_reader_routine(),
    xa_air_rt_w1u_release_reader_routine(),
    xa_air_rt_w1u_fd_mmap_read_u8_routine(),
    xa_air_rt_w1u_fd_mmap_read_i64_routine(),
    xa_air_rt_w1u_fd_mmap_read_i64_vec_routine(),
    xa_air_rt_w1u_fd_mmap_read_f64_vec_routine(),
    xa_air_rt_w1u_mmap_read_vec4_routine(),
    xa_air_rt_w1u_fd_mmap_read_i32_vec_routine(),
    xa_air_rt_w1u_fd_mmap_read_f32_vec_routine(),
    xa_air_rt_w1u_uring_probe_routine(),
    xa_air_rt_w1u_pwrite_fallback_routine(),
    xa_air_rt_w1u_pread_fallback_routine(),
    xa_air_rt_w1u_ring_setup_routine(),
    xa_air_rt_w1u_ring_unmap_routine(),
    xa_air_rt_w1u_uring_submit_routine(),
    xa_air_rt_w1u_check_vec_routine(),
    xa_air_rt_w1u_pwrite_impl_routine(),
    xa_air_rt_w1u_uring_batch_pwrite_routine(),
    xa_air_rt_w1u_pread_impl_routine(),
    xa_air_rt_w1u_uring_batch_pread_u8_routine(),
    xa_air_rt_w1u_uring_lock_routine(),
    xa_air_rt_w1u_uring_unlock_routine(),
    xa_air_rt_w1u_uring_slot_addr_routine(),
    xa_air_rt_w1u_uring_open_routine(),
    xa_air_rt_w1u_uring_close_routine(),
    xa_air_rt_w1u_ring_reap_routine(),
    xa_air_rt_w1u_ring_chunk_routine(),
    xa_air_rt_w1u_ring_exec_mapped_routine(),
    xa_air_rt_w1u_ring_acquire_exec_routine(),
    xa_air_rt_w1u_uring_ring_pwrite_sync_routine(),
    xa_air_rt_w1u_uring_ring_pread_u8_routine()
  );
}

