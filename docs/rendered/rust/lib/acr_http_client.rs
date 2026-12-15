// [Alien pure view (rust) | 36 fns, 2 structs | 20 effectful]
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_http_client {
    // export: httpclientresp, format-http-request-wire, read-http-response-loop, read-http-response-cap, http-request-impl, tls-read-http-response-loop, tls-read-http-response-cap, https-fetch-pinned-impl, https-fetch-dial-impl, tls-connect-safe, http-ipv4-literal-p, http-authority-split, httprespex, make-httprespex, httprespex-p, httprespex-status, httprespex-version, httprespex-header-list, httprespex-head-bytes, httprespex-body, httprespex-keep-alive, httpreadex, make-httpreadex, httpreadex-p, httpreadex-tag, httpreadex-why, httpreadex-resp, httpreadex-rest, httpreadex-src, read-http-response-ex, tls-read-http-response-ex, httppoolidle, pool-expire-entries, pool-idle-count, pool-expire-idle, pool-exchange, pool-pop-live, pool-headers-safe-p

    use acr_net as net;

    use acr_tls as tls;

    use acr_http_parse::*;

    /// Parsed HTTP/1.1 client response record returned by plain TCP and TLS 1.3 client readers.
    pub type HttpClientResp = HashMap<Val, Val> /* record {:body: String, :headers: HashMap<String, AlienVal<(String, Vec<String>)>>, :reason: String, :status: i64, :version: String} */;

    /// Copies s[i..n) into sb omitting all ASCII whitespace and control bytes (<= 0x20 or 0x7F).
    // local
    // !unique: sb: !strbuf
    fn strip_wire_atom_loop(s: String, i: i64, n: i64, sb: Strbuf) -> String {
        if (i >= n) {
            strbuf_to_str(sb)
        } else {
            let c = al_at(s, i);
            if ((c <= 32) || (c == 127)) {
                strip_wire_atom_loop(s, al_wrap((i + 1)), n, sb)
            } else {
                strip_wire_atom_loop(s, al_wrap((i + 1)), n, strbuf_push_byte_bang(sb, c))
            }
        }
    }

    /// Sanitizes a request-line or Host authority atom against CRLF/CTL/space smuggling (zero-copy when already clean).
    // local
    fn sanitize_wire_atom(s: String) -> String {
        if al_truthy(&(wire_atom_p(s))) {
            s
        } else {
            strip_wire_atom_loop(s, 0, s.len(), strbuf_new(s.len()))
        }
    }

    /// Formats a validated HTTP/1.1 request wire message with sanitized request-line, headers, Host, Connection, and
    /// Content-Length. Suppresses Content-Length when Transfer-Encoding is already supplied.
    pub fn format_http_request_wire<K, U>(host: String, port: i64, method: String, req_path: String, headers: Option<HashMap<K, U>>, body: String, keep_alive: bool) -> String {
        let hdrs = (if mapp(headers) { headers } else { HashMap::new() });
        let req_body = (if stringp(body) { body } else { "" });
        let safe_method = sanitize_wire_atom(method);
        let safe_path = {
            let sp = sanitize_wire_atom(req_path);
            if (sp.len() > 0) {
                sp
            } else {
                "/"
            }
        };
        let safe_host = sanitize_wire_atom(host);
        let req_line = concat(safe_method, " ", safe_path, " HTTP/1.1\r\n");
        let ft = format_headers_tracked(hdrs, map_keys(hdrs), vec![req_line], None, None, None, None, true, None);
        let h1 = al_at(ft, 0);
        let has_cl = al_at(ft, 1);
        let has_conn = al_at(ft, 2);
        let has_te = al_at(ft, 3);
        let has_host = al_at(ft, 4);
        let host_hdr = if ((safe_host.len() > 0) &&
                (bytes_find_byte(safe_host, 0, 58) >= 0) &&
                (!(al_at(safe_host, 0) == 91))) {
            concat("[", safe_host, "]")
        } else {
            safe_host
        };
        let h2 = if al_truthy(&(has_host)) {
            h1
        } else {
            cons(concat("Host: ", host_hdr, ":", port.to_string(), "\r\n"), h1)
        };
        let h3 = if al_truthy(&(has_conn)) {
            h2
        } else {
            cons(
                (if al_truthy(&(keep_alive)) { "Connection: keep-alive\r\n" } else { "Connection: close\r\n" }),
                h2
            )
        };
        let h4 = if (al_truthy(&(has_cl)) ||
                al_truthy(&(has_te)) ||
                ((req_body.len() == 0) && ((safe_method == "GET") || (safe_method == "HEAD")))) {
            h3
        } else {
            cons(concat("Content-Length: ", req_body.len().to_string(), "\r\n"), h3)
        };
        let parts = (if (req_body.len() > 0) { cons(req_body, cons("\r\n", h4)) } else { cons("\r\n", h4) });
        bytes_concat(reverse(parts))
    }

    /// Validates response Transfer-Encoding and Content-Length framing headers per RFC 9110 Section 8.6
    /// and RFC 9112 Sections 6.1/6.3, including for bodyless responses (101, 204, 304, HEAD, CONNECT 2xx).
    // local
    fn resp_framing_ok_p(status: i64, upgrade: bool, has_te: bool, te: String, has_cl: bool, cl: i64) -> bool {
        if ((al_truthy(&(upgrade)) || (status == 204)) && (al_truthy(&(has_te)) || al_truthy(&(has_cl)))) {
            None
        } else if (al_truthy(&(has_te)) && al_truthy(&(has_cl))) {
            None
        } else if (al_truthy(&(has_te)) && (!(http_ascii_lower(http_trim_ows(te)) == "chunked"))) {
            None
        } else if (al_truthy(&(has_cl)) && (cl < 0)) {
            None
        } else {
            true
        }
    }

    /// read-http-response-cap with the default 16 MiB response body bound.
    // !caps: !io
    pub fn read_http_response_loop(fd: i64, buf: String, method: String, timeout_ms: i64, rem_1xx: i64) -> (Option<HttpClientResp>, bool) {
        read_http_response_cap(fd, buf, method, timeout_ms, rem_1xx, 16777216)
    }

    /// Reads and parses an HTTP/1.1 response from connected socket fd, skipping bounded 1xx interim
    /// responses (other than 101 Switching Protocols) per RFC 9110/9112 before parsing the final response;
    /// a body (declared or read) over max-body fails the read.
    // !caps: !io
    pub fn read_http_response_cap(fd: i64, buf: String, method: String, timeout_ms: i64, rem_1xx: i64, max_body: i64) -> (Option<HttpClientResp>, bool) {
        let hr = read_header_block(fd, buf, 65536, timeout_ms, 0);
        if (!(al_eq(al_at(hr, 0), sym("ok")))) {
            cons(None, None)
        } else {
            let hdr_block = al_at(hr, 1);
            let rest0 = al_at(hr, 2);
            let hblen = hdr_block.len();
            let first_crlf = string_find(hdr_block, "\r\n", 0);
            let sline = if (first_crlf >= 0) {
                (&hdr_block[0..first_crlf] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                hdr_block
            };
            let hdr_start = (if (first_crlf >= 0) { al_wrap((first_crlf + 2)) } else { hblen });
            let sl = if al_truthy(&(http_head_framing_ok_p(hdr_block))) {
                parse_status_line(sline)
            } else {
                vec![sym("err"), "invalid header framing", 0, ""]
            };
            if (!(al_eq(al_at(sl, 0), sym("ok")))) {
                cons(None, None)
            } else {
                let version = al_at(sl, 1);
                let status = al_at(sl, 2);
                let reason = al_at(sl, 3);
                let headers0 = http_parse_headers(hdr_block, hdr_start, hblen);
                let headers = (if headers0.is_none() { HashMap::new() } else { headers0 });
                let has_te = headers.contains_key("transfer-encoding");
                let te0 = (if al_truthy(&(has_te)) { headers.get("transfer-encoding") } else { "" });
                let te = (if stringp(te0) { te0 } else { "" });
                let has_cl = headers.contains_key("content-length");
                let cl0 = (if al_truthy(&(has_cl)) { headers.get("content-length") } else { "" });
                let cl = (if (al_truthy(&(has_cl)) && stringp(cl0)) { http_parse_nonneg_int(cl0) } else { -1 });
                let is_interim = ((status >= 100) && ((status < 200) && (!(status == 101))));
                let upgrade = ((status == 101) || ((method == "CONNECT") && ((status >= 200) && (status < 300))));
                let no_body = if al_truthy(&(upgrade)) {
                    upgrade
                } else {
                    ((method == "HEAD") || ((status == 204) || (status == 304)))
                };
                if headers0.is_none() {
                    cons(None, None)
                } else if al_truthy(&(is_interim)) {
                    if (al_truthy(&(has_te)) || al_truthy(&(has_cl)) || (rem_1xx <= 0)) {
                        cons(None, None)
                    } else {
                        read_http_response_cap(fd, rest0, method, timeout_ms, al_wrap((rem_1xx - 1)), max_body)
                    }
                } else if (!(al_truthy(&(resp_framing_ok_p(status, upgrade, has_te, te, has_cl, cl))))) {
                    cons(None, None)
                } else if al_truthy(&(no_body)) {
                    cons(
                        HashMap::from([
                            (sym(":status"), status),
                            (sym(":reason"), reason),
                            (sym(":version"), version),
                            (sym(":headers"), headers),
                            (sym(":body"), "")
                        ]),
                        None
                    )
                } else {
                    let br = (if al_truthy(&(has_te)) { http_read_chunked(fd, rest0, max_body, timeout_ms) } else { (if al_truthy(&(has_cl)) { if (cl <= max_body) {
                        http_read_exact_body(fd, rest0, cl, timeout_ms)
                    } else {
                        vec![sym("err"), "invalid content length", ""]
                    } } else { (if (rest0.len() > 0) { read_until_eof_loop(fd, max_body, timeout_ms, rest0.len(), vec![rest0]) } else { read_until_eof_loop(fd, max_body, timeout_ms, 0, None) }) }) });
                    if (!(al_eq(al_at(br, 0), sym("ok")))) {
                        cons(None, None)
                    } else {
                        cons(
                            HashMap::from([
                                (sym(":status"), status),
                                (sym(":reason"), reason),
                                (sym(":version"), version),
                                (sym(":headers"), headers),
                                (sym(":body"), al_at(br, 1))
                            ]),
                            if al_truthy(&((if al_truthy(&(has_te)) { has_te } else { has_cl }))) {
                                if ((al_at(br, 2)).len() == 0) {
                                    if (!(al_truthy(&(has_te)) && (version == "HTTP/1.0"))) {
                                        http_should_keep_alive_p(version, headers)
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        )
                    }
                }
            }
        }
    }

    /// Reads and parses an HTTP/1.1 response from connected socket fd, returning response record or nil.
    // local
    // !caps: !io
    fn read_http_response(fd: i64, method: String, timeout_ms: i64) -> Option<HttpClientResp> {
        head(read_http_response_loop(fd, "", method, timeout_ms, 16))
    }

    /// Validates the request target and performs the request for acr-http-request, returning the response or nil.
    // !caps: !io
    pub fn http_request_impl<K, U>(host: String, port: i64, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, timeout_ms: i64) -> Option<HttpClientResp> {
        let req_path = (if (stringp(path) && (path.len() > 0)) { path } else { "/" });
        if (!(stringp(method) &&
            al_truthy(&(http_token_range_p(method, 0, method.len()))) &&
            al_truthy(&(wire_atom_p(req_path))) &&
            al_truthy(&(wire_atom_p(host))))) {
            None
        } else {
            acr_http_send_request(host, port, method, req_path, headers, body, timeout_ms)
        }
    }

    /// Connects, writes one validated HTTP/1.1 request, and reads the response for acr-http-request.
    // local
    // !caps: !io
    fn acr_http_send_request<K, U>(host: String, port: i64, method: String, req_path: String, headers: Option<HashMap<K, U>>, body: String, timeout_ms: i64) -> Option<HttpClientResp> {
        let fd = net::acr_tcp_connect_opt(host, port, timeout_ms);
        if fd.is_none() {
            None
        } else {
            let wire = format_http_request_wire(host, port, method, req_path, headers, body, None);
            let nw = net::acr_tcp_write_opt(fd, wire, timeout_ms);
            if (nw.is_none() || (!(nw == wire.len()))) {
                net::acr_tcp_close(fd);
                None
            } else {
                let resp = read_http_response(fd, method, timeout_ms);
                net::acr_tcp_close(fd);
                resp
            }
        }
    }

    /// tls-read-http-response-cap with the default 16 MiB response body bound.
    // !caps: !io
    pub fn tls_read_http_response_loop(conn: tls::Tlsconnection, buf: String, method: String, timeout_ms: i64, rem_1xx: i64) -> (Symbol, Option<HttpClientResp>, String, tls::Tlsconnection) {
        tls_read_http_response_cap(conn, buf, method, timeout_ms, rem_1xx, 16777216)
    }

    /// Reads and parses an HTTP/1.1 response over TLS 1.3, skipping bounded 1xx interim responses
    /// (other than 101 Switching Protocols) per RFC 9110/9112; a body over max-body fails the read.
    /// Returns #('ok resp next-buf conn1) or #('err nil "" conn1).
    // !caps: !io
    pub fn tls_read_http_response_cap(conn: tls::Tlsconnection, buf: String, method: String, timeout_ms: i64, rem_1xx: i64, max_body: i64) -> (Symbol, Option<HttpClientResp>, String, tls::Tlsconnection) {
        let __xar_m = tls_read_header_block(conn, buf, 65536, timeout_ms, 0);
        if false {
            vec![sym("err"), None, "", c1]
        } else if false {
            let hblen = hdr_block.len();
            let first_crlf = string_find(hdr_block, "\r\n", 0);
            let sline = if (first_crlf >= 0) {
                (&hdr_block[0..first_crlf] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                hdr_block
            };
            let hdr_start = (if (first_crlf >= 0) { al_wrap((first_crlf + 2)) } else { hblen });
            let sl = if al_truthy(&(http_head_framing_ok_p(hdr_block))) {
                parse_status_line(sline)
            } else {
                vec![sym("err"), "invalid header framing", 0, ""]
            };
            if (!(al_eq(al_at(sl, 0), sym("ok")))) {
                vec![sym("err"), None, "", c1]
            } else {
                let version = al_at(sl, 1);
                let status = al_at(sl, 2);
                let reason = al_at(sl, 3);
                let headers0 = http_parse_headers(hdr_block, hdr_start, hblen);
                let headers = (if headers0.is_none() { HashMap::new() } else { headers0 });
                let has_te = headers.contains_key("transfer-encoding");
                let te0 = (if al_truthy(&(has_te)) { headers.get("transfer-encoding") } else { "" });
                let te = (if stringp(te0) { te0 } else { "" });
                let has_cl = headers.contains_key("content-length");
                let cl0 = (if al_truthy(&(has_cl)) { headers.get("content-length") } else { "" });
                let cl = (if (al_truthy(&(has_cl)) && stringp(cl0)) { http_parse_nonneg_int(cl0) } else { -1 });
                let is_interim = ((status >= 100) && ((status < 200) && (!(status == 101))));
                let upgrade = ((status == 101) || ((method == "CONNECT") && ((status >= 200) && (status < 300))));
                let no_body = if al_truthy(&(upgrade)) {
                    upgrade
                } else {
                    ((method == "HEAD") || ((status == 204) || (status == 304)))
                };
                if headers0.is_none() {
                    vec![sym("err"), None, "", c1]
                } else if al_truthy(&(is_interim)) {
                    if (al_truthy(&(has_te)) || al_truthy(&(has_cl)) || (rem_1xx <= 0)) {
                        vec![sym("err"), None, "", c1]
                    } else {
                        tls_read_http_response_cap(c1, rest0, method, timeout_ms, al_wrap((rem_1xx - 1)), max_body)
                    }
                } else if (!(al_truthy(&(resp_framing_ok_p(status, upgrade, has_te, te, has_cl, cl))))) {
                    vec![sym("err"), None, "", c1]
                } else if al_truthy(&(no_body)) {
                    vec![
                        sym("ok"),
                        HashMap::from([
                            (sym(":status"), status),
                            (sym(":reason"), reason),
                            (sym(":version"), version),
                            (sym(":headers"), headers),
                            (sym(":body"), "")
                        ]),
                        rest0,
                        c1
                    ]
                } else if al_truthy(&(has_te)) {
                    let __xar_m_2 = tls_read_chunked_loop(c1, rest0, max_body, timeout_ms, 0, None);
                    if false {
                        vec![sym("err"), None, "", c2]
                    } else if false {
                        vec![sym("err"), None, "", c2]
                    } else if false {
                        vec![
                            sym("ok"),
                            HashMap::from([
                                (sym(":status"), status),
                                (sym(":reason"), reason),
                                (sym(":version"), version),
                                (sym(":headers"), headers),
                                (sym(":body"), body)
                            ]),
                            rest1,
                            c2
                        ]
                    } else {
                        None
                    }
                } else if al_truthy(&(has_cl)) {
                    if (cl > max_body) {
                        vec![sym("err"), None, "", c1]
                    } else {
                        let __xar_m_2 = tls_read_exact_body(c1, rest0, cl, timeout_ms);
                        if false {
                            vec![sym("err"), None, "", c2]
                        } else if false {
                            vec![sym("err"), None, "", c2]
                        } else if false {
                            vec![
                                sym("ok"),
                                HashMap::from([
                                    (sym(":status"), status),
                                    (sym(":reason"), reason),
                                    (sym(":version"), version),
                                    (sym(":headers"), headers),
                                    (sym(":body"), body)
                                ]),
                                rest1,
                                c2
                            ]
                        } else {
                            None
                        }
                    }
                } else {
                    let br = if (rest0.len() > 0) {
                        tls_read_until_eof_loop(c1, max_body, timeout_ms, rest0.len(), vec![rest0])
                    } else {
                        tls_read_until_eof_loop(c1, max_body, timeout_ms, 0, None)
                    };
                    let __xar_m_2 = br;
                    if false {
                        vec![sym("err"), None, "", c2]
                    } else if false {
                        vec![sym("err"), None, "", c2]
                    } else if false {
                        vec![
                            sym("ok"),
                            HashMap::from([
                                (sym(":status"), status),
                                (sym(":reason"), reason),
                                (sym(":version"), version),
                                (sym(":headers"), headers),
                                (sym(":body"), body)
                            ]),
                            rest1,
                            c2
                        ]
                    } else {
                        None
                    }
                }
            }
        } else {
            None
        }
    }

    /// Decimal value of s[i, hi), or -1 when any byte is not an ASCII digit.
    // local
    fn dec_val(s: String, i: i64, hi: i64, acc: i64) -> i64 {
        if (i >= hi) {
            acc
        } else if ((al_at(s, i) < 48) || (al_at(s, i) > 57)) {
            -1
        } else {
            dec_val(s, al_wrap((i + 1)), hi, al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))))
        }
    }

    /// True when s[lo, hi) is a canonical decimal (1-5 digits, no leading zero) within [min-v, max-v].
    // local
    fn dec_ok_p(s: String, lo: i64, hi: i64, min_v: i64, max_v: i64) -> bool {
        let n = al_wrap((hi - lo));
        if (n > 0) {
            if (n <= 5) {
                if ((n == 1) || (!(al_at(s, lo) == 48))) {
                    {
                        let v = dec_val(s, lo, hi, 0);
                        ((v >= min_v) && (v <= max_v))
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// True when ip[i..] completes a canonical IPv4 dotted quad.
    // local
    fn ipv4_octets_p(ip: String, i: i64, n: i64, parts: i64) -> bool {
        let d = bytes_find_byte(ip, i, 46);
        let e = (if (d < 0) { n } else { d });
        if (!(al_truthy(&(dec_ok_p(ip, i, e, 0, 255))))) {
            None
        } else if (d < 0) {
            (parts == 3)
        } else {
            (if (parts < 3) { ipv4_octets_p(ip, al_wrap((d + 1)), n, al_wrap((parts + 1))) } else { None })
        }
    }

    /// True when ip is a canonical IPv4 dotted quad (no leading zeros), the only literal ACR TCP and TLS dial verbatim.
    pub fn http_ipv4_literal_p(ip: String) -> bool {
        (if (ip.len() <= 15) { ipv4_octets_p(ip, 0, ip.len(), 0) } else { None })
    }

    /// True when every byte of s[i, hi) is an ASCII letter, digit, '.', '-', or '_' (reg-name host byte).
    // local
    fn host_chars_p(s: String, i: i64, hi: i64) -> bool {
        if (i >= hi) {
            true
        } else {
            let c = al_at(s, i);
            if (((c >= 48) && (c <= 57)) ||
                    ((c >= 97) && (c <= 122)) ||
                    ((c >= 65) && (c <= 90)) ||
                    (c == 46) ||
                    (c == 45) ||
                    (c == 95)) {
                host_chars_p(s, al_wrap((i + 1)), hi)
            } else {
                None
            }
        }
    }

    /// Split a "host[:port]" or "[v6][:port]" authority into (host . port) with brackets stripped and port 0 when
    /// absent; host is "" when the authority is invalid (CTL, space, userinfo, path, bad IPv6/port, or over 262 bytes).
    pub fn http_authority_split(a: String) -> (String, i64) {
        let n = a.len();
        if ((n == 0) || (n > 262)) {
            cons("", 0)
        } else if (al_at(a, 0) == 91) {
            let rb = bytes_find_byte(a, 0, 93);
            let lit = if (rb > 1) {
                (&a[0..al_wrap((rb + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                ""
            };
            if (!((rb > 1) &&
                (bytes_find_byte(lit, 1, 58) >= 0) &&
                al_truthy(&(tls::acr_tls_hostname_match(lit, vec![lit], "", true))))) {
                cons("", 0)
            } else if (al_wrap((rb + 1)) == n) {
                cons((&a[1..rb] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0)
            } else if ((al_at(a, al_wrap((rb + 1))) == 58) &&
                al_truthy(&(dec_ok_p(a, al_wrap((rb + 2)), n, 1, 65535)))) {
                cons(
                    (&a[1..rb] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    dec_val(a, al_wrap((rb + 2)), n, 0)
                )
            } else {
                cons("", 0)
            }
        } else {
            let c = bytes_find_byte(a, 0, 58);
            if (c < 0) {
                cons((if al_truthy(&(host_chars_p(a, 0, n))) { a } else { "" }), 0)
            } else if ((c > 0) &&
                al_truthy(&(host_chars_p(a, 0, c))) &&
                al_truthy(&(dec_ok_p(a, al_wrap((c + 1)), n, 1, 65535)))) {
                cons(
                    (&a[0..c] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    dec_val(a, al_wrap((c + 1)), n, 0)
                )
            } else {
                cons("", 0)
            }
        }
    }

    /// Write one request on an established TLS connection, read the response and close the connection.
    // local
    // !caps: !io
    fn tls_exchange_once<K, U>(conn: tls::Tlsconnection, host: String, port: i64, method: String, req_path: String, headers: Option<HashMap<K, U>>, body: String, timeout_ms: i64) -> Option<HttpClientResp> {
        let wire = format_http_request_wire(host, port, method, req_path, headers, body, None);
        let c2 = tls::acr_tls_write(conn, wire);
        if c2.is_none() {
            None
        } else {
            let rr = tls_read_http_response_loop(c2, "", method, timeout_ms, 16);
            tls::acr_tls_close(al_at(rr, 3));
            if al_eq(al_at(rr, 0), sym("ok")) {
                al_at(rr, 1)
            } else {
                None
            }
        }
    }

    /// True when method and request target are valid for one HTTP/1.1 request line.
    // local
    fn request_target_ok_p(method: String, req_path: String) -> bool {
        if stringp(method) {
            if al_truthy(&(http_token_range_p(method, 0, method.len()))) {
                wire_atom_p(req_path)
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Internal implementation of acr-https-fetch-pinned returning (? HttpClientResp).
    // !caps: (!io !fs-ro)
    pub fn https_fetch_pinned_impl<K, U>(host: String, port: i64, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, expected_pub: String, timeout_ms: i64) -> Option<HttpClientResp> {
        let req_path = (if (stringp(path) && (path.len() > 0)) { path } else { "/" });
        if (!(al_truthy(&(request_target_ok_p(method, req_path))) &&
            al_truthy(&(wire_atom_p(host))) &&
            (expected_pub.len() == 32))) {
            None
        } else {
            let conn = tls::acr_tls_connect_pinned(host, port, expected_pub, timeout_ms);
            if conn.is_none() {
                None
            } else {
                tls_exchange_once(conn, host, port, method, req_path, headers, body, timeout_ms)
            }
        }
    }

    /// Fail-closed acr-tls-connect-opts: a CA or client identity load that throws (non-PEM string read as a path,
    /// NUL byte, missing or unreadable file) yields nil before any socket is opened instead of unwinding the caller.
    // !caps: (!io !fs-ro !try)
    pub fn tls_connect_safe(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>) -> Option<tls::Tlsconnection> {
        let r = xa_try(
            (|| -> Option<tls::Tlsconnection> {
                tls::acr_tls_connect_opts(host, port, sni, opts)
            })
        );
        if (vecp(r) && al_eq(al_at(r, 0), sym("ok"))) {
            al_at(r, 1)
        } else {
            None
        }
    }

    /// One-shot DNS-rebind-safe HTTPS: dials the canonical IPv4 dial-ip verbatim while sending the non-empty DNS name
    /// sni as TLS server name (and as the default Host). tls-opts are acr-tls-connect-opts options that must carry a
    /// 32-byte 'pin or a 'ca-pem (checked against sni) and never 'insecure-skip-verify; returns nil (never throws) on
    /// bad input before connecting, on an unloadable 'ca-pem or client identity, or on any TLS/HTTP failure.
    // !caps: (!io !fs-ro !try)
    pub fn https_fetch_dial_impl<K, U>(dial_ip: String, port: i64, sni: String, method: String, path: String, headers: Option<HashMap<K, U>>, body: String, tls_opts: HashMap<Symbol, String>, timeout_ms: i64) -> Option<HttpClientResp> {
        let req_path = (if (stringp(path) && (path.len() > 0)) { path } else { "/" });
        let pin = al_map_get_or(tls_opts, sym("pin"), "");
        if (!(al_truthy(&(request_target_ok_p(method, req_path))) &&
            al_truthy(&(http_ipv4_literal_p(dial_ip))) &&
            (port > 0) &&
            (port <= 65535) &&
            (sni.len() > 0) &&
            (http_authority_split(sni) == cons(sni, 0)) &&
            (al_map_get_or(tls_opts, sym("insecure-skip-verify"), "false") == "false") &&
            ((pin.len() == 32) || ((pin == "") && ((al_map_get_or(tls_opts, sym("ca-pem"), "")).len() > 0))))) {
            None
        } else {
            let conn = tls_connect_safe(dial_ip, port, sni, map_put(tls_opts, sym("timeout-ms"), timeout_ms.to_string()));
            if conn.is_none() {
                None
            } else {
                tls_exchange_once(conn, sni, port, method, req_path, headers, body, timeout_ms)
            }
        }
    }

    /// Typed final response: status, version, raw header lines (name . value) in wire order, the final head's raw byte
    /// count, the body, and whether the connection may be pooled (RFC 9112 framing, no bytes past the body).
    pub struct HttpRespEx {
        pub status: i64,
        pub version: String,
        pub header_list: Vec<(String, String)>,
        pub head_bytes: i64,
        pub body: String,
        pub keep_alive: bool,
    }

    pub fn make_httprespex(status: i64, version: String, header_list: Vec<(String, String)>, head_bytes: i64, body: String, keep_alive: bool) -> HttpRespEx {
        HttpRespEx { status, version, header_list, head_bytes, body, keep_alive }
    }

    /// Outcome of an -ex read: tag 'ok (resp set), 'timeout, 'head-too-large, 'body-too-large, 'protocol, 'closed (clean
    /// EOF before any response byte), 'reset0 (a read failure before any byte) or 'reset; a detail, the rest and the source.
    pub struct HttpReadEx {
        pub tag: Symbol,
        pub why: String,
        pub resp: Option<HttpRespEx>,
        pub rest: String,
        pub src: Dlsrc,
    }

    pub fn make_httpreadex(tag: Symbol, why: String, resp: Option<HttpRespEx>, rest: String, src: Dlsrc) -> HttpReadEx {
        HttpReadEx { tag, why, resp, rest, src }
    }

    /// HttpReadEx of a failed -dl read: 'too-large becomes big, a clean EOF or read failure before any byte of the first
    /// head becomes 'closed / 'reset0. EOF or transport failure after any response bytes is 'reset.
    // local
    fn ex_fail(r: Dlres, first: bool, big: Symbol) -> HttpReadEx {
        let tg = dlres_tag(r);
        make_httpreadex(
            (if al_eq(tg, sym("timeout")) { sym("timeout") } else { (if al_eq(tg, sym("too-large")) { big } else { (if (al_truthy(&(first)) && al_eq(tg, sym("eof"))) { sym("closed") } else { (if (al_truthy(&(first)) && al_eq(tg, sym("err"))) { sym("reset0") } else { (if (al_eq(tg, sym("err")) ||
                al_eq(tg, sym("err-partial")) ||
                al_eq(tg, sym("eof")) ||
                al_eq(tg, sym("eof-partial"))) { sym("reset") } else { sym("protocol") }) }) }) }) }),
            dlres_data(r),
            None,
            "",
            dlres_src(r)
        )
    }

    /// Raw (name . OWS-trimmed value) header lines of the validated head blk[i, n) in wire order.
    // local
    fn raw_header_list(blk: String, i: i64, n: i64, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if (i >= n) {
            reverse(acc)
        } else {
            let e0 = string_find(blk, "\r\n", i);
            let e = (if ((e0 < 0) || (e0 > n)) { n } else { e0 });
            let c = bytes_find_byte(blk, i, 58);
            raw_header_list(blk, al_wrap((e + 2)), n, if ((c < 0) || (c > e)) {
                acc
            } else {
                cons(
                    cons(
                        (&blk[i..c] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        http_trim_ows((&blk[al_wrap((c + 1))..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                    ),
                    acc
                )
            })
        }
    }

    /// One HTTP/1.1 response from s (buf already buffered) before the absolute monotonic deadline dl: the raw bytes of every
    /// interim 1xx head (at most 8; 101 is 'protocol "switching-protocols") and of the final head count against one
    /// cumulative max-head cap, enforced before any body byte is parsed or read; the body is capped at max-body.
    // !caps: !io
    pub fn read_http_response_ex(s: Dlsrc, buf: String, method: String, dl: i64, max_head: i64, max_body: i64) -> HttpReadEx {
        resp_ex_loop(s, buf, method, dl, max_head, max_body, 0, 0)
    }

    /// read-http-response-ex over a TLS 1.3 connection (the result's source carries the latest connection).
    // !caps: !io
    pub fn tls_read_http_response_ex(conn: tls::Tlsconnection, buf: String, method: String, dl: i64, max_head: i64, max_body: i64) -> HttpReadEx {
        read_http_response_ex(dltls(conn), buf, method, dl, max_head, max_body)
    }

    /// Head loop of read-http-response-ex: used raw head bytes so far and n interim heads consumed.
    // local
    // !caps: !io
    fn resp_ex_loop(s: Dlsrc, buf: String, method: String, dl: i64, max_head: i64, max_body: i64, used: i64, n: i64) -> HttpReadEx {
        let hr = if (al_wrap((max_head - used)) < 4) {
            make_dlres(sym("too-large"), "head too large", "", s)
        } else {
            read_header_range_dl(s, buf, "\r\n\r\n", al_wrap((al_wrap((max_head - used)) - 4)), dl)
        };
        if (!(al_eq(dlres_tag(hr), sym("ok")))) {
            ex_fail(hr, (used == 0), sym("head-too-large"))
        } else {
            let blk = dlres_data(hr);
            let s1 = dlres_src(hr);
            let fc0 = string_find(blk, "\r\n", 0);
            let fc = (if (fc0 < 0) { blk.len() } else { fc0 });
            let hs = (if (fc0 < 0) { blk.len() } else { al_wrap((fc0 + 2)) });
            let sl = if al_truthy(&(http_head_framing_ok_p(blk))) {
                parse_status_line((&blk[0..fc] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            } else {
                vec![sym("err"), "invalid header framing", 0, ""]
            };
            let hm = http_parse_headers(blk, hs, blk.len());
            let st = al_at(sl, 2);
            if ((!(al_eq(al_at(sl, 0), sym("ok")))) || hm.is_none()) {
                make_httpreadex(sym("protocol"), "malformed response head", None, "", s1)
            } else if (st == 101) {
                make_httpreadex(sym("protocol"), "switching-protocols", None, "", s1)
            } else if ((st >= 100) && (st < 200)) {
                if (hm.contains_key("transfer-encoding") || hm.contains_key("content-length")) {
                    make_httpreadex(sym("protocol"), "framing header in interim response", None, "", s1)
                } else if (n >= 8) {
                    make_httpreadex(sym("head-too-large"), "too many interim heads", None, "", s1)
                } else {
                    resp_ex_loop(s1, dlres_rest(hr), method, dl, max_head, max_body, al_wrap((used + al_wrap((blk.len() + 4)))), al_wrap((n + 1)))
                }
            } else {
                resp_ex_body(s1, dlres_rest(hr), method, dl, max_body, al_at(sl, 1), st, hm, raw_header_list(blk, hs, blk.len(), None), al_wrap((blk.len() + 4)))
            }
        }
    }

    /// Body of a final response (RFC 9112 framing: HEAD, 204 and 304 have none; Transfer-Encoding with Content-Length,
    /// a non-chunked coding or a bad length is 'protocol; a declared length over max-body fails before any body read).
    // local
    // !caps: !io
    fn resp_ex_body(s: Dlsrc, rest: String, method: String, dl: i64, max_body: i64, ver: String, status: i64, hm: Httpheaders, hl: Vec<(String, String)>, hb: i64) -> HttpReadEx {
        let has_te = hm.contains_key("transfer-encoding");
        let has_cl = hm.contains_key("content-length");
        let te0 = (if al_truthy(&(has_te)) { hm.get("transfer-encoding") } else { "" });
        let te = (if stringp(te0) { te0 } else { "" });
        let cl0 = (if al_truthy(&(has_cl)) { hm.get("content-length") } else { "" });
        let cl = (if stringp(cl0) { http_parse_nonneg_int(cl0) } else { -1 });
        let connect_2xx = ((method == "CONNECT") && ((status >= 200) && (status < 300)));
        let no_body = if (method == "HEAD") {
            true
        } else {
            (if (status == 204) { true } else { (if (status == 304) { true } else { connect_2xx }) })
        };
        let br = (if ((status == 204) && (al_truthy(&(has_te)) || al_truthy(&(has_cl)))) { make_dlres(sym("bad"), "framing header in 204 response", "", s) } else { (if (al_truthy(&(connect_2xx)) && (al_truthy(&(has_te)) || al_truthy(&(has_cl)))) { make_dlres(sym("bad"), "framing header in CONNECT 2xx response", "", s) } else { (if (al_truthy(&(has_te)) && al_truthy(&(has_cl))) { make_dlres(sym("bad"), "transfer-encoding with content-length", "", s) } else { (if (al_truthy(&(has_te)) && (!(http_ascii_lower(http_trim_ows(te)) == "chunked"))) { make_dlres(sym("bad"), "unsupported transfer encoding", "", s) } else { (if (al_truthy(&(has_cl)) && (cl < 0)) { make_dlres(sym("bad"), "invalid content length", "", s) } else { (if al_truthy(&(no_body)) { make_dlres(sym("ok"), "", rest, s) } else { (if al_truthy(&(has_te)) { read_chunked_loop_dl(s, rest, max_body, dl, 0, None) } else { (if (al_truthy(&(has_cl)) && (cl > max_body)) { make_dlres(sym("too-large"), "body too large", "", s) } else { (if al_truthy(&(has_cl)) { read_exact_loop_dl(s, rest, cl, dl) } else { read_until_eof_dl(s, (if (rest == "") { None } else { vec![rest] }), rest.len(), max_body, dl) }) }) }) }) }) }) }) }) });
        if (!(al_eq(dlres_tag(br), sym("ok")))) {
            ex_fail(br, None, sym("body-too-large"))
        } else {
            make_httpreadex(
                sym("ok"),
                "",
                make_httprespex(
                    status,
                    ver,
                    hl,
                    hb,
                    dlres_data(br),
                    if (!al_truthy(&(no_body))) {
                        if (!(method == "CONNECT")) {
                            if al_truthy(&((if al_truthy(&(has_te)) { has_te } else { has_cl }))) {
                                if (dlres_rest(br).len() == 0) {
                                    if (!(al_truthy(&(has_te)) && (ver == "HTTP/1.0"))) {
                                        if al_truthy(&({
                                                let __xar_m = dlres_src(br);
                                                if false {
                                                    (tls::acr_tls_read_ahead(c).len() == 0)
                                                } else {
                                                    true
                                                }
                                            })) {
                                            http_should_keep_alive_p(ver, hm)
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                ),
                dlres_rest(br),
                dlres_src(br)
            )
        }
    }

    /// Each origin has a bounded list of truly idle sockets with monotonic expiries.
    pub type HttpPoolIdle = HashMap<String, Vec<(i64, i64)>>;

    /// Tail-recursive helper closing expired idle entries in O(1) stack while preserving live entry order.
    // local
    // !caps: !io
    fn pool_expire_entries_loop(entries: Vec<(i64, i64)>, now: i64, stop: bool, acc: Vec<(i64, i64)>) -> Vec<(i64, i64)> {
        if entries.is_none() {
            reverse(acc)
        } else if (al_truthy(&(stop)) || (tail(head(entries)) <= now)) {
            net::acr_tcp_close(head(head(entries)));
            pool_expire_entries_loop(tail(entries), now, stop, acc)
        } else {
            pool_expire_entries_loop(tail(entries), now, stop, cons(head(entries), acc))
        }
    }

    /// Closes expired entries without probing TCP or waiting for network activity.
    // !caps: !io
    pub fn pool_expire_entries(entries: Vec<(i64, i64)>, now: i64, stop: bool) -> Vec<(i64, i64)> {
        pool_expire_entries_loop(entries, now, stop, None)
    }

    /// Tail-recursive helper summing idle socket counts across origin keys in O(1) stack.
    // local
    fn pool_idle_count_loop(idle: HttpPoolIdle, keys: Vec<String>, acc: i64) -> i64 {
        if keys.is_none() {
            acc
        } else {
            pool_idle_count_loop(idle, tail(keys), al_wrap((acc + idle.get(head(keys)).len())))
        }
    }

    /// Counts sockets rather than origins for the public idle statistic.
    pub fn pool_idle_count(idle: HttpPoolIdle, keys: Vec<String>) -> i64 {
        pool_idle_count_loop(idle, keys, 0)
    }

    /// Releases expired sockets during a sweep, or all sockets on graceful stop.
    // !caps: !io
    pub fn pool_expire_idle(idle: HttpPoolIdle, keys: Vec<String>, now_ns: i64, stop: bool) -> HttpPoolIdle {
        if keys.is_none() {
            idle
        } else {
            let key = head(keys);
            let entries = pool_expire_entries(idle.get(key), now_ns, stop);
            pool_expire_idle((if entries.is_none() { map_del(idle, key) } else { map_put(idle, key, entries) }), tail(keys), now_ns, stop)
        }
    }

    /// Reports write completion separately so stale-cache failures are not counted as hits.
    // !caps: !io
    pub fn pool_exchange(fd: i64, wire: String, method: String, timeout_ms: i64) -> (Option<HttpClientResp>, bool, bool) {
        let __xar_t18_tmp320 = net::acr_tcp_write_opt(fd, wire, timeout_ms);
        if (__xar_t18_tmp320).is_none() {
            vec![None, None, None]
        } else {
            let nw = __xar_t18_tmp320;
            if (nw == wire.len()) {
                let result = read_http_response_loop(fd, "", method, timeout_ms, 16);
                vec![head(result), tail(result), true]
            } else {
                vec![None, None, None]
            }
        }
    }

    /// Pops the first non-expired idle socket for an origin, closing any expired entries found.
    // !caps: !io
    pub fn pool_pop_live(entries: Vec<(i64, i64)>, now: i64) -> (Option<i64>, Vec<(i64, i64)>) {
        if entries.is_none() {
            cons(None, None)
        } else if (tail(head(entries)) <= now) {
            net::acr_tcp_close(head(head(entries)));
            pool_pop_live(tail(entries), now)
        } else {
            cons(head(head(entries)), tail(entries))
        }
    }

    /// Rejects caller-controlled framing and connection headers, including case aliases and lists.
    pub fn pool_headers_safe_p<K, U>(headers: HashMap<K, U>, keys: Vec<K>) -> bool {
        if keys.is_none() {
            true
        } else {
            let name = http_ascii_lower(http_trim_ows(head(keys).to_string()));
            if (!((name == "transfer-encoding") || (name == "content-length") || (name == "connection"))) {
                pool_headers_safe_p(headers, tail(keys))
            } else {
                None
            }
        }
    }

}

