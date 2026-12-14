// [Alien pure view (cpp) | 25 fns, 0 structs | 0 effectful]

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
template <typename C> inline int64_t al_len(const C& c) {
  using D = std::decay_t<C>;
  if constexpr (requires { c.size(); }) return static_cast<int64_t>(c.size());
  else if constexpr (requires { c.is_str(); requires std::is_same_v<std::decay_t<decltype(c.sv)>, std::string>; }) {
    if (c.is_str()) return static_cast<int64_t>(c.sv.size());
    if (const auto* vp = c.template try_as<std::vector<D>>()) return static_cast<int64_t>(vp->size());
    if (const auto* mp = c.template try_as<std::unordered_map<D, D>>()) return static_cast<int64_t>(mp->size());
    return 0;
  }
  else if constexpr (requires { c.has_value(); *c; }) return c.has_value() ? al_len(*c) : int64_t{0};
  else if constexpr (requires { std::tuple_size<D>::value; }) { (void)c; return static_cast<int64_t>(std::tuple_size_v<D>); }
  else if constexpr (std::is_array_v<std::remove_reference_t<C>> && std::is_same_v<std::remove_cv_t<std::remove_extent_t<std::remove_reference_t<C>>>, char>) return static_cast<int64_t>(std::string_view(c).size());
  else if constexpr (std::is_same_v<D, const char*> || std::is_same_v<D, char*>) return c ? static_cast<int64_t>(std::string_view(c).size()) : 0;
  else { (void)c; return 0; }
}

namespace acr_quic_sansio {

// export: acr-quic-sansio-init-ctx, acr-quic-sansio-port, acr-quic-sansio-discard-hs-keys!, acr-quic-sansio-ku-retire-prev!, acr-quic-sansio-slots-live-p, acr-quic-sansio-epoch-keys-open, acr-quic-sansio-epoch-keys-live-p, acr-quic-sansio-epoch-seal-1rtt, acr-quic-sansio-epoch-open-1rtt, acr-quic-sansio-epoch-hp-mask, acr-quic-sansio-epoch-protect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into, acr-quic-sansio-epoch-unprotect-1rtt-into!, acr-quic-sansio-epoch-keys-wipe!, acr-quic-sansio-build-server-flight, acr-quic-sansio-srv-seal-1rtt, acr-quic-sansio-srv-open-1rtt, acr-quic-sansio-srv-ku-advance!

// namespace res = result  (import result)
// namespace qa = os_net_quic_access  (import os_net_quic_access)
// namespace qv1 = os_net_quic_v1  (import os_net_quic_v1)
// namespace core = acr_quic_sansio_core  (import acr_quic_sansio_core)

/// Convert os_net_quic_v1 QuicCryptoCtx into core QsoCtx.
// local
[[nodiscard]] core::Qsoctx to_core_ctx(qv1::Quiccryptoctx cr) {
  return core::make_qsoctx(
    qv1::quiccryptoctx_session_id(cr),
    qv1::quiccryptoctx_gen(cr),
    qv1::quiccryptoctx_suite_id(cr),
    qv1::quiccryptoctx_aead_limit(cr),
    qv1::quiccryptoctx_rx_ku_epoch(cr),
    qv1::quiccryptoctx_tx_ku_epoch(cr),
    qv1::quiccryptoctx_cur_rx_phase(cr),
    qv1::quiccryptoctx_cur_tx_phase(cr),
    qv1::quiccryptoctx_prev_key_live(cr),
    qv1::quiccryptoctx_scrubbed(cr),
    qv1::quiccryptoctx_opaque_handle(cr),
    qv1::quiccryptoctx_hs_state(cr)
  );
}

/// Convert core QsoCtx back into os_net_quic_v1 QuicCryptoCtx.
// local
[[nodiscard]] qv1::Quiccryptoctx from_core_ctx(core::Qsoctx cr) {
  return qv1::make_quiccryptoctx(
    core::qsoctx_session_id(cr),
    core::qsoctx_gen(cr),
    core::qsoctx_suite_id(cr),
    core::qsoctx_aead_limit(cr),
    core::qsoctx_rx_ku_epoch(cr),
    core::qsoctx_tx_ku_epoch(cr),
    core::qsoctx_cur_rx_phase(cr),
    core::qsoctx_cur_tx_phase(cr),
    core::qsoctx_prev_key_live(cr),
    core::qsoctx_scrubbed(cr),
    core::qsoctx_opaque_handle(cr),
    core::qsoctx_hs_state(cr)
  );
}

/// Convert os_net_quic_v1 QuicTlsPolicy into core QsoPolicy.
// local
[[nodiscard]] core::Qsopolicy to_core_pol(qv1::Quictlspolicy pol) {
  return core::make_qsopolicy(
    qv1::quictlspolicy_sni(pol),
    qv1::quictlspolicy_pins(pol),
    qv1::quictlspolicy_kex_policy(pol)
  );
}

/// Convert core QsoFacts into os_net_quic_v1 QuicTlsFacts.
// local
[[nodiscard]] qv1::Quictlsfacts from_core_facts(core::Qsofacts f) {
  return qv1::make_quictlsfacts(
    core::qsofacts_tls_ver(f),
    core::qsofacts_chain_ok(f),
    core::qsofacts_san_ok(f),
    core::qsofacts_pin_ok(f),
    core::qsofacts_kex_hybrid(f),
    core::qsofacts_alpn(f),
    core::qsofacts_resumed(f),
    core::qsofacts_key_ok(f)
  );
}

/// Convert core QsoTlsStep into os_net_quic_v1 QuicTlsStep.
// local
[[nodiscard]] qv1::Quictlsstep from_core_step(core::Qsotlsstep st) {
  return qv1::make_quictlsstep(
    core::qsotlsstep_tx_crypto_init(st),
    core::qsotlsstep_tx_crypto_hs(st),
    core::qsotlsstep_hs_keys_ready(st),
    core::qsotlsstep_app_keys_ready(st),
    core::qsotlsstep_verified_id_fin(st),
    core::qsotlsstep_alpn(st),
    core::qsotlsstep_tp_init_scid(st),
    core::qsotlsstep_tp_orig_dcid(st),
    core::qsotlsstep_tp_retry_scid(st),
    core::qsotlsstep_tp_max_data(st),
    core::qsotlsstep_tp_max_stream_data(st),
    core::qsotlsstep_tp_max_bidi(st),
    core::qsotlsstep_tp_max_uni(st),
    core::qsotlsstep_tp_reset_token(st),
    from_core_facts(core::qsotlsstep_facts(st))
  );
}

/// Convert core QsoCandToken into os_net_quic_v1 VerifiedCandToken.
// local
[[nodiscard]] qv1::Verifiedcandtoken from_core_tok(core::Qsocandtoken tok) {
  return qv1::make_verifiedcandtoken(
    core::qsocandtoken_session_id(tok),
    core::qsocandtoken_gen(tok),
    core::qsocandtoken_prev_rx_epoch(tok),
    core::qsocandtoken_next_rx_epoch(tok),
    core::qsocandtoken_next_phase(tok),
    core::qsocandtoken_trigger_pn(tok),
    core::qsocandtoken_valid(tok)
  );
}

/// Map a core (Result (pair QsoCtx str) str) into (Result (pair QuicCryptoCtx str) str).
// local
[[nodiscard]] res::Result<std::pair<qv1::Quiccryptoctx, std::string>, std::string> map_ctx_bytes(res::Result<std::pair<core::Qsoctx, std::string>, std::string> r0) {
  (void)(r0);
  if (false) {
    return res::err(e);
  }
  if (false) {
    return res::ok(al_cons(from_core_ctx(al_head(pr)), al_tail(pr)));
  }
  return {};
}

/// Initialize a SecretSlot-backed os_net_quic_v1 QuicCryptoCtx directly from (orig-dcid, client-scid, seed32).
[[nodiscard]] res::Result<qv1::Quiccryptoctx, std::string> acr_quic_sansio_init_ctx(int64_t session_id, int64_t gen, std::string orig_dcid, std::string client_scid, std::string seed32) {
  (void)(core::qso_init_ctx(session_id, gen, orig_dcid, client_scid, seed32));
  if (false) {
    return res::err(e);
  }
  if (false) {
    return res::ok(from_core_ctx(cr));
  }
  return {};
}

/// Explicitly discard retained Handshake keys on HANDSHAKE_DONE (clears hs-state == "").
[[nodiscard]] qv1::Quiccryptoctx acr_quic_sansio_discard_hs_keys_bang(qv1::Quiccryptoctx cr) {
  return from_core_ctx(core::qso_discard_hs_keys_bang(to_core_ctx(cr)));
}

/// Explicitly retire previous-epoch 1-RTT RX SecretSlot after 3-PTO window (restores hs-state == "").
[[nodiscard]] qv1::Quiccryptoctx acr_quic_sansio_ku_retire_prev_bang(qv1::Quiccryptoctx cr) {
  return from_core_ctx(core::qso_ku_retire_prev_bang(to_core_ctx(cr)));
}

/// True iff cr is unwiped and its SecretSlot opaque-handle is live.
[[nodiscard]] bool acr_quic_sansio_slots_live_p(qv1::Quiccryptoctx cr) {
  return al_truthy(core::qso_slots_live_p(to_core_ctx(cr)));
}

/// Derive a persistent per-epoch Qso1RttKeys cache from an established os_net_quic_v1 QuicCryptoCtx.
[[nodiscard]] res::Result<core::Qso1rttkeys, std::string> acr_quic_sansio_epoch_keys_open(qv1::Quiccryptoctx cr) {
  return core::qso_epoch_keys_open(to_core_ctx(cr));
}

/// True iff every SecretSlot inside Qso1RttKeys k is live and unwiped.
[[nodiscard]] bool acr_quic_sansio_epoch_keys_live_p(core::Qso1rttkeys k) {
  return al_truthy(core::qso_epoch_keys_live_p(k));
}

/// Seal a 1-RTT QUIC packet using cached TX AES-128-GCM key slot.
[[nodiscard]] res::Result<std::string, std::string> acr_quic_sansio_epoch_seal_1rtt(core::Qso1rttkeys k, int64_t pn, std::string hdr, std::string pt) {
  return core::qso_epoch_seal_1rtt(k, pn, hdr, pt);
}

/// Open a 1-RTT QUIC packet using cached RX AES-128-GCM key slot.
[[nodiscard]] res::Result<std::string, std::string> acr_quic_sansio_epoch_open_1rtt(core::Qso1rttkeys k, int64_t pn, std::string hdr, std::string ct) {
  return core::qso_epoch_open_1rtt(k, pn, hdr, ct);
}

/// Compute 5-byte 1-RTT AES-128-ECB header protection mask using cached HP key slot.
[[nodiscard]] res::Result<std::string, std::string> acr_quic_sansio_epoch_hp_mask(core::Qso1rttkeys k, bool tx_p, std::string sample16) {
  return core::qso_epoch_hp_mask(k, tx_p, sample16);
}

/// Zero-allocation 1-RTT packet protection (AEAD seal + AES-128-ECB HP in place) using cached 44 B key bundle.
// !unique: pkt: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> acr_quic_sansio_epoch_protect_1rtt_into(std::vector<uint8_t> pkt, core::Qso1rttkeys k, int64_t pn, int64_t pn_off, int64_t pn_len, const std::vector<uint8_t>& pt, int64_t pt_len) {
  return core::qso_epoch_protect_1rtt_into(pkt, k, pn, pn_off, pn_len, pt, pt_len);
}

/// Zero-allocation 1-RTT packet unprotection (HP removal + PN recovery + AEAD open); nil on auth failure.
// !unique: dst: !u8-vec
[[nodiscard]] std::optional<std::vector<uint8_t>> acr_quic_sansio_epoch_unprotect_1rtt_into(std::vector<uint8_t> dst, core::Qso1rttkeys k, int64_t largest_pn, int64_t pn_off, const std::vector<uint8_t>& pkt, int64_t pkt_len) {
  return core::qso_epoch_unprotect_1rtt_into(dst, k, largest_pn, pn_off, pkt, pkt_len);
}

/// Zero-allocation 1-RTT packet unprotection preserving `!u8-vec` uniqueness in-place (errors on auth failure).
// !unique: dst: !u8-vec, -> !u8-vec
[[nodiscard]] std::vector<uint8_t> acr_quic_sansio_epoch_unprotect_1rtt_into_bang(std::vector<uint8_t> dst, core::Qso1rttkeys k, int64_t largest_pn, int64_t pn_off, const std::vector<uint8_t>& pkt, int64_t pkt_len) {
  return core::qso_epoch_unprotect_1rtt_into_bang(dst, k, largest_pn, pn_off, pkt, pkt_len);
}

/// Deterministically wipe every SecretSlot in Qso1RttKeys k.
[[nodiscard]] core::Qso1rttkeys acr_quic_sansio_epoch_keys_wipe_bang(core::Qso1rttkeys k) {
  return core::qso_epoch_keys_wipe_bang(k);
}

/// Construct a pure (--caps none --strict-types) os_net_quic_v1/QuicCryptoPort backed by SecretSlot.
/// Supports both pre-initialized contexts (acr-quic-sansio-init-ctx) and drop-in bootstrap from
/// os_net_quic_host placeholder contexts (hs-state == "" on first Initial tls-step).
[[nodiscard]] qv1::Quiccryptoport acr_quic_sansio_port(std::string orig_dcid, std::string client_scid, std::string eph_seed32) {
  const auto open_init_fn = [=](qv1::Quiccryptoctx cr, int64_t pn, std::string hdr, std::string ct) -> res::Result<std::pair<qv1::Quiccryptoctx, std::string>, std::string> {
    return map_ctx_bytes(core::qso_open_initial(to_core_ctx(cr), pn, hdr, ct));
  };
  const auto seal_init_fn = [=](qv1::Quiccryptoctx cr, int64_t pn, std::string hdr, std::string pt) -> res::Result<std::pair<qv1::Quiccryptoctx, std::string>, std::string> {
    return map_ctx_bytes(core::qso_seal_initial(to_core_ctx(cr), pn, hdr, pt));
  };
  const auto open_hs_fn = [=](qv1::Quiccryptoctx cr, int64_t pn, std::string hdr, std::string ct) -> res::Result<std::pair<qv1::Quiccryptoctx, std::string>, std::string> {
    return map_ctx_bytes(core::qso_open_hs(to_core_ctx(cr), pn, hdr, ct));
  };
  const auto seal_hs_fn = [=](qv1::Quiccryptoctx cr, int64_t pn, std::string hdr, std::string pt) -> res::Result<std::pair<qv1::Quiccryptoctx, std::string>, std::string> {
    return map_ctx_bytes(core::qso_seal_hs(to_core_ctx(cr), pn, hdr, pt));
  };
  const auto open_1rtt_cur_fn = [=](qv1::Quiccryptoctx cr, int64_t pn, std::string hdr, std::string ct) -> res::Result<std::pair<qv1::Quiccryptoctx, std::string>, std::string> {
    return map_ctx_bytes(core::qso_open_1rtt_cur(to_core_ctx(cr), pn, hdr, ct));
  };
  const auto open_1rtt_prev_fn = [=](qv1::Quiccryptoctx cr, int64_t pn, std::string hdr, std::string ct) -> res::Result<std::pair<qv1::Quiccryptoctx, std::string>, std::string> {
    return map_ctx_bytes(core::qso_open_1rtt_prev(to_core_ctx(cr), pn, hdr, ct));
  };
  const auto open_1rtt_cand_fn = [=](qv1::Quiccryptoctx cr, int64_t pn, std::string hdr, std::string ct) -> res::Result<std::pair<std::string, qv1::Verifiedcandtoken>, std::string> {
    (void)(core::qso_open_1rtt_cand(to_core_ctx(cr), pn, hdr, ct));
    if (false) {
      return res::err(e);
    }
    if (false) {
      return res::ok(al_cons(al_head(pr), from_core_tok(al_tail(pr))));
    }
    return {};
  };
  const auto ku_commit_fn = [=](qv1::Quiccryptoctx cr, qv1::Verifiedcandtoken tok) -> res::Result<qv1::Quiccryptoctx, std::string> {
    (void)(core::qso_ku_commit_port_epoch_bang(
      to_core_ctx(cr),
      qv1::verifiedcandtoken_session_id(tok),
      qv1::verifiedcandtoken_gen(tok),
      qv1::verifiedcandtoken_prev_rx_epoch(tok),
      qv1::verifiedcandtoken_next_rx_epoch(tok),
      qv1::verifiedcandtoken_next_phase(tok),
      qv1::verifiedcandtoken_trigger_pn(tok),
      qv1::verifiedcandtoken_valid(tok)
    ));
    if (false) {
      return res::err(e);
    }
    if (false) {
      return res::ok(from_core_ctx(cr2));
    }
    return {};
  };
  const auto ku_adv_tx_fn = [=](qv1::Quiccryptoctx cr) -> res::Result<qv1::Quiccryptoctx, std::string> {
    (void)(core::qso_ku_advance_tx_port_bang(to_core_ctx(cr)));
    if (false) {
      return res::err(e);
    }
    if (false) {
      return res::ok(from_core_ctx(cr2));
    }
    return {};
  };
  const auto seal_1rtt_fn = [=](qv1::Quiccryptoctx cr, int64_t pn, std::string hdr, std::string pt) -> res::Result<std::pair<qv1::Quiccryptoctx, std::string>, std::string> {
    return map_ctx_bytes(core::qso_seal_1rtt(to_core_ctx(cr), pn, hdr, pt));
  };
  const auto retry_fn = [=](std::string od, std::string rp) -> bool {
    return al_truthy(core::qso_verify_retry_tag(od, rp));
  };
  const auto hp_fn = [=](qv1::Quiccryptoctx cr, int64_t sp, std::string s16) -> res::Result<std::string, std::string> {
    return core::qso_hp_mask(to_core_ctx(cr), sp, s16);
  };
  const auto tls_fn = [=](qv1::Quiccryptoctx cr, int64_t sp, std::string in_c, qv1::Quictlspolicy pol) -> res::Result<std::pair<qv1::Quiccryptoctx, qv1::Quictlsstep>, std::string> {
    const auto q_in = to_core_ctx(cr);
    const auto is_placeholder = ((!al_truthy(qv1::quiccryptoctx_scrubbed(cr))) &&
      (al_len(qv1::quiccryptoctx_hs_state(cr)) == int64_t{0}) &&
      (!al_truthy(core::qso_slots_live_p(q_in))) &&
      (qv1::quiccryptoctx_rx_ku_epoch(cr) == int64_t{0}) &&
      (qv1::quiccryptoctx_tx_ku_epoch(cr) == int64_t{0}) &&
      (sp == qa::quic_space_initial()) &&
      (al_len(in_c) == int64_t{0}));
    const auto c_init_r = [&]() -> AlVal {
      if (al_truthy(is_placeholder)) {
        return core::qso_init_ctx(
          qv1::quiccryptoctx_session_id(cr),
          qv1::quiccryptoctx_gen(cr),
          orig_dcid,
          client_scid,
          eph_seed32
        );
      } else {
        return res::ok(q_in);
      }
    }();
    (void)(c_init_r);
    if (false) {
      return res::err(e);
    }
    if (false) {
      (void)(core::qso_tls_step(q0, sp, in_c, to_core_pol(pol), eph_seed32));
      if (false) {
        return res::err(e);
      }
      if (false) {
        return res::ok(al_cons(from_core_ctx(al_head(pr)), from_core_step(al_tail(pr))));
      }
      return {};
    }
    return {};
  };
  const auto rekey_fn = [=](qv1::Quiccryptoctx cr, std::string rscid) -> res::Result<qv1::Quiccryptoctx, std::string> {
    (void)(core::qso_rekey_initial_bang(to_core_ctx(cr), rscid));
    if (false) {
      return res::err(e);
    }
    if (false) {
      return res::ok(from_core_ctx(cr2));
    }
    return {};
  };
  const auto scrub_fn = [=](qv1::Quiccryptoctx cr) -> qv1::Quiccryptoctx {
    return from_core_ctx(core::qso_scrub_keys_bang(to_core_ctx(cr)));
  };
  return qv1::make_quiccryptoport(
    open_init_fn,
    seal_init_fn,
    open_hs_fn,
    seal_hs_fn,
    open_1rtt_cur_fn,
    open_1rtt_prev_fn,
    open_1rtt_cand_fn,
    ku_commit_fn,
    ku_adv_tx_fn,
    seal_1rtt_fn,
    retry_fn,
    hp_fn,
    tls_fn,
    rekey_fn,
    scrub_fn
  );
}

/// Build a deterministic RFC 9001 server flight bundle for zero-I/O loopback and boot self-tests.
[[nodiscard]] res::Result<core::Qsosrvflight, std::string> acr_quic_sansio_build_server_flight(std::string client_ch, std::string sni, std::string orig_dcid, std::string srv_scid, std::string retry_scid, std::string reset_tok16, std::string srv_seed32) {
  return core::qso_build_server_flight(
    client_ch,
    sni,
    orig_dcid,
    srv_scid,
    retry_scid,
    reset_tok16,
    srv_seed32
  );
}

/// Seal a server-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
[[nodiscard]] std::optional<std::string> acr_quic_sansio_srv_seal_1rtt(int64_t srv_app_sl, int64_t pn, std::string hdr, std::string pt) {
  return core::qso_srv_seal_1rtt(srv_app_sl, pn, hdr, pt);
}

/// Open a client-side 1-RTT packet using the server 96 B SecretSlot from QsoSrvFlight.
[[nodiscard]] std::optional<std::string> acr_quic_sansio_srv_open_1rtt(int64_t srv_app_sl, int64_t pn, std::string hdr, std::string ct) {
  return core::qso_srv_open_1rtt(srv_app_sl, pn, hdr, ct);
}

/// Advance server 96 B SecretSlot across one RFC 9001 Section 6 Key Update generation, wiping the old slot.
[[nodiscard]] int64_t acr_quic_sansio_srv_ku_advance_bang(int64_t srv_app_sl, bool adv_tx, bool adv_rx) {
  return core::qso_srv_ku_advance_bang(srv_app_sl, adv_tx, adv_rx);
}

}  // namespace acr_quic_sansio

