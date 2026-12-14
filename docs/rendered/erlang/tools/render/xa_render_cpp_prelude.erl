% [Alien pure view (erlang) | 33 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_cpp_prelude_code/1, xar_cpp_ident_byte_p/1, xar_cpp_scan_ident_end/3, xar_cpp_scan_al_loop/5, xar_cpp_scan_altypes_loop/5, xar_cpp_render_prelude/1, xar_cpp_has_in_either/3, xar_cpp_render_includes/2, xar_cpp_render_banner/1, xar_cpp_record_decl_type/3, xar_cpp_extract_field_tys/2, xar_cpp_prescan_struct_accs/6, xar_cpp_put_pred/4, xar_cpp_prescan_scope_types/2, xar_cpp_prescan_data_variants/10, xar_cpp_prescan_extras_loop/7, xar_cpp_prescan_extras/5, xar_render_cpp_program_full/4, xar_render_cpp_program/3, xar_render_cpp_program_src/3]).

%% Declare foundational C++20 value types selected by the dependency set.
% local
% -spec xar_cpp_prelude_base_types(map()) -> string().
xar_cpp_prelude_base_types(Used) ->
    xar_cge_m_prelude(
        Used,
        (("AlSym")("al_sym"))("struct AlSym {\n", "  std::string name;\n", "  bool operator==(const AlSym&) const = default;\n", "};\n", "template <> struct std::hash<AlSym> {\n", "  std::size_t operator()(const AlSym& s) const noexcept { return std::hash<std::string>{}(s.name); }\n", "};\n\n"),
        ("AlPid")("template <typename M = void>\n", "struct AlPid {\n", "  int64_t id{};\n", "  AlPid() = default;\n", "  AlPid(int64_t v) : id(v) {}\n", "  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>\n", "  AlPid(const AlPid<U>& o) : id(o.id) {}\n", "  operator int64_t() const { return id; }\n", "  bool operator==(const AlPid&) const = default;\n", "};\n\n"),
        (("AlBox")("al_unbox"))("template <typename T, typename U> struct al_box_accepts : std::is_same<T, U> {};\n", "template <typename... Alts, typename U>\n", "struct al_box_accepts<std::variant<Alts...>, U>\n", "  : std::bool_constant<std::is_same_v<std::variant<Alts...>, U> || (std::is_same_v<Alts, U> || ...)> {};\n", "template <typename T> struct AlBox {\n", "  std::shared_ptr<T> ptr;\n", "  AlBox() = default;\n", "  AlBox(std::nullptr_t) : ptr(nullptr) {}\n", "  AlBox(std::shared_ptr<T> p) : ptr(std::move(p)) {}\n", "  template <typename U, std::enable_if_t<al_box_accepts<T, std::decay_t<U>>::value, int> = 0>\n", "  AlBox(U&& v) : ptr(std::make_shared<T>(std::forward<U>(v))) {}\n", "  const T& operator*() const { return *ptr; }\n", "  T& operator*() { return *ptr; }\n", "  const T* operator->() const { return ptr.get(); }\n", "  T* operator->() { return ptr.get(); }\n", "  explicit operator bool() const { return ptr != nullptr; }\n", "  bool is_null() const { return ptr == nullptr; }\n", "  operator const T&() const { return *ptr; }\n", "};\n\n")
    ).

%% Define the dynamic value and hash implementation when AlVal is needed.
% local
% -spec xar_cpp_prelude_dynamic_value(map()) -> string().
xar_cpp_prelude_dynamic_value(Used) ->
    xar_cge_m_prelude(
        Used,
        ("AlVal")("struct AlVal {\n", "  enum class Kind : uint8_t { Nil, Bool, Int, F64, Str, Sym, Other } kind = Kind::Nil;\n", "  int64_t iv = 0;\n", "  double fv = 0.0;\n", "  std::string sv{};\n", "  std::any ov{};\n", "  AlVal() = default;\n", "  AlVal(std::nullptr_t) : kind(Kind::Nil) {}\n", "  AlVal(bool b) : kind(b ? Kind::Bool : Kind::Nil), iv(b ? 1 : 0) {}\n", "  template <typename T, std::enable_if_t<std::is_integral_v<std::decay_t<T>> && !std::is_same_v<std::decay_t<T>, bool>, int> = 0>\n", "  AlVal(T x) : kind(Kind::Int), iv(static_cast<int64_t>(x)) {}\n", "  template <typename T, std::enable_if_t<std::is_floating_point_v<std::decay_t<T>>, int> = 0>\n", "  AlVal(T x) : kind(Kind::F64), fv(static_cast<double>(x)) {}\n", "  AlVal(std::string s) : kind(Kind::Str), sv(std::move(s)) {}\n", "  AlVal(const char* s) : kind(s ? Kind::Str : Kind::Nil), sv(s ? s : \"\") {}\n", "  AlVal(const AlVal&) = default;\n", "  AlVal(AlVal&&) = default;\n", "  AlVal& operator=(const AlVal&) = default;\n", "  AlVal& operator=(AlVal&&) = default;\n", "  template <typename T, std::enable_if_t<\n", "    !std::is_same_v<std::decay_t<T>, AlVal> &&\n", "    !std::is_same_v<std::decay_t<T>, std::nullptr_t> &&\n", "    !std::is_same_v<std::decay_t<T>, bool> &&\n", "    !std::is_integral_v<std::decay_t<T>> &&\n", "    !std::is_floating_point_v<std::decay_t<T>> &&\n", "    !std::is_same_v<std::decay_t<T>, std::string> &&\n", "    !std::is_same_v<std::decay_t<T>, const char*> &&\n", "    !std::is_same_v<std::decay_t<T>, char*>, int> = 0>\n", "  AlVal(T&& x) : kind(Kind::Other) {\n", "    if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) {\n", "      kind = Kind::Sym; sv = x.name;\n", "    } else if constexpr (requires { x.has_value(); *x; }) {\n", "      if (x.has_value()) *this = AlVal(*x);\n", "      else kind = Kind::Nil;\n", "    } else if constexpr (std::is_copy_constructible_v<std::decay_t<T>>) { ov = std::forward<T>(x); }\n", "    else { (void)x; }\n", "  }\n", "  bool is_null() const { return kind == Kind::Nil; }\n", "  bool is_int() const { return kind == Kind::Int; }\n", "  bool is_f64() const { return kind == Kind::F64; }\n", "  bool is_str() const { return kind == Kind::Str; }\n", "  bool is_sym() const { return kind == Kind::Sym; }\n", "  explicit operator bool() const { return !is_null(); }\n", "  operator int64_t() const { return kind == Kind::Int ? iv : (kind == Kind::F64 ? static_cast<int64_t>(fv) : 0); }\n", "  explicit operator double() const { return kind == Kind::F64 ? fv : (kind == Kind::Int ? static_cast<double>(iv) : 0.0); }\n", "  operator std::string() const { return sv; }\n", case (maps:is_key("AlSym", Used) orelse maps:is_key("al_sym", Used)) of
            true -> "  operator AlSym() const { return AlSym{sv}; }\n";
            false -> ""
        end, "  template <typename T> operator std::vector<T>() const { if (const auto* p = std::any_cast<std::vector<T>>(&ov)) return *p; return {}; }\n", "  template <typename K, typename V> operator std::unordered_map<K, V>() const { if (const auto* p = std::any_cast<std::unordered_map<K, V>>(&ov)) return *p; return {}; }\n", "  template <typename A, typename B> operator std::pair<A, B>() const { if (const auto* p = std::any_cast<std::pair<A, B>>(&ov)) return *p; return {}; }\n", "  template <typename... Ts> operator std::tuple<Ts...>() const { if (const auto* p = std::any_cast<std::tuple<Ts...>>(&ov)) return *p; return {}; }\n", "  template <typename T> const T* try_as() const { return std::any_cast<T>(&ov); }\n", "  template <typename... Args> AlVal operator()(Args&&...) const { return {}; }\n", "  AlVal operator-() const {\n", "    if (kind == Kind::Int) return AlVal(static_cast<int64_t>(0ULL - static_cast<uint64_t>(iv)));\n", "    if (kind == Kind::F64) return AlVal(-fv);\n", "    return {};\n", "  }\n", "  AlVal operator~() const { return kind == Kind::Int ? AlVal(~iv) : AlVal{}; }\n", "  bool operator!() const { return is_null(); }\n", "  template <typename T> static constexpr bool is_mix_v = std::is_arithmetic_v<std::decay_t<T>> || std::is_same_v<std::decay_t<T>, std::nullptr_t> || std::is_same_v<std::decay_t<T>, std::string> || std::is_same_v<std::decay_t<T>, const char*>;\n", "  template <typename A, typename B> static constexpr bool is_mixed_pair_v = (std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>) || (is_mix_v<A> && std::is_same_v<std::decay_t<B>, AlVal>);\n", "  friend AlVal operator+(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) + static_cast<uint64_t>(b.iv)));\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv + b.fv);\n", "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "    return {};\n", "  }\n", "  friend AlVal operator-(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) - static_cast<uint64_t>(b.iv)));\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv - b.fv);\n", "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "    return {};\n", "  }\n", "  friend AlVal operator*(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) * static_cast<uint64_t>(b.iv)));\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv * b.fv);\n", "    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n", "    return {};\n", "  }\n", "  friend AlVal operator/(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv / b.fv);\n", "    return {};\n", "  }\n", "  friend AlVal operator%(const AlVal&, const AlVal&) { return {}; }\n", "  friend AlVal operator<<(const AlVal&, const AlVal&) { return {}; }\n", "  friend AlVal operator>>(const AlVal&, const AlVal&) { return {}; }\n", "  friend AlVal operator&(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv & b.iv) : AlVal{}; }\n", "  friend AlVal operator|(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv | b.iv) : AlVal{}; }\n", "  friend AlVal operator^(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv ^ b.iv) : AlVal{}; }\n", "  friend bool operator==(const AlVal& a, const AlVal& b) {\n", "    if (a.kind != b.kind) return false;\n", "    switch (a.kind) {\n", "      case Kind::Nil: return true;\n", "      case Kind::Bool:\n", "      case Kind::Int: return a.iv == b.iv;\n", "      case Kind::F64: return a.fv == b.fv;\n", "      case Kind::Str:\n", "      case Kind::Sym: return a.sv == b.sv;\n", "      default: return false;\n", "    }\n", "  }\n", "  friend bool operator<(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv < b.iv;\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv < b.fv;\n", "    return false;\n", "  }\n", "  friend bool operator<=(const AlVal& a, const AlVal& b) {\n", "    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv <= b.iv;\n", "    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv <= b.fv;\n", "    return false;\n", "  }\n", "  friend bool operator>(const AlVal& a, const AlVal& b) { return b < a; }\n", "  friend bool operator>=(const AlVal& a, const AlVal& b) { return b <= a; }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator+(const A& a, const B& b) { return AlVal(a) + AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator-(const A& a, const B& b) { return AlVal(a) - AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator*(const A& a, const B& b) { return AlVal(a) * AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator/(const A& a, const B& b) { return AlVal(a) / AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator%(const A& a, const B& b) { return AlVal(a) % AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator&(const A& a, const B& b) { return AlVal(a) & AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator|(const A& a, const B& b) { return AlVal(a) | AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator^(const A& a, const B& b) { return AlVal(a) ^ AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>, int> = 0> friend bool operator==(const A& a, const B& b) { return a == AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<(const A& a, const B& b) { return AlVal(a) < AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<=(const A& a, const B& b) { return AlVal(a) <= AlVal(b); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>(const A& a, const B& b) { return AlVal(b) < AlVal(a); }\n", "  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>=(const A& a, const B& b) { return AlVal(b) <= AlVal(a); }\n", "};\n", "template <> struct std::hash<AlVal> {\n", "  std::size_t operator()(const AlVal& v) const noexcept {\n", "    return std::hash<int64_t>{}(v.iv) ^ std::hash<std::string>{}(v.sv);\n", "  }\n", "};\n\n")
    ).

%% Emit pair/map types, truthiness, conversions and branching helpers.
% local
% -spec xar_cpp_prelude_value_helpers(map()) -> string().
xar_cpp_prelude_value_helpers(Used) ->
    xar_cge_m_prelude(
        Used,
        ("AlPair")("struct AlPair {\n", "  AlVal head;\n", "  AlVal tail;\n", "  template <typename A, typename B>\n", "  operator std::pair<A, B>() const { return {static_cast<A>(head), static_cast<B>(tail)}; }\n", "};\n\n"),
        ("AlMap")("using AlMap = std::unordered_map<AlVal, AlVal>;\n\n"),
        ("al_sym")("inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }\n"),
        ("sexp")("template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }\n"),
        ("al_list")("template <typename T> using al_list_decay_t = std::conditional_t<std::is_same_v<std::decay_t<T>, const char*>, std::string, std::decay_t<T>>;\n", "template <typename... Args> struct al_list_elem { using type = void; };\n", "template <typename T, typename... Rest> struct al_list_elem<T, Rest...> { using type = std::conditional_t<(std::is_same_v<al_list_decay_t<T>, al_list_decay_t<Rest>> && ...), al_list_decay_t<T>, void>; };\n", "template <typename... Args> inline auto al_list(Args&&... xs) {  // same-typed elements build a real vector\n", "  using E = typename al_list_elem<Args...>::type;\n", "  if constexpr (std::is_void_v<E>) { ((void)xs, ...); return AlVal{}; }\n", "  else return std::vector<E>{E(std::forward<Args>(xs))...};\n", "}\n"),
        ("al_is_null")("template <typename T> inline bool al_is_null(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return true; }\n", "  else if constexpr (std::is_same_v<D, bool>) return !x;\n", "  else if constexpr (requires { x.is_null(); }) return x.is_null();\n", "  else if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_is_null(*x);\n", "  else if constexpr (requires { x.has_value(); }) return !x.has_value();\n", "  else if constexpr (std::is_pointer_v<std::remove_cv_t<std::remove_reference_t<T>>>) return x == nullptr;\n", "  else { (void)x; return false; }\n", "}\n"),
        ("al_list_empty")("template <typename T> inline bool al_list_empty(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);\n", "  else if constexpr (!std::is_same_v<D, std::string> &&\n", "                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();\n", "  else return al_is_null(x);\n", "}\n"),
        ("al_truthy")("template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }\n"),
        ("al_narrow")("template <typename R, typename T> inline R al_narrow(T&& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);\n", "  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }\n", "  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {\n", "    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));\n", "    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};\n", "    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));\n", "  } else if constexpr (requires { x.template try_as<R>(); }) {\n", "    if (const auto* p = x.template try_as<R>()) return *p;\n", "    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));\n", "    else return R{};\n", "  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};\n", "  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};\n", "  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&\n", "                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&\n", "                     requires { x.begin(); x.end(); x.size(); }) {\n", "    R out;\n", "    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());\n", "    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));\n", "    return out;\n", "  } else { (void)x; return R{}; }\n", "}\n"),
        ("al_and")("template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }\n"),
        ("al_or")("template <typename A, typename F> inline AlVal al_or(const A& a, F&& b) { return al_truthy(a) ? AlVal(a) : AlVal(b()); }\n"),
        ("al_if")("template <typename F1, typename F2> inline auto al_if(bool c, F1&& a, F2&& b) {\n", "  using R1 = std::decay_t<std::invoke_result_t<F1>>;\n", "  using R2 = std::decay_t<std::invoke_result_t<F2>>;\n", "  if constexpr (std::is_same_v<R1, R2>) {\n", "    return c ? a() : b();\n", "  } else if constexpr ((std::is_same_v<R1, std::string> && !std::is_same_v<R2, std::nullptr_t> && std::is_convertible_v<R2, std::string_view>) ||\n", "                       (std::is_same_v<R2, std::string> && !std::is_same_v<R1, std::nullptr_t> && std::is_convertible_v<R1, std::string_view>)) {\n", "    return c ? std::string(a()) : std::string(b());\n", "  } else if constexpr (std::is_integral_v<R1> && !std::is_same_v<R1, bool> &&\n", "                       std::is_integral_v<R2> && !std::is_same_v<R2, bool>) {\n", "    return c ? static_cast<int64_t>(a()) : static_cast<int64_t>(b());\n", "  } else {\n", "    return c ? AlVal(a()) : AlVal(b());\n", "  }\n", "}\n"),
        ("al_first_val")("template <typename T> struct al_is_tuple : std::false_type {};\n", "template <typename... Ts> struct al_is_tuple<std::tuple<Ts...>> : std::true_type {};\n", "template <typename T> inline auto al_first_val(T&& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (al_is_tuple<D>::value) {\n", "    if constexpr (std::tuple_size_v<D> > 0) return std::get<0>(std::forward<T>(x));\n", "    else return nullptr;\n", "  } else {\n", "    return std::forward<T>(x);\n", "  }\n", "}\n"),
        ("al_unbox")("template <typename T> inline const T& al_unbox(const T& x) { return x; }\n", "template <typename... Alts> inline const std::variant<Alts...>& al_unbox(const AlBox<std::variant<Alts...>>& x) { return *x.ptr; }\n")
    ).

%% Emit fixnum arithmetic and equality in operator dependency order.
% local
% -spec xar_cpp_prelude_arithmetic(map()) -> string().
xar_cpp_prelude_arithmetic(Used) ->
    xar_cge_m_prelude(
        Used,
        (("al_shl")("al_shr", "al_fx_add", "al_fx_sub", "al_fx_mul", "al_fx_div", "al_fx_neg"))("inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }\n"),
        (("al_div")("al_fx_div"))("template <typename A, typename B> inline auto al_div(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {\n", "    return static_cast<double>(a) / static_cast<double>(b);\n", "  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);\n", "    if (y == 0) throw std::runtime_error(\"division by zero\");\n", "    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);\n", "    const int64_t q = x / y, r = x % y;\n", "    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;\n", "  } else { (void)a; (void)b; return AlVal{}; }\n", "}\n"),
        ("al_fx_div")("template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));\n", "  } else { return al_div(a, b); }\n", "}\n"),
        ("al_mod")("template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);\n", "    if (y == 0) throw std::runtime_error(\"modulo by zero\");\n", "    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};\n", "    const int64_t m = x % y;\n", "    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;\n", "  } else { (void)a; (void)b; return AlVal{}; }\n", "}\n"),
        ("al_shl")("template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));\n", "  } else { (void)a; (void)b; return AlVal{}; }\n", "}\n"),
        ("al_shr")("template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);\n", "  } else { (void)a; (void)b; return AlVal{}; }\n", "}\n"),
        ("al_fx_add")("template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));\n", "  } else { return AlVal(a) + AlVal(b); }\n", "}\n"),
        ("al_fx_sub")("template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));\n", "  } else { return AlVal(a) - AlVal(b); }\n", "}\n"),
        ("al_fx_mul")("template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n", "    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));\n", "  } else { return AlVal(a) * AlVal(b); }\n", "}\n"),
        ("al_fx_neg")("template <typename A> inline auto al_fx_neg(const A& a) {\n", "  using DA = std::decay_t<A>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {\n", "    return al_fx_wrap(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));\n", "  } else if constexpr (std::is_floating_point_v<DA>) {\n", "    return -static_cast<double>(a);\n", "  } else { return -AlVal(a); }\n", "}\n"),
        ("al_neg")("template <typename A> inline auto al_neg(const A& a) {\n", "  using DA = std::decay_t<A>;\n", "  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {\n", "    return static_cast<int64_t>(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));\n", "  } else if constexpr (std::is_floating_point_v<DA>) {\n", "    return -static_cast<double>(a);\n", "  } else { return -AlVal(a); }\n", "}\n"),
        ("al_eq")("template <typename A, typename B> inline bool al_eq(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }\n", "  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {\n", "    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }\n", "    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }\n", "    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }\n", "    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }\n", "    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }\n", "    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }\n", "    else { (void)a; (void)b; return false; }\n", "  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;\n", "  else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);\n", "  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) return static_cast<double>(a) == static_cast<double>(b);\n", "  else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) return std::string_view(a) == std::string_view(b);\n", "  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;\n", "  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);\n", "  else { (void)a; (void)b; return false; }\n", "}\n"),
        ("al_equal")("template <typename A, typename B> inline bool al_equal(const A& a, const B& b) {\n", "  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n", "  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }\n", "  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {\n", "    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }\n", "    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }\n", "    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }\n", "    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }\n", "    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }\n", "    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }\n", "    else { (void)a; (void)b; return false; }\n", "  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;\n", "  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {\n", "    return static_cast<double>(a) == static_cast<double>(b);\n", "  } else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) {\n", "    return std::string_view(a) == std::string_view(b);\n", "  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);\n", "  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;\n", "  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);\n", "  else { (void)a; (void)b; return false; }\n", "}\n")
    ).

%% Emit list operations, predicates and scalar conversions.
% local
% -spec xar_cpp_prelude_list_and_scalar(map()) -> string().
xar_cpp_prelude_list_and_scalar(Used) ->
    xar_cge_m_prelude(
        Used,
        ("al_cons")("template <typename H, typename T> inline auto al_cons(H&& h, const T& t) {\n", "  using DT = std::decay_t<T>;\n", "  if constexpr (requires { t.begin(); t.end(); t.size(); typename DT::value_type; requires !std::is_same_v<DT, std::string>; }) {\n", "    using E = typename DT::value_type;\n", "    if constexpr (std::is_constructible_v<E, H>) {\n", "      DT r; r.reserve(t.size() + 1); r.push_back(E(std::forward<H>(h))); r.insert(r.end(), t.begin(), t.end()); return r;\n", "    } else if constexpr (requires { h.has_value(); *h; requires std::is_constructible_v<E, decltype(*h)>; }) {\n", "      DT r; r.reserve(t.size() + 1); r.push_back(h.has_value() ? E(*h) : E{}); r.insert(r.end(), t.begin(), t.end()); return r;\n", "    } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }\n", "  } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }\n", "}\n"),
        ("al_head")("template <typename C> inline auto al_head(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.first; xs.second; }) return xs.first;\n", "  else if constexpr (requires { xs.head; }) return xs.head;\n", "  else if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<D, std::string>) return xs.empty() ? typename D::value_type{} : static_cast<typename D::value_type>(xs.front());\n", "  else { (void)xs; return AlVal{}; }\n", "}\n"),
        ("al_tail")("template <typename C> inline auto al_tail(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.first; xs.second; }) return xs.second;\n", "  else if constexpr (requires { xs.tail; }) return xs.tail;\n", "  else if constexpr (requires { xs.begin(); xs.end(); xs.empty(); } && !std::is_same_v<D, std::string>) {\n", "    if (xs.empty()) return D{};\n", "    auto it = xs.begin(); ++it;\n", "    return D(it, xs.end());\n", "  } else { (void)xs; return AlVal{}; }\n", "}\n"),
        ("al_list_head_or")("template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {\n", "  using DC = std::decay_t<C>;\n", "  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {\n", "    using E = typename DC::value_type;\n", "    return xs.empty() ? static_cast<E>(d) : xs.front();\n", "  } else { (void)xs; return AlVal(d); }\n", "}\n"),
        ("al_is_pair")("template <typename T> inline bool al_is_pair(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }\n", "  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
        ("al_is_vec")("template <typename T> inline bool al_is_vec(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
        ("al_is_sym")("template <typename T> inline bool al_is_sym(const T& x) {\n", "  if constexpr (requires { x.is_sym(); }) return x.is_sym();\n", "  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
        ("al_is_str")("template <typename T> inline bool al_is_str(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }\n", "  else if constexpr (requires { x.is_str(); }) return x.is_str();\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
        ("al_is_int")("template <typename T> inline bool al_is_int(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }\n", "  else if constexpr (requires { x.is_int(); }) return x.is_int();\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
        ("al_is_f64")("template <typename T> inline bool al_is_f64(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }\n", "  else if constexpr (requires { x.is_f64(); }) return x.is_f64();\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
        ("al_is_map")("template <typename T> inline bool al_is_map(const T& x) {\n", "  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);\n", "  else { (void)x; return false; }\n", "}\n"),
        ("al_is_list")("template <typename T> inline bool al_is_list(const T& x) { return al_is_null(x) || al_is_pair(x); }\n"),
        ("al_is_future")("template <typename T> inline bool al_is_future(const T&) { return false; }\n"),
        ("al_is_pid")("template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }\n"),
        ("al_is_fn")("template <typename T> inline bool al_is_fn(const T&) { return false; }\n"),
        ("al_int")("template <typename T> inline int64_t al_int(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);\n", "  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);\n", "  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));\n", "  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;\n", "  else { (void)x; return 0; }\n", "}\n"),
        ("al_f64")("template <typename T> inline double al_f64(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);\n", "  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;\n", "  else { (void)x; return 0.0; }\n", "}\n"),
        ("al_str")("template <typename T> inline std::string al_str(const T& x) {\n", "  using D = std::decay_t<T>;\n", "  if constexpr (std::is_same_v<D, std::string>) return x;\n", "  else if constexpr (std::is_array_v<std::remove_reference_t<T>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<T>>>, char>) return std::string(x);\n", "  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return x ? std::string(x) : std::string{};\n", "  else if constexpr (std::is_same_v<D, std::string_view>) return std::string(x);\n", "  else if constexpr (std::is_same_v<D, bool>) return x ? \"t\" : \"nil\";\n", "  else if constexpr (std::is_integral_v<D>) return std::to_string(static_cast<int64_t>(x));\n", "  else if constexpr (std::is_floating_point_v<D>) return std::to_string(static_cast<double>(x));\n", "  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) return x.name;\n", "  else if constexpr (std::is_same_v<D, AlVal>) return x.is_int() ? std::to_string(x.iv) : (x.is_f64() ? std::to_string(x.fv) : (x.kind == AlVal::Kind::Bool ? std::string(\"t\") : (x.is_null() ? std::string(\"nil\") : x.sv)));\n", "  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_str(*x) : std::string(\"nil\");\n", "  else { (void)x; return {}; }\n", "}\n")
    ).

%% Emit sequence indexing, vector construction and vector operations.
% local
% -spec xar_cpp_prelude_sequences(map()) -> string().
xar_cpp_prelude_sequences(Used) ->
    xar_cge_m_prelude(
        Used,
        ("al_at")("template <typename C, typename I> inline auto al_at(const C& c, const I& idx) {\n", "  using D = std::decay_t<C>;\n", "  const int64_t raw = al_int(idx);\n", "  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, std::string_view>) {\n", "    const int64_t n = static_cast<int64_t>(c.size());\n", "    const int64_t k = raw < 0 ? raw + n : raw;\n", "    if (k < 0 || k >= n) throw std::out_of_range(\"al_at\");\n", "    return static_cast<int64_t>(static_cast<unsigned char>(c[static_cast<std::size_t>(k)]));\n", "  } else if constexpr (requires { c.size(); c[std::size_t{0}]; typename D::value_type; }) {\n", "    const int64_t n = static_cast<int64_t>(c.size());\n", "    const int64_t k = raw < 0 ? raw + n : raw;\n", "    if (k < 0 || k >= n) throw std::out_of_range(\"al_at\");\n", "    return c[static_cast<std::size_t>(k)];\n", "  } else { (void)c; (void)raw; return AlVal{}; }\n", "}\n"),
        ("al_at_c")("template <std::size_t I, typename C> inline auto al_at_c(const C& c) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { std::tuple_size<D>::value; }) {\n", "    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);\n", "    else return AlVal{};\n", "  } else { return al_at(c, static_cast<int64_t>(I)); }\n", "}\n"),
        ("al_nth")("template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }\n"),
        ("al_vec_ref")("template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }\n"),
        ("al_vec_get_or")("template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {\n", "  using DC = std::decay_t<C>;\n", "  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {\n", "    using E = typename DC::value_type;\n", "    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;\n", "    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);\n", "  } else { (void)c; (void)idx; return AlVal(d); }\n", "}\n"),
        ("al_vec_from_list")("template <typename C> inline auto al_vec_from_list(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;\n", "  else { (void)xs; return std::vector<AlVal>{}; }\n", "}\n"),
        ("al_i64_vec_from_list")("template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }\n"),
        ("al_f64_vec_from_list")("template <typename C> inline std::vector<double> al_f64_vec_from_list(const C&) { return {}; }\n"),
        ("al_f32_vec_from_list")("template <typename C> inline std::vector<float> al_f32_vec_from_list(const C&) { return {}; }\n"),
        ("al_i32_vec_from_list")("template <typename C> inline std::vector<int32_t> al_i32_vec_from_list(const C&) { return {}; }\n"),
        ("al_u8_vec_from_list")("template <typename C> inline std::vector<uint8_t> al_u8_vec_from_list(const C&) { return {}; }\n"),
        ("al_vec_sum")("template <typename C> inline auto al_vec_sum(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.begin(); xs.end(); typename D::value_type; requires !std::is_same_v<D, std::string> && std::is_arithmetic_v<typename D::value_type>; }) {\n", "    using R = std::conditional_t<std::is_floating_point_v<typename D::value_type>, double, int64_t>;\n", "    R acc = 0; for (const auto& v : xs) acc += static_cast<R>(v); return acc;\n", "  } else { (void)xs; return int64_t{0}; }\n", "}\n"),
        ("al_i32_vec_make")("inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }\n"),
        ("al_i64_vec_make")("inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }\n"),
        ("al_f64_vec_make")("inline std::vector<double> al_f64_vec_make(int64_t n, double v) { return std::vector<double>(static_cast<std::size_t>(n > 0 ? n : 0), v); }\n"),
        ("al_f32_vec_make")("inline std::vector<float> al_f32_vec_make(int64_t n, double v) { return std::vector<float>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<float>(v)); }\n"),
        ("al_u8_vec_make")("inline std::vector<uint8_t> al_u8_vec_make(int64_t n, int64_t v) { return std::vector<uint8_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<uint8_t>(v)); }\n"),
        ("al_vec_make")("inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }\n"),
        ("al_vec_set")("template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {\n", "  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {\n", "    using E = typename C::value_type;\n", "    const int64_t k = al_int(idx);\n", "    if (k >= 0 && k < static_cast<int64_t>(c.size())) {\n", "      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));\n", "      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));\n", "      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);\n", "    }\n", "  } else { (void)idx; (void)v; }\n", "  return c;\n", "}\n"),
        ("al_vec_push")(xar_t21_cpp_vec_push_def()),
        ("al_vec_dot")("template <typename C> inline auto al_vec_dot(const C& a, const C& b) {\n", "  using E = typename std::decay_t<C>::value_type;\n", "  using R = std::conditional_t<std::is_floating_point_v<E>, double, int64_t>;\n", "  R acc = 0; const std::size_t n = a.size() < b.size() ? a.size() : b.size();\n", "  for (std::size_t i = 0; i < n; ++i) acc += static_cast<R>(a[i]) * static_cast<R>(b[i]);\n", "  return acc;\n", "}\n"),
        ("al_u8_vec_find")("template <typename C> inline int64_t al_u8_vec_find(const C& v, int64_t byte_val, int64_t start) {\n", "  for (int64_t i = start < 0 ? 0 : start; i < static_cast<int64_t>(v.size()); ++i) {\n", "    if (static_cast<int64_t>(v[static_cast<std::size_t>(i)]) == byte_val) return i;\n", "  }\n", "  return -1;\n", "}\n"),
        ("al_append")("template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {\n", "  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());\n", "  else { (void)b; }\n", "  return a;\n", "}\n"),
        ("al_member")("template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {\n", "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n", "    for (const auto& e : xs) { if (al_equal(x, e)) return true; }\n", "    return false;\n", "  } else { (void)x; (void)xs; return false; }\n", "}\n"),
        ("al_assoc")("template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }\n"),
        ("al_len")("template <typename C> inline int64_t al_len(const C& c) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { c.size(); }) return static_cast<int64_t>(c.size());\n", "  else if constexpr (requires { c.is_str(); requires std::is_same_v<std::decay_t<decltype(c.sv)>, std::string>; }) {\n", "    if (c.is_str()) return static_cast<int64_t>(c.sv.size());\n", "    if (const auto* vp = c.template try_as<std::vector<D>>()) return static_cast<int64_t>(vp->size());\n", "    if (const auto* mp = c.template try_as<std::unordered_map<D, D>>()) return static_cast<int64_t>(mp->size());\n", "    return 0;\n", "  }\n", "  else if constexpr (requires { c.has_value(); *c; }) return c.has_value() ? al_len(*c) : int64_t{0};\n", "  else if constexpr (requires { std::tuple_size<D>::value; }) { (void)c; return static_cast<int64_t>(std::tuple_size_v<D>); }\n", "  else if constexpr (std::is_array_v<std::remove_reference_t<C>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<C>>>, char>) return static_cast<int64_t>(std::string_view(c).size());\n", "  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return c ? static_cast<int64_t>(std::string_view(c).size()) : 0;\n", "  else { (void)c; return 0; }\n", "}\n"),
        ("al_sub")("template <typename C, typename I1, typename I2> inline auto al_sub(const C& c, const I1& a, const I2& b) {\n", "  using D = std::decay_t<C>;\n", "  const int64_t lo0 = al_int(a), hi0 = al_int(b);\n", "  if constexpr (std::is_same_v<D, std::string>) {\n", "    const int64_t n = static_cast<int64_t>(c.size());\n", "    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);\n", "    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);\n", "    return c.substr(static_cast<std::size_t>(lo), static_cast<std::size_t>(hi - lo));\n", "  } else if constexpr (requires { c.begin(); c.size(); }) {\n", "    const int64_t n = static_cast<int64_t>(c.size());\n", "    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);\n", "    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);\n", "    return D(c.begin() + lo, c.begin() + hi);\n", "  } else { (void)c; (void)lo0; (void)hi0; return AlVal{}; }\n", "}\n"),
        ("al_cat")("template <typename... Args> inline std::string al_cat(const Args&... args) {\n", "  std::string out;\n", "  (out.append(al_str(args)), ...);\n", "  return out;\n", "}\n")
    ).

%% Emit map operations after their key and value types are available.
% local
% -spec xar_cpp_prelude_maps(map()) -> string().
xar_cpp_prelude_maps(Used) ->
    xar_cge_m_prelude(
        Used,
        ("al_get")("template <typename M, typename K> inline auto al_get(const M& m, const K& k) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    auto it = m.find(static_cast<typename DM::key_type>(k));\n", "    return it != m.end() ? it->second : typename DM::mapped_type{};\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_get(*mp, k);\n", "    return AlVal{};\n", "  } else { (void)m; (void)k; return AlVal{}; }\n", "}\n"),
        ("al_map_get_or")("template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    auto it = m.find(static_cast<typename DM::key_type>(k));\n", "    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);\n", "    return AlVal(d);\n", "  } else { (void)m; (void)k; return AlVal(d); }\n", "}\n"),
        ("al_put")("template <typename M, typename K, typename V> inline auto al_put(const M& m, const K& k, const V& v) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    DM r = m; r[static_cast<typename DM::key_type>(k)] = static_cast<typename DM::mapped_type>(v); return r;\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_put(*mp, k, v);\n", "    return AlMap{{AlVal(k), AlVal(v)}};\n", "  } else if constexpr (requires { m.size(); m[std::size_t{0}]; typename DM::value_type; } && !std::is_same_v<DM, std::string>) {\n", "    DM r = m; const int64_t idx = al_int(k);\n", "    if (idx >= 0 && idx < static_cast<int64_t>(r.size())) r[static_cast<std::size_t>(idx)] = static_cast<typename DM::value_type>(v);\n", "    return r;\n", "  } else { (void)m; (void)k; (void)v; return AlMap{}; }\n", "}\n"),
        ("al_has")("template <typename M, typename K> inline bool al_has(const M& m, const K& k) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {\n", "    return m.find(static_cast<typename DM::key_type>(k)) != m.end();\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);\n", "    return false;\n", "  } else { (void)m; (void)k; return false; }\n", "}\n"),
        ("al_del")("template <typename M, typename K> inline auto al_del(const M& m, const K& k) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);\n", "    return AlMap{};\n", "  } else { (void)m; (void)k; return AlMap{}; }\n", "}\n"),
        ("al_map_keys")("template <typename M> inline auto al_map_keys(const M& m) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; }) {\n", "    std::vector<typename DM::key_type> out; out.reserve(m.size());\n", "    for (const auto& kv : m) out.push_back(kv.first);\n", "    return out;\n", "  } else { (void)m; return std::vector<AlVal>{}; }\n", "}\n"),
        ("al_map_vals")("template <typename M> inline auto al_map_vals(const M& m) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::mapped_type; }) {\n", "    std::vector<typename DM::mapped_type> out; out.reserve(m.size());\n", "    for (const auto& kv : m) out.push_back(kv.second);\n", "    return out;\n", "  } else { (void)m; return std::vector<AlVal>{}; }\n", "}\n"),
        ("al_map_fold")("template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {\n", "  using DM = std::decay_t<M>;\n", "  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n", "    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);\n", "    return acc;\n", "  } else if constexpr (std::is_same_v<DM, AlVal>) {\n", "    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);\n", "    throw std::runtime_error(\"Expected map\");\n", "  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error(\"Expected map\"); }\n", "}\n")
    ).

%% Emit call, contract, future and return helpers.
% local
% -spec xar_cpp_prelude_control(map()) -> string().
xar_cpp_prelude_control(Used) ->
    xar_cge_m_prelude(
        Used,
        ("al_apply")("inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }\n"),
        ("al_assert")("inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }\n"),
        ("al_error")("[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }\n"),
        ("al_big_int")("[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string(\"Alien integer literal \") + s + \" exceeds the C++20 view's 64-bit range\"); }\n"),
        ("al_nan")("inline double al_nan() { return std::numeric_limits<double>::quiet_NaN(); }\n"),
        ("al_inf")("inline double al_inf(double sign) { return sign * std::numeric_limits<double>::infinity(); }\n"),
        ("al_catch_return")("template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }\n"),
        ("al_return_val")("[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }\n"),
        ("al_future")("template <typename F> inline AlVal al_future(F&& fn) { return fn(); }\n"),
        ("al_force")("inline AlVal al_force(AlVal f) { return f; }\n"),
        ("al_recv")("inline AlVal al_recv() { return nullptr; }\n"),
        ("al_recv_timeout")("inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }\n"),
        ("al_quasiquote")("inline AlVal al_quasiquote(AlVal x) { return x; }\n"),
        ("al_unquote")("inline AlVal al_unquote(AlVal x) { return x; }\n"),
        ("al_unquote_splice")("inline AlVal al_unquote_splice(AlVal x) { return x; }\n"),
        ("al_values")("inline AlVal al_values() { return {}; }\n", "template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }\n"),
        ("al_reverse")("template <typename C> inline auto al_reverse(const C& xs) {\n", "  using D = std::decay_t<C>;\n", "  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());\n", "  else return AlVal(xs);\n", "}\n"),
        ("al_format_sexp")("inline std::string al_format_sexp(const AlVal&) { return {}; }\n")
    ).

%% Emit text and byte helpers after the sequence and scalar primitives.
% local
% -spec xar_cpp_prelude_text_and_bytes(map()) -> string().
xar_cpp_prelude_text_and_bytes(Used) ->
    xar_cge_m_prelude(
        Used,
        ("al_string_join")("template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {\n", "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n", "    std::string out; bool first = true;\n", "    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }\n", "    return out;\n", "  } else { (void)xs; (void)sep; return {}; }\n", "}\n"),
        ("al_string_downcase")("inline std::string al_string_downcase(std::string s) {\n", "  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }\n", "  return s;\n", "}\n"),
        ("al_string_find")("inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {\n", "  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;\n", "  const auto pos = s.find(pat, static_cast<std::size_t>(start));\n", "  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);\n", "}\n"),
        ("al_string_eq_at")("inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {\n", "  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;\n", "  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;\n", "}\n"),
        ("al_string_ref")("inline std::string al_string_ref(const std::string& s, int64_t idx) {\n", "  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;\n", "  if (k < 0 || k >= n) throw std::out_of_range(\"al_string_ref\");\n", "  return std::string(1, s[static_cast<std::size_t>(k)]);\n", "}\n"),
        ("al_sha256")("inline std::string al_sha256(const std::string&) { return std::string(32, '\\0'); }\n"),
        ("al_hmac_sha256")("inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\\0'); }\n"),
        ("al_print")("inline AlVal al_print(const AlVal&) { return nullptr; }\n"),
        ("al_bytes_concat")("template <typename C> inline std::string al_bytes_concat(const C& xs) {\n", "  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n", "    std::string out; for (const auto& s : xs) out += al_str(s); return out;\n", "  } else { (void)xs; return {}; }\n", "}\n"),
        ("al_bytes_byte")("inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }\n"),
        ("al_bytes_find_byte")("inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {\n", "  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;\n", "  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));\n", "  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);\n", "}\n"),
        ("al_bytes_skip_ws")("inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {\n", "  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {\n", "    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);\n", "    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;\n", "  }\n", "  return i;\n", "}\n"),
        ("al_bytes_scan_atom")("inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {\n", "  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {\n", "    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);\n", "    if (c <= 32 || c == '(' || c == ')' || c == '\"' || c == ';') break;\n", "    ++i;\n", "  }\n", "  return i;\n", "}\n"),
        ("al_bytes_u32_at")("inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {\n", "  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;\n", "  const auto k = static_cast<std::size_t>(i);\n", "  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |\n", "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |\n", "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |\n", "    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));\n", "}\n"),
        ("al_bytes_u32")("inline std::string al_bytes_u32(int64_t) { return std::string(4, '\\0'); }\n"),
        ("al_bytes_u64")("inline std::string al_bytes_u64(int64_t) { return std::string(8, '\\0'); }\n"),
        ("al_bytes_u16")("inline std::string al_bytes_u16(int64_t) { return std::string(2, '\\0'); }\n"),
        ("al_bytes_i64")("inline std::string al_bytes_i64(int64_t) { return std::string(8, '\\0'); }\n"),
        ("al_bytes_write_file")("inline AlVal al_bytes_write_file(const std::string&, const std::string&) { return nullptr; }\n"),
        ("al_bytes_read_file")("inline std::string al_bytes_read_file(const std::string&) { return {}; }\n")
    ).

%% Emit parser, system, actor, parallel and math runtime helpers.
% local
% -spec xar_cpp_prelude_runtime(map()) -> string().
xar_cpp_prelude_runtime(Used) ->
    xar_cge_m_prelude(
        Used,
        ("al_try")("template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }\n"),
        ("al_parse_lisp")("inline AlVal al_parse_lisp(const std::string&) { return {}; }\n"),
        ("al_try_parse_lisp")("inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }\n"),
        ("al_read_file")("inline std::string al_read_file(const std::string&) { return {}; }\n"),
        ("al_write_file")("inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }\n"),
        ("al_write_stdout")("inline AlVal al_write_stdout(const std::string&) { return nullptr; }\n"),
        ("al_write_stderr")("inline AlVal al_write_stderr(const std::string&) { return nullptr; }\n"),
        ("al_print_err")("inline AlVal al_print_err(const AlVal&) { return nullptr; }\n"),
        ("al_sys_exec")("inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }\n"),
        ("al_sys_time_ns")("inline int64_t al_sys_time_ns() { return 0; }\n"),
        ("al_sys_wall_seconds")("inline int64_t al_sys_wall_seconds() { return 0; }\n"),
        ("al_sys_stat")("inline AlVal al_sys_stat(const std::string&) { return nullptr; }\n"),
        ("al_sys_argv")("inline std::vector<std::string> al_sys_argv() { return {}; }\n"),
        ("al_sys_env")("inline AlVal al_sys_env(const std::string&) { return nullptr; }\n"),
        ("al_sys_mkdir")("inline int64_t al_sys_mkdir(const std::string&) { return 0; }\n"),
        ("al_sys_unlink")("inline int64_t al_sys_unlink(const std::string&) { return 0; }\n"),
        ("al_sys_rmdir")("inline int64_t al_sys_rmdir(const std::string&) { return 0; }\n"),
        ("al_sys_exit")("[[noreturn]] inline void al_sys_exit(int64_t) { throw std::runtime_error(\"exit\"); }\n"),
        ("al_sys_getpid")("inline int64_t al_sys_getpid() { return 0; }\n"),
        ("al_sys_sleep_ms")("inline AlVal al_sys_sleep_ms(int64_t) { return nullptr; }\n"),
        ("al_self")("inline AlPid<> al_self() { return 0; }\n"),
        ("al_make_pid")("inline AlPid<> al_make_pid(int64_t, int64_t) { return 0; }\n"),
        ("al_spawn")("template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }\n"),
        ("al_send")("inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }\n"),
        ("al_monitor")("inline AlVal al_monitor(const AlVal&) { return nullptr; }\n"),
        ("al_node_listen")("template <typename... Args> inline AlVal al_node_listen(Args&&...) { return nullptr; }\n"),
        ("al_node_connect")("template <typename... Args> inline AlVal al_node_connect(Args&&...) { return nullptr; }\n"),
        ("al_node_send")("template <typename... Args> inline AlVal al_node_send(Args&&...) { return nullptr; }\n"),
        ("al_pmap")("inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }\n"),
        ("al_pfold")("inline AlVal al_pfold(const AlVal&, const AlVal&, const AlVal&) { return {}; }\n"),
        ("al_abs")("template <typename T> inline auto al_abs(const T& x) { if constexpr (std::is_floating_point_v<std::decay_t<T>>) return std::fabs(x); else { const int64_t v = al_int(x); return v < 0 ? static_cast<int64_t>(0ULL - static_cast<uint64_t>(v)) : v; } }\n"),
        ("al_min")("template <typename A, typename B> inline auto al_min(const A& a, const B& b) { return a < b ? a : b; }\n"),
        ("al_max")("template <typename A, typename B> inline auto al_max(const A& a, const B& b) { return a > b ? a : b; }\n"),
        ("al_sqrt")("inline double al_sqrt(double x) { return std::sqrt(x); }\n"),
        ("al_floor")("inline double al_floor(double x) { return std::floor(x); }\n"),
        ("al_ceil")("inline double al_ceil(double x) { return std::ceil(x); }\n"),
        ("al_round")("inline double al_round(double x) { return std::round(x); }\n"),
        ("al_jit_call")("template <typename... Args> inline AlVal al_jit_call(Args&&...) { return {}; }\n")
    ).

%% Emit variant access and predicates after dynamic values and boxes.
% local
% -spec xar_cpp_prelude_variants(map()) -> string().
xar_cpp_prelude_variants(Used) ->
    xar_cge_m_prelude(
        Used,
        ("al_get_if")("template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};\n", "template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};\n", "template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };\n", "template <template <typename...> class V, typename Head, typename... Tail>\n", "struct al_find_spec<V, Head, Tail...> {\n", "  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;\n", "};\n", "template <typename T, typename U> inline const T* al_get_if(const U& x) {\n", "  using D = std::decay_t<U>;\n", "  if constexpr (std::is_same_v<D, T>) return &x;\n", "  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);\n", "  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;\n", "  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();\n", "  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();\n", "  else { (void)x; return nullptr; }\n", "}\n", "template <template <typename...> class V, typename... Alts>\n", "inline auto al_get_if(const std::variant<Alts...>& x) {\n", "  using Match = typename al_find_spec<V, Alts...>::type;\n", "  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);\n", "  else return std::get_if<Match>(&x);\n", "}\n", "template <template <typename...> class V, typename U>\n", "inline auto al_get_if(const U& x) {\n", "  using D = std::decay_t<U>;\n", "  if constexpr (al_is_spec_of<V, D>::value) return &x;\n", "  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {\n", "    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);\n", "  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();\n", "  else { (void)x; return static_cast<const V<>*>(nullptr); }\n", "}\n"),
        ("al_is")("template <typename T, typename U> inline bool al_is(const U& x) { return al_get_if<T>(x) != nullptr; }\n", "template <template <typename...> class V, typename U> inline bool al_is(const U& x) { return al_get_if<V>(x) != nullptr; }\n")
    ).

%% Emit selected C++20 helpers in declaration dependency order.
xar_cpp_prelude_code(Used) ->
    (xar_cpp_prelude_base_types(Used) ++ xar_cpp_prelude_dynamic_value(Used) ++ xar_cpp_prelude_value_helpers(Used) ++ xar_cpp_prelude_arithmetic(Used) ++ xar_cpp_prelude_list_and_scalar(Used) ++ xar_cpp_prelude_sequences(Used) ++ xar_cpp_prelude_maps(Used) ++ xar_cpp_prelude_control(Used) ++ xar_cpp_prelude_text_and_bytes(Used) ++ xar_cpp_prelude_runtime(Used) ++ xar_cpp_prelude_variants(Used)).

%% Test whether byte `c` is a C++ identifier character (`[A-Za-z0-9_]`).
xar_cpp_ident_byte_p(C) ->
    (((C >= 97) andalso (C =< 122)) orelse
        ((C >= 65) andalso (C =< 90)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 95)).

%% Advance `i` past C++ identifier characters `[A-Za-z0-9_]` starting inside `s`.
xar_cpp_scan_ident_end(S, I, N) ->
    case ((I < N) andalso al_truthy(xar_cpp_ident_byte_p(al_at(S, I)))) of
        true -> xar_cpp_scan_ident_end(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Single linear scan over `body` jumping directly between `"al_"` tokens via `string-find` to detect all referenced `al_*` helpers in one pass.
xar_cpp_scan_al_loop(Body, Pos, N, Hset, Acc) ->
    Hit = string_find(Body, "al_", Pos),
    case (Hit < 0) of
        true -> Acc;
        false ->
            PrevOk = ((Hit =:= 0) orelse (not al_truthy(xar_cpp_ident_byte_p(al_at(Body, al_wrap((Hit - 1))))))),
            End = xar_cpp_scan_ident_end(Body, al_wrap((Hit + 3)), N),
            NextOk = case (End < N) of
                true ->
                    begin
                        C = al_at(Body, End),
                        ((C =:= 40) orelse (C =:= 60))
                    end;
                false -> nil
            end,
            Acc2 = case (al_truthy(PrevOk) andalso al_truthy(NextOk)) of
                true ->
                    Tok = al_sub(Body, Hit, End),
                    case maps:is_key(Tok, Hset) of
                        true -> al_put(Acc, Tok, true);
                        false -> Acc
                    end;
                false -> Acc
            end,
            xar_cpp_scan_al_loop(Body, End, N, Hset, Acc2)
    end.

%% Single linear scan over `body` jumping between `"Al"` prefixes to detect `AlVal`/`AlSym`/`AlPid`/`AlPair`/`AlMap`/`AlBox`.
xar_cpp_scan_altypes_loop(Body, Pos, N, Tset, Acc) ->
    Hit = string_find(Body, "Al", Pos),
    case (Hit < 0) of
        true -> Acc;
        false ->
            PrevOk = ((Hit =:= 0) orelse (not al_truthy(xar_cpp_ident_byte_p(al_at(Body, al_wrap((Hit - 1))))))),
            End = xar_cpp_scan_ident_end(Body, al_wrap((Hit + 2)), N),
            Acc2 = case al_truthy(PrevOk) of
                true ->
                    Tok = al_sub(Body, Hit, End),
                    case maps:is_key(Tok, Tset) of
                        true -> al_put(Acc, Tok, true);
                        false -> Acc
                    end;
                false -> Acc
            end,
            xar_cpp_scan_altypes_loop(Body, End, N, Tset, Acc2)
    end.

%% Emit typed IEEE floating-point helpers, using the float overload for the binary32 FMA.
% local
% -spec xar_cpp_fpx_prelude(map()) -> string().
xar_cpp_fpx_prelude(Used) ->
    xar_cge_m_prelude(
        Used,
        ("al_f64_fma")("inline double al_f64_fma(double a, double b, double c) { return std::fma(a, b, c); }\n"),
        ("al_f64_floor")("inline double al_f64_floor(double x) { return std::floor(x); }\n"),
        ("al_f64_ceil")("inline double al_f64_ceil(double x) { return std::ceil(x); }\n"),
        ("al_f64_trunc")("inline double al_f64_trunc(double x) { return std::trunc(x); }\n"),
        ("al_f32_fma")("inline double al_f32_fma(double a, double b, double c) {\n", "  return std::fma(static_cast<float>(a), static_cast<float>(b), static_cast<float>(c));\n}\n"),
        ("al_f16_widen")("inline double al_f16_widen(int64_t h) {\n", "  uint64_t sign = (static_cast<uint64_t>(h) & 0x8000) << 48;\n", "  uint64_t frac = h & 1023;\n", "  unsigned exp = (h >> 10) & 31;\n", "  if (exp == 0) return (sign ? -1.0 : 1.0) * (static_cast<double>(frac) * 0x1p-24);\n", "  if (exp == 31 && frac != 0) frac |= 512; // Quiet, preserving sign and payload.\n", "  return std::bit_cast<double>(sign | (uint64_t(exp == 31 ? 2047 : exp + 1008) << 52) | (frac << 42));\n}\n"),
        ("al_f16_narrow")("inline int64_t al_f16_narrow(double x) {\n", "  uint32_t bits = std::bit_cast<uint32_t>(static_cast<float>(x));\n", "  uint32_t sign = (bits >> 16) & 0x8000, exp = (bits >> 23) & 255, frac = bits & 0x7fffff;\n", "  if (exp == 255 && frac != 0) return 0x7e00;\n", "  if (exp >= 143) return sign | 0x7c00;\n", "  if (exp < 102) return sign;\n", "  unsigned shift = exp >= 113 ? 13 : 126 - exp;\n", "  uint32_t mant = exp >= 113 ? frac : frac | 0x800000;\n", "  uint32_t base = exp >= 113 ? (exp - 112) << 10 : 0;\n", "  // Add half minus one, plus the retained bit for ties-to-even.\n", "  uint32_t rounded = (mant + ((1u << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n", "  return sign | (base + rounded);\n}\n")
    ).

%% Compute transitive helper/type dependencies via single-pass linear scanning and emit the selective C++20 runtime prelude.
xar_cpp_render_prelude(Body) ->
    N = al_len(Body),
    Hset = xar_list_to_set(xar_cpp_helper_names()),
    Tset = xar_list_to_set(["AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox"]),
    U0a = xar_cpp_scan_al_loop(Body, 0, N, Hset, #{}),
    U0b = case (string_find(Body, "sexp(", 0) >= 0) of
        true -> al_put(U0a, "sexp", true);
        false -> U0a
    end,
    U0 = xar_cpp_scan_altypes_loop(Body, 0, N, Tset, U0b),
    U1 = case maps:is_key("al_is", U0) of
        true -> al_put(U0, "al_get_if", true);
        false -> U0
    end,
    U2 = case (maps:is_key("al_and", U1) orelse maps:is_key("al_or", U1)) of
        true -> al_put(U1, "al_truthy", true);
        false -> U1
    end,
    U3 = case (maps:is_key("al_truthy", U2) orelse
        maps:is_key("al_is_list", U2) orelse
        maps:is_key("al_list_empty", U2)) of
        true -> al_put(U2, "al_is_null", true);
        false -> U2
    end,
    U3b = case maps:is_key("al_is_list", U3) of
        true -> al_put(U3, "al_is_pair", true);
        false -> U3
    end,
    U3c = case maps:is_key("al_is_pid", U3b) of
        true -> al_put(U3b, "al_is_int", true);
        false -> U3b
    end,
    U4 = case (maps:is_key("al_error", U3c) orelse
        maps:is_key("al_cat", U3c) orelse
        maps:is_key("al_string_join", U3c) orelse
        maps:is_key("al_bytes_concat", U3c)) of
        true -> al_put(U3c, "al_str", true);
        false -> U3c
    end,
    U4b = case (maps:is_key("al_at_c", U4) orelse
        maps:is_key("al_nth", U4) orelse
        maps:is_key("al_vec_ref", U4)) of
        true -> al_put(U4, "al_at", true);
        false -> U4
    end,
    U4c = case (maps:is_key("al_at", U4b) orelse
        maps:is_key("al_vec_get_or", U4b) orelse
        maps:is_key("al_vec_set", U4b) orelse
        maps:is_key("al_sub", U4b) orelse
        maps:is_key("al_abs", U4b) orelse
        maps:is_key("al_put", U4b)) of
        true -> al_put(U4b, "al_int", true);
        false -> U4b
    end,
    U4d = case maps:is_key("al_vec_set", U4c) of
        true -> al_put(U4c, "al_f64", true);
        false -> U4c
    end,
    U4e = case maps:is_key("al_member", U4d) of
        true -> al_put(U4d, "al_equal", true);
        false -> U4d
    end,
    U5 = case (maps:is_key("al_self", U4e) orelse
        maps:is_key("al_make_pid", U4e) orelse
        maps:is_key("al_spawn", U4e)) of
        true -> al_put(U4e, "AlPid", true);
        false -> U4e
    end,
    U6 = case maps:is_key("al_cons", U5) of
        true -> al_put(U5, "AlPair", true);
        false -> U5
    end,
    U7 = case (maps:is_key("al_put", U6) orelse maps:is_key("al_del", U6)) of
        true -> al_put(U6, "AlMap", true);
        false -> U6
    end,
    NeedsVal = (maps:is_key("AlVal", U7) orelse
        maps:is_key("AlPair", U7) orelse
        maps:is_key("AlMap", U7) orelse
        maps:is_key("sexp", U7) orelse
        maps:is_key("al_list", U7) orelse
        maps:is_key("al_is_null", U7) orelse
        maps:is_key("al_and", U7) orelse
        maps:is_key("al_or", U7) orelse
        maps:is_key("al_if", U7) orelse
        maps:is_key("al_div", U7) orelse
        maps:is_key("al_fx_div", U7) orelse
        maps:is_key("al_mod", U7) orelse
        maps:is_key("al_shl", U7) orelse
        maps:is_key("al_shr", U7) orelse
        maps:is_key("al_fx_add", U7) orelse
        maps:is_key("al_fx_sub", U7) orelse
        maps:is_key("al_fx_mul", U7) orelse
        maps:is_key("al_fx_neg", U7) orelse
        maps:is_key("al_neg", U7) orelse
        maps:is_key("al_eq", U7) orelse
        maps:is_key("al_equal", U7) orelse
        maps:is_key("al_cons", U7) orelse
        maps:is_key("al_head", U7) orelse
        maps:is_key("al_tail", U7) orelse
        maps:is_key("al_list_head_or", U7) orelse
        maps:is_key("al_at", U7) orelse
        maps:is_key("al_at_c", U7) orelse
        maps:is_key("al_vec_get_or", U7) orelse
        maps:is_key("al_vec_from_list", U7) orelse
        maps:is_key("al_vec_make", U7) orelse
        maps:is_key("al_sub", U7) orelse
        maps:is_key("al_int", U7) orelse
        maps:is_key("al_f64", U7) orelse
        maps:is_key("al_str", U7) orelse
        maps:is_key("al_get", U7) orelse
        maps:is_key("al_map_get_or", U7) orelse
        maps:is_key("al_map_fold", U7) orelse
        maps:is_key("al_map_keys", U7) orelse
        maps:is_key("al_map_vals", U7) orelse
        maps:is_key("al_apply", U7) orelse
        maps:is_key("al_error", U7) orelse
        maps:is_key("al_big_int", U7) orelse
        maps:is_key("al_catch_return", U7) orelse
        maps:is_key("al_return_val", U7) orelse
        maps:is_key("al_future", U7) orelse
        maps:is_key("al_force", U7) orelse
        maps:is_key("al_recv", U7) orelse
        maps:is_key("al_recv_timeout", U7) orelse
        maps:is_key("al_quasiquote", U7) orelse
        maps:is_key("al_unquote", U7) orelse
        maps:is_key("al_unquote_splice", U7) orelse
        maps:is_key("al_values", U7) orelse
        maps:is_key("al_reverse", U7) orelse
        maps:is_key("al_format_sexp", U7) orelse
        maps:is_key("al_print", U7) orelse
        maps:is_key("al_print_err", U7) orelse
        maps:is_key("al_bytes_write_file", U7) orelse
        maps:is_key("al_try", U7) orelse
        maps:is_key("al_parse_lisp", U7) orelse
        maps:is_key("al_try_parse_lisp", U7) orelse
        maps:is_key("al_write_file", U7) orelse
        maps:is_key("al_write_stdout", U7) orelse
        maps:is_key("al_write_stderr", U7) orelse
        maps:is_key("al_sys_exec", U7) orelse
        maps:is_key("al_sys_stat", U7) orelse
        maps:is_key("al_sys_env", U7) orelse
        maps:is_key("al_sys_sleep_ms", U7) orelse
        maps:is_key("al_send", U7) orelse
        maps:is_key("al_monitor", U7) orelse
        maps:is_key("al_node_listen", U7) orelse
        maps:is_key("al_node_connect", U7) orelse
        maps:is_key("al_node_send", U7) orelse
        maps:is_key("al_pmap", U7) orelse
        maps:is_key("al_pfold", U7) orelse
        maps:is_key("al_jit_call", U7) orelse
        maps:is_key("al_assoc", U7)),
    U8 = case al_truthy(NeedsVal) of
        true -> al_put(U7, "AlVal", true);
        false -> U7
    end,
    T21 = xar_t21_cpp_prelude(Body),
    case ((al_len(maps:keys(U8)) =:= 0) andalso (al_len(T21) =:= 0)) of
        true -> "";
        false -> ("// Alien C++20 lightweight runtime declarations\n" ++ xar_cpp_prelude_code(U8) ++ xar_cpp_fpx_prelude(U8) ++ T21 ++ "\n")
    end.

%% Check whether `needle` appears in the tiny `prelude` first before scanning `body`.
xar_cpp_has_in_either(Prelude, Body, Needle) ->
    case xar_str_contains_p(Prelude, Needle) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xar_str_contains_p(Body, Needle)
    end.

%% Emit minimal standard C++20 `#include` headers, probing the small prelude before scanning `body`.
xar_cpp_render_includes(Prelude, Body) ->
    NeedAny = xar_str_contains_p(Prelude, "std::any"),
    NeedBit = xar_str_contains_p(Prelude, "std::bit_cast"),
    NeedCmath = case xar_str_contains_p(Prelude, "std::fma") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xar_str_contains_p(Prelude, "std::isnan") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xar_str_contains_p(Prelude, "std::sqrt") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xar_str_contains_p(Prelude, "std::floor") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xar_str_contains_p(Prelude, "std::ceil") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case xar_str_contains_p(Prelude, "std::trunc") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case xar_str_contains_p(Prelude, "std::round") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            xar_str_contains_p(Prelude, "std::fabs")
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end,
    NeedCstddef = case xar_cpp_has_in_either(Prelude, Body, "std::size_t") of
        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
        _ ->
            xar_cpp_has_in_either(Prelude, Body, "std::nullptr_t")
    end,
    NeedLimits = xar_cpp_has_in_either(Prelude, Body, "std::numeric_limits"),
    NeedStdexcept = case xar_cpp_has_in_either(Prelude, Body, "std::runtime_error") of
        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
        _ ->
            case xar_str_contains_p(Prelude, "std::out_of_range") of
                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                _ ->
                    case xar_str_contains_p(Prelude, "std::overflow_error") of
                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                        _ ->
                            xar_str_contains_p(Prelude, "std::domain_error")
                    end
            end
    end,
    NeedSv = xar_str_contains_p(Prelude, "std::string_view"),
    NeedTuple = case xar_cpp_has_in_either(Prelude, Body, "std::tuple") of
        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
        _ ->
            xar_str_contains_p(Body, "std::make_tuple")
    end,
    NeedTt = case xar_str_contains_p(Prelude, "std::is_") of
        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
        _ ->
            case xar_str_contains_p(Prelude, "std::decay_t") of
                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                _ ->
                    case xar_str_contains_p(Prelude, "std::enable_if_t") of
                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                        _ ->
                            case xar_str_contains_p(Prelude, "std::conditional_t") of
                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                _ ->
                                    case xar_str_contains_p(Body, "std::type_identity_t") of
                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                        _ ->
                                            xar_str_contains_p(Body, "std::decay_t")
                                    end
                            end
                    end
            end
    end,
    NeedConcepts = case xar_cpp_has_in_either(Prelude, Body, "std::convertible_to") of
        AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
        _ ->
            xar_cpp_has_in_either(Prelude, Body, "std::same_as")
    end,
    (case al_truthy(NeedAny) of
    true -> "#include <any>\n";
    false -> ""
end ++ case al_truthy(NeedBit) of
    true -> "#include <bit>\n";
    false -> ""
end ++ case al_truthy(NeedCmath) of
    true -> "#include <cmath>\n";
    false -> ""
end ++ case al_truthy(NeedConcepts) of
    true -> "#include <concepts>\n";
    false -> ""
end ++ case al_truthy(NeedCstddef) of
    true -> "#include <cstddef>\n";
    false -> ""
end ++ "#include <cstdint>\n" ++ "#include <functional>\n" ++ case al_truthy(NeedLimits) of
    true -> "#include <limits>\n";
    false -> ""
end ++ "#include <memory>\n" ++ "#include <optional>\n" ++ case al_truthy(NeedStdexcept) of
    true -> "#include <stdexcept>\n";
    false -> ""
end ++ "#include <string>\n" ++ case al_truthy(NeedSv) of
    true -> "#include <string_view>\n";
    false -> ""
end ++ case al_truthy(NeedTuple) of
    true -> "#include <tuple>\n";
    false -> ""
end ++ case al_truthy(NeedTt) of
    true -> "#include <type_traits>\n";
    false -> ""
end ++ "#include <unordered_map>\n" ++ "#include <utility>\n" ++ "#include <variant>\n" ++ "#include <vector>\n\n").

%% Emit the C++20 view summary header comment and optional file-level effect summary.
xar_cpp_render_banner(Stats) ->
    Df = al_at(Stats, 0),
    St = al_at(Stats, 1),
    Ef = al_at(Stats, 2),
    Head = ("// [Alien pure view (cpp) | " ++ al_str(Df) ++ " fns, " ++ al_str(St) ++ " structs | " ++ al_str(Ef) ++ " effectful]\n"),
    Eff = xar_format_effects(Stats),
    EffLine = case (Eff =:= nil orelse Eff =:= []) of
        true -> "";
        false -> ("// effects: " ++ Eff ++ "\n")
    end,
    (Head ++ EffLine ++ "\n").

%% Record a PascalCase declared type name in `stbl`'s scope-keyed `__cpp_decl_types_*` set for C-C3 template-param disambiguation.
xar_cpp_record_decl_type(ModPfx, Pname, Stbl) ->
    Key = case (ModPfx =:= nil orelse ModPfx =:= []) of
        true -> "__cpp_decl_types_top";
        false -> ("__cpp_decl_types_" ++ ModPfx)
    end,
    Cur = maps:get(Key, Stbl, nil),
    M = case (Cur =:= nil orelse Cur =:= []) of
        true -> #{};
        false -> Cur
    end,
    al_put(Stbl, Key, al_put(M, Pname, true)).

%% Extract field type expressions (or `nil` for untyped fields) from a struct/variant field list.
xar_cpp_extract_field_tys(Fields, Acc) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            {values, _Fs, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            xar_cpp_extract_field_tys(
                al_cdr(Fields),
                al_cons(case al_truthy(HasTy) of
                    true -> Ty;
                    false -> nil
                end, Acc)
            )
    end.

%% Register `<struct>-<field>` accessor mappings (and boxed field flags for `->` access) in `stbl`.
xar_cpp_prescan_struct_accs(ModPfx, Slow, Fields, BoxSet, Kw, Stbl) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Stbl;
        false ->
            {values, Fsym, HasTy, Ty} = xar_split_typed_item(al_car(Fields)),
            Fraw = al_str(Fsym),
            Flow = string:lowercase(Fraw),
            Akey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> (Slow ++ "-" ++ Flow);
                false -> (ModPfx ++ "/" ++ Slow ++ "-" ++ Flow)
            end,
            Cfld = xar_cpp_sanitize_ident(Fraw, Kw),
            S1 = xar_cpp_put_in(Stbl, "__cpp_accs", Akey, Cfld),
            IsBx = case al_truthy(HasTy) of
                true ->
                    case (not (BoxSet =:= nil orelse BoxSet =:= [])) of
                        true ->
                            case case is_atom(Ty) of
                                true ->
                                    begin
                                        {values, _B, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
                                        maps:is_key(Nm, BoxSet)
                                    end;
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (is_list(Ty) andalso Ty =/= []) of
                                        true ->
                                            case is_atom(al_car(Ty)) of
                                                true ->
                                                    begin
                                                        {values, _B_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                                                        maps:is_key(Hn, BoxSet)
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            S2 = case al_truthy(IsBx) of
                true -> xar_cpp_put_in(S1, "__cpp_acc_boxed", Akey, true);
                false -> S1
            end,
            xar_cpp_prescan_struct_accs(ModPfx, Slow, al_cdr(Fields), BoxSet, Kw, S2)
    end.

%% Set `key` to `val` in the nested prescan table `stbl[tbl]`, creating that table on first use.
% local
xar_cpp_put_in(Stbl, Tbl, Key, Val) ->
    M0 = maps:get(Tbl, Stbl, nil),
    al_put(Stbl, Tbl, al_put(case (M0 =:= nil orelse M0 =:= []) of
    true -> #{};
    false -> M0
end, Key, Val)).

%% Register a qualified predicate entry `(cons mod-pfx pshort)` under `pkey` in `stbl["__cpp_preds"]`.
xar_cpp_put_pred(Pkey, ModPfx, Pshort, Stbl) ->
    xar_cpp_put_in(Stbl, "__cpp_preds", Pkey, al_cons(ModPfx, Pshort)).

%% Collect lowercased names of all `struct`/`defstruct`/`data`/`deftype` declared in a scope for boxed-accessor prescan.
xar_cpp_prescan_scope_types(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_truthy(xar_str_eq2(al_str(al_car(F)), "struct", "defstruct")) orelse
                    al_truthy(xar_str_eq2(al_str(al_car(F)), "data", "deftype"))) andalso
                (xar_proper_list_len(F) >= 2) andalso
                (is_atom(al_car(al_cdr(F))) orelse
                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                true ->
                    {values, _Ts, Traw, _Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                    xar_cpp_prescan_scope_types(al_cdr(Forms), al_put(Acc, string:lowercase(Traw), true));
                false -> xar_cpp_prescan_scope_types(al_cdr(Forms), Acc)
            end
    end.

%% Record C++20 generic/single/renamed ADT variant metadata, owner types, field types, qualified predicates, and declared type names in `stbl`.
xar_cpp_prescan_data_variants(Vs, ModPfx, Tlow, Tname, Tps, IsMulti, Tarity, BoxSet, Kw, Stbl) ->
    case (not (is_list(Vs) andalso Vs =/= [])) of
        true -> Stbl;
        false ->
            V = al_car(Vs),
            Vraw = case (is_list(V) andalso V =/= []) of
                true -> al_str(al_car(V));
                false -> al_str(V)
            end,
            Vlow = string:lowercase(Vraw),
            Vkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> Vlow;
                false -> (ModPfx ++ "/" ++ Vlow)
            end,
            Vshort0 = xar_cpp_decl_pascal(Vraw, ModPfx, Stbl, Kw),
            Same = ((Tlow =:= Vlow) orelse (xar_cpp_short_type_name(Tname) =:= Vshort0)),
            Vshort = case (al_truthy(Same) andalso al_truthy(IsMulti)) of
                true -> (Vshort0 ++ "Variant");
                false -> Vshort0
            end,
            S0 = xar_cpp_record_decl_type(
                ModPfx,
                Vshort,
                xar_cpp_record_decl_type(ModPfx, Vshort0, al_put(Stbl, ("__cpp_vowner___adt_" ++ Vkey), Tname))
            ),
            S1 = case (al_truthy(Same) andalso (not al_truthy(IsMulti))) of
                true -> al_put(S0, ("__cpp_single___adt_" ++ Vkey), true);
                false -> case (al_truthy(Same) andalso al_truthy(IsMulti)) of
                    true -> Ren = case (ModPfx =:= nil orelse ModPfx =:= []) of
                        true -> Vshort;
                        false -> (xar_cpp_fmt_mod_path(ModPfx, Kw) ++ "::" ++ Vshort)
                    end,
                    al_put(S0, ("__cpp_vrename___adt_" ++ Vkey), Ren);
                    false -> S0
                end
            end,
            S2 = case (Tarity > 0) of
                true -> al_put(al_put(S1, ("__cpp_vgeneric___adt_" ++ Vkey), Tname), ("__cpp_vtarity___adt_" ++ Vkey), Tarity);
                false -> S1
            end,
            Ftys = case (is_list(V) andalso V =/= []) of
                true -> xar_cpp_extract_field_tys(al_cdr(V), nil);
                false -> nil
            end,
            S2b = case ((is_list(V) andalso V =/= []) andalso (not (Ftys =:= nil orelse Ftys =:= []))) of
                true -> al_put(S2, ("__cpp_vinfo___adt_" ++ Vkey), al_cons(Tps, Ftys));
                false -> S2
            end,
            S3 = case (is_list(V) andalso V =/= []) of
                true -> xar_cpp_prescan_struct_accs(ModPfx, Vlow, al_cdr(V), BoxSet, Kw, S2b);
                false -> S2b
            end,
            Pkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                true -> (Vlow ++ "-p");
                false -> (ModPfx ++ "/" ++ Vlow ++ "-p")
            end,
            S4 = xar_cpp_put_pred(Pkey, ModPfx, Vshort, S3),
            xar_cpp_prescan_data_variants(al_cdr(Vs), ModPfx, Tlow, Tname, Tps, IsMulti, Tarity, BoxSet, Kw, S4)
    end.

%% Prescan C++20 structs, ADTs, type aliases, field accessors, qualified predicates, `-> bool` functions, and param types into `stbl`.
xar_cpp_prescan_extras_loop(Forms, ModPfx, Kw, Stbl, Cases, ScopeTys, DefinedTys) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Stbl;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_cpp_prescan_extras_loop(Rem, ModPfx, Kw, Stbl, Cases, ScopeTys, DefinedTys);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Mpfx = string:lowercase(al_str(al_car(al_cdr(F)))),
                        Mtys = xar_cpp_prescan_scope_types(al_cdr(al_cdr(F)), #{}),
                        S1 = xar_cpp_prescan_extras_loop(al_cdr(al_cdr(F)), Mpfx, Kw, Stbl, Cases, Mtys, #{}),
                        xar_cpp_prescan_extras_loop(Rem, ModPfx, Kw, S1, Cases, ScopeTys, DefinedTys);
                        false -> case (al_truthy(xar_str_eq2(Hn, "struct", "defstruct")) andalso
                            (Flen >= 2) andalso
                            (is_atom(al_car(al_cdr(F))) orelse
                                (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                            true -> {values, _Ssym, Sraw, _Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                            Slow = string:lowercase(Sraw),
                            Menv = xar_env_with_mod(xar_cpp_env_empty(Stbl), ModPfx, #{}, #{}),
                            Sshort = xar_cpp_decl_pascal(Sraw, ModPfx, Stbl, Kw),
                            Fields = xar_struct_fields_ctx(F, Stbl, #{}, xar_env_to_mod_ctx(Menv)),
                            UndefSet = al_put(xar_cpp_diff_sets(maps:keys(ScopeTys), DefinedTys, #{}), Slow, true),
                            S0 = xar_cpp_record_decl_type(ModPfx, Sshort, Stbl),
                            S1_1 = xar_cpp_prescan_struct_accs(ModPfx, Slow, Fields, UndefSet, Kw, S0),
                            Pkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                true -> (Slow ++ "-p");
                                false -> (ModPfx ++ "/" ++ Slow ++ "-p")
                            end,
                            S2 = xar_cpp_put_pred(Pkey, ModPfx, Sshort, S1_1),
                            xar_cpp_prescan_extras_loop(Rem, ModPfx, Kw, S2, Cases, ScopeTys, al_put(DefinedTys, Slow, true));
                            false -> case (al_truthy(xar_str_eq2(Hn, "data", "deftype")) andalso
                                (Flen >= 2) andalso
                                (is_atom(al_car(al_cdr(F))) orelse
                                    (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                true -> {values, _Tsym, Traw, Tps0} = xar_split_type_hdr(al_car(al_cdr(F))),
                                {values, Vtps, _Evs} = xar_partition_tparams(Tps0),
                                Vs = al_cdr(al_cdr(F)),
                                Tlow = string:lowercase(Traw),
                                Stbl0 = case (Hn =:= "deftype") of
                                    true -> xar_prescan_data_variants(Tlow, Vs, Stbl, Cases, ModPfx);
                                    false -> Stbl
                                end,
                                Tshort = xar_cpp_decl_pascal(Traw, ModPfx, Stbl0, Kw),
                                Tname = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                    true -> Tshort;
                                    false -> (xar_cpp_fmt_mod_path(ModPfx, Kw) ++ "::" ++ Tshort)
                                end,
                                IsMulti = ((is_list(Vs) andalso Vs =/= []) andalso al_pairp(al_cdr(Vs))),
                                Tarity = xar_proper_list_len(Vtps),
                                UndefSet_1 = al_put(xar_cpp_diff_sets(maps:keys(ScopeTys), DefinedTys, #{}), Tlow, true),
                                S0_1 = xar_cpp_record_decl_type(ModPfx, Tshort, Stbl0),
                                S0b = case (Tarity =:= 0) of
                                    true ->
                                        xar_cpp_put_pred(
                                            case (ModPfx =:= nil orelse ModPfx =:= []) of
                                                true -> (Tlow ++ "-p");
                                                false -> (ModPfx ++ "/" ++ Tlow ++ "-p")
                                            end,
                                            ModPfx,
                                            Tshort,
                                            S0_1
                                        );
                                    false -> S0_1
                                end,
                                S1_2 = xar_cpp_prescan_data_variants(Vs, ModPfx, Tlow, Tname, Vtps, IsMulti, Tarity, UndefSet_1, Kw, S0b),
                                xar_cpp_prescan_extras_loop(Rem, ModPfx, Kw, S1_2, Cases, ScopeTys, al_put(DefinedTys, Tlow, true));
                                false -> case ((Hn =:= "type") andalso
                                    (Flen >= 3) andalso
                                    (is_atom(al_car(al_cdr(F))) orelse
                                        (al_pairp(al_car(al_cdr(F))) andalso is_atom(al_car(al_car(al_cdr(F))))))) of
                                    true -> {values, _Tsym_1, Traw_1, Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                                    Cname = xar_cpp_decl_pascal(Traw_1, ModPfx, Stbl, Kw),
                                    S0_2 = xar_cpp_record_decl_type(ModPfx, Cname, Stbl),
                                    S1_3 = case (Tps =:= nil orelse Tps =:= []) of
                                        true ->
                                            Menv_1 = xar_env_with_mod(xar_cpp_env_empty(S0_2), ModPfx, #{}, #{}),
                                            Rhs = xar_cpp_render_type(al_car(al_cdr(al_cdr(F))), Kw, Menv_1, S0_2),
                                            Al0 = maps:get("__cpp_aliases", S0_2, nil),
                                            Al1 = case (Al0 =:= nil orelse Al0 =:= []) of
                                                true -> #{};
                                                false -> Al0
                                            end,
                                            Al2 = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                                true -> al_put(Al1, Cname, Rhs);
                                                false -> al_put(al_put(Al1, (ModPfx ++ "::" ++ Cname), Rhs), (xar_cpp_fmt_mod_path(ModPfx, Kw) ++ "::" ++ Cname), Rhs)
                                            end,
                                            al_put(S0_2, "__cpp_aliases", Al2);
                                        false -> S0_2
                                    end,
                                    xar_cpp_prescan_extras_loop(Rem, ModPfx, Kw, S1_3, Cases, ScopeTys, DefinedTys);
                                    false -> case ((Flen >= 3) andalso
                                        ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                                        true -> {values, _Fsym, Fraw, Tps0_1} = xar_split_fn_hdr(al_car(al_cdr(F))),
                                        {values, Vtps_1, Evs} = xar_partition_tparams(Tps0_1),
                                        Params = al_car(al_cdr(al_cdr(F))),
                                        Rest = al_cdr(al_cdr(al_cdr(F))),
                                        Evset = case (Evs =:= nil orelse Evs =:= []) of
                                            true -> nil;
                                            false -> xar_tparam_strs_to_set(Evs, #{})
                                        end,
                                        Vtpset = case (Vtps_1 =:= nil orelse Vtps_1 =:= []) of
                                            true -> nil;
                                            false -> xar_tparam_strs_to_set(Vtps_1, #{})
                                        end,
                                        Ptys = case (is_list(Params) andalso Params =/= []) of
                                            true -> xar_go_extract_param_tys(Params, Stbl, nil);
                                            false -> nil
                                        end,
                                        Flow = string:lowercase(Fraw),
                                        Fkey = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                            true -> Flow;
                                            false -> (ModPfx ++ "/" ++ Flow)
                                        end,
                                        S1_4 = case (Ptys =:= nil orelse Ptys =:= []) of
                                            true -> Stbl;
                                            false -> xar_cpp_put_in(Stbl, "__cpp_fn_ptys", Fkey, al_vec([ModPfx, Vtpset, Ptys]))
                                        end,
                                        {values, HasRet, RawRet, _Hc, _Cs, _Rq, _En, _Dc, _Body} = xar_split_defun_parts_ev(Rest, Evset),
                                        IsBool = case al_truthy(HasRet) of
                                            true ->
                                                case is_atom(RawRet) of
                                                    true ->
                                                        xar_str_eq2(string:lowercase(al_str(RawRet)), "bool", "boolean");
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end,
                                        IsOpt = case al_truthy(HasRet) of
                                            true ->
                                                ((is_list(RawRet) andalso RawRet =/= []) andalso
                                                    is_atom(al_car(RawRet)) andalso
                                                    (string:lowercase(al_str(al_car(RawRet))) =:= "?"));
                                            false -> nil
                                        end,
                                        Menv_2 = case (ModPfx =:= nil orelse ModPfx =:= []) of
                                            true -> xar_cpp_env_empty(S1_4);
                                            false -> xar_env_with_mod(xar_cpp_env_empty(S1_4), ModPfx, #{}, #{})
                                        end,
                                        IsLst = case al_truthy(HasRet) of
                                            true ->
                                                xar_cpp_alien_ty_is_list_p(RawRet, Menv_2, S1_4);
                                            false -> nil
                                        end,
                                        S2_1 = case al_truthy(IsBool) of
                                            true -> xar_cpp_put_in(S1_4, "__cpp_fn_bool", Fkey, true);
                                            false -> S1_4
                                        end,
                                        S3 = case al_truthy(IsOpt) of
                                            true -> xar_cpp_put_in(S2_1, "__cpp_fn_opt", Fkey, true);
                                            false -> S2_1
                                        end,
                                        S4 = case al_truthy(IsLst) of
                                            true -> xar_cpp_put_in(S3, "__cpp_fn_list", Fkey, true);
                                            false -> S3
                                        end,
                                        S5 = case (al_truthy(HasRet) andalso
                                            (not (Vtps_1 =:= nil orelse Vtps_1 =:= [])) andalso
                                            (not al_null(xar_t15_where(al_car(al_cdr(F)))))) of
                                            true -> xar_cpp_put_in(S4, "__cpp_fn_t15_ret", Fkey, al_vec([Vtps_1, RawRet]));
                                            false -> S4
                                        end,
                                        xar_cpp_prescan_extras_loop(Rem, ModPfx, Kw, S5, Cases, ScopeTys, DefinedTys);
                                        false -> xar_cpp_prescan_extras_loop(Rem, ModPfx, Kw, Stbl, Cases, ScopeTys, DefinedTys)
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Entrypoint for C++20 extra prescan collecting scope types, aliases, accessors, predicates, and function signatures.
xar_cpp_prescan_extras(Forms, ModPfx, Kw, Stbl, Cases) ->
    Stys = xar_cpp_prescan_scope_types(Forms, #{}),
    xar_cpp_prescan_extras_loop(Forms, ModPfx, Kw, Stbl, Cases, Stys, #{}).

%% Full C++20 rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, scope ordering, forward
%% decls, single-pass prelude, the checked exact-numeric preamble, includes, and UTF-8 hygiene.
xar_render_cpp_program_full(Forms0, Annotate, Cases, Docs) ->
    R = begin
        % with-arena
        {values, Forms, Info} = xar_t11_prepare(Forms0, "cpp"),
        Stats = xar_prescan_with_cases(Forms, Cases),
        StblBase = al_at(Stats, 7),
        Kw = xar_cpp_build_mangle(Forms, StblBase),
        Stbl00 = xar_fix_pascal_collisions(al_put(StblBase, "__kw_cpp", Kw)),
        Stbl0 = xar_t11_stbl(Stbl00, Info, "cpp"),
        Stbl = xar_cpp_prescan_extras(Forms, nil, Kw, Stbl0, Cases),
        Banner = xar_cpp_render_banner(Stats),
        Env0 = xar_cpp_env_seed_top_defs(Forms, xar_cpp_env_empty(Stbl)),
        Body = xar_cpp_render_scope(Forms, Env0, Stbl, Annotate, Docs, "t:"),
        Numpre = xar_t11_num_prelude("cpp", Stbl),
        Prelude0 = xar_cpp_render_prelude((Numpre ++ Body)),
        Prelude = (Prelude0 ++ Numpre),
        Incs = xar_cpp_render_includes(Prelude, Body),
        Full = (Prelude ++ Body),
        Out = xar_cpp_fix_utf8(
            case (al_len(Body) =:= 0) of
                true -> (Banner ++ Incs);
                false -> (Banner ++ Incs ++ Full)
            end
        ),
        al_vec([Out, al_at(Stats, 0), al_at(Stats, 1), al_at(Stats, 2), xar_count_lines(Out)])
    end,
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3), al_at(R, 4)}.

%% Render parsed Alien forms to C++20 without raw-source docblocks.
xar_render_cpp_program(Forms, Annotate, Cases) ->
    xar_render_cpp_program_full(Forms, Annotate, Cases, #{}).

%% Render an Alien file to C++20 using raw source text to preserve declaration casing and `///` docblocks.
xar_render_cpp_program_src(Src, Forms, Annotate) ->
    xar_render_cpp_program_full(Forms, Annotate, xar_scan_decl_cases(Src), xar_scan_docblocks(Src)).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
    end.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_equal(A, B) -> A =:= B.

al_eq(A, B) -> A =:= B.

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_f64_trunc(X) when X == 0.0 -> X;
al_f64_trunc(X) when X < 0.0 -> math:ceil(X);
al_f64_trunc(X) -> math:floor(X).

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_vec_sum({al_vec, L}) -> lists:sum(L);
al_vec_sum(L) when is_list(L) -> lists:sum(L).

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_future(Thunk) ->
    Ref = make_ref(),
    Parent = self(),
    spawn(fun() -> Parent ! {Ref, Thunk()} end),
    {al_future, Ref}.

al_force({al_future, Ref}) ->
    receive {Ref, Val} -> Val end.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

