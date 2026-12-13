// [Alien pure view (go) | 33 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPid[M any] any

type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
	}
}
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
	default:
		return nil
	}
}
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// Declare foundational C++20 value types selected by the dependency set.
// local
func xarCppPreludeBaseTypes(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"AlSym"("al_sym")(
			"struct AlSym {\n",
			"  std::string name;\n",
			"  bool operator==(const AlSym&) const = default;\n",
			"};\n",
			"template <> struct std::hash<AlSym> {\n",
			"  std::size_t operator()(const AlSym& s) const noexcept { return std::hash<std::string>{}(s.name); }\n",
			"};\n\n",
		),
		"AlPid"(
			"template <typename M = void>\n",
			"struct AlPid {\n",
			"  int64_t id{};\n",
			"  AlPid() = default;\n",
			"  AlPid(int64_t v) : id(v) {}\n",
			"  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>\n",
			"  AlPid(const AlPid<U>& o) : id(o.id) {}\n",
			"  operator int64_t() const { return id; }\n",
			"  bool operator==(const AlPid&) const = default;\n",
			"};\n\n",
		),
		"AlBox"("al_unbox")(
			"template <typename T, typename U> struct al_box_accepts : std::is_same<T, U> {};\n",
			"template <typename... Alts, typename U>\n",
			"struct al_box_accepts<std::variant<Alts...>, U>\n",
			"  : std::bool_constant<std::is_same_v<std::variant<Alts...>, U> || (std::is_same_v<Alts, U> || ...)> {};\n",
			"template <typename T> struct AlBox {\n",
			"  std::shared_ptr<T> ptr;\n",
			"  AlBox() = default;\n",
			"  AlBox(std::nullptr_t) : ptr(nullptr) {}\n",
			"  AlBox(std::shared_ptr<T> p) : ptr(std::move(p)) {}\n",
			"  template <typename U, std::enable_if_t<al_box_accepts<T, std::decay_t<U>>::value, int> = 0>\n",
			"  AlBox(U&& v) : ptr(std::make_shared<T>(std::forward<U>(v))) {}\n",
			"  const T& operator*() const { return *ptr; }\n",
			"  T& operator*() { return *ptr; }\n",
			"  const T* operator->() const { return ptr.get(); }\n",
			"  T* operator->() { return ptr.get(); }\n",
			"  explicit operator bool() const { return ptr != nullptr; }\n",
			"  bool is_null() const { return ptr == nullptr; }\n",
			"  operator const T&() const { return *ptr; }\n",
			"};\n\n",
		),
	)
}

// Define the dynamic value and hash implementation when AlVal is needed.
// local
func xarCppPreludeDynamicValue(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"AlVal"(
			"struct AlVal {\n",
			"  enum class Kind : uint8_t { Nil, Bool, Int, F64, Str, Sym, Other } kind = Kind::Nil;\n",
			"  int64_t iv = 0;\n",
			"  double fv = 0.0;\n",
			"  std::string sv{};\n",
			"  std::any ov{};\n",
			"  AlVal() = default;\n",
			"  AlVal(std::nullptr_t) : kind(Kind::Nil) {}\n",
			"  AlVal(bool b) : kind(b ? Kind::Bool : Kind::Nil), iv(b ? 1 : 0) {}\n",
			"  template <typename T, std::enable_if_t<std::is_integral_v<std::decay_t<T>> && !std::is_same_v<std::decay_t<T>, bool>, int> = 0>\n",
			"  AlVal(T x) : kind(Kind::Int), iv(static_cast<int64_t>(x)) {}\n",
			"  template <typename T, std::enable_if_t<std::is_floating_point_v<std::decay_t<T>>, int> = 0>\n",
			"  AlVal(T x) : kind(Kind::F64), fv(static_cast<double>(x)) {}\n",
			"  AlVal(std::string s) : kind(Kind::Str), sv(std::move(s)) {}\n",
			"  AlVal(const char* s) : kind(s ? Kind::Str : Kind::Nil), sv(s ? s : \"\") {}\n",
			"  AlVal(const AlVal&) = default;\n",
			"  AlVal(AlVal&&) = default;\n",
			"  AlVal& operator=(const AlVal&) = default;\n",
			"  AlVal& operator=(AlVal&&) = default;\n",
			"  template <typename T, std::enable_if_t<\n",
			"    !std::is_same_v<std::decay_t<T>, AlVal> &&\n",
			"    !std::is_same_v<std::decay_t<T>, std::nullptr_t> &&\n",
			"    !std::is_same_v<std::decay_t<T>, bool> &&\n",
			"    !std::is_integral_v<std::decay_t<T>> &&\n",
			"    !std::is_floating_point_v<std::decay_t<T>> &&\n",
			"    !std::is_same_v<std::decay_t<T>, std::string> &&\n",
			"    !std::is_same_v<std::decay_t<T>, const char*> &&\n",
			"    !std::is_same_v<std::decay_t<T>, char*>, int> = 0>\n",
			"  AlVal(T&& x) : kind(Kind::Other) {\n",
			"    if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) {\n",
			"      kind = Kind::Sym; sv = x.name;\n",
			"    } else if constexpr (requires { x.has_value(); *x; }) {\n",
			"      if (x.has_value()) *this = AlVal(*x);\n",
			"      else kind = Kind::Nil;\n",
			"    } else if constexpr (std::is_copy_constructible_v<std::decay_t<T>>) { ov = std::forward<T>(x); }\n",
			"    else { (void)x; }\n",
			"  }\n",
			"  bool is_null() const { return kind == Kind::Nil; }\n",
			"  bool is_int() const { return kind == Kind::Int; }\n",
			"  bool is_f64() const { return kind == Kind::F64; }\n",
			"  bool is_str() const { return kind == Kind::Str; }\n",
			"  bool is_sym() const { return kind == Kind::Sym; }\n",
			"  explicit operator bool() const { return !is_null(); }\n",
			"  operator int64_t() const { return kind == Kind::Int ? iv : (kind == Kind::F64 ? static_cast<int64_t>(fv) : 0); }\n",
			"  explicit operator double() const { return kind == Kind::F64 ? fv : (kind == Kind::Int ? static_cast<double>(iv) : 0.0); }\n",
			"  operator std::string() const { return sv; }\n",
			func() any { if (alHas(used, "AlSym") || alHas(used, "al_sym")) { return "  operator AlSym() const { return AlSym{sv}; }\n" }; return "" }(),
			"  template <typename T> operator std::vector<T>() const { if (const auto* p = std::any_cast<std::vector<T>>(&ov)) return *p; return {}; }\n",
			"  template <typename K, typename V> operator std::unordered_map<K, V>() const { if (const auto* p = std::any_cast<std::unordered_map<K, V>>(&ov)) return *p; return {}; }\n",
			"  template <typename A, typename B> operator std::pair<A, B>() const { if (const auto* p = std::any_cast<std::pair<A, B>>(&ov)) return *p; return {}; }\n",
			"  template <typename... Ts> operator std::tuple<Ts...>() const { if (const auto* p = std::any_cast<std::tuple<Ts...>>(&ov)) return *p; return {}; }\n",
			"  template <typename T> const T* try_as() const { return std::any_cast<T>(&ov); }\n",
			"  template <typename... Args> AlVal operator()(Args&&...) const { return {}; }\n",
			"  AlVal operator-() const {\n",
			"    if (kind == Kind::Int) return AlVal(static_cast<int64_t>(0ULL - static_cast<uint64_t>(iv)));\n",
			"    if (kind == Kind::F64) return AlVal(-fv);\n",
			"    return {};\n",
			"  }\n",
			"  AlVal operator~() const { return kind == Kind::Int ? AlVal(~iv) : AlVal{}; }\n",
			"  bool operator!() const { return is_null(); }\n",
			"  template <typename T> static constexpr bool is_mix_v = std::is_arithmetic_v<std::decay_t<T>> || std::is_same_v<std::decay_t<T>, std::nullptr_t> || std::is_same_v<std::decay_t<T>, std::string> || std::is_same_v<std::decay_t<T>, const char*>;\n",
			"  template <typename A, typename B> static constexpr bool is_mixed_pair_v = (std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>) || (is_mix_v<A> && std::is_same_v<std::decay_t<B>, AlVal>);\n",
			"  friend AlVal operator+(const AlVal& a, const AlVal& b) {\n",
			"    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) + static_cast<uint64_t>(b.iv)));\n",
			"    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv + b.fv);\n",
			"    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n",
			"    return {};\n",
			"  }\n",
			"  friend AlVal operator-(const AlVal& a, const AlVal& b) {\n",
			"    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) - static_cast<uint64_t>(b.iv)));\n",
			"    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv - b.fv);\n",
			"    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n",
			"    return {};\n",
			"  }\n",
			"  friend AlVal operator*(const AlVal& a, const AlVal& b) {\n",
			"    if (a.kind == Kind::Int && b.kind == Kind::Int) return AlVal(static_cast<int64_t>(static_cast<uint64_t>(a.iv) * static_cast<uint64_t>(b.iv)));\n",
			"    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv * b.fv);\n",
			"    if ((a.kind == Kind::Int && b.kind == Kind::F64) || (a.kind == Kind::F64 && b.kind == Kind::Int)) throw std::domain_error(\"Alien arithmetic: cannot mix int and f64 (Alien raises a type error)\");\n",
			"    return {};\n",
			"  }\n",
			"  friend AlVal operator/(const AlVal& a, const AlVal& b) {\n",
			"    if (a.kind == Kind::F64 && b.kind == Kind::F64) return AlVal(a.fv / b.fv);\n",
			"    return {};\n",
			"  }\n",
			"  friend AlVal operator%(const AlVal&, const AlVal&) { return {}; }\n",
			"  friend AlVal operator<<(const AlVal&, const AlVal&) { return {}; }\n",
			"  friend AlVal operator>>(const AlVal&, const AlVal&) { return {}; }\n",
			"  friend AlVal operator&(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv & b.iv) : AlVal{}; }\n",
			"  friend AlVal operator|(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv | b.iv) : AlVal{}; }\n",
			"  friend AlVal operator^(const AlVal& a, const AlVal& b) { return (a.kind == Kind::Int && b.kind == Kind::Int) ? AlVal(a.iv ^ b.iv) : AlVal{}; }\n",
			"  friend bool operator==(const AlVal& a, const AlVal& b) {\n",
			"    if (a.kind != b.kind) return false;\n",
			"    switch (a.kind) {\n",
			"      case Kind::Nil: return true;\n",
			"      case Kind::Bool:\n",
			"      case Kind::Int: return a.iv == b.iv;\n",
			"      case Kind::F64: return a.fv == b.fv;\n",
			"      case Kind::Str:\n",
			"      case Kind::Sym: return a.sv == b.sv;\n",
			"      default: return false;\n",
			"    }\n",
			"  }\n",
			"  friend bool operator<(const AlVal& a, const AlVal& b) {\n",
			"    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv < b.iv;\n",
			"    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv < b.fv;\n",
			"    return false;\n",
			"  }\n",
			"  friend bool operator<=(const AlVal& a, const AlVal& b) {\n",
			"    if (a.kind == Kind::Int && b.kind == Kind::Int) return a.iv <= b.iv;\n",
			"    if (a.kind == Kind::F64 && b.kind == Kind::F64) return a.fv <= b.fv;\n",
			"    return false;\n",
			"  }\n",
			"  friend bool operator>(const AlVal& a, const AlVal& b) { return b < a; }\n",
			"  friend bool operator>=(const AlVal& a, const AlVal& b) { return b <= a; }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator+(const A& a, const B& b) { return AlVal(a) + AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator-(const A& a, const B& b) { return AlVal(a) - AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator*(const A& a, const B& b) { return AlVal(a) * AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator/(const A& a, const B& b) { return AlVal(a) / AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator%(const A& a, const B& b) { return AlVal(a) % AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator&(const A& a, const B& b) { return AlVal(a) & AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator|(const A& a, const B& b) { return AlVal(a) | AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend AlVal operator^(const A& a, const B& b) { return AlVal(a) ^ AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<std::is_same_v<std::decay_t<A>, AlVal> && is_mix_v<B>, int> = 0> friend bool operator==(const A& a, const B& b) { return a == AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<(const A& a, const B& b) { return AlVal(a) < AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator<=(const A& a, const B& b) { return AlVal(a) <= AlVal(b); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>(const A& a, const B& b) { return AlVal(b) < AlVal(a); }\n",
			"  template <typename A, typename B, std::enable_if_t<is_mixed_pair_v<A, B>, int> = 0> friend bool operator>=(const A& a, const B& b) { return AlVal(b) <= AlVal(a); }\n",
			"};\n",
			"template <> struct std::hash<AlVal> {\n",
			"  std::size_t operator()(const AlVal& v) const noexcept {\n",
			"    return std::hash<int64_t>{}(v.iv) ^ std::hash<std::string>{}(v.sv);\n",
			"  }\n",
			"};\n\n",
		),
	)
}

// Emit pair/map types, truthiness, conversions and branching helpers.
// local
func xarCppPreludeValueHelpers(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"AlPair"(
			"struct AlPair {\n",
			"  AlVal head;\n",
			"  AlVal tail;\n",
			"  template <typename A, typename B>\n",
			"  operator std::pair<A, B>() const { return {static_cast<A>(head), static_cast<B>(tail)}; }\n",
			"};\n\n",
		),
		"AlMap"("using AlMap = std::unordered_map<AlVal, AlVal>;\n\n"),
		"al_sym"("inline AlSym al_sym(std::string s) { return AlSym{std::move(s)}; }\n"),
		"sexp"("template <typename... Args> inline AlVal sexp(Args&&...) { return {}; }\n"),
		"al_list"(
			"template <typename T> using al_list_decay_t = std::conditional_t<std::is_same_v<std::decay_t<T>, const char*>, std::string, std::decay_t<T>>;\n",
			"template <typename... Args> struct al_list_elem { using type = void; };\n",
			"template <typename T, typename... Rest> struct al_list_elem<T, Rest...> { using type = std::conditional_t<(std::is_same_v<al_list_decay_t<T>, al_list_decay_t<Rest>> && ...), al_list_decay_t<T>, void>; };\n",
			"template <typename... Args> inline auto al_list(Args&&... xs) {  // same-typed elements build a real vector\n",
			"  using E = typename al_list_elem<Args...>::type;\n",
			"  if constexpr (std::is_void_v<E>) { ((void)xs, ...); return AlVal{}; }\n",
			"  else return std::vector<E>{E(std::forward<Args>(xs))...};\n",
			"}\n",
		),
		"al_is_null"(
			"template <typename T> inline bool al_is_null(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return true; }\n",
			"  else if constexpr (std::is_same_v<D, bool>) return !x;\n",
			"  else if constexpr (requires { x.is_null(); }) return x.is_null();\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_is_null(*x);\n",
			"  else if constexpr (requires { x.has_value(); }) return !x.has_value();\n",
			"  else if constexpr (std::is_pointer_v<std::remove_cv_t<std::remove_reference_t<T>>>) return x == nullptr;\n",
			"  else { (void)x; return false; }\n",
			"}\n",
		),
		"al_list_empty"(
			"template <typename T> inline bool al_list_empty(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (requires { x.has_value(); *x; }) return !x.has_value() || al_list_empty(*x);\n",
			"  else if constexpr (!std::is_same_v<D, std::string> &&\n",
			"                     requires { typename D::value_type; x.empty(); std::declval<D&>().push_back(std::declval<typename D::value_type>()); }) return x.empty();\n",
			"  else return al_is_null(x);\n",
			"}\n",
		),
		"al_truthy"("template <typename T> inline bool al_truthy(const T& x) { return !al_is_null(x); }\n"),
		"al_narrow"(
			"template <typename R, typename T> inline R al_narrow(T&& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (std::is_same_v<D, R>) return static_cast<T&&>(x);\n",
			"  else if constexpr (std::is_same_v<D, std::nullptr_t>) { (void)x; return R{}; }\n",
			"  else if constexpr (requires { typename R::value_type; std::declval<const R&>().has_value(); *std::declval<const R&>(); }) {\n",
			"    if constexpr (requires { x.is_null(); }) return x.is_null() ? R{} : R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));\n",
			"    else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? R(al_narrow<typename R::value_type>(*x)) : R{};\n",
			"    else return R(al_narrow<typename R::value_type>(static_cast<T&&>(x)));\n",
			"  } else if constexpr (requires { x.template try_as<R>(); }) {\n",
			"    if (const auto* p = x.template try_as<R>()) return *p;\n",
			"    if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));\n",
			"    else return R{};\n",
			"  } else if constexpr (requires { R(static_cast<T&&>(x)); }) return R(static_cast<T&&>(x));\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_narrow<R>(*x) : R{};\n",
			"  else if constexpr (!std::is_pointer_v<D> && requires { static_cast<bool>(x); *x; }) return static_cast<bool>(x) ? al_narrow<R>(*x) : R{};\n",
			"  else if constexpr (!std::is_same_v<R, std::string> && !std::is_same_v<D, std::string> &&\n",
			"                     requires { typename R::value_type; std::declval<R&>().push_back(std::declval<typename R::value_type>()); } &&\n",
			"                     requires { x.begin(); x.end(); x.size(); }) {\n",
			"    R out;\n",
			"    if constexpr (requires { out.reserve(x.size()); }) out.reserve(x.size());\n",
			"    for (const auto& e : x) out.push_back(al_narrow<typename R::value_type>(e));\n",
			"    return out;\n",
			"  } else { (void)x; return R{}; }\n",
			"}\n",
		),
		"al_and"("template <typename A, typename F> inline AlVal al_and(const A& a, F&& b) { return al_truthy(a) ? AlVal(b()) : AlVal(nullptr); }\n"),
		"al_or"("template <typename A, typename F> inline AlVal al_or(const A& a, F&& b) { return al_truthy(a) ? AlVal(a) : AlVal(b()); }\n"),
		"al_if"(
			"template <typename F1, typename F2> inline auto al_if(bool c, F1&& a, F2&& b) {\n",
			"  using R1 = std::decay_t<std::invoke_result_t<F1>>;\n",
			"  using R2 = std::decay_t<std::invoke_result_t<F2>>;\n",
			"  if constexpr (std::is_same_v<R1, R2>) {\n",
			"    return c ? a() : b();\n",
			"  } else if constexpr ((std::is_same_v<R1, std::string> && !std::is_same_v<R2, std::nullptr_t> && std::is_convertible_v<R2, std::string_view>) ||\n",
			"                       (std::is_same_v<R2, std::string> && !std::is_same_v<R1, std::nullptr_t> && std::is_convertible_v<R1, std::string_view>)) {\n",
			"    return c ? std::string(a()) : std::string(b());\n",
			"  } else if constexpr (std::is_integral_v<R1> && !std::is_same_v<R1, bool> &&\n",
			"                       std::is_integral_v<R2> && !std::is_same_v<R2, bool>) {\n",
			"    return c ? static_cast<int64_t>(a()) : static_cast<int64_t>(b());\n",
			"  } else {\n",
			"    return c ? AlVal(a()) : AlVal(b());\n",
			"  }\n",
			"}\n",
		),
		"al_first_val"(
			"template <typename T> struct al_is_tuple : std::false_type {};\n",
			"template <typename... Ts> struct al_is_tuple<std::tuple<Ts...>> : std::true_type {};\n",
			"template <typename T> inline auto al_first_val(T&& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (al_is_tuple<D>::value) {\n",
			"    if constexpr (std::tuple_size_v<D> > 0) return std::get<0>(std::forward<T>(x));\n",
			"    else return nullptr;\n",
			"  } else {\n",
			"    return std::forward<T>(x);\n",
			"  }\n",
			"}\n",
		),
		"al_unbox"(
			"template <typename T> inline const T& al_unbox(const T& x) { return x; }\n",
			"template <typename... Alts> inline const std::variant<Alts...>& al_unbox(const AlBox<std::variant<Alts...>>& x) { return *x.ptr; }\n",
		),
	)
}

// Emit fixnum arithmetic and equality in operator dependency order.
// local
func xarCppPreludeArithmetic(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		("al_shl"("al_shr", "al_fx_add", "al_fx_sub", "al_fx_mul", "al_fx_div", "al_fx_neg"))("inline int64_t al_fx_wrap(uint64_t u) { return static_cast<int64_t>(u << 3) >> 3; }\n"),
		"al_div"("al_fx_div")(
			"template <typename A, typename B> inline auto al_div(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {\n",
			"    return static_cast<double>(a) / static_cast<double>(b);\n",
			"  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
			"    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);\n",
			"    if (y == 0) throw std::runtime_error(\"division by zero\");\n",
			"    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);\n",
			"    const int64_t q = x / y, r = x % y;\n",
			"    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;\n",
			"  } else { (void)a; (void)b; return AlVal{}; }\n",
			"}\n",
		),
		"al_fx_div"(
			"template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
			"    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));\n",
			"  } else { return al_div(a, b); }\n",
			"}\n",
		),
		"al_mod"(
			"template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
			"    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);\n",
			"    if (y == 0) throw std::runtime_error(\"modulo by zero\");\n",
			"    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};\n",
			"    const int64_t m = x % y;\n",
			"    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;\n",
			"  } else { (void)a; (void)b; return AlVal{}; }\n",
			"}\n",
		),
		"al_shl"(
			"template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
			"    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));\n",
			"  } else { (void)a; (void)b; return AlVal{}; }\n",
			"}\n",
		),
		"al_shr"(
			"template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
			"    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);\n",
			"  } else { (void)a; (void)b; return AlVal{}; }\n",
			"}\n",
		),
		"al_fx_add"(
			"template <typename A, typename B> inline auto al_fx_add(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
			"    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) + static_cast<uint64_t>(static_cast<int64_t>(b)));\n",
			"  } else { return AlVal(a) + AlVal(b); }\n",
			"}\n",
		),
		"al_fx_sub"(
			"template <typename A, typename B> inline auto al_fx_sub(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
			"    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) - static_cast<uint64_t>(static_cast<int64_t>(b)));\n",
			"  } else { return AlVal(a) - AlVal(b); }\n",
			"}\n",
		),
		"al_fx_mul"(
			"template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {\n",
			"    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));\n",
			"  } else { return AlVal(a) * AlVal(b); }\n",
			"}\n",
		),
		"al_fx_neg"(
			"template <typename A> inline auto al_fx_neg(const A& a) {\n",
			"  using DA = std::decay_t<A>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {\n",
			"    return al_fx_wrap(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));\n",
			"  } else if constexpr (std::is_floating_point_v<DA>) {\n",
			"    return -static_cast<double>(a);\n",
			"  } else { return -AlVal(a); }\n",
			"}\n",
		),
		"al_neg"(
			"template <typename A> inline auto al_neg(const A& a) {\n",
			"  using DA = std::decay_t<A>;\n",
			"  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool>) {\n",
			"    return static_cast<int64_t>(0ULL - static_cast<uint64_t>(static_cast<int64_t>(a)));\n",
			"  } else if constexpr (std::is_floating_point_v<DA>) {\n",
			"    return -static_cast<double>(a);\n",
			"  } else { return -AlVal(a); }\n",
			"}\n",
		),
		"al_eq"(
			"template <typename A, typename B> inline bool al_eq(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }\n",
			"  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {\n",
			"    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }\n",
			"    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }\n",
			"    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }\n",
			"    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }\n",
			"    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }\n",
			"    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }\n",
			"    else { (void)a; (void)b; return false; }\n",
			"  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;\n",
			"  else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);\n",
			"  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) return static_cast<double>(a) == static_cast<double>(b);\n",
			"  else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) return std::string_view(a) == std::string_view(b);\n",
			"  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;\n",
			"  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);\n",
			"  else { (void)a; (void)b; return false; }\n",
			"}\n",
		),
		"al_equal"(
			"template <typename A, typename B> inline bool al_equal(const A& a, const B& b) {\n",
			"  using DA = std::decay_t<A>; using DB = std::decay_t<B>;\n",
			"  if constexpr (std::is_same_v<DA, std::nullptr_t> && std::is_same_v<DB, std::nullptr_t>) { (void)a; (void)b; return true; }\n",
			"  else if constexpr (std::is_same_v<DA, std::nullptr_t> || std::is_same_v<DB, std::nullptr_t>) {\n",
			"    if constexpr (std::is_same_v<DA, bool>) { (void)b; return !a; }\n",
			"    else if constexpr (std::is_same_v<DB, bool>) { (void)a; return !b; }\n",
			"    else if constexpr (requires { a.is_null(); }) { (void)b; return a.is_null(); }\n",
			"    else if constexpr (requires { b.is_null(); }) { (void)a; return b.is_null(); }\n",
			"    else if constexpr (requires { a.has_value(); }) { (void)b; return !a.has_value(); }\n",
			"    else if constexpr (requires { b.has_value(); }) { (void)a; return !b.has_value(); }\n",
			"    else { (void)a; (void)b; return false; }\n",
			"  } else if constexpr (std::is_same_v<DA, bool> && std::is_same_v<DB, bool>) return a == b;\n",
			"  else if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {\n",
			"    return static_cast<double>(a) == static_cast<double>(b);\n",
			"  } else if constexpr (std::is_convertible_v<DA, std::string_view> && std::is_convertible_v<DB, std::string_view>) {\n",
			"    return std::string_view(a) == std::string_view(b);\n",
			"  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) return static_cast<int64_t>(a) == static_cast<int64_t>(b);\n",
			"  else if constexpr (std::is_same_v<DA, DB> && requires { a == b; }) return a == b;\n",
			"  else if constexpr (std::is_same_v<DA, AlVal> || std::is_same_v<DB, AlVal>) return AlVal(a) == AlVal(b);\n",
			"  else { (void)a; (void)b; return false; }\n",
			"}\n",
		),
	)
}

// Emit list operations, predicates and scalar conversions.
// local
func xarCppPreludeListAndScalar(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"al_cons"(
			"template <typename H, typename T> inline auto al_cons(H&& h, const T& t) {\n",
			"  using DT = std::decay_t<T>;\n",
			"  if constexpr (requires { t.begin(); t.end(); t.size(); typename DT::value_type; requires !std::is_same_v<DT, std::string>; }) {\n",
			"    using E = typename DT::value_type;\n",
			"    if constexpr (std::is_constructible_v<E, H>) {\n",
			"      DT r; r.reserve(t.size() + 1); r.push_back(E(std::forward<H>(h))); r.insert(r.end(), t.begin(), t.end()); return r;\n",
			"    } else if constexpr (requires { h.has_value(); *h; requires std::is_constructible_v<E, decltype(*h)>; }) {\n",
			"      DT r; r.reserve(t.size() + 1); r.push_back(h.has_value() ? E(*h) : E{}); r.insert(r.end(), t.begin(), t.end()); return r;\n",
			"    } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }\n",
			"  } else { return AlPair{AlVal(std::forward<H>(h)), AlVal(t)}; }\n",
			"}\n",
		),
		"al_head"(
			"template <typename C> inline auto al_head(const C& xs) {\n",
			"  using D = std::decay_t<C>;\n",
			"  if constexpr (requires { xs.first; xs.second; }) return xs.first;\n",
			"  else if constexpr (requires { xs.head; }) return xs.head;\n",
			"  else if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<D, std::string>) return xs.empty() ? typename D::value_type{} : static_cast<typename D::value_type>(xs.front());\n",
			"  else { (void)xs; return AlVal{}; }\n",
			"}\n",
		),
		"al_tail"(
			"template <typename C> inline auto al_tail(const C& xs) {\n",
			"  using D = std::decay_t<C>;\n",
			"  if constexpr (requires { xs.first; xs.second; }) return xs.second;\n",
			"  else if constexpr (requires { xs.tail; }) return xs.tail;\n",
			"  else if constexpr (requires { xs.begin(); xs.end(); xs.empty(); } && !std::is_same_v<D, std::string>) {\n",
			"    if (xs.empty()) return D{};\n",
			"    auto it = xs.begin(); ++it;\n",
			"    return D(it, xs.end());\n",
			"  } else { (void)xs; return AlVal{}; }\n",
			"}\n",
		),
		"al_list_head_or"(
			"template <typename C, typename D> inline auto al_list_head_or(const C& xs, const D& d) {\n",
			"  using DC = std::decay_t<C>;\n",
			"  if constexpr (requires { xs.front(); xs.empty(); } && !std::is_same_v<DC, std::string>) {\n",
			"    using E = typename DC::value_type;\n",
			"    return xs.empty() ? static_cast<E>(d) : xs.front();\n",
			"  } else { (void)xs; return AlVal(d); }\n",
			"}\n",
		),
		"al_is_pair"(
			"template <typename T> inline bool al_is_pair(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (requires { x.head; x.tail; } || requires { x.first; x.second; }) { (void)x; return true; }\n",
			"  else if constexpr (requires { x.empty(); } && !std::is_same_v<D, std::string>) return !x.empty();\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_pair(*x);\n",
			"  else { (void)x; return false; }\n",
			"}\n",
		),
		"al_is_vec"(
			"template <typename T> inline bool al_is_vec(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);\n",
			"  else { (void)x; return false; }\n",
			"}\n",
		),
		"al_is_sym"(
			"template <typename T> inline bool al_is_sym(const T& x) {\n",
			"  if constexpr (requires { x.is_sym(); }) return x.is_sym();\n",
			"  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);\n",
			"  else { (void)x; return false; }\n",
			"}\n",
		),
		"al_is_str"(
			"template <typename T> inline bool al_is_str(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }\n",
			"  else if constexpr (requires { x.is_str(); }) return x.is_str();\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);\n",
			"  else { (void)x; return false; }\n",
			"}\n",
		),
		"al_is_int"(
			"template <typename T> inline bool al_is_int(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }\n",
			"  else if constexpr (requires { x.is_int(); }) return x.is_int();\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);\n",
			"  else { (void)x; return false; }\n",
			"}\n",
		),
		"al_is_f64"(
			"template <typename T> inline bool al_is_f64(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (std::is_floating_point_v<D>) { (void)x; return true; }\n",
			"  else if constexpr (requires { x.is_f64(); }) return x.is_f64();\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_f64(*x);\n",
			"  else { (void)x; return false; }\n",
			"}\n",
		),
		"al_is_map"(
			"template <typename T> inline bool al_is_map(const T& x) {\n",
			"  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);\n",
			"  else { (void)x; return false; }\n",
			"}\n",
		),
		"al_is_list"("template <typename T> inline bool al_is_list(const T& x) { return al_is_null(x) || al_is_pair(x); }\n"),
		"al_is_future"("template <typename T> inline bool al_is_future(const T&) { return false; }\n"),
		"al_is_pid"("template <typename T> inline bool al_is_pid(const T& x) { return al_is_int(x); }\n"),
		"al_is_fn"("template <typename T> inline bool al_is_fn(const T&) { return false; }\n"),
		"al_int"(
			"template <typename T> inline int64_t al_int(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) return static_cast<int64_t>(x);\n",
			"  else if constexpr (std::is_floating_point_v<D>) return static_cast<int64_t>(x);\n",
			"  else if constexpr (std::is_same_v<D, std::string>) return x.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x));\n",
			"  else if constexpr (std::is_same_v<D, AlVal>) return x.is_str() ? (x.sv.empty() ? int64_t{0} : static_cast<int64_t>(std::stoll(x.sv))) : static_cast<int64_t>(x);\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_int(*x) : 0;\n",
			"  else { (void)x; return 0; }\n",
			"}\n",
		),
		"al_f64"(
			"template <typename T> inline double al_f64(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);\n",
			"  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;\n",
			"  else { (void)x; return 0.0; }\n",
			"}\n",
		),
		"al_str"(
			"template <typename T> inline std::string al_str(const T& x) {\n",
			"  using D = std::decay_t<T>;\n",
			"  if constexpr (std::is_same_v<D, std::string>) return x;\n",
			"  else if constexpr (std::is_array_v<std::remove_reference_t<T>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<T>>>, char>) return std::string(x);\n",
			"  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return x ? std::string(x) : std::string{};\n",
			"  else if constexpr (std::is_same_v<D, std::string_view>) return std::string(x);\n",
			"  else if constexpr (std::is_same_v<D, bool>) return x ? \"t\" : \"nil\";\n",
			"  else if constexpr (std::is_integral_v<D>) return std::to_string(static_cast<int64_t>(x));\n",
			"  else if constexpr (std::is_floating_point_v<D>) return std::to_string(static_cast<double>(x));\n",
			"  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) return x.name;\n",
			"  else if constexpr (std::is_same_v<D, AlVal>) return x.is_int() ? std::to_string(x.iv) : (x.is_f64() ? std::to_string(x.fv) : (x.kind == AlVal::Kind::Bool ? std::string(\"t\") : (x.is_null() ? std::string(\"nil\") : x.sv)));\n",
			"  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_str(*x) : std::string(\"nil\");\n",
			"  else { (void)x; return {}; }\n",
			"}\n",
		),
	)
}

// Emit sequence indexing, vector construction and vector operations.
// local
func xarCppPreludeSequences(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"al_at"(
			"template <typename C, typename I> inline auto al_at(const C& c, const I& idx) {\n",
			"  using D = std::decay_t<C>;\n",
			"  const int64_t raw = al_int(idx);\n",
			"  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, std::string_view>) {\n",
			"    const int64_t n = static_cast<int64_t>(c.size());\n",
			"    const int64_t k = raw < 0 ? raw + n : raw;\n",
			"    if (k < 0 || k >= n) throw std::out_of_range(\"al_at\");\n",
			"    return static_cast<int64_t>(static_cast<unsigned char>(c[static_cast<std::size_t>(k)]));\n",
			"  } else if constexpr (requires { c.size(); c[std::size_t{0}]; typename D::value_type; }) {\n",
			"    const int64_t n = static_cast<int64_t>(c.size());\n",
			"    const int64_t k = raw < 0 ? raw + n : raw;\n",
			"    if (k < 0 || k >= n) throw std::out_of_range(\"al_at\");\n",
			"    return c[static_cast<std::size_t>(k)];\n",
			"  } else { (void)c; (void)raw; return AlVal{}; }\n",
			"}\n",
		),
		"al_at_c"(
			"template <std::size_t I, typename C> inline auto al_at_c(const C& c) {\n",
			"  using D = std::decay_t<C>;\n",
			"  if constexpr (requires { std::tuple_size<D>::value; }) {\n",
			"    if constexpr (I < std::tuple_size_v<D>) return std::get<I>(c);\n",
			"    else return AlVal{};\n",
			"  } else { return al_at(c, static_cast<int64_t>(I)); }\n",
			"}\n",
		),
		"al_nth"("template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }\n"),
		"al_vec_ref"("template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }\n"),
		"al_vec_get_or"(
			"template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {\n",
			"  using DC = std::decay_t<C>;\n",
			"  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {\n",
			"    using E = typename DC::value_type;\n",
			"    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;\n",
			"    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);\n",
			"  } else { (void)c; (void)idx; return AlVal(d); }\n",
			"}\n",
		),
		"al_vec_from_list"(
			"template <typename C> inline auto al_vec_from_list(const C& xs) {\n",
			"  using D = std::decay_t<C>;\n",
			"  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;\n",
			"  else { (void)xs; return std::vector<AlVal>{}; }\n",
			"}\n",
		),
		"al_i64_vec_from_list"("template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }\n"),
		"al_f64_vec_from_list"("template <typename C> inline std::vector<double> al_f64_vec_from_list(const C&) { return {}; }\n"),
		"al_f32_vec_from_list"("template <typename C> inline std::vector<float> al_f32_vec_from_list(const C&) { return {}; }\n"),
		"al_i32_vec_from_list"("template <typename C> inline std::vector<int32_t> al_i32_vec_from_list(const C&) { return {}; }\n"),
		"al_u8_vec_from_list"("template <typename C> inline std::vector<uint8_t> al_u8_vec_from_list(const C&) { return {}; }\n"),
		"al_vec_sum"(
			"template <typename C> inline auto al_vec_sum(const C& xs) {\n",
			"  using D = std::decay_t<C>;\n",
			"  if constexpr (requires { xs.begin(); xs.end(); typename D::value_type; requires !std::is_same_v<D, std::string> && std::is_arithmetic_v<typename D::value_type>; }) {\n",
			"    using R = std::conditional_t<std::is_floating_point_v<typename D::value_type>, double, int64_t>;\n",
			"    R acc = 0; for (const auto& v : xs) acc += static_cast<R>(v); return acc;\n",
			"  } else { (void)xs; return int64_t{0}; }\n",
			"}\n",
		),
		"al_i32_vec_make"("inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }\n"),
		"al_i64_vec_make"("inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }\n"),
		"al_f64_vec_make"("inline std::vector<double> al_f64_vec_make(int64_t n, double v) { return std::vector<double>(static_cast<std::size_t>(n > 0 ? n : 0), v); }\n"),
		"al_f32_vec_make"("inline std::vector<float> al_f32_vec_make(int64_t n, double v) { return std::vector<float>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<float>(v)); }\n"),
		"al_u8_vec_make"("inline std::vector<uint8_t> al_u8_vec_make(int64_t n, int64_t v) { return std::vector<uint8_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<uint8_t>(v)); }\n"),
		"al_vec_make"("inline std::vector<AlVal> al_vec_make(int64_t n, AlVal v) { return std::vector<AlVal>(static_cast<std::size_t>(n > 0 ? n : 0), std::move(v)); }\n"),
		"al_vec_set"(
			"template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {\n",
			"  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {\n",
			"    using E = typename C::value_type;\n",
			"    const int64_t k = al_int(idx);\n",
			"    if (k >= 0 && k < static_cast<int64_t>(c.size())) {\n",
			"      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));\n",
			"      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));\n",
			"      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);\n",
			"    }\n",
			"  } else { (void)idx; (void)v; }\n",
			"  return c;\n",
			"}\n",
		),
		"al_vec_push"(xarT21CppVecPushDef()),
		"al_vec_dot"(
			"template <typename C> inline auto al_vec_dot(const C& a, const C& b) {\n",
			"  using E = typename std::decay_t<C>::value_type;\n",
			"  using R = std::conditional_t<std::is_floating_point_v<E>, double, int64_t>;\n",
			"  R acc = 0; const std::size_t n = a.size() < b.size() ? a.size() : b.size();\n",
			"  for (std::size_t i = 0; i < n; ++i) acc += static_cast<R>(a[i]) * static_cast<R>(b[i]);\n",
			"  return acc;\n",
			"}\n",
		),
		"al_u8_vec_find"(
			"template <typename C> inline int64_t al_u8_vec_find(const C& v, int64_t byte_val, int64_t start) {\n",
			"  for (int64_t i = start < 0 ? 0 : start; i < static_cast<int64_t>(v.size()); ++i) {\n",
			"    if (static_cast<int64_t>(v[static_cast<std::size_t>(i)]) == byte_val) return i;\n",
			"  }\n",
			"  return -1;\n",
			"}\n",
		),
		"al_append"(
			"template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {\n",
			"  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());\n",
			"  else { (void)b; }\n",
			"  return a;\n",
			"}\n",
		),
		"al_member"(
			"template <typename X, typename C> inline bool al_member(const X& x, const C& xs) {\n",
			"  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n",
			"    for (const auto& e : xs) { if (al_equal(x, e)) return true; }\n",
			"    return false;\n",
			"  } else { (void)x; (void)xs; return false; }\n",
			"}\n",
		),
		"al_assoc"("template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }\n"),
		"al_len"(
			"template <typename C> inline int64_t al_len(const C& c) {\n",
			"  using D = std::decay_t<C>;\n",
			"  if constexpr (requires { c.size(); }) return static_cast<int64_t>(c.size());\n",
			"  else if constexpr (requires { c.is_str(); requires std::is_same_v<std::decay_t<decltype(c.sv)>, std::string>; }) {\n",
			"    if (c.is_str()) return static_cast<int64_t>(c.sv.size());\n",
			"    if (const auto* vp = c.template try_as<std::vector<D>>()) return static_cast<int64_t>(vp->size());\n",
			"    if (const auto* mp = c.template try_as<std::unordered_map<D, D>>()) return static_cast<int64_t>(mp->size());\n",
			"    return 0;\n",
			"  }\n",
			"  else if constexpr (requires { c.has_value(); *c; }) return c.has_value() ? al_len(*c) : int64_t{0};\n",
			"  else if constexpr (requires { std::tuple_size<D>::value; }) { (void)c; return static_cast<int64_t>(std::tuple_size_v<D>); }\n",
			"  else if constexpr (std::is_array_v<std::remove_reference_t<C>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<C>>>, char>) return static_cast<int64_t>(std::string_view(c).size());\n",
			"  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return c ? static_cast<int64_t>(std::string_view(c).size()) : 0;\n",
			"  else { (void)c; return 0; }\n",
			"}\n",
		),
		"al_sub"(
			"template <typename C, typename I1, typename I2> inline auto al_sub(const C& c, const I1& a, const I2& b) {\n",
			"  using D = std::decay_t<C>;\n",
			"  const int64_t lo0 = al_int(a), hi0 = al_int(b);\n",
			"  if constexpr (std::is_same_v<D, std::string>) {\n",
			"    const int64_t n = static_cast<int64_t>(c.size());\n",
			"    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);\n",
			"    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);\n",
			"    return c.substr(static_cast<std::size_t>(lo), static_cast<std::size_t>(hi - lo));\n",
			"  } else if constexpr (requires { c.begin(); c.size(); }) {\n",
			"    const int64_t n = static_cast<int64_t>(c.size());\n",
			"    const int64_t lo = lo0 < 0 ? 0 : (lo0 > n ? n : lo0);\n",
			"    const int64_t hi = hi0 < lo ? lo : (hi0 > n ? n : hi0);\n",
			"    return D(c.begin() + lo, c.begin() + hi);\n",
			"  } else { (void)c; (void)lo0; (void)hi0; return AlVal{}; }\n",
			"}\n",
		),
		"al_cat"(
			"template <typename... Args> inline std::string al_cat(const Args&... args) {\n",
			"  std::string out;\n",
			"  (out.append(al_str(args)), ...);\n",
			"  return out;\n",
			"}\n",
		),
	)
}

// Emit map operations after their key and value types are available.
// local
func xarCppPreludeMaps(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"al_get"(
			"template <typename M, typename K> inline auto al_get(const M& m, const K& k) {\n",
			"  using DM = std::decay_t<M>;\n",
			"  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
			"    auto it = m.find(static_cast<typename DM::key_type>(k));\n",
			"    return it != m.end() ? it->second : typename DM::mapped_type{};\n",
			"  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
			"    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_get(*mp, k);\n",
			"    return AlVal{};\n",
			"  } else { (void)m; (void)k; return AlVal{}; }\n",
			"}\n",
		),
		"al_map_get_or"(
			"template <typename M, typename K, typename D> inline auto al_map_get_or(const M& m, const K& k, const D& d) {\n",
			"  using DM = std::decay_t<M>;\n",
			"  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
			"    auto it = m.find(static_cast<typename DM::key_type>(k));\n",
			"    return it != m.end() ? it->second : static_cast<typename DM::mapped_type>(d);\n",
			"  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
			"    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_get_or(*mp, k, d);\n",
			"    return AlVal(d);\n",
			"  } else { (void)m; (void)k; return AlVal(d); }\n",
			"}\n",
		),
		"al_put"(
			"template <typename M, typename K, typename V> inline auto al_put(const M& m, const K& k, const V& v) {\n",
			"  using DM = std::decay_t<M>;\n",
			"  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
			"    DM r = m; r[static_cast<typename DM::key_type>(k)] = static_cast<typename DM::mapped_type>(v); return r;\n",
			"  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
			"    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_put(*mp, k, v);\n",
			"    return AlMap{{AlVal(k), AlVal(v)}};\n",
			"  } else if constexpr (requires { m.size(); m[std::size_t{0}]; typename DM::value_type; } && !std::is_same_v<DM, std::string>) {\n",
			"    DM r = m; const int64_t idx = al_int(k);\n",
			"    if (idx >= 0 && idx < static_cast<int64_t>(r.size())) r[static_cast<std::size_t>(idx)] = static_cast<typename DM::value_type>(v);\n",
			"    return r;\n",
			"  } else { (void)m; (void)k; (void)v; return AlMap{}; }\n",
			"}\n",
		),
		"al_has"(
			"template <typename M, typename K> inline bool al_has(const M& m, const K& k) {\n",
			"  using DM = std::decay_t<M>;\n",
			"  if constexpr (requires { typename DM::key_type; m.find(static_cast<typename DM::key_type>(k)); }) {\n",
			"    return m.find(static_cast<typename DM::key_type>(k)) != m.end();\n",
			"  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
			"    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_has(*mp, k);\n",
			"    return false;\n",
			"  } else { (void)m; (void)k; return false; }\n",
			"}\n",
		),
		"al_del"(
			"template <typename M, typename K> inline auto al_del(const M& m, const K& k) {\n",
			"  using DM = std::decay_t<M>;\n",
			"  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
			"    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;\n",
			"  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
			"    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);\n",
			"    return AlMap{};\n",
			"  } else { (void)m; (void)k; return AlMap{}; }\n",
			"}\n",
		),
		"al_map_keys"(
			"template <typename M> inline auto al_map_keys(const M& m) {\n",
			"  using DM = std::decay_t<M>;\n",
			"  if constexpr (requires { typename DM::key_type; }) {\n",
			"    std::vector<typename DM::key_type> out; out.reserve(m.size());\n",
			"    for (const auto& kv : m) out.push_back(kv.first);\n",
			"    return out;\n",
			"  } else { (void)m; return std::vector<AlVal>{}; }\n",
			"}\n",
		),
		"al_map_vals"(
			"template <typename M> inline auto al_map_vals(const M& m) {\n",
			"  using DM = std::decay_t<M>;\n",
			"  if constexpr (requires { typename DM::mapped_type; }) {\n",
			"    std::vector<typename DM::mapped_type> out; out.reserve(m.size());\n",
			"    for (const auto& kv : m) out.push_back(kv.second);\n",
			"    return out;\n",
			"  } else { (void)m; return std::vector<AlVal>{}; }\n",
			"}\n",
		),
		"al_map_fold"(
			"template <typename F, typename A, typename M> inline auto al_map_fold(F&& fn, A acc, const M& m) {\n",
			"  using DM = std::decay_t<M>;\n",
			"  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {\n",
			"    for (const auto& kv : m) acc = fn(acc, kv.first, kv.second);\n",
			"    return acc;\n",
			"  } else if constexpr (std::is_same_v<DM, AlVal>) {\n",
			"    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_map_fold(std::forward<F>(fn), std::move(acc), *mp);\n",
			"    throw std::runtime_error(\"Expected map\");\n",
			"  } else { (void)fn; (void)acc; (void)m; throw std::runtime_error(\"Expected map\"); }\n",
			"}\n",
		),
	)
}

// Emit call, contract, future and return helpers.
// local
func xarCppPreludeControl(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"al_apply"("inline AlVal al_apply(const AlVal&, const AlVal&) { return {}; }\n"),
		"al_assert"("inline void al_assert(bool ok, const char* kind) { if (!ok) throw std::runtime_error(kind); }\n"),
		"al_error"("[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }\n"),
		"al_big_int"("[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string(\"Alien integer literal \") + s + \" exceeds the C++20 view's 64-bit range\"); }\n"),
		"al_nan"("inline double al_nan() { return std::numeric_limits<double>::quiet_NaN(); }\n"),
		"al_inf"("inline double al_inf(double sign) { return sign * std::numeric_limits<double>::infinity(); }\n"),
		"al_catch_return"("template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }\n"),
		"al_return_val"("[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }\n"),
		"al_future"("template <typename F> inline AlVal al_future(F&& fn) { return fn(); }\n"),
		"al_force"("inline AlVal al_force(AlVal f) { return f; }\n"),
		"al_recv"("inline AlVal al_recv() { return nullptr; }\n"),
		"al_recv_timeout"("inline AlVal al_recv_timeout(const AlVal&) { return nullptr; }\n"),
		"al_quasiquote"("inline AlVal al_quasiquote(AlVal x) { return x; }\n"),
		"al_unquote"("inline AlVal al_unquote(AlVal x) { return x; }\n"),
		"al_unquote_splice"("inline AlVal al_unquote_splice(AlVal x) { return x; }\n"),
		"al_values"(
			"inline AlVal al_values() { return {}; }\n",
			"template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }\n",
		),
		"al_reverse"(
			"template <typename C> inline auto al_reverse(const C& xs) {\n",
			"  using D = std::decay_t<C>;\n",
			"  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());\n",
			"  else return AlVal(xs);\n",
			"}\n",
		),
		"al_format_sexp"("inline std::string al_format_sexp(const AlVal&) { return {}; }\n"),
	)
}

// Emit text and byte helpers after the sequence and scalar primitives.
// local
func xarCppPreludeTextAndBytes(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"al_string_join"(
			"template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {\n",
			"  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n",
			"    std::string out; bool first = true;\n",
			"    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }\n",
			"    return out;\n",
			"  } else { (void)xs; (void)sep; return {}; }\n",
			"}\n",
		),
		"al_string_downcase"(
			"inline std::string al_string_downcase(std::string s) {\n",
			"  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }\n",
			"  return s;\n",
			"}\n",
		),
		"al_string_find"(
			"inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {\n",
			"  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;\n",
			"  const auto pos = s.find(pat, static_cast<std::size_t>(start));\n",
			"  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);\n",
			"}\n",
		),
		"al_string_eq_at"(
			"inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {\n",
			"  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;\n",
			"  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;\n",
			"}\n",
		),
		"al_string_ref"(
			"inline std::string al_string_ref(const std::string& s, int64_t idx) {\n",
			"  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;\n",
			"  if (k < 0 || k >= n) throw std::out_of_range(\"al_string_ref\");\n",
			"  return std::string(1, s[static_cast<std::size_t>(k)]);\n",
			"}\n",
		),
		"al_sha256"("inline std::string al_sha256(const std::string&) { return std::string(32, '\\0'); }\n"),
		"al_hmac_sha256"("inline std::string al_hmac_sha256(const std::string&, const std::string&) { return std::string(32, '\\0'); }\n"),
		"al_print"("inline AlVal al_print(const AlVal&) { return nullptr; }\n"),
		"al_bytes_concat"(
			"template <typename C> inline std::string al_bytes_concat(const C& xs) {\n",
			"  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {\n",
			"    std::string out; for (const auto& s : xs) out += al_str(s); return out;\n",
			"  } else { (void)xs; return {}; }\n",
			"}\n",
		),
		"al_bytes_byte"("inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }\n"),
		"al_bytes_find_byte"(
			"inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {\n",
			"  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;\n",
			"  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));\n",
			"  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);\n",
			"}\n",
		),
		"al_bytes_skip_ws"(
			"inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {\n",
			"  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {\n",
			"    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);\n",
			"    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;\n",
			"  }\n",
			"  return i;\n",
			"}\n",
		),
		"al_bytes_scan_atom"(
			"inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {\n",
			"  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {\n",
			"    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);\n",
			"    if (c <= 32 || c == '(' || c == ')' || c == '\"' || c == ';') break;\n",
			"    ++i;\n",
			"  }\n",
			"  return i;\n",
			"}\n",
		),
		"al_bytes_u32_at"(
			"inline int64_t al_bytes_u32_at(const std::string& s, int64_t i) {\n",
			"  if (i < 0 || static_cast<std::size_t>(i) + 4 > s.size()) return 0;\n",
			"  const auto k = static_cast<std::size_t>(i);\n",
			"  return static_cast<int64_t>(static_cast<uint32_t>(static_cast<unsigned char>(s[k])) |\n",
			"    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 1])) << 8) |\n",
			"    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 2])) << 16) |\n",
			"    (static_cast<uint32_t>(static_cast<unsigned char>(s[k + 3])) << 24));\n",
			"}\n",
		),
		"al_bytes_u32"("inline std::string al_bytes_u32(int64_t) { return std::string(4, '\\0'); }\n"),
		"al_bytes_u64"("inline std::string al_bytes_u64(int64_t) { return std::string(8, '\\0'); }\n"),
		"al_bytes_u16"("inline std::string al_bytes_u16(int64_t) { return std::string(2, '\\0'); }\n"),
		"al_bytes_i64"("inline std::string al_bytes_i64(int64_t) { return std::string(8, '\\0'); }\n"),
		"al_bytes_write_file"("inline AlVal al_bytes_write_file(const std::string&, const std::string&) { return nullptr; }\n"),
		"al_bytes_read_file"("inline std::string al_bytes_read_file(const std::string&) { return {}; }\n"),
	)
}

// Emit parser, system, actor, parallel and math runtime helpers.
// local
func xarCppPreludeRuntime(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"al_try"("template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }\n"),
		"al_parse_lisp"("inline AlVal al_parse_lisp(const std::string&) { return {}; }\n"),
		"al_try_parse_lisp"("inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }\n"),
		"al_read_file"("inline std::string al_read_file(const std::string&) { return {}; }\n"),
		"al_write_file"("inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }\n"),
		"al_write_stdout"("inline AlVal al_write_stdout(const std::string&) { return nullptr; }\n"),
		"al_write_stderr"("inline AlVal al_write_stderr(const std::string&) { return nullptr; }\n"),
		"al_print_err"("inline AlVal al_print_err(const AlVal&) { return nullptr; }\n"),
		"al_sys_exec"("inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }\n"),
		"al_sys_time_ns"("inline int64_t al_sys_time_ns() { return 0; }\n"),
		"al_sys_wall_seconds"("inline int64_t al_sys_wall_seconds() { return 0; }\n"),
		"al_sys_stat"("inline AlVal al_sys_stat(const std::string&) { return nullptr; }\n"),
		"al_sys_argv"("inline std::vector<std::string> al_sys_argv() { return {}; }\n"),
		"al_sys_env"("inline AlVal al_sys_env(const std::string&) { return nullptr; }\n"),
		"al_sys_mkdir"("inline int64_t al_sys_mkdir(const std::string&) { return 0; }\n"),
		"al_sys_unlink"("inline int64_t al_sys_unlink(const std::string&) { return 0; }\n"),
		"al_sys_rmdir"("inline int64_t al_sys_rmdir(const std::string&) { return 0; }\n"),
		"al_sys_exit"("[[noreturn]] inline void al_sys_exit(int64_t) { throw std::runtime_error(\"exit\"); }\n"),
		"al_sys_getpid"("inline int64_t al_sys_getpid() { return 0; }\n"),
		"al_sys_sleep_ms"("inline AlVal al_sys_sleep_ms(int64_t) { return nullptr; }\n"),
		"al_self"("inline AlPid<> al_self() { return 0; }\n"),
		"al_make_pid"("inline AlPid<> al_make_pid(int64_t, int64_t) { return 0; }\n"),
		"al_spawn"("template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }\n"),
		"al_send"("inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }\n"),
		"al_monitor"("inline AlVal al_monitor(const AlVal&) { return nullptr; }\n"),
		"al_node_listen"("template <typename... Args> inline AlVal al_node_listen(Args&&...) { return nullptr; }\n"),
		"al_node_connect"("template <typename... Args> inline AlVal al_node_connect(Args&&...) { return nullptr; }\n"),
		"al_node_send"("template <typename... Args> inline AlVal al_node_send(Args&&...) { return nullptr; }\n"),
		"al_pmap"("inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }\n"),
		"al_pfold"("inline AlVal al_pfold(const AlVal&, const AlVal&, const AlVal&) { return {}; }\n"),
		"al_abs"("template <typename T> inline auto al_abs(const T& x) { if constexpr (std::is_floating_point_v<std::decay_t<T>>) return std::fabs(x); else { const int64_t v = al_int(x); return v < 0 ? static_cast<int64_t>(0ULL - static_cast<uint64_t>(v)) : v; } }\n"),
		"al_min"("template <typename A, typename B> inline auto al_min(const A& a, const B& b) { return a < b ? a : b; }\n"),
		"al_max"("template <typename A, typename B> inline auto al_max(const A& a, const B& b) { return a > b ? a : b; }\n"),
		"al_sqrt"("inline double al_sqrt(double x) { return std::sqrt(x); }\n"),
		"al_floor"("inline double al_floor(double x) { return std::floor(x); }\n"),
		"al_ceil"("inline double al_ceil(double x) { return std::ceil(x); }\n"),
		"al_round"("inline double al_round(double x) { return std::round(x); }\n"),
		"al_jit_call"("template <typename... Args> inline AlVal al_jit_call(Args&&...) { return {}; }\n"),
	)
}

// Emit variant access and predicates after dynamic values and boxes.
// local
func xarCppPreludeVariants(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"al_get_if"(
			"template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};\n",
			"template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};\n",
			"template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };\n",
			"template <template <typename...> class V, typename Head, typename... Tail>\n",
			"struct al_find_spec<V, Head, Tail...> {\n",
			"  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;\n",
			"};\n",
			"template <typename T, typename U> inline const T* al_get_if(const U& x) {\n",
			"  using D = std::decay_t<U>;\n",
			"  if constexpr (std::is_same_v<D, T>) return &x;\n",
			"  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);\n",
			"  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;\n",
			"  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();\n",
			"  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();\n",
			"  else { (void)x; return nullptr; }\n",
			"}\n",
			"template <template <typename...> class V, typename... Alts>\n",
			"inline auto al_get_if(const std::variant<Alts...>& x) {\n",
			"  using Match = typename al_find_spec<V, Alts...>::type;\n",
			"  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);\n",
			"  else return std::get_if<Match>(&x);\n",
			"}\n",
			"template <template <typename...> class V, typename U>\n",
			"inline auto al_get_if(const U& x) {\n",
			"  using D = std::decay_t<U>;\n",
			"  if constexpr (al_is_spec_of<V, D>::value) return &x;\n",
			"  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {\n",
			"    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);\n",
			"  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();\n",
			"  else { (void)x; return static_cast<const V<>*>(nullptr); }\n",
			"}\n",
		),
		"al_is"(
			"template <typename T, typename U> inline bool al_is(const U& x) { return al_get_if<T>(x) != nullptr; }\n",
			"template <template <typename...> class V, typename U> inline bool al_is(const U& x) { return al_get_if<V>(x) != nullptr; }\n",
		),
	)
}

// Emit selected C++20 helpers in declaration dependency order.
func xarCppPreludeCode(used any) any {
	return alCat(xarCppPreludeBaseTypes(used), xarCppPreludeDynamicValue(used), xarCppPreludeValueHelpers(used), xarCppPreludeArithmetic(used), xarCppPreludeListAndScalar(used), xarCppPreludeSequences(used), xarCppPreludeMaps(used), xarCppPreludeControl(used), xarCppPreludeTextAndBytes(used), xarCppPreludeRuntime(used), xarCppPreludeVariants(used))
}

// Test whether byte `c` is a C++ identifier character (`[A-Za-z0-9_]`).
func xarCppIdentByteP(c any) any {
	return (((c >= 97) && (c <= 122)) || ((c >= 65) && (c <= 90)) || ((c >= 48) && (c <= 57)) || (c == 95))
}

// Advance `i` past C++ identifier characters `[A-Za-z0-9_]` starting inside `s`.
func xarCppScanIdentEnd(s any, i any, n any) any {
	if ((i < n) && alTruthy(xarCppIdentByteP(alAt(s, i)))) {
		return xarCppScanIdentEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Single linear scan over `body` jumping directly between `"al_"` tokens via `string-find` to detect all referenced `al_*` helpers in one pass.
func xarCppScanAlLoop(body any, pos any, n any, hset any, acc any) any {
	hit := stringFind(body, "al_", pos)
	if (hit < 0) {
		return acc
	} else {
		prevOk := ((hit == 0) || (!(alTruthy(xarCppIdentByteP(alAt(body, alWrap((hit - 1))))))))
		end := xarCppScanIdentEnd(body, alWrap((hit + 3)), n)
		nextOk := alAnd(
			(end < n),
			func() any {
				return func() any {
					c := alAt(body, end)
					return ((c == 40) || (c == 60))
				}()
			},
		)
		acc2 := func() any {
			if (alTruthy(prevOk) && alTruthy(nextOk)) {
				tok := alSub(body, hit, end)
				if alHas(hset, tok) {
					return alPut(acc, tok, true)
				} else {
					return acc
				}
			} else {
				return acc
			}
		}()
		return xarCppScanAlLoop(body, end, n, hset, acc2)
	}
}

// Single linear scan over `body` jumping between `"Al"` prefixes to detect `AlVal`/`AlSym`/`AlPid`/`AlPair`/`AlMap`/`AlBox`.
func xarCppScanAltypesLoop(body any, pos any, n any, tset any, acc any) any {
	hit := stringFind(body, "Al", pos)
	if (hit < 0) {
		return acc
	} else {
		prevOk := ((hit == 0) || (!(alTruthy(xarCppIdentByteP(alAt(body, alWrap((hit - 1))))))))
		end := xarCppScanIdentEnd(body, alWrap((hit + 2)), n)
		acc2 := func() any {
			if alTruthy(prevOk) {
				tok := alSub(body, hit, end)
				if alHas(tset, tok) {
					return alPut(acc, tok, true)
				} else {
					return acc
				}
			} else {
				return acc
			}
		}()
		return xarCppScanAltypesLoop(body, end, n, tset, acc2)
	}
}

// Emit typed IEEE floating-point helpers, using the float overload for the binary32 FMA.
// local
func xarCppFpxPrelude(used map[any]any) string {
	return xarCgeMPrelude(
		used,
		"al_f64_fma"("inline double al_f64_fma(double a, double b, double c) { return std::fma(a, b, c); }\n"),
		"al_f64_floor"("inline double al_f64_floor(double x) { return std::floor(x); }\n"),
		"al_f64_ceil"("inline double al_f64_ceil(double x) { return std::ceil(x); }\n"),
		"al_f64_trunc"("inline double al_f64_trunc(double x) { return std::trunc(x); }\n"),
		"al_f32_fma"(
			"inline double al_f32_fma(double a, double b, double c) {\n",
			"  return std::fma(static_cast<float>(a), static_cast<float>(b), static_cast<float>(c));\n}\n",
		),
		"al_f16_widen"(
			"inline double al_f16_widen(int64_t h) {\n",
			"  uint64_t sign = (static_cast<uint64_t>(h) & 0x8000) << 48;\n",
			"  uint64_t frac = h & 1023;\n",
			"  unsigned exp = (h >> 10) & 31;\n",
			"  if (exp == 0) return (sign ? -1.0 : 1.0) * (static_cast<double>(frac) * 0x1p-24);\n",
			"  if (exp == 31 && frac != 0) frac |= 512; // Quiet, preserving sign and payload.\n",
			"  return std::bit_cast<double>(sign | (uint64_t(exp == 31 ? 2047 : exp + 1008) << 52) | (frac << 42));\n}\n",
		),
		"al_f16_narrow"(
			"inline int64_t al_f16_narrow(double x) {\n",
			"  uint32_t bits = std::bit_cast<uint32_t>(static_cast<float>(x));\n",
			"  uint32_t sign = (bits >> 16) & 0x8000, exp = (bits >> 23) & 255, frac = bits & 0x7fffff;\n",
			"  if (exp == 255 && frac != 0) return 0x7e00;\n",
			"  if (exp >= 143) return sign | 0x7c00;\n",
			"  if (exp < 102) return sign;\n",
			"  unsigned shift = exp >= 113 ? 13 : 126 - exp;\n",
			"  uint32_t mant = exp >= 113 ? frac : frac | 0x800000;\n",
			"  uint32_t base = exp >= 113 ? (exp - 112) << 10 : 0;\n",
			"  // Add half minus one, plus the retained bit for ties-to-even.\n",
			"  uint32_t rounded = (mant + ((1u << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n",
			"  return sign | (base + rounded);\n}\n",
		),
	)
}

// Compute transitive helper/type dependencies via single-pass linear scanning and emit the selective C++20 runtime prelude.
func xarCppRenderPrelude(body any) any {
	n := alLen(body)
	hset := xarListToSet(xarCppHelperNames())
	tset := xarListToSet([]any{"AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox"})
	u0a := xarCppScanAlLoop(body, 0, n, hset, map[any]any{})
	u0b := func() any { if (stringFind(body, "sexp(", 0) >= 0) { return alPut(u0a, "sexp", true) }; return u0a }()
	u0 := xarCppScanAltypesLoop(body, 0, n, tset, u0b)
	u1 := func() any { if alHas(u0, "al_is") { return alPut(u0, "al_get_if", true) }; return u0 }()
	u2 := func() any { if (alHas(u1, "al_and") || alHas(u1, "al_or")) { return alPut(u1, "al_truthy", true) }; return u1 }()
	u3 := func() any { if (alHas(u2, "al_truthy") || alHas(u2, "al_is_list") || alHas(u2, "al_list_empty")) { return alPut(u2, "al_is_null", true) }; return u2 }()
	u3b := func() any { if alHas(u3, "al_is_list") { return alPut(u3, "al_is_pair", true) }; return u3 }()
	u3c := func() any { if alHas(u3b, "al_is_pid") { return alPut(u3b, "al_is_int", true) }; return u3b }()
	u4 := func() any {
		if (alHas(u3c, "al_error") ||
			alHas(u3c, "al_cat") ||
			alHas(u3c, "al_string_join") ||
			alHas(u3c, "al_bytes_concat")) {
			return alPut(u3c, "al_str", true)
		} else {
			return u3c
		}
	}()
	u4b := func() any { if (alHas(u4, "al_at_c") || alHas(u4, "al_nth") || alHas(u4, "al_vec_ref")) { return alPut(u4, "al_at", true) }; return u4 }()
	u4c := func() any {
		if (alHas(u4b, "al_at") ||
			alHas(u4b, "al_vec_get_or") ||
			alHas(u4b, "al_vec_set") ||
			alHas(u4b, "al_sub") ||
			alHas(u4b, "al_abs") ||
			alHas(u4b, "al_put")) {
			return alPut(u4b, "al_int", true)
		} else {
			return u4b
		}
	}()
	u4d := func() any { if alHas(u4c, "al_vec_set") { return alPut(u4c, "al_f64", true) }; return u4c }()
	u4e := func() any { if alHas(u4d, "al_member") { return alPut(u4d, "al_equal", true) }; return u4d }()
	u5 := func() any { if (alHas(u4e, "al_self") || alHas(u4e, "al_make_pid") || alHas(u4e, "al_spawn")) { return alPut(u4e, "AlPid", true) }; return u4e }()
	u6 := func() any { if alHas(u5, "al_cons") { return alPut(u5, "AlPair", true) }; return u5 }()
	u7 := func() any { if (alHas(u6, "al_put") || alHas(u6, "al_del")) { return alPut(u6, "AlMap", true) }; return u6 }()
	needsVal := (alHas(u7, "AlVal") ||
		alHas(u7, "AlPair") ||
		alHas(u7, "AlMap") ||
		alHas(u7, "sexp") ||
		alHas(u7, "al_list") ||
		alHas(u7, "al_is_null") ||
		alHas(u7, "al_and") ||
		alHas(u7, "al_or") ||
		alHas(u7, "al_if") ||
		alHas(u7, "al_div") ||
		alHas(u7, "al_fx_div") ||
		alHas(u7, "al_mod") ||
		alHas(u7, "al_shl") ||
		alHas(u7, "al_shr") ||
		alHas(u7, "al_fx_add") ||
		alHas(u7, "al_fx_sub") ||
		alHas(u7, "al_fx_mul") ||
		alHas(u7, "al_fx_neg") ||
		alHas(u7, "al_neg") ||
		alHas(u7, "al_eq") ||
		alHas(u7, "al_equal") ||
		alHas(u7, "al_cons") ||
		alHas(u7, "al_head") ||
		alHas(u7, "al_tail") ||
		alHas(u7, "al_list_head_or") ||
		alHas(u7, "al_at") ||
		alHas(u7, "al_at_c") ||
		alHas(u7, "al_vec_get_or") ||
		alHas(u7, "al_vec_from_list") ||
		alHas(u7, "al_vec_make") ||
		alHas(u7, "al_sub") ||
		alHas(u7, "al_int") ||
		alHas(u7, "al_f64") ||
		alHas(u7, "al_str") ||
		alHas(u7, "al_get") ||
		alHas(u7, "al_map_get_or") ||
		alHas(u7, "al_map_fold") ||
		alHas(u7, "al_map_keys") ||
		alHas(u7, "al_map_vals") ||
		alHas(u7, "al_apply") ||
		alHas(u7, "al_error") ||
		alHas(u7, "al_big_int") ||
		alHas(u7, "al_catch_return") ||
		alHas(u7, "al_return_val") ||
		alHas(u7, "al_future") ||
		alHas(u7, "al_force") ||
		alHas(u7, "al_recv") ||
		alHas(u7, "al_recv_timeout") ||
		alHas(u7, "al_quasiquote") ||
		alHas(u7, "al_unquote") ||
		alHas(u7, "al_unquote_splice") ||
		alHas(u7, "al_values") ||
		alHas(u7, "al_reverse") ||
		alHas(u7, "al_format_sexp") ||
		alHas(u7, "al_print") ||
		alHas(u7, "al_print_err") ||
		alHas(u7, "al_bytes_write_file") ||
		alHas(u7, "al_try") ||
		alHas(u7, "al_parse_lisp") ||
		alHas(u7, "al_try_parse_lisp") ||
		alHas(u7, "al_write_file") ||
		alHas(u7, "al_write_stdout") ||
		alHas(u7, "al_write_stderr") ||
		alHas(u7, "al_sys_exec") ||
		alHas(u7, "al_sys_stat") ||
		alHas(u7, "al_sys_env") ||
		alHas(u7, "al_sys_sleep_ms") ||
		alHas(u7, "al_send") ||
		alHas(u7, "al_monitor") ||
		alHas(u7, "al_node_listen") ||
		alHas(u7, "al_node_connect") ||
		alHas(u7, "al_node_send") ||
		alHas(u7, "al_pmap") ||
		alHas(u7, "al_pfold") ||
		alHas(u7, "al_jit_call") ||
		alHas(u7, "al_assoc"))
	u8 := func() any { if alTruthy(needsVal) { return alPut(u7, "AlVal", true) }; return u7 }()
	t21 := xarT21CppPrelude(body)
	if ((alLen(mapKeys(u8)) == 0) && (alLen(t21) == 0)) {
		return ""
	} else {
		return alCat("// Alien C++20 lightweight runtime declarations\n", xarCppPreludeCode(u8), xarCppFpxPrelude(u8), t21, "\n")
	}
}

// Check whether `needle` appears in the tiny `prelude` first before scanning `body`.
func xarCppHasInEither(prelude any, body any, needle any) any {
	return alOr(xarStrContainsP(prelude, needle), func() any { return xarStrContainsP(body, needle) })
}

// Emit minimal standard C++20 `#include` headers, probing the small prelude before scanning `body`.
func xarCppRenderIncludes(prelude any, body any) any {
	needAny := xarStrContainsP(prelude, "std::any")
	needBit := xarStrContainsP(prelude, "std::bit_cast")
	needCmath := alOr(
		xarStrContainsP(prelude, "std::fma"),
		func() any {
			return alOr(
				xarStrContainsP(prelude, "std::isnan"),
				func() any {
					return alOr(
						xarStrContainsP(prelude, "std::sqrt"),
						func() any {
							return alOr(
								xarStrContainsP(prelude, "std::floor"),
								func() any {
									return alOr(
										xarStrContainsP(prelude, "std::ceil"),
										func() any {
											return alOr(
												xarStrContainsP(prelude, "std::trunc"),
												func() any {
													return alOr(
														xarStrContainsP(prelude, "std::round"),
														func() any {
															return xarStrContainsP(prelude, "std::fabs")
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	needCstddef := alOr(
		xarCppHasInEither(prelude, body, "std::size_t"),
		func() any {
			return xarCppHasInEither(prelude, body, "std::nullptr_t")
		},
	)
	needLimits := xarCppHasInEither(prelude, body, "std::numeric_limits")
	needStdexcept := alOr(
		xarCppHasInEither(prelude, body, "std::runtime_error"),
		func() any {
			return alOr(
				xarStrContainsP(prelude, "std::out_of_range"),
				func() any {
					return alOr(
						xarStrContainsP(prelude, "std::overflow_error"),
						func() any {
							return xarStrContainsP(prelude, "std::domain_error")
						},
					)
				},
			)
		},
	)
	needSv := xarStrContainsP(prelude, "std::string_view")
	needTuple := alOr(
		xarCppHasInEither(prelude, body, "std::tuple"),
		func() any {
			return xarStrContainsP(body, "std::make_tuple")
		},
	)
	needTt := alOr(
		xarStrContainsP(prelude, "std::is_"),
		func() any {
			return alOr(
				xarStrContainsP(prelude, "std::decay_t"),
				func() any {
					return alOr(
						xarStrContainsP(prelude, "std::enable_if_t"),
						func() any {
							return alOr(
								xarStrContainsP(prelude, "std::conditional_t"),
								func() any {
									return alOr(
										xarStrContainsP(body, "std::type_identity_t"),
										func() any {
											return xarStrContainsP(body, "std::decay_t")
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
	needConcepts := alOr(
		xarCppHasInEither(prelude, body, "std::convertible_to"),
		func() any {
			return xarCppHasInEither(prelude, body, "std::same_as")
		},
	)
	return alCat(func() any { if alTruthy(needAny) { return "#include <any>\n" }; return "" }(), func() any { if alTruthy(needBit) { return "#include <bit>\n" }; return "" }(), func() any { if alTruthy(needCmath) { return "#include <cmath>\n" }; return "" }(), func() any { if alTruthy(needConcepts) { return "#include <concepts>\n" }; return "" }(), func() any { if alTruthy(needCstddef) { return "#include <cstddef>\n" }; return "" }(), "#include <cstdint>\n", "#include <functional>\n", func() any { if alTruthy(needLimits) { return "#include <limits>\n" }; return "" }(), "#include <memory>\n", "#include <optional>\n", func() any { if alTruthy(needStdexcept) { return "#include <stdexcept>\n" }; return "" }(), "#include <string>\n", func() any { if alTruthy(needSv) { return "#include <string_view>\n" }; return "" }(), func() any { if alTruthy(needTuple) { return "#include <tuple>\n" }; return "" }(), func() any { if alTruthy(needTt) { return "#include <type_traits>\n" }; return "" }(), "#include <unordered_map>\n", "#include <utility>\n", "#include <variant>\n", "#include <vector>\n\n")
}

// Emit the C++20 view summary header comment and optional file-level effect summary.
func xarCppRenderBanner(stats any) any {
	df := alAt(stats, 0)
	st := alAt(stats, 1)
	ef := alAt(stats, 2)
	head := alCat("// [Alien pure view (cpp) | ", alStr(df), " fns, ", alStr(st), " structs | ", alStr(ef), " effectful]\n")
	eff := xarFormatEffects(stats)
	effLine := func() any { if (eff == nil) { return "" }; return alCat("// effects: ", eff, "\n") }()
	return alCat(head, effLine, "\n")
}

// Record a PascalCase declared type name in `stbl`'s scope-keyed `__cpp_decl_types_*` set for C-C3 template-param disambiguation.
func xarCppRecordDeclType(modPfx any, pname any, stbl any) any {
	key := func() any { if (modPfx == nil) { return "__cpp_decl_types_top" }; return alCat("__cpp_decl_types_", modPfx) }()
	cur := alGet(stbl, key)
	m := func() any { if (cur == nil) { return map[any]any{} }; return cur }()
	return alPut(stbl, key, alPut(m, pname, true))
}

// Extract field type expressions (or `nil` for untyped fields) from a struct/variant field list.
func xarCppExtractFieldTys(fields any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(fields))
		return xarCppExtractFieldTys(
			alTail(fields),
			alCons(func() any { if alTruthy(hasTy) { return ty }; return nil }(), acc),
		)
	}
}

// Register `<struct>-<field>` accessor mappings (and boxed field flags for `->` access) in `stbl`.
func xarCppPrescanStructAccs(modPfx any, slow any, fields any, boxSet any, kw any, stbl any) any {
	if (!pairp(fields)) {
		return stbl
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		fraw := alStr(fsym)
		flow := stringDowncase(fraw)
		akey := func() any { if (modPfx == nil) { return alCat(slow, "-", flow) }; return alCat(modPfx, "/", slow, "-", flow) }()
		cfld := xarCppSanitizeIdent(fraw, kw)
		s1 := xarCppPutIn(stbl, "__cpp_accs", akey, cfld)
		isBx := alAnd(
			hasTy,
			func() any {
				return alAnd(
					(!(boxSet == nil)),
					func() any {
						return alOr(
							alAnd(
								symbolp(ty),
								func() any {
									return func() any {
										_, nm := xarStripBang(stringDowncase(alStr(ty)))
										return alHas(boxSet, nm)
									}()
								},
							),
							func() any {
								return alAnd(
									pairp(ty),
									func() any {
										return alAnd(
											symbolp(alHead(ty)),
											func() any {
												return func() any {
													_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
													return alHas(boxSet, hn)
												}()
											},
										)
									},
								)
							},
						)
					},
				)
			},
		)
		s2 := func() any { if alTruthy(isBx) { return xarCppPutIn(s1, "__cpp_acc_boxed", akey, true) }; return s1 }()
		return xarCppPrescanStructAccs(modPfx, slow, alTail(fields), boxSet, kw, s2)
	}
}

// Set `key` to `val` in the nested prescan table `stbl[tbl]`, creating that table on first use.
// local
func xarCppPutIn(stbl any, tbl any, key any, val any) any {
	m0 := alGet(stbl, tbl)
	return alPut(stbl, tbl, alPut(func() any { if (m0 == nil) { return map[any]any{} }; return m0 }(), key, val))
}

// Register a qualified predicate entry `(cons mod-pfx pshort)` under `pkey` in `stbl["__cpp_preds"]`.
func xarCppPutPred(pkey any, modPfx any, pshort any, stbl any) any {
	return xarCppPutIn(stbl, "__cpp_preds", pkey, alCons(modPfx, pshort))
}

// Collect lowercased names of all `struct`/`defstruct`/`data`/`deftype` declared in a scope for boxed-accessor prescan.
func xarCppPrescanScopeTypes(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(alTruthy(xarStrEq2(alStr(alHead(f)), "struct", "defstruct")) ||
				alTruthy(xarStrEq2(alStr(alHead(f)), "data", "deftype"))) &&
			(xarProperListLen(f) >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			_, traw, _ := xarSplitTypeHdr(alHead(alTail(f)))
			return xarCppPrescanScopeTypes(alTail(forms), alPut(acc, stringDowncase(traw), true))
		} else {
			return xarCppPrescanScopeTypes(alTail(forms), acc)
		}
	}
}

// Record C++20 generic/single/renamed ADT variant metadata, owner types, field types, qualified predicates, and declared type names in `stbl`.
func xarCppPrescanDataVariants(vs any, modPfx any, tlow any, tname any, tps any, isMulti any, tarity any, boxSet any, kw any, stbl any) any {
	if (!pairp(vs)) {
		return stbl
	} else {
		v := alHead(vs)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vlow := stringDowncase(vraw)
		vkey := func() any { if (modPfx == nil) { return vlow }; return alCat(modPfx, "/", vlow) }()
		vshort0 := xarCppDeclPascal(vraw, modPfx, stbl, kw)
		same := (alEqual(tlow, vlow) || alEqual(xarCppShortTypeName(tname), vshort0))
		vshort := func() any { if (alTruthy(same) && alTruthy(isMulti)) { return alCat(vshort0, "Variant") }; return vshort0 }()
		s0 := xarCppRecordDeclType(
			modPfx,
			vshort,
			xarCppRecordDeclType(modPfx, vshort0, alPut(stbl, alCat("__cpp_vowner___adt_", vkey), tname)),
		)
		s1 := func() any {
			if (alTruthy(same) && (!alTruthy(isMulti))) {
				return alPut(s0, alCat("__cpp_single___adt_", vkey), true)
			} else if (alTruthy(same) && alTruthy(isMulti)) {
				ren := func() any { if (modPfx == nil) { return vshort }; return alCat(xarCppFmtModPath(modPfx, kw), "::", vshort) }()
				return alPut(s0, alCat("__cpp_vrename___adt_", vkey), ren)
			} else {
				return s0
			}
		}()
		s2 := func() any { if (tarity > 0) { return alPut(alPut(s1, alCat("__cpp_vgeneric___adt_", vkey), tname), alCat("__cpp_vtarity___adt_", vkey), tarity) }; return s1 }()
		ftys := func() any { if pairp(v) { return xarCppExtractFieldTys(alTail(v), nil) }; return nil }()
		s2b := func() any { if (pairp(v) && (!(ftys == nil))) { return alPut(s2, alCat("__cpp_vinfo___adt_", vkey), alCons(tps, ftys)) }; return s2 }()
		s3 := func() any { if pairp(v) { return xarCppPrescanStructAccs(modPfx, vlow, alTail(v), boxSet, kw, s2b) }; return s2b }()
		pkey := func() any { if (modPfx == nil) { return alCat(vlow, "-p") }; return alCat(modPfx, "/", vlow, "-p") }()
		s4 := xarCppPutPred(pkey, modPfx, vshort, s3)
		return xarCppPrescanDataVariants(alTail(vs), modPfx, tlow, tname, tps, isMulti, tarity, boxSet, kw, s4)
	}
}

// Prescan C++20 structs, ADTs, type aliases, field accessors, qualified predicates, `-> bool` functions, and param types into `stbl`.
func xarCppPrescanExtrasLoop(forms any, modPfx any, kw any, stbl any, cases any, scopeTys any, definedTys any) any {
	if (forms == nil) {
		return stbl
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarCppPrescanExtrasLoop(rem, modPfx, kw, stbl, cases, scopeTys, definedTys)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				mpfx := stringDowncase(alStr(alHead(alTail(f))))
				mtys := xarCppPrescanScopeTypes(alTail(alTail(f)), map[any]any{})
				s1 := xarCppPrescanExtrasLoop(alTail(alTail(f)), mpfx, kw, stbl, cases, mtys, map[any]any{})
				return xarCppPrescanExtrasLoop(rem, modPfx, kw, s1, cases, scopeTys, definedTys)
			} else if (alTruthy(xarStrEq2(hn, "struct", "defstruct")) &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, sraw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				slow := stringDowncase(sraw)
				menv := xarEnvWithMod(xarCppEnvEmpty(stbl), modPfx, map[any]any{}, map[any]any{})
				sshort := xarCppDeclPascal(sraw, modPfx, stbl, kw)
				fields := xarStructFieldsCtx(f, stbl, map[any]any{}, xarEnvToModCtx(menv))
				undefSet := alPut(xarCppDiffSets(mapKeys(scopeTys), definedTys, map[any]any{}), slow, true)
				s0 := xarCppRecordDeclType(modPfx, sshort, stbl)
				s1 := xarCppPrescanStructAccs(modPfx, slow, fields, undefSet, kw, s0)
				pkey := func() any { if (modPfx == nil) { return alCat(slow, "-p") }; return alCat(modPfx, "/", slow, "-p") }()
				s2 := xarCppPutPred(pkey, modPfx, sshort, s1)
				return xarCppPrescanExtrasLoop(rem, modPfx, kw, s2, cases, scopeTys, alPut(definedTys, slow, true))
			} else if (alTruthy(xarStrEq2(hn, "data", "deftype")) &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, traw, tps0 := xarSplitTypeHdr(alHead(alTail(f)))
				vtps, _ := xarPartitionTparams(tps0)
				vs := alTail(alTail(f))
				tlow := stringDowncase(traw)
				stbl0 := func() any { if alEqual(hn, "deftype") { return xarPrescanDataVariants(tlow, vs, stbl, cases, modPfx) }; return stbl }()
				tshort := xarCppDeclPascal(traw, modPfx, stbl0, kw)
				tname := func() any { if (modPfx == nil) { return tshort }; return alCat(xarCppFmtModPath(modPfx, kw), "::", tshort) }()
				isMulti := (pairp(vs) && pairp(alTail(vs)))
				tarity := xarProperListLen(vtps)
				undefSet := alPut(xarCppDiffSets(mapKeys(scopeTys), definedTys, map[any]any{}), tlow, true)
				s0 := xarCppRecordDeclType(modPfx, tshort, stbl0)
				s0b := func() any {
					if (tarity == 0) {
						return xarCppPutPred(
							func() any { if (modPfx == nil) { return alCat(tlow, "-p") }; return alCat(modPfx, "/", tlow, "-p") }(),
							modPfx,
							tshort,
							s0,
						)
					} else {
						return s0
					}
				}()
				s1 := xarCppPrescanDataVariants(vs, modPfx, tlow, tname, vtps, isMulti, tarity, undefSet, kw, s0b)
				return xarCppPrescanExtrasLoop(rem, modPfx, kw, s1, cases, scopeTys, alPut(definedTys, tlow, true))
			} else if (alEqual(hn, "type") &&
				(flen >= 3) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, traw, tps := xarSplitTypeHdr(alHead(alTail(f)))
				cname := xarCppDeclPascal(traw, modPfx, stbl, kw)
				s0 := xarCppRecordDeclType(modPfx, cname, stbl)
				s1 := func() any {
					if (tps == nil) {
						menv := xarEnvWithMod(xarCppEnvEmpty(s0), modPfx, map[any]any{}, map[any]any{})
						rhs := xarCppRenderType(alHead(alTail(alTail(f))), kw, menv, s0)
						al0 := alGet(s0, "__cpp_aliases")
						al1 := func() any { if (al0 == nil) { return map[any]any{} }; return al0 }()
						al2 := func() any { if (modPfx == nil) { return alPut(al1, cname, rhs) }; return alPut(alPut(al1, alCat(modPfx, "::", cname), rhs), alCat(xarCppFmtModPath(modPfx, kw), "::", cname), rhs) }()
						return alPut(s0, "__cpp_aliases", al2)
					} else {
						return s0
					}
				}()
				return xarCppPrescanExtrasLoop(rem, modPfx, kw, s1, cases, scopeTys, definedTys)
			} else if ((flen >= 3) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				_, fraw, tps0 := xarSplitFnHdr(alHead(alTail(f)))
				vtps, evs := xarPartitionTparams(tps0)
				params := alHead(alTail(alTail(f)))
				rest := alTail(alTail(alTail(f)))
				evset := func() any { if (evs == nil) { return nil }; return xarTparamStrsToSet(evs, map[any]any{}) }()
				vtpset := func() any { if (vtps == nil) { return nil }; return xarTparamStrsToSet(vtps, map[any]any{}) }()
				ptys := func() any { if pairp(params) { return xarGoExtractParamTys(params, stbl, nil) }; return nil }()
				flow := stringDowncase(fraw)
				fkey := func() any { if (modPfx == nil) { return flow }; return alCat(modPfx, "/", flow) }()
				s1 := func() any { if (ptys == nil) { return stbl }; return xarCppPutIn(stbl, "__cpp_fn_ptys", fkey, []any{modPfx, vtpset, ptys}) }()
				hasRet, rawRet, _, _, _, _, _, _ := xarSplitDefunPartsEv(rest, evset)
				isBool := alAnd(
					hasRet,
					func() any {
						return alAnd(
							symbolp(rawRet),
							func() any {
								return xarStrEq2(stringDowncase(alStr(rawRet)), "bool", "boolean")
							},
						)
					},
				)
				isOpt := alAnd(
					hasRet,
					func() any {
						return (pairp(rawRet) &&
							symbolp(alHead(rawRet)) &&
							alEqual(stringDowncase(alStr(alHead(rawRet))), "?"))
					},
				)
				menv := func() any { if (modPfx == nil) { return xarCppEnvEmpty(s1) }; return xarEnvWithMod(xarCppEnvEmpty(s1), modPfx, map[any]any{}, map[any]any{}) }()
				isLst := alAnd(hasRet, func() any { return xarCppAlienTyIsListP(rawRet, menv, s1) })
				s2 := func() any { if alTruthy(isBool) { return xarCppPutIn(s1, "__cpp_fn_bool", fkey, true) }; return s1 }()
				s3 := func() any { if alTruthy(isOpt) { return xarCppPutIn(s2, "__cpp_fn_opt", fkey, true) }; return s2 }()
				s4 := func() any { if alTruthy(isLst) { return xarCppPutIn(s3, "__cpp_fn_list", fkey, true) }; return s3 }()
				s5 := func() any { if (alTruthy(hasRet) && (!(vtps == nil)) && (!(xarT15Where(alHead(alTail(f))) == nil))) { return xarCppPutIn(s4, "__cpp_fn_t15_ret", fkey, []any{vtps, rawRet}) }; return s4 }()
				return xarCppPrescanExtrasLoop(rem, modPfx, kw, s5, cases, scopeTys, definedTys)
			} else {
				return xarCppPrescanExtrasLoop(rem, modPfx, kw, stbl, cases, scopeTys, definedTys)
			}
		}
	}
}

// Entrypoint for C++20 extra prescan collecting scope types, aliases, accessors, predicates, and function signatures.
func xarCppPrescanExtras(forms any, modPfx any, kw any, stbl any, cases any) any {
	stys := xarCppPrescanScopeTypes(forms, map[any]any{})
	return xarCppPrescanExtrasLoop(forms, modPfx, kw, stbl, cases, stys, map[any]any{})
}

// Full C++20 rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling, scope ordering, forward
// decls, single-pass prelude, the checked exact-numeric preamble, includes, and UTF-8 hygiene.
func xarRenderCppProgramFull(forms0 any, annotate any, cases any, docs any) (any, any, any, any, any) {
	r := func() any {
		// with-arena
		forms, info := xarT11Prepare(forms0, "cpp")
		stats := xarPrescanWithCases(forms, cases)
		stblBase := alAt(stats, 7)
		kw := xarCppBuildMangle(forms, stblBase)
		stbl00 := xarFixPascalCollisions(alPut(stblBase, "__kw_cpp", kw))
		stbl0 := xarT11Stbl(stbl00, info, "cpp")
		stbl := xarCppPrescanExtras(forms, nil, kw, stbl0, cases)
		banner := xarCppRenderBanner(stats)
		env0 := xarCppEnvSeedTopDefs(forms, xarCppEnvEmpty(stbl))
		body := xarCppRenderScope(forms, env0, stbl, annotate, docs, "t:")
		numpre := xarT11NumPrelude("cpp", stbl)
		prelude0 := xarCppRenderPrelude(alCat(numpre, body))
		prelude := alCat(prelude0, numpre)
		incs := xarCppRenderIncludes(prelude, body)
		full := alCat(prelude, body)
		out := xarCppFixUtf8(func() any { if (alLen(body) == 0) { return alCat(banner, incs) }; return alCat(banner, incs, full) }())
		return []any{out, alAt(stats, 0), alAt(stats, 1), alAt(stats, 2), xarCountLines(out)}
	}()
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3), alAt(r, 4)
}

// Render parsed Alien forms to C++20 without raw-source docblocks.
func xarRenderCppProgram(forms any, annotate any, cases any) any {
	return xarRenderCppProgramFull(forms, annotate, cases, map[any]any{})
}

// Render an Alien file to C++20 using raw source text to preserve declaration casing and `///` docblocks.
func xarRenderCppProgramSrc(src any, forms any, annotate any) any {
	return xarRenderCppProgramFull(forms, annotate, xarScanDeclCases(src), xarScanDocblocks(src))
}

