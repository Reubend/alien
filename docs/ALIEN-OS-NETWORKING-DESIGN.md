# AlienOS Networking & Proven Egress Specification (`os_net_access` + `os_net_*`)

- **Status**: approved (v31.0, maintainer-after-escalation per `docs/DESIGN-REVIEW.md`): in Round 29, Opus and Neon approved v30.0 with no CRITICAL, HIGH, or MEDIUM finding, Rounds 25 to 29 had no CRITICAL or HIGH finding, and v31.0 resolves Codex's three remaining Round 29 MEDIUM findings (M1 to M3) and every LOW finding; Section 0 maps each of them to its resolution.
- **Scope**: Capability-addressed, non-POSIX networking for AlienOS: (1) a pure decision kernel `lib/os_net_access.aln` (44 functions) mechanically extracted by `build/alien-lean` into `bench/verify/os/OsNetAccessExtracted.lean` and proved in `OsNetAccessSafety.lean`; (2) the `NetBroker`, the only code that may touch a transport, which linearizes every authorization and every transport claim against live capability, interface, and AlienFS provenance state; (3) transport backends (`native`, `native-vmm`, `host`, `browser-live`, `mock`) with an explicit per-backend guarantee table; (4) the certified per-boot network policy `AOSN1`.
- **Companion specifications**: [AlienFS & Proven Access](ALIEN-FS-PROVEN-ACCESS-DESIGN.md) (v42.0, the shared spine), [AlienOS App API & SDK](ALIEN-OS-API.md) (error registry, Tier-2 syscalls), [AlienOS Design](ALIEN-OS-DESIGN.md), [AlienOS SMP + VirtIO-Net](ALIEN-OS-SMP-NET.md) (the Typed Alien-S virtio-net foundation and its reference VMM), [Cryptography](CRYPTOGRAPHY.md) (read-only TLS 1.3 primitives). Companion designs still in review and NOT yet in this tree, cited only as prerequisites with fail-closed defaults: the HW-HAL design (timed broker `os-time-cert-ok` and its `timed` service, `LinkBackend`, `enter-dev-quarantine`, lent-buffer `fenced`/`lost` acknowledgments, an entropy source, driver and service ID range `32..47`), the boot/package design (installation policy, installed-application registry), an AlienFS amendment (export stream, guard naming, quarantine latch, single sink-16 export path), and AlienOS core additions (the Tier-2 `net-*` service calls, numeric principal binding, DMA exclusion in `dma_alloc_pinned` and `cap_derive`). Every behavior this document attributes to them is listed in Section 2.5 with the v1 behavior that applies until they land.
- **Shared spine adopted verbatim from AlienFS v42.0** (no renumbering, no reinterpretation):
  - `ACC_MAX_ID = 4503599627370495` (`2^52 - 1`, equal to `os-ctr-max` in [`lib/os_sys.aln`](../lib/os_sys.aln)); positive IDs in `1..ACC_MAX_ID`, timestamps in `0..ACC_MAX_ID`; `lease_exp = 0` means "no expiry within the current boot", `lease_exp > 0` requires `1 <= now_ms <= lease_exp` on the boot-local monotonic millisecond clock (`now_ms >= 1` after boot); JS/Wasm bridges reject `!Number.isSafeInteger(x) || x < 0 || x > ACC_MAX_ID` with `ERR_ARG`, and any value wider than that (for example AlienBrowser's 56-bit navigation token) crosses a bridge only as a decimal string, never as a JS `Number`.
  - The closed 6-bit sink ABI `SINK-LOCAL = 1`, `SINK-UI-RENDER = 2`, `SINK-IPC-LOCAL = 4`, `SINK-NET-LOOPBACK = 8`, `SINK-NET-EXTERNAL = 16`, `SINK-AI-AGENT = 32`. Networking uses only `8` and `16` (Section 3.1); v1 grants hold only `16`, because loopback (`8`) is deferred.
  - `DomainState (dom_id, gen, untrusted, hwm_cls, foreign_hwm, sinks_ceil)`, its single shared `DomainProvLock[dom_id]`, and the AlienFS typed wrappers and roots (`os-acc-check-egress` / `os-acc-egress-allowed-core`, `os-acc-hwm-next`, `os-acc-hwm-recv`, `os-acc-check-flow` / `os-acc-flow-allowed-core`, `os-acc-check-stream-chunk` / `os-acc-stream-chunk-ok`), which the broker invokes wherever AlienFS Section 1.2(4) requires.
  - The canonical domain registry `1 = kernel`, `2 = init`, `3 = files`, `4 = terminal`, `5 = alien-browser`, `6 = alien-pic`, `7 = notes-db`, `8 = pulse-feed`, `9 = counter`, `10 = net-monitor`, `11 = sec-inspector`, `12 = app-studio`, `13 = alien-ai`; trust bound once per `dom_id`.
  - Derivation limits `ACC-MAX-DERIVE-DEPTH = 8` and `ACC-MAX-DOM-SLOTS = 128`; the 5-bit depth-8 ancestor hop words; `ONESHOT` burns that clear `slot.active` without bumping `slot_epoch`, while revocation bumps `slot_epoch`.
  - The flagship picker grant: `files` mints ONE `CAP-FLAG-ONESHOT | CAP-FLAG-SCOPED-OBJ` `ObjectCap` (`cap_kind = 2`, `ops = 1`, `sinks = 16`, pinned `cid`) and `alien-pic` performs ONE `flow-export(SINK-NET-EXTERNAL)` through this broker.
- **Hard boundaries**:
  - **`CRYPTO_HITS = 0`**: zero edits to crypto-owned files (`lib/crypto*`, `lib/acr_tls*`, `lib/acr_quic*`, `lib/asn1.aln`, `lib/webauth.aln`, `lib/x509_pqc.aln`, `tools/ir_verify/xa_irv_ct*`, `bench/verify/crypto/`). Networking calls only existing exported functions of `crypto_hash`, `crypto_secret` (`csprng-bytes`, through `os_net_entropy_host`), `pem` (`pem-encode`), `acr_tls`, `acr_tls_asn1`, and `acr_net`, all read-only. Anything those APIs cannot enforce is rejected fail-closed or listed as a crypto-owned prerequisite (Section 6.3). `CRYPTO_HITS = 0` is a change-scope gate; hosted artifacts do link read-only crypto modules.
  - **Wave R0 (0 waivers)**: every `lib/**/*.aln <= 2,000` LOC, every tool `<= 3,000` LOC, every function `<= 150` LOC, init prefix `<= 1,572,864 B`; `make check-test-hygiene`, `sync-doc-links.aln --check`, 100% ASCII, zero internal identifiers.
  - **No wrap**: every authority ID, epoch, and counter in this document saturates at `ACC_MAX_ID` and never wraps; the saturation behavior is stated where it applies (slots die, interfaces stay down, the network stays quarantined until reboot, new connections fail with `ERR_LIMIT`). Protocol-local modular fields (IP IDs and virtqueue ring indices) are not authority counters and wrap as their protocols define; completion generations saturate (Section 7.1).

---

## 0. Review Resolution Map

Round 29 (against v30.0) returned Opus APPROVE, Neon APPROVE, and Codex 0/0/3 (CRITICAL/HIGH/MEDIUM). Rounds 25 to 29 had no CRITICAL or HIGH finding, so the stopping rule of the design review guide applies; the review is past round 15 and is escalated to the maintainer after Round 29. v31.0 resolves each Round 29 finding without adding features (classes per the guide):

- **FLOW preflight cannot select its AlienFS guard before the joint section (Codex M1):**
  - **Class:** core (lock order of a joint section)
  - **v31.0 resolution:** `F0`'s `FsOwnerLookup` also returns an opaque GUARD LOCATOR bound to the picker slot, its epoch, and the principal; `F1b` takes that rank-3 guard before ranks 5 to 8 and re-validates the binding before inspecting the object; a stale locator is the same opaque refusal; fixture: the picker retired between `F0` and `F1b` (Section 4.4, Appendix A.1).
- **Test ownership of native packet checks and the `T1` high-water gate (Codex M2, Opus L7):**
  - **Class:** non-core (wave plan)
  - **v31.0 resolution:** ARP, IPv4, and UDP drop rules are pure `os_net_l2l3` codec fixtures of `anet-2`; driver-backed RX and TX cases and the `T1` allocation-trap and high-water gate are mandatory from `anet-4` (Section 13.1).
- **Conflicting codes for a failed UDP rollover (Codex M3, Opus L5):**
  - **Class:** core (public result codes)
  - **v31.0 resolution:** One cause-by-cause result: elapsed budget `ERR_NET_TIMEOUT`; exhausted credit, no token, or 16 colliding draws `ERR_LIMIT`; an authority denial the broker-generated outcome; attempt 1 retired once, no attempt-2 permit; fixtures assert the exact code (Sections 4.1, 5.3).
- **Remaining LOW items (all reviewers):**
  - **Class:** non-core
  - **v31.0 resolution:** Folded in: `FsChunkCheck` named in every FLOW table and as an amendment entry point, the `next_open_not_before` word in `T1` and Appendix A.6 (an early open is `ERR_LIMIT`), `os_net_abi` permitted transitively in application closures, an admitted but undispatched read losing to an already-linearized invalidation, the staging bound with retained headers and next-hop serialization after transport retirement, and `F1a` reserving framing capacity only.

Earlier rounds: v30.0 resolved Round 28 and earlier versions Rounds 1 to 27; those resolutions remain in force except where this table replaces them.

---

## 1. Thesis, Threat Model & Proof Boundary

### 1.1 Why Capability-Addressed Networking

POSIX networking has five structural problems that AlienOS removes by construction:

1. **Ambient authority**: any POSIX process can `connect()` anywhere. AlienOS has no sockets: every outbound request, listener, and object export needs a live, kernel-held `NetCap` naming a host pattern, port range, scheme set, zone set, sink set, TLS mode, and quotas.
2. **Split resolve and connect (DNS rebinding, SSRF)**: the broker resolves, classifies EVERY answer with an extracted classifier, and dials only the exact classified literal; no hostname reaches a transport API.
3. **Redirect and credential leaks**: the broker owns redirects; cross-origin hops carry only fresh broker headers, never caller credentials or bodies, and every hop is authorized afresh.
4. **Disconnected storage and network policy**: every application-sourced byte passes ONE reservation point that checks the domain's AlienFS provenance; received bytes raise the receiver's provenance before it can observe them; AlienFS `flow-export` composes with the broker in one joint commit and per-chunk joint reservations.
5. **Footprint**: `T0` links zero networking code, the `T1` network component links zero crypto, and no profile links a module it does not use (Section 2.4).

### 1.2 Trust Model, Adversaries, Guarantees & Non-Goals

**Trusted Computing Base (all backends)**: the Layer-0 kernel; `os_access` and `os_net_access`; the `NetBroker` (`os_net_core` plus the linked backend adapter); the read-only crypto modules it calls; the Lean 4.36.0 kernel, `build/alien-lean`, and the `make verify-aliennet` gate; and the certified boot configuration (pinned `AOSP1` and `AOSN1` digests). Each backend adds:

- **`native`:**
  - **Additional TCB:** MMU; IOMMU with interrupt remapping; `nic_drv` for the confidentiality and destination of `PLAIN` bytes (Section 7.1)
  - **Role:** AlienOS owns L2 to L4 on bare metal
- **`native` kernel-linked `T1` (no IOMMU):**
  - **Additional TCB:** MMU; the kernel-linked frame driver and the board qualification of Section 7.4 (pool-only programming, interrupt ownership and drain, qualified stop)
  - **Role:** the device is in the TCB for every guarantee
- **`native-vmm`:**
  - **Additional TCB:** The reference VMM of `docs/ALIEN-OS-SMP-NET.md` and its software DMA aperture (it replaces the IOMMU), plus `nic_drv` as above
  - **Role:** KVM guests on the reference VMM
- **`host`:**
  - **Additional TCB:** The host OS kernel, its socket layer, routing table, firewall, and wall clock, and the ACR runtime
  - **Role:** AlienOS hosted as a process on a POSIX host (the `os_host` deployment style); TLS via `acr_tls`; destination confinement is literal-only unless a host egress policy is certified (Section 5.4)
- **`browser-live`:**
  - **Additional TCB:** The host browser's network stack, DNS, TLS, certificate store, and Private Network Access policy; a page that no service worker controls; the broker and the AlienFS state in the same Wasm instance and JavaScript thread (Section 8.2)
  - **Role:** `T3-Wasm` live mode
- **`mock`:**
  - **Additional TCB:** None (deterministic simulation only)
  - **Role:** Tests and the offline in-browser demo

**Adversaries**: (A1) any application domain, including compromised trusted applications and every untrusted domain; (A2) remote peers and on-path attackers, including LAN attackers that spoof ARP, DNS, or DHCP; (A3) a compromised `nic_drv` (outside the TCB for memory isolation and TLS-protected bytes); (A4) malicious response content.

**Guarantees** (each holds when the listed TCB is intact; Section 8.2 enumerates what `browser-live` provides):
- **G1 No ambient authority**: no resolution, dial, listen, accept, or export happens without a live NetCap passing the corresponding extracted root.
- **G2 Destination confinement**: for DESTINATION dials, the transport dials only a literal whose extracted classification (plus the effective-zone rules) is in the cap's `zone_mask`, under its host pattern, port range, and scheme set, on the interface, next hop, and epoch recorded at classification; on native, `ZONE-LAN` destinations are on-link (Section 5.4). On `host` this is a property of the dialed literal; it extends to the effective destination only with a certified host egress policy. Resolver transports are a separate authority: they dial only the bootstrap literals of the certified resolver row the grant names (validator `V12` limits which grants may name a resolver with a LAN bootstrap).
- **G3 Provenance-gated egress**: no application-sourced byte is enqueued unless `os-net-tx-chunk-ok` and AlienFS `os-acc-egress-allowed-core` admit it under the domain's live provenance tuple at the reservation point, and no reserved byte enters a transport unless its claim re-check passes (Section 4.1).
- **G4 Peer authentication before payload**: no application byte is sent on a TLS connection until `os-net-session-ok` admits the handshake facts for the cap's TLS mode.
- **G5 Single use**: a `ONESHOT` NetCap or picker `ObjectCap` authorizes at most one request or export; it is burned at the commit point before the first byte toward the destination. The only earlier side effect is a provenance-checked resolver query (`H-DNS` re-checks provenance) for the slot-bound exact name (`ONESHOT` caps are exact-host); that name may have been chosen at derivation time within the parent's pattern, and single use applies to the destination commit, not to resolver attempts before a commit succeeds.
- **G6 Redirect safety**: broker-followed redirects never forward caller credentials, caller headers, or bodies across origins, never restore anything stripped on an earlier hop, and are authorized afresh per hop. Redirects that an application follows itself, by issuing a new request, are that application's behavior.
- **G7 Ingress provenance before observation**: every caller-observable received byte, response header, status, and outcome that depends on peer or resolver behavior, and every redirect the broker follows, passes the AlienFS provenance merge before the caller can observe it or before the next hop is authorized. The broker's internal use of a resolver answer to choose the address it dials is not an observation by the caller; everything the caller later observes about that exchange is merged.
- **G8 Bounded revocation tail**: revocation, lease expiry, quarantine, and interface reset stop all new reservations and claims at their linearization point; only the units already claimed may still leave (Section 4.3). On native backends this is a bound on BROKER HANDOFFS; a physical wire bound additionally assumes that `nic_drv` and the device obey (a compromised driver that retains plaintext could resubmit it until its device authority is revoked), so no physical stop is attested without a confirmed device fence (Section 7.2).

**Non-goals and residual risks**: availability against peers, on-path attackers, or `nic_drv`; traffic analysis and timing or size side channels; covert timing of permitted requests; compromise of the host OS (`host`) or browser (`browser-live`); DNS privacy toward the certified resolver; certificate revocation checking (no OCSP or CRL in v1); exactly-once remote effects (v1 guarantees at-most-once local authorization plus an idempotency key); the status and timing of a FLOW response as a peer-controlled channel to the caller (labeled, Section 4.4); isolation between tabs inside AlienBrowser (an AlienBrowser property, Section 10.2); `PLAIN` traffic confidentiality against LAN attackers (it is plaintext on the wire); physical attacks; zeroization of GC-managed immutable strings (identical to AlienFS Section 1.2).

### 1.3 Proof Boundary

- **Proof obligations** (discharged by tracks `anet-1` and `anet-2`; Section 3.5 lists what the probe has already proved): theorems `N1..N16`, `N18`, and `N19` with witnesses `NW1..NW19` over the mechanically extracted functions of `lib/os_net_access.aln` (Section 3.4); `N17` proves provenance agreement with AlienFS `os-acc-egress-allowed-core` once `OsAccessExtracted.lean` is on `main`.
- **Broker invariants `K1..K18`** (enforced by the stateful wrapper in `os_net_core`, covered by adversarial transition tests, not claimed as Lean proofs of the whole runtime, mirroring AlienFS Section 1.2(1)):
  - `K1` Single egress point: application-sourced bytes reach a transport only through a TX reservation followed by its `H-TX` claim, the single irrevocable point for that unit (Section 4.1).
  - `K2` Ingress before exposure: every caller-observable received byte passes an RX reservation and the provenance merge first.
  - `K3` Burn at commit: `ONESHOT` NetCaps are burned at `S4` (or `B1` on `browser-live`), after every fallible allocation of that section; flows are never `ONESHOT`; picker `ObjectCap`s are burned at `F2`; the burn records `burned_by = (conn_id, conn_gen)` in the slot and is refused if `active = 0` or `burned_by` is already set.
  - `K4` Exact dial: transports receive only the classified literal; no hostname reaches `acr-tcp-connect-opt`, `acr-tls-connect-opts`, or the native stack.
  - `K5` No I/O under network locks: no AlienNet lock (ranks 4 to 8 and `IfcQueueLock`) is held across a wait, transport call, resolver exchange, TLS step, or storage I/O; under `IfcQueueLock` the broker makes only non-blocking ring and doorbell calls. AlienFS rank-9 locks and HW-HAL rank-10 locks follow their owners' bounded-wait rules, and no AlienNet lock is held while code waits under them (Section 4.1).
  - `K6` Epoch binding: every `ConnRecord` binds `(conn_gen, slot_id, slot_epoch, boot_id, owner_dom, owner_gen, net_epoch, ifc_id, ifc_epoch)` and dies on any mismatch.
  - `K7` Ledgers: hierarchical connection ledgers never exceed any ancestor's `max_conns`; each charge is refunded exactly once.
  - `K8` Quarantine: single finalizer, explicit guard disposition, bounded drain, the cross-subsystem latching rule, and no exit before reboot (Section 4.7).
  - `K9` Canonical chain words: built from the `NetCapTable` exactly and zero-filled beyond `depth`.
  - `K10` Session gate before payload.
  - `K11` Resolver validation and the strict all-answers rule.
  - `K12` Copy-out: no byte of a DMA buffer is parsed before it is copied into broker-private memory, and every completion is validated by generation (Section 7.1).
  - `K13` Per-hop redirect re-authorization, chain-sticky stripping, fresh cross-origin headers.
  - `K14` Continuation projection: the `cap-active` value passed to AlienFS `os-acc-egress-allowed-core` for a stream is exactly `1` iff `slot.active = 1`, or `slot.burned_by = (conn_id, conn_gen)` of this very connection and `slot_epoch` is unchanged; `os-net-tx-chunk-ok` and `os-net-rx-chunk-ok` receive the real `slot.active` together with `s-oneshot = 1` exactly in the second case. The same projection is used by every TX, RX, claim, delivery, and cancellation path.
  - `K15` TLS key consistency (every authenticated mode): the key `acr_tls` used for CertificateVerify equals the key of the parsed leaf that the SAN and pin checks use, enforced at runtime by the adapter in modes `1`, `2`, and `3` and covered by a differential test over every key kind and malformed or duplicate key fixtures (Sections 6.2, 13.1).
  - `K16` Mint paths: NetCaps are created only by boot minting from a validated `AOSN1` and by `net-derive`; no other code path creates or widens a slot, and v1 has no re-mint path (quarantine exit is reboot-only).
  - `K17` Delivery transaction: every caller-observable result that carries peer- or resolver-dependent data (received bytes, response heads, every outcome after the first resolver, peer, or object contact, including broker-generated ones, every direct result of `net-send` and `net-close` whose operation's accumulated dependency set is non-empty; a trap-level argument failure, Section 4.9, is not a result and publishes nothing) and every 3xx head the broker follows is PUBLISHED into its handle, returned, or followed by ONE transaction under `DomainProvLock[recipient]` that applies the publication predicate of its result class (Section 4.1), validates the recipient's live `(boot_id, dom_id, domain_gen)`, merges provenance (the grant's ingress classification; additionally the FLOW label for FLOW operations), and applies AlienFS's non-DMA freeze gates (non-waiting flags) when the merge requires them; a peer-derived result whose source authority is gone is discarded and replaced by a broker-generated outcome with allowlisted fields only, and a stale recipient gets nothing. Callers read only published results (Sections 4.1, 4.2, 4.5).
  - `K18` DMA exclusion: every DELIVERY-ELIGIBLE principal (defined once: a domain whose certified `net_recv_ok = 1` that may hold an endpoint grant, that is, every such domain except the admin-only `kernel`; this includes `init`, `timed`, and installed applications) never holds `dma` authority and never maps, receives, or holds device-backed memory: AlienOS core refuses `dma_alloc_pinned`, `cap_derive` of `dma` objects, and every mapping, IPC move, or reclamation that would hand device-backed memory to it; boot validation rejects any manifest that grants it `dma` authority; NetCap mint and derive refuse any domain that holds `dma` authority; and, in the REVERSE direction, no page that such a principal can still access, stage, or pin is ever exposed to a device, and a device gets only zeroed kernel-pool pages or pages after acknowledged retirement and a DEVICE-VISIBLE full-page scrub. The kernel's own device allocations are a separate kernel authority outside this rule. PERMANENTLY, for the whole lifetime of a networking boot (before and after the AlienOS core additions), every ENABLED BUS MASTER is QUALIFIED: confined by an enforced IOMMU context or aperture to its own kernel-pool, device-backed pages, or programmed only by certified kernel or TCB code under a pool-only contract; every platform transition that makes a device DMA-capable (enabling bus mastering, activating a hot-plugged device, reassigning it, or changing its IOMMU context or aperture) is a KERNEL INTERLOCK, serialized with the others, that is REFUSED for an unqualified device while bus mastering is still off and its DMA still blocked; no domain gets configuration-space or bus-master-enable authority over an unqualified device; hot-plug ports must sit behind a default-deny IOMMU context, and a platform that cannot block DMA before qualification (for example an external DMA port without one, or a bus without ACS) is not admitted for networking boots; a DMA from an unqualified device detected despite the interlock (for example an IOMMU fault from a device with no qualified context) latches BOTH the network quarantine and AlienFS's quarantine (trigger (vi) of Section 4.7). So no network delivery waits for a DMA drain (Sections 2.5, 4.5).
- **Wrapper-computed root inputs** (the trust boundary; each has a negative test family in `tests/run_aliennet_test.aln`):

- **`anc-alive`:**
  - **Computed by:** depth-8 walk of `NetCapTable` producing hop words, then `os-net-chain-alive`
  - **Rule:** Section 3.1
- **`host-match`, `host-narrow-ok`, `c-host-exact`, `host-ip` (in `resolve` and `dial`):**
  - **Computed by:** `os_net_url` canonicalizer and host-pattern matcher
  - **Rule:** Sections 5.1, 5.2
- **`path-match`:**
  - **Computed by:** exact byte equality with the grant's `flow_path`
  - **Rule:** Section 4.4
- **`same-origin`:**
  - **Computed by:** `1` iff the next URL's origin equals the ORIGINAL request origin and every earlier hop was same-origin (chain-sticky)
  - **Rule:** Section 6.4
- **`safe-method`, `has-body`:**
  - **Computed by:** request method in `{GET, HEAD}`; non-empty body
  - **Rule:** Section 6.4
- **`conn-room`, `listen-room`:**
  - **Computed by:** minimum headroom over the ledger chain
  - **Rule:** Section 4.6
- **`target-slots`, `target-net-ok`:**
  - **Computed by:** the OCCUPIED NetCap slot record count of the target generation (live, and dead ones still pinned, until reclamation; read under exclusive `NetSlotLock`, the same count the `init` reserve check uses, Section 4.6); the target's certified `net_recv_ok` (the AOSN1 row for registry IDs `1..13` and `timed`; for installed applications, the verified package registry); `kernel`, `init`, and `timed` are never derive targets (the wrapper refuses them)
  - **Rule:** Sections 4.6, 9.1
- **`needs-query`:**
  - **Computed by:** `0` for IP literals, host-map names, and cache hits (special-use names never reach the root: `S0` refuses them); otherwise `1`
  - **Rule:** Section 5.3
- **`lo-dev`:**
  - **Computed by:** certified `AOSN1` global flag `allow_loopback`, which the v1 validator requires to be `0`
  - **Rule:** Section 9.1
- **`tls-ver`, `chain-ok`, `san-ok`, `pin-ok`, `kex-hybrid`, `alpn-ok`, `resumed`:**
  - **Computed by:** backend TLS adapter (Section 6.2); `kex-policy` comes from the cap. On `host`, `chain-ok` is `1` exactly when `acr_tls` completed a CA-mode handshake AND the adapter parsed the leaf AND `key-ok` holds (`K15`, Section 6.2), and `kex-hybrid` equals `kex_policy` (offer-only enforcement; under `kex_policy = 0`, `kex-hybrid = 0` means "not attested", not "known classical"), so the corresponding `N5` clauses are discharged by the adapter tests of Section 13.1, not by the root
  - **Rule:** Section 6.1
- **`ifc-up`, `s-ifc-ep`, `live-ifc-ep`, `conn-open`, `lsn-open`, `quarantined`, `reset-op`:**
  - **Computed by:** live interface (on `host` and `browser-live`, the constant pseudo-interface `ifc_id = 0`, `ifc_epoch = 1`, `ifc_up = 1`, which no event changes); `conn-open = 1` iff the record is `CONNECTING` for `H-DIAL`, `S6`, and the publication of connect or handshake results (all on `host`), and `READY` for every TX, RX, `ESTABLISHED` emission, and application claim (Sections 4.1, 4.2); `lsn-open` unused in v1 (listeners deferred); quarantine state; `reset-op` is always `0` in v1
  - **Rule:** Sections 4.2, 4.7, 7.2
- **AlienFS `cap-active` for streams; `s-oneshot`:**
  - **Computed by:** the `K14` continuation projection
  - **Rule:** Section 4.1
- **`caller-live`, `anc-revoker`:**
  - **Computed by:** live principal check; ancestor walk for a live slot owned by the caller with `META-REVOKE`
  - **Rule:** Section 4.6

  By contrast, the RAW classification of `req-zone`, `peer-zone`, and `bind-zone` is produced by the extracted classifier from binary address bytes, so the SSRF table itself is inside the proof boundary; the native effective-zone rules of Section 5.4 (own-address and broadcast deny, LAN on-link requirement, public-to-LAN reclassification) are wrapper rules with their own negative tests, and the route that a zone is evaluated on is a wrapper-sampled fact bound by `K6`. On `browser-live` no zone is computed and no root that consumes a zone is called (Section 8.2).

### 1.4 Principals & Domain Registry

- **Persistent domains** use the AlienFS registry exactly. AOSN1 domain rows may name only registry IDs `1..13` and, once HW-HAL lands, `timed` (`33`) (validator `V6`); a row may certify a registry domain as untrusted, and only certified domains with `net_recv_ok = 1` can ever hold a NetCap.
- **AlienBrowser is one principal.** AlienOS sees ONE principal, `alien-browser` (`5`), which holds the certified NetCaps; its trusted chrome performs every network operation. AlienBrowser's tabs (`tab-0..tab-7`, `embed-0..embed-3` in its own reference manifest, `lib/browser/os_browser.aln`) have NO network access in v1: the adapter that would let the chrome fetch on a tab's behalf is deferred (Section 2.5). AlienOS makes no tab-isolation claim; every byte the chrome receives raises `alien-browser`'s own provenance tuple (Section 10.2).
- **Installed and dynamic domains**: AlienOS core does not yet define them (`docs/ALIEN-OS-API.md` uses a named, supervised domain table). The boot/package design proposes an anchored, signed package registry for installed applications (IDs `64..2^20 - 1`, a trust bit per row); the spine lead has ratified that range, and AlienNet accepts the registry as the certified spawn policy for those IDs once the boot/package design lands (Sections 2.5, 4.6). Every other future dynamic domain has `net_recv_ok = 0` by default. Until then such domains can never receive a NetCap, so no networking guarantee depends on them.
- **`nic_drv`**: a Ring-3 driver domain, `untrusted = 1`, `net_recv_ok = 0`, zero NetCaps; its `dom_id` comes from the HW-HAL driver range (`46` once that design lands); if no driver ID can be allocated, native networking stays disabled for the boot (no fallback driver); this applies to the Ring-3 platform row only, while a kernel-linked `T1` frame driver (Section 7.1 row (b)) is a KERNEL driver instance and generation, which boot admission, fault attribution, and teardown use instead.
- **`timed`** (`33`, HW-HAL's time service, once that design lands): the only HW-HAL service that may hold an AOSN1 row; its grants are limited to UDP towards certified on-link LAN NTP or Roughtime servers (validator `V11`); `target-net-ok` reads its row like a registry domain's.
- **Tier**: the `net-*` calls are Tier-2 service calls, and every application, trusted or not, reaches them only as a Tier-1 scheduler program behind the hosted application boundary (scheduler allowlist entries and a NetCap handle kind in the CapBag); both are part of the AlienOS core prerequisite (Section 2.5).
- **`NetBroker` placement**: inside the kernel TCB (`dom = 1`) on `native` and `native-vmm`; the host adapter on `host`; the trusted `KernelPort` bridge on `browser-live` and `mock`. The effectful backend driver (`os_net_virtio`, `os_net_tls_host`, or `os_net_wasm`) runs the broker loop over the pure state machines and supplies time to them; entropy comes only from the entropy modules of Section 2.3.

---

## 2. Profiles, Backends, Modules & Import Closures

### 2.1 Network Profiles

A deployment is one AlienFS profile plus one network profile.

- **`T0`:**
  - **Composes with AlienFS:** `T0`
  - **Backends:** none
  - **v1 surface:** none: zero `os_net*` modules linked; `AOSN1` is the empty policy bound at build time
  - **Static net RAM:** `0 B`
- **`T1`:**
  - **Composes with AlienFS:** `T1`, `T1-Enc`
  - **Backends:** `native`
  - **v1 surface:** Ethernet, ARP, IPv4, ICMPv4, UDP; `udp` scheme on `ZONE-LAN` only; names from the certified host map; zero crypto in the network component
  - **Static net RAM:** `<= 16,384 B` (Appendix A.6)
- **`T1-TLS`:**
  - **Composes with AlienFS:** `T1`, `T1-Enc`
  - **Backends:** `native`
  - **v1 surface:** Deferred (Section 2.5)
  - **Static net RAM:** n/a
- **`T2`:**
  - **Composes with AlienFS:** `T2`; for hosted desktops on `host`, also `T3-Wasm` or `T3-HW` storage policies
  - **Backends:** `native`, `native-vmm`, `host`
  - **v1 surface:** `native`/`native-vmm`: connected `udp` endpoints towards on-link LAN peers and DNS over UDP (native TCP, and so `http` and `tcp`, is deferred); no listeners, no loopback; until AlienOS core enforces `K18`, a boot whose manifest grants `dma` to ANY domain (for example a Ring-3 block driver using `dma_alloc_pinned`) mints zero NetCaps (Section 2.5); `host`: TCP and half-duplex TLS 1.3 clients, DoH, HTTP/1.1, no listeners
  - **Static net RAM:** configurable bounded pools
- **`T3-Wasm`:**
  - **Composes with AlienFS:** `T3-Wasm`
  - **Backends:** `browser-live`, `mock`
  - **v1 surface:** `browser-live`: HTTPS `REQUEST` through host `fetch` with reduced guarantees; `mock`: the full simulated stack, including flows
  - **Static net RAM:** per-domain working set `<= 12.3125 MiB` including a transient 4 MiB body copy (Section 8.2; responses streamed)
- **`T3-HW`:**
  - **Composes with AlienFS:** `T3-HW`
  - **Backends:** `native`
  - **v1 surface:** the `T2` native surface; because native TLS is deferred, the AlienBrowser flagship does NOT run on hardware in v1
  - **Static net RAM:** configurable bounded pools

### 2.2 Transport Backends & v1 Feature Matrix

- **IPv4 dial of a classified literal:**
  - **`native` / `native-vmm`:** yes
  - **`host`:** yes (`acr-tcp-connect-opt` and `acr-tls-connect-opts` take IPv4 literals)
  - **`browser-live`:** browser-chosen
  - **`mock`:** yes
- **IPv6 dial:**
  - **`native` / `native-vmm`:** no (deferred)
  - **`host`:** no in v1 (`acr-tls-connect-opts` dials IPv4 literals; `acr-tcp6-connect-opt` exists but IPv6 is deliberately deferred)
  - **`browser-live`:** browser-chosen
  - **`mock`:** classifier tests only
- **UDP:**
  - **`native` / `native-vmm`:** yes (connected endpoints)
  - **`host`:** no (validator `V11`)
  - **`browser-live`:** no
  - **`mock`:** yes
- **TCP:**
  - **`native` / `native-vmm`:** no (deferred, Section 2.5)
  - **`host`:** yes (`acr_net`, `acr_tls`)
  - **`browser-live`:** browser-managed
  - **`mock`:** simulated
- **TLS 1.3 client:**
  - **`native` / `native-vmm`:** no (`TlsSansIoPort`, Section 6.3)
  - **`host`:** yes (Section 6.2)
  - **`browser-live`:** host browser TLS
  - **`mock`:** simulated
- **TLS modes accepted by the validator:**
  - **`native` / `native-vmm`:** `0`
  - **`host`:** `0`, `1`, `2`, `3`
  - **`browser-live`:** `1`
  - **`mock`:** any
- **Hybrid-required KEX (`kex_policy = 1`):**
  - **`native` / `native-vmm`:** n/a
  - **`host`:** yes (offer `x25519mlkem768` only)
  - **`browser-live`:** no
  - **`mock`:** simulated
- **Resolution:**
  - **`native` / `native-vmm`:** host map (`T1`, `T2`); DNS over UDP to a certified on-link LAN resolver (every native backend except `T1`)
  - **`host`:** host map; DoH to a certified resolver
  - **`browser-live`:** host browser
  - **`mock`:** fixture DNS
- **Listeners:**
  - **`native` / `native-vmm`:** none in v1 (deferred, Section 2.5)
  - **`host`:** none in v1
  - **`browser-live`:** none
  - **`mock`:** none
- **Duplex TLS (WSS, ALNR-TLS):**
  - **`native` / `native-vmm`:** no
  - **`host`:** no in v1 (deferred, Section 2.5)
  - **`browser-live`:** no
  - **`mock`:** no
- **Flows (`net-flow-export`):**
  - **`native` / `native-vmm`:** no (requires TLS)
  - **`host`:** yes
  - **`browser-live`:** no (Section 8.2)
  - **`mock`:** yes
- **Zone enforcement on the dialed literal:**
  - **`native` / `native-vmm`:** classifier plus on-link rule
  - **`host`:** classifier; host routing residual (Section 5.4)
  - **`browser-live`:** none
  - **`mock`:** full
- **`ZONE-LOOPBACK`:**
  - **`native` / `native-vmm`:** none in v1 (deferred; validator `V9`)
  - **`host`:** not permitted
  - **`browser-live`:** no
  - **`mock`:** none
- **Entropy:**
  - **`native` / `native-vmm`:** `os_net_entropy_hal` (HW-HAL entropy source or a virtio-rng device); without it native DNS over UDP and random source ports are disabled
  - **`host`:** `os_net_entropy_host` over `csprng-bytes`, which also supplies a fresh single-use `'ephemeral-seed` for EVERY hosted TLS connection, DoH and FLOW included (Section 6.2)
  - **`browser-live`:** browser `crypto.getRandomValues` in the bridge
  - **`mock`:** fixed seeds

### 2.3 Module Inventory

`pure` modules are `--caps none` state machines or codecs (and also `--strict-types` wherever their closure allows, below); `effectful` modules perform I/O. Imports are exact; adding one requires amending this table. Alien imports are NOT transitive and cannot be re-exported, so every module imports, directly, each module whose names it uses (in particular every user of an ABI type imports `os_net_abi`). STRICTNESS is checked on the REAL recursive closures: because AlienFS's `os_access` on `main` is `os_sys`-free and `--strict-types` clean, EVERY pure AlienNet module (`os_net_access`, `os_net_url`, `os_net_abi`, `os_net_profiles`, `os_net_dns`, `os_net_l2l3`, `os_net_client`, `os_net_core_state`, `os_net_core`, `os_net_flow`, and `os_net_http1`) compiles with BOTH `--caps none` and `--strict-types`. Only the effectful adapters bind the `net-*` calls into the `os_sys` driver interface; applications never trap directly: `os_net_client` builds typed request values, and the Tier-1 scheduler's allowlist entries (Section 2.5) marshal them into `os-trap`. Effects are never stored in records: every effectful dependency of a pure transition is either a static call in the effectful loop or a typed command whose result the loop feeds back.

- **`lib/os_net_access.aln`:**
  - **Kind:** pure
  - **Role:** decision kernel (Section 3.3)
  - **Imports (exact):** none
  - **Track:** `anet-1`
- **`lib/os_net_profiles.aln`:**
  - **Kind:** pure
  - **Role:** `AOSN1` structs, encoder, decoder, validator
  - **Imports (exact):** `os_net_access`, `os_net_url`, `result`
  - **Track:** `anet-1`
- **`lib/os_net_cert.aln`:**
  - **Kind:** effectful (tool and `T2`/`T3` boot)
  - **Role:** `AOSN1` digest, `AlienOsNetCert.lean` emitter
  - **Imports (exact):** `os_net_profiles`, `os_net_access`, `crypto_hash`, `result`
  - **Track:** `anet-1`
- **`lib/os_net_url.aln`:**
  - **Kind:** pure
  - **Role:** canonical URL, host, IP literal, and path grammar; host-pattern matcher; the special-use name rule; RFC 9110 token and field-value validators shared by the validator, the HTTP adapter, the flow-head serializer, and the `browser-live` bridge (crypto-free)
  - **Imports (exact):** `result`
  - **Track:** `anet-1`
- **`lib/os_net_abi.aln`:**
  - **Kind:** pure
  - **Role:** the strict shared ABI: `NetResult`, `NetOutcome`, `NetResponseHead`, the registered error-code strings used by AlienNet (each checked with `os_sys`'s exported `os-err-known-p` by `tests/run_aliennet_l2l3_test.aln`, owned by `anet-2` like this module), the `FsExportCmd` and `FsExportResult` data, the data-only `FlowSnapshot` and `FlowPreflight`, and the typed frame commands of the link layer
  - **Imports (exact):** none
  - **Track:** `anet-2`
- **`lib/os_net_core_state.aln`:**
  - **Kind:** pure
  - **Role:** `NetBroker` data structures, constants, immutable record/map updaters, HTTP method/header/packed-head validators, and boot minting from a validated `AOSN1` policy (`--caps none --strict-types`; split from `os_net_core` to keep both files under the Wave R0 2,000-LOC cap without adding any transitive dependency)
  - **Imports (exact):** `os_net_abi`, `os_net_access`, `os_net_url`, `os_net_profiles`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_core.aln`:**
  - **Kind:** pure
  - **Role:** `NetBroker` state machine: `NetCapTable`, ledgers, `ConnRecord`s, `ResolveRecord`s, reservations, claims, checked emissions, publication transactions, quarantine, service operations (`--caps none --strict-types` since AlienFS `os_access` on `main` is now strict-clean); it emits `FsOwnerLookup`, `FsPreflight`, and `FsChunkCheck` commands as data
  - **Imports (exact):** `os_net_abi`, `os_access`, `os_net_access`, `os_net_url`, `os_net_profiles`, `os_net_core_state`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_core_ifc.aln`:**
  - **Kind:** pure
  - **Role:** `NetBroker` Phase 2A companion module: 256-entry tuple retirement table (`LIVE -> CLOSED_DRAINING -> HELD -> FREE`, Section 6.7), full Section 7.2/7.5 interface lifecycle FSM, AlienFS egress helper, and link-layer-independent IPv4 prefix & sliding rate-window helpers (`--caps none --strict-types`; `os_net_l2l3`-free so `T2 host` and `T3-Wasm` keep zero link-layer dependency)
  - **Imports (exact):** `os_net_abi`, `os_access`, `os_net_access`, `os_net_profiles`, `os_net_core_state`, `os_net_core`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_core_t1.aln`:**
  - **Kind:** pure
  - **Role:** `NetBroker` Phase 2A native `T1` synchronous UDP send transaction, deterministic port allocator, and single private RX hold (Section 6.6, Appendix A.6; `--caps none --strict-types`; linked on `T1` and `T2 native` profiles only)
  - **Imports (exact):** `os_net_abi`, `os_net_access`, `os_net_url`, `os_net_profiles`, `os_net_l2l3`, `os_net_core_state`, `os_net_core`, `os_net_core_ifc`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_core_pipe.aln`:**
  - **Kind:** pure
  - **Role:** `NetBroker` Phase 2A outbound pipeline (`S1..S9`), DNS LRU cache/rate/rollover/source tickets/route selection (Sections 5.3, 5.4), `K13` redirect stepping (Section 6.4), read-permit FSM, atomic `net-send` reservation+merge, and privileged `net-step` driver step (`--caps none --strict-types`; `os_net_l2l3`-free and `os_net_dns`/`dns`-free so `T3-Wasm` mock builds cleanly on `wasm32`)
  - **Imports (exact):** `os_net_abi`, `os_net_access`, `os_net_url`, `os_net_profiles`, `os_net_core_state`, `os_net_core`, `os_net_core_ifc`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_dns.aln`:**
  - **Kind:** pure
  - **Role:** resolver query construction, K11 response validation, and Section 5.4 classification over `dns` codecs (omits `os_net_core` so it stays `--strict-types` clean; `ResolveRecord` state, cache, and rate limits live in `os_net_core` and the loops)
  - **Imports (exact):** `os_net_abi`, `dns`, `os_net_access`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_l2l3.aln`:**
  - **Kind:** pure
  - **Role:** Ethernet, ARP, IPv4, ICMPv4, UDP over LINK FACTS and typed frame commands only (it calls no driver)
  - **Imports (exact):** `os_net_abi`, `os_net_access`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_client.aln`:**
  - **Kind:** pure
  - **Role:** application-side service-call stubs and handle types (the only network module an application may import DIRECTLY; its data-only `os_net_abi` is permitted TRANSITIVELY, and the ABI's command and result types expose no broker entry point to the application)
  - **Imports (exact):** `os_net_abi`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_flow.aln`:**
  - **Kind:** pure
  - **Role:** transport-neutral AlienFS `flow-export` PLANNER: a step machine that emits typed `FsExportCmd` commands (`FsOpen`, `FsRead`, `FsClose`, `FsLatch`; `os_net_core` emits `FsOwnerLookup`, `FsPreflight`, and `FsChunkCheck`; all defined as data in `os_net_abi`) and consumes their typed `FsExportResult` results; the idempotency key over an injected nonce; the fixed-field flow-head serializer (`--caps none --strict-types`, Sections 4.4, 6.4)
  - **Imports (exact):** `os_net_abi`, `os_net_access`, `os_net_core_state`, `os_net_core`, `os_net_url`, `crypto_hash`, `result`
  - **Track:** `anet-2`
- **`lib/os_net_http1.aln`:**
  - **Kind:** pure
  - **Role:** HTTP/1.1 client framing and the redirect driver
  - **Imports (exact):** `os_net_abi`, `http1`, `os_net_core_state`, `os_net_core`, `os_net_core_pipe`, `os_net_url`, `os_net_access`, `result`
  - **Track:** `anet-3`
- **`lib/os_net_entropy_host.aln`:**
  - **Kind:** effectful
  - **Role:** the only `host` entropy source (`csprng-bytes`), passed into pure state machines; it converts a raised CSPRNG failure into an entropy error that it returns to the operation's outcome selector, which chooses the caller-visible result (the PRE-BURN `NetErrClean(ERR_STATE)` before a first commit; on a later redirect hop, the later-hops rule of Section 4.2); every draw (nonces and TLS seeds) runs outside every lock (`K5`)
  - **Imports (exact):** `crypto_secret`, `result`
  - **Track:** `anet-3`
- **`lib/os_net_tls_host.aln`:**
  - **Kind:** effectful
  - **Role:** `host` transport adapter: TLS and TCP calls (Section 6.2)
  - **Imports (exact):** `os_net_abi`, `acr_tls`, `acr_tls_asn1`, `acr_net`, `crypto_hash`, `pem`, `os_net_entropy_host`, `result`
  - **Track:** `anet-3`
- **`lib/os_net_host_loop.aln`:**
  - **Kind:** effectful
  - **Role:** `host` broker loop: sequences `os_net_core`, `os_net_dns`, `os_net_http1`, and `os_net_flow` over the transport adapter, and runs every `FsExportCmd` that the pure `os_net_core` and `os_net_flow` transitions emit (including `FsOwnerLookup` and `FsPreflight`) through an executor FUNCTION passed to its flow-capable entry point as a direct higher-order parameter (never stored in a record), synchronously inside the joint section where the command requires it, feeding each typed result back into the pure transition; the pre-amendment root uses the entry point WITHOUT an executor, where `net-flow-export` returns `ERR_NOSYS` at `F0`
  - **Imports (exact):** `os_sys`, `os_net_abi`, `os_access` (the unamended `os-acc-check-*` wrappers), `os_net_profiles`, `os_net_url`, `os_net_core_state`, `os_net_core`, `os_net_core_ifc`, `os_net_core_pipe`, `os_net_dns`, `os_net_http1`, `os_net_flow`, `os_net_tls_host`, `os_net_entropy_host`, `os_fs_wire`, `os_fs_store`, `os_fs_core` (the AlienFS CORE runtime: `DomainProvLock`, the `DomainState` read and merge, the freeze flags, the permanent quarantine-latch hook, and the joint guards `DeliveryGate` and `SpaceCommitBarrier`, which the loop takes itself before running `FsPreflight`, `FsOpen`, `FsChunkCheck`, and `FsLatch` through the executor inside the joint section), `result`
  - **Track:** `anet-3`
- **`lib/os_net_flow_exec.aln`:**
  - **Kind:** effectful
  - **Role:** the ONLY module that calls AlienFS's amended EXPORT entry points (the owner lookup, the `os-acc-check-flow` snapshot wrapper, whose AlienFS-owned snapshot it translates into `FlowPreflight`, `fs-export-open`, `fs-export-read`, `fs-export-close`, and the per-chunk export-stream check; the quarantine latch is the permanent CORE hook of `os_fs_core`, called by every broker loop, and `FsLatch` dispatches to that same election): it provides the `FsExportCmd` executor function that the flow-capable entry point of `os_net_host_loop` receives (`FsOwnerLookup` non-waiting before admission, holding no AlienNet lock, evaluated by AlienFS under its own slot-table guard, amendment item 8; `FsPreflight`, `FsOpen`, `FsChunkCheck`, and `FsLatch` non-waiting inside the joint section; `FsRead` and `FsClose` outside every network lock); the pure modules never call it
  - **Imports (exact):** `os_net_abi`, `os_fs_wire`, `os_fs_store`, `os_fs_core`, `os_access`, `os_net_flow`, `os_net_host_loop`, `result`
  - **Track:** `anet-6`
- **`lib/os_net_virtio.aln`:**
  - **Kind:** effectful
  - **Role:** the virtio FRAME DRIVER (Section 7.1: a static driver module whose constants are `rx-prefix = 12` and `rx-span = 1,526` and whose TX and RX operations the loops call statically; the zero virtio TX header), the broker side of the Ring-3 virtio-net completion protocol, and the `T1` service loop (crypto-free on every profile); until HW-HAL lands every native board, `T1` included, links this driver
  - **Imports (exact):** `os_sys`, `os_net_abi`, `os_access`, `os_net_l2l3`, `os_net_core`, `os_fs_core`, `result`
  - **Track:** `anet-4`
- **`lib/os_net_native_loop.aln`:**
  - **Kind:** effectful
  - **Role:** `T2` and `T3-HW` native broker loop: sequences connected `udp` endpoints and DNS over UDP, calling the one frame driver linked into its image statically
  - **Imports (exact):** `os_sys`, `os_net_abi`, `os_access`, `os_net_l2l3`, `os_net_virtio` (the static frame driver; the HW-HAL `LinkBackend` swap replaces this import and the closure fixture, as Section 2.5 says for `T1`), `os_net_dns`, `os_net_entropy_hal`, `os_net_core`, `os_fs_core`, `result`
  - **Track:** `anet-4`
- **`lib/os_net_entropy_hal.aln`:**
  - **Kind:** effectful
  - **Role:** the only native entropy source (HW-HAL entropy or virtio-rng); linked on `T2` and `T3-HW` native only
  - **Imports (exact):** `os_sys`, `result` (plus the HW-HAL entropy module once it lands)
  - **Track:** `anet-4`
- **`lib/os_net_wasm_port.aln`:**
  - **Kind:** effectful
  - **Role:** shared `KernelPort` glue of both Wasm images (the syscall shim, handle marshalling, and lightweight `WasmFsState` `DomainState` + quarantine-latch projection; no transport and no RAM-disk/WAL `os_fs_store`/`os_fs_core`)
  - **Imports (exact):** `os_sys`, `os_access`, `os_net_abi`, `os_net_core_state`, `os_net_core`, `os_net_access`, `os_net_url`, `result`
  - **Track:** `anet-5`
- **`lib/os_net_wasm.aln`:**
  - **Kind:** effectful
  - **Role:** the live `fetch` adapter of `browser-live` (production only)
  - **Imports (exact):** `os_net_abi`, `os_access`, `os_net_wasm_port`, `os_net_core_state`, `os_net_core`, `os_net_access`, `os_net_url`, `result`
  - **Track:** `anet-5`
- **`lib/os_net_mock.aln`:**
  - **Kind:** effectful
  - **Role:** deterministic `mock` backend (tests and the offline demo only): owns the demo's sequencing of fixture DNS, HTTP framing, and flows, and executes `FsExportCmd` commands against a simulated store
  - **Imports (exact):** `os_net_abi`, `os_access`, `os_net_wasm_port`, `os_net_core_state`, `os_net_core`, `os_net_core_ifc`, `os_net_core_pipe`, `os_net_access`, `os_net_url`, `os_net_http1`, `os_net_flow`, `os_net_profiles`, `result`
  - **Track:** `anet-5`

`os_access` is the AlienFS module landed by `afs-1`; until it is on `main`, `os_net_core` and `os_net_flow` cannot land (Section 13).

### 2.4 Exact Import Closures per Profile

The gate `tests/run_os_net_modularity_test.aln` distinguishes three checks: (1) the NETWORK COMPONENT closure (every `os_net*` module of the profile plus its recursive imports), (2) the COMPLETE IMAGE closure (kernel plus AlienFS plus HAL or board modules), and (3) the crypto-owned change scope (`CRYPTO_HITS = 0`). For each profile root it GENERATES the full recursive manifests and compares them with checked-in fixtures (`tests/fixtures/os_net_closures/<profile>.txt`), checks the linked artifact's symbol table, runs negative fixtures that each add one forbidden import (including one that adds `crypto_secret` to the `T1` image), and rejects any effect tag in a module declared pure. The table lists direct network imports; the transitive manifests are the generated fixtures (for example `acr_tls_crypto -> x509_crypto`, `acr_tls_msg -> crypto_mlkem`, `pem -> crypto`, `crypto_secret -> result_io`). The `crypto*` ban of `T1` applies to the network component; an AlienFS `T1-Enc` image links crypto for storage by design. Production images never link `os_net_mock`; the offline demo is a separate DEMO image built from its own root. Track staging: `anet-2` checks its pure components' imports (including that no pure module imports `os_sys`); `anet-3` lands the gate with the `T2` (`host`) fixture; `anet-4`, `anet-5`, and `anet-6` append the fixtures of the roots they own, `anet-4`'s including the complete `T1` root typecheck and its negative closure fixtures (Section 13.2).

- **`T0`:**
  - **Root file:** `examples/alien_os/embedded/embedded_min.aln` (AlienFS-owned)
  - **Network closure (plus the transitive imports above):** none
  - **Forbidden (`0 B` transitive):** every `os_net*`, `dns`, `http*`, `acr_*`, `web.*`, `browser.*`, `crypto*`
- **`T1`:**
  - **Root file:** `examples/alien_os/embedded/embedded_net_udp.aln`
  - **Network closure (plus the transitive imports above):** `os_net_abi`, `os_access`, `os_net_access`, `os_net_profiles`, `os_net_url`, `os_net_core_state`, `os_net_core`, `os_net_core_ifc`, `os_net_core_t1`, `os_net_l2l3`, `os_net_virtio`, AlienFS's crypto-free `os_fs_core` (the only `T1` frame driver until HW-HAL lands and moves the `T1` service loop into a driver-neutral module with its own closure entry, Section 2.5)
  - **Forbidden (`0 B` transitive):** `os_net_tcp`, `os_net_dns`, `dns`, `os_net_http1`, `http*`, `os_net_flow`, `os_net_tls_host`, `os_net_entropy_*`, `acr_*`, `web.*`, `browser.*`, every `crypto*` (AlienFS Section 2: plain `T1` keeps zero crypto)
- **`T2` (`native`, `native-vmm`):**
  - **Root file:** `examples/alien_os/net/net_t2_native.aln`
  - **Network closure (plus the transitive imports above):** `T1` closure + `os_net_core_pipe`, `os_net_native_loop`, `os_net_dns`, `dns`, `os_net_cert`, `crypto_hash`, `os_net_entropy_hal`
  - **Forbidden (`0 B` transitive):** `os_net_http1`, `http*`, `os_net_flow`, `os_net_tls_host`, `os_net_host_loop`, `os_net_entropy_host`, `crypto_secret`, `acr_*`, `web.*`, `os_net_wasm`, `os_net_mock`, `browser.*`, UI, `touch*`, `raster*`
- **`T2` (`host`):**
  - **Root file:** `examples/alien_os/net/net_t2_host.aln`
  - **Network closure (plus the transitive imports above):** `os_net_abi`, `os_access`, `os_net_access`, `os_net_profiles`, `os_net_cert`, `crypto_hash`, `os_net_url`, `os_net_core_state`, `os_net_core`, `os_net_core_ifc`, `os_net_core_pipe`, `os_net_dns`, `dns`, `os_net_flow`, `os_net_http1`, `http1`, `os_net_tls_host`, `os_net_host_loop`, `acr_tls`, `acr_tls_asn1`, `acr_net`, `pem`, `os_net_entropy_host`, `crypto_secret` plus AlienFS's `os_fs_core` (its core runtime, already in the image: `DomainState`, `DomainProvLock`, `DeliveryGate`, and the freeze flags, in BOTH roots); this is the PRE-AMENDMENT root, with no `os_net_flow_exec` and no call of an amended AlienFS entry point; the FLOW-capable root `examples/alien_os/net/net_t2_host_flow.aln` of track `anet-6` adds `os_net_flow_exec` with its own closure fixture; built with the ACR runtime enabled, because `acr_net` fails closed without it, and the modularity and integration gates build and run exactly that configuration
  - **Forbidden (`0 B` transitive):** `os_net_l2l3`, `os_net_core_t1`, `os_net_tcp`, `os_net_virtio`, `os_net_native_loop`, `os_net_entropy_hal`, `os_net_wasm`, `os_net_mock`, `web.*`, `browser.*`, UI, `touch*`, `raster*`
- **`T3-Wasm` (production):**
  - **Root file:** `examples/alien_os/net_wasm.aln`
  - **Network closure (plus the transitive imports above):** `os_net_abi`, `os_access`, `os_net_access`, `os_net_profiles`, `os_net_url`, `os_net_core_state`, `os_net_core`, `os_net_wasm_port`, `os_net_wasm`, `os_sys`, `result`, `str` (carries the exact AlienFS `DomainState` + quarantine-latch projection via `WasmFsState` without RAM-disk/WAL `os_fs_store`/`os_fs_core`)
  - **Forbidden (`0 B` transitive):** `os_net_mock`, `os_net_dns`, `dns`, `os_net_flow`, `os_net_http1`, `http*`, `os_net_l2l3`, `os_net_core_t1`, `os_net_virtio`, `os_net_tls_host`, `os_net_entropy_*`, `acr_*`, `web.*`, `os_fs_store`, `os_fs_core`, `os_fs_log`, `os_fs_wire`
- **`T3-Wasm` (demo and tests):**
  - **Root file:** `examples/alien_os/net_wasm_mock.aln`
  - **Network closure (plus the transitive imports above):** `os_net_abi`, `os_access`, `os_net_access`, `os_net_profiles`, `crypto_hash`, `os_net_url`, `os_net_core_state`, `os_net_core`, `os_net_core_ifc`, `os_net_core_pipe`, `os_net_wasm_port`, `os_net_mock`, `os_net_flow`, `os_net_http1`, `http1`, `http1_lex`, `os_sys`, `result`, `str`: the two roots share the common core and `KernelPort` glue, and select DISJOINT transport adapters (`os_net_wasm` versus `os_net_mock`)
  - **Forbidden (`0 B` transitive):** `os_net_wasm`, `os_net_dns`, `dns`, `os_net_l2l3`, `os_net_core_t1`, `os_net_virtio`, `os_net_tls_host`, `os_net_entropy_*`, `acr_*`, `web.*`, `os_fs_store`, `os_fs_core`, `os_fs_log`, `os_fs_wire`
- **`T3-HW`:**
  - **Root file:** kernel: `T2` (`native`) root
  - **Network closure (plus the transitive imports above):** kernel as `T2` (`native`); applications link `os_net_client` only
  - **Forbidden (`0 B` transitive):** kernel: `browser.*`, `os_net_wasm`, `os_net_mock`, `os_net_tls_host`, `acr_*`; applications: `os_net_core` and every kernel-side `os_net*`
- **AlienBrowser chrome application (`host`, `mock`, `browser-live`):**
  - **Root file:** `examples/alien_os/net/alien_browser_chrome.aln` (owned by `anet-5`; it strips broker-owned headers such as `Accept-Encoding` from `browser.net`'s fetch plans before calling `net-request`)
  - **Network closure (plus the transitive imports above):** AlienBrowser's own PURE modules (`browser.*`) plus `os_net_client` (and, transitively, the data-only `os_net_abi`), recorded as a generated fixture; the whole linked closure compiles under `--caps none` (Section 2.5)
  - **Forbidden (`0 B` transitive):** `os_net_core` and every kernel-side `os_net*`, every `acr_*` module, `crypto_secret`, `browser.net_live`, and every effectful `browser.*` module

### 2.5 Deferred Items & Companion Prerequisites

- **Native TLS (`T2`/`T3-HW` native, `T1-TLS`):**
  - **Prerequisite:** Crypto-owned `TlsSansIoPort` (Section 6.3) and the HW-HAL timed broker
  - **v1 behavior until then:** validator accepts only `tls_mode = 0` on native
- **`T1-TLS`:**
  - **Prerequisite:** `TlsSansIoPort` with a static pre-allocated envelope (no allocation after init, hard `max_handshake_msg`, one 16,640 B RX record buffer), host map only, identity-only HTTP, qualified by an allocation-trap build
  - **v1 behavior until then:** profile `2` rejected
- **HW-HAL `LinkBackend` (as a static frame-driver module with `rx-prefix = 0` and `rx-span = 1,514`, Section 7.1), watchdog, `enter-dev-quarantine`, driver ID range:**
  - **Prerequisite:** HW-HAL design landing (which also moves the `T1` service loop out of `os_net_virtio` into a driver-neutral module, so a HAL `T1` board links no virtio code)
  - **v1 behavior until then:** every native board, `T1` included, links the virtio frame driver; `os_net_virtio` performs the Section 7.2 steps itself; `nic_drv` gets an ID from the driver range or native networking stays disabled (a kernel-linked `T1` frame driver, Section 7.1 row (b), needs no driver ID)
- **AlienFS export stream, guard naming, quarantine latch and single latch election with durable obligations, single sink-16 egress path, picker lease sizing, reservation-unit egress, and the preflight label (Sections 4.4, 4.7):**
  - **Prerequisite:** AlienFS amendment in `afs-2`
  - **v1 behavior until then:** `net-flow-export` returns `ERR_NOSYS`; in addition, networking is enabled on a boot only if AlienFS reports EVERY network handoff of its own disabled: its direct and deferred `flow-export` toward `SINK-NET-EXTERNAL` AND its remote sync (`os_fs_sync` under a `SyncCap`: no sync listener, no outbound manifest, Merkle-node, or blob export, and no remote `SyncCap` honored) (afs-2 item 5, or an AlienFS boot flag that refuses them before `afs-2`, and, PERMANENTLY on every networking image before and after the amendment, AlienFS's core runtime must provide a non-waiting quarantine-latch hook for trigger (vi) of Section 4.7, independent of FLOW and crypto, sharing ONE election with AlienFS's own quarantine entry paths, with AlienFS finalizing its side; the amendment's `fs-quarantine-latch` is that same hook; without it, zero NetCaps are minted); otherwise zero NetCaps are minted; before the amendment, no AlienNet image links `os_net_flow_exec`, so nothing calls an amended AlienFS entry point at build or run time
- **AlienBrowser tab adapter (the chrome fetching on behalf of a tab under `TabPolicy`):**
  - **Prerequisite:** a separate AlienBrowser amendment that binds tickets to dispatch and delivery and runs the full `TabPolicy` gate per hop
  - **v1 behavior until then:** tabs have no network access; only `alien-browser`'s chrome requests run
- **Listeners and `ZONE-LOOPBACK`:**
  - **Prerequisite:** a separate amendment with a listener claim model, half-open lifetimes, a loopback interface identity, and inbound effective classification
  - **v1 behavior until then:** validator rejects LISTEN grants, `zone_mask` bit `1`, and `allow_loopback = 1`; the listen and accept roots stay proved but unused
- **Native interface re-initialization and `net-resume`:**
  - **Prerequisite:** HW-HAL lent-buffer acknowledgments (`fenced`/`lost`) with drain-qualified invalidation
  - **v1 behavior until then:** an interface fault or quiesce is terminal for the boot; on the reference VMM always
- **`timed` AOSN1 rows (`dom 33`):**
  - **Prerequisite:** HW-HAL design landing
  - **v1 behavior until then:** no `timed` rows; public time sources (Roughtime or NTS to public servers) additionally need a separate amendment, because `PLAIN` never reaches `ZONE-PUBLIC` (`N6`) and native TLS is deferred
- **Tier-2 `net-*` service calls in `os_sys` and the driver interface (including the `net-step` driver operation of the pure reference model), Tier-1 exposure (scheduler allowlist entries and a NetCap handle kind), and the binding of each principal's registry name to its numeric `dom_id`:**
  - **Prerequisite:** AlienOS core addition (`docs/ALIEN-OS-API.md` Sections 3.4, 3.5, 4.1, 5.2); the HOSTED application boundary is that document's Tier-1 scheduler (its Section 1.3): EVERY application, trusted or not (including the AlienBrowser chrome), runs only as a scheduler program whose whole continuation graph is BOUND to ONE `(boot_id, dom_id, domain_gen)` (a launch binding it to more than one principal is rejected, and a cross-principal `switch-role` is refused before it changes any state, in every application run of a network-enabled hosted image) that returns requests and continuations and never holds kernel or broker state, reaches `net-*` only through the allowlist and its registered NetCap handles, and whose module closure, compiled from the APPLICATION'S OWN ROOT separately from the image, passes `--caps none` (no effect tag anywhere, so no `!net`, `!exec`, or `!fs` builtin such as `node-connect` or `sys-exec` is reachable even from a zero-import module or a continuation), checked by the modularity gate together with the import closure and with a check that the image links nothing else into the application's namespace (no linkage to `acr_*`, `crypto_*`, the broker, or any `os_net_*` module except `os_net_client`'s request constructors and, transitively, the data-only `os_net_abi`); ONE authoritative, non-rollback boundary holds the broker, AlienFS's `DomainState` provenance and freeze flags, and principal-generation retirement: an application fault or an effect-log rollback of the scheduler never rolls any of them back, and instead RETIRES that run's domain generation (domain death, the Section 4.1 invalidator table), so none of its results stays accessible and no later reservation or IPC check runs under it
  - **v1 behavior until then:** `os_net_client` is test-only; applications cannot reach the broker; the `os_service` JSON envelope (Section 10 of that document) is NOT used for networking, so a deployment whose only kernel boundary is `os_service` has no networking; code that runs any other way (for example as a Tier-2 caller, which that document trusts) is not an application and gets networking only as a certified trusted service; until that artifact gate and the non-rollback boundary are qualified, no APPLICATION gets hosted networking (only certified services such as `init`'s update row)
- **DMA exclusion (`K18`): a device-backed designation on backing pages that covers every frame ever exposed to a device (the kernel device allocator's frames, legacy `dma_alloc_pinned` frames, and every later device mapping or loan), with refusals in BOTH directions (a delivery-eligible principal never acquires a device-backed page, and no page still mapped, staged, or pinned by such a principal is ever exposed to a device, while a page is exposed only from the zeroed kernel device pool or after an acknowledged retirement AND a full-page scrub); refusals in `dma_alloc_pinned`, in `cap_derive` of `dma` objects, and in every mapping, IPC move (direct or staged reserve, commit, and receive), and reclamation that would hand device-backed memory to a delivery-eligible principal (`K18`); a cross-policy boot check of the AlienOS manifest:**
  - **Prerequisite:** AlienOS core addition (the same kernel items HW-HAL lists as its D4i freeze refusals)
  - **v1 behavior until then:** the broker mints NetCaps only on boots whose manifest grants `dma` authority to NO domain at all, not even `nic_drv` (whose every frame comes from the kernel device pool, as HW-HAL v1.6 Section 7.8 also specifies, so no legacy `ipc-dma-alloc` frame exists; the kernel's OWN non-delegable device-mapping authority, for example HW-HAL's kernel-held `dom_id = 1` NIC mapping-authority row that is never in any domain's inventory, is not `dma` authority of a domain), connects `nic_drv`'s IPC only to the broker, and allocates every NIC buffer from that kernel pool, which is neither mappable nor transferable by any application; in addition, the PERMANENT bus-master rule and interlock of `K18` (Section 1.3) apply already in this interim: an unqualified device stays disabled (bus mastering off, with no domain holding configuration-space or bus-master-enable authority over it) or the boot mints zero endpoint grants; mint and derive refuse any domain holding `dma` authority
- **AlienFS's IPC egress gate (`os-acc-check-egress` with `SINK-IPC-LOCAL` at send) and ingress merge (`os-acc-hwm-recv` at receive), and the legacy `os_vfs` ramfs freeze, enforced in EVERY direct and staged IPC path and every other cross-domain channel that can carry received bytes (including the `SINK-AI-AGENT` prompt path, and the desktop shell's channels once they exist), with the sender's label captured immutably at the irrevocable reservation (or revalidated at commit) and merged before the receiver gains access (`lib/os_ref_ipc.aln` today checks neither):**
  - **Prerequisite:** AlienOS core and AlienFS cross-subsystem wiring
  - **v1 behavior until then:** BOOT PREREQUISITE: without it, no endpoint grant is minted at all, because a domain could otherwise relay a sink-restricted network response to a second domain whose own NetCap admits egress
- **STATIC exclusion of cross-domain aliases: a delivery-eligible principal (Section 1.3, `K18`) shares NO backing page with another domain, in either direction, except kernel-certified IMMUTABLE backing (code and read-only data that the loader placed and that no domain has ever been able to write); AlienOS core refuses every map, transfer, and permission change that would create any other cross-domain alias involving such a principal (for example through the shared-frame capabilities of `docs/ALIEN-OS-SMP-NET.md` Section 4), so data crosses domains only through the mediated IPC paths of the row above (a moved or downgraded alias counts as retired only after an ACKNOWLEDGED TLB shootdown, so a stale writable TLB entry is still an alias); mint and derive refuse a target that holds such an alias:**
  - **Prerequisite:** AlienOS core
  - **v1 behavior until then:** BOOT PREREQUISITE: without it, no endpoint grant is minted (a merge cannot mediate an alias: a non-waiting flag cannot revoke a cached writable mapping, a page's earlier contents carry their writer's label, and a reader's provenance would never be merged)
- **Trap-layer exclusivity checks for `net-*` buffers: a `T1` `net-send` payload, and EVERY result destination (bytes, heads, outcomes) on every backend, must be recipient-private memory that is neither device-backed nor readable through a foreign alias, pinned for the call (on a multi-core `T1` board, the payload's write-freeze is acknowledged before step 0 of the send table):**
  - **Prerequisite:** AlienOS core trap layer
  - **v1 behavior until then:** a call whose buffer cannot be established as exclusive fails with `ERR_ARG` before it consumes anything; a multi-core `T1` board without the acknowledged freeze has no networking
- **Installed-application registry (boot/package design: IDs `64..2^20 - 1`, trust bit per row, `net_recv_ok = 1` iff the recomputed AlienNet grants are non-empty):**
  - **Prerequisite:** the boot/package design landing (the ID range is ratified by the spine lead)
  - **v1 behavior until then:** installed applications hold no NetCap
- **Other dynamic domains:**
  - **Prerequisite:** AlienOS core
  - **v1 behavior until then:** none; when added, `net_recv_ok = 0` by default and only an explicitly certified spawn policy may set `1`
- **Quarantine exit without reboot (`net-admin-reset`):**
  - **Prerequisite:** a separate amendment with a fenced reset protocol and 3-way review
  - **v1 behavior until then:** network quarantine is terminal until reboot; `net-admin-reset` returns `ERR_NOSYS`
- **Duplex TLS (WSS, ALNR-TLS):**
  - **Prerequisite:** a duplex adapter contract (lane retirement, KeyUpdate dispatch, terminal close propagation) and 3-way review
  - **v1 behavior until then:** validator rejects scheme bits `2` and `4`; `os_net_ws` and `os_net_alnr` are not built
- **IPv6 data path:**
  - **Prerequisite:** ACR IPv6 connect (ACR-owned) and a native NDP/ICMPv6 rule set
  - **v1 behavior until then:** IPv6 literals and AAAA records are classified but never dialed (`ERR_NOSYS`); no AAAA queries
- **DHCP, raw-IP links (UART-SLIP):**
  - **Prerequisite:** separate amendment
  - **v1 behavior until then:** static certified interface table only; Ethernet II only
- **Native entropy source behind `os_net_entropy_hal` (HW-HAL entropy, CPU RDSEED, or virtio-rng):**
  - **Prerequisite:** platform support
  - **v1 behavior until then:** without it the broker refuses native DNS over UDP (`ERR_NOSYS`); `udp` endpoints use deterministic ports (Section 6.6)
- **Native TCP (and so the native `http` and `tcp` schemes):**
  - **Prerequisite:** a separate amendment with a native TCP claim, emission, close, and `TIME-WAIT` model and 3-way review
  - **v1 behavior until then:** validator `V11` admits only `scheme_mask = 32` on native backends; `host` keeps TCP through `acr_net`; the boot/package design defers native update fetch accordingly (its v1.10: one update row, on `host` only; `T3-Wasm` has no update pipeline in v1)
- **Mediated shared mappings involving delivery-eligible principals:**
  - **Prerequisite:** a separate amendment that enforces the sender's full egress predicate and merges the reader's provenance before access
  - **v1 behavior until then:** statically excluded (the boot prerequisite above)
- **NetCaps for installed applications (`init`'s `META-GRANT` ceiling rows, derivation to installed-application generations, the installed-application registry as certified spawn policy):**
  - **Prerequisite:** the boot/package design's post-v1 install amendment
  - **v1 behavior until then:** installed applications hold no NetCaps; in v1 `init` holds ZERO AlienNet rows unless the hosted update service is enabled, and then exactly ONE, the certified `update` row of Section 4.6
- **More than one native interface (distinct certified driver identities per interface):**
  - **Prerequisite:** a separate amendment that binds each interface to its own driver principal and fences every interface of a retiring driver generation
  - **v1 behavior until then:** validator `V11` admits exactly ONE interface on every native backend, driven by the single `nic_drv` generation (or, on a kernel-linked `T1` board, by the kernel driver instance)
- **Cross-principal derivation (installing a child NetCap in another principal's slot table):**
  - **Prerequisite:** an amendment that gates it on the grantor's `SINK-IPC-LOCAL` egress check and merges the grantor's label into the recipient before the child is usable
  - **v1 behavior until then:** `net-derive` accepts only `target_dom` equal to the caller; any other target fails with `ERR_NOSYS` before any state change
- **HTTP/2, HTTP/3 and QUIC, content decoding, pooling, coalescing, Alt-Svc, proxies, TLS resumption and 0-RTT, IP fragment reassembly, IPv6 extension headers, OCSP and CRL, hosted listeners:**
  - **Prerequisite:** separate design amendment and 3-way review
  - **v1 behavior until then:** not available

---

## 3. Proven Networking: `lib/os_net_access.aln`

### 3.1 Encodings

- **Zones** (classification of one address): `0 = ZONE-DENY`, `1 = ZONE-LOOPBACK` (reserved in v1: no grant may hold it), `2 = ZONE-LAN`, `3 = ZONE-PUBLIC`. **Zone mask** (`zone_mask` in `0..7`): `1 = LOOPBACK`, `2 = LAN`, `4 = PUBLIC`. **Zone sink** (`os-net-zone-sink`): `LOOPBACK -> 8`, `LAN -> 16`, `PUBLIC -> 16`, `DENY -> 0`. LAN egress is `SINK-NET-EXTERNAL` because it leaves the device, so class-2 owner data (AlienFS: loopback allowed, `16` never) can never reach the LAN.
- **NetCap sink mask**: a non-empty subset of `{8, 16}` (`os-net-sinks-shape-p`); v1 grants have exactly `16` (validator `V9`).
- **Cap kinds**: `0 = NET-ENDPOINT`, `1 = NET-LISTEN`, `2 = NET-ADMIN`.
- **Operations** (`op_mask`, single-bit requests): `1 = NET-OP-REQUEST` (outbound exchange carrying application bytes), `2 = NET-OP-FLOW` (broker-framed export of exactly one AlienFS object), `4 = NET-OP-LISTEN`, `8 = NET-OP-ACCEPT`, `16 = NET-OP-ADMIN`. Legal masks (`os-net-ops-shape-p`): ENDPOINT `{1, 2, 3}`, LISTEN `{4, 12}`, ADMIN `{16}`.
- **Schemes** (`scheme_mask` in `1..63`, single-bit requests): TLS schemes `1 = HTTPS`, `2 = WSS`, `4 = ALNR-TLS`; `PLAIN` schemes `8 = HTTP`, `16 = TCP`, `32 = UDP`. A cap's schemes are all TLS or all `PLAIN` (`os-net-cap-scheme-tls-p`), so `PLAIN` transports attenuate independently. Bits `2` and `4` are reserved in v1: the validator rejects them (duplex TLS is deferred), so no v1 cap holds them.
- **TLS modes** (`tls_mode`): `0 = NONE` (`PLAIN` schemes only), `1 = CA` (certified CA bundle plus SAN-only identity), `2 = CA-PIN` (mode 1 plus a key pin from the grant's pin set), `3 = PIN` (key pin only, no CA path, no validity window). Modes `1` and `2` require a DNS-name host (`host-ip = 0`).
- **KEX policy** (`kex_policy`): `0 = hybrid preferred` (offer `x25519mlkem768` and `x25519`), `1 = hybrid required` (offer only `x25519mlkem768`); `PLAIN` caps have `kex_policy = 0`.
- **Flags** (`flags` in `0..7`, AlienFS bit positions): `1 = CAP-FLAG-ONESHOT`, `2 = reserved` (MUST be `0`), `4 = CAP-FLAG-UNTRUSTED` (mandatory and sticky for untrusted holders).
- **Meta rights** (`meta_mask` in `0..3`): `1 = META-GRANT`, `2 = META-REVOKE`.
- **Ingress classification** (per grant, certified): `ingress_cls` in `0..3` and `ingress_sinks` in `0..63` (Section 4.5). Peers never assert labels.
- **Ancestor hop words** (identical to AlienFS): bit0 present, bit1 active, bit2 slot-epoch match, bit3 owner-generation match, bit4 lease ok; canonical words are exactly `31` for hops `i < depth` and exactly `0` for `i >= depth`.

### 3.2 Kernel State

- **`NetCapRecord`** (Appendix A.1): slot identity and ancestry, `boot_id`, `owner_dom`, `owner_gen`, `grantor_dom`, `net_epoch`, `slot_epoch`, kind, masks, TLS fields, host pattern, ports, quotas, ingress classification, flow binding, `lease_exp`, `active`, ledger counters, listener binding, `burned_by` (the `(conn_id, conn_gen)` that burned a `ONESHOT` slot), and a reference count. Slot IDs are never reused within a boot; a dead slot's storage is reclaimed when its reference count reaches zero (Section 4.6).
- **Live state**: `live_boot`; `net_epoch` (constant for the boot in v1, because quarantine exit is reboot-only); per interface `ifc_epoch[ifc]` (bumped by every reset or link change; v1 has no configuration reload, Section 9.4), `ifc_up[ifc]`, per-queue retirement flags; the network quarantine state (`NORMAL`, `PENDING`, `LATCHED`; Section 4.7) with `net_quarantine_pending` and `net_quarantined`; bounded pools (Section 4.6, Appendix A.6); AlienFS `DomainState`.
- **`ConnRecord`** (Appendix A.1): `conn_id` and `conn_gen`, the `K6` tuple, the route `(next_hop, src_addr)` and transport instance, operation mode (`REQUEST` or `FLOW`), the classified literal, zone, sink, SNI, scheme, payload and framing counters and limits, ancestry, ingress classification, the `oneshot` continuation bit, the optional flow binding, the idempotency key, milestone, the I/O tokens, and the idempotent `refunded` bit.
- **`ResolveRecord`** (Appendix A.1): one per in-flight resolution: the requesting principal, `(slot_id, slot_epoch)`, the immutable question, the resolver row, the route and `ifc_epoch` (native), its own barrier, its state, its transport (a DoH connection pinned for the whole record, or a DNS-over-UDP tuple pinned per ATTEMPT), and its deadlines.
- **Listener records** are reserved for the deferred listener amendment; v1 creates none.

### 3.3 Normative Reference Source

The following is the complete normative definition of `lib/os_net_access.aln`. Track `anet-1` lands it byte-identical (comments may be extended). Verified in the repository (track `anet-1`): `alien --expand-macros` then `alien-lean --roots` extracts all 44 functions into `bench/verify/os/OsNetAccessExtracted.lean` (`pure_ok=t`; 320 lines importing the shared `AlienPrelude`, or 2,373 lines in the standalone form that inlines it), the result elaborates under Lean 4.36.0 with `-DwarningAsError=true`, `alien-fmt --check` passes, and native execution reproduces Appendix A.4 and A.8.

```lisp
;;; lib/os_net_access.aln -- AlienOS Proven Networking decision kernel.
;;; Pure (--caps none --strict-types), zero imports, fx* scalar arithmetic only, so build/alien-lean
;;; extracts every function into bench/verify/os/OsNetAccessExtracted.lean.
;;; Specification: docs/ALIEN-OS-NETWORKING-DESIGN.md section 3.

(module os_net_access
  (export os-net-valid-id-p os-net-valid-ts-p os-net-flag-p os-net-mask-p os-net-bit-p
          os-net-lease-ok os-net-chain-alive os-net-v4-deny-p os-net-v4-lan-p os-net-zone-v4
          os-net-v6-zero80-p os-net-v6-gua-deny-p os-net-v6-imds-p os-net-zone-v6 os-net-zone-sink os-net-zone-bit
          os-net-prov-ok os-net-zone-ok os-net-ops-shape-p os-net-sinks-shape-p os-net-cap-scheme-tls-p
          os-net-scheme-tls-ok os-net-port-ok os-net-cap-live-nq-p os-net-cap-live-p
          os-net-resolve-allowed-core os-net-dial-allowed-core os-net-session-ok
          os-net-stream-live-p os-net-chunk-admit os-net-tx-chunk-ok os-net-rx-chunk-ok
          os-net-listen-allowed-core os-net-accept-allowed-core os-net-flow-pair-ok os-net-flow-allowed-core
          os-net-redirect-step os-net-derive-allowed-core os-net-revoke-allowed-core os-net-quota-admit
          os-net-admin-allowed-core)

  (def os-net-valid-id-p ((x i64)) -> bool
    (and (fx>= x 1) (fx<= x 4503599627370495)))

  (def os-net-valid-ts-p ((x i64)) -> bool
    (and (fx>= x 0) (fx<= x 4503599627370495)))

  (def os-net-flag-p ((x i64)) -> bool
    (or (fx= x 0) (fx= x 1)))

  (def os-net-mask-p ((x i64) (m i64)) -> bool
    (and (fx>= x 0) (fx<= x m)))

  (def os-net-bit-p ((x i64) (m i64)) -> bool
    (and (fx>= x 1) (fx<= x m) (fx= (fxand x (fx- x 1)) 0)))

  (def os-net-lease-ok ((now-ms i64) (lease-exp i64)) -> bool
    (and (os-net-valid-ts-p now-ms) (os-net-valid-ts-p lease-exp)
         (or (fx= lease-exp 0) (and (fx>= now-ms 1) (fx<= now-ms lease-exp)))))

  (def os-net-hop-ok ((i i64) (depth i64) (h i64)) -> bool
    (if (fx< i depth) (fx= h 31) (fx= h 0)))

  (def os-net-chain-alive ((depth i64) (h0 i64) (h1 i64) (h2 i64) (h3 i64)
                           (h4 i64) (h5 i64) (h6 i64) (h7 i64)) -> bool
    (and (fx>= depth 0) (fx<= depth 8)
         (os-net-hop-ok 0 depth h0) (os-net-hop-ok 1 depth h1) (os-net-hop-ok 2 depth h2)
         (os-net-hop-ok 3 depth h3) (os-net-hop-ok 4 depth h4) (os-net-hop-ok 5 depth h5)
         (os-net-hop-ok 6 depth h6) (os-net-hop-ok 7 depth h7)))

  (def os-net-octet-p ((x i64)) -> bool
    (and (fx>= x 0) (fx<= x 255)))

  ;; IANA IPv4 special-purpose blocks that are never dialable (RFC 6890 + RFC 8190 + cloud metadata).
  (def os-net-v4-deny-p ((a i64) (b i64) (c i64) (d i64)) -> bool
    (or (fx= a 0)
        (and (fx= a 100) (fx= b 100) (fx= c 100) (fx= d 200))
        (and (fx= a 168) (fx= b 63) (fx= c 129) (fx= d 16))
        (and (fx= a 169) (fx= b 254))
        (and (fx= a 192) (fx= b 0) (fx= c 0))
        (and (fx= a 192) (fx= b 0) (fx= c 2))
        (and (fx= a 192) (fx= b 31) (fx= c 196))
        (and (fx= a 192) (fx= b 52) (fx= c 193))
        (and (fx= a 192) (fx= b 88) (fx= c 99))
        (and (fx= a 192) (fx= b 175) (fx= c 48))
        (and (fx= a 198) (fx>= b 18) (fx<= b 19))
        (and (fx= a 198) (fx= b 51) (fx= c 100))
        (and (fx= a 203) (fx= b 0) (fx= c 113))
        (fx>= a 224)))

  ;; Private-use blocks reachable only through ZONE-LAN grants (RFC 1918 + RFC 6598).
  (def os-net-v4-lan-p ((a i64) (b i64)) -> bool
    (or (fx= a 10)
        (and (fx= a 100) (fx>= b 64) (fx<= b 127))
        (and (fx= a 172) (fx>= b 16) (fx<= b 31))
        (and (fx= a 192) (fx= b 168))))

  (def os-net-zone-v4 ((a i64) (b i64) (c i64) (d i64)) -> i64
    (cond
      ((not (and (os-net-octet-p a) (os-net-octet-p b) (os-net-octet-p c) (os-net-octet-p d))) 0)
      ((os-net-v4-deny-p a b c d) 0)
      ((fx= a 127) 1)
      ((os-net-v4-lan-p a b) 2)
      (t 3)))

  (def os-net-hextet-p ((x i64)) -> bool
    (and (fx>= x 0) (fx<= x 65535)))

  ;; True iff hextets h0..h4 are all zero (prefix of ::/96, ::ffff:0:0/96).
  (def os-net-v6-zero80-p ((h0 i64) (h1 i64) (h2 i64) (h3 i64) (h4 i64)) -> bool
    (and (fx= h0 0) (fx= h1 0) (fx= h2 0) (fx= h3 0) (fx= h4 0)))

  ;; Special-purpose blocks inside 2000::/3 that are never dialable: 2001::/23 (IETF protocol
  ;; assignments incl. Teredo 2001::/32, benchmarking, ORCHID), 2001:db8::/32, 2002::/16 (6to4), 3fff::/20.
  (def os-net-v6-gua-deny-p ((h0 i64) (h1 i64)) -> bool
    (or (and (fx= h0 8193) (fx< h1 512))
        (and (fx= h0 8193) (fx= h1 3512))
        (fx= h0 8194)
        (and (fx= h0 16383) (fx< h1 4096))))

  ;; Cloud instance-metadata endpoints that sit inside ULA space: fd00:ec2::254 and fd20:ce::254.
  (def os-net-v6-imds-p ((h0 i64) (h1 i64) (h2 i64) (h3 i64) (h4 i64) (h5 i64) (h6 i64) (h7 i64)) -> bool
    (and (or (and (fx= h0 64768) (fx= h1 3778)) (and (fx= h0 64800) (fx= h1 206)))
         (fx= h2 0) (fx= h3 0) (fx= h4 0) (fx= h5 0) (fx= h6 0) (fx= h7 596)))

  (def os-net-zone-v6 ((h0 i64) (h1 i64) (h2 i64) (h3 i64) (h4 i64) (h5 i64) (h6 i64) (h7 i64)) -> i64
    (cond
      ((not (and (os-net-hextet-p h0) (os-net-hextet-p h1) (os-net-hextet-p h2) (os-net-hextet-p h3)
                 (os-net-hextet-p h4) (os-net-hextet-p h5) (os-net-hextet-p h6) (os-net-hextet-p h7))) 0)
      ((and (os-net-v6-zero80-p h0 h1 h2 h3 h4) (fx= h5 0)) (if (and (fx= h6 0) (fx= h7 1)) 1 0))
      ((and (os-net-v6-zero80-p h0 h1 h2 h3 h4) (fx= h5 65535))
       (os-net-zone-v4 (fxshr h6 8) (fxand h6 255) (fxshr h7 8) (fxand h7 255)))
      ((and (fx= h0 100) (fx= h1 65435) (fx= h2 0) (fx= h3 0) (fx= h4 0) (fx= h5 0))
       (if (fx= (os-net-zone-v4 (fxshr h6 8) (fxand h6 255) (fxshr h7 8) (fxand h7 255)) 3) 3 0))
      ((os-net-v6-imds-p h0 h1 h2 h3 h4 h5 h6 h7) 0)
      ((and (fx>= h0 64512) (fx<= h0 65023)) 2)
      ((and (fx>= h0 8192) (fx<= h0 16383) (not (os-net-v6-gua-deny-p h0 h1))) 3)
      (t 0)))

  (def os-net-zone-sink ((zone i64)) -> i64
    (cond ((fx= zone 1) 8) ((fx= zone 2) 16) ((fx= zone 3) 16) (t 0)))

  (def os-net-zone-bit ((zone i64)) -> i64
    (cond ((fx= zone 1) 1) ((fx= zone 2) 2) ((fx= zone 3) 4) (t 0)))

  (def os-net-prov-ok ((dom-hwm i64) (dom-fhwm i64) (dom-sinks i64) (req-sink i64)) -> bool
    (and (os-net-mask-p dom-hwm 4) (os-net-mask-p dom-fhwm 4) (os-net-mask-p dom-sinks 63)
         (or (fx= req-sink 8) (fx= req-sink 16))
         (fx< dom-hwm 3) (fx< dom-fhwm 2)
         (not (and (fx= dom-hwm 2) (fx= req-sink 16)))
         (fx= (fxand dom-sinks req-sink) req-sink)))

  (def os-net-zone-ok ((zone i64) (cap-zones i64) (untrusted i64) (lo-dev i64)) -> bool
    (and (fx>= zone 1) (fx<= zone 3) (os-net-mask-p cap-zones 7)
         (os-net-flag-p untrusted) (os-net-flag-p lo-dev)
         (fx= (fxand cap-zones (os-net-zone-bit zone)) (os-net-zone-bit zone))
         (or (not (fx= zone 1)) (and (fx= lo-dev 1) (fx= untrusted 0)))
         (or (not (fx= zone 2)) (fx= untrusted 0))))

  ;; Legal operation masks per kind: ENDPOINT {1, 2, 3}, LISTEN {4, 12}, ADMIN {16}.
  (def os-net-ops-shape-p ((kind i64) (ops i64)) -> bool
    (cond ((fx= kind 0) (and (fx>= ops 1) (fx<= ops 3)))
          ((fx= kind 1) (or (fx= ops 4) (fx= ops 12)))
          ((fx= kind 2) (fx= ops 16))
          (t nil)))

  ;; The sink mask of a NetCap is a non-empty subset of {8, 16}.
  (def os-net-sinks-shape-p ((cap-sinks i64)) -> bool
    (and (fx>= cap-sinks 1) (fx<= cap-sinks 63) (fx= (fxand cap-sinks 39) 0)))

  ;; Schemes: 1 HTTPS, 2 WSS, 4 ALNR-TLS (TLS set 7); 8 HTTP, 16 TCP, 32 UDP (PLAIN set 56).
  (def os-net-cap-scheme-tls-p ((cap-schemes i64) (cap-tls i64)) -> bool
    (and (fx>= cap-schemes 1) (fx<= cap-schemes 63) (os-net-mask-p cap-tls 3)
         (if (fx= cap-tls 0) (fx= (fxand cap-schemes 7) 0) (fx= (fxand cap-schemes 56) 0))))

  (def os-net-scheme-tls-ok ((req-scheme i64) (cap-schemes i64) (cap-tls i64)) -> bool
    (and (os-net-bit-p req-scheme 32) (os-net-cap-scheme-tls-p cap-schemes cap-tls)
         (fx= (fxand cap-schemes req-scheme) req-scheme)))

  (def os-net-port-ok ((pmin i64) (pmax i64) (port i64)) -> bool
    (and (fx>= pmin 1) (fx<= pmin port) (fx<= port pmax) (fx<= pmax 65535)))

  ;; Capability lifecycle without the quarantine predicate (only the supervisor reset path uses it alone).
  (def os-net-cap-live-nq-p ((cap-active i64) (anc-alive i64)
                             (cap-boot i64) (live-boot i64) (cap-owner i64) (caller-dom i64)
                             (cap-gen i64) (caller-gen i64) (cap-net-ep i64) (live-net-ep i64)
                             (cap-slot-ep i64) (live-slot-ep i64) (now-ms i64) (lease-exp i64)) -> bool
    (and (fx= cap-active 1) (fx= anc-alive 1)
         (os-net-valid-id-p cap-boot) (fx= cap-boot live-boot)
         (os-net-valid-id-p cap-owner) (fx= cap-owner caller-dom)
         (os-net-valid-id-p cap-gen) (fx= cap-gen caller-gen)
         (os-net-valid-id-p cap-net-ep) (fx= cap-net-ep live-net-ep)
         (os-net-valid-id-p cap-slot-ep) (fx= cap-slot-ep live-slot-ep)
         (os-net-lease-ok now-ms lease-exp)))

  (def os-net-cap-live-p ((cap-active i64) (anc-alive i64)
                  (cap-boot i64) (live-boot i64) (cap-owner i64) (caller-dom i64)
                  (cap-gen i64) (caller-gen i64) (cap-net-ep i64) (live-net-ep i64)
                  (cap-slot-ep i64) (live-slot-ep i64)
                  (now-ms i64) (lease-exp i64) (quarantined i64)) -> bool
    (and (os-net-cap-live-nq-p cap-active anc-alive cap-boot live-boot cap-owner caller-dom
                               cap-gen caller-gen cap-net-ep live-net-ep cap-slot-ep live-slot-ep now-ms lease-exp)
         (fx= quarantined 0)))

  (def os-net-resolve-allowed-core ((cap-active i64) (anc-alive i64)
                                    (cap-boot i64) (live-boot i64) (cap-owner i64) (caller-dom i64)
                                    (cap-gen i64) (caller-gen i64) (cap-net-ep i64) (live-net-ep i64)
                                    (cap-slot-ep i64) (live-slot-ep i64)
                                    (now-ms i64) (lease-exp i64) (quarantined i64)
                                    (dom-untrusted i64) (dom-hwm i64) (dom-fhwm i64) (dom-sinks i64)
                                    (cap-kind i64) (cap-ops i64) (cap-flags i64) (cap-sinks i64)
                                    (cap-schemes i64) (cap-tls i64) (cap-pmin i64) (cap-pmax i64)
                                    (req-op i64) (req-scheme i64) (req-port i64)
                                    (host-match i64) (host-ip i64) (needs-query i64) (conn-room i64)) -> bool
    (and (os-net-cap-live-p cap-active anc-alive cap-boot live-boot cap-owner caller-dom
                            cap-gen caller-gen cap-net-ep live-net-ep cap-slot-ep live-slot-ep
                            now-ms lease-exp quarantined)
         (os-net-flag-p dom-untrusted) (os-net-flag-p needs-query)
         (os-net-mask-p dom-hwm 4) (os-net-mask-p dom-fhwm 4) (os-net-mask-p dom-sinks 63)
         (fx= cap-kind 0) (os-net-ops-shape-p 0 cap-ops)
         (or (fx= req-op 1) (fx= req-op 2)) (fx= (fxand cap-ops req-op) req-op)
         (os-net-mask-p cap-flags 7) (fx= (fxand cap-flags 2) 0)
         (or (fx= dom-untrusted 0) (and (fx= (fxand cap-flags 4) 4) (fx= req-op 1)))
         (os-net-sinks-shape-p cap-sinks)
         (os-net-scheme-tls-ok req-scheme cap-schemes cap-tls)
         (or (fx= dom-untrusted 0) (fx>= cap-tls 1))
         (os-net-port-ok cap-pmin cap-pmax req-port)
         (fx= host-match 1)
         (os-net-flag-p host-ip) (or (fx= host-ip 0) (fx= cap-tls 0) (fx= cap-tls 3))
         (or (fx= needs-query 0)
             (and (fx= (fxand cap-sinks 16) 16) (os-net-prov-ok dom-hwm dom-fhwm dom-sinks 16)))
         (fx>= conn-room 1) (os-net-valid-ts-p conn-room)))

  (def os-net-dial-allowed-core ((cap-active i64) (anc-alive i64)
                                 (cap-boot i64) (live-boot i64) (cap-owner i64) (caller-dom i64)
                                 (cap-gen i64) (caller-gen i64) (cap-net-ep i64) (live-net-ep i64)
                                 (cap-slot-ep i64) (live-slot-ep i64)
                                 (now-ms i64) (lease-exp i64) (quarantined i64)
                                 (dom-untrusted i64) (dom-hwm i64) (dom-fhwm i64) (dom-sinks i64)
                                 (cap-kind i64) (cap-ops i64) (cap-flags i64) (cap-sinks i64)
                                 (cap-zones i64) (cap-schemes i64) (cap-tls i64)
                                 (cap-pmin i64) (cap-pmax i64)
                                 (req-op i64) (req-scheme i64) (req-port i64) (req-zone i64)
                                 (host-match i64) (host-ip i64) (lo-dev i64) (conn-room i64)) -> bool
    (and (os-net-cap-live-p cap-active anc-alive cap-boot live-boot cap-owner caller-dom
                            cap-gen caller-gen cap-net-ep live-net-ep cap-slot-ep live-slot-ep
                            now-ms lease-exp quarantined)
         (os-net-flag-p dom-untrusted)
         (fx= cap-kind 0) (os-net-ops-shape-p 0 cap-ops)
         (or (fx= req-op 1) (fx= req-op 2)) (fx= (fxand cap-ops req-op) req-op)
         (os-net-mask-p cap-flags 7) (fx= (fxand cap-flags 2) 0)
         (or (fx= dom-untrusted 0) (and (fx= (fxand cap-flags 4) 4) (fx= req-op 1)))
         (os-net-sinks-shape-p cap-sinks)
         (os-net-scheme-tls-ok req-scheme cap-schemes cap-tls)
         (os-net-port-ok cap-pmin cap-pmax req-port)
         (fx= host-match 1)
         (os-net-flag-p host-ip) (or (fx= host-ip 0) (fx= cap-tls 0) (fx= cap-tls 3))
         (os-net-zone-ok req-zone cap-zones dom-untrusted lo-dev)
         (or (fx< req-scheme 8) (fx= req-zone 1) (fx= req-zone 2))
         (or (fx= dom-untrusted 0) (and (fx= req-zone 3) (fx>= cap-tls 1)))
         (fx= (fxand cap-sinks (os-net-zone-sink req-zone)) (os-net-zone-sink req-zone))
         (os-net-prov-ok dom-hwm dom-fhwm dom-sinks (os-net-zone-sink req-zone))
         (fx>= conn-room 1) (os-net-valid-ts-p conn-room)))

  (def os-net-session-ok ((cap-tls i64) (req-scheme i64) (kex-policy i64) (tls-ver i64) (chain-ok i64)
                          (san-ok i64) (pin-ok i64) (kex-hybrid i64) (alpn-ok i64) (resumed i64)) -> bool
    (and (os-net-mask-p cap-tls 3) (os-net-bit-p req-scheme 32) (os-net-flag-p kex-policy)
         (os-net-flag-p chain-ok) (os-net-flag-p san-ok) (os-net-flag-p pin-ok)
         (os-net-flag-p kex-hybrid) (os-net-flag-p alpn-ok) (os-net-flag-p resumed)
         (if (fx= cap-tls 0)
             (and (fx>= req-scheme 8) (fx= tls-ver 0) (fx= kex-policy 0))
             (and (fx< req-scheme 8) (fx= tls-ver 13) (fx= resumed 0) (fx= alpn-ok 1)
                  (or (fx= kex-policy 0) (fx= kex-hybrid 1))
                  (cond ((fx= cap-tls 1) (and (fx= chain-ok 1) (fx= san-ok 1)))
                        ((fx= cap-tls 2) (and (fx= chain-ok 1) (fx= san-ok 1) (fx= pin-ok 1)))
                        (t (fx= pin-ok 1)))))))

  (def os-net-stream-live-p ((anc-alive i64) (s-oneshot i64) (slot-active i64)
                             (s-slot-ep i64) (live-slot-ep i64) (s-boot i64) (live-boot i64)
                             (s-owner i64) (caller-dom i64) (s-gen i64) (caller-gen i64)
                             (s-net-ep i64) (live-net-ep i64) (s-ifc-ep i64) (live-ifc-ep i64)
                             (ifc-up i64) (conn-open i64) (now-ms i64) (s-lease i64) (quarantined i64)) -> bool
    (and (fx= anc-alive 1) (os-net-flag-p s-oneshot) (os-net-flag-p slot-active)
         (or (fx= s-oneshot 1) (fx= slot-active 1))
         (os-net-valid-id-p s-slot-ep) (fx= s-slot-ep live-slot-ep)
         (os-net-valid-id-p s-boot) (fx= s-boot live-boot)
         (os-net-valid-id-p s-owner) (fx= s-owner caller-dom)
         (os-net-valid-id-p s-gen) (fx= s-gen caller-gen)
         (os-net-valid-id-p s-net-ep) (fx= s-net-ep live-net-ep)
         (os-net-valid-id-p s-ifc-ep) (fx= s-ifc-ep live-ifc-ep)
         (fx= ifc-up 1) (fx= conn-open 1)
         (os-net-lease-ok now-ms s-lease) (fx= quarantined 0)))

  ;; One reservation carries 1..65,536 bytes and never exceeds the remaining limit.
  (def os-net-chunk-admit ((cur i64) (len i64) (limit i64)) -> bool
    (and (os-net-valid-ts-p cur) (os-net-valid-ts-p limit) (fx<= cur limit)
         (fx>= len 1) (fx<= len 65536) (fx<= len (fx- limit cur))))
  (def os-net-tx-chunk-ok ((anc-alive i64) (s-oneshot i64) (slot-active i64)
                           (s-slot-ep i64) (live-slot-ep i64) (s-boot i64) (live-boot i64)
                           (s-owner i64) (caller-dom i64) (s-gen i64) (caller-gen i64)
                           (s-net-ep i64) (live-net-ep i64) (s-ifc-ep i64) (live-ifc-ep i64)
                           (ifc-up i64) (conn-open i64) (now-ms i64) (s-lease i64) (quarantined i64)
                           (dom-hwm i64) (dom-fhwm i64) (dom-sinks i64) (s-sink i64)
                           (bytes-sent i64) (chunk-len i64) (max-bytes i64)) -> bool
    (and (os-net-stream-live-p anc-alive s-oneshot slot-active s-slot-ep live-slot-ep s-boot live-boot
                               s-owner caller-dom s-gen caller-gen s-net-ep live-net-ep s-ifc-ep live-ifc-ep
                               ifc-up conn-open now-ms s-lease quarantined)
         (os-net-prov-ok dom-hwm dom-fhwm dom-sinks s-sink)
         (os-net-chunk-admit bytes-sent chunk-len max-bytes)))

  (def os-net-rx-chunk-ok ((anc-alive i64) (s-oneshot i64) (slot-active i64)
                           (s-slot-ep i64) (live-slot-ep i64) (s-boot i64) (live-boot i64)
                           (s-owner i64) (caller-dom i64) (s-gen i64) (caller-gen i64)
                           (s-net-ep i64) (live-net-ep i64) (s-ifc-ep i64) (live-ifc-ep i64)
                           (ifc-up i64) (conn-open i64) (now-ms i64) (s-lease i64) (quarantined i64)
                           (in-cls i64) (in-sinks i64)
                           (bytes-recv i64) (chunk-len i64) (max-bytes i64)) -> bool
    (and (os-net-stream-live-p anc-alive s-oneshot slot-active s-slot-ep live-slot-ep s-boot live-boot
                               s-owner caller-dom s-gen caller-gen s-net-ep live-net-ep s-ifc-ep live-ifc-ep
                               ifc-up conn-open now-ms s-lease quarantined)
         (os-net-mask-p in-cls 3) (os-net-mask-p in-sinks 63)
         (os-net-chunk-admit bytes-recv chunk-len max-bytes)))

  (def os-net-listen-allowed-core ((cap-active i64) (anc-alive i64)
                                   (cap-boot i64) (live-boot i64) (cap-owner i64) (caller-dom i64)
                                   (cap-gen i64) (caller-gen i64) (cap-net-ep i64) (live-net-ep i64)
                                   (cap-slot-ep i64) (live-slot-ep i64)
                                   (now-ms i64) (lease-exp i64) (quarantined i64)
                                   (dom-untrusted i64) (cap-kind i64) (cap-ops i64) (cap-flags i64)
                                   (cap-sinks i64) (cap-zones i64) (cap-schemes i64) (cap-tls i64)
                                   (cap-pmin i64) (cap-pmax i64)
                                   (req-op i64) (req-scheme i64) (req-port i64) (bind-zone i64)
                                   (lo-dev i64) (listen-room i64)) -> bool
    (and (os-net-cap-live-p cap-active anc-alive cap-boot live-boot cap-owner caller-dom
                            cap-gen caller-gen cap-net-ep live-net-ep cap-slot-ep live-slot-ep
                            now-ms lease-exp quarantined)
         (fx= dom-untrusted 0)
         (fx= cap-kind 1) (os-net-ops-shape-p 1 cap-ops) (fx= req-op 4)
         (fx= cap-flags 0)
         (os-net-sinks-shape-p cap-sinks)
         (fx= cap-tls 0)
         (os-net-scheme-tls-ok req-scheme cap-schemes cap-tls)
         (os-net-port-ok cap-pmin cap-pmax req-port)
         (os-net-zone-ok bind-zone cap-zones 0 lo-dev)
         (or (fx= bind-zone 1) (fx= bind-zone 2))
         (fx= (fxand cap-sinks (os-net-zone-sink bind-zone)) (os-net-zone-sink bind-zone))
         (fx>= listen-room 1) (os-net-valid-ts-p listen-room)))

  (def os-net-accept-allowed-core ((cap-active i64) (anc-alive i64)
                                   (cap-boot i64) (live-boot i64) (cap-owner i64) (caller-dom i64)
                                   (cap-gen i64) (caller-gen i64) (cap-net-ep i64) (live-net-ep i64)
                                   (cap-slot-ep i64) (live-slot-ep i64)
                                   (now-ms i64) (lease-exp i64) (quarantined i64)
                                   (dom-untrusted i64) (cap-kind i64) (cap-ops i64) (cap-flags i64)
                                   (cap-sinks i64) (cap-zones i64)
                                   (lsn-open i64) (peer-zone i64) (lo-dev i64) (conn-room i64)) -> bool
    (and (os-net-cap-live-p cap-active anc-alive cap-boot live-boot cap-owner caller-dom
                            cap-gen caller-gen cap-net-ep live-net-ep cap-slot-ep live-slot-ep
                            now-ms lease-exp quarantined)
         (fx= dom-untrusted 0)
         (fx= cap-kind 1) (fx= cap-ops 12) (fx= cap-flags 0)
         (fx= lsn-open 1)
         (os-net-sinks-shape-p cap-sinks)
         (os-net-zone-ok peer-zone cap-zones 0 lo-dev)
         (or (fx= peer-zone 1) (fx= peer-zone 2))
         (fx= (fxand cap-sinks (os-net-zone-sink peer-zone)) (os-net-zone-sink peer-zone))
         (fx>= conn-room 1) (os-net-valid-ts-p conn-room)))

  ;; Zone-independent pairing of an AlienFS picker ObjectCap with a FLOW endpoint (v1: SINK-NET-EXTERNAL only).
  (def os-net-flow-pair-ok ((fs-cap-kind i64) (fs-cap-flags i64) (fs-cid-pinned i64) (fs-req-sink i64)
                            (net-req-sink i64) (req-scheme i64) (obj-size i64) (max-req-bytes i64)
                            (flow-method i64) (path-match i64) (max-redirects i64)) -> bool
    (and (fx= fs-cap-kind 2) (os-net-mask-p fs-cap-flags 7) (fx= (fxand fs-cap-flags 3) 3)
         (fx= fs-cid-pinned 1)
         (fx= net-req-sink 16) (fx= fs-req-sink 16)
         (fx= req-scheme 1)
         (os-net-valid-ts-p obj-size) (os-net-valid-ts-p max-req-bytes) (fx<= obj-size max-req-bytes)
         (or (fx= flow-method 1) (fx= flow-method 2)) (fx= path-match 1) (fx= max-redirects 0)))

  (def os-net-flow-allowed-core ((cap-active i64) (anc-alive i64)
                                 (cap-boot i64) (live-boot i64) (cap-owner i64) (caller-dom i64)
                                 (cap-gen i64) (caller-gen i64) (cap-net-ep i64) (live-net-ep i64)
                                 (cap-slot-ep i64) (live-slot-ep i64)
                                 (now-ms i64) (lease-exp i64) (quarantined i64)
                                 (dom-untrusted i64) (dom-hwm i64) (dom-fhwm i64) (dom-sinks i64)
                                 (cap-kind i64) (cap-ops i64) (cap-flags i64) (cap-sinks i64)
                                 (cap-zones i64) (cap-schemes i64) (cap-tls i64)
                                 (cap-pmin i64) (cap-pmax i64)
                                 (req-scheme i64) (req-port i64) (req-zone i64)
                                 (host-match i64) (host-ip i64) (lo-dev i64) (conn-room i64)
                                 (fs-cap-kind i64) (fs-cap-flags i64) (fs-cid-pinned i64) (fs-req-sink i64)
                                 (obj-size i64) (max-req-bytes i64)
                                 (flow-method i64) (path-match i64) (max-redirects i64)) -> bool
    (and (os-net-dial-allowed-core cap-active anc-alive cap-boot live-boot cap-owner caller-dom
                                   cap-gen caller-gen cap-net-ep live-net-ep cap-slot-ep live-slot-ep
                                   now-ms lease-exp quarantined
                                   dom-untrusted dom-hwm dom-fhwm dom-sinks
                                   cap-kind cap-ops cap-flags cap-sinks cap-zones cap-schemes cap-tls
                                   cap-pmin cap-pmax 2 req-scheme req-port req-zone host-match host-ip lo-dev conn-room)
         (os-net-flow-pair-ok fs-cap-kind fs-cap-flags fs-cid-pinned fs-req-sink (os-net-zone-sink req-zone)
                              req-scheme obj-size max-req-bytes flow-method path-match max-redirects)))

  ;; Redirect hop decision: 0 = do not follow, 1 = follow (same origin along the whole chain),
  ;; 2 = follow cross-origin with fresh broker headers (GET or HEAD without a body only).
  (def os-net-redirect-step ((hop-count i64) (max-redirects i64) (cur-scheme i64) (next-scheme i64)
                             (same-origin i64) (status i64) (safe-method i64) (has-body i64)) -> i64
    (cond
      ((not (and (os-net-mask-p max-redirects 5) (fx>= hop-count 0) (fx< hop-count max-redirects)
                 (fx= cur-scheme 1) (fx= next-scheme 1)
                 (os-net-flag-p same-origin) (os-net-flag-p safe-method) (os-net-flag-p has-body)
                 (or (fx= status 301) (fx= status 302) (fx= status 303) (fx= status 307) (fx= status 308))))
       0)
      ((fx= same-origin 1) 1)
      ((and (fx= safe-method 1) (fx= has-body 0)) 2)
      (t 0)))

  (def os-net-derive-allowed-core ((p-active i64) (anc-alive i64)
                                   (p-boot i64) (live-boot i64) (p-owner i64) (caller-dom i64)
                                   (p-gen i64) (caller-gen i64) (p-net-ep i64) (live-net-ep i64)
                                   (p-slot-ep i64) (live-slot-ep i64)
                                   (now-ms i64) (p-lease i64) (quarantined i64)
                                   (target-untrusted i64) (target-net-ok i64) (target-slots i64)
                                   (p-depth i64) (p-kind i64)
                                   (p-ops i64) (c-ops i64) (p-sinks i64) (c-sinks i64)
                                   (p-zones i64) (c-zones i64) (p-schemes i64) (c-schemes i64) (p-tls i64)
                                   (p-meta i64) (c-meta i64) (p-flags i64) (c-flags i64)
                                   (p-pmin i64) (p-pmax i64) (c-pmin i64) (c-pmax i64)
                                   (p-conns i64) (c-conns i64) (p-redir i64) (c-redir i64)
                                   (p-req i64) (c-req i64) (p-resp i64) (c-resp i64)
                                   (c-lease i64) (host-narrow-ok i64) (c-host-exact i64)) -> bool
    (and (os-net-cap-live-p p-active anc-alive p-boot live-boot p-owner caller-dom
                            p-gen caller-gen p-net-ep live-net-ep p-slot-ep live-slot-ep
                            now-ms p-lease quarantined)
         (fx>= now-ms 1)
         (os-net-flag-p target-untrusted) (fx= target-net-ok 1) (fx>= target-slots 0) (fx< target-slots 128)
         (fx>= p-depth 0) (fx< p-depth 8)
         (fx= p-kind 0) (os-net-ops-shape-p 0 p-ops) (os-net-ops-shape-p 0 c-ops) (fx= (fxand c-ops p-ops) c-ops)
         (os-net-mask-p p-meta 3) (fx= (fxand p-meta 1) 1) (os-net-mask-p c-meta 3) (fx= (fxand c-meta p-meta) c-meta)
         (os-net-mask-p p-flags 7) (fx= (fxand p-flags 3) 0)
         (os-net-mask-p c-flags 7) (fx= (fxand c-flags 2) 0)
         (or (fx= (fxand p-flags 4) 0) (fx= (fxand c-flags 4) 4))
         (or (fx= (fxand c-flags 1) 0)
             (and (fx= c-meta 0) (fx= c-host-exact 1) (fx= c-ops 1) (fx= c-schemes 1)
                  (fx= c-conns 1) (fx= c-redir 0)))
         (os-net-sinks-shape-p p-sinks) (os-net-sinks-shape-p c-sinks) (fx= (fxand c-sinks p-sinks) c-sinks)
         (os-net-mask-p p-zones 7) (fx>= c-zones 1) (fx<= c-zones 7) (fx= (fxand c-zones p-zones) c-zones)
         (os-net-cap-scheme-tls-p p-schemes p-tls) (os-net-cap-scheme-tls-p c-schemes p-tls)
         (fx= (fxand c-schemes p-schemes) c-schemes)
         (fx>= p-pmin 1) (fx<= p-pmin c-pmin) (fx<= c-pmin c-pmax) (fx<= c-pmax p-pmax) (fx<= p-pmax 65535)
         (fx>= c-conns 1) (fx<= c-conns p-conns) (fx<= p-conns 65535)
         (fx>= c-redir 0) (fx<= c-redir p-redir) (fx<= p-redir 5)
         (fx>= c-req 0) (fx<= c-req p-req) (os-net-valid-ts-p p-req)
         (fx>= c-resp 0) (fx<= c-resp p-resp) (os-net-valid-ts-p p-resp)
         (os-net-valid-ts-p c-lease)
         (or (fx= p-lease 0) (and (fx>= c-lease 1) (fx<= c-lease p-lease)))
         (or (fx= c-lease 0) (fx<= now-ms c-lease))
         (fx= host-narrow-ok 1) (os-net-flag-p c-host-exact)
         (or (fx= target-untrusted 0)
             (and (fx= (fxand c-flags 4) 4) (fx= c-meta 0) (fx= c-ops 1)
                  (fx= c-zones 4) (fx= c-sinks 16) (fx>= p-tls 1) (fx= c-host-exact 1)))))

  ;; Revocation authority: the slot's owner, the owner of a live ancestor holding META-REVOKE, or the supervisor.
  (def os-net-revoke-allowed-core ((caller-dom i64) (caller-live i64) (slot-owner i64) (anc-revoker i64)) -> bool
    (and (os-net-valid-id-p caller-dom) (fx= caller-live 1) (os-net-valid-id-p slot-owner)
         (os-net-flag-p anc-revoker)
         (or (fx= caller-dom slot-owner) (fx= anc-revoker 1) (fx= caller-dom 1) (fx= caller-dom 2))))

  (def os-net-quota-admit ((cur i64) (delta i64) (limit i64)) -> bool
    (and (os-net-valid-ts-p cur) (os-net-valid-ts-p delta) (os-net-valid-ts-p limit)
         (fx<= cur limit) (fx<= delta (fx- limit cur))))

  ;; Supervisor administration; the reset operation alone stays available while the network is quarantined.
  (def os-net-admin-allowed-core ((cap-active i64) (anc-alive i64)
                                  (cap-boot i64) (live-boot i64) (cap-owner i64) (caller-dom i64)
                                  (cap-gen i64) (caller-gen i64) (cap-net-ep i64) (live-net-ep i64)
                                  (cap-slot-ep i64) (live-slot-ep i64)
                                  (now-ms i64) (lease-exp i64) (quarantined i64)
                                  (dom-untrusted i64) (cap-kind i64) (cap-ops i64) (cap-flags i64)
                                  (req-op i64) (reset-op i64)) -> bool
    (and (os-net-cap-live-nq-p cap-active anc-alive cap-boot live-boot cap-owner caller-dom
                               cap-gen caller-gen cap-net-ep live-net-ep cap-slot-ep live-slot-ep now-ms lease-exp)
         (os-net-flag-p quarantined) (os-net-flag-p reset-op)
         (or (fx= quarantined 0) (fx= reset-op 1))
         (fx= dom-untrusted 0) (or (fx= caller-dom 1) (fx= caller-dom 2))
         (fx= cap-kind 2) (os-net-ops-shape-p 2 cap-ops) (fx= req-op 16) (fx= cap-flags 0))))
```

Arity of every decision root (all parameters `i64`; the zone functions and `os-net-redirect-step` return `i64`, every other function returns `bool`):

- **`os-net-chain-alive`:**
  - **Args:** 9
  - **Root:** `os-net-tx-chunk-ok`
  - **Args:** 27
- **`os-net-zone-v4` / `os-net-zone-v6`:**
  - **Args:** 4 / 8
  - **Root:** `os-net-rx-chunk-ok`
  - **Args:** 25
- **`os-net-prov-ok`:**
  - **Args:** 4
  - **Root:** `os-net-listen-allowed-core`
  - **Args:** 31
- **`os-net-zone-ok`:**
  - **Args:** 4
  - **Root:** `os-net-accept-allowed-core`
  - **Args:** 25
- **`os-net-cap-live-p` / `-nq-p`:**
  - **Args:** 15 / 14
  - **Root:** `os-net-flow-allowed-core`
  - **Args:** 44
- **`os-net-resolve-allowed-core`:**
  - **Args:** 34
  - **Root:** `os-net-redirect-step`
  - **Args:** 8
- **`os-net-dial-allowed-core`:**
  - **Args:** 36
  - **Root:** `os-net-derive-allowed-core`
  - **Args:** 48
- **`os-net-session-ok`:**
  - **Args:** 10
  - **Root:** `os-net-revoke-allowed-core`
  - **Args:** 4
- **`os-net-stream-live-p`:**
  - **Args:** 20
  - **Root:** `os-net-admin-allowed-core`
  - **Args:** 21
- **`os-net-quota-admit` / `os-net-chunk-admit`:**
  - **Args:** 3 / 3
  - **Root:** `os-net-flow-pair-ok`
  - **Args:** 11

The largest root (48) stays below the 49-argument AlienFS `os-acc-derive-allowed-core`. Proof-engineering note from the probe: a monolithic 20-branch `cond` classifier exceeded `simp` step and heartbeat budgets, so the classifier is written as small per-family predicates that each `N2` lemma unfolds locally.

### 3.4 Lean 4 Theorems & Witnesses

All theorems are stated over the `_typed` companions in `OsNetAccessExtracted.lean` (for example `os_net_access_os_net_dial_allowed_core_typed`) with an explicit `inFix61` hypothesis on EVERY `Int` parameter, `0 sorry`, `-DwarningAsError=true`, and a name-matched `#print axioms` on every public theorem. `MAX` is `4503599627370495`; `zs z` is `os_net_zone_sink z`; `TLSS = 7`; `PLAINS = 56`.

- **`N1_lifecycle_and_quarantine`:** For `resolve`, `dial`, `flow`, `listen`, `accept`, `derive`: `true` implies `cap_active = 1`, `anc_alive = 1`, `1 <= cap_boot = live_boot <= MAX`, `1 <= cap_owner = caller_dom <= MAX`, `1 <= cap_gen = caller_gen <= MAX`, `1 <= cap_net_ep = live_net_ep <= MAX`, `1 <= cap_slot_ep = live_slot_ep <= MAX`, `0 <= now_ms, lease_exp <= MAX`, `(lease_exp = 0 or 1 <= now_ms <= lease_exp)`, and `quarantined = 0`. For `admin`: the same lifecycle and `(quarantined = 0 or reset_op = 1)`.
- **`N2_zone_classification`:** Stated against `ZoneSpec`, an INDEPENDENT literal Lean specification that transcribes the normative prefix table of Appendix A.4a by hand (prefix and address lists, not extracted code), so any SEMANTIC change of the extracted classifier (one that changes some input's zone) breaks the theorem, and the gate adds a boundary vector at each prefix edge: for all in-range inputs `zone_v4 a b c d = ZoneSpec.v4 a b c d` and `zone_v6 h0 .. h7 = ZoneSpec.v6 h0 .. h7`, and in particular (a) `zone_v4`, `zone_v6` return values in `{0, 1, 2, 3}`; (b) any octet outside `0..255` (hextet outside `0..65535`) yields `0`; (c) for in-range octets: `zone_v4 = 0 <-> v4_deny_p`; `zone_v4 = 1 <-> (not v4_deny_p and a = 127)`; `zone_v4 = 2 <-> (not v4_deny_p and a != 127 and v4_lan_p)`; `zone_v4 = 3 <-> (not v4_deny_p and a != 127 and not v4_lan_p)`; plus one instantiated lemma per deny and LAN family (for example `forall c d, zone_v4 169 254 c d = 0`); (d) for in-range hextets (with `ZoneSpec` spelling `v6_imds_p` as exactly the two literal addresses `fd00:ec2::254` and `fd20:ce::254`), `zone_v6` equals exactly one of: `1` if `h = ::1`; `0` if `h0..h5 = 0` and `h != ::1`; `zone_v4(embedded)` if `h0..h4 = 0` and `h5 = 0xffff` (mapped); `3` if `h0 = 0x64, h1 = 0xff9b, h2..h5 = 0` and `zone_v4(embedded) = 3`, else `0` for that prefix; `0` if `v6_imds_p`; `2` if `0xfc00 <= h0 <= 0xfdff` and not `v6_imds_p`; `3` if `0x2000 <= h0 <= 0x3fff` and not `v6_gua_deny_p h0 h1`; `0` in every other case.
- **`N3_zone_sink_confinement`:** `dial`, `flow`, `accept` `= true` (zone `z` = `req_zone` or `peer_zone`) and `listen = true` (`z = bind_zone`) imply `1 <= z <= 3`, `(cap_zones &&& zone_bit z) = zone_bit z`, `z = 1 -> lo_dev = 1 and dom_untrusted = 0`, `z = 2 -> dom_untrusted = 0`, `1 <= cap_sinks`, `(cap_sinks &&& 39) = 0`, and `(cap_sinks &&& zs z) = zs z`.
- **`N4_provenance_egress`:** `dial`, `flow`, `tx_chunk`, or (`resolve` with `needs_query = 1`) `= true` imply, for the request sink `s` (`zs req_zone`, `s_sink`, or `16`): `s in {8, 16}`, `dom_hwm <= 2`, `dom_fhwm <= 1`, `dom_hwm = 2 -> s = 8`, `(dom_sinks &&& s) = s`.
- **`N5_tls_session_gate`:** `session_ok = true` implies `(cap_tls = 0 <-> req_scheme >= 8)`, `cap_tls = 0 -> tls_ver = 0 and kex_policy = 0`, and `cap_tls >= 1 -> tls_ver = 13 and resumed = 0 and alpn_ok = 1 and (kex_policy = 1 -> kex_hybrid = 1)`, `cap_tls in {1, 2} -> chain_ok = 1 and san_ok = 1`, `cap_tls in {2, 3} -> pin_ok = 1`.
- **`N6_scheme_port_host`:** `resolve`, `dial`, `flow` `= true` imply `req_scheme in {1, 2, 4, 8, 16, 32}`, `(cap_schemes &&& req_scheme) = req_scheme`, `1 <= cap_schemes <= 63`, `(cap_tls = 0 -> (cap_schemes &&& TLSS) = 0)`, `(cap_tls >= 1 -> (cap_schemes &&& PLAINS) = 0)`, `host_match = 1`, `1 <= cap_pmin <= req_port <= cap_pmax <= 65535`, `host_ip = 1 -> cap_tls in {0, 3}`; `dial`/`flow` additionally imply `req_scheme >= 8 -> req_zone in {1, 2} and dom_untrusted = 0`.
- **`N7_untrusted_confinement`:** With `dom_untrusted = 1`: `resolve` or `dial` `= true` implies `(cap_flags &&& 4) = 4`, `req_op = 1`, `cap_tls >= 1`; `dial = true` implies `req_zone = 3`; `flow`, `listen`, `accept`, `admin` are `false`.
- **`N8_derive_attenuation`:** `derive = true` implies parent lifecycle (as `N1`), `now_ms >= 1`, `target_net_ok = 1`, `0 <= target_slots < 128`, `0 <= p_depth < 8`, `p_kind = 0`, `p_ops in {1, 2, 3}`, `c_ops in {1, 2, 3}` with `(c_ops &&& p_ops) = c_ops`, `(p_meta &&& 1) = 1`, `(c_meta &&& p_meta) = c_meta`, `(p_flags &&& 3) = 0`, `(c_flags &&& 2) = 0`, sticky untrusted `(p_flags &&& 4) = 4 -> (c_flags &&& 4) = 4`, `(c_flags &&& 1) = 1 -> c_meta = 0 and c_host_exact = 1 and c_ops = 1 and c_schemes = 1 and c_conns = 1 and c_redir = 0`, `c_sinks`/`c_zones`/`c_schemes` non-empty subsets of the parent masks with the scheme/TLS invariant, `p_pmin <= c_pmin <= c_pmax <= p_pmax <= 65535`, `1 <= c_conns <= p_conns <= 65535`, `0 <= c_redir <= p_redir <= 5`, `0 <= c_req <= p_req <= MAX`, `0 <= c_resp <= p_resp <= MAX`, `p_lease > 0 -> 1 <= c_lease <= p_lease`, `c_lease > 0 -> now_ms <= c_lease`, `host_narrow_ok = 1`, and `target_untrusted = 1 -> (c_flags &&& 4) = 4 and c_meta = 0 and c_ops = 1 and c_zones = 4 and c_sinks = 16 and p_tls >= 1 and c_host_exact = 1`. Copied-verbatim fields (`kind`, `tls_mode`, `kex_policy`, `pin_set_id`, `resolver_id`, `ingress_cls`, `ingress_sinks`, `flow_method`, `flow_path`) are not inputs.
- **`N9_redirect_policy`:** With `valid :<-> 0 <= max_redirects <= 5 and 0 <= hop_count < max_redirects and cur_scheme = 1 and next_scheme = 1 and same_origin, safe_method, has_body in {0, 1} and status in {301, 302, 303, 307, 308}`: `r = redirect_step(...)` satisfies `r in {0, 1, 2}`; `not valid -> r = 0`; `r = 1 <-> (valid and same_origin = 1)`; `r = 2 <-> (valid and same_origin = 0 and safe_method = 1 and has_body = 0)`.
- **`N10_stream_liveness_and_quota`:** `tx_chunk` or `rx_chunk` `= true` implies `anc_alive = 1`, `(s_oneshot = 1 or slot_active = 1)`, equality and range of slot epoch, boot, owner, generation, `net_epoch`, `ifc_epoch`, `ifc_up = 1`, `conn_open = 1`, lease ok, `quarantined = 0`, `1 <= chunk_len <= 65536`, `0 <= bytes <= bytes + chunk_len <= max_bytes <= MAX`; `tx_chunk` additionally implies `N4` for `s_sink`; `rx_chunk` implies `0 <= in_cls <= 3`, `0 <= in_sinks <= 63`.
- **`N11_flow_pairing`:** `flow = true` implies `dial` with `req_op = 2`, `fs_cap_kind = 2`, `(fs_cap_flags &&& 3) = 3`, `fs_cid_pinned = 1`, `fs_req_sink = 16`, `zs req_zone = 16`, `req_scheme = 1`, `0 <= obj_size <= max_req_bytes <= MAX`, `flow_method in {1, 2}`, `path_match = 1`, `max_redirects = 0`.
- **`N12_quota_no_overflow`:** `quota_admit cur delta limit = true` implies `0 <= cur`, `0 <= delta`, `cur + delta <= limit <= MAX` in exact `Int` arithmetic (the root computes `delta <= limit - cur`, so no fixnum sum is formed); likewise for `chunk_admit`.
- **`N13_chain_alive_canonical`:** `chain_alive depth h0 .. h7 = true <-> 0 <= depth <= 8 and for each i in {0, ..., 7}: (i < depth -> h_i = 31) and (i >= depth -> h_i = 0)`.
- ****`N14_listen_accept`** (roots reserved for the deferred listener amendment):** `listen = true` implies `dom_untrusted = 0`, `cap_kind = 1`, `cap_ops in {4, 12}`, `req_op = 4`, `cap_flags = 0`, `cap_tls = 0`, `req_scheme in {8, 16, 32}`, `bind_zone in {1, 2}`, `N3` for `bind_zone`, `listen_room >= 1`; `accept = true` implies `dom_untrusted = 0`, `cap_kind = 1`, `cap_ops = 12`, `cap_flags = 0`, `lsn_open = 1`, `peer_zone in {1, 2}`, `N3` for `peer_zone`, `conn_room >= 1`.
- **`N15_admin_supervisor_only`:** `admin = true` implies `caller_dom in {1, 2}`, `dom_untrusted = 0`, `cap_kind = 2`, `cap_ops = 16`, `req_op = 16`, `cap_flags = 0`, and `quarantined = 1 -> reset_op = 1`. The v1 wrapper always passes `reset_op = 0` (quarantine is terminal, Section 4.7), so no admin operation is admitted while quarantined; the clause is retained for a future reset amendment.
- **`N16_deny_by_default_bounds`:** For every DECISION root and EVERY parameter, each value outside that parameter's (outer-bound) domain in the middle column of Appendix A.7 forces `false` (or `0` for `redirect_step`, `zone_v4`, and `zone_v6`), independently of the other arguments. This is an implication about results; it does not require an implementation to evaluate every guard on every call. Relational clauses (Appendix A.7, right column) are not part of `N16`; `N19` proves each of them for the boolean roots, and `N9` for the `Int` root `redirect_step`. Helper predicates (for example `v4_lan_p`) are total functions, not validators, and are outside `N16`.
- **`N17_prov_rule_matches_os_access`:** In `OsNetAccessBridge.lean` (after `OsAccessExtracted.lean` lands), over `_typed` companions only (the two modules' `AVal` types are distinct and never mixed): for all `hwm, fhwm in 0..4`, `sinks in 0..63`, `s in {8, 16}`, `OsAccessExtracted.os_acc_egress_allowed_core_typed 1 1 1 1 1 1 1 1 1 1 1 1 63 hwm fhwm sinks s 1 0 = OsNetAccessExtracted.os_net_access_os_net_prov_ok_typed hwm fhwm sinks s` (3,200 cases). It is a provenance equivalence under fixed live inputs; it does not prove the `K14` projection.
- **`N18_revoke_authority`:** `revoke = true` implies `1 <= caller_dom <= MAX`, `caller_live = 1`, `1 <= slot_owner <= MAX`, and `(caller_dom = slot_owner or anc_revoker = 1 or caller_dom in {1, 2})`.
- **`N19_relational_clauses`:** For EVERY BOOLEAN decision root (`redirect_step`, an `Int` root, is covered by `N9`; `zone_v4` and `zone_v6` have no relational clauses) and EVERY clause of its Appendix A.7 right column, one separate named lemma `N19_<root>_<k>` proves that the root returning `true` implies that clause (for example `N19_resolve_ops`: `resolve = true` implies `(cap_ops &&& req_op) = req_op`; `N19_resolve_query_sink`: `resolve = true` and `needs_query = 1` imply `(cap_sinks &&& 16) = 16`; `N19_dial_ops`: `dial = true` implies `(cap_ops &&& req_op) = req_op`). Each `;`-separated entry of the right column is one clause, and a prose clause (for example "the untrusted-target shape") abbreviates exactly the conjunction that the corresponding row of this table spells out; track `anet-1` checks in the MACHINE-READABLE clause list `bench/verify/os/n19_clauses.txt` (one formula per clause, with its stable ID) and the gate generates the lemma statements from it.
- **Witnesses:** `NW1..NW10` and `NW12..NW19` are exactly the calls of Appendix A.8 with their stated results (each a `by decide` example): flow positive and negatives (`NW1`, `NW2`); chrome dial (`NW3`); untrusted domain public, LAN, missing flag (`NW4`); redirect truth table (`NW5`); derive to an untrusted domain, widening, `target_net_ok = 0`, `ONESHOT` exact child, wildcard child, two connections, redirects, and an untrusted re-derive (`NW6`); listen LAN `PLAIN` (an `http` listener, which only the reserved root admits; the v1 validator rejects every LISTEN grant), untrusted, TLS listener (`NW7`); TX chunk liveness and the 64 KiB cap (`NW8`); quota (`NW9`); chain (`NW10`); session modes including independent CA-PIN failures and hybrid-required (`NW12`); RX (`NW13`); admin including reset while quarantined (`NW14`); revoke (`NW15`); accept (`NW16`); resolve with a real query, without a query, an IP literal in CA mode, and an out-of-bounds `dom_hwm` (`NW17`); provenance pairs (`NW18`); IP-literal host in CA and PIN modes (`NW19`). `NW11` is every row of Appendix A.4.

### 3.5 Extraction & Verification Pipeline

1. `./build/alien --expand-macros --file lib/os_net_access.aln --lib-dir lib --out "$TMP/os_net_access.expanded.aln"`.
2. `./build/alien-lean --file "$TMP/os_net_access.expanded.aln" --module OsNetAccessExtracted --roots "<the 44 root names of rv-os-net-access-roots>" --import-prelude --out "$TMP/OsNetAccessExtracted.lean"`, then `cmp` against `bench/verify/os/OsNetAccessExtracted.lean` (`./bench/verify/run_verify.aln --alienfs-extract` runs exactly these two steps).
3. Register `OsNetAccessExtracted` (`'extracted`, source `lib/os_net_access.aln`, the 44 roots), `OsNetAccessSafety`, `OsNetAccessObligations`, and `AlienOsNetCert` (`'proof`) in the module table of `bench/verify/run_verify.aln` (track `anet-1`), and later `OsNetAccessBridge` (`'proof`, track `anet-2`, appended to the same table); each is checked in an isolated `LEAN_PATH` with `lean -DwarningAsError=true`, a forbidden-construct scan (`axiom`, `opaque`, `unsafe`, `native_decide`, `implemented_by`, `extern`, `sorry`, `admit`), and an axiom audit admitting only `propext`, `Quot.sound`, and `Classical.choice`.
4. `OsNetAccessObligations.lean` restates every theorem and witness type and checks it by `exact` against `OsNetAccessSafety.lean`. `AlienOsNetCert.lean` is regenerated in the gate by running `os_net_cert` (canonical encoder plus `crypto_hash` SHA-256) over the certified rows and compared byte-for-byte, so its digest constants are bound to the canonical bytes, not hand-written.
5. Mutation tests (`tests/run_os_net_access_test.aln`): any SEMANTIC change of the classifier (one that changes the zone of some input, checked against `ZoneSpec` and the boundary vectors), dropping `os-net-prov-ok` from `dial` or `tx-chunk` (which also removes it from `flow`, whose provenance check is its composed `dial` call), allowing `req_zone = 2` for untrusted callers, widening a derive subset check, dropping either `resolve` guard of `N19` (`req-op in cap-ops`; `needs-query = 1 -> (cap-sinks & 16) = 16`), or dropping the `reset-op` guard must make `make verify-aliennet` fail. Every mutant must be SEMANTICALLY distinct and ships with a concrete witness of the schema for its kind, checked natively and by `decide` against the extracted mutant, so a brittle proof script never counts as a kill: a BOOLEAN admission mutant, a tuple on which the mutant returns `true`, the original `false`, and the targeted clause (or `N16` domain) is violated; a CLASSIFIER mutant (`zone-v4`, `zone-v6`), an input with `mutant(args) != ZoneSpec(args)` (violating `N2`); a REDIRECT mutant, an input on which its result differs from the `N9` relation. The untrusted-LAN mutation is a COMPOUND mutant that changes both `zone-ok` and `dial`'s untrusted zone guard (so its witness is a `dial` admission of an untrusted LAN request); a single-root `zone-ok` mutant is witnessed against `zone-ok`'s own `N19` clause. Guards that are semantically REDUNDANT are on a named exemption list, each with an equivalence lemma showing the root is unchanged without it: at least `dial`'s untrusted zone and TLS disjunction and its `os-net-flag-p dom-untrusted` (implied by `zone-ok` and the scheme class), the scheme-class half of `derive`'s `os-net-cap-scheme-tls-p c-schemes p-tls` (implied by the subset check and the parent's class), and `derive`'s `c-zones <= 7`; the redundant `dial` guard mutant is a fixture that must be classified REDUNDANT, not killed.
6. `make verify-aliennet` is wired into `Makefile` (`.PHONY`, `verify:`) and documented in `docs/cli-and-tooling.md`; it fails (exit 1) if `lean` is missing.

Probe evidence (scratch tree, not committed): the reference source extracted and elaborated as stated in Section 3.3; `N4` (provenance rule), `N12` (quota), and the `dial` half of `N7` were proved over the extracted code using only `propext`, `Quot.sound`, and `Classical.choice`. The `N7` probe shows the general proof pattern: `simp only [dite_eq_ite, ite_false_true]` flattens a root's nested guards into its exact conjunct list, after which each theorem selects its conjuncts and closes with `omega`.

---

## 4. NetBroker Semantics

### 4.1 Global Lock Order, Reservations, Claims & the No-I/O Rule

One total order covers AlienFS, AlienNet, and HW-HAL. A path acquires locks only in strictly increasing rank and may skip any; two instances of one rank are taken in ascending ID.

- **1:**
  - **Lock:** `StoreCoordinator`
  - **Owner:** AlienFS
  - **Mode and use:** unchanged
- **2:**
  - **Lock:** `DeliveryGate`
  - **Owner:** AlienFS
  - **Mode and use:** unchanged (shared for deliveries, exclusive for quarantine)
- **3:**
  - **Lock:** `SpaceCommitBarrier[space_id]`
  - **Owner:** AlienFS
  - **Mode and use:** unchanged
- **4:**
  - **Lock:** `NetCoordinator`
  - **Owner:** AlienNet
  - **Mode and use:** mutex: mint, derive, revoke, admin
- **5:**
  - **Lock:** `NetDeliveryGate`
  - **Owner:** AlienNet
  - **Mode and use:** writer-preferring RW: shared for every reservation, claim, emission, publication, authority change (mint, derive, revoke, drop, domain death), and the `PENDING` compare-and-swap; exclusive for quarantine finalization, the interface-reset fence, and interface publication
- **6:**
  - **Lock:** `ConnBarrier[id]`
  - **Owner:** AlienNet
  - **Mode and use:** one per `OpRecord`, `ConnRecord`, or `ResolveRecord` (one ID space; two instances in ascending ID, and an operation's `OpRecord` is always older than its records)
- **7:**
  - **Lock:** `NetSlotLock`
  - **Owner:** AlienNet
  - **Mode and use:** RW over `NetCapTable` and ledgers: shared to read live slot fields; exclusive to burn, charge, refund, mint, derive, revoke
- **8:**
  - **Lock:** `DomainProvLock[dom_id]`
  - **Owner:** shared
  - **Mode and use:** the single AlienFS per-domain provenance lock; two instances in ascending `dom_id`
- **9:**
  - **Lock:** `AOSK` then `Log/AOSB` (AlienFS only) or `IfcQueueLock[ifc, q]` (AlienNet only)
  - **Owner:** split
  - **Mode and use:** unchanged / non-blocking ring enqueue and dequeue; the post message to a Ring-3 `nic_drv` is a non-blocking enqueue on the broker's preallocated channel and takes no further lock
- **10:**
  - **Lock:** HW-HAL device locks (`IommuLock`, `DevDeliveryGate`, `DevQueueBarrier`, ...)
  - **Owner:** HW-HAL
  - **Mode and use:** innermost; HAL code never acquires a rank 1 to 9 lock

- **Operation fence**: every handle owns an `OpRecord` from `S0` until `net-close` or domain death, with `cancelled = 0` until then. Every section that acts for an operation (`S1`, `H-DNS`, `S4`, `H-DIAL`, `S6`, `S8`, `H-TX`, every publication, `F1b`, `F2`, `F5b`, `B1`, and every admin step) also holds the operation's `OpRecord` barrier and requires `cancelled = 0` (the one exception is the sanitized terminal publication below, which may run on a cancelled operation); `net-close` sets `cancelled = 1` under that barrier BEFORE it marks the operation's records `closing` or releases the handle, and the internal records live on until every worker, reservation, and transport of the operation has retired. So no commit, claim, or phase can start for a closed handle, whether or not a record exists yet (for example between `S3` and `S4` after a cache hit, between redirect hops, or before `F2` or `B1`).
- **Gate participation**: every AlienNet section that holds any lock of rank 6 to 9 (including `S6` and `net-close`) acquired `NetDeliveryGate` (shared or exclusive) before it, so every AlienNet section is ordered against every exclusive gate holder, and every fault detector can latch quarantine in rank (Section 4.7).
- **No-I/O rule (`K5`)**: AlienNet's locks (ranks 4 to 8 and `IfcQueueLock`) are held only for bounded CPU work, and under `IfcQueueLock` the broker calls only HW-HAL's non-blocking ring and doorbell operations. A path that must wait (TX buffer full, RX empty, interface down) releases every AlienNet lock, waits on the record's (or interface's) wait queue, and re-runs its full check after waking. AlienFS's rank-9 storage path (bounded device waits that poll AlienFS's quarantine latch) and HW-HAL's rank-10 bounded waits (the IOMMU invalidation poll under `IommuLock`; I/O waits under shared `DevDeliveryGate` and `DevQueueBarrier`) follow their owners' rules; no AlienNet lock is ever held while code waits under them.
- **Sections** (each is ONE critical section that evaluates live state and then makes a non-blocking state change; every row that acts for an operation also holds that operation's `OpRecord` barrier, at rank 6 before the record's own barrier):

- **Name gate `S1`:**
  - **Locks (in order):** 5 shared, 7 shared, 8
  - **Evaluates:** `os-net-resolve-allowed-core`
  - **Then:** if `needs-query = 1`: create a `ResolveRecord` bound to the caller principal, `(slot_id, slot_epoch)`, the immutable query, and the resolver row (Section 5.3)
- **Claim `H-DNS` (one per phase, Section 5.3):**
  - **Locks (in order):** 5 shared, 6 (the `ResolveRecord`), 7 shared, 8
  - **Evaluates:** `closing = 0`; quarantine predicate `0`; the record's 5 s admission budget not exhausted; on native `ifc_up` and the recorded `ifc_epoch`; `os-net-resolve-allowed-core` with `needs-query = 1` on live state; the resolver row is ELIGIBLE for the requesting cap (if any of its bootstrap addresses is `ZONE-LAN`, the cap's `zone_mask` includes `2`); AlienFS `os-acc-check-egress(req_sink = 16)`
  - **Then:** claim that phase; its bytes may now leave on the record's own transport
- **Commit `S4`:**
  - **Locks (in order):** 5 shared, 6 (new), 7 exclusive, 8
  - **Evaluates:** `os-net-dial-allowed-core`; AlienFS `os-acc-check-egress(req_sink = zs zone)`; route and `ifc_epoch` recorded at `S3` unchanged; the SOURCE TICKET of any resolver answer used (Section 5.3) still valid
  - **Then:** allocate the `ConnRecord`, its transport instance (`host`: an unconnected transport slot; native: a `udp` endpoint bound to `ifc_epoch`, `READY` at once), and its queues, and charge ledgers (all fallible); then burn a `ONESHOT` slot (infallible; refused if `active = 0` or `burned_by` is set); INSTALL the record as `CONNECTING` (`host`) or `READY` (a native `udp` endpoint) (`M1`); nothing caller-visible is produced here for `net-request` or FLOW, while for a native `net-open` the same section publishes its open result (`READY`) through the live-source transaction, merged by the accumulated set (`RESOLVER` if a name was resolved)
- **Claim `H-DIAL` (`host` only):**
  - **Locks (in order):** 5 shared, 6, 7 shared
  - **Evaluates:** `closing = 0`; quarantine predicate `0`; `os-net-stream-live-p`
  - **Then:** claim the transport instance's single dial permit
- **Session `S6` (`host` only):**
  - **Locks (in order):** 5 shared, 6, 7 shared, 8
  - **Evaluates:** the record is `CONNECTING`; `closing = 0`; `source-live` (below) with `conn-open = 1` for `CONNECTING`; then `os-net-session-ok` over the already computed handshake facts
  - **Then:** move the record to `READY` and, for a `net-open` stream, publish the open result in the same section through the live-source transaction with its merge (for a `tcp` stream after its TCP handshake, the same section with `os-net-session-ok` for mode `0`); for a `net-request` hop and for a FLOW the transition is PRIVATE: nothing is published or merged
- **App TX `S8`:**
  - **Locks (in order):** 5 shared, 6, 7 shared, 8
  - **Evaluates:** `os-net-tx-chunk-ok` with the PAYLOAD ledger for a payload unit, or with the FRAMING ledger for a framing unit (a head, chunk framing), and AlienFS `os-acc-check-egress(req_sink = s_sink)`
  - **Then:** charge that per-record ledger (per-record counters are protected by the record's barrier; only the hierarchical connection ledgers need exclusive `NetSlotLock`, at `S4`) and enqueue one immutable unit (at most 65,536 B) with a single-use TICKET binding its class, the ledger's pre-charge cursor, its length, the ledger's limit, and the record generation
- **Claim `H-TX` (request):**
  - **Locks (in order):** 5 shared, 6, 7 shared (and 9, `IfcQueueLock`, for a native datagram)
  - **Evaluates:** `closing = 0`; quarantine predicate `0`; `os-net-stream-live-p`; on `host`, the write-token owner holds no unwritten unit
  - **Then:** move the unit into the transport instance (`host`: hand it to the write-token owner; native: emit the datagram as a checked emission); the first claim of a hop is `M2`
- **Claim `H-TX` (flow, joint):**
  - **Locks (in order):** 2 shared, 3, 5 shared, 6, 7 shared, 8
  - **Evaluates:** as `H-TX` (request); the unit's ticket (unused, its generation current); AlienFS's combined quarantine predicate `0`; the per-chunk export-stream check as the `FsChunkCheck` command, emitted by `os_net_core` and run synchronously by the executor inside this section (for the `F4` head claim as well as every body claim); AlienFS `os-acc-check-egress(req_sink = 16)`; `os-net-prov-ok` on the LIVE provenance tuple with sink `16`; the quota is NOT re-run (the ticket's immutable inputs were admitted at reservation)
  - **Then:** consume the ticket; as `H-TX` (request)
- **Publication (`K17`):**
  - **Locks (in order):** 5 shared, 6 (the `OpRecord`, then the record if any), 7 shared, 8 (recipient)
  - **Evaluates:** one of the three transactions below, with `source-live` for every source-derived class; the recipient's live `(boot_id, dom_id, domain_gen)`; the merge of the operation's accumulated dependency set (below, Section 4.5)
  - **Then:** publish the result into its handle (or follow the redirect); a source-derived result whose check fails is discarded and replaced by a sanitized terminal result
- **Joint flow commit `F2`:**
  - **Locks (in order):** 2 shared, 3, 5 shared, 6 (new), 7 exclusive, 8
  - **Evaluates:** `os-net-flow-allowed-core` (with the preflight `obj_size`); route and `ifc_epoch` unchanged; the SOURCE TICKET of every resolver answer consumed (Section 5.3); the `RESERVED` issued-key entry; AlienFS `fs-export-open` (Section 4.4)
  - **Then:** allocations, then `fs-export-open` (which allocates before its own burn), then build the flow head and move the entry to `IN-FLIGHT` (both infallible; `M1`); nothing is published (the key first appears in a FLOW-labeled publication); no NetCap is burned
- **Joint flow chunk `F5b`:**
  - **Locks (in order):** 2 shared, 3, 5 shared, 6, 7 shared, 8
  - **Evaluates:** AlienFS's per-chunk export-stream check (the `FsChunkCheck` command, run synchronously by the executor inside this section, since an export stream exists only with the amendment); AlienFS `os-acc-check-egress(req_sink = 16)`; `os-net-tx-chunk-ok` (payload ledger)
  - **Then:** charge it and enqueue the staged unit with its ticket

- **Single claim point**: every unit (a query, a dial, a TX unit) has exactly ONE irrevocable point, its claim: ONE critical section that holds `NetDeliveryGate` shared, the operation's `OpRecord` barrier and the record's `ConnBarrier`, and `NetSlotLock` shared, checks every condition, and moves the unit into the transport instance bound to that record before releasing any of them. Each invalidator has one named linearization point, and the locks make every claim fall strictly before or after it:

- **Revocation, `net-drop`:**
  - **Linearization point:** the `slot_epoch` bump under exclusive `NetSlotLock` (a drop bumps it too, so a burned slot's `K14` continuation also ends)
  - **Why every claim is ordered against it:** a claim holds `NetSlotLock` shared across its check and its move
- **Lease expiry:**
  - **Linearization point:** the claim's own clock sample inside its critical section
  - **Why every claim is ordered against it:** the lease rule is evaluated on that sample
- **Network quarantine:**
  - **Linearization point:** the finalizer's acquisition of EXCLUSIVE `NetDeliveryGate` (Section 4.7)
  - **Why every claim is ordered against it:** a claim holds `NetDeliveryGate` shared across its check and its move; a claim that starts after the compare-and-swap sees `net_quarantine_pending = 1` and fails
- **AlienFS quarantine (joint claims):**
  - **Linearization point:** AlienFS's acquisition of exclusive `DeliveryGate` (AlienFS Section 1.2)
  - **Why every claim is ordered against it:** a joint claim holds `DeliveryGate` shared across its check and its move
- **Interface reset:**
  - **Linearization point:** the fence: under EXCLUSIVE `NetDeliveryGate`, `ifc_up = 0`, `ifc_epoch += 1`, every record bound to the interface marked `closing`, and the interface's queues retired (Section 7.2)
  - **Why every claim is ordered against it:** `S1`, `S4`, every claim, and every delivery hold `NetDeliveryGate` shared and re-check `ifc_up` and `ifc_epoch`, so no old-epoch record can be published after the fence and every record published before it is marked
- **Domain death:**
  - **Linearization point:** the dead `(dom_id, domain_gen)` is published in the broker's live principal table under `NetDeliveryGate` shared and exclusive `NetSlotLock`; every slot it owns fails the owner-generation check from then on, and so does every descendant held by another domain (its hop word for that ancestor loses the owner-generation bit); its `OpRecord`s are then cancelled and its records marked `closing`
  - **Why every claim is ordered against it:** a claim holds `NetSlotLock` shared and evaluates the hop words and owner generation in its check
- **`net-close`:**
  - **Linearization point:** `cancelled = 1` under the operation's `OpRecord` barrier (then `closing` on its records)
  - **Why every claim is ordered against it:** every section acting for the operation holds that barrier

  Claims ordered before an invalidation form the stated tail (Section 4.3).
- **Transport instances**: a record's transport instance is created at `S4` (or, for a `ResolveRecord`, at `S1` for a DoH connection and at each attempt's claim for a DNS-over-UDP tuple) and is pinned, with its identity `(record ID, record generation)` plus, for a DNS-over-UDP tuple, `(attempt number, attempt generation)`, until the record (or the attempt) is retired: `CLOSING`, both tokens released, the transport closed and scrubbed. On rollover the `ResolveRecord` stays `ACTIVE`: ONE section atomically closes attempt 1's GENERATION into its pinned retirement token (bumping `attempt-gen`, so every late reply, post, or completion of attempt 1, which carries the old `(record, attempt-gen)` identity, is rejected, while its TX retirement events are matched to that token) and then installs and claims attempt 2's fresh generation (if that claim fails, the cause-by-cause result of successor (4) of Section 5.3 applies: `ERR_LIMIT` for exhausted credit, a missing token, or 16 colliding draws, the broker-generated outcome for an authority denial, `ERR_NET_TIMEOUT` for an elapsed budget); attempt 1's tuple drains through `CLOSED_DRAINING` and `HELD` independently (Section 4.6) while attempt 2 progresses. A claimed dial may complete only on that instance; if the record became `closing` while a blocking connect was in progress, the connecting owner closes the new socket as soon as the call returns. No claim ever reaches a replacement instance.
- **`source-live`** (one transport-independent predicate over the authority a result or emission derives from): the operation is not cancelled; the source record (if any) is not `CLOSING`; the network quarantine predicate is `0`; `os-net-cap-live-p` over the source slot, which covers `boot_id`, the principal's owner generation, `slot_epoch` (with `slot.active` or the `K14` continuation), the ancestor chain (`anc-alive`), `net_epoch`, and the lease; and, where the source is bound to an interface, `ifc_up` with the source's `ifc_epoch`. It reads all of these under `NetSlotLock` shared, so every invalidator of the table above is ordered against it.
- **Checked emissions (native)**: native backends carry only UDP (native TCP is deferred), so a native `ConnRecord` is a connected `udp` endpoint that is `READY` from `S4` and never `CONNECTING`. A frame is BUILT in broker-private memory. The irreversible transition is the checked emission: ONE critical section holding `NetDeliveryGate` shared, the operation's `OpRecord` barrier, the record's `ConnBarrier`, `NetSlotLock` shared, and `IfcQueueLock[ifc, q]` that (1) reserves a free TX descriptor and its post credit (none free: the permit is re-checked, and the result is `invalidated` if it fails, so invalidation takes precedence over backpressure, else `no_credit`), (2) re-checks the record's PERMIT and that the queue is live for the record's `ifc_epoch` (a failed re-check releases the descriptor and credit, writes nothing, and returns `invalidated`, which the caller routes to its terminal election, never to backpressure), and only then (3) copies the frame into the reserved driver-visible buffer, synchronizes it for the device (`dma-sync-for-device` on non-coherent platforms, bounded CPU work), and POSTS it (the result `posted`): with a Ring-3 `nic_drv`, the post message `(ifc_epoch, buf_id, gen, iova, len)` to the driver, which then writes the descriptor and the virtqueue's available index (Section 7.1); with a frame driver linked into the kernel (`T1` without an IOMMU, Section 7.4), the broker's own available-index store and doorbell. The first driver-visible write is part of this transition, so a refused or back-pressured emission never exposes a new frame. Accepted posts stay charged to the interface until their TX completion or the interface's retirement (Section 7.1); posts the driver accepted before an invalidation form the stated tail (Section 4.3), which the broker does not claim to guard after the post and which retirement disposes of; with a compromised driver, what it can do with a posted buffer is bounded by its stated trust (Section 7.1). The permits are:

- **`ESTABLISHED`:**
  - **Frames:** the datagrams of a connected `udp` endpoint
  - **Requires:** `READY`; `source-live`
- **`RESOLVE`:**
  - **Frames:** the query datagram of one claimed DNS-over-UDP attempt
  - **Requires:** the `ResolveRecord`'s phase is claimed, the attempt's absolute deadline has not passed, and its one-use attempt permit is unused (the post consumes it); `source-live`; provenance and egress are those checked at the phase's `H-DNS` claim

  **Cold ARP**: when a unit's next hop has no ARP entry, the unit stays an UNCLAIMED reservation in `waiting-for-ARP` (its ticket and credit held; no claim yet, so no `M2`) and one ARP request is sent under the same record and permit (for `RESOLVE`, without spending the attempt permit), within the global rate limit of Section 6.6; when the reply arrives, the checked emission above runs for the unit, and for a native datagram that emission IS the unit's `H-TX` claim (so `M2` is reached at the checked post, never earlier); if no reply arrives within 1 s (for `RESOLVE`, within the attempt's one combined deadline, which covers ARP, the query, and the reply), or the record is invalidated first, the reservation is refunded (ticket returned, ledger refunded, credit released) and the unit is `dropped` as ordinary UDP loss (`T1` checks the ARP entry before reserving instead, Section 6.6). After any invalidation a record emits nothing, and bytes of a won claim that are never emitted are discarded; the outcome follows its milestone. Kernel control frames (ARP replies, ICMP echo replies) carry no application bytes and are posted under `NetDeliveryGate` shared and `IfcQueueLock` only while the network state is `NORMAL` and the interface is live, only on the certified interface that received the request, and only from that interface's own address. The ring and doorbell calls under `IfcQueueLock` take no HW-HAL lock whose holder may be in a bounded wait (`K5`).
- **Publication (`K17`)**: every result the caller can observe is produced by ONE of three transactions, each under `NetDeliveryGate` shared, the operation's `OpRecord` barrier, `NetSlotLock` shared, and `DomainProvLock[recipient]`:
  - **Live-source publication**: requires `source-live` (for every source-derived class), the class predicate below, and the recipient's live `(boot_id, dom_id, domain_gen)`; merges by the accumulated dependency set (below); publishes into the handle.
  - **Snapshot fallback** (a retained 3xx head, published when the next hop fails before its `M1`): requires `source-live` evaluated over the authority tuple the snapshot retained at its authorization (so it also fails after network quarantine or an ancestor-only revocation), not over the retired transport; if it fails, the snapshot is discarded and a sanitized terminal result is published instead.
  - **Sanitized terminal publication** (cancellation, broker-generated outcomes, merge failure): requires only the recipient check; it is the ONLY transaction allowed on a cancelled operation; `net-close` runs it in the same section that sets `cancelled = 1` (a section that also holds exclusive `NetSlotLock`, so it reverts a `RESERVED` issued-key entry in the same step), before it releases the handle and returns the result directly.
  - **Cleanup permits**: after `cancelled = 1`, the only work an operation may still do is RETIREMENT under generation-bound cleanup permits: returning tokens and credits, refunding late completions, closing and scrubbing transports, and finishing an already-committed admin teardown (Section 7.2); a cleanup permit confers no new authority, dispatch, or publication.
  - **Completion ordering**: a normal completion (the final HTTP response at `M3`, a FLOW status, a `browser-live` null-body or end-probe completion) is ONE guarded transition that checks `source-live`, merges, and ELECTS the terminal result, and only then commits the completion and moves the record to `CLOSING` and claims its cleanup, so a racing invalidation either precedes the election (and the sanitized result wins) or follows it (and the elected result stands).
  - **Operation-level progress**: the `OpRecord` keeps the operation's HIGHEST milestone across all hops and its CUMULATIVE public counters (payload bytes sent and received over every hop; every public counter is cumulative, never per hop), updated under its barrier in the same section as each hop's milestone or counter change, so a sanitized result chosen after a hop's `ConnRecord` was reclaimed (a cancellation between hops, during the next hop's resolution, or a discarded retained head) still reports them.
  - **Outcome selector**: workers never publish a terminal result directly; they SUBMIT internal results (a resolver failure, a transport failure, a completion) to the operation's single outcome selector, which, under the operation's `OpRecord` barrier, chooses exactly one terminal result: the submitted result for a first hop; for a later redirect hop that fails before its `M1`, the retained-head fallback when its snapshot is still valid, otherwise a sanitized failure; then it runs the matching transaction once.
  - **Single winner**: each handle generation has exactly ONE terminal result: the first terminal publication wins, and any later terminal publication for that generation (for example a late worker's) is disposed of without publishing. A worker whose operation was cancelled or whose handle generation is gone disposes of its result and releases its UNPUBLISHED credit.

  **Merge by accumulated dependency**: each operation's `OpRecord` accumulates a DEPENDENCY SET, monotonically and privately, at the FIRST contact-capable step (conservatively, because the step cannot observe whether contact actually happened): `RESOLVER` at the first `H-DNS` claim or the first use of a cache entry; `PEER` at the first `H-DIAL` claim (`host`), the first ARP LOOKUP for a native unit's or endpoint's next hop (hit or miss, whether or not a request is sent, because the cache's state is itself peer-derived), the first native checked post, the first inbound datagram ACCEPTED for a native endpoint (before its publication; a connected `udp` endpoint can receive before it sends), or the `fetch()` call (`browser-live`); `OBJECT` once `F1b` has authorized an object snapshot (Section 4.4). Each addition is made under the operation's `OpRecord` barrier in the section that performs the step, so it is ordered against a racing `net-close`, revocation, or deadline. Successful resolution, a successful `F1b`, the `F2` commit, and a FLOW's `S6` only ADD to that set; they publish nothing. With each addition the `OpRecord` atomically installs the matching immutable LABEL ELEMENT, OWNED by the operation: at the first `RESOLVER` or `PEER` addition, the grant's ingress element (from the slot's certified, verbatim-copied `(ingress_cls, ingress_sinks)`); at `F1b`, the preflight object element, recomposed at `F2` with the current metadata. AlienFS `A15` defines `os-acc-hwm-next` as a JOIN of the recipient's tuple with such an element (the class, the foreign-qualified class, and the sink set), so a merge needs only the stored elements and applies an element `(h, f, k)` with two calls of the verified `os-acc-hwm-next` (no other join code): one with `obj_cls = h`, `origin_foreign = 0`, `obj_owner = recipient`, `obj_sinks = k`, and one with `obj_cls = f`, `origin_foreign = 1`, `obj_owner = recipient` (a valid ID, so `A15` never returns `-1`), `obj_sinks = 63`. The elements stay on the `OpRecord` until its terminal election; a sanitized publication therefore merges correctly even after the source slot, resolver record, or connection has been reclaimed. Every published result is merged by the set ALONE, as it stands at its publication (each result's own dependency was already added at the contact-capable step that produced it): the grant's ingress classification if the set contains `RESOLVER` or `PEER`, and the object's snapshot label `(obj_cls, origin_foreign, obj_sinks, obj_owner)` if it contains `OBJECT`; a result whose set is empty is not merged.

- **LOCAL (empty dependency set):**
  - **Examples:** `S0` validation failures (returned directly); an `S1` refusal; the `S2` rate limit (no resolver was contacted); an `S4` denial for an IP literal or host-map name with no resolver data; an `F1a` shape failure; a cancellation before any contact (at `M0`, or at `M1` after an `S4` that has not yet dialed)
  - **Transaction and predicate:** live-source with no `source-live` requirement (sanitized terminal for a cancellation); milestone and zero counters carry no peer or object data
- **RESOLVER-derived outcome:**
  - **Examples:** `NXDOMAIN`, a resolver protocol or TLS failure, an `S3` zone or route denial (including on a cache hit), an `S4` denial after resolution
  - **Transaction and predicate:** live-source with `source-live` over the requesting slot and the result's SOURCE TICKET still valid (Section 5.3; for an `S3` denial the ticket is re-checked inside the publication transaction itself, and for a commit inside `S4`); NOT the admission budget, `conn-room`, provenance, or egress, which are admission credit re-checked at `S4`
- **PEER-derived:**
  - **Examples:** the open result of a `net-open` stream (`S6`); a connect or handshake failure (`host`, from `CONNECTING`); received bytes; the response head and status; peer-dependent terminal results (HTTP truncation, TCP reset or end on `host`, completion `NetOk`, the head-only redirect event of Section 6.4); `browser-live` rejections (`fetch_rejected`) and responses; a direct `net-send` result (its accepted count reflects the peer's pacing; `PEER` is in the set from the first ARP lookup or post)
  - **Transaction and predicate:** live-source with `source-live` (`conn-open = 1` for the record's current state), plus `os-net-rx-chunk-ok` for bytes
- **Retained 3xx head:**
  - **Examples:** the head of a candidate redirect whose next hop failed before its `M1`
  - **Transaction and predicate:** snapshot fallback
- **OBJECT-derived (FLOW):**
  - **Examples:** an `F1b` failure computed from its authorized snapshot (an `obj_size` above `max_req_bytes`)
  - **Transaction and predicate:** live-source, inside `F1b`'s joint section under the AlienFS guards
- **OPAQUE object refusal (FLOW):**
  - **Examples:** an `os-acc-check-flow` denial (no snapshot is authorized, so `OBJECT` is not added); a `retry-of` whose key names an entry with a different identity tuple (after the snapshot was authorized, so it is merged WITH the `OBJECT` label); a refusal by `fs-export-open`, which compares the current object with the expected identity, version, and size BEFORE it burns anything (Section 4.4)
  - **Transaction and predicate:** sanitized terminal: `NetErrClean(ERR_RIGHTS)` with `code = "flow_refused"`, the same for every such cause, and no object-dependent field (it is still merged with the accumulated set)
- **Broker-generated after contact:**
  - **Examples:** `revoked`, `expired`, `quarantined`, `interface_reset`, `timeout`, `rights` (an eligibility or provenance denial at `H-DNS` or `F2`), and a cancellation after any resolver, peer, or object contact
  - **Transaction and predicate:** sanitized terminal; fields limited to `res`, `code`, `milestone`, `payload-claimed`, `payload-delivered`, `handle`, `handle-gen`, `quarantined`, the `idem-key` (after `F2`), and `status` only if it was already published (else `0`)
- **Merge failure (a merge returned `-1`):**
  - **Examples:** any
  - **Transaction and predicate:** sanitized terminal, NOT merged: ONE FIXED preallocated result, independent of the operation's progress: `NetErrIndeterminate` with `code = "quarantined"`, `quarantined = true`, milestone `0`, zero counters, `status = 0`, and no peer or object field (so whether a peer let the operation reach `M2` is never disclosed; callers reconcile conservatively, as after any indeterminate result, and because it carries no `idem-key`, a FLOW caller without a previously known key must NOT start a new intent automatically: it needs application-level reconciliation); network quarantine is entered

  Before any publication, `net-poll` returns `NetPending` with milestone `0` and no progress fields, so no milestone is exposed unmerged. A post or control frame whose check passed before a concurrent `PENDING` compare-and-swap may still be posted before the exclusive finalization: that is part of the stated tail. Results published before an invalidation stay readable after it: they were published under authority. Once a handle has a published terminal result, every later `net-send`, `net-recv`, `net-poll`, and `net-close` returns that same result (after `net-recv` has returned every published unread byte), independently of `READY`; `eof` is reported only for a CLEAN end, never after a failure. Copy-out happens inside the caller's own call (`net-poll`, `net-recv`, or a direct result), into a destination buffer that the trap layer established at entry as RECIPIENT-PRIVATE (not device-backed, and with no readable alias held by any other principal) and keeps pinned, with that property, until the call returns, ordered against mapping and transfer changes; a call whose destination cannot be so established fails with `ERR_ARG` before it consumes any result (Section 2.5).
- **AlienFS egress-cap mapping**: AlienFS `os-acc-egress-allowed-core` (through `os-acc-check-egress`) takes the NetCap as its egress cap: `cap-obj-ep := net_epoch`, `live-obj-ep := live net_epoch`, `cap-sinks := sink_mask`, `lease-exp := lease_exp`, other lifecycle arguments from the slot; for streams, `cap-active` is the `K14` projection, while `os-net-tx-chunk-ok` and `os-net-rx-chunk-ok` receive the real `slot.active` with `s-oneshot = 1` exactly when `burned_by` names this connection. `N17` proves the provenance part of the AlienFS call equals `os-net-prov-ok`.
- **Revocation without inversion**: `net-revoke` holds `NetCoordinator` and `NetDeliveryGate` shared, takes `NetSlotLock` exclusive to set `active = false` and bump `slot_epoch` (saturating at `MAX`: the slot is then permanently dead), releases `NetSlotLock`, and only then takes each affected record's `ConnBarrier` to mark it `closing`. Any later reservation or claim reads the new epoch under `NetSlotLock` and fails.
- **I/O tokens**: a connection has one read token and one write token. On `host`, HTTPS uses ONE TLS state with one owner (half duplex: the request is written, then the response is read), and `tcp` streams use the raw socket with independent read and write owners. Transport calls that may block run after a claim with every lock released; abort paths set `closing` under `ConnBarrier`; each lane returns when its bounded call returns (writes at most 10 s, reads at most their timeout), and the LAST lane to release its token closes the transport exactly once (`acr-tls-close-scrub` for TLS, `acr-tcp-close` for `PLAIN`), so no lane ever acts on a reused descriptor number (Section 6.2). **Read-start permits**: every blocking READ (a `host` socket or TLS read, a FLOW media `FsRead` of `F5a`, and each `browser-live` BYOB pull, including the 1-byte end probe) is admitted by a generation-bound, SINGLE-USE read-start permit claimed under the operation's `OpRecord` barrier, the record's barrier, and `NetSlotLock` shared with `source-live` true and, for a DoH read, the claiming phase's generation current and its absolute deadline not passed. Acquiring the permit is the read's LOGICAL START: it registers a retirement reference and the read's buffer credit, which stay PINNED from that moment; the permit then moves exactly once, under the operation's barrier, `ADMITTED -> DISPATCHED` (the owner, immediately before it invokes the read outside every lock, in a section that also holds `NetSlotLock` shared and re-checks `source-live`, so an invalidation that has already linearized, such as a slot-epoch bump not yet followed by the revoker's record sweep, makes the dispatch LOSE and the permit `ABANDONED`; for a DoH read it first recomputes the remaining phase timeout and, if that has expired, abandons instead) or `ADMITTED -> ABANDONED` (a cancellation, an invalidation, or the owner itself), and the loser of that single-winner transition does nothing: a dispatch that finds the permit `ABANDONED` never invokes the read, and a cancellation that finds it `DISPATCHED` never refunds its credit; the dispatched call alone may cross a later invalidation (an admitted-read tail, like the post tail), an abandoned permit releases its reference and credit, and returning a token, refunding a credit, or dropping a late completion never admits another read, so retirement waits only for reads admitted before it.

### 4.2 `NetOutcome` ABI & Milestones

Networking is exposed only through the broker's state-preserving service calls (Section 4.9). They do not use `os-trap`'s rollback for anything but argument validation: [`lib/os_sys.aln`](../lib/os_sys.aln) restores the input state on every failed trap, which would erase burned slots and quarantine latches (the reason AlienFS returns `FsOutcome` from its broker and keeps `os_fs_compat` volatile), so a `net-*` call fails at the trap level only before any state change and otherwise returns trap success carrying a `NetOutcome`.

```lisp
;; Defined in the strict ABI module os_net_abi (Section 2.3).
(data NetResult (NetOk) (NetPending) (NetErrCall) (NetErrClean) (NetErrReset) (NetErrIndeterminate))
;; Application-visible projection; the authoritative broker state is never exposed.
;; Byte payloads and the response head travel beside it in the call's return tuple (Section 4.9).
(struct NetOutcome (res NetResult) (code str) (milestone i64) (status i64)
                   (payload-claimed i64) (payload-delivered i64) (idem-key str) (handle i64) (handle-gen i64)
                   (quarantined bool))
```

Per-hop milestones: `M0` preflight only; `M1` commit point passed (a `ConnRecord` exists, due burns are done, ledgers are charged); `M2` the first `H-TX` claim of any request byte on that hop (application bytes, the HTTP head, or the flow head; on `browser-live`, the `fetch()` call), which is irrevocable even if the later transport call fails; `M3` the hop's response is complete (Section 6.4). `payload-claimed` counts application bytes that passed their claim (not bytes known to be written); `payload-delivered` counts bytes published to the caller. `status` is `0` when no response status was received.

**Terminal completion** per operation: `net-request`, `M3` of the final hop (a 3xx that is not followed is a final hop), or the head-only redirect event of Section 6.4; `net-flow-export`, its status ELECTED after a complete, valid, final head (Section 4.4, `F6`); `net-open`, the stream is `READY`. A stream's later failure or end does not rewrite its open result: it is the stream's separate TERMINAL result, reported by `net-recv` and `net-poll`, and `eof` (only after a clean end) is returned on that and every later `net-recv` (the `eof`-observed state records the first report).

**Record states** (one predicate: a record is closing exactly when its state is `CLOSING`): `CONNECTING` (installed at `S4` on `host`; only `H-DIAL` and the handshake act on it; a native `udp` endpoint is `READY` at `S4` instead, and a `browser-live` bridge record is installed directly as `READY` at `B1`, Section 8.2), `READY` (after `S6`, or after the TCP handshake for `PLAIN`; every TX, RX, and application claim requires it), and `CLOSING` (after an authority invalidation, request completion (`M3`), end of stream in both directions, or `net-close`; terminal). Operation completion (for example `net-open` reaching `READY`), the stream's terminal result, end of stream (`eof`), transport retirement (Section 4.6), and handle release (`net-close` or domain death only) are separate events. A `host` `tcp` peer that ends its sending direction (FIN) puts the stream in READ-ENDED: `net-recv` returns the remaining published bytes and then `eof` (on every later call), while the write side stays usable until `net-close` or a failure; that `eof` is not the operation's terminal result, which is elected only when both directions have ended, on a failure, or at `net-close`. Once a READ-ENDED stream has reported `eof`, later `net-recv` calls keep returning `eof` even if a later write failure elects a failed terminal result, which `net-send`, `net-poll`, and `net-close` return. v1 has no half-close call. A stream handle therefore keeps TWO result slots: its open result and its terminal result. Cleanup is CLAIMED under the guards by the section that moves a record to `CLOSING` (or by the last token owner to release) and EXECUTED by the broker loop outside every lock, so no call ever waits for a close.

- **`NetOk`:** the operation reached terminal completion
- **`NetPending`:** the operation is in progress; the caller polls its handle
- **`NetErrCall`:** THIS call failed and the operation continues with no reservation, charge, or milestone of this call remaining (for example `ERR_SIZE` for a too-small `udp` receive buffer, which keeps the datagram); the only state such a call may leave is a dependency addition and an applied merge (`K17`), plus interface-level effects such as an ARP request
- **`NetErrClean`:** the first hop failed before `M1`; no slot burned, no ledger charged, zero bytes submitted toward the destination (the certified resolver may have received the authorized, provenance-checked name)
- **`NetErrReset`:** some hop passed `M1`, no hop reached `M2`, and terminal completion was not reached; burns are kept, ledgers refunded, connections closed and scrubbed
- **`NetErrIndeterminate`:** some hop reached `M2` and terminal completion was not reached; the peer may have acted on any claimed byte; callers reconcile (flows: `idem-key`, Section 4.4) before re-issuing. EXCEPTION: the FIXED merge-failure result of Section 4.1 (`code = "quarantined"`, milestone `0`) is `NetErrIndeterminate` whatever the operation's progress, so it never tells whether any peer received bytes; it is also what `net-close` and `T1` step 1 return when their merge fails

- **Later hops**: after a complete 3xx, any failure of the next hop BEFORE its `M1` (policy refusal at its `S1` or, without a query, at its `S4`; resolution failure; timeout; rate limit) makes the 3xx the final hop: `NetOk` with `code = "redirect_not_followed: <reason>"` (Section 6.4). A failure after the next hop's `M1` yields `NetErrReset` or `NetErrIndeterminate` by the table.
- **Cancellation**: `net-close` on an unfinished operation aborts it with `code = "cancelled"` and the result the table assigns at that point.
- **Publication (`K17`)**: the broker loop publishes every outcome other than an `S0` validation failure (including an `S1` denial), every response head, and every received unit into the operation's handle through the publication transaction of Section 4.1, which applies its class's predicate, checks the recipient's generation, and merges by the operation's accumulated dependency set; callers read only published results: `net-poll` changes nothing (except the `T1` finalization of Section 6.6), and `net-recv` only removes already-published bytes from the handle. Timing of outcomes remains a stated side channel.
- **`T1` exception**: `T1` has no broker loop for UDP: `net-open` of a `udp` endpoint completes in the call (`NetOk` with the handle; the open result is that direct return and is not retained, so `net-poll` on a `T1` endpoint returns its stored terminal result if there is one, FINALIZES the endpoint if it finds it invalidated (Section 6.6), and otherwise returns `NetOk` with milestone `M1`), `net-send` runs synchronously as the ONE transaction of the `T1` send table (Section 6.6), and `net-recv` copies the held datagram (Section 6.6); every result is written into caller-provided result memory, so the service path allocates nothing (Appendix A.6); every other rule of this section applies.
- **Sequencing**: on real backends the kernel state is shared memory under the lock hierarchy of Section 4.1 and the broker loop is a kernel thread (on `host` and `browser-live`, the bridge's own loop), so every call and every loop step is one critical section ordered by those locks. In the pure reference model (`OsDriver.trap` is a function of the threaded kernel state), the broker loop is an explicit `net-step` driver operation that advances ONE operation by one step, so every state change is a step of the same totally ordered state sequence.
- `quarantined = true` is reported whenever the operation triggered or observed network quarantine.

- **`net-request`:**
  - **`NetOk` means:** (on `net-poll`) terminal completion; the whole body has been published
  - **How later failures surface:** through `net-poll` and `net-recv` on the handle
- **`net-open`:**
  - **`NetOk` means:** (on `net-poll`) the stream is `READY`
  - **How later failures surface:** through later calls on the handle
- **`net-send`:**
  - **`NetOk` means:** the bytes were RESERVED (not yet claimed); the reservation, the merge, and this direct result are ONE section (a merge failure refunds the reservation before any claim can see it), because its accepted count reflects the peer's pacing; on `T1`, the synchronous exception, `NetOk` means the datagram was POSTED
  - **How later failures surface:** a later claim failure is reported by the next `net-send`, `net-recv`, `net-poll`, or `net-close` on that handle: `NetErrReset` if no unit of the connection was ever claimed, else `NetErrIndeterminate`
- **`net-recv`:**
  - **`NetOk` means:** at least one published byte copied out; or zero bytes with `code = "eof"` once the body or stream has ended CLEANLY and every published byte was read (and again on every later call; after a failure the terminal failure is returned instead, never `eof`, except on a READ-ENDED stream that already reported `eof`, which keeps returning it); zero bytes with `code = "pending"` is `NetPending`; for `udp`, a buffer smaller than the next datagram is `NetErrCall(ERR_SIZE)` and the datagram stays queued (on `T1` until a successful receive or its 100 ms hold expires)
  - **How later failures surface:** published bytes stay readable after completion and after an invalidation; the terminal result is returned by the call that observes it
- **`net-poll`:**
  - **`NetOk` means:** returns the published outcome (the open result, or the terminal result once published) and, once published, the `NetResponseHead`; it never changes state (in particular it never sets the `eof`-observed state; only a `net-recv` that reports `eof` does), except on `T1`, where its result selection may FINALIZE an invalidation (Section 6.6)
  - **How later failures surface:** none
- **`net-close`:**
  - **`NetOk` means:** if a terminal result is already published, `net-close` returns THAT result (so `NetOk` exactly when it was a clean completion); otherwise `NetOk` only for a stream with no claimed unit outstanding (the open result alone does not qualify)
  - **How later failures surface:** otherwise the operation's result at that point with `code = "cancelled"`, produced by the sanitized terminal publication before it is returned; `net-close` first cancels the `OpRecord` (Section 4.1) and is, with domain death, the ONLY event that releases a handle, its published results, and its unread bytes

### 4.3 Outbound Request Lifecycle (`net-request`, `net-open`)

- **`S0`:**
  - **Action:** FIRST look up the named slot under `NetDeliveryGate` shared and then `NetSlotLock` shared (a read-only lookup that detects nothing) and confirm that it belongs to the caller's live `(boot_id, dom_id, domain_gen)`: a foreign, stale, or unknown slot ID returns ONE uniform `NetErrClean(ERR_RIGHTS)` before any slot field is used in a caller-observable check (the lookup grants no dispatch authority; `S1` re-checks liveness and policy); this ownership-first lookup precedes every slot-field use of EVERY call that uses a slot as the CALLER'S OWN authority (`net-request`, `net-open`, `net-flow-export` before its `F0`, `net-admin`, `net-drop`, and the parent slot of `net-derive`), while `net-revoke`, which may name another principal's slot, has its own guarded lookup (Section 4.9); the same lookup COPIES every immutable slot input that staging uses (the body and head limits, `max_redirects`, the scheme and method masks), and staging reads only that copy, which confers no authority (`S1` looks the live slot up again), so no reclaimed slot storage is ever read; then canonicalize the URL (`os_net_url`, Section 5.1) and apply the special-use name rule; for `net-request`, validate the method, caller headers, and body length and, on `host` and `mock`, serialize the whole request (Section 6.4; on `browser-live` the call stages only the structured fields and the body, and `B1` constructs the `Request`), all as SPECULATIVE staging charged to the staging budget (Section 4.6); a head larger than the 32 KiB TX framing budget or a body larger than `max_req_bytes` fails here, before anything is burned; then ONE guarded ADMISSION section (`NetDeliveryGate` shared and `NetSlotLock` shared) re-checks the caller's live `(boot_id, dom_id, domain_gen)` against the live principal table (where domain death is published under exclusive `NetSlotLock`) and atomically installs the handle, its `OpRecord`, and its credits, or, if the generation died, returns every speculative credit; then return `NetPending` and the handle (everything after `S0`, including `S1`, runs in the broker loop and is published); the same admission rule applies to `net-open`, `net-flow-export`, `net-admin`, and `browser-live`
  - **Section:** admission
  - **Failure result:** `NetErrClean(ERR_ARG / ERR_SIZE / ERR_QUOTA / ERR_LIMIT / ERR_RIGHTS)` returned synchronously
- **`S1`:**
  - **Action:** Name gate; create a `ResolveRecord` when `needs-query = 1` (at most 2 in flight per domain generation)
  - **Section:** name gate
  - **Failure result:** `NetErrClean(ERR_RIGHTS / ERR_REVOKED / ERR_STALE / ERR_STATE / ERR_LIMIT)`, published
- **`S2`:**
  - **Action:** Phase-wise `H-DNS` claims and the exchange on the record's own transport (Section 5.3)
  - **Section:** `H-DNS`
  - **Failure result:** `NetErrClean(ERR_ENOENT / ERR_NET_PROTO / ERR_NET_TIMEOUT / ERR_LIMIT / ERR_RIGHTS)` (delivered, `K17`)
- **`S3`:**
  - **Action:** Classify EVERY accepted address; select the route (Section 5.4) and record `(ifc_id, ifc_epoch, next_hop, src_addr)`; apply the effective-zone rules and the strict all-answers rule; select the first answer (all SPECULATIVE pure computation); then, in one short gated step, re-check `source-live` over the requesting SLOT (slot, ancestors, lease, quarantine, interface; the source of a cache use is the slot and the cache entry's ticket, not the `ResolveRecord`, which is `CLOSING` after its handoff), the answers' source tickets, and, for a cache hit, the entry's ABSOLUTE expiration against a FRESH clock sample (an entry that expired meanwhile is a miss and goes back through the name gate and query admission), and then install the `RESOLVER` dependency and the immutable ingress element before releasing the guards; if authority was lost first, the speculative answer is discarded without being used and without adding any dependency (Section 5.3)
  - **Section:** none for the speculative part; `NetDeliveryGate` shared, the `OpRecord` barrier, and `NetSlotLock` shared for the gated step
  - **Failure result:** `NetErrClean(ERR_RIGHTS: zone / no_route)` (delivered)
- **`S4`:**
  - **Action:** Commit (Section 4.1); install the record (`M1`)
  - **Section:** commit
  - **Failure result:** `NetErrClean`
- **`S5`:**
  - **Action:** `host` only: `H-DIAL` claim, then connect to the literal and run the TLS handshake with SNI = canonical DNS host (Section 6.2); a native `udp` endpoint has no `S5` or `S6` and is `READY` at `S4`
  - **Section:** `H-DIAL`
  - **Failure result:** `NetErrReset(ERR_NET_RESET / ERR_NET_TIMEOUT)`, scrubbed (delivered)
- **`S6`:**
  - **Action:** `host` only: the guarded `CONNECTING -> READY` section of Section 4.1 with the session gate `os-net-session-ok` (`K10`), including the `K15` key check
  - **Section:** `S6`
  - **Failure result:** `NetErrReset(ERR_RIGHTS: tls_identity)`, scrubbed (delivered)
- **`S8`:**
  - **Action:** TX: the pre-serialized head is one unit against the 32 KiB framing ledger; body units of at most 65,536 B count against `max_req_bytes`; each unit is reserved and then claimed; the first claim is `M2`
  - **Section:** app TX, `H-TX`
  - **Failure result:** before `M2`: `NetErrReset`; after: `NetErrIndeterminate`
- **`S9`:**
  - **Action:** RX units through the publication transaction; informational heads, the response head, chunk-size lines, extensions, delimiters, and trailers count against a 262,144 B framing ledger, the body against `max_resp_bytes`; terminal completion is `M3` of the final hop
  - **Section:** delivery
  - **Failure result:** before `M2`: `NetErrReset`; after: `NetErrIndeterminate`

- There is no connection pooling in v1: every request uses a fresh connection and a fresh commit; a redirect's next hop does not start its `S4` until the previous hop's transport has retired and its ledger charge has been refunded, so a `max_conns = 1` cap can follow a redirect.
- **Revocation tail (`G8`)**: revocation, lease expiry, quarantine, or interface reset marks every affected record `closing` (unsent units discarded, `acr-tls-close-scrub` on `host`, nothing further emitted on native). Per record, the only bytes that can still leave after the linearization point are those whose claim preceded it: for a `ResolveRecord`, its claimed phase of the resolver exchange (Section 5.3; DoH: the TCP handshake, one ClientHello of at most 2,048 B including the hybrid key share, the client Finished flight with an empty client Certificate if the server requests one, one request of at most 1,024 B of head plus at most 512 B of query in TLS records, and `close_notify`; DNS over UDP: one query datagram of at most 512 B per claimed attempt); for a `host` `ConnRecord`, the claimed transport handshake (SYN, ClientHello with the authorized SNI, key shares, never application bytes because `S6` re-checks), one claimed unit (at most 65,536 B of payload or one framing unit; on `host` a claim waits until the writer holds no unwritten unit, so at most one unit is ever inside the adapter), and bytes already inside the transport (`host`: the host socket send buffer, bounded only by the host's configuration, which a deployment certifies in its host egress policy; `native`: datagrams whose posts the driver accepted before the linearization point, bounded on the BROKER side by the interface's TX credits (3 on `T1`, 64 on `native-vmm`, 256 on other `T2` native interfaces) until their TX completion, plus, on the DEVICE side, any already-completed frame still in a device queue, bounded only by the frame driver's completion-after-emission or drain-bound qualification (Section 7.1); retirement disposes of them if the interface is reset). After the linearization point the broker DISPATCHES nothing new: apart from the physical invocation of a read whose permit was already DISPATCHED before the linearization point (Section 4.1; an admitted but undispatched permit loses to the invalidation and is abandoned, and no further permit is granted), on `host` it issues only the `close_notify` of `acr-tls-close-scrub` (cleanup), while the host's TCP stack may still retransmit bytes already written and send its own FIN or RST for that socket (host TCB); native sends nothing. Every one of them passed its check before the linearization point.
- **Provenance raise during `S8`**: later reservations fail with `ERR_RIGHTS`; units reserved before the raise may still be claimed, because they were reserved before the domain observed the raising data (both serialize on `DomainProvLock[dom]`) and are immutable; the claim re-checks authority and liveness, not provenance (a REQUEST unit's provenance is fixed at its reservation). FLOW units differ: their joint claim re-checks provenance too (Section 4.1), because their bytes are AlienFS data, not caller data.

### 4.4 AlienFS `flow-export` Composition (`net-flow-export`)

**AlienFS prerequisite (amendment requested from the `afs-2` owner; until it lands, and until the `N17` bridge of track `anet-2` is on `main`, `net-flow-export` returns `ERR_NOSYS` and AlienNet accepts no AlienFS export of any kind, so any AlienFS bytes that reach a network do so only as caller-sourced bytes through a TX reservation after the caller observed them under AlienFS's own read and merge rules)**: (1) an export stream, distinct from the `fs-read` stream: `fs-export-open(obj_cap, req_sink = 16, expected)` (where `expected` is the preflight snapshot's `(space_id, obj_id, cid, obj_size)`) is called only by the broker inside `F2` with the joint section's guards held, compares the current object with `expected` BEFORE it allocates or burns anything and refuses on any difference, performs only in-memory changes, acquires no rank-9 lock (`AOSK`, `Log`), never waits, and never calls `enter-quarantine` itself; it evaluates `os-acc-flow-allowed-core` through `os-acc-check-flow`, allocates an export `StreamHandle` `(slot_id, slot_epoch, oneshot = 1, boot, owner, gen, space_id, obj_id, obj_epoch, policy_epoch, cid, anc_slots, export_sink = 16, obj_size, obj_cls, obj_owner, origin_foreign, obj_sinks)` (with AlienFS's authoritative `origin_foreign`; `obj_size` is the pinned version's exact size) and only then burns the `ONESHOT` `ObjectCap` (no `slot_epoch` bump); the export stream's live `s_scope_ok` checks `(cap.sink_mask & 16) = 16` and `(obj.allowed_sinks & 16) = 16` instead of `SINK-LOCAL`; it performs NO `os-acc-hwm-next` merge on the caller (the caller never observes the bytes); `fs-export-read` returns the next chunk verified against the pinned `cid`; revocation of the picker cap or any ancestor, erasure, policy-floor changes, and AlienFS quarantine drain export streams exactly like read streams, and that drain never waits for a broker worker while holding a guard the worker needs (`F5a` holds no network lock, and joint sections never wait); (2) for EVERY authority input of `os-acc-check-stream-chunk` on an export stream (each ancestor hop word, including the expiry and death of ancestors owned by other domains, owner generation, policy epoch, object epoch, lease, and the combined quarantine predicate), the amendment names the AlienFS guard that serializes its changes against a holder of shared `DeliveryGate` plus the target `SpaceCommitBarrier`, which is exactly what the joint sections hold (AlienFS Section 1.2 makes that pair the irrevocable delivery reservation point); (3) `fs-quarantine-latch`, which sets `store.quarantine_pending` (so AlienFS's combined predicate fails) without finalizing and without taking any lock, for use while network locks are held, and returns whether THIS caller changed it from `0` to `1` (the winner owns AlienFS finalization, Section 4.7); (4) ONE latch election for AlienFS, separate from DURABLE work: the RAM latch is elected once (every AlienFS finalizer entry path, including a caller that already holds exclusive `DeliveryGate`, which after winning may finalize under that held gate as AlienFS's path (a) does, the durable emergency path, and LRU and mount repairs, finalizes the RAM latch only if it wins that same compare-and-set); EVERY caller that needs durable work (the `AOSB.flags bit2:emergency_quarantine` marker on security-reserve exhaustion, whether before or after its operation's commitment point, or `repair_pending`) REGISTERS that obligation in AlienFS's obligation set before it releases its guard, whatever its election result; the obligation set always has exactly one owner: the election winner drains it and, when it finds it empty, marks it `IDLE` in the same atomic step; a registrant that finds it `IDLE` becomes its owner and drains it the same way; the owner enters the durable path in a FRESH lock context in AlienFS order (`StoreCoordinator`, then exclusive `DeliveryGate`; only a qualified AlienFS-only owner that already holds exactly those guards, plus at most the target `SpaceCommitBarrier` it acquired after them (as `fs-wipe-dek` does), may reuse them), and every registrant RELEASES its own guards (including `StoreCoordinator`) before it waits for its obligation's result, so the owner can always take them; the initiating operation and its emergency marker have SEPARATE results: the operation returns its own outcome (a pre-commit loser fails, a post-commit loser returns `FsCommittedRepairPending` or `FsErrIndeterminate`), while the marker's result (persisted only after both mirrors verify, otherwise AlienFS's explicit `emergency_quarantine_unpersisted` with its reboot interlock engaged) is delivered to the registrant that needed it, which waits for it outside every guard; and a worker that owns a staged export relinquishes it (closes the export stream without waiting) before any drain that would wait for that worker; (5) ONE sink-16 egress path: AlienFS's own direct and deferred `flow-export` toward `SINK-NET-EXTERNAL` (AlienFS Section 3.2) performs no handoff of its own and is denied (`ERR_RIGHTS`) unless it is the `fs-export-open` call that the broker makes inside `F2`, and AlienFS's remote sync (AlienFS Section 4.3: `os_fs_sync` listeners and its manifest, Merkle-node, and blob exports under a `SyncCap`) is disabled on every boot that enables AlienNet, so `K1` holds across both subsystems for EVERY AlienFS network handoff; (6) picker leases sized to the object: 60 s plus 1 s per 64 KiB, at most 600 s; (7) egress checked per AlienNet RESERVATION UNIT (at most 65,536 B, Section 4.1) rather than per frame, which AlienFS's "every outbound frame/packet" rule is amended to accept; (8) `os-acc-check-flow`'s typed wrapper, run in a guarded AlienFS preflight section (shared `DeliveryGate`, the target `SpaceCommitBarrier`, and `DomainProvLock[caller]`), also returns, as an AlienFS-OWNED type (which `os_net_flow_exec` translates into AlienNet's `FlowPreflight`), the picked object's preflight snapshot `(space_id, obj_id, obj_cls, origin_foreign, obj_sinks, obj_owner, obj_size, cid)` and the picker cap's owner- and generation-checked projection `(cap_kind, cap_flags, cid_pinned)` from the same evaluation (and returns no snapshot when it denies), so that object-dependent preflight checks run on it and their results can be labeled (`F1b`); the loop takes the target Space guard named by the opaque GUARD LOCATOR that `F0`'s `FsOwnerLookup` returned (AlienFS derives it from the picker cap's own `space_id`, never from object metadata, and binds it to the slot, its epoch, and the principal), BEFORE ranks 5 to 8, and the wrapper re-validates, after that guard is held and before it inspects the object or any key is reserved, that the binding still holds (a stale locator, for example after the picker was retired between `F0` and `F1b`, is the same opaque `flow_refused`). AlienFS also provides a non-waiting OWNER LOOKUP that says only whether a named cap is a live cap of the caller's generation (and returns the opaque guard locator), and a per-chunk EXPORT-STREAM CHECK (`FsChunkCheck`) with the same contract as `fs-export-open`: in memory only, no rank-9 lock, never waiting; `F0` calls it synchronously in the call, after the `S0` lookup has released its locks and before admission, holding NO AlienNet lock (AlienFS ranks 1 to 3 precede rank 5). AlienNet reaches the export-stream operations only through typed `FsExportCmd` commands (`FsOpen`, `FsRead`, `FsClose`, `FsLatch`) (plus `FsOwnerLookup` for `F0`, `FsPreflight` for `F1b`, and `FsChunkCheck` for `F5b` and every joint `H-TX` claim, the `F4` head's included) that the PURE transitions of `os_net_flow` and `os_net_core` emit as data and the effectful executors run: `os_net_flow_exec` against AlienFS's amended store, passed to the flow-capable entry point of `os_net_host_loop` as a direct function parameter, and `os_net_mock` against a simulated store (so flows work on `mock`); the LOOP holds the joint guards, runs a command that belongs inside a joint section synchronously in that section, and feeds its typed result back into the pure transition in the same section (never an asynchronous round trip), so a pre-amendment image links no amended AlienFS call: `FsOpen` and `FsLatch` inside the joint section (non-waiting), `FsRead` and `FsClose` outside every network lock.

Inputs: `fs_obj_cap` (an AlienFS `ObjectCap`), `net_cap` (a `NET-ENDPOINT` holding `NET-OP-FLOW`), `url`, which must equal `https://<host>[:<port>]<flow_path>` of the grant, and an optional `retry-of` key. Flows carry no caller-supplied bytes, headers, credentials, or redirects; the caller gets a POLL-ONLY flow handle (no stream I/O on it).

- **`F0`:**
  - **Action:** Without an `FsExportCmd` executor (the pre-amendment hosted root), return `NetErrClean(ERR_NOSYS)` at once; otherwise, after the `S0` ownership lookup of the NetCap, the AlienFS OWNER LOOKUP of the named picker cap (the `FsOwnerLookup` command) (amendment item 8: only whether it is a live cap of the caller's generation, no shape or object metadata), so an unknown, stale, or foreign picker reference is refused before any resolver dispatch; then reject any query or fragment in `url` BEFORE canonicalization (which would strip a fragment), then canonicalize it and apply the shared special-use name refusal of Section 5.1, all before `S1`, so a special-use name causes no resolver claim
  - **Failure result:** the opaque `NetErrClean(ERR_RIGHTS)` with `code = "flow_refused"` for the picker lookup; `NetErrClean(ERR_ARG)`
- **`F1a`:**
  - **Action:** Object-INDEPENDENT preflight without burning: the GRANT half of the pairing through `os-net-flow-pair-ok` with `net-req-sink = 16`, `obj-size = 0`, and the picker half fixed to its required values (`fs-cap-kind = 2`, `fs-cap-flags = 3`, `fs-cid-pinned = 1`, `fs-req-sink = 16`), so `F1a` never reads the named AlienFS cap and its result depends only on the caller's own, ownership-checked NetCap (zone-independent, so no name is disclosed for a malformed flow); then `S1..S3` with `req-op = 2`; reserve a head buffer sized for the maximum field sizes (the grant's host with its `:<port>` suffix if non-default, its path, a 20-digit `Content-Length`, a 32-character key) and framing CAPACITY for it, both held on the operation's `OpRecord` and bound to the `OpRecord`'s generation (the single-use claim ticket itself is issued only by `F4`'s guarded framing admission); for a new intent, draw the 16-byte nonce, and for every flow the 32-byte TLS seed of its `F3` connect (Section 6.2, held on the `OpRecord` and spent exactly once), from the entropy module outside every lock (an entropy failure ends the flow with `NetErrClean(ERR_STATE)`, before anything is burned)
  - **Failure result:** `NetErrClean` (purely local, or resolver-dependent after `S1`)
- **`F1b`:**
  - **Action:** Object-DEPENDENT preflight, as ONE joint section that holds the AlienFS preflight guards (shared `DeliveryGate`, the target `SpaceCommitBarrier`) and then `NetDeliveryGate` shared, the operation's `OpRecord` barrier, exclusive `NetSlotLock`, and `DomainProvLock[caller]` (ranks 2, 3, 5, 6, 7, 8): FIRST the live NetCap and operation, before any object is inspected or any key state changes (`os-net-cap-live-p` over the slot and the operation not cancelled; a failure is the broker-generated outcome, published here and merged by the accumulated set as it stands, which contains no `OBJECT` yet); then `os-acc-check-flow(req_sink = 16)` returns the preflight snapshot (amendment item 8) or denies (an OPAQUE `flow_refused`, Section 4.1); `os-net-flow-pair-ok` runs again with the snapshot's `obj_size` and the picker half from the snapshot's owner- and generation-checked cap projection (an unknown, stale, or foreign picker reference is the same opaque `flow_refused` as any other denial); then ONE issued-key transition, bound to this operation's generation (the nonce for a new intent was drawn from the entropy module BEFORE the section, outside every lock; if the entropy module failed, the flow already ended with `NetErrClean(ERR_STATE)`): a new intent moves a `FREE` entry to `RESERVED`; an accepted `retry-of` moves the matched `PUBLISHED` entry to `RESERVED` and reuses its nonce (a retry matches the entry's OBJECT IDENTITY `(space_id, obj_id)` from the snapshot and its pinned version `cid`, plus the method and destination; the lookup cases are DISJOINT and checked in this order: a `retry-of` whose key names NO entry at all (never issued in this generation, or evicted) fails with `ERR_STALE`, and only then does the caller omit `retry-of` to start a new intent; a key that names an entry whose identity tuple (object, `cid`, method, destination) DIFFERS from the snapshot's fails, terminally, with the opaque `flow_refused` (labeled like every `F1b` result); only a MATCHING entry that is `RESERVED` or `IN-FLIGHT` (still uploading, or its transport still retiring after a visible terminal result) fails with `NetErrClean(ERR_STATE)` and `code = "retry_busy"`, which means: retry later with the SAME key, nothing is burned and the new picker is untouched). An authorized snapshot adds `OBJECT` to the operation's dependency set; a failure is published INSIDE this section, merged by that set (so with the object label, and with the ingress classification if `F1a` used resolver data); a success is PRIVATE
  - **Failure result:** `NetErrClean` (object-dependent, labeled) or the opaque `flow_refused` (merged by the set as it stood: without an object label for an `os-acc-check-flow` denial, with it for a wrong-identity retry, whose snapshot was already authorized)
- **`F2`:**
  - **Action:** Joint commit (Section 4.1): live `os-net-flow-allowed-core` with the preflight `obj_size` (a failure here, caused by a revocation, a lease expiry, or a provenance raise, is a broker-generated outcome such as `revoked`, merged with the accumulated set); recorded route and `ifc_epoch` unchanged; the SOURCE TICKET of every resolver answer consumed still valid (Section 5.3); the `RESERVED` entry still valid; compute the idempotency key (pure, over the nonce and the picker cap's pinned `cid`); allocate the `ConnRecord` and transport instance and charge ledgers; call `fs-export-open` with the preflight snapshot as its `expected` argument (it compares the current object with it BEFORE it allocates or burns anything; a refusal concerns the CURRENT object state and is published as the opaque `flow_refused`, the network allocations are undone, and the entry returns to `FREE` or `PUBLISHED`; no fallible check follows its burn); record ONE snapshot in the `ConnRecord`: the stream's pinned `cid` (equal to the cap's) and `obj_size` (equal to the preflight's), its CURRENT `obj_cls`, `obj_owner`, `origin_foreign`, and `obj_sinks` (AlienFS returns this stream snapshot; the broker composes the `FlowSnapshot` with the grant's method, exact host, single port, and path); the FLOW label is the composition of the preflight and current provenance merges (Section 4.5), so a metadata change between `F1b` and `F2` can only tighten it; then, with infallible writes only, build the flow head into the buffer reserved in `F1a` and move the entry to `IN-FLIGHT` (`M1`). The key is NOT published here: it becomes visible only inside a FLOW-labeled publication (every outcome after `F2` carries the FLOW label), so the key's object dependence is always labeled and no early key publication closes egress before `F4`. The key, the head, and every chunk check use only that snapshot, and the FLOW label is the composed object element on the `OpRecord` (`obj-hwm`, `obj-fhwm`, `obj-sinks`), copied into the `ConnRecord`'s `flow-hwm`, `flow-fhwm`, and `flow-sinks`. Flows are never `ONESHOT` (boot grants never are, and `ONESHOT` children are `REQUEST`-only), so no NetCap is burned
  - **Failure result:** `NetErrClean` (nothing burned; every reservation and pin released)
- **`F3`:**
  - **Action:** `S5`, then `S6` as a PRIVATE transition (no open result is published or merged for a FLOW)
  - **Failure result:** `NetErrReset` (the picker grant is consumed; the user re-picks)
- **`F4`:**
  - **Action:** The head built in `F2` by the validated flow-head serializer of `os_net_flow` (Section 6.4): `<PUT or POST> <flow_path> HTTP/1.1`, `Host`, `Content-Length: <obj_size>`, `Content-Type: application/octet-stream`, `Idempotency-Key: <idem-key>`, `Connection: close`; `F1a` only RESERVED head memory and framing capacity, and here, with the connection `READY`, a guarded FRAMING ADMISSION charges the framing ledger (not `max_req_bytes`) and issues the actual single-use claim ticket; its joint `H-TX` claim, with all the joint rechecks, is `M2`
  - **Failure result:** as `S8`
- **`F5a`:**
  - **Action:** Per chunk, under AlienFS locks only: `fs-export-read` (AlienFS may perform media I/O; no network lock is held) into the connection's staging buffer of at most 65,536 B, dispatched only when that buffer is `FREE`, that is, after the previous chunk's LAST write call has returned (a claimed unit keeps its backing until then)
  - **Failure result:** abort
- **`F5b`:**
  - **Action:** Joint chunk reservation against the payload ledger (`max_req_bytes` counts only object bytes), then a joint `H-TX` claim that re-runs the export-stream check (`FsChunkCheck` again), AlienFS egress, and live-provenance checks; a revoke, erase, policy-floor change, lease expiry, quarantine, or provenance raise before the claim stops the unit
  - **Failure result:** abort
- **`F6`:**
  - **Action:** `S9` for the response head, with every head-parse check of Section 6.4 (including the body-framing checks: a final head whose `Content-Length` FRAMES A BODY and exceeds 64 MiB is `ERR_NET_PROTO`; a `304` carries only a representation length), but EXEMPT from the non-candidate rule that applies `max_resp_bytes` to declared sizes, since a FLOW reads no body (only the 64 MiB parser ceiling applies, and only to a `Content-Length` that frames a body: a FLOW `304` carries a REPRESENTATION length, bounded only by `http1`'s integer bound, as for every `HEAD` and `304` response, Section 6.4); the status is ELECTED (Section 4.1, completion ordering) only after a COMPLETE, valid, FINAL (non-informational) head, and the connection is then closed: body BYTES already returned with the head's own read are ignored, and no further read is admitted; the caller receives ONLY the status, published with the FLOW label of Section 4.5 (`NetOk` once that status is elected); 3xx is never followed
  - **Failure result:** as `S9`

- **Abort**: discard staged bytes, close the export stream and the connection (scrub); `NetErrIndeterminate` once `M2` was reached, else `NetErrReset`.
- **Issued-key table**: one table per domain generation, owned by the broker and changed only under `NetDeliveryGate` shared and exclusive `NetSlotLock`; each entry stores the key, the nonce, `(space_id, obj_id)`, `cid`, the method, and the destination. Transitions: `FREE -> RESERVED` (`F1b`, new intent) or `PUBLISHED -> RESERVED` (`F1b`, retry); `RESERVED -> IN-FLIGHT` (`F2`); `RESERVED -> FREE` or back to `PUBLISHED` (failure or `net-close` before `F2`); `IN-FLIGHT -> PUBLISHED` (when the flow's transport has retired, on every path). Only `PUBLISHED` entries are evicted (oldest first).
- **Idempotency key** (computed before any burn): `idem-key = hex(SHA-256("AOSN1-IDEM-V2" || nonce[16] || u64_le(dom_id) || cid[32] || u8(flow_method) || enc_str(host) || u16_le(port) || enc_str(flow_path)))[0..32]` (vector A.3.6). A new intent draws a fresh nonce, so two deliberate uploads of the same object get different keys. A retry is identified by the same OBJECT identity `(space_id, obj_id)` and pinned version `cid` and the same destination, not by content equality (two objects can share a `cid`). Because the first picker grant was burned at `F2`, a retry needs a NEW pick of the same object; it passes `retry-of = <previous idem-key>`, and the broker accepts it only if its issued-key table holds that key as `PUBLISHED` for the same `(dom_id, space_id, obj_id, cid, method, host, port, flow_path)` and the new picker cap names the same object and pins the same `cid`; the retry then reuses the stored nonce and carries the same key and no application-chosen bytes. The table holds 64 entries per domain generation (if no entry is `FREE` or evictable, a new intent fails with `ERR_LIMIT`) and is volatile: after eviction, domain respawn, or reboot, `retry-of` fails with `ERR_STALE` and the caller must start a new intent with a new key, while a `retry_busy` answer to a `retry-of` (keyed on that code, not on the generic `ERR_STATE`, which an entropy failure also returns) means the entry is still busy and the caller retries LATER with the same key (so deduplication is kept). The key is returned in every FLOW-labeled outcome after `F2`. Server-side deduplication scope and retention are the server's contract.
- **Picker lease**: the export stream checks the picker cap's lease on every chunk (AlienFS `A16`), so the picker sizes the lease to the transfer (amendment item 6): 60 s plus 1 s per 64 KiB of the object, at most 600 s (a 16 MiB object gets 316 s); an expiry mid-transfer aborts with `NetErrIndeterminate`.
- **Guaranteed**: at most one authorization per pick; only the picked object's bytes, verified per chunk; per-unit linearization against AlienFS and AlienNet revocation, quarantine, and live provenance up to the claim (an AlienFS quarantine or invalidation stops every flow's OBJECT-DEPENDENT bytes at the joint claims: the head, which carries the size and the key, and every chunk; network-only phases (resolution, dial, handshake) may still start afterwards, and they disclose only the grant's certified host name to its certified resolver and a TLS handshake toward the certified destination, none of which depends on the object); the exact certified destination, method, and path. **Not guaranteed**: exactly-once remote storage; secrecy of the outcome channel (the destination sees the object and chooses the status and its timing, so the outcome is labeled as derived from the object, Section 4.5).
- **Loopback flows** are not supported in v1 (`os-net-flow-pair-ok` requires sink `16`).

### 4.5 Ingress Provenance, FLOW Labels & DMA Exclusion

- **Remote peers** (`ZONE-LAN`, `ZONE-PUBLIC`; the only zones v1 grants hold): before the receiver observes ANY peer-derived byte, header, status, or outcome, the publication transaction calls AlienFS `os-acc-hwm-next(cur_hwm, cur_fhwm, cur_sinks, obj_cls = ingress_cls, origin_foreign = 1, obj_sinks = ingress_sinks, caller_dom = recv_dom, obj_owner = recv_dom)` under `DomainProvLock[recv_dom]`; by AlienFS `A15`: `new_hwm = max(hwm, ingress_cls)`, `new_fhwm = max(fhwm, (ingress_cls >= 2 ? ingress_cls : 0))`, `new_sinks = sinks & ingress_sinks`.
- **Grant-assigned classification only**: a grant with `ingress_cls >= 2` is a certified "intranet read-only" mode (after the first merged result, that is, the first PUBLISHED result whose dependency set contains `RESOLVER` or `PEER`; successful answers are private and do not count, the domain's IPC, loopback, and network egress close for that generation; a local pre-commit denial does not trigger it); peers cannot trigger it.
- **FLOW label** (a policy of its own, deliberately NOT the `fs-read` label): the status, success or failure, and timing of a flow are chosen by a destination that has seen the object, so the publication transaction merges each FLOW outcome by the operation's ACCUMULATED DEPENDENCY SET (Section 4.1, the one authoritative rule): with the grant's ingress classification when `RESOLVER` or `PEER` is present, and with the OBJECT label when `OBJECT` is present, which is `os-acc-hwm-next(cur_hwm, cur_fhwm, cur_sinks, obj_cls, origin_foreign, obj_sinks, caller_dom = recv_dom, obj_owner)` over the export stream's pinned `obj_cls`, `origin_foreign` (AlienFS's authoritative value), `obj_sinks`, and `obj_owner`, where `obj_sinks` is the object's own `allowed_sinks`, NOT intersected with the picker cap's sink mask: the outcome carries information about the object, not data released through the cap, so the object's own sink set bounds where it may flow. When `F2` observes current metadata that differs from the preflight, the object label is the COMPOSITION of both provenance merges: `os-acc-hwm-next` applied with the preflight inputs and then with the current inputs, so every input (class, sinks, `origin_foreign`, and `obj_owner`) is taken into account. The object label joins the operation's dependency set when `F1b` authorizes a snapshot (Section 4.1): every FLOW result published after that point (an `F1b` failure, an opaque refusal at `F2`, and every outcome after `F2`) is merged with it, while a result published before it (an `F1a` shape failure, a resolution outcome, an `S4` denial, an `os-acc-check-flow` denial, which authorizes no snapshot) is not. In the flagship (`user_photos`: class `1`, allowed sinks `27`), `alien-pic` keeps sinks `1`, `2`, `8`, and `16` (so its log writes and later uploads still pass) and loses `SINK-IPC-LOCAL` and `SINK-AI-AGENT` for that generation.
- **Invalid merge**: `-1` for in-range inputs drops the delivery and enters network quarantine (Section 4.7).
- **AlienFS freeze gates**: when a merge raises `hwm >= 2` or makes `sinks_ceil != 63`, the publication transaction applies every NON-DMA confinement step that AlienFS requires (Section 1.2 and the delivery rules of Section 3.2 of the AlienFS design: the legacy `os_vfs` ramfs write freeze and any other freeze gate) before the result is exposed; each is a non-waiting flag set under `DomainProvLock[dom]` (`K5`).
- **No IPC relay**: a merge that removes a sink is meaningful only if the domain cannot forward what it received to a second domain whose own NetCap admits egress. Cross-domain aliases of backing pages (for example the shared-frame capabilities of [`docs/ALIEN-OS-SMP-NET.md`](ALIEN-OS-SMP-NET.md) Section 4) cannot be mediated by a merge at all, in EITHER direction and in any order: a non-waiting flag cannot revoke a cached writable mapping, a page that was written and then shared read-only still carries its writer's label, and the reader's provenance would never be merged. v1 therefore EXCLUDES them statically, like `K18`: a delivery-eligible principal shares no backing page with another domain except kernel-certified IMMUTABLE backing (loader-placed code and read-only data that no domain has ever been able to write); AlienOS core refuses every map, transfer, and permission change that would create any other such alias, so data crosses domains only through the mediated IPC paths above (a moved or downgraded alias counts as retired only after an ACKNOWLEDGED TLB shootdown), and mint and derive refuse a target that holds such an alias (a BOOT PREREQUISITE, Section 2.5; a mediated mechanism is deferred). AlienFS's IPC egress gate (`os-acc-check-egress` with `SINK-IPC-LOCAL` at send) and ingress merge (`os-acc-hwm-recv` at receive), and the legacy ramfs freeze, in every direct and staged IPC path, are therefore a BOOT PREREQUISITE: without them no endpoint grant is minted (Section 2.5).
- **DMA exclusion (`K18`)**: no principal that can receive a network delivery (every domain with `net_recv_ok = 1`, including the `timed` service; `kernel` is admin-only and holds no endpoint grant, validator `V7`) holds `dma` authority or ever maps, receives, or holds device-backed memory. "Device-backed" is a designation on the BACKING pages that covers EVERY frame ever exposed to a device: frames the kernel device allocator allocates for rings and buffers, every legacy `dma_alloc_pinned` frame (`ipc-dma-alloc` in `lib/os_ref_ipc.aln`, which today only marks a frame `pinned`; designated AT ALLOCATION, because a driver's later register write that exposes it is invisible to the kernel), and every later device mapping or loan of any frame; it is set BEFORE the first device exposure, changes only under the same lock that orders CPU mappings and transfers of the page, and is cleared ONLY after a CONFIRMED fence (a `fenced` acknowledgment, or confirmed device stop plus a drain-qualified IOTLB invalidation), unmapping from the device, confirmed retirement of every CPU-side alias (the driver's mappings, revoked with a confirmed TLB shootdown), of the driver's workers, and of every IPC reference to the pages, and scrubbing; pages that are `lost`, whose fence could not be confirmed, or that belong to the reference VMM's aperture keep the designation for the rest of the boot. AlienOS core refuses, for such a domain, `dma_alloc_pinned`, `cap_derive` of a `dma` object, and every mapping, IPC move (direct, or staged reserve, commit, and receive, checked at each transition against the backing's current designation), broker forwarding, and reclamation that would hand it device-backed memory (prerequisite, Section 2.5), and, in the REVERSE direction, refuses every device mapping or loan of a page that a delivery-eligible principal can still access or on which it still holds a staged IPC reference or a trap-buffer pin (a device is given only pages from the dedicated kernel device pool, which come ZEROED, or pages that went through an acknowledged CPU retirement from every earlier holder, a revalidation, and a FULL-PAGE SCRUB that is DEVICE-VISIBLE (on a non-coherent platform including the qualified cache maintenance and barrier, the HAL `dma-sync-for-device` step; a zeroed pool page gets the same maintenance before its first exposure), all ordered before any device or driver mapping is installed, and the transition is refused when that cannot be established; a content-preserving loan of a page is not admitted under `K18` and would need its own mediated egress path); boot validation rejects any AlienOS manifest that grants `dma` authority to such a domain or grants `dma` with the derive right to any domain; NetCap mint and `net-derive` refuse any target that holds `dma` authority (the kernel's admin cap is not affected, because `kernel` holds no endpoint grant). `init` never holds `dma`. PERMANENTLY, and not only in the interim, every enabled bus master of a networking boot is QUALIFIED for the boot's whole lifetime (Section 1.3, `K18`): every transition that makes a device DMA-capable is a kernel INTERLOCK refused for an unqualified device before it can issue a DMA transaction (quarantine is never a substitute), no domain gets configuration-space or bus-master-enable authority over an unqualified device, hot-plug ports sit behind a default-deny IOMMU context, and a DMA detected from an unqualified device despite that latches both quarantines (Section 4.7, trigger (vi)). The kernel's own device allocations use that kernel device allocator (not `dma_alloc_pinned`); their mappings belong only to the device context and the NIC driver (`net_recv_ok = 0`), and they are outside `K18`. Until AlienOS core lands, and until this coverage of legacy allocations and both directions of the invariant are verified, the interim default of Section 2.5 applies (no domain holds `dma`). The DMA drain of AlienFS Section 1.2 is therefore vacuous for network deliveries, and no delivery waits for one.

### 4.6 Derivation, Revocation, Ledgers, Leases & Application Policies

- **`net-derive(parent_slot, target_dom, child_spec)`**: under `NetCoordinator`, `NetDeliveryGate` shared, and exclusive `NetSlotLock` (so a derive is ordered against quarantine finalization: its quarantine check and its mint are one section), evaluates `os-net-derive-allowed-core`. In v1, `target_dom` must be the CALLER itself (SELF-derivation, for example a narrowed `ONESHOT` child for the caller's own use): a cross-principal target fails with `NetErrClean(ERR_NOSYS)` before any state change, because installing a child in another principal's slot table is a cross-principal channel (its caller-chosen fields and the slot's existence reach the recipient) whose provenance mediation is deferred (Section 2.5); the cross-principal rules below (registry targets, wildcard delegation, live targets, and the `init` reserve) specify that later use. Only `NET-ENDPOINT` caps are derivable in v1 (`p_kind = 0`); listeners and admin caps are never delegated. The target must have `net_recv_ok = 1` (a certified AOSN1 domain row or the verified installed-application registry below; every other domain has `0`) and must not be `kernel`, `init`, or `timed` (whose role envelope only its certified rows may hold), so a domain certified as network-free (for example `files`) can never hold a NetCap by any path. The child gets a fresh never-reused `slot_id`, `(parent_slot_id, parent_slot_epoch)`, `depth = p_depth + 1`, `grantor_dom = caller`, `net_epoch = live`, `slot_epoch = 1`, `active = true`, zero ledgers, and verbatim copies of `kind`, `tls_mode`, `kex_policy`, `pin_set_id`, `resolver_id`, `ingress_cls`, `ingress_sinks`, `flow_method`, `flow_path`. A `ONESHOT` child is exact-host, `HTTPS`, `REQUEST`-only, with `max_conns = 1` and `max_redirects = 0` (enforced by the root), and authorizes exactly one HTTP exchange. The target's CURRENT generation must be LIVE (checked under exclusive `NetSlotLock` against the live principal table): published and not dead, though not necessarily scheduled yet, so a launcher may spawn a generation held non-runnable, derive its NetCaps, and only then let it run (if a derivation fails, the launcher kills that generation, and domain death releases every derived slot, Section 4.6); and a child may carry a wildcard host pattern only if it is the parent's UNCHANGED wildcard and the target is a certified TRUSTED registry domain (every other child is exact). Because `resolver_id` is copied verbatim, the wrapper also refuses (`ERR_RIGHTS`) a child whose `zone_mask` lacks `2` while its resolver has any `ZONE-LAN` bootstrap address, the derived form of validator `V12`; `H-DNS` re-checks the same eligibility at every resolution.
- **`net-revoke(slot)`** passes `os-net-revoke-allowed-core` (the slot's owner, the owner of a live ancestor with `META-REVOKE`, or `kernel`/`init`); `net-drop(slot)` is the owner's own release. Both run under `NetCoordinator`, `NetDeliveryGate` shared, and exclusive `NetSlotLock` (boot minting likewise holds the gate). Effect per Section 4.1; descendants die through their hop words.
- **Hierarchical ledgers (`K7`)**: a commit charges `+1` to the slot and to every ancestor (at most 8) only if `os-net-quota-admit(active_conns, 1, max_conns)` holds for each; `conn-room` is the minimum headroom over that chain; the `ConnRecord` refunds each charge exactly once at close. Fan-out is bounded by 128 NetCap slots per target domain generation (`target-slots` counts the target generation's OCCUPIED NetCap slot records, live and dead-but-pinned alike, until their reclamation, so the 128-record bound and the reserve below are physical; it counts NetCap slots only; the value equals AlienFS's `ACC-MAX-DOM-SLOTS`, but AlienFS counts its own slots separately); 32 of a target's 128 slots are reserved for derivations by `init`, so other `META-GRANT` holders fail with `ERR_LIMIT` once the target holds 96 slots (a reserve that is DORMANT in v1, where `init` derives nothing, and serves the post-v1 install amendment).
- **Leases**: boot grants have `lease_exp = 0`; a derived child of a leased parent is leased no later than the parent; derivation requires `now_ms >= 1`.
- **Installed applications and update fetchers**: no runtime minting exists outside derivation. In v1, `init` (`2`) holds ZERO AlienNet rows unless the hosted update service is enabled (the certified PRESENCE of the row is that decision; there is no separate enable bit), and then exactly ONE, the boot/package design's certified `update` row (its v1.10): `kind = ENDPOINT`, `op_mask = 1`, an exact host, no `META-GRANT`, `scheme_mask = 1`, a single port `443`, `tls_mode` in `{2, 3}`, `zone_mask = 4`, `max_redirects = 0`, `1 <= max_resp_bytes <= 67,108,864`, `ingress_cls = 0`, and `ingress_sinks = 63` (so its merges never remove a sink), on the `host` backend only; `init` uses it itself, never derives from it, and never calls `net-flow-export` (`ERR_RIGHTS`). Installed applications hold NO NetCaps in v1: `init`'s `META-GRANT` ceiling rows, derivation to installed-application generations, and the installed-application registry as certified spawn policy are deferred with that design's post-v1 install amendment (Section 2.5), whose ceiling rows will then be derive-only (the broker refuses `net-request`, `net-open`, and `net-flow-export` from `init` on such a slot and on every descendant of it that `init` itself holds). v1 has no ephemeral fetch domains.
- **Installed-application domains** (prerequisite, Section 2.5): the spine lead has ratified the ID partition (`1..13` AlienFS registry, `14..17` desktop shell, `32..47` HW-HAL with `timed = 33`, `64..2^20 - 1` installed applications, `>= 2^20` reserved); once the boot/package design's anchored package registry lands as the certified spawn policy for installed applications, the kernel spawns an installed application with `net_recv_ok = 1` exactly when its recomputed AlienNet grants are non-empty; the value is fixed for that domain generation; its trust bit is bound once per `dom_id` and is the same value AlienFS uses for `DomainState.untrusted`; the registry is verified at boot before any spawn; and the wrapper input `target-net-ok` reads `net_recv_ok` from the AOSN1 row for registry IDs `1..13` and from the verified package registry for installed IDs. Until then installed applications hold no NetCap.
- **Resources, owners, and release events** (`T2` and `T3`; `T1` limits are in Appendix A.6). Every record carries a generation; every reference to it is generation-bound; every release, refund, and reclamation is idempotent per generation, so a late completion, a cancellation, or a duplicate refund is a no-op. IDs stay monotonic and are never reused within a boot even though storage is reclaimed.

- **NetCap slot:**
  - **Owner:** holder
  - **Bound:** 1,024 total; 128 OCCUPIED records per domain generation (live, and dead ones still pinned)
  - **Created:** boot mint, `net-derive`
  - **Released:** storage reclaimed once dead (burned, revoked, dropped, or owner generation dead) and no `ConnRecord`, `ResolveRecord`, or descendant references it
- **`OpRecord` (including operations whose visible handle is already released but that are still retiring):**
  - **Owner:** the operation
  - **Bound:** an OPERATION pool separate from the visible handles: 256 per domain generation and 4,096 in total, charged from creation until internal retirement (a new operation fails with `ERR_LIMIT` when the pool is empty)
  - **Created:** `S0` (or the call that creates the handle)
  - **Released:** after `net-close` or domain death, once every worker, reservation, staged allocation, credit, and transport of the operation has retired or returned
- **`ConnRecord` and its transport:**
  - **Owner:** caller
  - **Bound:** 4,096 total; `max_conns` per slot chain
  - **Created:** `S4`, `F2`
  - **Released:** state `CLOSING`, both tokens released, refunds done (`refunded` bit), transport closed and scrubbed (cleanup is CLAIMED by the section that moves the record to `CLOSING` when no token owner exists, otherwise by the last token owner to release, and EXECUTED by the broker loop outside every lock)
- **`ResolveRecord` and its transport:**
  - **Owner:** caller
  - **Bound:** 2 per domain generation; 256 total
  - **Created:** `S1`
  - **Released:** after completion, failure, deadline, or invalidation, once its dispatch owner has returned, its transport is closed and scrubbed, and its slot reference is dropped
- **Queued TX units:**
  - **Owner:** `ConnRecord`
  - **Bound:** 4 units (at most 256 KiB) per connection, COUNTING the one unit inside the adapter
  - **Created:** `S8`, `F5b`
  - **Released:** NOT at claim: a claimed unit keeps its backing and credit until its last write call returns (a 65,536 B unit takes two `acr-tls-write` calls, Section 6.2) or its lane retires; abort releases only unclaimed units
- **Staged request bytes (`net-request`: the caller-body copy and the serialized message; `browser-live`: the body, the URL, and the headers):**
  - **Owner:** caller
  - **Bound:** at most `2 * max_req_bytes + 64 KiB` per request (the second 32 KiB being the retained caller headers when `redirect_limit > 0`; the next hop is serialized only after the previous hop's transport has RETIRED, so at most two body-sized copies ever coexist) (with `redirect_limit = 0` the caller-body copy is released as soon as serialization ends; with `redirect_limit > 0` the caller-body copy and the caller headers stay CHARGED until terminal completion or abort, because a same-origin 307 or 308 replays them, and while a next hop's serialization overlaps them both are charged; each hop's serialized message keeps its charge, for its FULL backing, until the last claimed unit that borrows it has had its last write call return or its lane retired, because units are views of that backing); 10 MiB per domain generation, which admits one maximum-size `4 MiB` request (`2 * 4 MiB + 64 KiB`) (on `browser-live`: 4 MiB of bodies plus 1 MiB of URLs and headers, Section 8.2)
  - **Created:** `S0`, `B1`
  - **Released:** SEPARATE predicates: with `redirect_limit = 0`, the serialization at full claim; with `redirect_limit > 0`, the replayable body and headers at terminal completion or abort, and each hop's serialization once its hop can no longer send; and on abort, in both cases; but EVERY such release waits until no claimed unit that borrows that backing is outstanding (its last write call returned, or its lane retired), and abort releases only the credits of unclaimed UNITS at once, never a fraction of an indivisible backing
- **Published head and outcome:**
  - **Owner:** handle
  - **Bound:** two result slots per stream handle (open result and terminal result), one per other handle; a REQUEST handle also has one `NetResponseHead`, retained PACKED in one buffer of at most 64 KiB that holds the status, the header bytes, and a 4 B offset per field (so the accepted header bytes are 64 KiB minus the offsets; the list-of-pairs form exists only in the caller's own memory after copy-out), whose credit is RESERVED from a per-domain-generation head pool of 1 MiB at `S0`, so at most 16 request handles with retained heads may be open at once (a further `net-request` fails with `ERR_LIMIT`); stream, flow, and admin handles draw no head credit
  - **Created:** `S0` reservation
  - **Released:** `net-close` or domain death
- **Published bytes not yet read, and in-flight read buffers:**
  - **Owner:** handle
  - **Bound:** credit drawn from ONE per-domain-generation buffer pool of 2 MiB: at most 4 units (256 KiB) per handle. Credit is RESERVED before each transport read or BYOB pull (including the 1-byte end probe), TRANSFERRED to the published unit on publication (when a copy is unavoidable, both allocations are charged for its bounded duration), and RELEASED exactly once: a PUBLISHED unit's credit when `net-recv` consumes it or the handle is released; an UNPUBLISHED reservation's credit when its permit wins `ADMITTED -> ABANDONED` (Section 4.1; a DISPATCHED read keeps its backing and credit until it returns or is acknowledged detached, even across an abort, a `net-close`, or domain death, which do not wait for it: the cell stays charged to the retiring operation until then, so a replacement operation can never spend it early); a late completion of a cancelled read releases its credit without publishing; the transport is not read further until credit is available
  - **Created:** before each read
  - **Released:** by STATE: a PUBLISHED unit at `net-recv` consumption, handle release (`net-close`), or domain death, never by abort alone (published unread bytes stay readable after an invalidation, Section 4.2); an ADMITTED but unpublished reservation when its permit wins `ADMITTED -> ABANDONED`; a DISPATCHED read only on its return or acknowledged detach
- **Flow staging buffer:**
  - **Owner:** `ConnRecord`
  - **Bound:** 65,536 B
  - **Created:** `F5a`
  - **Released:** after the claimed chunk's last write call returns (or its lane retires), or at abort once no `FsRead` into it is dispatched and no claimed chunk's write is outstanding (a dispatched `FsRead` keeps the buffer until it returns)
- **Retained 3xx head:**
  - **Owner:** the operation
  - **Bound:** at most 64 KiB, held in the request handle's reserved head credit (the 3xx body is never retained; its connection and ledger charge are released at transport close)
  - **Created:** when the 3xx head is authorized (head completion)
  - **Released:** the next hop's `M1`, its publication as the final response, or the operation's cancellation or invalidation
- **Handles (with their published results and unread published bytes):**
  - **Owner:** caller
  - **Bound:** 128 per domain generation
  - **Created:** `net-request`, `net-open`, `net-flow-export`, `net-admin`
  - **Released:** `net-close` or domain death only
- **Issued idempotency keys:**
  - **Owner:** caller
  - **Bound:** 64 per domain generation (oldest `PUBLISHED` entry evicted)
  - **Created:** `F1b` reservation
  - **Released:** eviction, domain death, reboot (a `RESERVED` entry is reverted by `net-close` in the SAME cancel section that sets `cancelled = 1` and runs the sanitized terminal publication, under `NetDeliveryGate` shared, the `OpRecord` barrier, and exclusive `NetSlotLock`; Section 4.1)
- **UDP tuple-retirement tokens (native):**
  - **Owner:** caller
  - **Bound:** 256 per interface, at most 64 per domain generation; one token is RESERVED when a `udp` endpoint or a DNS-over-UDP attempt is admitted, and every tuple moves through ONE state machine, `LIVE -> CLOSED_DRAINING -> HELD -> FREE`, the same for endpoints and DNS attempts: `CLOSED_DRAINING` at close (the token moves to the tuple, so a close never needs a free entry), `HELD` (the 2 s hold) only after a NO-LATER-EMISSION event for every TX post of the closed generation, and `FREE` 2 s later; a TX buffer's return is a no-later-emission event only on a frame driver QUALIFIED for completion-after-emission (Section 7.1, qualification (2)), and otherwise the hold starts after the driver's certified queue-drain bound past that return, or at interface retirement; the count of TX buffers is a BROKER-side bound, and device-internal queues are bounded only by that qualification; no new owner of the tuple is admitted before `FREE` (a DNS attempt rollover lets attempt 2 proceed while attempt 1's token drains independently); the LOCAL TUPLE itself is reserved atomically at admission in ONE per-interface tuple table shared by connected endpoints and DNS attempts (a draw that collides with a live tuple of either kind or a held tuple is redrawn, at most 16 draws, then `ERR_LIMIT`)
  - **Created:** admission
  - **Released:** at `FREE`; domain death keeps the tuple's state machine running until then
- **ARP cache entries (native):**
  - **Owner:** interface
  - **Bound:** 8 on `T1`, 256 on `T2`
  - **Created:** a validated reply
  - **Released:** TTL expiry, checked at every lookup and reclaimed by the periodic sweep; interface fence

### 4.7 Network Quarantine

- **Scopes**: a connection fault aborts that connection; a domain kill aborts the domain's records; an interface fault is an interface reset (Section 7.2). **Global network quarantine** is entered only on: (i) a `NetCapTable`, ledger, or record invariant violation; (ii) an `os-acc-hwm-next`/`os-acc-hwm-recv` `-1` for in-range inputs; (iii) a device whose retirement cannot be acknowledged (any of Section 7.2 steps 2 to 4: handler or worker drain, stop, or unmap; the `DEAD` row of the transition table); (iv) the kill switch `net-admin-kill` (like quarantine itself, a stop of BROKER handoffs; neither starts the Section 7.2 device fence, so neither attests that a compromised driver has stopped transmitting, `G8`); (v) a failed runtime integrity check of the loaded `AOSN1`; (vi) a DMA detected from an UNQUALIFIED device despite the `K18` interlock (for example an IOMMU fault from a device with no qualified context), which latches AlienFS's quarantine as well, through the PERMANENT non-waiting latch hook that AlienFS's core runtime `os_fs_core` EXPORTS by name to every broker loop (Section 2.5), present on every networking image before and after the amendment (the amendment's `fs-quarantine-latch`, and so the `FsLatch` command, dispatch to that same election) and independent of FLOW and crypto.
- **Single finalizer**: the caller whose compare-and-swap changes `net_quarantine_pending` from `0` to `1` is the only finalizer; every other caller observes `1`, fails its own operation, and returns.
- **`enter-net-quarantine(held)`** (finalizer only): (a) holding `NetDeliveryGate` exclusively: set `net_quarantined = true`, mark every record `closing`, wake all waiters, return (the caller releases its own locks); (b) otherwise: release every held lock of rank 6 to 10 in reverse order plus any shared `NetDeliveryGate`, acquire `NetDeliveryGate` exclusively (bounded: it is writer-preferring and every shared holder does only CPU work), set `net_quarantined = true`, mark every record `closing`, wake all waiters, release, and return a disposition record of the consumed locks. The caller still owns, and releases exactly once, any lock of rank 1 to 4 it held. The finalizer's acquisition of exclusive `NetDeliveryGate` is the quarantine's linearization point (Section 4.1).
- **Cross-subsystem rule**: no section ever calls AlienFS `enter-quarantine` or `enter-net-quarantine` while holding a lock of the OTHER subsystem. A joint section (`F1b`, `F2`, `F5b`, joint `H-TX`) that detects a condition requiring NETWORK quarantine latches it with the `net_quarantine_pending` compare-and-swap while it still holds the detecting guard; one requiring AlienFS quarantine latches it with `fs-quarantine-latch` (Section 4.4) while it still holds the guard. It then releases every held lock in reverse rank order and invokes the finalizer in a fresh lock context. AlienFS-only sections (`F5a`) follow AlienFS's own contract with no network lock held.
- **Scope of each latch**: network-only sections check only the network predicate, AlienFS-only sections check only AlienFS's combined predicate, and JOINT sections check BOTH. A network quarantine therefore stops all network work (including every flow) but no AlienFS-only work; an AlienFS quarantine stops all AlienFS work and every flow's OBJECT bytes (at the joint claims) but no other network work.
- **Latch placement**: the `net_quarantine_pending` compare-and-swap is performed while holding `NetDeliveryGate`. Every AlienNet section that can detect a fault already holds it (gate participation, Section 4.1), so every detector latches IN RANK, under the guard that detected the fault: a shared holder performs the compare-and-swap and, if it won, finalizes through `enter-net-quarantine` case (b); an exclusive holder (the interface-reset fence, interface publication) performs it and, if it won, finalizes directly through case (a). The only latch paths outside an AlienNet section are a broker-loop step with no lock held, which first acquires the gate shared, and the trigger-(vi) KERNEL FAULT WORKER: an IOMMU fault handler (interrupt context, or a HW-HAL rank-10 holder) never takes rank 1 to 9 locks; it only blocks the device's DMA (it stays blocked) and posts a PREALLOCATED, non-waiting fault record, and that worker, starting with no lock held, takes AlienFS's `DeliveryGate` shared (rank 2) and calls the AlienFS core latch hook holding only that, then takes `NetDeliveryGate` shared (rank 5) for the network compare-and-swap, RELEASES both gates, and only then runs each finalizer whose election it won, each in a fresh context with no lock held. An exclusive holder therefore always observes a stable `PENDING` value.
- **Two subsystems, two finalizers**: the caller that wins AlienFS's single latch election (`fs-quarantine-latch`, or any other AlienFS entry path, all of which use that one election under amendment item 4, with the losers' durable obligations registered for the winner) owns the AlienFS RAM latch's finalization: a JOINT winner (one holding network locks) releases every held lock and runs AlienFS's `enter-quarantine` in a fresh lock context, while an AlienFS-only winner that already holds exclusive `DeliveryGate` may finalize under it (AlienFS's path (a)); durable obligations follow amendment item 4; the caller that wins the `net_quarantine_pending` compare-and-swap owns network finalization. When both subsystems fault at once, each winner finalizes its own subsystem; neither finalizer holds a lock of the other subsystem, so they never wait on each other.
- The root input `quarantined` is `1` iff `net_quarantine_pending || net_quarantined`.
- **Terminal delivery**: outcomes of operations aborted by quarantine are still published through the publication transaction as broker-generated outcomes (merged, allowlisted fields, recipient check, no quarantine predicate), so every caller learns its terminal result.
- **No exit before reboot**: the network moves `NORMAL -> PENDING` (the compare-and-swap) `-> LATCHED` (the finalizer completed) and stays `LATCHED` for the rest of the boot. v1 has no reset (`net-admin-reset` returns `ERR_NOSYS`; the `reset-op` input of `os-net-admin-allowed-core` is always `0`), `net_epoch` never changes, interface publication (`ifc_up = 1`) happens only under exclusive `NetDeliveryGate` after observing `net_quarantine_pending = 0` (Section 7.2), and recovery is a reboot with a valid policy.

### 4.8 Listeners & Loopback (Deferred)

v1 has no inbound connections and no `ZONE-LOOPBACK` traffic: the validator rejects LISTEN grants (`V7`), `zone_mask` bit `1`, and `allow_loopback = 1` (`V9`), and the broker returns `ERR_NOSYS` for `net-listen` and `net-accept`. A native connected `udp` endpoint accepts a datagram only if it arrived on the endpoint's interface at the endpoint's `ifc_epoch`, its destination is the endpoint's local address and port, its source is the endpoint's peer literal and port, and the endpoint's transport instance is live; anything else is dropped silently. The listen and accept roots, `N14`, and the witnesses `NW7` and `NW16` remain proved for the deferred amendment, which must add a listener claim model (half-open records, SYN-ACK publication ordered against listener close, revocation, interface retirement, and quarantine), a loopback interface identity, and an inbound effective classification on the receiving interface (Section 2.5).

### 4.9 Service Calls, Handles & Permission Matrix

The `net-*` calls are Tier-2 service calls (`docs/ALIEN-OS-API.md` Section 5.2) reached through `os_sys` and the driver interface (its Section 3.5); applications reach them only through `os_net_client`, running as Tier-1 scheduler programs behind the hosted application boundary of Section 2.5. They are NOT requests of the `os_service` JSON envelope (its Section 10), whose synchronous dispatch, rollback of failed operations, single request counter, and 512 KiB request limit do not fit them. Their contract:
- **Principal**: the kernel supplies `(boot_id, dom_id, domain_gen)`; the registry name of a principal is bound to its numeric `dom_id` by AlienOS core (prerequisite, Section 2.5); nothing in the arguments names a principal.
- **Non-blocking, one handle model**: no call waits for the network or for hardware, with ONE named exception: on `T1`, which has no broker loop and no admin handles, `net-admin(quiesce)` is a supervisor-only synchronous call that performs the bounded teardown of Section 7.2 before returning. Every long operation (`net-request`, `net-open`, `net-flow-export`, and the `quiesce` and `resume` operations of `net-admin`, whose bounded hardware waits run in a broker worker) returns at once with `NetPending` and a handle (or with `NetErrClean` when `S0` validation fails; an `S1` denial is published into the handle; on `T1`, `net-open` of a `udp` endpoint instead returns `NetOk` with the handle directly, Section 4.2); the broker loop advances it outside every call (Section 4.2, sequencing) and publishes its results into the handle; callers poll with `net-poll` and read bytes with `net-recv`, using the Layer-0 `yield` between polls.
- **Direct results**: each call returns its result to the calling thread; there are no stored responses outside the caller's own handles, no request IDs, and no replay, so no result can be read by another domain or by a later generation. A caller that dies loses its results together with its generation, whose records and handles are closed.
- **Privileged loop step**: the `net-step` driver operation of the pure reference model (Section 4.2) is invoked only by the kernel's broker driver: its trap checks the principal and fails with `ERR_PERM` for any other caller; it is never reachable through `os_net_client`, and the `browser-live` bridge never runs it on an application's behalf.
- **State-preserving**: every call first checks the calling PRINCIPAL (`docs/ALIEN-OS-API.md` Section 3.4: a stale principal fails before anything else, distinct from a live non-running caller), before any buffer validation or `S0`, so a dead principal cannot tell a good buffer or handle from a bad one; a call fails at the trap level (and is rolled back by `os-trap`) only for argument validation before any state change (`ERR_ARG`, a foreign or stale handle `ERR_PERM`); after any state change it returns trap success carrying its `NetOutcome`.
- **Bytes**: request bodies are copied from caller memory into kernel staging at `S0` (Section 4.6); published response bytes are copied into the caller's buffer by `net-recv`.

```lisp
;; Published response head, returned by net-poll once available (at most 64 KiB in total).
(struct NetResponseHead (status i64) (headers (list (pair str str))) (content-length i64)) ; -1 if absent
```

Handles are kernel-issued pairs `(handle, handle_gen)` bound to the owning principal; a call on a handle whose owner, generation, or boot differs fails with `ERR_PERM` and reveals nothing about other domains' handles.

- **`net-request(slot, url, method, headers, body, redirect_limit)`:**
  - **Takes:** an ENDPOINT slot with `REQUEST`; `0 <= redirect_limit <= max_redirects` (else `ERR_ARG`)
  - **Allowed when:** `https` or `http`
  - **Returns:** `(NetOutcome)`: `NetPending` with a request handle, or `NetErrClean`
- **`net-open(slot, url)`:**
  - **Takes:** an ENDPOINT slot with `REQUEST`
  - **Allowed when:** `tcp` or `udp` (duplex TLS is deferred)
  - **Returns:** `(NetOutcome)`: `NetPending` with a stream handle, or `NetErrClean`; on `T1`, `NetOk` with the handle directly (Section 4.2)
- **`net-flow-export(fs_obj_cap, slot, url, retry_of)`:**
  - **Takes:** an AlienFS picker `ObjectCap` and an ENDPOINT slot with `FLOW`
  - **Allowed when:** Section 4.4
  - **Returns:** `(NetOutcome)`: `NetPending` with a poll-only flow handle, or `NetErrClean`
- **`net-poll(handle)`:**
  - **Takes:** any owned handle
  - **Allowed when:** always
  - **Returns:** `(NetOutcome, NetResponseHead or nil)`: the published outcome (with `idem-key` and `status` for flows) and, for a request handle, the head once published
- **`net-recv(handle, max)`:**
  - **Takes:** a request or stream handle the caller owns
  - **Allowed when:** always (published unread bytes first; then the terminal result or `eof`, returned again on every later call)
  - **Returns:** `(NetOutcome, bytes)` (Section 4.2); on `browser-live` one call copies at most ONE published unit (at most 64 KiB) directly into the pinned caller destination, never coalescing units into a larger intermediate allocation
- **`net-send(handle, bytes)`:**
  - **Takes:** a stream handle the caller owns
  - **Allowed when:** `READY`, or a published terminal result (which it returns)
  - **Returns:** `(NetOutcome, bytes reserved)`
- **`net-close(handle)`:**
  - **Takes:** any owned handle
  - **Allowed when:** always
  - **Returns:** `(NetOutcome)` (Section 4.2)
- **`net-derive(slot, target_dom, spec)`:**
  - **Takes:** a slot the caller owns, with `META-GRANT`
  - **Allowed when:** Section 4.6
  - **Returns:** `(NetOutcome, child slot ID)` (in v1 the target is the caller itself; a cross-principal target is `ERR_NOSYS`, Section 4.6)
- **`net-revoke(slot)`:**
  - **Takes:** any slot ID
  - **Allowed when:** `os-net-revoke-allowed-core` (owner, ancestor holder with `META-REVOKE`, or supervisor), evaluated in ONE guarded lookup under `NetDeliveryGate` shared and exclusive `NetSlotLock` that checks the caller's live `(boot_id, dom_id, domain_gen)` and that predicate BEFORE any target-dependent result is formed
  - **Returns:** `(NetOutcome)`: `NetOk`, or one uniform `NetErrClean(ERR_RIGHTS)` for an unrelated caller and for an unknown or stale slot ID
- **`net-drop(slot)`:**
  - **Takes:** a slot the caller owns
  - **Allowed when:** the `S0` ownership lookup (Section 4.3), under `NetDeliveryGate` shared and exclusive `NetSlotLock`
  - **Returns:** `(NetOutcome)`: `NetOk` (bumps `slot_epoch`), or one uniform `NetErrClean(ERR_RIGHTS)` for a foreign, stale, or unknown slot ID
- **`net-admin(op, args)`:**
  - **Takes:** a `NET-ADMIN` slot; `op` in `{kill, quiesce, resume}` (`resume` only where HW-HAL qualifies re-initialization; `reset` returns `ERR_NOSYS`; on `host`, `browser-live`, and `mock`, whose pseudo-interface has no physical lifecycle, `quiesce` and `resume` are refused with `ERR_NOSYS` before admission, while `kill` stays available)
  - **Allowed when:** `kernel` or `init` only
  - **Returns:** `(NetOutcome)`: `kill` completes at once; `quiesce` and `resume` return `NetPending` with an admin handle (outcomes and commitment points in Section 7.5); on `T1`, `quiesce` returns its completion result synchronously
- **`net-listen`, `net-accept`:**
  - **Takes:** any
  - **Allowed when:** never in v1
  - **Returns:** `ERR_NOSYS`

A slot ID or handle passed to another domain over IPC is useless to it: every root requires `cap_owner = caller_dom` and `cap_gen = caller_gen`; delegation exists only through `net-derive`, which in v1 derives only to the caller itself (Section 4.6).

---

## 5. Naming, Resolution & Address Classification

### 5.1 Canonical URLs (`os_net_url`)

- ASCII only, at most 8,192 B. Schemes (case-insensitive input, lowercase canonical): `https` (bit 1, default port 443), `http` (bit 8, default 80), `tcp` (bit 16, explicit port), `udp` (bit 32, explicit port); `wss` (bit 2) and `alnr` (bit 4) parse but are refused with `ERR_NOSYS` in v1.
- No userinfo, no backslash, no whitespace or control bytes, no percent-encoding in the host; the fragment is stripped and never sent.
- Host is exactly one of: (i) a DNS name of lowercase LDH labels (1 to 63 B each, at most 253 B after removing ONE trailing dot, no label starting or ending with `-`; `xn--` A-labels pass through verbatim, and display-level homograph handling belongs to the UI, never to this parser); (ii) an IPv4 literal of exactly four decimal octets `0..255` without leading zeros; (iii) a bracketed IPv6 literal in RFC 5952 canonical form without a zone ID. Every other spelling (`0177.0.0.1`, `0x7f.1`, `2130706433`, `127.1`) is `ERR_ARG`: a name that is not an exact IPv4 literal but whose final label is all digits, or begins with `0x`, is rejected as a DNS name, so none of these can pass as one. `host-ip = 1` iff the host is a literal; literals are classified exactly like resolved addresses, and TLS modes `1` and `2` reject them.
- Port: decimal `1..65535` without leading zeros. Path and query: origin form starting with `/`, visible ASCII, percent-escapes preserved verbatim, at most 8,192 B.
- **Special-use names**: `localhost`, `*.localhost`, `localhost.localdomain`, `localhost6`, `localhost6.localdomain6`, `ip6-localhost`, `ip6-loopback`, single-label names, and names under `local`, `localdomain`, `home.arpa`, `internal`, `arpa`, `invalid`, `onion`, and `alt` (a FINITE denylist; any other name, including one under `test`, is an ordinary DNS name) are refused at `S0` with `ERR_RIGHTS` on EVERY backend, including `browser-live`, where no classification follows; they are never sent to a resolver. There are NO exceptions: validator `V4` rejects such names in the host map too (`collector.lan` on `T1` is not under any refused suffix). Test fixtures and demos use names under `example` (RFC 2606); the validator does not refuse `example` names, which are reserved by convention, not by this rule. This lexical rule is distinct from, and does not replace, the browser's own routing protections on `browser-live`.

### 5.2 Host Patterns

- **Exact**: one canonical DNS name or IP literal. **Single-label wildcard** `*.<suffix>`: matches exactly one additional leftmost label; `<suffix>` has at least 2 labels; never matches IP literals. **Global** `*`: any canonical DNS name or IP literal; it ORIGINATES only in certified boot grants of trusted domains with `zone_mask = 4` (and may then be delegated only unchanged, below).
- **Public suffixes**: v1 ships no public-suffix list, so `*.co.uk` or `*.github.io` would be accepted by the 2-label rule; screening wildcards against public suffixes is the policy author's responsibility (wildcards originate only in certified, human-reviewed boot grants of trusted domains and can be delegated only unchanged to certified trusted targets), and the `AOSN1` test suite includes such negative fixtures for the demo tooling.
- **Derivation** (`host-narrow-ok`): the child pattern equals the parent pattern, or is exact and matched by it; `c-host-exact = 1` iff the child pattern is exact; untrusted and `ONESHOT` children are exact-only (`N8`). A wildcard therefore originates only in a certified boot grant and can be delegated only UNCHANGED, and only to a certified trusted registry target (Section 4.6).
- **Listener grants** do not exist in v1 (validator `V7`).

### 5.3 Resolution

- **Order**: IP literal; the certified host map (authoritative when present, never combined with DNS); the per-domain cache; the grant's certified resolver (`resolver_id != 0`); otherwise `ERR_ENOENT`. `needs-query = 0` for the first three.
- **Resolver bootstrap**: only the certified bootstrap addresses are dialed, with no recursive bootstrap, no system resolver, and no fallback to another resolver. DoH (mode 1): `POST` of `application/dns-message` to `https://<host>:<port><path>` with `Connection: close`, over a TLS connection checked with the resolver row's `tls_mode`, `kex_policy`, and pin set (including `K15`); any 3xx fails (no resolver redirects); the response must be `200` with `Content-Type: application/dns-message` exactly and a body of at most 4,096 B. DNS over UDP (mode 2, every native backend: `T2` native, `native-vmm`, and `T3-HW`, the same matrix as validators `V11` and `V12`; on-link LAN resolvers only): port 53, random 16-bit ID and random source port from the entropy module, answers accepted only from `(resolver literal, 53)` on the recorded interface and at most `min(1,232, MTU - 28)` B, `TC = 1` fails (no TCP fallback in v1).
- **Resolution records**: every query is a `ResolveRecord` of the requesting principal (Section 4.1): created at `S1` (at most 2 in flight per domain generation, 256 in total), claimed at `H-DNS`, and carried out on the record's OWN fresh transport: for DoH a new TLS connection to the first bootstrap literal that passes the Section 5.4 rules for the resolver row (no resolver connection is shared, pooled, or kept open); for DNS over UDP a fresh tuple with a random source port PER ATTEMPT (the DoH transport is pinned for the record, a UDP tuple for its attempt; Section 4.1). The resolver row is the authority for the bootstrap dial (the requesting grant's `resolver_id` names it), resolver transports are charged to the domain's resolver budget and never to `max_conns`, and no queued work can outlive the authority that created it. Phases and deadlines (each phase starts only after a fresh `H-DNS` claim that re-checks the record's liveness, the slot, the quarantine predicate, and on native `ifc_up` and the recorded `ifc_epoch`, and only if the record's admission budget of 5 s since `S1` is not exhausted). Each record has ONE phase owner at a time, and every phase has an ABSOLUTE deadline: when it passes, the owner stops dispatching (it never calls `acr-tls-read` with a zero timeout), the phase ends with `ERR_NET_TIMEOUT`, and any completion that arrives later is discarded. A `nil` from `acr_tls` that does not identify a timeout is reported as the generic `ERR_NET_RESET`. Every bound below is derived from the real `acr_tls` budgets: `acr-tcp-connect` and the handshake reads share `'timeout-ms`; the ClientHello is written by `tls-write-record` with a fixed 10 s timeout; the client's final flight is up to two writes of 10 s each (an empty `Certificate` when the server sent `CertificateRequest`, then `Finished`); every `acr-tls-write` call carries at most 49,152 B (three records), so even with an owed KeyUpdate it is one flush of at most 10 s; and an `acr-tls-read` call is dispatched only while at least 1 ms of the phase remains, with exactly the remaining time as its timeout, and its completion is accepted only after a fresh check that the phase is still current, so a phase deadline holds however many records the response spans.

- **DoH connect and handshake:** `'timeout-ms = 5000` for connect and reads, plus 10 s (ClientHello) and 20 s (final flight): at most 35 s
- **DoH request write (head plus query, at most 1,536 B):** one `acr-tls-write`, at most 10 s
- **DoH response read:** a 5 s phase deadline across every `acr-tls-read` call
- **UDP attempt:** ONE combined absolute deadline of 1 s covering a cold ARP (Section 4.1), the query post, and the reply; a second attempt is a new claim, charged to the query rate limit

Closing a record is CLEANUP under its own cleanup permit, not a claimed phase: `acr-tls-close-scrub` runs without any authority check whenever the record ends, and its `close_notify` flush takes at most 10 s. The worst-case retirement bound of one DoH record, from its first claim until its transport is closed, is therefore `35 + 10 + 5 + 10 = 60 s` of configured socket-wait budgets (a conservative sum, not a hard elapsed deadline: `acr_tls` rounds the remaining time to milliseconds and may finish non-blocking work on already-buffered records after its wait ends); it excludes scheduling delay and local CPU work (certificate path validation, ML-KEM), which `anet-5` measures and reports. The admission budget only stops NEW phases; the latest phase can therefore start just before 5 s and still run its full budget. A deadline ends the record through successor (4) below (a sanitized `ERR_NET_TIMEOUT` submission before `CLOSING`), with ONE exception: the first eligible UDP attempt timeout moves to attempt 2 instead. A reply is ELIGIBLE only after its attempt generation's checked query post has consumed that attempt's post permit (a matching datagram delivered earlier, for example during a cold ARP, does not settle the attempt). Replies to a retired UDP attempt or record, and replies that arrive on a later tuple reusing the same source port, are matched by attempt identity, ID, and question and otherwise dropped; source ports are not reused within 2 s of an attempt's retirement. The attempt identity is LOCAL: it rejects stale queued work and completions inside the broker, while on the wire a reply delayed beyond the 2 s hold that matches a reused tuple, ID, and question cannot be told apart, a stated residual bounded by the random 16-bit ID and the random source port.
- **Source tickets and terminal transitions**: a resolver's successful answers are PRIVATE to the requesting operation: they are never published and never merged by themselves; using them adds `RESOLVER` to the operation's dependency set (Section 4.1), so every later published outcome carries the ingress classification. Every answer (from a record or from the cache) carries an immutable SOURCE TICKET `(resolver_id, record generation, ifc_id, ifc_epoch)` (`ifc_id = 0`, `ifc_epoch = 1` on `host`) that travels with every copy until its last use; the ticket is VALID while `ifc_up[ifc_id]` holds with that `ifc_epoch` (the record generation is kept for provenance only, so a cache hit stays valid after its record retired), and it is re-checked under `NetDeliveryGate` at every commit that consumes the answer (`S3`, `S4`), independently of the destination's route, so an answer learned through a fenced interface is never used after the fence. The successors of a record's phase are, under the phase's guards (every terminal choice goes through the operation's OUTCOME SELECTOR of Section 4.1, which also decides whether a retained redirect head takes precedence): (1) COMPLETION with answers: hand them privately to the operation, then the record becomes `CLOSING`; (2) completion with a failure (`NXDOMAIN`, a protocol or TLS failure): SUBMIT the resolver-derived outcome to the selector, then `CLOSING`; (3) the next phase's `H-DNS` is DENIED (revocation, lease, quarantine, interface, eligibility): submit the matching broker-generated outcome, then `CLOSING`; (4) for DNS over UDP, `ATTEMPT_1_TIMEOUT -> RETIRE_ATTEMPT_1 -> CLAIM_ATTEMPT_2` (the rollover section of Section 4.1, with the record staying `ACTIVE`); attempt 2 has its own fresh query ID, source port, tuple, deadline, and token, and a late reply to attempt 1 is dropped. In EVERY rollover outcome attempt 1 is retired exactly once and ONE result goes through the operation selector; when attempt 2 cannot be claimed, no attempt-2 post permit is issued and the result is chosen by CAUSE: the admission budget elapsed, `NetErrClean` with `ERR_NET_TIMEOUT`; exhausted rate-limit credit, no free retirement token, or 16 colliding draws, `ERR_LIMIT`; an authority denial at its `H-DNS` (revocation, lease, quarantine, interface, eligibility), the matching broker-generated outcome of successor (3); and whenever the admission budget passes while no phase is running or a DoH phase deadline passes, `ERR_NET_TIMEOUT` as a sanitized outcome, then `CLOSING`; (5) the completion of a phase finds `source-live` false: discard its private result and submit the broker-generated outcome; (6) `net-close`: the sanitized cancellation. Each record retires exactly once, after its successor; a FIRST attempt that finds no free retirement token fails with `ERR_LIMIT` before its claim (a second attempt follows successor (4)). The 60 s figure above is a socket-wait budget, not an elapsed-time bound on retirement.
- **Query**: one question, `qtype = A` (IPv4-only backends; no AAAA queries in v1), `qclass = IN`, `RD = 1`, no EDNS OPT record; DoH uses ID `0` (RFC 8484; vector A.3.2).
- **Validation (`K11`)**: decode with `dns-decode-opts` and exactly `(dns-opts 4096 1 64 16 8192 nil nil t)`: at most 4,096 B, 1 question, 64 RRs, 16 pointer hops per name, a message-wide budget of 8,192 B of expanded names (the 255 B per-name limit is built into the codec), no forward pointers, no trailing bytes, strict `Z`; require `QR = 1`, opcode `0`, `TC = 0`, `RCODE in {NOERROR, NXDOMAIN}` (any other RCODE is `ERR_NET_PROTO`; an `NXDOMAIN` becomes `ERR_ENOENT` only after every other check of this rule, including source, ID, question, and OPT, has passed), no OPT record anywhere (no EDNS was sent, so an OPT is a protocol violation: `ERR_NET_PROTO`), exactly one question equal to the query (case-insensitive name, same type and class), and for UDP the same ID. Starting from the query name, at each owner there must be either exactly one class-IN CNAME and no other answer records, or one or more class-IN A records and no CNAME, or, at the FINAL owner only, NO record at all (NODATA); anything else at an owner on the chain (two CNAMEs, a CNAME beside an A record, a non-IN record of a relevant type) is a MALFORMED or CONFLICTING answer and rejects the WHOLE response with `ERR_NET_PROTO`. The chain is at most 8 CNAMEs and loop-free; only A records owned by the final name are accepted; authority and additional sections are ignored. A well-formed `NOERROR` answer whose final owner has no record of ANY type (an empty answer, or a CNAME chain ending in NODATA) is `ERR_ENOENT`, as is `NXDOMAIN`; a record of an unrelated type at the final owner is `ERR_NET_PROTO`.
- **TTL and cache**: effective TTL = minimum over the used chain, where a TTL with its top bit set counts as `0` (RFC 2181 Section 8); TTL `0` is never cached; otherwise cache for `min(TTL, 300 s)`. Cache key `(resolver_id, ifc_id, ifc_epoch, dom_id, dom_gen, qname, qtype)` (`ifc_id = 0`, `ifc_epoch = 1` on `host`), at most 64 entries per domain generation (LRU); interface reset drops the entries learned through that interface, and quarantine drops all. No AlienOS domain can observe another domain's lookups through cache timing; principals inside one domain (for example AlienBrowser tabs) share that domain's cache.
- **Query rate limit**: at most 20 resolver queries per second per domain generation (cache hits excluded); excess requests fail at `S2` with `ERR_LIMIT`.
- **Disclosure authority**: the resolver sees a name only after its record's `H-DNS` claim, which re-evaluates the name root with `needs-query = 1` (host-pattern match, `os-net-prov-ok(..., 16)`) and AlienFS egress (`req_sink = 16`) on live state.

### 5.4 Classification Rules

- Every accepted address is classified by the extracted roots (`N2`).
- **Native route selection** (deterministic, at the current `ifc_epoch`): (1) a `127/8` destination never reaches a NIC; it classifies `ZONE-LOOPBACK`, which no v1 grant holds, so it is denied; (2) otherwise the certified interface whose prefix contains the address with the longest prefix length is chosen (ties: lowest `ifc_id`, a rule with no effect in v1, which admits one interface), with `next_hop = address`; (3) otherwise `ERR_RIGHTS: no_route`. v1 native never routes through a gateway: native TLS is deferred and `PLAIN` excludes `ZONE-PUBLIC` (validator `V9`), so every native destination is on-link. `src_addr` is the chosen interface's address. `S3` records `(ifc_id, ifc_epoch, next_hop, src_addr)`, `S4` re-checks it, the `ConnRecord` binds it (`K6`), and every claim and frame emission re-checks the epoch. In v1 interface configuration never changes at runtime (Section 9.4), so `ifc_epoch` changes only on interface reset or link change.
- **Effective-zone rules** (native, applied after the classifier, using the certified interface table): an address equal to an own interface address, or to the network or broadcast address of an on-link prefix, is `ZONE-DENY`; a `ZONE-LAN` address outside every on-link prefix is `ZONE-DENY` (v1 `ZONE-LAN` means on-link only); an address the classifier rates `ZONE-PUBLIC` that lies inside an on-link prefix is RECLASSIFIED `ZONE-LAN`. Reclassification can admit such an address for a LAN-authorized cap and denies it to a public-only cap; it is an effective-zone rule, not a monotone tightening. Resolver bootstrap literals pass the same rules when their record dials.
- **Strict all-answers rule**: every accepted address must pass `os-net-zone-ok` for the cap with its effective zone and have its zone sink in the cap's sink mask; otherwise the request fails at `S3` (no per-address filtering, no fallback). A set mixing zones is accepted only when the cap authorizes every zone in it; multi-zone caps are trusted-only (validators `V7`, `V10`).
- **Address choice**: the first accepted answer is the only address dialed; v1 has no fallback and no Happy Eyeballs.
- **IPv6 results**: mapped or NAT64 classification results are never permission to dial IPv6 (deferred; `ERR_NOSYS`).
- **`host` effective path**: the host routes, translates, and may deliver locally, so on `host` `G2` is a property of the dialed LITERAL only: a public-prefix address that the host routes on-link, a host-local address, a translated destination, or a route into a protected network through another interface or namespace is not detected. A deployment may certify a host egress policy (an attested host firewall and routing configuration for the AlienOS process that drops local delivery to host addresses, on-link public prefixes, translated and forwarded paths into protected networks, and every other interface or namespace); only then does `G2` cover the effective destination on `host`. Without it, `host` attests literal-only confinement, and Section 10.2's denials hold for literals only.
- **The classifier is a conservative policy table**, not evidence of public routability or an exhaustive list of metadata endpoints.

---

## 6. Transport Security & Protocol Adapters

### 6.1 TLS Policy

- TLS 1.3 only (`tls-ver = 13`); no resumption (no ticket is ever supplied; `resumed` must be false); no 0-RTT; no client certificates in v1; every close and abort runs `acr-tls-close-scrub`.
- **SNI and identity**: SNI is the canonical DNS host. Modes 1 and 2 require a DNS-name host, a CA path to the certified bundle (inside `acr_tls`), and the broker's SAN-only re-check (the CN is never consulted). Mode 3 accepts DNS names and IP literals; for a literal the adapter passes an empty SNI argument, `acr-tls-connect-opts` substitutes the literal internally, and its ClientHello builder suppresses the SNI extension for an IP literal (Section 6.2).
- **Key pins** (modes 2 and 3): `pin = SHA-256("AOSN1-PK-V1" || enc_str(kind) || enc_str(key) || u64_le(exponent))` over the leaf's `X509PublicKey`, where `enc_str(key)` frames the BINARY key bytes, `kind` is one of `ed25519`, `p256`, `rsa`, `mldsa44`, `mldsa65`, `mldsa87` (`none` is rejected), and `exponent` is the RSA exponent (`0` otherwise); `pin-ok = 1` iff the pin is in the grant's pin set (vector A.3.4).
- **Mode 3 (PIN)**: the handshake runs with `'insecure-skip-verify "true"`; `acr_tls` still verifies CertificateVerify and Finished against the presented leaf key, and `pin-ok = 1` is mandatory before any payload; no CA path and no validity window.
- **Key consistency (`K15`, every authenticated mode)**: `acr_tls` verifies CertificateVerify with a fast Ed25519 key when it can extract one from the leaf DER, and otherwise with the key of its own `x509-parse-list` parse; SAN and pin checks use the adapter's `x509-parse-list` parse. The adapter therefore checks, in modes `1`, `2`, and `3`, that the two agree (Section 6.2), and the differential test of Section 13.1 covers every key kind and malformed or duplicate key fixtures; a key kind on which they can disagree is refused.
- **Time**: on `host`, validity uses the host wall clock (`x509-now-seconds`, host TCB). Native validity checks (when native TLS lands) will use the HW-HAL timed broker: a certificate passes only if `os-time-cert-ok(q, now_lo, now_hi, not_before, not_after, min_q)` holds over the whole uncertainty interval with `min_q = 3`, so CA-validated native connections fail closed until authenticated time exists, while mode 3 needs no time.
- **Revocation**: no OCSP or CRL in v1; mitigations are short-lived certificates, pinning, and CA-bundle rotation through a re-certified `AOSN1`.
- **KEX**: `kex_policy = 1` offers only `x25519mlkem768`, so a completed handshake proves the hybrid group and the adapter reports `kex-hybrid = 1`; with `kex_policy = 0` the negotiated group is not exported and the adapter reports `kex-hybrid = 0`, which `os-net-session-ok` accepts only for `kex_policy = 0`.
- **ALPN**: HTTPS offers exactly `http/1.1` (`alpn-ok` iff the negotiated value is `http/1.1` or empty).

### 6.2 `host` Backend Adapter (Exact Read-Only Calls)

```text
CA bundle:   the trusted configuration supplies the CA certificates as a list of DER blobs; the adapter
             requires at least one parseable CA certificate (x509-parse-list), computes AOSCA1 over the
             list and requires equality with AOSN1.ca_bundle_digest, then builds an inline PEM string with
             (pem-encode "CERTIFICATE" der) per blob for 'ca-pem; a file path is never passed.
Client TLS:  (acr-tls-connect-opts <IPv4 literal> <port> <canonical DNS host, or "" for a mode-3 literal>
               opts) with opts mapping, all values strings:
               'ca-pem               <inline PEM>          modes 1, 2
               'insecure-skip-verify "true"                mode 3 only
               'alpn                 "http/1.1"            HTTPS
               'groups               "x25519mlkem768"      kex_policy 1 only
               'timeout-ms           "<decimal ms>"
               'ephemeral-seed       <32 fresh bytes>      every connection: drawn through
                                     os_net_entropy_host OUTSIDE every lock (K5) before that
                                     connection's commit point (S4; F2 for a FLOW, whose seed
                                     is drawn in F1a next to the nonce and held on the
                                     OpRecord for its single F3 connect) or before the first
                                     H-DNS claim of a DoH record; single use, so acr_tls never
                                     calls sys-random-bytes after its socket exists; an entropy
                                     failure before the commit is the pre-burn
                                     NetErrClean(ERR_STATE) (on a later redirect hop, the
                                     later-hops rule of Section 4.2 decides the outcome)
Client TCP:  (acr-tcp-connect-opt <IPv4 literal> <port> <timeout-ms>)     PLAIN http and tcp
Session:     der     = (acr-tls-peer-cert c)
             leaf    = the single element of (x509-parse-list (list der) nil); no leaf => key-ok = 0
             fast    = (x509-cert-pubkey der)      ; the fast Ed25519 key acr_tls used, or nil
             key-ok  = a leaf was parsed, and either (null fast), or (x509certificate-public-key leaf)
                       has kind 'ed25519 and key bytes equal to fast    ; K15, every mode
             san-ok  = key-ok and (x509certificate-san-present leaf) and
                       (x509-endpoint-match host (x509certificate-san-dns-names leaf)
                                            (x509certificate-san-ip-names leaf) "" t)
             pin-ok  = key-ok and the AOSN1-PK-V1 pin of (x509certificate-public-key leaf) is in the pin set
             chain-ok = key-ok in modes 1 and 2 (acr_tls fails closed otherwise), 0 in mode 3
             kex-hybrid = kex_policy; alpn-ok from (acr-tls-alpn c); resumed = (acr-tls-resumed c)
Data:        HTTPS is half duplex on ONE connection state with one owner: the request is written with
             acr-tls-write (at most 49,152 B per call), then the response is read with acr-tls-read. A
             KeyUpdate requested by the peer is sent only before a next write, which RFC 8446 Section 4.6.3
             permits, so a response-only phase owes nothing. acr-tls-handoff-duplex is never called.
Results:     acr-tls-read returns (successor state . data), (successor state . 'eof) after an
             authenticated close_notify, or nil; acr-tls-write returns a successor state or nil.
Errors:      nil is terminal for the connection. A claimed failed call has already closed the socket
             (tls-abort); a nil caused by a stale or wrong-lane state left the socket untouched, which the
             single-owner design never produces. Either way the owner records the failure (ERR_NET_TIMEOUT only
             if the adapter's own deadline expired, else the generic ERR_NET_RESET) and calls
             acr-tls-close-scrub, which closes the socket if the state is still live (and is a no-op
             otherwise) and then drops every key and secret.
Close:       exactly one owner calls acr-tls-close-scrub (close_notify when the state is live, then the
             socket close and the scrub); acr-tls-close-notify is never called separately.
Deadlines:   connect and handshake reads share the 'timeout-ms deadline; the ClientHello write
             (tls-write-record) has a fixed 10 s timeout; the client's final flight is up to two 10 s
             writes (an empty Certificate after CertificateRequest, then Finished); every acr-tls-write call
             carries at most 49,152 B (three records), so it is one flush of at most 10 s even with an owed
             KeyUpdate, and a 65,536 B unit takes two calls; acr-tls-read gets the remaining phase deadline
             (each connection's idle read deadline is 30 s: no byte for 30 s ends it with ERR_NET_TIMEOUT);
             the close flush takes at most 10 s. Per CALL, a write is at most 10 s; per claimed UNIT
             (at most two calls), at most 20 s. Worst-case abort latency on host for one
             connection: 'timeout-ms plus 30 s during a handshake, 20 s during a unit write, the read
             deadline during a read, plus 10 s for the close.
```

`acr-tls-connect-opts` dials its first argument with the IPv4-only `acr-tcp-connect`, so the socket destination is always the classified literal and never a hostname (`K4`); the separate SNI argument carries the canonical DNS name only into the ClientHello. For a mode-3 literal the adapter passes `""`; `acr-tls-connect-opts` then falls back to the literal, and the ClientHello builder omits SNI because it is an IP literal (a dependency on that builder check, covered by an adapter test). The `host` backend is IPv4-only in v1. The `host` backend has no listeners in v1 (a policy choice). This adapter is the only module that imports `acr_tls`, `acr_tls_asn1`, and `acr_net`. If `key-ok = 0`, the session fails in every mode (`chain-ok = 0` in modes 1 and 2, `pin-ok = 0` in modes 2 and 3, and `san-ok = 0`), and the mismatch is reported to the crypto owner.

### 6.3 Native TLS Prerequisite: `TlsSansIoPort` (Crypto-Owned Request)

Native TLS requires a new read-only boundary that only the crypto owner may add; networking requests it and implements nothing below it:
1. A sans-I/O TLS 1.3 client state machine: `feed(in) -> (out, events)`, no socket calls, injected randomness.
2. Separation of reference identity (SNI and SAN), trust material (CA bundle, pins), and transport (the port never dials).
3. Injected trusted time as an uncertainty interval with a quality level, with a fail-closed "no authenticated time" mode that allows only pin-only identity.
4. Export of the leaf `X509PublicKey` (the same field used for CertificateVerify), SAN lists, negotiated group, cipher, and ALPN.
5. A static memory envelope: caller-provided buffers, hard `max_handshake_msg`, one RX record buffer of 16,640 B, bounded chain length, zero allocation after init.
6. No resumption or 0-RTT unless enabled; scrub on close.

### 6.4 HTTP/1.1 Adapter (`os_net_http1`)

- **Request construction (`net-request`)**: method in `{GET, HEAD, POST, PUT, PATCH, DELETE, OPTIONS}`; request target = canonical path and query. Broker-owned headers: `Host`, `Content-Length` (bodies are always length-delimited), `Connection: close`, `Accept-Encoding: identity`. `Host` is the canonical host followed by `:<port>` whenever the port is not the scheme's default (443 for `https`, 80 for `http`); the same rule applies to the FLOW head (`F4`, whose head reservation at `F1a` includes the at most 6 B suffix) and to the DoH request head (whose 1,024 B validator check includes it). Caller headers: RFC 9110 token names, values without CR, LF, or NUL, at most 8 KiB in total; `Host`, `Content-Length`, `Transfer-Encoding`, `Connection`, `Keep-Alive`, `Upgrade`, `TE`, `Trailer`, `Expect`, `Accept-Encoding`, and every `Proxy-*` header are rejected with `ERR_ARG`. At `S0`, before any burn, the whole message is serialized with `http-format-request` (CRLF-injection immune, 64 MiB cap, `Content-Length` checked against the body), charged to the staging budget of Section 4.6; the bytes up to and including the blank line are the head, which must fit the 32 KiB TX framing ledger (else `ERR_SIZE`), and the rest is the body, counted against `max_req_bytes`.
- **Flow head**: `http-format-request` needs the whole body, so the flow head of Section 4.4 is produced by `os_net_flow`'s fixed-field head serializer, which validates the method token, the path, and every value with the shared token, field-value, and path validators of `os_net_url` (the same code the validator and the HTTP adapter use) and emits exactly the six fields listed in `F4`.
- **Response framing**: the head is parsed with `http-parse-response-head-opts`, which returns `HttpOutcome HttpResponseHead` (status, headers, and the determined `HttpBodyFraming`: `BodyNone`, `BodyFixed`, `BodyChunked`, or `BodyCloseDelimited`), under exactly `(make-httpopts 139264 192 67108864 8448 1000000)` (the HEAD parse applies only the 64 MiB HTTP cap, so it never rejects a response before the adapter has decided whether it is a candidate redirect; a body-framing `Content-Length` above 64 MiB is `ERR_NET_PROTO`; a response that carries no body, such as one to `HEAD` or a `304`, is exempt from that BODY cap but not from `http1`'s integer bound, so a length that overflows `http1`'s integer is `ERR_NET_PROTO`), after which the body is decoded by a SEPARATE decoder whose `max-body-bytes` is `min(max_resp_bytes, 67108864)` for a non-candidate and `65537` for a candidate redirect (Section 6.4 below), because `http-chunk-decoder-from-head` continues the head's byte and field budgets for chunk extensions and trailers: `max-header-bytes` is a 64 KiB head plus 64 KiB of chunk extensions in total plus 8 KiB of trailers, and `max-headers` is 128 head fields plus 64 trailer fields, while the adapter itself caps the head at 64 KiB and 128 fields, extensions at 64 KiB, and trailers at 8 KiB and 64 fields; `max-line-bytes` admits an 8 KiB `Location` value plus its name; `max-body-bytes` and `max-chunks` are within `http1`'s clamps of 64 MiB and 1,000,000 (`V8` caps HTTP response budgets at 64 MiB; a body with more chunks fails); every parse call returns `Result (HttpOutcome ...) str`, an `Err` is `ERR_NET_PROTO`, and `Incomplete` means read more within the budgets. Each `Complete` result's `consumed-bytes` advances the input, and the remainder is fed to the next parse (so a `1xx` head followed by the final head in one read is handled message by message); a message with a zero-length body completes at the end of its head; a chunked body completes when the decoder reports its final state; chunked bodies are decoded incrementally with `http-chunk-decoder-from-head` and `http-chunk-decoder-feed`. After a `HEAD` request the response is parsed ONLY with `http-parse-response-for-head-opts` (never first with the head parser, whose body checks could reject a legal representation length), which returns `HttpOutcome HttpResponse` whose body is always empty. On top of `http1` the adapter enforces: status line `HTTP/1.1 <3 digits in 100..599> <reason>`; header block at most 64 KiB and 128 fields; reject obs-fold, invalid names, and CR, LF, or NUL in values; reject `Content-Length` with `Transfer-Encoding`; `Transfer-Encoding` must be exactly `chunked`; repeated `Content-Length` values must be identical digit strings (stricter than `http1`'s numeric comparison); any `Content-Encoding` other than `identity` is `ERR_NET_PROTO`; at most 4 informational responses in total (`101` rejected; other 1xx skipped); responses to `HEAD` and status `304` have a zero-length body; a `1xx` or `204` response that carries `Content-Length` or `Transfer-Encoding` is rejected (`ERR_NET_PROTO`, as `http1` does); chunk-size lines at most 32 B plus at most 256 B of ignored extensions; trailers at most 8 KiB, discarded and never delivered; body at most `max_resp_bytes` (the payload ledger); informational heads, the final head, chunk-size lines, chunk extensions, delimiters, and trailers at most 262,144 B in total (the RX framing ledger, computed as consumed wire bytes minus body bytes; every cap applies and the first one exceeded fails the response with `ERR_NET_PROTO`; a 32 MiB body in 1 KiB chunks needs about 224 KiB of chunk framing and so fits only with heads and trailers below 32 KiB in total, while a body in much smaller chunks fails); the adapter scans each chunk-size line itself to enforce the per-line limits, because `http1` reports only consumed offsets and data; more than one `Location` header is `ERR_NET_PROTO`.
- **Completion (`M3`)**: `Content-Length` satisfied; or the zero-size chunk, the trailer section, and its final CRLF read; or, for close-delimited bodies, TLS `close_notify` (a TCP FIN without `close_notify` is a truncation: `NetErrIndeterminate`); `PLAIN` close-delimited bodies complete at FIN. Any byte after completion closes the connection.
- **Redirect driver (`K13`)**: only for durable caps, only when the call's `redirect_limit` is non-zero (it is at most `max_redirects`), and only after a complete 3xx. `Location` is required, at most 8 KiB, and must be an ABSOLUTE `https` URL (scheme and authority present); relative references, other schemes, and canonicalization failures are not followed (`redirect_not_followed: location`); the fragment is dropped and the query is exactly the `Location`'s own. The decision uses the 3xx head alone, before anything of that response is published: a CANDIDATE redirect (a non-zero `redirect_limit`, an absolute `https` `Location`, and `os-net-redirect-step` non-zero) takes a private discard-and-drain path: its head is authorized and merged as a snapshot when the head completes, with the source still `READY` (Section 4.1), at most 64 KiB of its body are read and discarded without publication, and its connection is closed (refunding its ledger charge at transport close, so a `max_conns = 1` cap can follow); only the head snapshot is retained (at most 64 KiB) until the next hop's `M1`. A candidate whose body exceeds 64 KiB triggers the HEAD-ONLY REDIRECT EVENT, a terminal completion of its own, detected at the FIRST of these points in wire order: a fixed `Content-Length` above 64 KiB (at the head); a chunk-size line whose declared size would take the body past 64 KiB (at that line, before the candidate decoder could reject it); or, for a close-delimited body, the first byte beyond 64 KiB (a one-byte lookahead). A syntax error or a framing-budget failure that comes earlier on the wire takes precedence (`ERR_NET_PROTO`): the adapter's own scanner BUFFERS each complete chunk-size line (at most 32 B plus 256 B of extensions) and accepts EXACTLY `http1`'s chunk-size grammar (`lib/http1.aln`: 1 to 16 hex digits, leading zeros counted, so a 17-digit size is a syntax error even when its value is small; then `http1`'s extension grammar of `;` name with an optional `=` token or quoted string and optional whitespace; then CRLF); it validates the WHOLE line before comparing the size with the remaining budget, and decides, in this EXHAUSTIVE precedence: (1) the live line grammar, including `http1`'s rejection of trailing whitespace in an extension; (2) every per-line and cumulative framing limit: the 32 B size line and its 256 B extension allowance, the adapter's cumulative 64 KiB extension cap, `http1`'s shared head, extension, and trailer allowance (`max-header-bytes`), the chunk count, and the 262,144 B framing ledger, so a line that `http1` or the adapter would reject on any of them is `ERR_NET_PROTO`; (3) only then the drain overflow, comparing the 16-digit size with the remaining budget digit by digit with a saturating accumulator, so no fixnum overflows; only a fully valid line can elect the event, and only then feeds the decoder the accepted line and at most the data that line declares, never a partial size line, retaining the rest of a read as bounded spill (at most one read, 64 KiB), so identical wire bytes split differently give the same result. The event authorizes no next hop, closes the connection, and publishes the head snapshot (live-source predicate, since the record is still `READY` at detection) as `NetOk` with an empty body and `code = "redirect_not_followed: body_too_large; body_discarded"`. A non-candidate applies its response budget (`max_resp_bytes`) to received sizes and to a declared `Content-Length` ONLY when it frames a body (a `HEAD` or `304` response carries a representation length, bounded only by `http1`'s integer bound), except a FLOW head, which `F6` exempts. If that hop then fails before `M1`, the retained head is delivered as the final response with an empty body and `code = "redirect_not_followed: <reason>; body_discarded"`. `same-origin` is chain-sticky: it is `1` only if the new origin equals the ORIGINAL request origin and every earlier hop was same-origin. `safe-method` and `has-body` describe the request AFTER this hop's method conversion (301 and 302 turn `POST` into `GET`, 303 turns every method except `HEAD` into `GET`, both without a body). `os-net-redirect-step` then gives: `0`, return the 3xx as `NetOk` (`redirect_not_followed`); `1`, follow with the caller's headers, where 301 and 302 turn `POST` into `GET` without a body, 303 turns every method except `HEAD` into `GET` without a body, and 307 and 308 keep method and body; `2` (cross-origin, only for `GET` or `HEAD` without a body), follow with ONLY fresh broker headers (`Host`, `Accept: */*`, `Accept-Encoding: identity`, `Connection: close`) and keep them for every later hop. Each hop re-runs `S0`'s validation and staging (not its handle admission: the hop stays on the same handle and `OpRecord`) and then `S1..S9` under the same cap, so a hop outside the cap's host pattern, zones, ports, or scheme stops at its `S1` or, when no query is needed, at its `S4`.
- **`Location` provenance (`K17`)**: before a 3xx is followed, its head (status and headers, including `Location`) is merged into the caller's provenance with the grant's ingress classification exactly as if it had been delivered, and the next hop's `S1` and `S4` are evaluated against the merged tuple. A grant whose ingress classification forbids onward external transfer (for example `ingress_sinks` without `16`) therefore cannot follow a redirect: the next hop's `S1` (or `S4`) fails, and the 3xx is returned as the final response. A 3xx that is not followed is delivered through RX reservations.
- **Credentials**: `Authorization`, `Cookie`, and any other caller-supplied header leave only on the first hop and on chain-same-origin hops; the broker never stores cookies.
- **No server framing in v1**: v1 has no listeners at all (Section 4.8).

### 6.5 Duplex TLS Adapters (Deferred)

WSS and ALNR-TLS need two independent TLS lanes with lane retirement, prompt KeyUpdate dispatch from the reader to the writer, terminal-close propagation between lanes, and scrubbing of both states. Until a reviewed adapter contract exists (Section 2.5), the validator rejects scheme bits `2` and `4`, `os_net_ws` and `os_net_alnr` are not built, and `acr-tls-handoff-duplex` is never called.

### 6.6 L2, L3 & UDP Rules (`native`, `native-vmm`)

- **Links**: the pure `os_net_l2l3` sees only LINK FACTS (the MAC, the link state, `rx-prefix`, `rx-span`) and typed frame commands; the effectful loop calls the ONE static frame-driver module linked into its image (`os_net_virtio`, or, once HW-HAL lands, a HW-HAL `LinkBackend` module), never a function stored in a record (Section 7.1); v1 requires Ethernet II framing. Interface addresses, prefixes, gateways, and MTUs come only from the certified interface table; there is no DHCP and no native IPv6 in v1.
- **Ethernet II**: received frames 14 to 1,514 B excluding FCS (virtual NICs may deliver unpadded frames); destination equals the interface MAC, or broadcast for ARP only; VLAN-tagged frames dropped; transmitted frames padded to 60 B with ZERO bytes (Section 7.1; the MAC appends the FCS), so the 50 B logical frame of vector A.3.3 leaves as 60 B plus FCS.
- **ARP**: dynamic resolution for on-link destinations only, accepting only a reply to a LIVE pending request on the RECEIVING interface whose SENDER protocol address equals the pending next hop and whose TARGET protocol address and target hardware address are our interface's, at the current `ifc_epoch`, with a unicast sender hardware address that is not our own and equals the frame's Ethernet source address (the certified host map carries no MAC addresses); the kernel answers an ARP request only from a sender whose protocol address is an on-link unicast address of the receiving interface's prefix (not the network, broadcast, or an own address) that does not classify `ZONE-DENY`, with a unicast sender hardware address; ARP probes (sender protocol address `0.0.0.0`) are dropped silently; an entry's expiry is checked at every lookup (so no entry is USED past its 60 s TTL; the periodic sweep only RECLAIMS expired entries and is not a removal deadline; expiry compares readings of the monotonic timer service, which `T2` keeps as 64-bit boot-relative milliseconds and `T1` as 32-bit deltas with wrap-safe comparison under the bounded-service-gap rule below); at most 8 entries on `T1` and 256 on `T2`; TTL 60 s; at most 10 requests per second. ARP is unauthenticated: a LAN attacker can misdirect `PLAIN` traffic.
- **IPv4**: version 4; `IHL = 5` exactly (options dropped); `total_len >= 20 + transport header`, `total_len <= frame_len - 14` (trailing pad ignored); valid header checksum; no fragments (`(flags_frag & 0x3fff) == 0`, reserved flag `0`); `TTL >= 1`; martian sources (`0/8`, `127/8`, `224/4`, `240/4`, own addresses) dropped; destination must equal an own interface address (no broadcast or directed-broadcast delivery). Transmit: DF set, TTL 64, a fresh IP ID per datagram. No fragmentation or reassembly anywhere. `127/8` never crosses a NIC (and v1 has no loopback traffic at all, Section 4.8).
- **ICMPv4**: echo replies at most 10 per second (kernel control frames, Section 4.1), and only to a source that is an on-link unicast address of the receiving interface's prefix, does not classify `ZONE-DENY`, and arrived from a unicast source hardware address (a frame with a multicast or broadcast source address is dropped); every other type, including Destination Unreachable and redirects, is dropped (there is no native TCP to inform, and UDP datagrams are at most `MTU - 28` B with DF set).
- **UDP**: `8 <= length <= total_len - 20`; a non-zero checksum must verify over the pseudo-header; a zero checksum is dropped; a computed transmit checksum of `0` is sent as `0xffff`; each datagram is at most `MTU - 28` B and is exactly one reservation unit, while `max_req_bytes` and `max_resp_bytes` are cumulative per endpoint like every other ledger; empty datagrams are never sent (`chunk-len >= 1`) and received empty datagrams are dropped; connected endpoints deliver only datagrams that match the full tuple of Section 4.8. On `T1` (crypto-free, no entropy module), and on any native backend whose entropy module is absent (which then admits at most 4 `udp` endpoints, refusing a fifth with `ERR_LIMIT` before its commit), local ports are deterministic on every board: endpoint `i` (`0..3`) owns the DISJOINT range `49152 + 4096 * i .. 49152 + 4096 * i + 4095` and opens the next port of its own range after the previous one, skipping any port whose tuple is live; `T1` requires its frame driver to be qualified for completion-after-emission or a certified drain bound (Section 7.1), and its endpoint index keeps ONE conservative `next_open_not_before` deadline that later events can only move LATER, never earlier: every close and every TX completion of a closed generation sets it to at least that event's time plus the certified drain bound plus 2 s, so no port of the index (each port recurs only on its own index) is reused before its last possible emission plus the hold, and an open of the index before `next_open_not_before` fails with `ERR_LIMIT` (the 8 B word `next_open_not_before` of the endpoint record; the port cursor and that deadline survive the endpoint's release, and the deadline is a 64-bit boot-relative millisecond value, so it never wraps); if no port is usable the open fails with `ERR_LIMIT`. Local generations do not authenticate a datagram delayed on the wire beyond the hold, a stated residual; a LAN attacker can spoof datagrams from a peer's address and port, which is inherent to unauthenticated UDP and a stated residual. On `T1` the private RX buffer holds at most ONE received datagram, bound to its endpoint's index AND generation (a close or reopen of the endpoint drops it): it stays there until the matching endpoint's `net-recv` copies it out (or until 100 ms pass, after which it is dropped), and while it is occupied no further RX completion is accepted, so the device's three-entry RX ring is the only queue; `net-recv` with a buffer smaller than the datagram returns `NetErrCall(ERR_SIZE)` and KEEPS it (until a successful receive or the 100 ms hold expires). A `T1` `net-send` is ONE synchronous transaction. Step 0 runs at trap entry, before the endpoint or the ARP cache is touched, and takes precedence over everything else, including a stored terminal result; steps 1 to 5 hold, from step 1 through the commit or the failure, `NetDeliveryGate` shared, the endpoint's barrier, `NetSlotLock` shared, `DomainProvLock[dom]`, and `IfcQueueLock` (ranks 5, 6, 7, 8, 9, acquired in that order; trivially on a single-core board), and use ONE `now_ms` reading. Every failure result of steps 1 to 5 is merged by the accumulated set as it stands at that step (`K17`), and INVALIDATION TAKES PRECEDENCE over every nonterminal result: one guarded DIRECT-RESULT SELECTOR re-checks the full `ESTABLISHED` permit (re-reading the quarantine pending latch, which another shared-gate holder may have set after step 1) immediately before ANY `NetErrCall` of steps 2 and 3, and before every `net-recv` result (a successful copy-out, the `pending` result, and the undersize-receive `NetErrCall(ERR_SIZE)`), is selected, and if it fails the endpoint is FINALIZED as in step 1 instead. A step-0 refusal is a trap-level argument failure, depends only on the caller's own arguments, and publishes nothing:

- **0:**
  - **Action:** IMMUTABLE INPUT and shape: the payload lies in caller-private memory that is neither shared with another principal nor device-backed and is frozen (on a multi-core board the trap layer completed and acknowledged the write-freeze before this step; Section 2.5), and `1 <= len <= MTU - 28`
  - **On failure:** a trap-level `ERR_ARG` (rolled back by `os-trap`, Section 4.9); nothing was touched
- **1:**
  - **Action:** RESULT SELECTION: a stored terminal result is selected; otherwise the `ESTABLISHED` permit (`READY`, `source-live`, quarantine predicate `0`, live interface) is evaluated, reserving nothing
  - **On failure:** a stored result is returned; a failing permit FINALIZES the endpoint: it becomes `CLOSING` and the call stores its compact terminal result (`NetErrReset` if no unit was ever claimed, else `NetErrIndeterminate`, with the allowlisted code; the FIXED non-merging `quarantined` result of Section 4.1 if the merge fails) and returns it, never `NetErrCall`
- **2:**
  - **Action:** the `S8` check on the live tuple: `os-net-tx-chunk-ok` and AlienFS `os-acc-check-egress` with sink `16`, charging nothing
  - **On failure:** the payload ledger relation alone failing (`os-net-chunk-admit`): `NetErrCall(ERR_QUOTA)`; any other failure: `NetErrCall(ERR_RIGHTS)`
- **3:**
  - **Action:** the ARP LOOKUP for the next hop, which adds `PEER` to the set whether it hits or misses and whether or not a request is sent (the cache's state is peer-derived); on a HIT, RESERVE a free TX buffer and its post credit for the datagram
  - **On failure:** Every `NetErrCall` here goes through the direct-result selector above and is merged by the set (now containing `PEER`). On a HIT with no free TX buffer or credit: `NetErrCall(ERR_LIMIT)`. On a MISS: only if BOTH the 10 per second rate credit and a free TX buffer with its post credit are available, the ARP request is built and posted through the checked-emission primitive (Section 4.1), and its result decides: `posted` (the request's buffer and credit stay charged until its TX completion) gives `NetErrCall(ERR_LIMIT)`; `invalidated` releases the unused buffer and credit and FINALIZES the endpoint as in step 1; without both credits no request is sent and the call returns `NetErrCall(ERR_LIMIT)`
- **4:**
  - **Action:** charge the payload ledger (ticket) and PREPARE the direct result's merge over the set
  - **On failure:** a merge preparation that fails emits nothing, releases everything, and finalizes as in step 1
- **5:**
  - **Action:** checked post (the checked-emission primitive of Section 4.1, which here can only return `posted` or `invalidated`, since the credit was reserved at step 3): assemble the Ethernet, IPv4, and UDP headers in the 64 B private header scratch, then re-check the FULL `ESTABLISHED` permit after the post credit was obtained and before the first driver-visible write (re-reading the mutable quarantine pending latch, with the same `now_ms`) and that the queue is live for the endpoint's `ifc_epoch`, write the headers and the payload into the reserved DMA buffer, post it, COMMIT the prepared merge (applied under the `DomainProvLock[dom]` held since step 1, so no concurrent merge is lost), and return `NetOk`
  - **On failure:** a refused re-check or post is the NO-COMMIT edge: the prepared merge is discarded, the DMA bytes are unchanged, the buffer, credit, and ticket are released, and the call finalizes as in step 1

Every `T1` call runs step 1 as its RESULT SELECTION (a helper, not an early return): `net-send`, `net-recv`, and `net-poll` return the selected result (on `T1`, unlike other backends, `net-poll` may therefore FINALIZE an invalidation: it stores the terminal result and applies its merge); `net-close` selects the result the same way (or, on a live endpoint, the Section 4.2 close result: `NetOk` when no claimed unit is outstanding, else the sanitized cancellation), then in the same transaction sets `cancelled = 1`, drops the endpoint's private RX hold, refunds its unused ledgers, releases the handle, and returns the result; the endpoint INDEX is reused only after every TX post of its generation has completed or the interface has retired (the outstanding-post count of Appendix A.6), and a second `net-close` of the released handle fails at the trap level with `ERR_PERM`, like every foreign or stale handle (Section 4.9). An invalidated endpoint (revocation, lease expiry, quarantine, interface fault) is therefore finalized by the first call that observes it, with no broker loop. `NetErrCall` means the endpoint operation continues: no reservation, charge, or milestone of the endpoint remains, and the only state it leaves is a `PEER` addition, an applied merge, and, for an ARP miss whose request was posted, that request's TX buffer and credit, charged to the INTERFACE (not to the endpoint's outstanding-post count) until its completion, with the rate credit consumed; a request that was not sent consumes no rate credit. TX credit is bound to the endpoint generation, and an endpoint index is not reused until every post of its previous generation has completed or the interface has retired. This is `T1`'s named exception to the general rule that a complete frame is first built in broker-private memory (Section 7.1). The `T1` RX hold is PRIVATE until a successful `net-recv`, which copies and publishes the datagram in one guarded receive transaction (an undersize buffer returns `NetErrCall(ERR_SIZE)`, merged with `PEER` because it reveals the datagram's size, and leaves the datagram and its ledger unchanged). `T1` keeps its own deterministic tuple hold (the endpoint index's monotone `next_open_not_before` deadline) instead of the general retirement-token table of Section 4.6. The `T1` driver loop's 60 s timer only RECLAIMS expired ARP entries; their use is bounded by the lookup-time expiry check above. The wrap-safe 32-bit comparisons assume a bounded service gap, which is checked on the FULL-WIDTH clock: the loop keeps its last service time as one 64-bit boot-relative reading (the clock the port hold already uses), and a reading more than `2^30` ms after it is a CLOCK DISCONTINUITY; EVERY `T1` timer comparison (an ARP lookup, the RX-hold check, the port hold, the rate window) first runs this check and, on a discontinuity, flushes the ARP cache and the RX hold and EXPIRES both rate windows (ARP requests and ICMP echo replies) before comparing.

### 6.7 Native TCP (Deferred)

Native TCP is not part of v1: validator `V11` admits only `scheme_mask = 32` (`udp`) on the native backends, `os_net_tcp` is not built, and no native record ever holds a TCP state. A later amendment must define native TCP's claim, emission, close, and `TIME-WAIT` model (Section 2.5). On `host`, TCP is the host's (`acr_net`, `acr_tls`). Ephemeral `udp` source ports on native backends with an entropy module are chosen randomly in `49152..65535`, skipping tuples in use or within the 2 s hold of Section 6.6, which is kept in a bounded table of 256 retired tuples per interface whose entries are RESERVED as tokens at admission (Section 4.6: at most 64 per domain generation; an entry follows the `LIVE -> CLOSED_DRAINING -> HELD -> FREE` machine of Section 4.6; when no token is available, or no usable port is found in 16 draws, the open fails with `ERR_LIMIT` before its commit); IP IDs and ring indices are protocol-local modular fields that wrap, distinct from authority epochs and IDs, which never wrap.

---

## 7. NIC Driver Isolation & Recovery (`native`, `native-vmm`)

### 7.1 Authority, Data Path & Completion Protocol

- `nic_drv` holds only: MMIO capability for its device window, an IRQ capability (`os-right-i`), descriptor-level access to rings whose buffers the kernel allocated with its device allocator (the device-backed designation of Section 4.5; never `dma_alloc_pinned`) and mapped for the device in the driver's IOMMU domain, and an IPC channel to the broker. It holds no NetCaps and has no access to broker or application memory.
- **Trust statement**: the IOMMU confines device DMA to the mapped buffers, so a compromised driver cannot read broker or application memory or TLS keys, and on TLS connections it sees only headers and ciphertext. For `PLAIN` connections, however, the driver can read TX buffers and make the device transmit them to any destination; `nic_drv` is therefore in the confidentiality and destination TCB for `PLAIN` bytes, and v1 restricts `PLAIN` to on-link `ZONE-LAN` peers by certification. On TLS connections (once native TLS exists) a compromised driver is an availability and traffic-analysis adversary only.
- **Platform requirements** (`native`), in two DISJOINT rows. (a) A RING-3 hardware driver (`nic_drv`): virtio devices MUST negotiate `VIRTIO_F_ACCESS_PLATFORM` so device DMA is translated by the (v)IOMMU; interrupt remapping is enabled; `nic_drv` has its driver ID from the driver range (Section 2.5); for PCIe passthrough ATS is disabled and ACS is enabled. (b) A frame driver LINKED INTO THE KERNEL on a `T1` board without an IOMMU (Section 7.4): the interface is bound to a KERNEL driver instance and generation (not `nic_drv`), the driver negotiates without `VIRTIO_F_ACCESS_PLATFORM`, programs only kernel-pool buffers (pool-only), and requires the board's qualification, including board-qualified interrupt ownership and drain by the kernel's own handler; the Ring-3 driver-ID and interrupt-remapping requirements are WAIVED for this row only, which is never available to a Ring-3 driver. On both rows, a non-coherent platform gets native networking only if HW-HAL's `dma-sync-for-cpu` and `dma-sync-for-device` primitives are present (otherwise the broker refuses to bring the interface up).
- **Completion protocol (`K12`)**: the broker keeps a record `(buf_id, gen, state in {FREE, POSTED, COMPLETED})` for every RX and TX buffer, with a 64-bit `gen` that saturates (a buffer whose `gen` reaches `MAX` is retired). It posts a buffer by sending `(ifc_epoch, buf_id, gen, iova, len)` to the driver; the driver reports completions as `(ifc_epoch, buf_id, gen, len)`. A completion is accepted only if `ifc_epoch` is live and the buffer is `POSTED` with the same `gen` on the SAME queue it was posted to; RX and TX completions are validated separately, keyed by queue and posted-buffer identity. RX (NORMALIZED at the frame-driver boundary by the effectful loop, using the static driver module's constants; virtio: `rx-prefix = 12`, `rx-span = 1,526`; a HW-HAL `LinkBackend`: `rx-prefix = 0`, `rx-span = 1,514`): `len < rx-prefix` or `len >` the POSTED length `rx-span` is a ring-invariant violation (a device that reports more bytes than its descriptor allowed is faulty; an oversize frame a peer sends, for example a VLAN-tagged one, is dropped by the device or the VMM before any DMA and never completes: this PRE-DMA OVERSIZE DROP is one of the frame driver's QUALIFICATIONS below); otherwise `frame_len = len - rx-prefix`, a `frame_len < 14` (a runt a peer can send) is a frame DROP whose buffer is recycled (`COMPLETED -> FREE`, `gen += 1`, as for every recycled RX buffer) through the REPOST primitive below, and an accepted frame has `14 <= frame_len <= 1,514`, parsed at offset `rx-prefix`. TX: a used length of `0` (what the reference VMM reports) or the posted length is a successful transmit, and any other value is a ring-invariant violation; then, for an RX buffer, the broker marks it `COMPLETED`, synchronizes the CPU view on non-coherent platforms (the HAL `dma-sync-for-cpu` step; x86-64 is coherent), copies the bytes into broker-private non-DMA memory, marks it `FREE`, increments `gen`, synchronizes it for the device (`dma-sync-for-device`), and recycles it through the ONE guarded REPOST primitive used for every RX buffer (runts included): under `IfcQueueLock` it checks the quarantine predicate and the queue's `ifc_epoch`, and that final check is the repost's LOGICAL ADMISSION; a repost admitted before a concurrent `PENDING` compare-and-set may still be enqueued (part of the stated tail, bounded by the RX ring), and none is admitted after it, so after `PENDING` an RX completion is drain-and-account only (its bytes are dropped and the buffer stays `FREE` and unposted); for a TX buffer, the broker marks it `FREE`, increments `gen`, and returns its post credit to the interface (a TX buffer is never reposted: its next use is a new checked emission). A duplicate, out-of-range, unknown, or malformed completion of the CURRENT generation is a ring-invariant violation (Section 7.2); a completion carrying an old `ifc_epoch` or `gen` during or after retirement is an expected drop, not a violation. Each buffer is returned exactly once per generation; plaintext produced by TLS decryption never enters DMA-visible memory.
- **Zero padding** (a property of every transmitted Ethernet frame, independent of the driver and of any descriptor prefix): every frame shorter than 60 B is padded to 60 B with ZERO bytes from the encoder's LOGICAL frame length (`14 +` the IPv4 `total_len` for IPv4, `42` for ARP) up to 60, written inside the checked emission (and, for the kernel control frames of Section 4.1, ARP and ICMP echo replies, inside their own post section) BEFORE the DMA synchronization and the handoff, on virtio, on a HW-HAL `LinkBackend`, and on `T1`, so no stale byte of an earlier frame in the same buffer ever leaves.
- **TX descriptor encoding** (virtio frame drivers; a HW-HAL `LinkBackend` takes the bare, zero-padded Ethernet frame): every TX post is the 12 B virtio-net header, ALL ZERO (no offload: `flags = 0`, `gso_type = VIRTIO_NET_HDR_GSO_NONE`, no checksum offload; any other value is forbidden and the reference VMM rejects unsupported flags), followed by the zero-padded Ethernet frame; the descriptor length is `12 +` the padded frame length (so the 50 B logical frame of vector A.3.3 is posted as one 72 B descriptor whose bytes 62 to 71 are zero, a descriptor-level fixture of `tests/run_aliennet_integration_test.aln` (`anet-4`) that first sends a long datagram through the same buffer, with matching fixtures for a short UDP datagram and an ARP request on both virtio and a `LinkBackend` stub); the same encoding applies to a virtio `T1` post (step 5).
- **TX**: the broker builds each complete frame in broker-PRIVATE memory (on `T1`, the named immutable-input exception of Section 6.6) and copies it into a device-mapped TX buffer only inside the checked emission, after reserving that buffer and its post credit and after the final check (Section 4.1); the post is the handoff, and `nic_drv` (or, with a kernel-linked driver, the broker itself) is the producer of the virtqueue's available index. A posted TX buffer stays charged to the interface until its TX completion or the interface's retirement.
- **Frame-driver qualifications** (for virtio, a HAL `LinkBackend`, and the kernel-linked `T1` driver alike, recorded in the platform or board qualification; a driver that lacks ANY of them is UNQUALIFIED and its interface stays down): (1) the pre-DMA oversize drop (the reference VMM's pre-copy length check is its evidence there); (2) either COMPLETION-AFTER-EMISSION (a TX buffer's return implies its frame has left the device; the reference VMM transmits before it publishes the used entry) or a certified queue-drain bound past that return; (3) for a HAL `LinkBackend`, the non-waiting post credit and repost interface of the qualification below.
- **Placement**: no DMA buffer or virtqueue crosses a page boundary, so DMA pages need not be contiguous in IOVA or physical space. Each RX buffer has a BACKING capacity of 1,536 B and is posted, at its initial post and at every repost, with `len =` the selected driver's `rx-span` (virtio: 1,526 B, the 12 B header plus a 1,514 B frame, which fits the reference VMM's 1,526 B descriptor maximum; a HAL `LinkBackend`: 1,514 B); completion lengths are in the same units and exclude the FCS; the HAL's non-waiting repost interface is part of its `LinkBackend` qualification, and a HAL frame driver stays disabled until its initial posts and reposts are shown to program exactly `rx-span`. Virtqueue ring indices are protocol-local modular fields that wrap; completion generations saturate (Section 7.1 above).
- **HW-HAL `LinkBackend` qualification**: a `LinkBackend` is enabled only if it supplies a NON-WAITING post credit that, once acquired under `IfcQueueLock`, guarantees the handoff of the frame written after it (HW-HAL's closure of the device either precedes the credit's acquisition, so the credit fails, or retires an already accepted post as `fenced` or `lost`); a backend without such a credit stays disabled.
- **Lent buffers with HW-HAL**: once HW-HAL lands, every buffer lent to the device comes back to the broker with HW-HAL's `fenced` or `lost` acknowledgment (HW-HAL Sections 7.7 and 7.8); the broker alone moves a `fenced` buffer to `FREE`, scrubs it, and reposts it after its own retirement steps, and never reuses a `lost` buffer.

### 7.2 Fault Handling & Teardown Order

Triggers: CPU fault in the driver (`#GP`, `#PF`), a ring-invariant violation, a missed 500 ms watchdog, a HW-HAL fault request, or a planned teardown (`net-quiesce`, Section 7.5). **Lifecycle state machine** (per interface, changed only under exclusive `NetDeliveryGate`): `UP -> FENCING` (the step-1 fence, which issues a fresh LIFECYCLE TICKET bound to the new `ifc_epoch` and records the cause: fault or planned) `-> DOWN` (steps 2 to 6 done; the device is relinquished) `-> STARTING` (a ONE-SHOT compare-and-set, taken by the automatic recovery after a fault or by exactly one authorized `net-resume` after a quiesce; a second claimant fails with `ERR_STATE`) `-> UP` (publication), and `DEAD` from any state when the device cannot be retired. Further edges: `STARTING -> DOWN` when the `STARTING` owner abandons its start (its resume was cancelled or its admin slot revoked, or hardware initialization failed) after it has confirmed the retirement of everything it created (`DEAD` if it cannot); `STARTING -> FENCING` when a new fault or a planned quiesce arrives during a start (the new fence supersedes the start's ticket, and the old owner retires what it created before relinquishing the device); and a quiesce of an interface already `DOWN` after a fault marks it planned, which cancels its automatic recovery. Exactly one worker owns the physical device at a time: the ticket holder; a replacement never touches the device until the previous owner has relinquished it (it waits for that OUTSIDE every AlienNet lock); acknowledgments, provisional driver resources, and publication carry the ticket, and a worker whose ticket was superseded retires what it created instead of publishing it. A planned quiesce supersedes an automatic recovery. The quiesce fence re-checks the admin slot (`os-net-admin-allowed-core` under `NetSlotLock` shared) and its operation (the `OpRecord` barrier) at the fence itself, and after the fence the teardown is not cancellable by `net-close` of the admin handle. **HW-HAL fault join** (HW-HAL v1.6 Section 7.7): HW-HAL masks the device and denies admission, sends the broker a fault request, and waits for the broker's epoch-retirement acknowledgment (sent after step 1) before handing the device back; the broker never takes a HW-HAL lock, and lent buffers return `fenced` or `lost`.

- **`UP`:**
  - **Event:** fault, HW-HAL fault request, or planned quiesce
  - **To:** `FENCING` (new ticket; cause recorded)
  - **Who acts:** the fence owner runs steps 1 to 6
- **`FENCING`:**
  - **Event:** steps 2 to 6 confirmed
  - **To:** `DOWN` (the recorded cause)
  - **Who acts:** the fence owner relinquishes the device
- **`FENCING`:**
  - **Event:** any retirement acknowledgment cannot be confirmed (handler or worker drain, stop, or unmap)
  - **To:** `DEAD`
  - **Who acts:** pages stay pinned and excluded for the boot; network quarantine is entered and a joined quiesce returns `device_dead`
- **`FENCING` (planned):**
  - **Event:** fault
  - **To:** `FENCING` (planned)
  - **Who acts:** the fault is ABSORBED: the running fence already retires the device and continues unchanged to `DOWN` (planned), so no automatic recovery follows; the quiesce completes with its own outcome; an absorbed HW-HAL fault request is acknowledged with the running fence's epoch retirement, since step 1 has already happened
- **`FENCING` (planned) or `DOWN` (planned):**
  - **Event:** planned quiesce
  - **To:** unchanged
  - **Who acts:** a second quiesce joins the running fence as a passive waiter, or completes at once with `NetOk` on `DOWN` (planned) (Section 7.5)
- **`DEAD`:**
  - **Event:** planned quiesce or `net-resume`
  - **To:** `DEAD`
  - **Who acts:** none: both are fresh refusals, `NetErrClean(ERR_STATE)` (the quiesce's with `code = "device_dead"`; Section 7.5)
- **`DOWN` (fault):**
  - **Event:** automatic recovery wins the compare-and-set
  - **To:** `STARTING` (new ticket)
  - **Who acts:** the recovery worker owns the device
- **`DOWN` (planned):**
  - **Event:** an authorized `net-resume` wins the compare-and-set
  - **To:** `STARTING` (new ticket)
  - **Who acts:** the resume worker owns the device
- **`DOWN` (fault):**
  - **Event:** planned quiesce
  - **To:** `DOWN` (planned)
  - **Who acts:** none: the device is already retired; the automatic recovery is cancelled and the quiesce completes at once
- **`FENCING` (fault):**
  - **Event:** planned quiesce
  - **To:** `FENCING` (planned)
  - **Who acts:** the quiesce JOINS the existing fence: under exclusive `NetDeliveryGate` it re-checks its admin slot and operation and converts the fence's cause to planned, so the fence ends in `DOWN` (planned) and no automatic recovery follows; no second device owner is created; if the joined fence ends `DEAD`, the quiesce returns `NetErrReset` with `code = "device_dead"`
- **`STARTING`:**
  - **Event:** publication passes (ticket current, network `NORMAL`, admin checks for a resume)
  - **To:** `UP`
  - **Who acts:** the starter
- **`STARTING`:**
  - **Event:** the starter abandons (resume cancelled or its slot revoked, or initialization failed)
  - **To:** `DOWN` (same cause) after the starter confirms the retirement of what it created; `DEAD` if it cannot
  - **Who acts:** the starter
- **`STARTING`:**
  - **Event:** fault or planned quiesce
  - **To:** `FENCING` (new ticket)
  - **Who acts:** step 1 runs EXACTLY ONCE, in this superseding transition (one epoch bump, the new ticket); the superseded starter retires its partial start and relinquishes; the new fence owner waits for that outside every AlienNet lock and then RESUMES at step 2 (or the corresponding HW-HAL join) with that same ticket and epoch; if the starter cannot confirm its retirement, the interface becomes `DEAD`
- **any:**
  - **Event:** second claimant of `STARTING`; stale ticket at publication
  - **To:** unchanged
  - **Who acts:** the claimant fails with `ERR_STATE`; a stale worker retires what it created

Steps, in this order (the order of HW-HAL Section 7.7, which replaces steps 2 to 4 on hardware once it lands):
1. **Fence** (the reset's linearization point, Section 4.1): under EXCLUSIVE `NetDeliveryGate`, set `ifc_up[ifc] = 0`, bump `ifc_epoch[ifc]`, mark every record bound to the interface `CLOSING`, retire the interface's queues under their `IfcQueueLock`, and invalidate the interface's ARP and DNS cache entries (keyed by `ifc_epoch`). From now on every reservation, claim, frame emission, and old-epoch completion on the interface fails or is dropped, and every waiter is woken with failure.
2. **Interrupts and driver**: the interrupt context only latches and masks the device's vectors; a worker then clears the device's interrupt-remapping entries, invalidates the interrupt entry cache, and waits for in-flight handlers to drain; it revokes the driver's MMIO, IRQ, and IPC capabilities with a TLB shootdown of its mappings (as in `docs/ALIEN-OS-SMP-NET.md` Section 4) and stops the driver domain.
3. **Device stop**: for PCI devices clear Bus Master Enable, perform a non-posted configuration read of Device Status (with Relaxed Ordering and ID-Based Ordering disabled), and wait (at most 100 ms) for Transactions Pending to clear; for virtio write `VIRTIO_STATUS = 0` and poll for `0` (100 ms); on timeout issue a Function Level Reset and poll again. This read is part of STOPPING the device; it does not qualify any buffer for reuse (HW-HAL v1.4: only the drain-qualified invalidation of step 4 does).
4. **DMA context**: abort the device's IOMMU context and unmap its mappings with a DRAIN-QUALIFIED IOTLB invalidation (HW-HAL Section 7.3).
5. **Outcomes**: deliver the outcome of every aborted record (by milestone; burns are never undone).
6. **Disposition**: the old buffers keep their device-backed designation, stay pinned, and are never reused unless HW-HAL has returned `fenced` for each of them (Section 4.5); a device whose steps 3 and 4 cannot be confirmed is marked dead and network quarantine is entered. WITHOUT HW-HAL, the interface stays down for the rest of the boot on every native backend (an interface fault is terminal). WITH HW-HAL, and only if step 2 confirmed that interrupt handlers and the driver's workers are retired and its mappings revoked, every lent buffer came back `fenced`, the network state is `NORMAL`, and `ifc_epoch < MAX`, the owner of the `STARTING` transition may re-initialize (automatically after a fault, and only through an authorized `net-resume` after a quiesce): it spawns `nic_drv` at a fresh generation, re-initializes the device, and publishes `ifc_up = 1` (`STARTING -> UP`) under exclusive `NetDeliveryGate` only if its ticket is still current for the current `ifc_epoch`, `net_quarantine_pending = 0`, and, for a resume, the admin slot passes `os-net-admin-allowed-core` under `NetSlotLock` shared and its operation is live under its `OpRecord` barrier. On `T1` (no allocation after init) and on `native-vmm` an interface fault is always terminal for the boot.

Stale input that a device or VMM still delivers is ordinary untrusted network input: it is accepted only through a current-generation completion and then classified like any other frame.

### 7.3 `native-vmm` (Reference VMM) Contract

The KVM reference VMM of [`docs/ALIEN-OS-SMP-NET.md`](ALIEN-OS-SMP-NET.md) offers virtio-mmio without `VIRTIO_F_ACCESS_PLATFORM` or interrupt remapping. Instead, it validates every ring and buffer address against one fixed, contiguous software DMA aperture. `native-vmm` is therefore a separate backend: the VMM is in the TCB in place of the IOMMU, and the aperture must contain every buffer the broker posts and nothing else the broker owns. Because the aperture cannot be shrunk or moved and the VMM's notify, RX, and poll workers keep running across a device reset, an interface fault on `native-vmm` is terminal for the boot (Section 7.2 step 6): step 2 keeps the revocation of the driver's MMIO, IRQ, and IPC capabilities and the stopping of the driver, while its interrupt part is VACUOUS (the reference VMM's virtio-net is polling-only and injects no device interrupts, and there are no interrupt-remapping entries to clear), step 3 becomes a VMM device reset (status readback `0`), step 4 is vacuous, and the aperture's pages are never handed to anything else. Every other rule of Sections 7.1 and 7.2 applies unchanged; re-initialization on the reference VMM needs a VMM amendment. **Queue and aperture profile**: the reference aperture is `[G_NET + 0x1000, G_NET + 0x43000)`, 66 pages (`0x42000` B), so `native-vmm` uses two 64-entry split queues, one 4 KiB page each (a 1,024 B descriptor table, a 134 B available ring, and a 518 B used ring), and 64 RX plus 64 TX buffers of 1,536 B placed two per page (64 pages), which fills the aperture exactly (not the generic `T2` ceiling of 256 TX buffers); at boot the broker asserts that every ring and buffer lies inside the aperture, that no two overlap, and that nothing else it owns does, or the interface is not brought up.

### 7.4 Platforms Without an Enforceable DMA Boundary

Without an IOMMU (or an equivalent aperture), the KERNEL-LINKED `T1` frame driver and its device are in the TCB for every guarantee (the platform attestation records `dma_boundary = 0`): embedded `T1` targets without an IOMMU link the frame driver into the kernel image and state this explicitly. On such a board EVERY other enabled bus master must also be QUALIFIED under the permanent rule and interlock of `K18` (Section 1.3: programmed only by certified kernel or TCB code under a pool-only contract), or stay disabled, or the boot mints zero endpoint grants. A Ring-3 `nic_drv` is never admitted without an IOMMU: the kernel-linked `T1` frame driver is the ONLY no-IOMMU option (Section 7.1), so `T2` native requires an IOMMU or the reference VMM's aperture. Their teardown replaces Section 7.2 steps 2 to 4 with a BOARD-QUALIFIED stop: the board's certification names the device's stop register sequence and an acknowledgment readback, plus the drain of the kernel's own interrupt handler; step 4 is vacuous (no IOMMU), the device's buffer pages are excluded from every other use for the rest of the boot, and the interface never restarts. A board without a qualified stop acknowledgment cannot confirm retirement, so any `T1` fault or quiesce ends in `DEAD` there.

### 7.5 Power Transitions

- `net-quiesce(ifc)` (`NET-ADMIN`): a planned teardown (synchronous on `T1`, which has no admin handles): Section 7.2 steps 1 to 6 run without a fault and WITHOUT automatic re-initialization; every record on the interface is aborted with its outcome by milestone; the device may then be suspended.
- `net-resume(ifc)` (`NET-ADMIN`): only where Section 7.2 step 6 permits re-initialization (HW-HAL present, every lent buffer `fenced`, network state `NORMAL`); it runs that re-initialization. Elsewhere, including `T1` and `native-vmm`, it returns `ERR_NOSYS` and a quiesced interface stays down until reboot. No connection survives a quiesce in v1.
- **Admin commitment points and outcomes** (an admin operation installs no connection, so its `M1` is defined here, and the generic Section 4.2 table then applies unchanged: `NetErrClean` before `M1`, `NetErrReset` after it, since an admin operation has no `M2`). An admin operation reaches `M1` in the FIRST section in which it changes the lifecycle; its terminal result is ELECTED exactly once, under its `OpRecord` barrier, in the section that makes the final lifecycle transition (cleanup never elects again; that section holds exclusive `NetDeliveryGate`: it elects the owner and RELEASES the owner's barrier, then takes each passive waiter's barrier separately, one at a time, so the ascending-ID rule of Section 4.1 is never violated and no holder can contend), and `net-close` returns an already-elected result. By the interface's state when the operation's section runs:

- **`UP`:**
  - **quiesce:** its own step-1 fence is `M1`; elected with the fence's end: `NetOk` at `DOWN` (planned), `NetErrReset` with `code = "device_dead"` at `DEAD`
  - **resume:** `NetErrClean(ERR_STATE)` (a fresh refusal)
- **`FENCING` (fault):**
  - **quiesce:** JOINS: the cause conversion is `M1`; elected with the fence's end, as for `UP`
  - **resume:** `NetErrClean(ERR_STATE)`
- **`FENCING` (planned):**
  - **quiesce:** joins as a PASSIVE waiter with no `M1` (it changes nothing), after its admin slot and operation are checked when it registers; elected with the fence's end: `NetOk` at `DOWN` (planned), or `NetErrClean(ERR_STATE)` with `code = "device_dead"` at `DEAD` (a pre-commitment failure, since it committed nothing)
  - **resume:** `NetErrClean(ERR_STATE)`
- **`DOWN` (fault):**
  - **quiesce:** the conversion to `DOWN` (planned) is `M1`, and `NetOk` is elected in the same section
  - **resume:** `NetErrClean(ERR_STATE)` (the automatic recovery owns a fault)
- **`DOWN` (planned):**
  - **quiesce:** an explicit no-op: `NetOk` at once, with no `M1`
  - **resume:** winning the `STARTING` compare-and-set is `M1`; elected `NetOk` atomically with `STARTING -> UP`, or the abandonment cause or `device_dead` atomically with `DOWN` or `DEAD`; if a fault or quiesce supersedes it (`STARTING -> FENCING`), the superseding fence section elects `NetErrReset` with `code = "interface_reset"`
- **`STARTING`:**
  - **quiesce:** the superseding fence (`STARTING -> FENCING`) is `M1`; elected with the fence's end, as for `UP`
  - **resume:** `NetErrClean(ERR_STATE)` (a second claimant)
- **`DEAD`:**
  - **quiesce:** `NetErrClean(ERR_STATE)` with `code = "device_dead"` (a fresh refusal)
  - **resume:** `NetErrClean(ERR_STATE)`

A `net-close` before `M1` returns `NetErrClean` with `code = "cancelled"` (a passive joined quiesce simply stops waiting); after `M1` and before the election, a quiesce's close elects `NetErrReset` with `code = "quiesce_committed"` while the teardown continues under cleanup permits, and a resume's close elects `NetErrReset` with `code = "cancelled"`, after which the starter abandons (`STARTING -> DOWN` after its confirmed retirement, or `DEAD`).

The synchronous `T1` quiesce returns its completion result directly (it has no handle).

---

## 8. Browser Wasm Backends (`T3-Wasm`)

### 8.1 Confinement

- Alien application modules are instantiated with an import object containing only the AlienOS syscall shim (`KernelPort`); no JavaScript glue exposing `fetch`, `WebSocket`, `XMLHttpRequest`, `EventSource`, `navigator.sendBeacon`, or DOM network sinks is reachable from application code.
- The demo page applies the AlienFS "Profile B" Content Security Policy with `connect-src` restricted to the certified live hosts: an exact host contributes `https://<host>:<port>` and a suffix wildcard `*.<suffix>` contributes `https://*.<suffix>:<port>`, with the grant's port when it is not 443 (every `browser-live` grant has a SINGLE port, `port_min = port_max`, validator `V8`, so the port is exact; `https:` when some grant uses `*`; `'none'` in mock mode), `default-src 'self'`, and no script evaluation beyond `'wasm-unsafe-eval'`; CSP is a defense-in-depth SUPERSET for every wildcard (a CSP `*.<suffix>` also matches deeper subdomains, which the broker's single-label rule refuses, and `https:` matches every host), and the bridge is the enforcement point; workers are created only by the trusted bridge; the page registers no service worker.

### 8.2 `browser-live` (Reduced Guarantees)

**Execution model** (a deployment requirement): the broker state AND the AlienFS state it consults (`DomainState`, `DeliveryGate`) live in the bridge's Wasm instance, and the bridge, the broker, and every `fetch` call run on ONE JavaScript thread; after the `net-request` call has staged the body and returned its handle, the bridge runs `B1` as ONE broker-loop step on that thread, invoking `fetch` synchronously inside the step. One step runs to completion before any other call or step on that page starts, which makes `B1` a single atomic transaction. `dial`, `session`, and every zone input are NEVER evaluated, so no zone or TLS fact is fabricated.

- **`B0`:** Canonicalize the URL and apply the special-use name rule of Section 5.1 (`localhost`, `*.local`, `*.internal`, and the others are refused); an IP-literal host passes `host-ip = 1` to the name root, which rejects it because `browser-live` grants use `tls_mode = 1`
- **`B1`:** ONE broker-loop step, in this order: (a) validate the method and caller headers (rules below), reserve the bridge record, the handle's result storage, the in-flight slot (at most 16 per domain generation), and the ledger charges (fallible ledger admission happens HERE, before any burn), move the staged body, if the request HAS one, into a bridge-owned `ArrayBuffer` (an ABSENT body is passed to `Request` as no body at all, never as an empty `ArrayBuffer`, so a bodyless `GET` or `HEAD` constructs; an empty `POST` body is an empty `ArrayBuffer`) (at most `max_req_bytes`; at most 4 MiB of staged bodies plus 1 MiB of URLs and headers per domain generation, else `ERR_LIMIT`; both copies are charged while the move runs), create the record's `AbortController`, and construct the immutable `Request(s, {method, headers, body, signal, credentials: "omit", redirect: "error", mode: "cors", cache: "no-store", referrerPolicy: "no-referrer", keepalive: false})` (the constructor rejects, for example, a `GET` with a body); (b) evaluate `os-net-resolve-allowed-core` with `needs-query = 1` on live state and AlienFS `os-acc-check-egress(req_sink = 16)`; (c) require `!("serviceWorker" in navigator) || navigator.serviceWorker.controller === null` and `new URL(s).href === s` for the canonical serialization `s`; (d) commit the reserved ledger charges (infallible) and, for a `ONESHOT` slot, burn it (refused if `active = 0` or `burned_by` is set), and INSTALL the bridge `ConnRecord` directly as `READY` (nothing caller-visible; the bridge's only record states are `READY` and `CLOSING`, and its read and publication projection is `conn-open = 1` exactly when `READY`, plus `source-live` over the slot, with no TLS or zone facts, which the browser owns, Section 8; `B1` is the bridge's combined reservation and CLAIM, so `M1` is reached here and `M2` at (e)); (e) call `fetch(request)` exactly once; this call is `M2`, and ownership of the request passes to the browser. Any failure in (a) to (c) is `NetErrClean` with every reservation returned; `fetch` reports every later failure by rejecting its promise, which is `NetErrIndeterminate` (a synchronous exception after the burn, which the Fetch standard does not produce, would be treated the same way)
- **`B9`:** The status and the headers are packed INCREMENTALLY, one field at a time, into the PACKED head buffer of Section 4.6 (at most 64 KiB including the field offsets, and at most 128 fields, as on `host`; a field that would overflow either bound fails the response, never truncating it, with `NetErrIndeterminate` and `code = "head_too_large"` before the field is copied, and no header list or whole-head copy is ever materialized by the bridge) (its `Content-Length` header is WIRE metadata of the encoded representation, not a promise about the delivered length: Fetch may decode the body, so the response ledger counts DELIVERED bytes, and the head's `content-length` field is `-1` whenever the delivered length is not known); the body is read with a BYOB reader (`ReadableStreamBYOBReader`) into ONE buffer per request whose view is `min(65,536, remaining response ledger)` bytes, pulled only after the broker reserves the next unit (backpressure), each unit published through the publication transaction; a response with a null body (`HEAD`, `204`, `304`) is not read; when the remaining response ledger is `0`, the bridge reads with a 1-byte view to detect the end (`done` completes the response; a byte means the response is too large: `NetErrIndeterminate`, `code = "response_too_large"`); a returned view is owned by the bridge until its unit is published; BYOB support for `fetch` bodies is checked once at boot, and a browser without it cannot run `browser-live` (the backend is disabled); if a BYOB read nevertheless fails for one response, that request ends with a sanitized post-`M2` failure (`NetErrIndeterminate`, `code = "read_failed"`) and the bridge never falls back to an unbounded read. The browser's internal buffering is outside AlienOS accounting
- **Abort:** revocation, lease expiry, quarantine, or `net-close` calls the record's `AbortController.abort()`; bytes already handed to `fetch` cannot be recalled

- **Request rules**: methods `GET` and `HEAD` (no body), `POST`, `PUT`, `DELETE`; caller headers follow Section 6.4 (the same rejected set); an explicit `Authorization` header is allowed and reaches only the authorized origin because no redirect is followed; headers the browser forbids scripts to set (for example `Cookie`) are dropped by the browser; bodies are `ArrayBuffer`s only.
- **Working set per domain generation** (every term charged by the credit lifecycle of Section 4.6: reserved before use, transferred on publication, released once): 4 MiB of staged bodies and 1 MiB of URLs and headers, plus the transient second copy of one body while it moves into its `ArrayBuffer` (at most 4 MiB, since moves are serialized per domain); the one 2 MiB buffer pool shared by in-flight read buffers and published unread bytes; the 1 MiB head pool; 256 operation records (live and retiring) of at most 1 KiB (256 KiB; each covers the bridge record, its `AbortController` reference, and its outstanding continuation, while the browser's own allocations behind them are browser-owned and excluded); and one 64 KiB copy-out overlap while a unit moves from the bridge into the caller's memory: at most 12.3125 MiB, of which the 4 MiB transient copy exists only during a move.
- **Bridge lifetimes**: each bridge record moves `ACTIVE -> RETIRED` on NORMAL settlement (the body is complete, the response has a null body, or the end-of-body probe returned `done`) and `ACTIVE -> ABORTING -> RETIRED` otherwise. It enters `ABORTING` on abort, cancellation, revocation, quarantine, or lease expiry (it calls `AbortController.abort()`, which is BEST EFFORT for the browser's transport); it becomes `RETIRED` only when its promise and its stream reader have SETTLED or are proven detached (the continuation then releases its credit and record without publishing). Admission credit (the in-flight slot) and the backing charges (staged body, BYOB view, read buffers) are all held until `RETIRED`, so a late settlement is always counted; for `browser-live` this OVERRIDES the generic abort release of Section 4.6 for every backing the bridge still owns. Allocations the browser makes for its own transport are outside these credits. A lease expiry is also scheduled as a timer at `lease_exp`, but correctness never depends on the timer: every publication re-validates the lease against the live clock (`source-live`), so a throttled or suspended page cannot publish after expiry.
- **Redirects and rejections**: `redirect: "error"` makes the browser reject a redirect response (`301`, `302`, `303`, `307`, `308`); because Fetch reports redirects, CORS failures, and network failures the same way, every rejection is `NetErrIndeterminate` with `code = "fetch_rejected"`, and neither a status nor a `Location` is visible, so on `browser-live` no redirect can be followed by anyone; other 3xx statuses (for example `300` or `304`) are ordinary responses.
- **Derivation**: on `browser-live` the broker refuses `net-derive` to an untrusted target (including any installed application certified untrusted), because no zone is enforced there.
- **Browser-managed transport**: connection pooling, protocol selection (HTTP/1.1, HTTP/2, HTTP/3), TLS resumption, and early data are the browser's, and the bridge does not restrict them; the reduced guarantees below already exclude them.
- **Copies**: the bridge's staged `ArrayBuffer` is the only AlienOS-accounted copy of the body; copies the browser makes while constructing the `Request` and afterwards are browser-owned and outside AlienOS accounting.
- **Deployment requirement**: the page is served from an origin with no service-worker registration and registers none; the per-dispatch `controller === null` check detects but cannot prevent a later registration by same-origin content outside AlienOS's control, so a deployment that cannot guarantee a service-worker-free origin gets no `G3` or `G6` claim on `browser-live`.
- **Validator (`V11`)**: a `browser-live` policy has zero resolvers, pin sets, host-map entries, and interfaces, an all-zero CA digest, global flags `0`, and only ENDPOINT grants with `op_mask = 1` (no flows), `scheme_mask = 1`, `tls_mode = 1`, `kex_policy = 0`, `zone_mask = 4`, and `max_redirects = 0` (live mode never follows redirects).
- **Browser-managed request content** is part of the reduced guarantee: the browser adds its own headers (for example `User-Agent`, `Accept-Language`, `Origin`, `Sec-Fetch-*`) and may send a CORS preflight to the same origin before the request.

- **G1:** enforced by the bridge
- **G2:** host pattern, port, HTTPS, and no IP literals enforced; the bridge sees neither the DNS answer set (so no strict all-answers rule) nor the effective zone: DNS rebinding to a LAN address is mitigated only by the browser's Private Network Access or local-network protections where available
- **G3:** enforced (on a service-worker-free origin): the body is exactly the staged bytes
- **G4:** host-browser CA validation only; no pins, no KEX policy
- **G5:** reduced: exactly one `fetch()` per `ONESHOT` commit (the burn and the call are one synchronous transaction); the browser may still retry at its own layer
- **G6:** enforced by `redirect: "error"` (no redirect is followed), on a service-worker-free origin
- **G7:** enforced before any response byte or outcome reaches the application
- **G8:** reduced: `AbortController.abort()`; bytes already handed to `fetch` cannot be recalled

### 8.3 `mock`

A deterministic simulation (in a browser tab or a test process) with virtual hosts, fixture DNS, simulated TLS identities (SAN, pins, KEX), and injected faults, running the same broker code paths as `native` and `host` (classification, reservations, claims, deliveries, quarantine, flows). It lives in `os_net_mock`, which only test images and the separate offline DEMO image link (root `examples/alien_os/net_wasm_mock.aln`); the demo boots `aosn1_demo_t2h` on it. `mock` treats a policy's CA digest as the opaque identity of its simulated CA, so the boot-time bundle check of `V5` (which needs a real bundle) applies to `host` only. It is never a deployment backend; any certified policy may be booted on it.

---

## 9. `AOSN1` Certified Network Policy

### 9.1 Wire Layout (Version 3)

All integers little-endian; `enc_str(s) = u16_le(len) || bytes`; `addr = u8(family) || 4 bytes (family 4) or 16 bytes (family 6)`.

```text
AOSN1_wire =
  "AOSN1POL" (8 B) || u16_le(version = 3) || u8(profile) || u8(backend) || u8(global_flags)
  || aosp1_digest[32] || ca_bundle_digest[32]
  || u16_le(domain_count) || u16_le(interface_count) || u16_le(resolver_count)
  || u16_le(pinset_count) || u16_le(hostmap_count) || u16_le(grant_count)
  || domain rows    (ascending dom_id):      u64_le(dom_id) || u8(untrusted) || u8(net_recv_ok)
  || interface rows (ascending ifc_id):      u8(ifc_id) || u8(link_kind) || ipv4[4] || u8(prefix_len)
                                             || gateway_ipv4[4] || u16_le(mtu)
  || resolver rows  (ascending resolver_id): u32_le(resolver_id) || u8(mode) || u8(tls_mode) || u8(kex_policy)
                                             || u32_le(pin_set_id) || enc_str(host) || u16_le(port)
                                             || enc_str(path) || u8(addr_count) || addr*
  || pin sets       (ascending pin_set_id):  u32_le(pin_set_id) || u8(pin_count) || pin[32]* (ascending, unique)
  || host map       (ascending host bytes):  enc_str(host) || u8(addr_count) || addr*
  || grant rows     (ascending (dom_id, grant_id)):
       u64_le(dom_id) || u32_le(grant_id) || u8(cap_kind) || u8(op_mask) || u8(sink_mask) || u8(zone_mask)
       || u8(scheme_mask) || u8(tls_mode) || u8(kex_policy) || u32_le(pin_set_id) || u32_le(resolver_id)
       || u8(meta_mask) || u8(flags) || u16_le(port_min) || u16_le(port_max) || u16_le(max_conns)
       || u8(max_redirects) || u64_le(max_req_bytes) || u64_le(max_resp_bytes)
       || u8(ingress_cls) || u8(ingress_sinks) || u8(flow_method) || enc_str(flow_path) || enc_str(host_pattern)
aosn1_digest = SHA-256(AOSN1_wire)
```

- The 8-byte magic keeps the wire domain-separated from the AlienFS radix-node hash input `"AOSN1\x06"` (AlienFS Section 4.1), which shares its first 5 bytes; the fingerprint keeps the spine name `AOSN1`.
- `profile`: `0 = T0`, `1 = T1`, `2 = T1-TLS` (rejected in v1), `3 = T2`, `4 = T3-Wasm`, `5 = T3-HW`. `backend`: `0 = none` (`T0` only), `1 = native`, `2 = host`, `3 = browser-live`, `4 = native-vmm`. `global_flags`: bit0 `allow_loopback`, bit1 `allow_plaintext_lan`, other bits zero. `link_kind`: `1 = Ethernet II`. `resolver.mode`: `1 = DoH`, `2 = DNS over UDP`. `flow_method`: `0 = none`, `1 = PUT`, `2 = POST`.
- `ca_bundle_digest = SHA-256("AOSCA1" || u16_le(n) || for each certificate in ascending SHA-256(DER) order: u32_le(len) || DER)`; all-zero means "no CA bundle".
- Fixed boot defaults (never serialized): `lease_exp = 0`, `parent_slot_id = 0`, `depth = 0`, `grantor_dom = 1`, `net_epoch = live`, `slot_epoch = 1`, `active = true`. `NET-ADMIN` caps are never serialized: on every profile except `T0` (which has no broker), boot mints exactly one to `kernel` and one to `init` (`ops = 16`, `flags = 0`, `meta = 0`, `lease_exp = 0`); each counts toward its holder's 128-slot limit (`V14`). Domains without a row, other than `kernel` and `init` (`V6`) and including any future dynamic or installed-application domain, have `net_recv_ok = 0` unless a certified spawn policy sets it (Section 1.4).
- **Digest binding**: on `T2` and `T3`, boot computes `aosn1_digest` and compares it with the digest pinned in the trusted boot configuration (as AlienFS does for `AOSP1`); on `T0` and `T1`, `os_net_cert` binds it at build time. Any mismatch or validator failure mints zero network grants and leaves the network quarantined until reboot with a valid policy.

### 9.2 Boot Validator (`os_net_profiles`, All Rules Fail-Closed)

- `V1` **Framing**: exact magic and `version = 3`; counts consistent; no trailing bytes; total at most 65,536 B.
- `V2` **Enums and widths**: every field in its domain (Sections 3.1, 9.1); unknown values rejected.
- `V3` **Canonical order**: strictly ascending keys in every table; pins ascending and unique; duplicates rejected.
- `V4` **Strings** (checked with `os_net_url`, the same grammar the runtime uses): printable ASCII; resolver and host-map hosts canonical DNS names (Section 5.1) not refused by the special-use rule; endpoint host patterns per Section 5.2; by kind: a DoH resolver path and the `flow_path` of a FLOW grant are canonical origin-form paths without query or fragment, at most 1,024 B, and the DoH request head serialized from the resolver row (request line, `Host` with its `:<port>` suffix if non-default, broker headers) must fit 1,024 B; a DNS-over-UDP resolver row and every non-FLOW grant have an EMPTY path.
- `V5` **References and TLS**: every grant's `dom_id` has a domain row with `net_recv_ok = 1`, or is `kernel` or `init`, whose implicit rows satisfy this (`V6`); `pin_set_id` and `resolver_id` are `0` or exist; every pin set has `1 <= pin_count <= 8`; on `host`, a non-zero CA digest must match the configured bundle, which must contain at least one parseable CA certificate (a BOOT-TIME check, separate from the static checks over the policy bytes that every rule here performs); for grants AND resolver rows, `tls_mode in {2, 3}` requires `pin_set_id != 0`, `tls_mode in {0, 1}` requires `pin_set_id = 0`, and `tls_mode in {1, 2}` requires a non-zero CA digest (except `browser-live`, Section 8.2); `tls_mode = 0` requires `kex_policy = 0`.
- `V6` **Principals**: domain rows name only registry IDs `1..13` and, once the HW-HAL design lands, its time service `timed` (`33`); `untrusted` and `net_recv_ok` in `{0, 1}`; `kernel` (`1`) and `init` (`2`) are implicitly trusted with `net_recv_ok = 1` on every profile except `T0` (they hold the admin caps), so a row for either must say `(untrusted = 0, net_recv_ok = 1)`; `aosp1_digest` equals the booted AlienFS `AOSP1` digest; for every `dom_id` that also has AlienFS `AppGrantSpec` rows, the trust flags agree, otherwise BOTH policies are rejected; `DomainState.untrusted` is set once from the agreed value (the AOSN1 row is the source for registry domains without AlienFS rows).
- `V7` **Grant shape**: `cap_kind = 0` (listeners are deferred, Section 4.8); no grant row names `kernel` (`1`), which holds only its admin cap; grant rows naming `init` (`2`) number at most ONE, only in a `T2` policy with backend `host`, and that row matches the certified `update` envelope of Section 4.6 exactly (`op_mask = 1`, `meta_mask = 0`, `flags = 0`, `scheme_mask = 1`, `port_min = port_max = 443`, `tls_mode in {2, 3}`, `zone_mask = 4`, `sink_mask = 16`, an exact host pattern, `max_redirects = 0`, `1 <= max_resp_bytes <= 67,108,864`, `ingress_cls = 0`, `ingress_sinks = 63`; NetCap mint repeats this check), otherwise the whole policy is rejected; `os-net-ops-shape-p`; `os-net-sinks-shape-p`; `zone_mask in 1..7`; `os-net-cap-scheme-tls-p`; `meta_mask <= 3`; `(flags & 3) = 0` (no `ONESHOT` boot grants, reserved bit clear); trusted domains `flags = 0`; untrusted domains `flags = 4`, `meta_mask = 0`, `cap_kind = 0`, `op_mask = 1`, `zone_mask = 4`, `sink_mask = 16`, `tls_mode >= 1`, exact host pattern. Every grant has `(scheme_mask & 6) = 0` (WSS and ALNR-TLS are deferred). ENDPOINT grants have a non-empty host pattern; an exact IP-literal host pattern requires `tls_mode in {0, 3}` (modes `1` and `2` need a DNS name).
- `V8` **Ports and quotas**: `1 <= port_min <= port_max <= 65535`; `1 <= max_conns <= 65535`; `max_redirects <= 5`; byte limits `<= ACC_MAX_ID`; grants whose schemes include `https` or `http` have `max_resp_bytes <= 67,108,864` (the `http1` body clamp, Section 6.4); every `browser-live` grant has `port_min = port_max` (so its CSP source expression is exact, Section 8.1); `ingress_cls >= 2` (intranet read-only) is allowed only for grants whose schemes are `https` or `http`, and a grant with `tcp` or `udp` must have `ingress_cls <= 1` and `ingress_sinks` containing `16` (otherwise the merge of the open result would close egress before the first send); `(op_mask & 2) != 0` requires `flow_method in {1, 2}`, a non-empty `flow_path`, `scheme_mask = 1`, `sink_mask = 16`, `zone_mask = 4`, `max_redirects = 0`, an EXACT host pattern, and `port_min = port_max` (one certified destination); otherwise `flow_method = 0` and `flow_path = ""`.
- `V9` **Zones and flags**: `allow_loopback = 0` and `(zone_mask & 1) = 0` (loopback is deferred, Section 4.8), so `sink_mask = 16`; a `PLAIN` scheme requires `allow_plaintext_lan = 1` and `zone_mask & 4 = 0`.
- `V10` **Wildcards**: `*` only for trusted domains with `zone_mask = 4`; `*.<suffix>` needs at least 2 suffix labels; multi-zone grants only for trusted domains.
- `V11` **Profile/backend matrix** (exact): `T0` with backend `0` and every count `0` (the empty policy); `T1` with `native`; `T2` with `native`, `native-vmm`, or `host`; `T3-Wasm` with `browser-live`; `T3-HW` with `native`; `T1-TLS` rejected. `native`/`native-vmm`: `tls_mode = 0` only, every grant `scheme_mask = 32` (native TCP is deferred), no DoH resolvers, exactly 1 interface (driven by the single `nic_drv` generation, or on a kernel-linked `T1` board by the kernel driver instance of Section 7.1, so an interface-local fence never stops another interface's driver; more interfaces are deferred, Section 2.5; on `native-vmm` the reference VMM's single aperture also holds exactly one device's queue profile, Section 7.3). `T1` additionally: exactly 1 interface; no LISTEN grants; every grant `zone_mask = 2`, `scheme_mask = 32`, `meta_mask = 0`, and an exact host pattern that is a host-map name; no resolvers; at most 8 host-map entries, each with a name of at most 63 B and exactly one IPv4 address; at most 6 grants (8 slots minus the 2 admin caps); and the sum of `max_conns` over all grants at most 4. `host`: zero interfaces, no `udp` scheme (`scheme_mask & 32 = 0`), no DNS-over-UDP resolver, and no resolver address that classifies `ZONE-LOOPBACK`. Every backend: IPv4 addresses only in resolver and host-map rows in v1. `browser-live`: Section 8.2, with no untrusted domain rows (no zone is enforced there, so `N7`'s public-only property could not hold). `timed` (`33`, native backends only): untrusted `0`, every grant `op_mask = 1`, `scheme_mask = 32`, `zone_mask = 2`, `sink_mask = 16`, `tls_mode = 0`, `meta_mask = 0`, `flags = 0`, `port_min = port_max` with the value `123` (NTP) or `2002` (Roughtime), an exact host pattern that is a host-map name whose addresses are on-link LAN addresses, `max_conns <= 4`, and `max_redirects = 0`; time authenticity is `timed`'s and HW-HAL's concern, not AlienNet's.
- `V12` **Resolvers**: DoH (only on `host`, `V11`) requires `tls_mode in {1, 2, 3}`, a non-empty path, and bootstrap addresses that the classifier rates `ZONE-PUBLIC` or `ZONE-LAN` (`host` has no interface table, so no route rule applies); DNS over UDP (only on `native`/`native-vmm`) requires `tls_mode = 0`, `pin_set_id = 0`, an empty path, `port = 53`, and `ZONE-LAN` addresses inside an on-link prefix of a certified interface; `1 <= addr_count <= 4`; a resolver with any `ZONE-LAN` bootstrap address may be named only by grants whose `zone_mask` includes `2` (so a public-only grant, including every untrusted one, uses a resolver reached over public addresses).
- `V13` **Host map**: `1 <= addr_count <= 4`; every address classifies to a non-`DENY` zone.
- `V14` **Sizes**: at most 14 domain rows (the 13 registry domains plus `timed`), 1 interface (`V11`), 8 resolvers, 16 pin sets of at most 8 pins, 256 host-map entries, 256 grants in total, and at most 96 boot NetCap slots per domain, counting the admin cap of `kernel` and `init` (of the 128-slot per-domain limit, 32 stay reserved for `init`'s derivations, a reserve that is DORMANT in v1, where `init` derives nothing, and is kept for the post-v1 install amendment, Section 4.6); `T1` limits are in `V11`.
- `V15` **Interfaces**: `ifc_id in 1..8`; `link_kind = 1`; `8 <= prefix_len <= 30`; the address is not the network or broadcast address of its prefix and does not classify `ZONE-DENY` or `ZONE-LOOPBACK`; the gateway is `0.0.0.0` (v1 never routes through a gateway, Section 5.4); `576 <= mtu <= 1500`.

### 9.3 Canonical Demo Policies & Certified Properties

- **`aosn1_demo_t1` (`T1`, `native`):**
  - **Header:** `global_flags = 2` (`allow_plaintext_lan`), `aosp1 = aosp1_alienpic_demo_t1` (`ba227b08...`), CA all-zero
  - **Rows:** domains `(3, 0, 0)`, `(9 counter, 0, 1)`; interface `(1, Ethernet, 192.168.1.20/24, gateway 0.0.0.0, MTU 1500)`; host map `collector.lan -> 192.168.1.10`; grant `counter` (`grant_id = 1`): ENDPOINT, `ops = 1`, `sinks = 16`, `zones = 2`, `schemes = 32` (UDP), `tls = 0`, ports `9000..9000`, `max_conns = 1`, `max_req = max_resp = 65,536` (cumulative; each datagram at most `MTU - 28 = 1,472` B), `ingress = (1, 63)`, host `collector.lan`
- **`aosn1_demo_t3w` (`T3-Wasm`, `browser-live`):**
  - **Header:** `global_flags = 0`, `aosp1 = aosp1_alienpic_demo_t3` (`1b14b8d9...`), CA all-zero
  - **Rows:** domains `(3, 0, 0)`, `(5, 0, 1)`; grant `alien-browser` (`grant_id = 1`): ENDPOINT, `ops = 1`, `sinks = 16`, `zones = 4`, `schemes = 1`, `tls = 1`, `kex = 0`, `meta = 3`, ports `443..443`, `max_conns = 16`, `max_redirects = 0`, `max_req = 4 MiB`, `max_resp = 32 MiB`, `ingress = (0, 63)`, host `*`
- **`aosn1_demo_t2h` (`T2`, `host`):**
  - **Header:** `global_flags = 0`, `aosp1 = aosp1_alienpic_demo_t3`, CA = synthetic test digest `d48c772d...`
  - **Rows:** domains `(3, 0, 0)`, `(5, 0, 1)`, `(6, 0, 1)`; resolver `1`: DoH, `tls = 3`, `kex = 0`, pin set `1`, host `dns.alienos.example`, port 443, path `/dns-query`, bootstrap `1.1.1.1`, `1.0.0.1`; pin set `1`: one synthetic pin (`a72bee36...`); grant `alien-browser`: as `t3w` but `resolver_id = 1` (HTTPS only, `max_redirects = 0`: every redirect returns to AlienBrowser's `net` service, Section 10.2); grant `alien-pic` (`grant_id = 1`): ENDPOINT, `ops = 2` (FLOW only), `sinks = 16`, `zones = 4`, `schemes = 1`, `tls = 1`, `kex = 0`, `meta = 0`, ports `443..443`, `max_conns = 2`, `max_redirects = 0`, `max_req = 16 MiB`, `max_resp = 64 KiB`, `ingress = (1, 63)`, `PUT /v1/photos`, host `upload.alienos.example`, `resolver_id = 1`

The demo's IPv4 addresses and the synthetic pin and CA digest are test data only. `AlienOsNetCert.lean` (emitted by `os_net_cert` from the decoded rows) proves, over the extracted roots instantiated with the certified rows: the three digest constants (Appendix A.3); `manifest_files_never_net` (the `files` row has `net_recv_ok = 0` and no grant names it, and with `N8`'s `target_net_ok = 1` no derivation can target it, so `files` holds no NetCap in any reachable state given invariant `K16`); `manifest_alienpic_flow_only` (the only `alien-pic` row has `op_mask = 2`, so `dial` with `req_op = 1` is `false` for every other input); `manifest_alienpic_public_https_443` (`dial` and `flow` with that row imply `req_zone = 3`, `req_scheme = 1`, `req_port = 443`); `manifest_browser_public_only` (for the dial-based backends `host` and `mock`; on `browser-live` no zone is evaluated, so this certificate states only that the grant authorizes `ZONE-PUBLIC` alone, not the browser's effective destination); `manifest_counter_udp_lan_only` (`T1`); and `manifest_no_untrusted_boot_rows`.

### 9.4 Runtime Changes

v1 has no runtime policy or interface-configuration reload and no quarantine reset; changing the policy or leaving network quarantine requires a reboot (with a new pinned digest for a new policy).

---

## 10. Flagship Flows

### 10.1 AlienPic Single-Photo Upload (AlienFS + AlienNet)

1. **Boot**: AlienFS `aosp1_alienpic_demo_t3` with AlienNet `aosn1_demo_t2h`, on `host` (a deployment substitutes its real resolver pin and CA bundle; the demo values are test fixtures) or `mock` (the offline in-browser demo). `alien-pic` (`6`) holds its AlienFS grants (`user_photos` `OP-CREATE` only; `alienpic_logs` read/write, `sinks = 27`) and ONE NetCap: a FLOW-only endpoint for `PUT https://upload.alienos.example/v1/photos`.
2. **Denials (root and theorem)**: `fs-read(user_photos)` (AlienFS `A1`); any `net-request` (`alien-pic` holds only its certified FLOW slot, whose `op_mask = 2` lacks `REQUEST`: the `dial` operation-membership lemma `N19_dial_ops`, `manifest_alienpic_flow_only`, `NW2`; and in v1 no other principal can install a slot for it, because cross-principal derivation is deferred, Section 4.6, which the derivation fixture of Section 13.1 shows); a flow to another host, scheme, or port (`N6`); a name resolving to `169.254.169.254`, `10.0.0.5`, or a mixed answer (`N2`, `N3`, strict all-answers rule); a flow of a log object through the `alienpic_logs` `SpaceCap` (`N11`: not a picker cap); a flow after `alien-pic` raised its provenance (`N4` at `F2` and at every `F5b` and joint claim, which re-runs `os-net-stream-live-p` and `os-net-prov-ok` on the live tuple).
3. **Pick**: the user picks `photo_7` in the trusted `files` picker, which mints ONE `ONESHOT | SCOPED-OBJ` `ObjectCap` (`obj_id = 7`, pinned `cid`, `sinks = 16`, lease sized per Section 4.4).
4. **Export** (`F0..F6`): DoH through the pinned resolver (`host`) or fixture DNS (`mock`); classification `ZONE-PUBLIC`; joint commit preparing the key and then burning the picker grant; on `host`, TLS 1.3 to the pinned literal with SNI `upload.alienos.example`, CA path plus SAN-only identity (mode 1), hybrid preferred; `PUT` with `Content-Length` and the `Idempotency-Key`; per-chunk joint reservations and joint claims; `NetOk` with the status code only, delivered with the FLOW label (`alien-pic` keeps sink `16` and loses `SINK-IPC-LOCAL` and `SINK-AI-AGENT` for that generation, Section 4.5).
5. **Reuse** of the burned `ObjectCap` fails in AlienFS; a second photo needs a second pick; a retry after `NetErrIndeterminate` needs a fresh pick of the SAME photo plus `retry-of`, and carries the same key while the issued-key entry survives (Section 4.4).

### 10.2 AlienBrowser Chrome (Single Principal)

1. **Principal**: AlienOS sees one principal, `alien-browser` (`5`), holding the certified `*` grant (`ZONE-PUBLIC` only, HTTPS, port 443, `max_redirects = 0`, `META-GRANT | META-REVOKE`). Its trusted chrome performs every request; tabs have no network access in v1 (the tab adapter is deferred, Section 2.5). Anything the chrome fetches on behalf of page content (subresources, navigations a page script triggers) is AlienBrowser behavior: AlienOS bounds it only as a request of `alien-browser`.
2. **Navigation**: the chrome issues `net-request` with `redirect_limit = 0`; when it wants to follow a 3xx it issues a new request for the absolute URL of its choice, which is authorized afresh by the same root. Such application-followed redirects are AlienBrowser behavior (`G6` covers only broker-followed ones).
3. **Kernel-enforced bounds on every request**: `ZONE-PUBLIC` only on `host` and `mock` (on `host` for the dialed literal; Section 5.4), HTTPS only, port 443, no IP literals in CA mode, no special-use names (Section 5.1), the strict all-answers rule, no broker-followed redirect, and `alien-browser`'s provenance and quotas (`N2`, `N3`, `N4`, `N6`). On `browser-live` the same bounds hold except the zone and the strict all-answers rule: the browser resolves the name and chooses the address, and the bridge sees neither (Section 8.2). The v1 entry points are the chrome's own navigations and fetches; nothing is fetched on a tab's behalf.
4. **Backends**: `host` (`aosn1_demo_t2h`), `mock`, and, with reduced guarantees, `browser-live` (`aosn1_demo_t3w`). Not on `T3-HW` in v1 (no native TLS).
5. **Generic untrusted derivation** (`N7`, `N8`, `NW4`, `NW6`) is proved for the later cross-principal derivation amendment (certified untrusted registry domains and, once a certified spawn policy exists, installed domains with `net_recv_ok = 1`); v1 derives only to the caller itself (Section 4.6), and the flagship does not depend on it.

---

## 11. Error Codes

Networking reuses the registry of [`docs/ALIEN-OS-API.md`](ALIEN-OS-API.md) Section 3.2 (`ERR_ARG`, `ERR_RIGHTS`, `ERR_REVOKED`, `ERR_STALE`, `ERR_PRINCIPAL`, `ERR_STATE`, `ERR_PERM`, `ERR_ENOENT`, `ERR_QUOTA`, `ERR_ONESHOT`, `ERR_SIZE`, `ERR_LIMIT`, `ERR_NOSYS`, `ERR_KIND`) and appends three codes to `err-codes` in `lib/os_sys.aln`. Codes are strings and the list is append-only, so ordering against the AlienFS (`ERR_CORRUPT`) and boot/package appends is a plain list merge.

- **`ERR_NET_RESET`:**
  - **Meaning:** the transport, TLS handshake, or interface reset or refused the connection
  - **Typical outcome:** `NetErrReset` or `NetErrIndeterminate` by milestone
- **`ERR_NET_TIMEOUT`:**
  - **Meaning:** a resolution, connect, handshake, read, write, or persist deadline expired
  - **Typical outcome:** by milestone
- **`ERR_NET_PROTO`:**
  - **Meaning:** the peer or resolver violated a protocol or framing rule (Sections 5.3, 6.4)
  - **Typical outcome:** by milestone

`ERR_ENOENT`'s registry meaning is extended to "missing file, directory, or DNS name". A cancelled operation carries `code = "cancelled"` with the result Section 4.2 assigns. Mapping: policy and classification denials `ERR_RIGHTS`; burned or revoked slots `ERR_REVOKED`; epoch, generation, or boot mismatches `ERR_STALE` (except at the `S0` ownership lookup, which returns one uniform `ERR_RIGHTS` for foreign, stale, and unknown slot IDs); foreign or stale handles `ERR_PERM`; quarantine `ERR_STATE`; ledger, slot, depth, rate, or table exhaustion `ERR_LIMIT`; byte limits `ERR_QUOTA`; oversized headers `ERR_SIZE`; delegating a `ONESHOT` cap `ERR_ONESHOT`; a feature the backend lacks `ERR_NOSYS`; a wrong cap kind or operation `ERR_KIND`.

---

## 12. Performance & Footprint Targets (Provisional Until Measured in `anet-5`)

All numbers are design targets until `bench/alien_os/aliennet_results.json` records them, with mobile-friendly light and dark SVGs. The Alien performance-gap rule applies: any compared implementation that beats Alien triggers profiling and general compiler or runtime fixes. Scalar root timings are not broker overhead; contention, copies, loss, and backpressure are measured separately.

- **`os-net-dial-allowed-core` (native `-O2`):** p50 `< 60 ns`, p99 `< 150 ns`
- **`os-net-tx-chunk-ok`:** p50 `< 30 ns`
- **`os-net-zone-v4` / `os-net-zone-v6`:** p50 `< 10 ns` / `< 20 ns`
- **Any root on `wasm32` (Node):** p50 `< 1 us`
- **Native UDP echo RTT (`native-vmm`, virtio-net):** beat the C `-O3` twin and the Linux socket baselines of `docs/ALIEN-OS-SMP-NET.md` Section 8 on the same CPUs
- **DoH resolution on `host` (fresh TLS connection per query, then cached for up to 300 s):** one TCP plus one TLS 1.3 handshake plus one exchange; measured and reported, with the cache hit rate of the browser workload
- **`host` HTTPS 4 MiB flow-export over a local test link:** broker overhead `<= 2%` versus a raw `acr_tls` transfer of the same bytes that SERIALIZES the same storage reads (one 64 KiB staging buffer per flow, so media reads and TLS writes do not overlap in either case); compared against Go `net/http` with `crypto/tls` and Rust `rustls` on the same host
- **`T0`:** `0 B` network code and data
- **`T1`:** `<= 16,384 B` static network data (page-mapped layout, Appendix A.6), `<= 24 KiB` `.text`, `0 B` crypto, no allocation after init

`mock` timings are reported separately and never presented as browser or NIC performance.


### 12.1 Measured Native `-O2` + Typed Alien-S S2 Results (`anet-5`)

Measured on x86-64 Linux with `build/alien -O2` + Typed Alien-S S2 leaves via [`bench/alien_os/aliennet_bench.aln`](../bench/alien_os/aliennet_bench.aln) vs matched `gcc -O3 -march=native` and `rustc -C opt-level=3 -C target-cpu=native` (`10,100` to `402,000` iterations per root, 9/9 exact checksum parity; full data in [`bench/alien_os/aliennet_results.json`](../bench/alien_os/aliennet_results.json); reproduce with `./build/alien -O2 --lib-dir lib --file bench/alien_os/aliennet_bench.aln --bin /tmp/aliennet_bench_O2 && ALIEN_BENCH_CPU=0 taskset -c 0 /tmp/aliennet_bench_O2 --write`):

<p align="center">
  <picture><source media="(prefers-color-scheme: dark)" srcset="assets/bench-aliennet-dark.svg"><source media="(prefers-color-scheme: light)" srcset="assets/bench-aliennet-light.svg"><img src="assets/bench-aliennet-light.svg" alt="AlienNet Native Benchmarks vs C11 and Rust" width="390"></picture>
</p>

- **`os-net-zone-v4` (S2 leaf):** p50 **2.96 ns**, p99 `4.81 ns` vs C11 `3.06 ns` (**1.03x**) and Rust `3.17 ns` (**1.07x**; target `< 10 ns`, 402,000 iters)
- **`os-net-zone-v6` (S2 leaf):** p50 **2.88 ns**, p99 `7.07 ns` vs C11 `3.06 ns` (**1.06x**) and Rust `2.73 ns` (`0.95x`, WIP; target `< 20 ns`, 402,000 iters)
- **`os-net-tx-chunk-ok` (S2 leaf):** p50 `6.61 ns`, p99 `10.98 ns` vs C11 `6.48 ns` (`0.98x`, WIP) and Rust `7.16 ns` (**1.08x**; target `< 30 ns`, 201,000 iters)
- **`os-net-dial-allowed-core` (S2 leaf):** p50 `10.47 ns`, p99 `23.98 ns` vs C11 `10.45 ns` (`1.00x`, WIP) and Rust `13.36 ns` (**1.28x**; target `< 60 ns` / `< 150 ns`, 201,000 iters)
- **`l2l3-eth-build-padded` (A.3.3 50 B -> 60 B, S2 leaf):** p50 `8.77 ns`, p99 `13.44 ns` vs C11 `8.21 ns` (`0.94x`, WIP) and Rust `10.78 ns` (**1.23x**; 50,500 iters)
- **`os-net-url-parse` (`-O2`):** p50 **102.37 ns**, p99 **227.04 ns** vs C11 `279.74 ns` (**2.73x**) and Rust `276.60 ns` (**2.70x**; 50,500 iters)
- **`os-net-policy-validate` (`aosn1_demo_t2h` 364 B wire, S2 leaf):** p50 `147.58 ns`, p99 `272.29 ns` vs C11 `133.66 ns` (`0.91x`, WIP) and Rust `181.59 ns` (**1.23x**; pure `-O2` struct validator recorded in `pure_o2_p50_ns`, 50,500 iters)
- **`os-net-http1-resp-feed` (200 OK 3-header head + body, `-O2`):** p50 **126.53 ns**, p99 **184.38 ns** vs C11 `219.87 ns` (**1.74x**) and Rust `399.36 ns` (**3.16x**; 50,500 iters)
- **`net-broker-admit` (`S0..S1` request and name-gate admission, `-O2`):** p50 **804.91 ns**, p99 **1,047.97 ns** vs C11 `849.59 ns` (**1.06x**) and Rust `1,045.67 ns` (**1.30x**; 10,100 iters)
- **Footprint (`T0` / `T1`):** `T0` has **0 B** network code/data; `T1` **16 KiB A.6 static data design budget** (`16,384 B`, **0 B** crypto); the full standalone `examples/alien_os/embedded/embedded_net_udp.aln` ELF64 `.o` (including Alien runtime, broker, FS store, and demo) measures `4,208,222 B` (`4,109.6 KiB`) `.text`, `566,576 B` `.data`, and `68,256 B` `.bss` (`4,843,054 B` total) via `size`.

`mock` timings are reported separately and never presented as browser or NIC performance.

---

## 13. Verification Matrix & Partitioned 6-Track Roadmap

### 13.1 Verification Matrix

1. **`make verify-aliennet`** (Section 3.5): fresh extraction, `N1..N16`, `N18`, `N19`, all witnesses, `AlienOsNetCert`, obligations, axiom audit, mutation tests; later `N17`.
2. **`tests/run_os_net_access_test.aln`**: runtime parity of every root against its Lean statement on random and boundary inputs, the 70 classifier vectors, the redirect truth table, JS safe-integer boundaries, and the mutation fixtures of Section 3.5 item 5 (including the two `resolve` mutants of `N19`, each with its counterexample tuple, and the redundant `dial` guard mutant classified REDUNDANT).
3. **`tests/run_aliennet_l2l3_test.aln`, `tests/run_aliennet_dns_test.aln`, and `tests/run_aliennet_test.aln`** (`anet-2`; the two shipped codec runners cover `os_net_abi`, `os_net_l2l3`, and `os_net_dns`, while `tests/run_aliennet_test.aln` covers the PURE core and reference model once `os_net_core` lands; every BACKEND-SPECIFIC fixture named in this section lives in the owning track's own file, hosted HTTP and TLS fixtures in `tests/run_os_net_proto_test.aln` (`anet-3`), native, virtio, frame-driver, and `T1` fixtures, including the descriptor-level fixture of Section 7.1 and the complete `T1` root typecheck, in `tests/run_aliennet_integration_test.aln` and the modularity gate (`anet-4`), `browser-live` and `mock` fixtures in `tests/run_aliennet_mock_test.aln` (`anet-5`), and hosted FLOW execution in `tests/run_aliennet_flow_exec_test.aln` (`anet-6`), each required by the consolidated target once its track lands): invariants `K1..K18` (except `K15`, item 4) as adversarial transition tests with forced pauses between every check, claim, invalidation, and transport call, including: `net-close` racing every phase, commit, claim, and publication before the first record exists, between redirect hops, before `F2` and `B1`, and after a worker selected a step (the `OpRecord` fence); claims and checked emissions under each permit (`ESTABLISHED`, `RESOLVE`, including a cold ARP entry before a resolver query) racing each invalidator of the Section 4.1 table at its named linearization point (a won claim never reaches a replacement transport; a lost claim sends nothing; after invalidation a native record emits nothing at all; no kernel control frame leaves during quarantine; `S1` and `S4` racing the interface-reset fence never publish an old-epoch record; interface publication racing the quarantine compare-and-swap; domain death killing descendants (with descendants held by other domains a reference-model unit test of the deferred cross-principal amendment); `net-drop` of a burned slot ending its continuation); `ResolveRecord` phases racing the same invalidators, absolute phase deadlines (including a server that sends `CertificateRequest`, a resolver that trickles its response, and late completions after a deadline), the admission budget, and the per-domain limit; a maximum-size 4 MiB request within the staging budget; the `T1` port allocator with all endpoints active, simultaneous opens, and reuse at the hold boundary; every row of the publication table, including local pre-commit denials (not merged), direct `net-send` results and post-contact `net-close` results (merged), a merge returning `-1` (no field exposed), and FLOW outcomes before and after `F2` (a peer-derived result whose source was revoked, expired, closed, or reset is never published; a broker-generated outcome replaces it with allowlisted fields only and is still merged: a cancelled flow and a revoked `ingress_cls = 2` request both raise provenance; a resolver result from a phase claimed before the admission budget ended is published; a retained 3xx head invalidated before publication is discarded), a stale recipient generation, and terminal delivery after quarantine; the handle model (`NetPending` at once, heads through `net-poll`, `NetErrCall`); a `ONESHOT` slot under two concurrent requests (exactly one commit, `burned_by` never overwritten); revoke-after-burn; revoke and provenance raise at `S4`, `S8`, `H-TX`, `F2`, `F5a`/`F5b`, and the joint claim; route change between `S3` and `H-DIAL`; quarantine drain with in-flight reservations, the joint latching rule, terminal quarantine (no reset path), a derive paused between its quarantine check and its mint, faults detected under `NetSlotLock` and under `IfcQueueLock` latching in rank, and simultaneous AlienFS and network faults with one finalizer each; an `init` row outside the `update` envelope, a second `init` row, and an `init` row in a non-`host` policy (each rejecting the whole policy, and refused again at mint), plus a positive update-enabled `host` fixture with exactly one `init` row and the zero-row fixtures; the DMA-exclusion checks at mint, derive, `dma_alloc_pinned`, `cap_derive`, and every transfer of device-backed memory (direct move, staged reserve, commit, and receive, broker forwarding, and reclamation before the designation is cleared), including a `dma` derive to a NetCap holder after mint; the per-call outcome table of Section 4.2 (reserved versus claimed bytes, `eof`, `pending`, `ERR_SIZE`, close after completion); non-blocking calls and trap-success after every state change; idempotent release of every resource class of Section 4.6 under late completion, cancellation, and duplicate refund; issued-key transitions (`IN-FLIGHT` until transport retirement, retries matched by object identity and version, eviction, stale `retry-of`), `FsExportCmd` planning against INJECTED results (the `anet-2` gate is a pure planner and reference-model test; concrete execution through `os_net_flow_exec` and `os_net_mock` lives in the test files of the tracks that own them, `anet-6` and `anet-5`, item 6), a joint AlienFS winner racing an AlienFS-only detector that already holds exclusive `DeliveryGate`, and a staged-export worker relinquishing before a drain; framing and payload reservation tickets (a `GET` with `max_req_bytes = 0`, a payload unit filling the ledger exactly); TTL-0 rebinding, mixed and ambiguous answers, cache flush on interface reset; special-use names on every backend; lock-order assertions; the redirect chains `A -> B -> B` and `A -> B -> A` (no credential restore; `Location` merged before following; relative `Location` not followed; a grant without onward sink `16` stops at the first 3xx; the discarded 3xx body and the refunded ledger; fixed, chunked, and close-delimited candidates at and just beyond the 64 KiB drain limit); every `AOSN1` validator rule (static positive fixtures for all three demo policies, and a boot-valid `host` fixture with a real test CA bundle); the three publication transactions (cancellation produced by `net-close` in one section; a snapshot fallback after a revoke, a lease expiry, or a recipient death between snapshot and copy-out; the preallocated non-merging result on a merge failure in an asynchronous worker); AlienFS durable obligations registered by a post-commit loser (a joint winner racing a post-commit `fs-wipe-dek`, both election orders, a restart with the emergency marker absent); interface lifecycle tickets (fault then quiesce, double resume, a late acknowledgment after a newer fence); the guarded `S6` transition after a slot-epoch bump; object-dependent `F1b` results labeled from the preflight snapshot (a size denial, a wrong-object retry), and an `F2` erase race returning the opaque `flow_refused`, merged with the object label already in the dependency set but carrying no object-derived field; single-use tickets on the joint claim (a maximum-size flow, a framing head with a zero payload budget); the operation pool under repeated close and reopen with a worker paused before transport creation; `source-live` across an ancestor-only revocation and across quarantine between a private snapshot and its publication; single-winner terminal publication with a late worker; AlienFS emergency intent registered by a PRE-commit loser and by a registrant that finds the obligation set `IDLE`, each followed by a restart; two concurrent `net-resume` calls and a superseded teardown worker; a native frame never exposed to the driver when its emission is refused; cold ARP for an application datagram; identical redirect wire bytes split differently, and a candidate whose declared chunk size crosses both the drain limit and the response budget; a derived public-only child of a parent whose resolver has a LAN bootstrap (refused at derive and at `H-DNS`); polling a FLOW handle at every boundary, with a grant whose ingress merge would remove sink `16`; a joint AlienFS winner racing a registrant that still holds `StoreCoordinator`; a resolver answer used after its source interface was fenced (a fence between resolution and `S4` on the single admitted interface); an opaque `flow_refused` for a check-flow denial and for an `F2` erase; a cold-ARP timeout leaving no claim and no `M2`; a successful DoH resolution for a grant whose `ingress_sinks` lacks `16`, followed by a successful FLOW and, separately, by an opaque refusal (the refusal still merged with the ingress classification); an `fs-export-open` refusal against the expected snapshot leaving the picker unburned; a `T1` send whose payload is mutated concurrently, refused while the RX hold is occupied; a qualified `timed` UDP row ADMITTED without `dma`, a `timed` principal holding `dma` or device-backed pages REFUSED at mint (`K18`), and every `kernel` endpoint row REJECTED (`V7`); an IPC relay of a sink-restricted response from one domain to a second with its own NetCap (refused at boot without the IPC prerequisite); a resolver failure on a redirect's next hop resolved by the outcome selector into the retained-head fallback; a second UDP attempt with a delayed reply to the first; a candidate whose size line is split across reads; a bodyless `GET` and `HEAD` and an empty `POST` on `browser-live`; a `host` `tcp` peer FIN with unread published bytes and pending writes; a quiesce joining a fault fence; a picker retired between `F0`'s guard lookup and `F1b`'s guard acquisition (the same opaque refusal); each attempt-2 rollover cause asserting its EXACT public code (`ERR_NET_TIMEOUT`, `ERR_LIMIT`, or the broker-generated outcome); a pause after a slot-epoch bump but before the revoker's sweep with an admitted, undispatched read (the dispatch loses; no read is invoked); an open of a `T1` endpoint index before its `next_open_not_before` (`ERR_LIMIT`); the error-code parity of `os_net_abi` through `os-err-known-p`; the strictness gate on the REAL recursive closures (the three `os_access`-dependent pure modules `--caps none` only, every other pure module also strict); a 307 resend of a maximum-size body with a concurrent maximum-size admission (refused until the replayable body is released); a `T1` early completion, a still-draining frame, and reuse at the `next_open_not_before` boundary; a cache hit paused across its expiry (a miss) separately from the revocation race; a matching DNS datagram delivered before the attempt's query post (ignored); a failed attempt-2 claim after attempt 1 closed (a sanitized outcome); `quiesce` on `host` (`ERR_NOSYS` before admission); an abort with the last unit of a maximum-size request paused inside `acr-tls-write`, then a new maximum-size admission (refused until the backing is free); a DNS rollover in which attempt 2 progresses while attempt 1 still drains; an `FsOwnerLookup` before admission for a dead caller generation (refused); a cache hit with no connection or resolver record racing a revocation and a slot reclamation (the answer discarded, no dependency added); the trigger-(vi) fault worker on a post-amendment native root that links no FLOW; early TX descriptor return independently of delayed completion on `T1`; a pause between the two `acr-tls-write` calls of a 65,536 B FLOW chunk (`F5a` for the next chunk does not run); close and reopen with a dispatched read paused and the 2 MiB pool exhausted, and pauses on both sides of `ADMITTED -> DISPATCHED | ABANDONED` for host reads, `FsRead`, and BYOB, plus a DoH permit whose phase expired before invocation (abandoned); forced identical tuple draws against a live endpoint, another DNS attempt, and a held tuple, and the exhaustion of the 16 draws; a closed endpoint with a paused TX completion and a forced repeat draw (no new owner before the hold starts); an interim boot without the AlienFS latch hook (zero NetCaps) and a rogue-DMA fault detected in interrupt and HAL context (handed to the kernel fault worker); a merge failure injected on both sides of `M2` (identical public results); a kernel-linked `T1` boot with neither a Ring-3 driver ID nor interrupt remapping (admitted) beside a Ring-3 board without them (refused); pure-component import checks (no pure module imports `os_sys`; the complete `T1` root typecheck asserting that its closure excludes FLOW and crypto belongs to `anet-4`'s modularity fixtures); a post-`K18` mixed platform whose NIC is qualified while another bus master is not (zero endpoint grants), and a device enable after mint without qualification (REFUSED: the device stays disabled and issues no DMA transaction), and, separately, a rogue DMA detected from an unqualified device (both quarantines latched); a VLAN-tagged 1,518 B frame on virtio (never completed: dropped by the device or VMM) and, as a distinct case on both frame-driver paths, a completion reporting `len > rx-span` (a ring fault); HAL and virtio initial posts and reposts asserting the descriptor length equals `rx-span`; a `HEAD` response declaring 65,537 B, a `304` declaring 67,108,865 B, and a FLOW `304`, all without a body (accepted), beside a body-bearing FLOW head above 64 MiB (`ERR_NET_PROTO`); a request to a deeper subdomain that CSP permits but the bridge refuses; a boot with a qualified NIC and an UNCONFINED non-NIC DMA device but no `dma` capability in the manifest (zero endpoint grants); the HW-HAL kernel-held `dom_id = 1` NIC mapping row (not counted as `dma` authority of a domain); the same valid frame, runt, and oversize completion through the virtio and a HAL frame driver (identical normalized results); a long datagram followed by an ARP reply and a short echo reply through the same TX buffer (all-zero pads); a FLOW final head declaring 65,537 B under a 64 KiB `max_resp_bytes` (`NetOk`), with and without body bytes coalesced into the head read; a FLOW retry with retirement paused on each side of `IN-FLIGHT -> PUBLISHED` (`retry_busy` on the `IN-FLIGHT` side, an accepted retry on the `PUBLISHED` side) and a retry whose key names a different object (`flow_refused`); a FLOW to a special-use name (no resolver claim); a cross-principal `net-derive` (`ERR_NOSYS`, no state change); a `103` informational head followed by the final head, a final head with an over-limit declared `Content-Length` and no body bytes, and a head/body read split on a FLOW; a fault and a concurrent quiesce superseding `STARTING` (one epoch bump and one acknowledgment identity across the late starter cleanup); a derivation fixture in which `alien-browser` tries to derive a narrowed `REQUEST` child to `alien-pic` (`ERR_NOSYS` in v1, with no state change) beside the FLOW-slot denial; a stray non-A record at the final owner (`ERR_NET_PROTO`, while an owner with no record at all is NODATA); a restricting delivery followed by a role switch (refused before any state change) and a fault while a broker operation is outstanding; an entropy failure of a FLOW's TLS-seed draw after the nonce draw and after a successful DoH (no picker burn, socket, key-table reservation, or credit left); a long datagram and then a 1 B datagram through the same TX buffer (an all-zero pad); a FLOW whose head ends one TLS read and whose body starts in the next, with revocation around the status election; a device reading the scrub marker fixture on a non-coherent platform; cancellation after a first hop retires, during the next hop's resolution, and after the next hop reaches `M1` (cumulative counters and highest milestone reported); a two-interface native policy (rejected by `V11`); an empty `NOERROR` answer and a CNAME chain ending in NODATA (`ERR_ENOENT`); `PENDING` latched before the `T1` quota, rights, and undersize-receive edges (each finalized instead); a restricting delivery followed by an application fault and by an effect-log overflow, with an admitted operation and a later IPC or network reservation (the generation is retired, nothing rolled back); a retired page holding a marker later admitted to a device (scrubbed first, so the marker never reaches the driver); an entropy failure before a TLS connect (no socket, token, credit, or milestone left); a final response racing an invalidation in both orders; a slot dropped and its pool cell reused while `S0` staging is paused; an exhausted rate window across a full 32-bit wrap plus a short delay; zero-import applications declaring `!net` (`node-connect`) and `!exec` (`sys-exec`), and a chrome root importing `browser.net_live` (all rejected by the `--caps none` artifact gate); a foreign-labelled merge through the two-call label application (no quarantine); a head with more than 128 fields or above 64 KiB packed on `browser-live` (`head_too_large`, never truncated); a downgraded alias with a stale writable TLB entry on a second CPU (still an alias until the acknowledged shootdown); a page exposed to a device while a delivery-eligible principal still maps, stages, or pins it (refused); a zero-NetCap hosted application that calls a forbidden builtin such as `sys-exec` (rejected by the artifact check); a second quiesce on `FENCING` (planned) whose fence ends `DEAD`, with `net-close` racing its election; a runt RX frame during `PENDING` and a pause between the repost's final check and its enqueue; derives at the 96- and 128-record boundaries with dead-but-pinned slots; `PENDING` latched between `T1` step 1 and a full-ring or rate-limited result; the first `browser-live` head and BYOB read after a `ONESHOT` burn, with revocation on both sides of read admission; sixteen maximum heads and an oversized single field; a page written by a non-eligible domain and then shared read-only with a delivery-eligible one, and the reverse (both refused; only loader-certified immutable backing is shared); a direct and a staged transfer of a legacy `dma_alloc_pinned` frame from an authorized non-network driver to a delivery-eligible domain (refused); a zero-NetCap hosted application that imports the transport or the broker (rejected by the closure check) or submits a forged handle (`ERR_PERM`); `net-drop` of a foreign, stale, and unknown slot (one uniform refusal); quiesce and resume against every interface state of the Section 7.5 table, with `net-close` on both sides of each `M1` and of each election, including a superseded resume; a read admitted just before a close, a revocation, and a DoH phase deadline (only that read completes; no further read starts); RX completions just before `PENDING`, between `PENDING` and `LATCHED`, and after (no repost ADMITTED after `PENDING`, and a repost admitted just before it enqueued within the bounded tail); derives while burned continuations and dead ancestors stay pinned; sixteen maximum packed heads with many short fields alongside full body and BYOB credits; a dead principal calling with good and bad buffers and handles (identical failures); a read-only delivery-eligible reader behind a foreign writer and the reverse, a three-principal relay, a writer created after boot, a writer granted access later, and a permission upgrade, each refused in both creation orders; `net-close` immediately after a join conversion, between each admin state change and its election, and after `STARTING -> UP`; `net-revoke` of one child slot by an authorized ancestor, a supervisor, and an unrelated caller; invalidation on both sides of a read-start permit, including while the owner keeps its token; cancellation after the source slot was actually reclaimed and between `F1b` and `F2`; `PENDING` after both credits were reserved on a cold `T1` ARP miss; a full 32-bit timer wrap plus a short delay on `T1`; a non-default port in `Host` for a request, a FLOW head, and a DoH head; a delivery-eligible domain that holds a writable shared frame refused at mint and at derive, and a two-CPU relay attempt through a shared frame created after boot (refused at creation), with an IPC-allowed, network-denied label `(1, 4)` and with a class-2 merge that keeps bit `4`; `PENDING` set between `T1` steps 4 and 5; a `T1` ARP miss with rate credit but no TX credit; a syntactically valid overflow line that also crosses the 64 KiB extension cap, at arbitrary read splits; foreign picker references of both shapes (identical outcomes, no resolver dispatch); `net-close` on both sides of each admin commitment point; a rate-limited `T1` ARP miss on an endpoint with an empty set and restricted `ingress_sinks`; warm ARP with a full ring; the native queue-room failure behind cold ARP; a non-private `T1` payload with warm and cold ARP (step 0 refuses both alike); `T1` expiry and interface fault followed by `net-poll` first, one `net-close`, a rejected second close, and a reopen after retirement; a NetCap revoked between `S3` and `F1b` for a new intent and for a retry; a foreign slot ID at `S0` with oversized and in-range bodies (one uniform refusal); 16- and 17-digit candidate chunk sizes and an invalid extension on an oversized line, at arbitrary read splits; a sync-enabled AlienFS policy with `flow-export` disabled and a remote `SyncCap` present (zero NetCaps minted); a `T1` endpoint whose grant's `ingress_sinks` lacks `SINK-IPC-LOCAL`, behind an ARP-withholding peer; revocation, quarantine, and a fault on `T1`, each followed by repeated `net-send`, `net-recv`, and `net-close`; a provenance raise after a `T1` open with warm and cold ARP; a `T1` post refused after its merge was prepared; a connected `udp` endpoint that receives before it sends; a result destination with a foreign alias; domain death during `S0` staging; cancellation before `F2`, during a read, and after a quiesce fence; an invalid extension on an oversized candidate chunk; a redirect candidate with a `Content-Length` above `max_resp_bytes` and below 64 KiB, and a chunked candidate under a small response budget; the `STARTING -> DOWN` and `STARTING -> FENCING` edges; control replies refused to off-prefix senders; a fifth `udp` endpoint refused without entropy; and the golden vectors.
4. **`tests/run_os_net_proto_test.aln`**: HTTP/1.1 framing fuzz with the exact `HttpOpts` (including HEAD/204/304, 1xx and 204 framing headers, informational limits, chunk trailers at the head budget, a 32 MiB `Content-Length`, duplicate `Content-Length` spellings, duplicate `Location`, oversized heads rejected at `S0`), the redirect driver, and the `host` TLS adapter (the ARP, IPv4, and UDP drop rules are PURE `os_net_l2l3` codec fixtures of item 3, `anet-2`, while driver-backed native RX and TX cases belong to `anet-4`'s files) (SAN-only, pins, hybrid-required, no resumption, terminal errors, every `acr-tls-read` result case, deadlines) against a stable local test CA, server leaf, and resolver fixture; plus `K15` in all three authenticated modes: the differential test that the CertificateVerify key and the parsed leaf key agree for every key kind and for malformed and duplicate key fixtures, and that `key-ok = 0` (including an unparseable leaf) fails the session.
5. **`tests/run_os_net_modularity_test.aln`**: Section 2.4 closures over complete image roots (fixtures appended by the track that owns each root), linked-artifact checks, forbidden-import fixtures (including `crypto_secret` in `T1` and `os_net_mock` in production `T3-Wasm`), `CRYPTO_HITS = 0`, and the `T1` allocation-trap and high-water test with the maximum accepted policy, which includes the driver, the service path, and every queue (MANDATORY from `anet-4` on, which lands the `T1` root and driver).
6. **Integration tests, one file per owning track** (the consolidated `make test-aliennet` requires each file, and each fixture, only once its owning track has landed): **`tests/run_aliennet_integration_test.aln`** (`anet-4`): `nic_drv` crash and teardown order (Section 7.2) with a driver that keeps writing after completion and replays stale completions, zero-length TX completions accepted and RX runts dropped independently, the `device-backed` designation surviving an unconfirmed TLB shootdown (old buffers never reused; the interface stays down without HW-HAL; with a HW-HAL stub, re-initialization only after `fenced` for every lent buffer and never with a `lost` one), and the pre-amendment `host` integration; **`tests/run_aliennet_mock_test.aln`** (`anet-5`): end-to-end AlienPic upload on `mock` (through `os_net_mock`'s simulated executor), and the AlienBrowser chrome on `host`, `mock`, and `browser-live` (including, in a production-configuration test, a Fetch redirect rejected as `fetch_rejected` and, in a fixture test, an ordinary `300`/`304` response delivered; `localhost` and `localhost.localdomain` refused; BYOB end detection at an exact-limit body); **`tests/run_aliennet_flow_exec_test.aln`** (`anet-6`): end-to-end AlienPic upload on `host` through `os_net_flow_exec`, the hosted `FsExportCmd` execution fixtures, and concurrent AlienFS plus AlienNet revocation stress.

Every new test file is wired into a new `make test-aliennet` target and passes `make check-test-hygiene`; every Lean file has `#print axioms` on each public theorem and is wired into `make verify-aliennet` and `make verify`.

### 13.2 Tracks (Disjoint File Ownership)

- **`anet-1-proven-net-lean`:**
  - **Depends on:** AlienFS `afs-1` merged
  - **Owned files:** `lib/os_net_access.aln`, `lib/os_net_url.aln`, `lib/os_net_profiles.aln`, `lib/os_net_cert.aln`, `bench/verify/os/{OsNetAccessExtracted,OsNetAccessSafety,OsNetAccessObligations,AlienOsNetCert}.lean`, `bench/verify/os/n19_clauses.txt`, `tests/run_os_net_access_test.aln`
  - **Shared hotspots (append-only, sequenced):** `lib/os_sys.aln` (3 codes), `docs/ALIEN-OS-API.md` Section 3.2 rows, `bench/verify/run_verify.aln` (module rows), `Makefile` (`verify-aliennet`, `test-aliennet`), `docs/cli-and-tooling.md` (one entry)
- **`anet-2-core-naming-l2l3`:**
  - **Depends on:** `anet-1`, `afs-1` (`os_access` on `main`)
  - **Owned files:** `lib/os_net_abi.aln`, `lib/os_net_core_state.aln`, `lib/os_net_core.aln`, `lib/os_net_core_ifc.aln`, `lib/os_net_core_t1.aln`, `lib/os_net_core_pipe.aln`, `lib/os_net_dns.aln`, `lib/os_net_l2l3.aln`, `lib/os_net_client.aln`, `lib/os_net_flow.aln`, `bench/verify/os/OsNetAccessBridge.lean`, `tests/run_aliennet_l2l3_test.aln`, `tests/run_aliennet_dns_test.aln`, `tests/run_aliennet_test.aln`, `tests/run_aliennet_pipe_test.aln`, `tests/run_aliennet_flow_test.aln`
  - **Shared hotspots (append-only, sequenced):** `bench/verify/run_verify.aln` (`OsNetAccessBridge` row and N17 statement pin), `tests/run_os_net_access_test.aln` (N17 manifest and gate), `tests/run_os_formal_test.aln` (`OsNetAccessBridge`), `Makefile` (`test-aliennet`, `verify-aliennet`)
- **`anet-3-tcp-http-host-tls`:**
  - **Depends on:** `anet-2`, AlienFS `afs-2` (its CORE runtime `os_fs_core`: `DomainState`, `DomainProvLock`, `DeliveryGate`, and the freeze flags, which every complete image needs; not the amendment, since the pre-amendment hosted root calls no amended entry point)
  - **Owned files:** `lib/os_net_http1.aln`, `lib/os_net_tls_host.aln`, `lib/os_net_host_loop.aln`, `lib/os_net_entropy_host.aln`, `examples/alien_os/net/net_t2_host.aln`, `tests/run_os_net_http1_test.aln`, `tests/run_os_net_tls_host_test.aln`, `tests/run_os_net_proto_test.aln`, `tests/run_os_net_modularity_test.aln`, `tests/fixtures/os_net_closures/t2_host.txt`
  - **Shared hotspots (append-only, sequenced):** `Makefile` (`verify-aliennet`, `test-aliennet`), `docs/cli-and-tooling.md`
- **`anet-4-virtio-integration`:**
  - **Depends on:** `anet-2`, `anet-3`, AlienFS `afs-2` (its core runtime, as for `anet-3`; native has no FLOW, being UDP-only)
  - **Owned files:** `lib/os_net_virtio.aln`, `lib/os_net_native_loop.aln`, `lib/os_net_entropy_hal.aln`, `examples/alien_os/embedded/embedded_net_udp.aln`, `examples/alien_os/net/net_t2_native.aln`, `tests/run_os_net_virtio_test.aln`, `tests/run_aliennet_integration_test.aln`, and the modularity fixtures of these roots
  - **Shared hotspots (append-only, sequenced):** none
- **`anet-5-wasm-demo-bench`:**
  - **Depends on:** `anet-2`, `anet-4`
  - **Owned files:** `lib/os_net_wasm_port.aln`, `lib/os_net_wasm.aln`, `lib/os_net_mock.aln`, `tests/run_aliennet_mock_test.aln`, `examples/alien_os/net_wasm.aln`, `examples/alien_os/net_wasm_mock.aln`, `examples/alien_os/net/alien_browser_chrome.aln`, `examples/alien_os/web_net_bridge.mjs`, the modularity fixtures of these roots, `bench/alien_os/aliennet_bench.aln`, `bench/alien_os/aliennet_results.json`, `docs/assets/bench-aliennet-{light,dark}.svg`
  - **Shared hotspots (append-only, sequenced):** `README.md` and `docs/benchmarks.md` headline rows
- **`anet-6-flow-exec`:**
  - **Depends on:** `anet-3`, the AlienFS amendment of Section 4.4 (export stream, owner lookup, snapshot wrapper, quarantine latch) and the `N17` bridge of `anet-2`
  - **Owned files:** `lib/os_net_flow_exec.aln`, `examples/alien_os/net/net_t2_host_flow.aln` and its closure fixture, `tests/run_aliennet_flow_exec_test.aln`
  - **Shared hotspots (append-only, sequenced):** none

Crypto-owned (Section 6.3), AlienFS (Section 4.4), and HW-HAL prerequisites are requested from their owners and are not part of any `anet` track.

---

## Appendix A: Normative Structs, Encodings & Verified Golden Vectors

### A.1 Core Structs

```lisp
;; Kernel-held network capability slot (os_net_core; slot-id never reused within a boot)
(struct NetCapRecord
  (slot-id i64) (cap-kind i64) (parent-slot-id i64) (parent-slot-epoch i64) (depth i64)
  (boot-id i64) (owner-dom i64) (owner-gen i64) (grantor-dom i64)
  (net-epoch i64) (slot-epoch i64)
  (op-mask i64) (sink-mask i64) (zone-mask i64) (scheme-mask i64)
  (tls-mode i64) (kex-policy i64) (pin-set-id i64) (resolver-id i64)
  (meta-mask i64) (flags i64) (host-pattern str) (port-min i64) (port-max i64)
  (max-conns i64) (max-redirects i64) (max-req-bytes i64) (max-resp-bytes i64)
  (ingress-cls i64) (ingress-sinks i64) (flow-method i64) (flow-path str)
  (lease-exp i64) (active bool) (active-conns i64) (bound i64)
  (burned-by-conn i64) (burned-by-gen i64) (refs i64))

;; Live connection (os_net_core)
(struct ConnRecord
  (conn-id i64) (conn-gen i64) (mode i64) (state i64) ; state: CONNECTING, READY, CLOSING
  (slot-id i64) (slot-epoch i64) (oneshot i64)
  (boot-id i64) (owner-dom i64) (owner-gen i64) (net-epoch i64) (ifc-id i64) (ifc-epoch i64)
  (next-hop str) (src-addr str) (transport-id i64)
  (peer-literal str) (peer-port i64) (peer-zone i64) (sink i64) (sni str) (scheme i64)
  (payload-sent i64) (payload-recv i64) (framing-sent i64) (framing-recv i64)
  (max-req-bytes i64) (max-resp-bytes i64)
  (ingress-cls i64) (ingress-sinks i64) (lease-exp i64)
  (anc-slots (list (pair i64 i64)))
  (flow-stream-id i64) (flow-snapshot FlowSnapshot) (flow-hwm i64) (flow-fhwm i64) (flow-sinks i64)
  (idem-key str)
  (read-token i64) (write-token i64) (refunded bool) (milestone i64)) ; closing iff state = CLOSING

;; The one guarded FLOW snapshot recorded at F2 (a data-only type in os_net_abi, so ConnRecord needs no
;; import of os_net_flow; the planner and the key computation stay in os_net_flow)
(struct FlowSnapshot
  (cid str) (obj-size i64) (obj-cls i64) (obj-owner i64) (origin-foreign i64) (obj-sinks i64)
  (method i64) (host str) (port i64) (path str))

;; The preflight snapshot of F1b (data-only, in os_net_abi): os_net_flow_exec TRANSLATES AlienFS's own
;; snapshot type, which os-acc-check-flow's typed wrapper returns (amendment item 8), into it, so no AlienFS
;; module depends on AlienNet
(struct FlowPreflight
  (space-id i64) (obj-id i64) (obj-cls i64) (origin-foreign i64) (obj-sinks i64) (obj-owner i64)
  (obj-size i64) (cid str) (cap-kind i64) (cap-flags i64) (cid-pinned i64))

;; Typed AlienFS export commands emitted as DATA by the pure transitions of os_net_flow and os_net_core and
;; executed by the effectful executors (os_net_flow_exec, passed to the host loop as a function parameter;
;; os_net_mock's simulated store). Every ADMITTED command names its operation (op-id, op-gen); FsOwnerLookup, which precedes admission, names the caller instead, whose generation is re-checked at admission and whose picker is re-checked under the F1b guards. FsOpen and
;; FsLatch run SYNCHRONOUSLY inside the joint section (F2) and never wait, so FsOpened is consumed, M1 is
;; recorded, and the key entry advances in that same section; no success can arrive after the burn.
;; FsRead and FsClose run outside every network lock, after the worker took a reference on the export
;; stream; a late FsChunk for a cancelled or superseded operation releases its staging credit without
;; advancing the operation.
(data FsExportCmd
  (FsOwnerLookup (boot-id i64) (caller-dom i64) (caller-gen i64) (picker-slot i64)) ; F0, BEFORE admission:
  ; keyed by the trap-established principal, since no operation exists yet; it also returns the opaque
  ; GUARD LOCATOR of the picker's target Space guard (no metadata), bound to the slot, its epoch, and the
  ; principal, which the operation keeps and the loop uses to take that rank-3 guard at F1b
  (FsPreflight (op-id i64) (op-gen i64) (picker-slot i64) (picker-epoch i64) (req-sink i64)) ; F1b, joint
  (FsOpen (op-id i64) (op-gen i64) (picker-slot i64) (picker-epoch i64) (req-sink i64) (expected FlowPreflight))
  (FsChunkCheck (op-id i64) (op-gen i64) (stream-id i64)) ; F5b and the joint H-TX claim, joint
  (FsRead (op-id i64) (op-gen i64) (stream-id i64) (max-bytes i64))
  (FsClose (op-id i64) (op-gen i64) (stream-id i64))
  (FsLatch (op-id i64) (op-gen i64)))
(data FsExportResult
  (FsOwned (live bool) (guard-locator i64))    ; FsOwnerLookup: whether the cap is the caller's live cap,
                                               ; and the opaque guard locator
  (FsPreflightOk (snapshot FlowPreflight))     ; FsPreflight
  (FsPreflightDenied)                          ; FsPreflight: the opaque denial, no snapshot
  (FsChunkOk)                                  ; FsChunkCheck passed
  (FsChunkDenied (code str))                   ; FsChunkCheck failed: the unit stops
  (FsOpened (stream-id i64) (cid str) (obj-size i64) (obj-cls i64) (obj-owner i64) (origin-foreign i64)
            (obj-sinks i64)) ; AlienFS's stream snapshot; the broker composes the FlowSnapshot
  (FsOpenFailed (code str))
  (FsChunk (bytes str))
  (FsEnd)
  (FsFailed (code str))
  (FsClosed)
  (FsLatched (won bool)))

;; Per-handle operation record (os_net_core); its ConnBarrier is the operation fence of Section 4.1
(struct OpRecord
  (op-id i64) (op-gen i64) (boot-id i64) (owner-dom i64) (owner-gen i64) (kind i64) (cancelled bool)
  (head-credit i64) (buffer-credit i64) (staged-bytes i64) (deps i64) ; RESOLVER=1, PEER=2, OBJECT=4
  (milestone i64) (payload-claimed i64) (payload-delivered i64) ; highest milestone, cumulative counters
  (tls-seed str) (nonce str) ; the single-use seed of this operation's NEXT TLS connect (a FLOW's is drawn
  ; in F1a) and F1a's idempotency nonce; each is cleared when spent or when the operation retires
  (ing-hwm i64) (ing-fhwm i64) (ing-sinks i64) (obj-hwm i64) (obj-fhwm i64) (obj-sinks i64) ; label elements
  (open-result NetOutcome) (terminal-result NetOutcome) (read-ended bool) (eof-reported bool)
  (cleanup-claimed bool))
;; On T1 the endpoint record is the OpRecord (the synchronous exception of Section 4.2)

;; In-flight resolution (os_net_core); one ID space with ConnRecord for ConnBarrier ordering
(struct ResolveRecord
  (res-id i64) (res-gen i64) (boot-id i64) (owner-dom i64) (owner-gen i64) (slot-id i64) (slot-epoch i64)
  (resolver-id i64) (question str) (resolver-literal str) (ifc-id i64) (ifc-epoch i64) (next-hop str)
  (doh-transport-id i64) (admission-deadline-ms i64) (phase i64) (phase-deadline-ms i64)
  (attempt i64) (attempt-gen i64) (attempt-transport-id i64) (attempt-query-id i64) (attempt-src-port i64)
  (attempt-token i64) (attempt-permit bool) (doh-seed str) ; the single-use seed of the DoH connect, cleared when spent
  (state i64) (released bool)) ; state: ACTIVE or CLOSING; the question is immutable, attempt-* fields per attempt
;; phase: 0 created, 1 handshake, 2 request, 3 response, 4 udp-attempt, 5 done; each phase is claimed

;; Certified policy rows (os_net_profiles)
(struct NetDomainSpec (dom-id i64) (untrusted bool) (net-recv-ok bool))
(struct NetInterfaceSpec (ifc-id i64) (link-kind i64) (addr str) (prefix-len i64) (gateway str) (mtu i64))
(struct NetAddr (family i64) (bytes str))
(struct NetResolverSpec
  (resolver-id i64) (mode i64) (tls-mode i64) (kex-policy i64) (pin-set-id i64) (host str) (port i64)
  (path str) (addrs (list NetAddr)))
(struct NetPinSet (pin-set-id i64) (pins (list str)))
(struct NetHostMapEntry (host str) (addrs (list NetAddr)))
(struct NetGrantSpec
  (dom-id i64) (grant-id i64) (cap-kind i64) (op-mask i64) (sink-mask i64) (zone-mask i64)
  (scheme-mask i64) (tls-mode i64) (kex-policy i64) (pin-set-id i64) (resolver-id i64)
  (meta-mask i64) (flags i64) (port-min i64) (port-max i64) (max-conns i64) (max-redirects i64)
  (max-req-bytes i64) (max-resp-bytes i64) (ingress-cls i64) (ingress-sinks i64)
  (flow-method i64) (flow-path str) (host-pattern str))
(struct NetPolicy
  (profile i64) (backend i64) (global-flags i64) (aosp1-digest str) (ca-bundle-digest str)
  (domains (list NetDomainSpec)) (interfaces (list NetInterfaceSpec)) (resolvers (list NetResolverSpec))
  (pinsets (list NetPinSet)) (hostmap (list NetHostMapEntry)) (grants (list NetGrantSpec)))
```

### A.2 Encodings

- `AOSN1_wire`: Section 9.1.
- Pin input (`AOSN1-PK-V1`): `"AOSN1-PK-V1" || enc_str(kind) || enc_str(binary key) || u64_le(exponent)`; `pin = SHA-256(input)`.
- CA bundle: `"AOSCA1" || u16_le(n) || (u32_le(len) || DER)*` in ascending SHA-256(DER) order.
- Idempotency key: `hex(SHA-256("AOSN1-IDEM-V2" || nonce[16] || u64_le(dom_id) || cid[32] || u8(flow_method) || enc_str(host) || u16_le(port) || enc_str(flow_path)))[0..32]`.

### A.3 Verified Golden Vectors

Each value below was computed by an independent reference encoder and re-checked with the Alien implementation on the current tree (`crypto_hash` SHA-256 and `lib/dns.aln`).

1. **`AOSN1` demo policies**:
   - **`aosn1_demo_t1`** (`T1`, `native`): length `215 B`, `sha256 = 285fba569c1866b8133a52c92cef216e162ecca6236745459fe7eb115dd2553d`.

```text
414f534e31504f4c0300010102ba227b08acb4bca6f538a8cb936207df89afe5
e7fa15eff3ba12aab0b8bb80bc00000000000000000000000000000000000000
0000000000000000000000000002000100000000000100010003000000000000
000000090000000000000000010101c0a801141800000000dc050d00636f6c6c
6563746f722e6c616e0104c0a8010a0900000000000000010000000001100220
0000000000000000000000002823282301000000000100000000000000010000
000000013f0000000d00636f6c6c6563746f722e6c616e
```

   - **`aosn1_demo_t3w`** (`T3-Wasm`, `browser-live`): length `169 B`, `sha256 = 96b9311edabe137ef03bb1914ecab2a4a11443b620ca0b78e2029a0ee2b51875`.

```text
414f534e31504f4c03000403001b14b8d9433c23dfe6ed08f77e7dbc4fac7276
26f48e7267eea9e0cddc71dfb900000000000000000000000000000000000000
0000000000000000000000000002000000000000000000010003000000000000
0000000500000000000000000105000000000000000100000000011004010100
00000000000000000300bb01bb01100000000040000000000000000002000000
00003f00000001002a
```

   - **`aosn1_demo_t2h`** (`T2`, `host`): length `364 B`, `sha256 = 1954fca4de94ef3c8328d450d72511ca915be7fc6d10926bde114c5b115827dd`.

```text
414f534e31504f4c03000302001b14b8d9433c23dfe6ed08f77e7dbc4fac7276
26f48e7267eea9e0cddc71dfb9d48c772d38ff495bb2656f10920eeb44affb4c
9140ec79c09050479bf55287ff03000000010001000000020003000000000000
0000000500000000000000000106000000000000000001010000000103000100
00001300646e732e616c69656e6f732e6578616d706c65bb010a002f646e732d
717565727902040101010104010000010100000001a72bee36b52e8cb2e693ac
ac7ee450457fed1a25a9f9d7db02b6c6b5eaefb65b0500000000000000010000
000001100401010000000000010000000300bb01bb0110000000004000000000
000000000200000000003f00000001002a060000000000000001000000000210
0401010000000000010000000000bb01bb010200000000000100000000000001
0000000000013f010a002f76312f70686f746f73160075706c6f61642e616c69
656e6f732e6578616d706c65
```

   Synthetic inputs: `demo_doh_pin = SHA-256("AOSN1-DEMO-DOH-SPKI-V1") = a72bee36b52e8cb2e693acac7ee450457fed1a25a9f9d7db02b6c6b5eaefb65b` and `demo_ca_bundle_digest = SHA-256("AOSN1-DEMO-CA-BUNDLE-V1") = d48c772d38ff495bb2656f10920eeb44affb4c9140ec79c09050479bf55287ff` (test data only, not a real key or bundle).

2. **DNS queries** (`lib/dns.aln`, after unwrapping each `Result`):
   - `(match (dns/dns-make-query 4660 "upload.alienos.example" (dns/dns-type-a) (dns/dns-class-in)) ((res/Ok m) (dns/dns-encode-compressed m)) ...)` gives `40 B`: `1234010000010000000000000675706c6f616407616c69656e6f73076578616d706c650000010001`.
   - DoH body `(dns/dns-make-doh-query "upload.alienos.example" (dns/dns-type-a) (dns/dns-class-in))`, encoded the same way, gives `40 B` with ID `0`: `0000010000010000000000000675706c6f616407616c69656e6f73076578616d706c650000010001`.

3. **Ethernet II + IPv4 + UDP frame** (50 B logical, excluding the 10 B pad to 60 B and the FCS): `dst 52:54:00:12:34:56`, `src 52:54:00:65:43:21`, `10.0.2.15:40001 -> 10.0.2.2:7`, `id 0x1234`, DF, TTL 64, payload `ALIENNET`; IPv4 checksum `0x1085`, UDP checksum `0x2d41`; hex `52540012345652540065432108004500002412344000401110850a00020f0a0002029c41000700102d41414c49454e4e4554`; `sha256 = 4b5ffb9100e04ae1e9a07a25e0b93043ee9c88d54effc3cb4aca95769a2d11f0`.

4. **Key pin** over the RFC 8032 test-1 Ed25519 public key `d75a980182b10ab7d54bfed3c964073a0ee172f3daa62325af021a68f707511a` (`kind = ed25519`, `exponent = 0`, 62 B input): `pin = 6b501b54c82345340c5b01e2178a05cf1e3b798c78b296cbf974b2b20d7fcf57`.

5. **Empty CA bundle** `"AOSCA1" || u16_le(0)` (8 B): `sha256 = ddc372d5cc0465c7a7a5dcb2ad4fb99ad27eb7a13f88be4d93b9d497b3620960`.

6. **Idempotency key** for `nonce = first 16 bytes of SHA-256("AOSN1-DEMO-NONCE-1") = ca59b626ef5009d3851abd28f052b8e5`, `dom_id = 6`, `cid = SHA-256("AOSN1-DEMO-PHOTO-7") = c36c3ab4e649e2c3ea71c816ed7193bfc9fca069a403c59a4f51b428e8aae8b3`, `flow_method = 1` (`PUT`), `upload.alienos.example:443`, `/v1/photos` (108 B input): `idem-key = b5b76fbc9400783edb6384e993cb5737`.

### A.4 Address Classification Matrix (70 Normative Vectors)

Root arguments are the octets (`v4`) or hextets (`v6`) passed to `os-net-zone-v4` / `os-net-zone-v6`. The expected zones were produced by an independent reference implementation of the Section 3.3 table and match native execution of the reference source exactly. The on-link and own-address rules of Section 5.4 apply after this table.

- **1:**
  - **Input:** `0.0.0.0`
  - **Root arguments:** `v4 0 0 0 0`
  - **Zone:** `0 DENY`
  - **Reason:** RFC 1122 this-network
- **2:**
  - **Input:** `0.255.255.255`
  - **Root arguments:** `v4 0 255 255 255`
  - **Zone:** `0 DENY`
  - **Reason:** this-network /8 top
- **3:**
  - **Input:** `127.0.0.1`
  - **Root arguments:** `v4 127 0 0 1`
  - **Zone:** `1 LOOPBACK`
  - **Reason:** loopback
- **4:**
  - **Input:** `127.255.255.254`
  - **Root arguments:** `v4 127 255 255 254`
  - **Zone:** `1 LOOPBACK`
  - **Reason:** loopback /8
- **5:**
  - **Input:** `10.0.0.1`
  - **Root arguments:** `v4 10 0 0 1`
  - **Zone:** `2 LAN`
  - **Reason:** RFC 1918
- **6:**
  - **Input:** `10.255.255.255`
  - **Root arguments:** `v4 10 255 255 255`
  - **Zone:** `2 LAN`
  - **Reason:** RFC 1918 /8 top
- **7:**
  - **Input:** `172.15.255.255`
  - **Root arguments:** `v4 172 15 255 255`
  - **Zone:** `3 PUBLIC`
  - **Reason:** just below 172.16/12
- **8:**
  - **Input:** `172.16.0.1`
  - **Root arguments:** `v4 172 16 0 1`
  - **Zone:** `2 LAN`
  - **Reason:** RFC 1918
- **9:**
  - **Input:** `172.31.255.255`
  - **Root arguments:** `v4 172 31 255 255`
  - **Zone:** `2 LAN`
  - **Reason:** RFC 1918 /12 top
- **10:**
  - **Input:** `172.32.0.1`
  - **Root arguments:** `v4 172 32 0 1`
  - **Zone:** `3 PUBLIC`
  - **Reason:** just above 172.16/12
- **11:**
  - **Input:** `192.168.1.1`
  - **Root arguments:** `v4 192 168 1 1`
  - **Zone:** `2 LAN`
  - **Reason:** RFC 1918
- **12:**
  - **Input:** `100.63.255.255`
  - **Root arguments:** `v4 100 63 255 255`
  - **Zone:** `3 PUBLIC`
  - **Reason:** just below CGNAT
- **13:**
  - **Input:** `100.64.0.1`
  - **Root arguments:** `v4 100 64 0 1`
  - **Zone:** `2 LAN`
  - **Reason:** RFC 6598 CGNAT
- **14:**
  - **Input:** `100.127.255.255`
  - **Root arguments:** `v4 100 127 255 255`
  - **Zone:** `2 LAN`
  - **Reason:** CGNAT top
- **15:**
  - **Input:** `100.128.0.1`
  - **Root arguments:** `v4 100 128 0 1`
  - **Zone:** `3 PUBLIC`
  - **Reason:** just above CGNAT
- **16:**
  - **Input:** `100.100.100.200`
  - **Root arguments:** `v4 100 100 100 200`
  - **Zone:** `0 DENY`
  - **Reason:** metadata override (inside CGNAT)
- **17:**
  - **Input:** `169.254.169.254`
  - **Root arguments:** `v4 169 254 169 254`
  - **Zone:** `0 DENY`
  - **Reason:** link-local IMDS
- **18:**
  - **Input:** `169.254.0.1`
  - **Root arguments:** `v4 169 254 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** link-local
- **19:**
  - **Input:** `168.63.129.16`
  - **Root arguments:** `v4 168 63 129 16`
  - **Zone:** `0 DENY`
  - **Reason:** metadata override (public space)
- **20:**
  - **Input:** `168.63.129.17`
  - **Root arguments:** `v4 168 63 129 17`
  - **Zone:** `3 PUBLIC`
  - **Reason:** neighbor of override
- **21:**
  - **Input:** `192.0.0.1`
  - **Root arguments:** `v4 192 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** IETF protocol assignments
- **22:**
  - **Input:** `192.0.0.170`
  - **Root arguments:** `v4 192 0 0 170`
  - **Zone:** `0 DENY`
  - **Reason:** NAT64 discovery
- **23:**
  - **Input:** `192.0.2.1`
  - **Root arguments:** `v4 192 0 2 1`
  - **Zone:** `0 DENY`
  - **Reason:** TEST-NET-1
- **24:**
  - **Input:** `192.31.196.1`
  - **Root arguments:** `v4 192 31 196 1`
  - **Zone:** `0 DENY`
  - **Reason:** AS112-v4
- **25:**
  - **Input:** `192.52.193.1`
  - **Root arguments:** `v4 192 52 193 1`
  - **Zone:** `0 DENY`
  - **Reason:** AMT
- **26:**
  - **Input:** `192.88.99.1`
  - **Root arguments:** `v4 192 88 99 1`
  - **Zone:** `0 DENY`
  - **Reason:** deprecated 6to4 relay
- **27:**
  - **Input:** `192.175.48.1`
  - **Root arguments:** `v4 192 175 48 1`
  - **Zone:** `0 DENY`
  - **Reason:** AS112 direct delegation
- **28:**
  - **Input:** `198.17.255.255`
  - **Root arguments:** `v4 198 17 255 255`
  - **Zone:** `3 PUBLIC`
  - **Reason:** just below benchmarking
- **29:**
  - **Input:** `198.18.0.1`
  - **Root arguments:** `v4 198 18 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** benchmarking
- **30:**
  - **Input:** `198.19.255.255`
  - **Root arguments:** `v4 198 19 255 255`
  - **Zone:** `0 DENY`
  - **Reason:** benchmarking top
- **31:**
  - **Input:** `198.20.0.1`
  - **Root arguments:** `v4 198 20 0 1`
  - **Zone:** `3 PUBLIC`
  - **Reason:** just above benchmarking
- **32:**
  - **Input:** `198.51.100.1`
  - **Root arguments:** `v4 198 51 100 1`
  - **Zone:** `0 DENY`
  - **Reason:** TEST-NET-2
- **33:**
  - **Input:** `203.0.113.1`
  - **Root arguments:** `v4 203 0 113 1`
  - **Zone:** `0 DENY`
  - **Reason:** TEST-NET-3
- **34:**
  - **Input:** `223.255.255.255`
  - **Root arguments:** `v4 223 255 255 255`
  - **Zone:** `3 PUBLIC`
  - **Reason:** last unicast /8
- **35:**
  - **Input:** `224.0.0.1`
  - **Root arguments:** `v4 224 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** multicast
- **36:**
  - **Input:** `240.0.0.1`
  - **Root arguments:** `v4 240 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** reserved
- **37:**
  - **Input:** `255.255.255.255`
  - **Root arguments:** `v4 255 255 255 255`
  - **Zone:** `0 DENY`
  - **Reason:** limited broadcast
- **38:**
  - **Input:** `93.184.216.34`
  - **Root arguments:** `v4 93 184 216 34`
  - **Zone:** `3 PUBLIC`
  - **Reason:** public
- **39:**
  - **Input:** `1.1.1.1`
  - **Root arguments:** `v4 1 1 1 1`
  - **Zone:** `3 PUBLIC`
  - **Reason:** public
- **40:**
  - **Input:** `::`
  - **Root arguments:** `v6 0 0 0 0 0 0 0 0`
  - **Zone:** `0 DENY`
  - **Reason:** unspecified
- **41:**
  - **Input:** `::1`
  - **Root arguments:** `v6 0 0 0 0 0 0 0 1`
  - **Zone:** `1 LOOPBACK`
  - **Reason:** loopback
- **42:**
  - **Input:** `::169.254.169.254`
  - **Root arguments:** `v6 0 0 0 0 0 0 43518 43518`
  - **Zone:** `0 DENY`
  - **Reason:** deprecated IPv4-compatible
- **43:**
  - **Input:** `::ffff:127.0.0.1`
  - **Root arguments:** `v6 0 0 0 0 0 65535 32512 1`
  - **Zone:** `1 LOOPBACK`
  - **Reason:** mapped loopback
- **44:**
  - **Input:** `::ffff:169.254.169.254`
  - **Root arguments:** `v6 0 0 0 0 0 65535 43518 43518`
  - **Zone:** `0 DENY`
  - **Reason:** mapped IMDS
- **45:**
  - **Input:** `::ffff:10.0.0.1`
  - **Root arguments:** `v6 0 0 0 0 0 65535 2560 1`
  - **Zone:** `2 LAN`
  - **Reason:** mapped RFC 1918
- **46:**
  - **Input:** `::ffff:93.184.216.34`
  - **Root arguments:** `v6 0 0 0 0 0 65535 23992 55330`
  - **Zone:** `3 PUBLIC`
  - **Reason:** mapped public
- **47:**
  - **Input:** `::ffff:0:7f00:1`
  - **Root arguments:** `v6 0 0 0 0 65535 0 32512 1`
  - **Zone:** `0 DENY`
  - **Reason:** IPv4-translated (SIIT)
- **48:**
  - **Input:** `64:ff9b::5db8:d822`
  - **Root arguments:** `v6 100 65435 0 0 0 0 23992 55330`
  - **Zone:** `3 PUBLIC`
  - **Reason:** NAT64 WKP to public
- **49:**
  - **Input:** `64:ff9b::a9fe:a9fe`
  - **Root arguments:** `v6 100 65435 0 0 0 0 43518 43518`
  - **Zone:** `0 DENY`
  - **Reason:** NAT64 WKP to IMDS
- **50:**
  - **Input:** `64:ff9b::a00:1`
  - **Root arguments:** `v6 100 65435 0 0 0 0 2560 1`
  - **Zone:** `0 DENY`
  - **Reason:** NAT64 WKP to RFC 1918
- **51:**
  - **Input:** `64:ff9b:1::5db8:d822`
  - **Root arguments:** `v6 100 65435 1 0 0 0 23992 55330`
  - **Zone:** `0 DENY`
  - **Reason:** local-use NAT64 (RFC 8215)
- **52:**
  - **Input:** `100::1`
  - **Root arguments:** `v6 256 0 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** discard-only
- **53:**
  - **Input:** `fc00::1`
  - **Root arguments:** `v6 64512 0 0 0 0 0 0 1`
  - **Zone:** `2 LAN`
  - **Reason:** ULA
- **54:**
  - **Input:** `fd12:3456:789a::1`
  - **Root arguments:** `v6 64786 13398 30874 0 0 0 0 1`
  - **Zone:** `2 LAN`
  - **Reason:** ULA
- **55:**
  - **Input:** `fd00:ec2::254`
  - **Root arguments:** `v6 64768 3778 0 0 0 0 0 596`
  - **Zone:** `0 DENY`
  - **Reason:** IMDS override (ULA)
- **56:**
  - **Input:** `fd20:ce::254`
  - **Root arguments:** `v6 64800 206 0 0 0 0 0 596`
  - **Zone:** `0 DENY`
  - **Reason:** IMDS override (ULA)
- **57:**
  - **Input:** `fe80::1`
  - **Root arguments:** `v6 65152 0 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** link-local
- **58:**
  - **Input:** `fec0::1`
  - **Root arguments:** `v6 65216 0 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** deprecated site-local
- **59:**
  - **Input:** `ff02::1`
  - **Root arguments:** `v6 65282 0 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** multicast
- **60:**
  - **Input:** `2001:0:4136:e378:8000:63bf:3fff:fdd2`
  - **Root arguments:** `v6 8193 0 16694 58232 32768 25535 16383 64978`
  - **Zone:** `0 DENY`
  - **Reason:** Teredo
- **61:**
  - **Input:** `2001:2::1`
  - **Root arguments:** `v6 8193 2 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** benchmarking
- **62:**
  - **Input:** `2001:1ff:ffff::1`
  - **Root arguments:** `v6 8193 511 65535 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** top of 2001::/23
- **63:**
  - **Input:** `2001:200::1`
  - **Root arguments:** `v6 8193 512 0 0 0 0 0 1`
  - **Zone:** `3 PUBLIC`
  - **Reason:** just above 2001::/23
- **64:**
  - **Input:** `2001:db8::1`
  - **Root arguments:** `v6 8193 3512 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** documentation
- **65:**
  - **Input:** `2002:a9fe:a9fe::1`
  - **Root arguments:** `v6 8194 43518 43518 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** 6to4
- **66:**
  - **Input:** `3fff::1`
  - **Root arguments:** `v6 16383 0 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** documentation (RFC 9637)
- **67:**
  - **Input:** `3fff:1000::1`
  - **Root arguments:** `v6 16383 4096 0 0 0 0 0 1`
  - **Zone:** `3 PUBLIC`
  - **Reason:** just above 3fff::/20
- **68:**
  - **Input:** `5f00::1`
  - **Root arguments:** `v6 24320 0 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** SRv6 SIDs (outside 2000::/3)
- **69:**
  - **Input:** `4000::1`
  - **Root arguments:** `v6 16384 0 0 0 0 0 0 1`
  - **Zone:** `0 DENY`
  - **Reason:** outside 2000::/3
- **70:**
  - **Input:** `2606:2800:220:1:248:1893:25c8:1946`
  - **Root arguments:** `v6 9734 10240 544 1 584 6291 9672 6470`
  - **Zone:** `3 PUBLIC`
  - **Reason:** public

### A.4a Normative Zone Prefix Table (the source of `ZoneSpec`)

`ZoneSpec` (Section 3.4, `N2`) is a hand transcription of this table; the reference source of Section 3.3 must agree with it on every input, and the gate adds a boundary vector on each side of every prefix edge below. Rows are evaluated in order; the first match decides. The table is a conservative policy table, not a statement about routability.

- **IPv4:**
  - **Prefix or address:** any octet outside `0..255`
  - **Zone:** `DENY`
  - **Reason:** malformed input
- **IPv4:**
  - **Prefix or address:** `0.0.0.0/8`
  - **Zone:** `DENY`
  - **Reason:** "this network" (RFC 791, RFC 1122)
- **IPv4:**
  - **Prefix or address:** `100.100.100.200/32`
  - **Zone:** `DENY`
  - **Reason:** cloud metadata endpoint
- **IPv4:**
  - **Prefix or address:** `168.63.129.16/32`
  - **Zone:** `DENY`
  - **Reason:** cloud platform endpoint
- **IPv4:**
  - **Prefix or address:** `169.254.0.0/16`
  - **Zone:** `DENY`
  - **Reason:** link-local, including `169.254.169.254` metadata (RFC 3927)
- **IPv4:**
  - **Prefix or address:** `192.0.0.0/24`
  - **Zone:** `DENY`
  - **Reason:** IETF protocol assignments (RFC 6890)
- **IPv4:**
  - **Prefix or address:** `192.0.2.0/24`, `198.51.100.0/24`, `203.0.113.0/24`
  - **Zone:** `DENY`
  - **Reason:** documentation (RFC 5737)
- **IPv4:**
  - **Prefix or address:** `192.31.196.0/24`, `192.175.48.0/24`
  - **Zone:** `DENY`
  - **Reason:** AS112 (RFC 7535, RFC 7534)
- **IPv4:**
  - **Prefix or address:** `192.52.193.0/24`
  - **Zone:** `DENY`
  - **Reason:** AMT (RFC 7450)
- **IPv4:**
  - **Prefix or address:** `192.88.99.0/24`
  - **Zone:** `DENY`
  - **Reason:** deprecated 6to4 relay anycast (RFC 7526)
- **IPv4:**
  - **Prefix or address:** `198.18.0.0/15`
  - **Zone:** `DENY`
  - **Reason:** benchmarking (RFC 2544)
- **IPv4:**
  - **Prefix or address:** `224.0.0.0/4`, `240.0.0.0/4` (including `255.255.255.255`)
  - **Zone:** `DENY`
  - **Reason:** multicast, reserved, limited broadcast
- **IPv4:**
  - **Prefix or address:** `127.0.0.0/8`
  - **Zone:** `LOOPBACK`
  - **Reason:** loopback (RFC 1122)
- **IPv4:**
  - **Prefix or address:** `10.0.0.0/8`, `172.16.0.0/12`, `192.168.0.0/16`
  - **Zone:** `LAN`
  - **Reason:** private (RFC 1918)
- **IPv4:**
  - **Prefix or address:** `100.64.0.0/10`
  - **Zone:** `LAN`
  - **Reason:** shared address space (RFC 6598)
- **IPv4:**
  - **Prefix or address:** everything else
  - **Zone:** `PUBLIC`
  - **Reason:** n/a
- **IPv6:**
  - **Prefix or address:** any hextet outside `0..65535`
  - **Zone:** `DENY`
  - **Reason:** malformed input
- **IPv6:**
  - **Prefix or address:** `::1`
  - **Zone:** `LOOPBACK`
  - **Reason:** loopback (RFC 4291)
- **IPv6:**
  - **Prefix or address:** every other address in `::/80` with hextet 5 equal to `0` (including `::` and the deprecated IPv4-compatible `::/96`)
  - **Zone:** `DENY`
  - **Reason:** unspecified and deprecated forms
- **IPv6:**
  - **Prefix or address:** `::ffff:0:0/96`
  - **Zone:** the zone of the embedded IPv4 address
  - **Reason:** IPv4-mapped (RFC 4291)
- **IPv6:**
  - **Prefix or address:** `64:ff9b::/96`
  - **Zone:** `PUBLIC` if the embedded IPv4 address is `PUBLIC`, else `DENY`
  - **Reason:** NAT64 well-known prefix (RFC 6052)
- **IPv6:**
  - **Prefix or address:** `fd00:ec2::254`, `fd20:ce::254`
  - **Zone:** `DENY`
  - **Reason:** cloud metadata endpoints
- **IPv6:**
  - **Prefix or address:** `fc00::/7`
  - **Zone:** `LAN`
  - **Reason:** unique local (RFC 4193)
- **IPv6:**
  - **Prefix or address:** `2001::/23`
  - **Zone:** `DENY`
  - **Reason:** IETF protocol assignments, including Teredo `2001::/32` and benchmarking (RFC 6890)
- **IPv6:**
  - **Prefix or address:** `2001:db8::/32`, `3fff::/20`
  - **Zone:** `DENY`
  - **Reason:** documentation (RFC 3849, RFC 9637)
- **IPv6:**
  - **Prefix or address:** `2002::/16`
  - **Zone:** `DENY`
  - **Reason:** 6to4 (RFC 3056)
- **IPv6:**
  - **Prefix or address:** the rest of `2000::/3`
  - **Zone:** `PUBLIC`
  - **Reason:** global unicast
- **IPv6:**
  - **Prefix or address:** everything else (including `fe80::/10` and `ff00::/8`)
  - **Zone:** `DENY`
  - **Reason:** link-local, multicast, and unassigned space

### A.5 Redirect Truth Table (`os-net-redirect-step`)

- **`0`, `5`:**
  - **`cur`, `next`:** `1`, `1`
  - **`same-origin`:** `1`
  - **`status`:** `302`
  - **`safe-method`:** `0`
  - **`has-body`:** `0`
  - **Result:** `1` (follow; same origin along the chain)
- **`0`, `5`:**
  - **`cur`, `next`:** `1`, `1`
  - **`same-origin`:** `0`
  - **`status`:** `302`
  - **`safe-method`:** `1`
  - **`has-body`:** `0`
  - **Result:** `2` (follow with fresh headers)
- **`0`, `5`:**
  - **`cur`, `next`:** `1`, `1`
  - **`same-origin`:** `0`
  - **`status`:** `302`
  - **`safe-method`:** `0`
  - **`has-body`:** `0`
  - **Result:** `0` (cross-origin unsafe method)
- **`0`, `5`:**
  - **`cur`, `next`:** `1`, `1`
  - **`same-origin`:** `0`
  - **`status`:** `307`
  - **`safe-method`:** `1`
  - **`has-body`:** `1`
  - **Result:** `0` (cross-origin body)
- **`0`, `5`:**
  - **`cur`, `next`:** `1`, `8`
  - **`same-origin`:** `1`
  - **`status`:** `302`
  - **`safe-method`:** `1`
  - **`has-body`:** `0`
  - **Result:** `0` (downgrade)
- **`5`, `5`:**
  - **`cur`, `next`:** `1`, `1`
  - **`same-origin`:** `1`
  - **`status`:** `302`
  - **`safe-method`:** `1`
  - **`has-body`:** `0`
  - **Result:** `0` (hop limit)
- **`0`, `6`:**
  - **`cur`, `next`:** `1`, `1`
  - **`same-origin`:** `1`
  - **`status`:** `302`
  - **`safe-method`:** `1`
  - **`has-body`:** `0`
  - **Result:** `0` (`max_redirects > 5`)
- **`0`, `5`:**
  - **`cur`, `next`:** `1`, `1`
  - **`same-origin`:** `1`
  - **`status`:** `200`
  - **`safe-method`:** `1`
  - **`has-body`:** `0`
  - **Result:** `0` (not a redirect)
- **`0`, `5`:**
  - **`cur`, `next`:** `1`, `1`
  - **`same-origin`:** `1`
  - **`status`:** `307`
  - **`safe-method`:** `0`
  - **`has-body`:** `1`
  - **Result:** `1` (same-origin 307 keeps method and body)

### A.6 `T1` Static Network Data Layout (Page-Mapped, Allocated at Init)

All `T1` network state lives in four 4 KiB pages allocated at init: three device-visible DMA pages and one broker-private page, so the IOMMU (where present) maps only the DMA pages. No buffer or virtqueue crosses a page boundary, so the pages need not be contiguous. The RX, TX, broker, service, and driver paths perform no allocation afterwards (checked by an allocation-trap build and a measured high-water test that includes queues, waiters, policy copies, the service path with its syscall result construction, the driver IPC path, and driver memory). A generated layout assertion in `os_net_core` checks every offset below at build time. An interface fault on `T1` is terminal for the boot (Section 7.2), so no replacement pages are ever needed.

- **DMA 0:**
  - **Offset:** `0x000`
  - **Structure:** RX buffer 0
  - **Size:** 1,536 B
- **DMA 0:**
  - **Offset:** `0x600`
  - **Structure:** RX buffer 1
  - **Size:** 1,536 B
- **DMA 0:**
  - **Offset:** `0xC00`
  - **Structure:** RX virtqueue: 4 descriptors of 16 B, avail ring (16 B), used ring (40 B), padding
  - **Size:** 128 B
- **DMA 0:**
  - **Offset:** `0xC80`
  - **Structure:** unused (never holds private data)
  - **Size:** 896 B
- **DMA 1:**
  - **Offset:** `0x000`
  - **Structure:** RX buffer 2
  - **Size:** 1,536 B
- **DMA 1:**
  - **Offset:** `0x600`
  - **Structure:** TX buffer 0
  - **Size:** 1,536 B
- **DMA 1:**
  - **Offset:** `0xC00`
  - **Structure:** TX virtqueue (same layout)
  - **Size:** 128 B
- **DMA 1:**
  - **Offset:** `0xC80`
  - **Structure:** unused
  - **Size:** 896 B
- **DMA 2:**
  - **Offset:** `0x000`
  - **Structure:** TX buffer 1
  - **Size:** 1,536 B
- **DMA 2:**
  - **Offset:** `0x600`
  - **Structure:** TX buffer 2
  - **Size:** 1,536 B
- **DMA 2:**
  - **Offset:** `0xC00`
  - **Structure:** unused
  - **Size:** 1,024 B
- **private:**
  - **Offset:** `0x000`
  - **Structure:** broker-private RX copy buffer (Section 7.1)
  - **Size:** 1,536 B
- **private:**
  - **Offset:** `0x600`
  - **Structure:** ARP cache, 8 entries of 16 B (IPv4 4 B, MAC 6 B, state, flags, expiry 4 B); dynamic only (Section 6.6)
  - **Size:** 128 B
- **private:**
  - **Offset:** `0x680`
  - **Structure:** host-map copy, 8 entries of 72 B (name at most 63 B plus length, one IPv4 address, flags)
  - **Size:** 576 B
- **private:**
  - **Offset:** `0x8C0`
  - **Structure:** `NetCapTable`, 8 slots of 128 B (at most 6 grants plus the 2 admin caps; 12 eight-byte words, 15 single-byte fields, 4 two-byte fields, host-map index; no derivation on `T1`, so no ancestry and no `burned_by`)
  - **Size:** 1,024 B
- **private:**
  - **Offset:** `0xCC0`
  - **Structure:** `ConnRecord`s, 4 UDP endpoints of 128 B (the `K6` tuple of 9 eight-byte words, two cumulative byte counters and the lease of 8 B each, peer address and ports 8 B, 8 state bytes, tokens and milestone; no ancestry, flow, TLS, or idempotency fields, which `T1` never uses)
  - **Size:** 512 B
- **private:**
  - **Offset:** `0xEC0`
  - **Structure:** interface record (27 B), 6 buffer records `(gen u64 saturating, state 1 B, owner endpoint index 1 B, owner endpoint generation low 16 bits 2 B)` of 12 B (the TX ownership and the RX hold's binding), timers as 32-bit millisecond deltas from boot with wrap-safe comparison plus the 64-bit last-service reading (56 B including waiters), rate-limit counters (16 B), driver IPC control (64 B), padding
  - **Size:** 256 B
- **private:**
  - **Offset:** `0xFC0`
  - **Structure:** TX header scratch (Ethernet, IPv4, and UDP headers of the next send, 42 B used; the 12 B zero virtio header and the zero pad are written directly into the TX buffer by step 5)
  - **Size:** 64 B
- **Total:**
  - **Offset:** n/a
  - **Structure:** 3 DMA pages plus 1 private page
  - **Size:** **16,384 B**

`T1` has no resolver, no TCP, no listeners, no flows, no handles beyond the 4 endpoints, and no stored service responses (the `net-*` calls return their results directly, Section 4.9). RX is synchronous: one completion at a time is copied into the private RX buffer and parsed; the buffer then holds at most one datagram for its endpoint until `net-recv` copies it out or 100 ms pass (Section 6.6; the `T1` driver loop's timer services the hold), and no further completion is accepted meanwhile, so the device's RX ring is the only queue. TX is synchronous too: `net-send` assembles the headers in the 64 B private header scratch at `0xFC0`, reserves a free TX buffer, and writes the DMA buffer only inside the checked emission after the final check (Section 6.6), or returns `NetErrCall(ERR_LIMIT)` when all three TX buffers are in flight. The RX hold's endpoint index and generation and its 100 ms deadline live in the buffer-record area at `0xEC0`; each endpoint's persistent port cursor (its `local port` field, from which the next port of its range is derived) and its `next_open_not_before` deadline live in its record, and each TX buffer record names the endpoint index and generation its post belongs to. `ConnRecord` packing (128 B): `conn_id` and the `K6` words except `ifc_id` (nine 8-byte words) at offsets `0..71`, `payload_sent` `72`, `payload_recv` `80`, `lease_exp` `88`, peer IPv4 `96`, peer port `100`, local port `102`, `ifc_id`, `state` (closing iff `state = CLOSING`), `mode`, `zone`, `sink`, `scheme`, `cancelled` (the endpoint record is also the operation's `OpRecord`), `refunded` at `104..111`, tokens at `112`, milestone at `113`, the accumulated dependency set (bits `0..2`: `RESOLVER`, `PEER`, `OBJECT`) and the count of outstanding TX posts (bits `3..4`, at most 3) at `114`, the compact terminal result (result 1 B, allowlisted code index 1 B, milestone 1 B, flags 1 B, so repeated reads of a terminal result need no stored service response) at `115..118`, the operation's ingress label element (`ingress_cls` 2 bits and `ingress_sinks` 6 bits; `T1` has no `OBJECT`) at `119`, the endpoint index's `next_open_not_before` deadline (Section 6.6: every close and every TX completion of a closed generation can only EXTEND it) at `120..127`. Stacks and `.text` are measured by the modularity gate. Validator `V11` clamps `T1` policies to exactly this capacity.

### A.7 Per-Root Input Domains (`N16`)

`N16` covers exactly the 23 decision roots of the Section 3.3 arity table. The middle column is the `N16` obligation: for each parameter, any value outside the listed set forces `false` (`0` for `redirect-step`, `zone-v4`, and `zone-v6`) whatever the other arguments are, and the gate generates one malformed-input obligation per parameter and root from this column. Each set is an OUTER bound: `N16` claims only that a value outside it forces the denial, not that every value inside is accepted. The right column lists the root's RELATIONAL clauses, which are part of the root and are proved, one named lemma per clause, by `N19` for the boolean roots and by `N9` for the `Int` root `redirect-step` (Section 3.4), not by `N16`. `MAX = 4503599627370495`; `LIFE` abbreviates the lifecycle sets `cap-active = 1`; `anc-alive = 1`; `cap-boot`, `live-boot`, `cap-owner`, `caller-dom`, `cap-gen`, `caller-gen`, `cap-net-ep`, `live-net-ep`, `cap-slot-ep`, `live-slot-ep` in `1..MAX`; `now-ms`, `lease-exp` in `0..MAX` and `LIFE-REL` the relations `cap-boot = live-boot`, `cap-owner = caller-dom`, `cap-gen = caller-gen`, `cap-net-ep = live-net-ep`, `cap-slot-ep = live-slot-ep`; lease rule `lease-exp = 0 or 1 <= now-ms <= lease-exp`.

- **`chain-alive`:**
  - **Per-parameter domains (`N16`):** `depth` in `0..8`; each `h_i` in `{0, 31}`
  - **Relational clauses:** `h_i = 31` iff `i < depth`
- **`zone-v4`:**
  - **Per-parameter domains (`N16`):** each octet in `0..255` (else result `0`)
  - **Relational clauses:** none: a total classifier
- **`zone-v6`:**
  - **Per-parameter domains (`N16`):** each hextet in `0..65535` (else result `0`)
  - **Relational clauses:** none: a total classifier
- **`prov-ok`:**
  - **Per-parameter domains (`N16`):** `dom-hwm` in `0..2`; `dom-fhwm` in `0..1`; `dom-sinks` in `0..63`; `req-sink` in `{8, 16}`
  - **Relational clauses:** `dom-hwm = 2 -> req-sink = 8`; `(dom-sinks & req-sink) = req-sink`
- **`zone-ok`:**
  - **Per-parameter domains (`N16`):** `zone` in `1..3`; `cap-zones` in `0..7`; `untrusted`, `lo-dev` in `{0, 1}`
  - **Relational clauses:** zone bit of `zone` in `cap-zones`; `zone = 1 -> lo-dev = 1 and untrusted = 0`; `zone = 2 -> untrusted = 0`
- **`cap-live-nq-p`:**
  - **Per-parameter domains (`N16`):** `LIFE`
  - **Relational clauses:** `LIFE-REL`
- **`cap-live-p`:**
  - **Per-parameter domains (`N16`):** `LIFE`; `quarantined = 0`
  - **Relational clauses:** `LIFE-REL`
- **`quota-admit`:**
  - **Per-parameter domains (`N16`):** `cur`, `delta`, `limit` in `0..MAX`
  - **Relational clauses:** `cur <= limit`; `delta <= limit - cur`
- **`chunk-admit`:**
  - **Per-parameter domains (`N16`):** `cur`, `limit` in `0..MAX`; `len` in `1..65536`
  - **Relational clauses:** `cur <= limit`; `len <= limit - cur`
- **`flow-pair-ok`:**
  - **Per-parameter domains (`N16`):** `fs-cap-kind = 2`; `fs-cap-flags` in `{3, 7}`; `fs-cid-pinned = 1`; `fs-req-sink = 16`; `net-req-sink = 16`; `req-scheme = 1`; `obj-size`, `max-req-bytes` in `0..MAX`; `flow-method` in `{1, 2}`; `path-match = 1`; `max-redirects = 0`
  - **Relational clauses:** `obj-size <= max-req-bytes`
- **`resolve`:**
  - **Per-parameter domains (`N16`):** `LIFE`; `quarantined = 0`; `dom-untrusted`, `host-ip`, `needs-query` in `{0, 1}`; `dom-hwm`, `dom-fhwm` in `0..4`; `dom-sinks` in `0..63`; `cap-kind = 0`; `cap-ops` in `{1, 2, 3}`; `req-op` in `{1, 2}`; `cap-flags` in `{0, 1, 4, 5}`; `cap-sinks` in `{8, 16, 24}`; `cap-schemes` in `1..63`; `cap-tls` in `0..3`; `req-scheme` in `{1, 2, 4, 8, 16, 32}`; `cap-pmin`, `cap-pmax`, `req-port` in `1..65535`; `host-match = 1`; `conn-room` in `1..MAX`
  - **Relational clauses:** `LIFE-REL`; `req-op` in `cap-ops`; untrusted `-> (cap-flags & 4) = 4, req-op = 1, cap-tls >= 1`; scheme class of `cap-schemes` matches `cap-tls`; `req-scheme` in `cap-schemes`; `cap-pmin <= req-port <= cap-pmax`; `host-ip = 1 -> cap-tls in {0, 3}`; `needs-query = 1 -> (cap-sinks & 16) = 16` and `prov-ok(dom-hwm, dom-fhwm, dom-sinks, 16)`
- **`dial`:**
  - **Per-parameter domains (`N16`):** as `resolve` without `needs-query`, but `dom-hwm` in `0..2` and `dom-fhwm` in `0..1` (provenance is always evaluated); plus `cap-zones` in `0..7`, `req-zone` in `1..3`, `lo-dev` in `{0, 1}`
  - **Relational clauses:** as `resolve` without the `needs-query` clause, plus `zone-ok(req-zone, cap-zones, dom-untrusted, lo-dev)`; `req-scheme >= 8 -> req-zone in {1, 2}`; untrusted `-> req-zone = 3`; zone sink of `req-zone` in `cap-sinks`; `prov-ok` for that sink
- **`flow` (its own 44 parameters):**
  - **Per-parameter domains (`N16`):** `LIFE`; `quarantined = 0`; `dom-untrusted = 0`; `dom-hwm`, `dom-fhwm` in `0..1`; `dom-sinks` in `0..63`; `cap-kind = 0`; `cap-ops` in `{2, 3}`; `cap-flags` in `{0, 1, 4, 5}`; `cap-sinks` in `{16, 24}`; `cap-zones` in `2..7`; `cap-schemes` in `{1, 3, 5, 7}`; `cap-tls` in `1..3`; `cap-pmin`, `cap-pmax`, `req-port` in `1..65535`; `req-scheme = 1`; `req-zone` in `{2, 3}`; `host-match = 1`; `host-ip`, `lo-dev` in `{0, 1}`; `conn-room` in `1..MAX`; `fs-cap-kind = 2`; `fs-cap-flags` in `{3, 7}`; `fs-cid-pinned = 1`; `fs-req-sink = 16`; `obj-size`, `max-req-bytes` in `0..MAX`; `flow-method` in `{1, 2}`; `path-match = 1`; `max-redirects = 0`
  - **Relational clauses:** `LIFE-REL`; `cap-pmin <= req-port <= cap-pmax`; `host-ip = 1 -> cap-tls = 3`; zone bit of `req-zone` in `cap-zones`; `(dom-sinks & 16) = 16`; `obj-size <= max-req-bytes`
- **`session`:**
  - **Per-parameter domains (`N16`):** `cap-tls` in `0..3`; `req-scheme` in `{1, 2, 4, 8, 16, 32}`; `kex-policy`, `chain-ok`, `san-ok`, `pin-ok`, `kex-hybrid`, `alpn-ok`, `resumed` in `{0, 1}`; `tls-ver` in `{0, 13}`
  - **Relational clauses:** `cap-tls = 0 -> req-scheme >= 8, tls-ver = 0, kex-policy = 0`; `cap-tls >= 1 -> req-scheme < 8, tls-ver = 13, resumed = 0, alpn-ok = 1, (kex-policy = 0 or kex-hybrid = 1)`; mode `1`: `chain-ok = san-ok = 1`; mode `2`: also `pin-ok = 1`; mode `3`: `pin-ok = 1`
- **`stream-live`:**
  - **Per-parameter domains (`N16`):** `anc-alive = 1`; `s-oneshot`, `slot-active` in `{0, 1}`; `s-slot-ep`, `live-slot-ep`, `s-boot`, `live-boot`, `s-owner`, `caller-dom`, `s-gen`, `caller-gen`, `s-net-ep`, `live-net-ep`, `s-ifc-ep`, `live-ifc-ep` in `1..MAX`; `ifc-up = 1`; `conn-open = 1`; `now-ms`, `s-lease` in `0..MAX`; `quarantined = 0`
  - **Relational clauses:** `s-oneshot = 1 or slot-active = 1`; the six equalities `s-x = live-x` (or `= caller-x`); lease rule over `s-lease`
- **`tx-chunk`:**
  - **Per-parameter domains (`N16`):** the `stream-live` domains; `dom-hwm` in `0..2`; `dom-fhwm` in `0..1`; `dom-sinks` in `0..63`; `s-sink` in `{8, 16}`; `bytes-sent`, `max-bytes` in `0..MAX`; `chunk-len` in `1..65536`
  - **Relational clauses:** the `stream-live` relations; `dom-hwm = 2 -> s-sink = 8`; `(dom-sinks & s-sink) = s-sink`; `bytes-sent <= max-bytes`; `chunk-len <= max-bytes - bytes-sent`
- **`rx-chunk`:**
  - **Per-parameter domains (`N16`):** the `stream-live` domains; `in-cls` in `0..3`; `in-sinks` in `0..63`; `bytes-recv`, `max-bytes` in `0..MAX`; `chunk-len` in `1..65536`
  - **Relational clauses:** the `stream-live` relations; `bytes-recv <= max-bytes`; `chunk-len <= max-bytes - bytes-recv`
- **`listen` (reserved):**
  - **Per-parameter domains (`N16`):** `LIFE`; `quarantined = 0`; `dom-untrusted = 0`; `cap-kind = 1`; `cap-ops` in `{4, 12}`; `req-op = 4`; `cap-flags = 0`; `cap-sinks` in `{8, 16, 24}`; `cap-zones` in `0..7`; `cap-schemes` in `{8, 16, 24, 32, 40, 48, 56}`; `cap-tls = 0`; `req-scheme` in `{8, 16, 32}`; `cap-pmin`, `cap-pmax`, `req-port` in `1..65535`; `bind-zone` in `{1, 2}`; `lo-dev` in `{0, 1}`; `listen-room` in `1..MAX`
  - **Relational clauses:** `LIFE-REL`; `req-scheme` in `cap-schemes`; `cap-pmin <= req-port <= cap-pmax`; zone bit of `bind-zone` in `cap-zones`; `bind-zone = 1 -> lo-dev = 1`; zone sink of `bind-zone` in `cap-sinks`
- **`accept` (reserved):**
  - **Per-parameter domains (`N16`):** `LIFE`; `quarantined = 0`; `dom-untrusted = 0`; `cap-kind = 1`; `cap-ops = 12`; `cap-flags = 0`; `lsn-open = 1`; `cap-sinks` in `{8, 16, 24}`; `cap-zones` in `0..7`; `peer-zone` in `{1, 2}`; `lo-dev` in `{0, 1}`; `conn-room` in `1..MAX`
  - **Relational clauses:** `LIFE-REL`; zone bit of `peer-zone` in `cap-zones`; `peer-zone = 1 -> lo-dev = 1`; zone sink of `peer-zone` in `cap-sinks`
- **`redirect-step`:**
  - **Per-parameter domains (`N16`):** `max-redirects` in `0..5`; `hop-count` in `0..4`; `cur-scheme = 1`; `next-scheme = 1`; `same-origin`, `safe-method`, `has-body` in `{0, 1}`; `status` in `{301, 302, 303, 307, 308}`
  - **Relational clauses:** `hop-count < max-redirects`; and only under `valid` (every domain condition plus `hop-count < max-redirects`, as in `N9`): result `1` iff `same-origin = 1`, `2` iff `same-origin = 0, safe-method = 1, has-body = 0`, else `0`; without `valid` the result is `0`
- **`derive`:**
  - **Per-parameter domains (`N16`):** `LIFE` over the parent fields (`p-active`, `p-boot`, ...), with `now-ms` in `1..MAX`; `quarantined = 0`; `target-untrusted` in `{0, 1}`; `target-net-ok = 1`; `target-slots` in `0..127`; `p-depth` in `0..7`; `p-kind = 0`; `p-ops`, `c-ops` in `{1, 2, 3}`; `p-sinks`, `c-sinks` in `{8, 16, 24}`; `p-zones` in `0..7`; `c-zones` in `1..7`; `p-schemes`, `c-schemes` in `1..63`; `p-tls` in `0..3`; `p-meta` in `{1, 3}`; `c-meta` in `0..3`; `p-flags` in `{0, 4}`; `c-flags` in `{0, 1, 4, 5}`; `p-pmin`, `p-pmax`, `c-pmin`, `c-pmax`, `p-conns`, `c-conns` in `1..65535`; `p-redir`, `c-redir` in `0..5`; `p-req`, `c-req`, `p-resp`, `c-resp`, `c-lease` in `0..MAX`; `host-narrow-ok = 1`; `c-host-exact` in `{0, 1}`
  - **Relational clauses:** `LIFE-REL` over the parent; child subsets of the parent for ops, meta, sinks, zones, and schemes; both scheme sets match `p-tls`'s class; sticky untrusted flag; the `ONESHOT` child shape (`c-meta = 0`, exact host, `c-ops = 1`, `c-schemes = 1`, `c-conns = 1`, `c-redir = 0`); `p-pmin <= c-pmin <= c-pmax <= p-pmax`; `c-conns <= p-conns`; `c-redir <= p-redir`; `c-req <= p-req`; `c-resp <= p-resp`; `p-lease > 0 -> 1 <= c-lease <= p-lease`; `c-lease > 0 -> now-ms <= c-lease`; the untrusted-target shape
- **`revoke`:**
  - **Per-parameter domains (`N16`):** `caller-dom`, `slot-owner` in `1..MAX`; `caller-live = 1`; `anc-revoker` in `{0, 1}`
  - **Relational clauses:** `caller-dom = slot-owner` or `anc-revoker = 1` or `caller-dom in {1, 2}`
- **`admin`:**
  - **Per-parameter domains (`N16`):** `LIFE`; `quarantined`, `reset-op` in `{0, 1}`; `dom-untrusted = 0`; `caller-dom` in `{1, 2}`; `cap-kind = 2`; `cap-ops = 16`; `req-op = 16`; `cap-flags = 0`
  - **Relational clauses:** `LIFE-REL`; `quarantined = 1 -> reset-op = 1`

### A.8 Witness Argument Tuples (`NW1..NW10`, `NW12..NW19`)

The witnesses are exactly these calls (live-lifecycle arguments `1`, `now_ms = 1000`); the comments give the required results, which native execution of the reference source reproduces. `dom 1048576` in `NW4` and `NW6` is an arbitrary untrusted principal used only as a scalar argument.

```lisp
(import os_net_access :as n)

;; dial with a live lifecycle: active, alive, boot 1, owner = caller, gen 1, net_ep 1, slot_ep 1, now 1000, lease 0, quarantined 0
(def dial ((owner i64) (untr i64) (hwm i64) (fhwm i64) (sinks i64) (kind i64) (ops i64) (flags i64) (csinks i64)
           (zones i64) (schemes i64) (tls i64) (pmin i64) (pmax i64) (op i64) (scheme i64) (port i64) (zone i64)
           (hm i64) (hip i64) (lo i64) (room i64)) -> bool
  (n/os-net-dial-allowed-core 1 1 1 1 owner owner 1 1 1 1 1 1 1000 0 0 untr hwm fhwm sinks kind ops flags csinks
                              zones schemes tls pmin pmax op scheme port zone hm hip lo room))

;; alien-pic flow with the certified grant row (dom 6, hwm 1, sinks_ceil 27)
(def flow ((zone i64) (hm i64) (fskind i64) (fsflags i64) (fssink i64) (size i64)) -> bool
  (n/os-net-flow-allowed-core 1 1 1 1 6 6 1 1 1 1 1 1 1000 0 0
                              0 1 0 27 0 2 0 16 4 1 1 443 443 1 443 zone hm 0 0 2
                              fskind fsflags 1 fssink size 16777216 1 1 0))

;; alien-browser (dom 5) derives for a target domain; the arguments select the child shape
(def derive ((tu i64) (tnet i64) (czones i64) (cflags i64) (cops i64) (cschemes i64) (cexact i64)
             (cconns i64) (credir i64)) -> bool
  (n/os-net-derive-allowed-core 1 1 1 1 5 5 1 1 1 1 1 1 1000 0 0
                                tu tnet 0 0 0 1 cops 16 16 4 czones 1 cschemes 1 3 0 0 cflags 443 443 443 443
                                16 cconns 5 credir 4194304 1048576 33554432 8388608 601000 1 cexact))

(def b2s ((b bool)) -> str (if b "T" "F"))

(def main () -> i64 !io
  (progn
    (print (cat "NW1 " (b2s (flow 3 1 2 3 16 4000000))))                                       ;; T
    (print (cat "NW2 " (b2s (dial 6 0 1 0 27 0 2 0 16 4 1 1 443 443 1 1 443 3 1 0 0 2))        ;; F request op
                " " (b2s (flow 3 0 2 3 16 4000000))                                           ;; F wrong host
                " " (b2s (flow 2 1 2 3 16 4000000))                                           ;; F LAN zone
                " " (b2s (flow 3 1 0 0 16 4000000))                                           ;; F not a picker cap
                " " (b2s (flow 3 1 2 3 16 16777217))))                                        ;; F max + 1
    (print (cat "NW3 " (b2s (dial 5 0 0 0 63 0 1 0 16 4 1 1 443 443 1 1 443 3 1 0 0 16))))    ;; T
    (print (cat "NW4 " (b2s (dial 1048576 1 0 0 63 0 1 4 16 4 1 1 443 443 1 1 443 3 1 0 0 4)) ;; T
                " " (b2s (dial 1048576 1 0 0 63 0 1 4 16 6 1 1 443 443 1 1 443 2 1 0 0 4))    ;; F LAN
                " " (b2s (dial 1048576 1 0 0 63 0 1 0 16 4 1 1 443 443 1 1 443 3 1 0 0 4))))  ;; F flag 4 missing
    (print (cat "NW18 " (b2s (dial 5 0 2 0 63 0 1 0 16 4 1 1 443 443 1 1 443 3 1 0 0 16))      ;; F hwm 2
                " " (b2s (dial 5 0 3 0 63 0 1 0 16 4 1 1 443 443 1 1 443 3 1 0 0 16))         ;; F hwm 3
                " " (b2s (dial 5 0 1 2 63 0 1 0 16 4 1 1 443 443 1 1 443 3 1 0 0 16))         ;; F fhwm 2
                " " (b2s (dial 5 0 1 0 47 0 1 0 16 4 1 1 443 443 1 1 443 3 1 0 0 16))))       ;; F ceiling lacks 16
    (print (cat "NW19 " (b2s (dial 5 0 0 0 63 0 1 0 16 4 1 1 443 443 1 1 443 3 1 1 0 16))      ;; F IP host in CA mode
                " " (b2s (dial 5 0 0 0 63 0 1 0 16 4 1 3 443 443 1 1 443 3 1 1 0 16))))       ;; T IP host in PIN mode
    (print (cat "NW5 " (str (n/os-net-redirect-step 0 5 1 1 1 302 0 0))                       ;; 1 same origin
                " " (str (n/os-net-redirect-step 0 5 1 1 0 302 1 0))                          ;; 2 cross-origin GET
                " " (str (n/os-net-redirect-step 0 5 1 1 0 302 0 0))                          ;; 0 cross-origin unsafe
                " " (str (n/os-net-redirect-step 0 5 1 1 0 307 1 1))                          ;; 0 cross-origin body
                " " (str (n/os-net-redirect-step 0 5 1 8 1 302 1 0))                          ;; 0 downgrade
                " " (str (n/os-net-redirect-step 5 5 1 1 1 302 1 0))                          ;; 0 hop limit
                " " (str (n/os-net-redirect-step 0 6 1 1 1 302 1 0))                          ;; 0 max > 5
                " " (str (n/os-net-redirect-step 0 5 1 1 1 200 1 0))                          ;; 0 not a redirect
                " " (str (n/os-net-redirect-step 0 5 1 1 1 307 0 1))))                        ;; 1 same-origin 307 body
    (print (cat "NW6 " (b2s (derive 1 1 4 4 1 1 1 4 3))                                       ;; T to an untrusted domain
                " " (b2s (derive 1 1 6 4 1 1 1 4 3))                                          ;; F zone widening
                " " (b2s (derive 0 0 4 0 1 1 1 4 3))                                          ;; F target-net-ok 0
                " " (b2s (derive 1 1 4 5 1 1 1 1 0))                                          ;; T ONESHOT exact child
                " " (b2s (derive 1 1 4 5 1 1 0 1 0))                                          ;; F ONESHOT wildcard child
                " " (b2s (derive 1 1 4 5 1 1 1 2 0))                                          ;; F ONESHOT child, 2 conns
                " " (b2s (derive 1 1 4 5 1 1 1 1 1))                                          ;; F ONESHOT child, redirects
                " " (b2s (n/os-net-derive-allowed-core 1 1 1 1 1048576 1048576 1 1 1 1 1 1 1000 601000 0 ;; F re-derive
                                 1 1 0 1 0 1 1 16 16 4 4 1 1 1 0 0 4 4 443 443 443 443
                                 4 4 3 3 1048576 1048576 8388608 8388608 601000 1 1))))
    (print (cat "NW7 " (b2s (n/os-net-listen-allowed-core 1 1 1 1 9 9 1 1 1 1 1 1 1000 0 0           ;; T LAN HTTP
                                 0 1 12 0 16 2 8 0 8080 8080 4 8 8080 2 0 1))
                " " (b2s (n/os-net-listen-allowed-core 1 1 1 1 9 9 1 1 1 1 1 1 1000 0 0          ;; F untrusted
                                 1 1 12 0 16 2 8 0 8080 8080 4 8 8080 2 0 1))
                " " (b2s (n/os-net-listen-allowed-core 1 1 1 1 9 9 1 1 1 1 1 1 1000 0 0          ;; F TLS listener
                                 0 1 12 0 16 2 1 1 8443 8443 4 1 8443 2 0 1))))
    (print (cat "NW8 " (b2s (n/os-net-tx-chunk-ok 1 0 1 1 1 1 1 6 6 1 1 1 1 1 1 1 1 1000 0 0 1 0 27 16 0 16384 16777216)) ;; T
                " " (b2s (n/os-net-tx-chunk-ok 1 0 1 1 1 1 1 6 6 1 1 1 1 1 1 1 1 1000 0 0 3 0 27 16 0 16384 16777216))     ;; F hwm 3
                " " (b2s (n/os-net-tx-chunk-ok 1 1 0 1 1 1 1 6 6 1 1 1 1 1 1 1 1 1000 0 0 1 0 27 16 0 16384 16777216))     ;; T burned ONESHOT
                " " (b2s (n/os-net-tx-chunk-ok 1 0 0 1 1 1 1 6 6 1 1 1 1 1 1 1 1 1000 0 0 1 0 27 16 0 16384 16777216))     ;; F burned durable
                " " (b2s (n/os-net-tx-chunk-ok 1 0 1 1 1 1 1 6 6 1 1 1 1 1 2 1 1 1000 0 0 1 0 27 16 0 16384 16777216))     ;; F ifc reset
                " " (b2s (n/os-net-tx-chunk-ok 1 0 1 1 1 1 1 6 6 1 1 1 1 1 1 1 1 1000 0 0 1 0 27 16 0 65537 16777216))))   ;; F chunk > 64 KiB
    (print (cat "NW9 " (b2s (n/os-net-quota-admit 99 1 100))                                    ;; T
                " " (b2s (n/os-net-quota-admit 100 1 100))                                    ;; F
                " " (b2s (n/os-net-quota-admit 0 4503599627370495 4503599627370495))          ;; T
                " " (b2s (n/os-net-quota-admit 1 4503599627370495 4503599627370495))))        ;; F
    (print (cat "NW10 " (b2s (n/os-net-chain-alive 8 31 31 31 31 31 31 31 31))                 ;; T
                " " (b2s (n/os-net-chain-alive 8 31 31 31 31 31 31 31 30))                    ;; F stale hop
                " " (b2s (n/os-net-chain-alive 2 31 31 31 0 0 0 0 0))                         ;; F non-canonical word
                " " (b2s (n/os-net-chain-alive 0 0 0 0 0 0 0 0 0))                            ;; T
                " " (b2s (n/os-net-chain-alive 9 31 31 31 31 31 31 31 31))))                  ;; F depth 9
    (print (cat "NW12 " (b2s (n/os-net-session-ok 1 1 0 13 1 1 0 0 1 0))                       ;; T CA
                " " (b2s (n/os-net-session-ok 1 1 0 13 1 1 0 0 1 1))                          ;; F resumed
                " " (b2s (n/os-net-session-ok 3 1 0 13 0 0 1 0 1 0))                          ;; T PIN
                " " (b2s (n/os-net-session-ok 3 1 0 13 1 1 0 0 1 0))                          ;; F PIN missing
                " " (b2s (n/os-net-session-ok 0 8 0 0 0 0 0 0 0 0))                           ;; T PLAIN
                " " (b2s (n/os-net-session-ok 1 1 0 12 1 1 0 0 1 0))                          ;; F TLS 1.2
                " " (b2s (n/os-net-session-ok 2 1 0 13 1 1 1 0 1 0))                          ;; T CA-PIN
                " " (b2s (n/os-net-session-ok 2 1 0 13 0 1 1 0 1 0))                          ;; F CA-PIN chain
                " " (b2s (n/os-net-session-ok 2 1 0 13 1 0 1 0 1 0))                          ;; F CA-PIN SAN
                " " (b2s (n/os-net-session-ok 2 1 0 13 1 1 0 0 1 0))                          ;; F CA-PIN pin
                " " (b2s (n/os-net-session-ok 1 1 1 13 1 1 0 0 1 0))                          ;; F hybrid required, absent
                " " (b2s (n/os-net-session-ok 1 1 1 13 1 1 0 1 1 0))))                        ;; T hybrid required, present
    (print (cat "NW17 " (b2s (n/os-net-resolve-allowed-core 1 1 1 1 5 5 1 1 1 1 1 1 1000 0 0         ;; F query at hwm 3
                                 0 3 0 63 0 1 0 16 1 1 443 443 1 1 443 1 0 1 16))
                " " (b2s (n/os-net-resolve-allowed-core 1 1 1 1 5 5 1 1 1 1 1 1 1000 0 0          ;; T host map, no query
                                 0 3 0 63 0 1 0 16 1 1 443 443 1 1 443 1 0 0 16))
                " " (b2s (n/os-net-resolve-allowed-core 1 1 1 1 5 5 1 1 1 1 1 1 1000 0 0          ;; T real query at hwm 1
                                 0 1 0 63 0 1 0 16 1 1 443 443 1 1 443 1 0 1 16))
                " " (b2s (n/os-net-resolve-allowed-core 1 1 1 1 5 5 1 1 1 1 1 1 1000 0 0          ;; F IP literal, CA mode
                                 0 1 0 63 0 1 0 16 1 1 443 443 1 1 443 1 1 0 16))
                " " (b2s (n/os-net-resolve-allowed-core 1 1 1 1 5 5 1 1 1 1 1 1 1000 0 0          ;; F hwm 99 (bounds)
                                 0 99 0 63 0 1 0 16 1 1 443 443 1 1 443 1 0 0 16))))
    (print (cat "NW13 " (b2s (n/os-net-rx-chunk-ok 1 0 1 1 1 1 1 6 6 1 1 1 1 1 1 1 1 1000 0 0 1 63 0 4096 65536)) ;; T
                " " (b2s (n/os-net-rx-chunk-ok 1 0 1 1 1 1 1 6 6 1 1 1 1 1 1 1 1 1000 0 0 4 63 0 4096 65536)))) ;; F in-cls 4
    (print (cat "NW14 " (b2s (n/os-net-admin-allowed-core 1 1 1 1 1 1 1 1 1 1 1 1 1000 0 0 0 2 16 0 16 0)) ;; T kernel
                " " (b2s (n/os-net-admin-allowed-core 1 1 1 1 1 1 1 1 1 1 1 1 1000 0 1 0 2 16 0 16 0))    ;; F quarantined
                " " (b2s (n/os-net-admin-allowed-core 1 1 1 1 1 1 1 1 1 1 1 1 1000 0 1 0 2 16 0 16 1))    ;; T reset
                " " (b2s (n/os-net-admin-allowed-core 1 1 1 1 5 5 1 1 1 1 1 1 1000 0 0 0 2 16 0 16 0))))  ;; F not supervisor
    (print (cat "NW15 " (b2s (n/os-net-revoke-allowed-core 5 1 5 0))                           ;; T owner
                " " (b2s (n/os-net-revoke-allowed-core 5 1 1048576 1))                        ;; T ancestor revoker
                " " (b2s (n/os-net-revoke-allowed-core 2 1 1048576 0))                        ;; T supervisor
                " " (b2s (n/os-net-revoke-allowed-core 6 1 1048576 0))))                      ;; F unrelated
    (print (cat "NW16 " (b2s (n/os-net-accept-allowed-core 1 1 1 1 9 9 1 1 1 1 1 1 1000 0 0 0 1 12 0 16 2 1 2 0 4)) ;; T
                " " (b2s (n/os-net-accept-allowed-core 1 1 1 1 9 9 1 1 1 1 1 1 1000 0 0 0 1 12 0 16 6 1 3 0 4))    ;; F public peer
                " " (b2s (n/os-net-accept-allowed-core 1 1 1 1 9 9 1 1 1 1 1 1 1000 0 0 0 1 12 0 16 2 0 2 0 4))))  ;; F listener closed
    0))
```
