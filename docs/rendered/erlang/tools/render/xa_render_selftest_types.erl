% [Alien pure view (erlang) | 99 fns, 0 structs | 34 effectful]
% effects: sys-exec=9, spawn=1
-module(alien_mod).
-export([xar_st_t9b_rs_src/0, xar_st_t9b_py_tail/0, xar_st_t9b_js_tail/0, xar_st_t9b_py_ok/1, xar_st_t9b_js_ok/1, xar_st_t9b_ts_ok/1, xar_st_t9b_rs_ok/2, xar_st_t9b_go_ok/1, xar_st_t9b_erl_ok/1, xar_st_t9b_cpp_ok/1, xar_st_t9b_cmp_ok/2, xar_st_t9b_ext_src/0, xar_st_t9b_ext_view/3, xar_st_t9b_ext_ok/0, xar_st_t9b_types_all_langs/1, xar_st_t9c_src/0, xar_st_t9c_py_tail/0, xar_st_t9c_js_tail/0, xar_st_t9c_py_ok/1, xar_st_t9c_js_ok/1, xar_st_t9c_ts_ok/1, xar_st_t9c_rs_ok/1, xar_st_t9c_go_ok/1, xar_st_t9c_erl_ok/1, xar_st_t9c_cpp_ok/1, xar_st_t9c_cmp_ok/2, xar_st_t9c_edge_src/0, xar_st_t9c_edge_ok/4, xar_st_t9c_edge_check/1, xar_st_t9c_traits_all_langs/1, xar_st_w10_a_src/0, xar_st_w10_b1_src/0, xar_st_w10_b2_src/0, xar_st_w10_c1_src/0, xar_st_w10_c2_src/0, xar_st_w10_c3_src/0, xar_st_w10_ab_check/1, xar_st_w10_c_check/1, xar_st_w10_render_gaps/1, xar_st_run_js/5, xar_st_run_ts/5, xar_st_run_cpp_one/5, xar_st_t10_run5/11, xar_st_t10_multi_impl_traits/1, xar_st_run_go_ex/5, xar_st_run_go/4, xar_st_t9c_same_struct/1, xar_st_t9c_mod_traits/1, xar_st_t11_run_src/0, xar_st_t11_typed_src/0, xar_st_t11_mod_src/0, xar_st_t11_col_src/0, xar_st_t11_rs_tail/0, xar_st_t11_cpp_tail/0, xar_st_run_rust/5, xar_st_go_build/3, xar_st_t11_py_ok/1, xar_st_t11_js_ok/1, xar_st_t11_ts_ok/1, xar_st_t11_rs_ok/1, xar_st_t11_go_ok/1, xar_st_t11_erl_ok/1, xar_st_t11_cpp_ok/1, xar_st_t11_cmp_ok/2, xar_st_t11_run_check/1, xar_st_t11_typed_check/1, xar_st_t11_mod_check/1, xar_st_t11_col_check/1, xar_st_t11_int_num_traits_v2/1, xar_st_t11_fix_scope_src/0, xar_st_t11_fix_mod_trait_scope/1, xar_st_t11_fix_or_src/0, xar_st_t11_fix_or_defaults/1, xar_st_t12_src/0, xar_st_t12_go_src/0, xar_st_t12_rs_tail/0, xar_st_t12_cpp_tail/0, xar_st_t12_py_ok/1, xar_st_t12_js_ok/1, xar_st_t12_ts_ok/1, xar_st_t12_rs_ok/1, xar_st_t12_go_ok/1, xar_st_t12_erl_ok/1, xar_st_t12_cpp_ok/1, xar_st_t12_cmp_ok/2, xar_st_t12_run_check/1, xar_st_t12_sym_vecn_refine/1, xar_st_subdir/2, xar_st_run_one/2, xar_st_worker/3, xar_st_spawn_workers/5, xar_st_dispatch_init/4, xar_st_pool_loop/5, xar_strip_nl1/1, xar_st_collect/6, xar_st_verdict/2, xar_run_self_test/0]).

%% Type-only Wave-T9B source whose Rust view is self-contained, so `rustc` type-checks the erased
%% effect parameters and the `[T; N]` length-indexed arrays for real.
xar_st_t9b_rs_src() ->
    ("(struct (Router !e) (id i64))\n" ++ "(struct (Route v w !e) (k v) (val w))\n" ++ "(data (Res a !e) (Ok (v a)) (Err (m str)))\n" ++ "(type RouterIo (Router !io))\n" ++ "(type RouterPure (Router ()))\n" ++ "(type RouteIo (Route str i64 !io))\n" ++ "(type RouteFs (Route str i64 (!io !fs)))\n" ++ "(type ResIo (Res i64 !io))\n" ++ "(type Cells (f64-vec 4))\n" ++ "(type Mask (u8-vec 8))\n" ++ "(type Counts (i64-vec 5))\n" ++ "(type Mixf (f32-vec 6))\n" ++ "(type Idx (i32-vec 7))\n" ++ "(type Tags (vec str 3))\n" ++ "(type Grid (vec (vec i64 2) 3))\n" ++ "(def t9b-rs-cells ((c (f64-vec 4))) -> (f64-vec 4) c)\n" ++ "(def t9b-rs-mask ((m (u8-vec 8))) -> (u8-vec 8) m)\n" ++ "(def t9b-rs-counts ((c (i64-vec 5))) -> (i64-vec 5) c)\n" ++ "(def t9b-rs-mix ((m (f32-vec 6))) -> (f32-vec 6) m)\n" ++ "(def t9b-rs-idx ((i (i32-vec 7))) -> (i32-vec 7) i)\n" ++ "(def t9b-rs-tags ((ts (vec str 3))) -> (vec str 3) ts)\n" ++ "(def t9b-rs-grid ((g (vec (vec i64 2) 3))) -> (vec (vec i64 2) 3) g)\n" ++ "(def t9b-rs-router ((r (Router !io))) -> (Router !io) r)\n" ++ "(def t9b-rs-route ((r (Route str i64 !io))) -> (Route str i64 !io) r)\n" ++ "(def t9b-rs-res ((r (Res i64 !io))) -> (Res i64 !io) r)\n").

%% Python tail invoking the rendered demo so the length-indexed view runs end to end under python3.
xar_st_t9b_py_tail() ->
    "print(t9b_demo())\n".

%% Node tail invoking the rendered demo so the JSDoc view runs end to end under node.
xar_st_t9b_js_tail() ->
    "console.log(String(t9bDemo()));\n".

%% Assert the Python view erases `!e`/`!io` from class and alias type parameters and spells every
%% length-indexed vector as an imported `Annotated[list[T], N]`.
xar_st_t9b_py_ok(Py) ->
    xar_st_m_chk(
        Py,
        a__has(
            "from typing import Annotated",
            "class Route(Generic[V, W]):",
            "type RouterIo = Router",
            "type RouterPure = Router",
            "type RouteIo = Route[str, int]",
            "type RouteFs = Route[str, int]",
            "type ResIo = Res[int]",
            "type Cells = Annotated[list[float], 4]",
            "type Tags = Annotated[list[str], 3]",
            "type Mask = Annotated[list[int], 8]",
            "type Counts = Annotated[list[int], 5]",
            "type Mixf = Annotated[list[float], 6]",
            "type Idx = Annotated[list[int], 7]",
            "type Grid = Annotated[list[Annotated[list[int], 2]], 3]",
            "    cells: Annotated[list[float], 4]",
            "    tags: Annotated[list[str], 3]",
            "def t9b_router_id(r: Router) -> int:",
            "def t9b_route_key(r: Route[str, int]) -> str:",
            "def t9b_board_cells(b: Board) -> Annotated[list[float], 4]:",
            "def t9b_grid_rows(g: Annotated[list[Annotated[list[int], 2]], 3]) -> int:"
        ),
        a__no("Io]", "class Router(Generic")
    ).

%% Assert the JSDoc view drops effect arguments from `@typedef` applications and spells a
%% length-indexed `(vec T N)` as `Array<T>` (JSDoc types carry no comments) with typed arrays intact.
xar_st_t9b_js_ok(Js) ->
    xar_st_m_chk(
        Js,
        a__has(
            "/** @typedef {Router} RouterIo */",
            "/** @typedef {Route<string, bigint>} RouteIo */",
            "/** @typedef {Res<bigint>} ResIo */",
            "/** @typedef {Float64Array} Cells */",
            "/** @typedef {Array<string>} Tags */",
            "/** @typedef {Uint8Array} Mask */",
            "/** @typedef {bigint[]} Counts */",
            "/** @typedef {Float32Array} Mixf */",
            "/** @typedef {Int32Array} Idx */",
            "/** @typedef {Array<Array<bigint>>} Grid */",
            "@param {Router} r",
            "@param {Route<string, bigint>} r"
        ),
        a__no("<Io>", "Io>")
    ).

%% Assert the TypeScript view erases effect arguments and carries every vector length in a
%% `/* len=N */` comment, parenthesizing a commented element before the array suffix.
xar_st_t9b_ts_ok(Ts) ->
    xar_st_m_chk(
        Ts,
        a__has(
            "export interface Route<V, W> {",
            "export type RouterIo = Router;",
            "export type RouterPure = Router;",
            "export type RouteIo = Route<string, bigint>;",
            "export type RouteFs = Route<string, bigint>;",
            "export type ResIo = Res<bigint>;",
            "export type Cells = Float64Array /* len=4 */;",
            "export type Tags = readonly string[] /* len=3 */;",
            "export type Mask = Uint8Array /* len=8 */;",
            "export type Counts = bigint[] /* len=5 */;",
            "export type Mixf = Float32Array /* len=6 */;",
            "export type Idx = Int32Array /* len=7 */;",
            "export type Grid = readonly (readonly bigint[] /* len=2 */)[] /* len=3 */;",
            "  readonly cells: Float64Array /* len=4 */;",
            "  readonly tags: readonly string[] /* len=3 */;",
            "export function t9bRouterId(r: Router): bigint {",
            "export function t9bTagCount(ts: readonly string[] /* len=3 */): bigint {"
        ),
        a__no("<Io>")
    ).

%% Assert the Rust view erases effect parameters from struct and alias generics and lowers every
%% length-indexed vector to a native fixed-size array `[T; N]`.
xar_st_t9b_rs_ok(Rs, RsLive) ->
    case al_truthy(xar_st_m_chk(
        Rs,
        a__has(
            "pub struct Route<V, W> {",
            "pub type RouterIo = Router;",
            "pub type RouteIo = Route<String, i64>;",
            "pub type ResIo = Res<i64>;",
            "pub type Cells = [f64; 4];",
            "pub type Tags = [String; 3];",
            "pub type Grid = [[i64; 2]; 3];",
            "    pub cells: [f64; 4],"
        ),
        a__no("<Io>")
    )) of
        true ->
            xar_has_all(
                RsLive,
                "pub type RouterPure = Router;",
                "pub type RouteFs = Route<String, i64>;",
                "pub type Mask = [u8; 8];",
                "pub type Counts = [i64; 5];",
                "pub type Mixf = [f32; 6];",
                "pub type Idx = [i32; 7];",
                "pub fn t9b_rs_cells(c: [f64; 4]) -> [f64; 4] {",
                "pub fn t9b_rs_mask(m: [u8; 8]) -> [u8; 8] {",
                "pub fn t9b_rs_grid(g: [[i64; 2]; 3]) -> [[i64; 2]; 3] {",
                "pub fn t9b_rs_router(r: Router) -> Router {",
                "pub fn t9b_rs_route(r: Route<String, i64>) -> Route<String, i64> {",
                "pub fn t9b_rs_res(r: Res<i64>) -> Res<i64> {"
            );
        false -> nil
    end.

%% Assert the Go view erases effect arguments from instantiations and documents each slice length in
%% a `/* len=N */` comment, keeping a nested length with its own `[]`.
xar_st_t9b_go_ok(GoOut) ->
    xar_st_m_chk(
        GoOut,
        a__has(
            "type Route[V any, W any] struct {",
            "type RouterIo = Router",
            "type RouterPure = Router",
            "type RouteIo = Route[string, int64]",
            "type RouteFs = Route[string, int64]",
            "type ResIo = Res[int64]",
            "type Cells = []float64 /* len=4 */",
            "type Tags = []string /* len=3 */",
            "type Mask = []uint8 /* len=8 */",
            "type Counts = []int64 /* len=5 */",
            "type Mixf = []float32 /* len=6 */",
            "type Idx = []int32 /* len=7 */",
            "type Grid = [] /* len=3 */ []int64 /* len=2 */",
            "\tCells []float64 /* len=4 */",
            "func t9bRouterId(r Router) int64 {",
            "func t9bCellsLen(cs []float64 /* len=4 */) int64 {"
        ),
        a__no("[Io]")
    ).

%% Assert the Erlang view erases the effect argument of a record-backed type and emits real `-type`
%% attributes for the length-indexed vectors, whose lists carry no length.
xar_st_t9b_erl_ok(ErlOut) ->
    xar_st_m_chk(
        ErlOut,
        a__has(
            "-export_type([cells/0, tags/0, mask/0, counts/0, mixf/0, idx/0, grid/0]).",
            "-type cells() :: list(float()).",
            "-type tags() :: list(string()).",
            "-type mask() :: list(integer()).",
            "-type counts() :: list(integer()).",
            "-type mixf() :: list(float()).",
            "-type idx() :: list(integer()).",
            "-type grid() :: list(list(integer())).",
            "%% -type routerio() :: router().",
            "%% -type routerpure() :: router().",
            "%% -type routeio() :: route(string(), integer()).",
            "%% -type routefs() :: route(string(), integer()).",
            "%% -type resio() :: res(integer()).",
            "% -spec t9b_router_id(router()) -> integer().",
            "% -spec t9b_cells_len(list(float())) -> integer()."
        ),
        a__no("router(io())", "f64_vec(", "%% -type cells")
    ).

%% Assert the C++20 view erases effect arguments from alias templates and documents each
%% `std::vector` length in a non-nesting `/* len=N */` comment.
xar_st_t9b_cpp_ok(CppOut) ->
    xar_st_m_chk(
        CppOut,
        a__has(
            "using RouterIo = Router;",
            "using RouterPure = Router;",
            "using RouteIo = Route<std::string, int64_t>;",
            "using RouteFs = Route<std::string, int64_t>;",
            "using ResIo = Res<int64_t>;",
            "using Cells = std::vector<double> /* len=4 */;",
            "using Tags = std::vector<std::string> /* len=3 */;",
            "using Mask = std::vector<uint8_t> /* len=8 */;",
            "using Counts = std::vector<int64_t> /* len=5 */;",
            "using Mixf = std::vector<float> /* len=6 */;",
            "using Idx = std::vector<int32_t> /* len=7 */;",
            "using Grid = std::vector<std::vector<int64_t> /* len=2 */> /* len=3 */;",
            "  std::vector<double> /* len=4 */ cells;",
            "[[nodiscard]] int64_t t9b_router_id(Router r) {"
        ),
        a__no("Router<")
    ).

%% Assert both compact rewriters round-trip every Wave-T9B form verbatim (effect parameters and
%% vector lengths preserved) and still re-read as Alien.
xar_st_t9b_cmp_ok(CmpSrc, CmpAst) ->
    case (not al_null(al_car(xar_parse_lisp(CmpSrc)))) of
        true ->
            case (not al_null(al_car(xar_parse_lisp(CmpAst)))) of
                true ->
                    case al_truthy(xar_has_all(
                        CmpSrc,
                        "(struct (Router !e) (id i64))",
                        "(struct (Route v w !e) (k v) (val w))",
                        "(data (Res a !e) (Ok (v a)) (Err (m str)))",
                        "(type RouterIo (Router !io))",
                        "(type RouterPure (Router ()))",
                        "(type RouteIo (Route str i64 !io))",
                        "(type RouteFs (Route str i64 (!io !fs)))",
                        "(type Cells (f64-vec 4))",
                        "(type Grid (vec (vec i64 2) 3))",
                        "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))",
                        "(def t9b-tag-count ((ts (vec str 3))) -> i64"
                    )) of
                        true ->
                            xar_has_all(
                                CmpAst,
                                "(struct (router !e) (id i64))",
                                "(struct (route v w !e) (k v) (val w))",
                                "(type routerio (router !io))",
                                "(type routerpure (router nil))",
                                "(type routeio (route str i64 !io))",
                                "(type routefs (route str i64 (!io !fs)))",
                                "(type cells (f64-vec 4))",
                                "(type grid (vec (vec i64 2) 3))",
                                "(def t9b-tag-count ((ts (vec str 3))) -> i64"
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Wave-T9B external-constructor fixture: `ExtRouter` and `ExtBox` are imported, so the renderer cannot resolve
%% their headers and must still erase a declared `!e`, a concrete capability `!io`, `!pure`, and `()` across
%% functions AND `struct`/`data`/`type` declarations (including single-field structs), while keeping `!Node`
%% uniqueness arguments, real value type parameters, and Python's `Annotated` import for generic `(vec a 4)`.
xar_st_t9b_ext_src() ->
    ("(struct (ExtBox1 !e) (r (ExtRouter !e)))\n" ++ "(data (ExtWrap !e) (MkW (r (ExtRouter !e))))\n" ++ "(type (ExtAlias !e) (ExtRouter !e))\n" ++ "(def (t9b-ext-var !e) ((r (ExtRouter !e))) -> i64 !e (ExtRouter-tag r))\n" ++ "(def t9b-ext-io ((r (ExtRouter !io))) -> i64 !io (ExtRouter-tag r))\n" ++ "(def t9b-ext-pure ((r (ExtRouter !pure))) -> i64 (ExtRouter-tag r))\n" ++ "(def t9b-ext-empty ((r (ExtRouter ()))) -> i64 (ExtRouter-tag r))\n" ++ "(def (t9b-ext-ret !e) ((r (ExtRouter !e))) -> (ExtRouter !e) !e r)\n" ++ "(def (t9b-ext-val a !e) ((r (ExtBox a !e))) -> (ExtBox a !e) r)\n" ++ "(def (t9b-ext-uniq !e) ((r (ExtRouter !Node))) -> i64 7)\n").

%% Render the external-constructor fixture into one target view, so the erasure assertions cover all 8 targets
%% with no external toolchain and therefore no optional-tool skips.
xar_st_t9b_ext_view(Src, Forms, Lang) ->
    case (Lang =:= "go") of
        true -> O = xar_st_m_rgo(Src, Forms, nil),
        O;
        false -> case (Lang =:= "compact") of
            true -> O_1 = xar_st_m_rcmp_src(Src, Forms, #{}),
            O_1;
            false -> O_2 = xar_st_m_rs(Src, Forms, Lang, nil),
            O_2
        end
    end.

%% Assert that an imported or external type constructor erases its effect argument on every target (across functions,
%% single-field structs, data variants, and type aliases), and that generic `(vec a 4)` imports `Annotated` in Python.
xar_st_t9b_ext_ok() ->
    Src = xar_st_t9b_ext_src(),
    Pres = xar_parse_lisp(Src),
    PolySrc = "(def (t9b-poly-vec a) ((v (vec a 4))) -> i64 (len v))\n",
    PolyPres = xar_parse_lisp(PolySrc),
    case (al_null(al_car(Pres)) orelse al_null(al_car(PolyPres))) of
        true -> nil;
        false ->
            Forms = al_cdr(Pres),
            Py = xar_st_t9b_ext_view(Src, Forms, "py"),
            PyPoly = xar_st_t9b_ext_view(PolySrc, al_cdr(PolyPres), "py"),
            Js = xar_st_t9b_ext_view(Src, Forms, "js"),
            Ts = xar_st_t9b_ext_view(Src, Forms, "ts"),
            Rs = xar_st_t9b_ext_view(Src, Forms, "rust"),
            GoOut = xar_st_t9b_ext_view(Src, Forms, "go"),
            ErlOut = xar_st_t9b_ext_view(Src, Forms, "erl"),
            CppOut = xar_st_t9b_ext_view(Src, Forms, "cpp"),
            Cmp = xar_st_t9b_ext_view(Src, Forms, "compact"),
            case al_truthy(xar_st_m_has_none(Py, "Extrouter[E]", "Extrouter[Any]", "Extbox[A, E]")) of
                true ->
                    case al_truthy(xar_st_m_has_none(Js, "Extrouter<E>", "Extrouter<unknown>", "Extbox<A, E>")) of
                        true ->
                            case al_truthy(xar_st_m_has_none(Ts, "Extrouter<E>", "Extrouter<unknown>", "<A, E>")) of
                                true ->
                                    case al_truthy(xar_st_m_has_none(Rs, "Extrouter<E>", "Extrouter<Val>", "<A, E>")) of
                                        true ->
                                            case al_truthy(xar_st_m_has_none(GoOut, "Extrouter[E]", "Extrouter[any]", "[A any, E any]")) of
                                                true ->
                                                    case al_truthy(xar_st_m_has_none(ErlOut, "extrouter(e())", "extrouter(any())")) of
                                                        true ->
                                                            case al_truthy(xar_st_m_has_none(CppOut, "Extrouter<E>", "Extrouter<AlVal>", "typename A, typename E")) of
                                                                true ->
                                                                    case al_truthy(xar_has_all(
                                                                        PyPoly,
                                                                        "from typing import Annotated",
                                                                        "def t9b_poly_vec[A](v: Annotated[list[A], 4]) -> int:"
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xar_has_all(
                                                                                Py,
                                                                                "class ExtBox1:\n    r: Extrouter",
                                                                                "type ExtAlias = Extrouter",
                                                                                "def t9b_ext_var(r: Extrouter) -> int:",
                                                                                "def t9b_ext_io(r: Extrouter) -> int:",
                                                                                "def t9b_ext_pure(r: Extrouter) -> int:",
                                                                                "def t9b_ext_empty(r: Extrouter) -> int:",
                                                                                "def t9b_ext_ret(r: Extrouter) -> Extrouter:",
                                                                                "def t9b_ext_val[A](r: Extbox[A]) -> Extbox[A]:",
                                                                                "def t9b_ext_uniq(r: Extrouter[Node]) -> int:"
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xar_has_all(
                                                                                        Js,
                                                                                        "/** @typedef {{ tag: \"MkW\", r: Extrouter }} ExtWrap */",
                                                                                        "/** @typedef {Extrouter} ExtAlias */",
                                                                                        "/** @param {Extrouter} r @caps !e @returns {bigint} */",
                                                                                        "/** @param {Extrouter} r @caps !io @returns {bigint} */",
                                                                                        "/** @param {Extrouter} r @returns {bigint} */",
                                                                                        "/** @param {Extrouter} r @caps !e @returns {Extrouter} */",
                                                                                        "/** @template A @param {Extbox<A>} r @caps !e @returns {Extbox<A>} */",
                                                                                        "/** @param {Extrouter<Node>} r @caps !e @returns {bigint} */"
                                                                                    )) of
                                                                                        true ->
                                                                                            case al_truthy(xar_has_all(
                                                                                                Ts,
                                                                                                "export interface ExtBox1 {\n  readonly r: Extrouter;\n}",
                                                                                                "export type ExtWrap = { tag: \"MkW\"; r: Extrouter };",
                                                                                                "export type ExtAlias = Extrouter;",
                                                                                                "export function t9bExtVar(r: Extrouter): bigint {",
                                                                                                "export function t9bExtIo(r: Extrouter): bigint {",
                                                                                                "export function t9bExtPure(r: Extrouter): bigint {",
                                                                                                "export function t9bExtEmpty(r: Extrouter): bigint {",
                                                                                                "export function t9bExtRet(r: Extrouter): Extrouter {",
                                                                                                "export function t9bExtVal<A>(r: Extbox<A>): Extbox<A> {",
                                                                                                "export function t9bExtUniq(r: Extrouter<Node>): bigint {"
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xar_has_all(
                                                                                                        Rs,
                                                                                                        "pub struct ExtBox1 {\n    pub r: Extrouter,\n}",
                                                                                                        "pub fn make_extbox1(r: Extrouter) -> ExtBox1 {",
                                                                                                        "pub enum ExtWrap {\n    MkW(Extrouter),\n}",
                                                                                                        "pub type ExtAlias = Extrouter;",
                                                                                                        "pub fn t9b_ext_var(r: Extrouter) -> i64 {",
                                                                                                        "pub fn t9b_ext_io(r: Extrouter) -> i64 {",
                                                                                                        "pub fn t9b_ext_pure(r: Extrouter) -> i64 {",
                                                                                                        "pub fn t9b_ext_empty(r: Extrouter) -> i64 {",
                                                                                                        "pub fn t9b_ext_ret(r: Extrouter) -> Extrouter {",
                                                                                                        "pub fn t9b_ext_val<A>(r: Extbox<A>) -> Extbox<A> {",
                                                                                                        "pub fn t9b_ext_uniq(r: Extrouter<Node>) -> i64 {"
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xar_has_all(
                                                                                                                GoOut,
                                                                                                                "type ExtBox1 struct {\n\tR Extrouter\n}",
                                                                                                                "func makeExtbox1(r Extrouter) ExtBox1 {",
                                                                                                                "type ExtAlias = Extrouter",
                                                                                                                "func t9bExtVar(r Extrouter) int64 {",
                                                                                                                "func t9bExtIo(r Extrouter) int64 {",
                                                                                                                "func t9bExtPure(r Extrouter) int64 {",
                                                                                                                "func t9bExtEmpty(r Extrouter) int64 {",
                                                                                                                "func t9bExtRet(r Extrouter) Extrouter {",
                                                                                                                "func t9bExtVal[A any](r Extbox[A]) Extbox[A] {",
                                                                                                                "func t9bExtUniq(r Extrouter[Node]) int64 {"
                                                                                                            )) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xar_has_all(
                                                                                                                        ErlOut,
                                                                                                                        "make_extbox1(R) -> #extbox1{r = R}.",
                                                                                                                        "%% -type extwrap() :: {mkw, extrouter()}.",
                                                                                                                        "%% -type extalias() :: extrouter().",
                                                                                                                        "% -spec t9b_ext_var(extrouter()) -> integer().",
                                                                                                                        "% -spec t9b_ext_io(extrouter()) -> integer().",
                                                                                                                        "% -spec t9b_ext_pure(extrouter()) -> integer().",
                                                                                                                        "% -spec t9b_ext_empty(extrouter()) -> integer().",
                                                                                                                        "% -spec t9b_ext_ret(extrouter()) -> extrouter().",
                                                                                                                        "% -spec t9b_ext_val(extbox(A)) -> extbox(A).",
                                                                                                                        "% -spec t9b_ext_uniq(extrouter(node())) -> integer()."
                                                                                                                    )) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xar_has_all(
                                                                                                                                CppOut,
                                                                                                                                "struct ExtBox1 {\n  Extrouter r;\n};",
                                                                                                                                "[[nodiscard]] inline ExtBox1 make_extbox1(Extrouter r) {",
                                                                                                                                "using ExtAlias = Extrouter;",
                                                                                                                                "[[nodiscard]] int64_t t9b_ext_var(Extrouter r) {",
                                                                                                                                "[[nodiscard]] int64_t t9b_ext_io(Extrouter r) {",
                                                                                                                                "[[nodiscard]] int64_t t9b_ext_pure(Extrouter r) {",
                                                                                                                                "[[nodiscard]] int64_t t9b_ext_empty(Extrouter r) {",
                                                                                                                                "[[nodiscard]] Extrouter t9b_ext_ret(Extrouter r) {",
                                                                                                                                "[[nodiscard]] Extbox<A> t9b_ext_val(Extbox<A> r) {",
                                                                                                                                "[[nodiscard]] int64_t t9b_ext_uniq([[maybe_unused]] Extrouter<Node> r) {"
                                                                                                                            )) of
                                                                                                                                true ->
                                                                                                                                    xar_has_all(
                                                                                                                                        Cmp,
                                                                                                                                        "(struct (ExtBox1 !e) (r (ExtRouter !e)))",
                                                                                                                                        "(data (ExtWrap !e) (MkW (r (ExtRouter !e))))",
                                                                                                                                        "(type (ExtAlias !e) (ExtRouter !e))",
                                                                                                                                        "(def (t9b-ext-var !e) ((r (ExtRouter !e))) -> i64 !e (ExtRouter-tag r))",
                                                                                                                                        "(def t9b-ext-io ((r (ExtRouter !io))) -> i64 !io (ExtRouter-tag r))",
                                                                                                                                        "(def t9b-ext-pure ((r (ExtRouter !pure))) -> i64 (ExtRouter-tag r))",
                                                                                                                                        "(def t9b-ext-empty ((r (ExtRouter ()))) -> i64 (ExtRouter-tag r))",
                                                                                                                                        "(def (t9b-ext-ret !e) ((r (ExtRouter !e))) -> (ExtRouter !e) !e r)",
                                                                                                                                        "(def (t9b-ext-val a !e) ((r (ExtBox a !e))) -> (ExtBox a !e) r)",
                                                                                                                                        "(def (t9b-ext-uniq !e) ((r (ExtRouter !Node))) -> i64 7)"
                                                                                                                                    );
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Check Wave-T9B length-indexed vectors and declared or imported effect-parameterized types.
%% Verify effect erasure in target type lists, preservation in compact and host execution where supported.
% !caps: (!io !fs !exec)
xar_st_t9b_types_all_langs(Td) ->
    Src = xar_st_t9b_src(),
    RsSrc = xar_st_t9b_rs_src(),
    Pres = xar_parse_lisp(Src),
    RsPres = xar_parse_lisp(RsSrc),
    case (al_null(al_car(Pres)) orelse al_null(al_car(RsPres))) of
        true -> xar_st_report("t9b-types-all-langs", nil, "parse error in t9b-types-all-langs fixtures");
        false ->
            Forms = al_cdr(Pres),
            RsForms = al_cdr(RsPres),
            xar_st_m_render_src(Src, Forms, (py("py"))(js("js"), ts("ts"), rs("rust"), go_out(':go'), erl_out("erl"), cmp_src(':cmp-src'), cmp_ast(':cmp')), begin
                RsLive = xar_st_m_rs(RsSrc, RsForms, "rust", nil),
                CppOut = xar_st_m_rs(Src, Forms, "cpp", nil),
                xar_with_py_js_check(
                    Td,
                    "t9bty",
                    py,
                    js,
                    'py-syn-ok',
                    'py-syn-err',
                    'js-syn-ok',
                    'js-syn-err',
                    xar_st_m_with_val(
                        Td,
                        (ts_ok('ts-err', "t9b_typing.ts", ts, "ts"))(go_ok('go-err', "t9b_typing.go", 'go-out', "go"), rs_ok('rs-err', "t9b_typing.rs", RsLive, "rust"), erl_ok('erl-err', "alien_mod.erl", 'erl-out', "erl"), cpp_ok('cpp-err', "t9b_cpp.cpp", CppOut, "cpp")),
                        begin
                            Nodeb = xar_which_cached("node", Td),
                            JsRun = xar_exec_expect_ok(
                                "node",
                                Nodeb,
                                [Nodeb, "-"],
                                (js ++ "\n" ++ xar_st_t9b_js_tail()),
                                "15",
                                "t9b-types node",
                                (Td ++ "/x")
                            ),
                            PyRun = xar_st_run_py(Td, "t9b-types python", py, xar_st_t9b_py_tail(), "15"),
                            PyChk = xar_st_t9b_py_ok(py),
                            JsChk = xar_st_t9b_js_ok(js),
                            TsChk = xar_st_t9b_ts_ok(ts),
                            RsChk = xar_st_t9b_rs_ok(rs, RsLive),
                            GoChk = xar_st_t9b_go_ok('go-out'),
                            ErlChk = xar_st_t9b_erl_ok('erl-out'),
                            CppChk = xar_st_t9b_cpp_ok(CppOut),
                            CmpOk = xar_st_t9b_cmp_ok('cmp-src', 'cmp-ast'),
                            ExtOk = xar_st_t9b_ext_ok(),
                            Ok = case al_truthy('py-syn-ok') of
                                true ->
                                    case al_truthy('js-syn-ok') of
                                        true ->
                                            case al_truthy('ts-ok') of
                                                true ->
                                                    case al_truthy('go-ok') of
                                                        true ->
                                                            case al_truthy('rs-ok') of
                                                                true ->
                                                                    case al_truthy('erl-ok') of
                                                                        true ->
                                                                            case al_truthy('cpp-ok') of
                                                                                true ->
                                                                                    case al_truthy(PyRun) of
                                                                                        true ->
                                                                                            case al_truthy(JsRun) of
                                                                                                true ->
                                                                                                    case al_truthy(PyChk) of
                                                                                                        true ->
                                                                                                            case al_truthy(JsChk) of
                                                                                                                true ->
                                                                                                                    case al_truthy(TsChk) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(RsChk) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(GoChk) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(ErlChk) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(CppChk) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(CmpOk) of true -> ExtOk; false -> nil end;
                                                                                                                                                        false -> nil
                                                                                                                                                    end;
                                                                                                                                                false -> nil
                                                                                                                                            end;
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            xar_st_report(
                                "t9b-types-all-langs",
                                Ok,
                                case al_truthy(Ok) of
                                    true -> "effect-parameterized struct/data/type (declared and imported) and length-indexed vectors across all 8 targets + py/js run=15 + TS/rustc/gofmt/erlc/g++ -std=c++20 + compact ok";
                                    false ->
                                        (xar_st_m_okstrs(
                                    ("py-syn")('py-syn-ok', 'py-syn-err'),
                                    ("js-syn")('js-syn-ok', 'js-syn-err'),
                                    ("ts")('ts-ok', 'ts-err'),
                                    ("go")('go-ok', 'go-err'),
                                    ("rs")('rs-ok', 'rs-err'),
                                    ("erl")('erl-ok', 'erl-err'),
                                    ("cpp")('cpp-ok', 'cpp-err')
                                ) ++ " py-run=" ++ xar_st_m_tf(PyRun) ++ " js-run=" ++ xar_st_m_tf(JsRun) ++ xar_st_m_flags(
                                    ("py")(PyChk),
                                    ("js")(JsChk),
                                    ("ts-c")(TsChk),
                                    ("rs-c")(RsChk),
                                    ("go-c")(GoChk),
                                    ("erl-c")(ErlChk),
                                    ("cpp-c")(CppChk),
                                    ("ext")(ExtOk),
                                    ("cmp")(CmpOk)
                                ))
                                end
                            )
                        end
                    )
                )
            end)
    end.

%% Alien source exercising every Wave-T9C trait form: trait declarations with method headers, impls
%% for several concrete types, and constrained generic headers (single, multiple and effect-variable).
xar_st_t9c_src() ->
    ("(trait (Ord a)\n" ++ "  (cmp ((x a) (y a)) -> i64)\n" ++ "  (eqv ((x a) (y a)) -> bool))\n" ++ "\n" ++ "(trait (Eq a)\n" ++ "  (same ((x a) (y a)) -> bool))\n" ++ "\n" ++ "(trait (Show a)\n" ++ "  (show ((x a)) -> str))\n" ++ "\n" ++ "(impl (Ord i64)\n" ++ "  (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 (if (fx> x y) 1 0)))\n" ++ "  (def eqv ((x i64) (y i64)) -> bool (fx= x y)))\n" ++ "\n" ++ "(impl (Ord str)\n" ++ "  (def cmp ((x str) (y str)) -> i64 (if (equal x y) 0 1))\n" ++ "  (def eqv ((x str) (y str)) -> bool (equal x y)))\n" ++ "\n" ++ "(impl (Eq i64)\n" ++ "  (def same ((x i64) (y i64)) -> bool (fx= x y)))\n" ++ "\n" ++ "(impl (Show i64)\n" ++ "  (def show ((x i64)) -> str (str x)))\n" ++ "\n" ++ "(def (max-of (a Ord)) ((x a) (y a)) -> a\n" ++ "  (if (fx> (cmp x y) 0) x y))\n" ++ "\n" ++ "(def (rank (a Eq Ord)) ((x a) (y a)) -> i64\n" ++ "  (cmp x y))\n" ++ "\n" ++ "(def (tagged (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> i64 !e\n" ++ "  (cmp x y))\n" ++ "\n" ++ "(def main () -> i64 (fx+ (max-of 3 9) (rank 1 2)))\n").

%% Python tail running the monomorphic forwarders of both `Ord` impls end to end.
xar_st_t9c_py_tail() ->
    "print(str(main()) + \":\" + str(cmp(\"a\", \"b\")))\n".

%% Node tail running the monomorphic forwarders of both `Ord` impls end to end.
xar_st_t9c_js_tail() ->
    "console.log(String(main()) + \":\" + String(cmp(\"a\", \"b\")));\n".

%% Assert the Python view renders traits as `Protocol` classes, impls as static-method bundles and a
%% constrained header as a PEP 695 bound, with a type dispatch across the two `Ord` impls.
xar_st_t9c_py_ok(Py) ->
    xar_st_m_chk(
        Py,
        a__has(
            "from typing import Protocol",
            "class Ord[A](Protocol):",
            "    def cmp(self, x: A, y: A) -> int: ...",
            "    def eqv(self, x: A, y: A) -> bool: ...",
            "class Show[A](Protocol):",
            "def ord_i64_cmp(x: int, y: int) -> int:",
            "class Ord_i64:",
            "    cmp = staticmethod(ord_i64_cmp)",
            "class Ord_str:",
            "    cmp = staticmethod(ord_str_cmp)",
            "def cmp(x, y):",
            "    if isinstance(x, int) and not isinstance(x, bool):",
            "        return ord_i64_cmp(x, y)",
            "    return ord_str_cmp(x, y)",
            "def max_of[A: Ord](x: A, y: A) -> A:",
            "# requires: A: Eq + Ord",
            "def rank[A](x: A, y: A) -> int:",
            "def tagged[A: Ord, B: Show](x: A, y: A, tag: B) -> int:"
        ),
        a__no("trait(", "impl(")
    ).

%% Assert the JavaScript view renders a trait as a JSDoc typedef, an impl as a frozen dictionary and
%% a bare trait-method call as a `typeof` dispatch.
xar_st_t9c_js_ok(Js) ->
    xar_st_m_chk(
        Js,
        a__has(
            " * @typedef {Object} Ord",
            " * @property {(x: A, y: A) => bigint} cmp",
            " * @property {(x: A) => string} show",
            "const Ord_i64 = Object.freeze({ cmp: ordI64Cmp, eqv: ordI64Eqv });",
            "const Ord_str = Object.freeze({ cmp: ordStrCmp, eqv: ordStrEqv });",
            "function cmp(x, y) {",
            "  if (typeof x === \"bigint\") {",
            "    return ordI64Cmp(x, y);",
            "@requires A: Ord",
            "const show = showI64Show;"
        ),
        a__no("trait(")
    ).

%% Assert the TypeScript view renders a trait as an exported interface, an impl as a typed dictionary
%% and constrained headers as `extends` bounds (intersection for several constraints).
xar_st_t9c_ts_ok(Ts) ->
    xar_st_m_chk(
        Ts,
        a__has(
            "export interface Ord<A = unknown> {",
            "  cmp(x: A, y: A): bigint;",
            "  eqv(x: A, y: A): boolean;",
            "export interface Show<A = unknown> {",
            "  show(x: A): string;",
            "const Ord_i64: Ord<bigint> = { cmp: ordI64Cmp, eqv: ordI64Eqv };",
            "const Ord_str: Ord<string> = { cmp: ordStrCmp, eqv: ordStrEqv };",
            "export function maxOf<A extends Ord>(x: A, y: A): A {",
            "export function rank<A extends Eq & Ord>(x: A, y: A): bigint {",
            "export function tagged<A extends Ord, B extends Show>(x: A, y: A, tag: B): bigint {"
        ),
        a__no("impl(")
    ).

%% Assert the Rust view renders a real `trait`, real `impl` blocks and trait-bounded generics whose
%% method calls resolve through the bound.
xar_st_t9c_rs_ok(Rs) ->
    xar_st_m_chk(
        Rs,
        a__has(
            "pub trait Ord {",
            "    fn cmp(x: Self, y: Self) -> i64;",
            "    fn eqv(x: Self, y: Self) -> bool;",
            "pub trait Show {",
            "    fn show(x: Self) -> String;",
            "impl Ord for i64 {",
            "    fn cmp(x: i64, y: i64) -> i64 {",
            "impl Ord for String {",
            "impl Eq for i64 {",
            "pub fn max_of<A: Ord + Clone>(x: A, y: A) -> A {",
            "    if (A::cmp(x.clone(), y.clone()) > 0) {",
            "pub fn rank<A: Eq + Ord + Clone>(x: A, y: A) -> i64 {",
            "pub fn tagged<A: Ord + Clone, B: Show + Clone>(x: A, y: A, tag: B) -> i64 {"
        ),
        a__no("pub fn al_toplevel", "pub fn cmp(x: i64")
    ).

%% Assert the Go view renders a trait as a constraint interface, an impl as a dictionary type with a
%% conformance check, and constrained generics as bounded type parameters.
xar_st_t9c_go_ok(Go) ->
    xar_st_m_chk(
        Go,
        a__has(
            "type Ord[A any] interface {",
            "\tcmp(x A, y A) int64",
            "\teqv(x A, y A) bool",
            "type Show[A any] interface {",
            "type OrdI64 struct{}",
            "func (OrdI64) cmp(x int64, y int64) int64 {",
            "\treturn ordI64Cmp(x, y)",
            "var _ Ord[int64] = OrdI64{}",
            "var _ Ord[string] = OrdStr{}",
            "// requires: A: Ord (checked by Alien; Go reaches impls through the trait forwarders)\nfunc maxOf[A any](x A, y A) A {",
            "func rank[A any](x A, y A) int64 {",
            "func tagged[A any, B any](x A, y A, tag B) int64 {",
            "func show(x any) string {"
        ),
        a__no("func init() {\n\ttrait")
    ).

%% Assert the Erlang view documents the trait as callbacks, emits per-impl functions, dispatches a
%% multi-impl method with guards and forwards a single-impl one directly.
xar_st_t9c_erl_ok(Erl) ->
    xar_st_m_chk(
        Erl,
        a__has(
            "% -callback cmp(A, A) -> integer().",
            "% -callback show(A) -> string().",
            "ord_i64_cmp(X, Y) ->",
            "ord_str_cmp(X, Y) ->",
            "cmp(X, Y) when is_integer(X) ->",
            "    ord_i64_cmp(X, Y);",
            "    ord_str_cmp(X, Y).",
            "show(X) ->",
            "% requires: A: Ord",
            "% requires: A: Eq + Ord"
        ),
        a__no("al_toplevel")
    ).

%% Assert the C++20 view renders a trait as a concept over the impls' overload set, hoists the impl
%% prototypes above it and spells constrained generics as terse or `requires` template headers.
xar_st_t9c_cpp_ok(Cpp) ->
    xar_st_m_chk(
        Cpp,
        a__has(
            "#include <concepts>",
            "concept Ord = requires(A cmp_x, A cmp_y, A eqv_x, A eqv_y) {",
            "  { cmp(cmp_x, cmp_y) } -> std::convertible_to<int64_t>;",
            "  { eqv(eqv_x, eqv_y) } -> std::convertible_to<bool>;",
            "concept Show = requires(A show_x) {",
            "[[nodiscard]] int64_t cmp(int64_t x, int64_t y);",
            "[[nodiscard]] int64_t cmp(int64_t x, int64_t y) {",
            "template <Ord A>",
            "requires (Eq<A> && Ord<A>)",
            "[[nodiscard]] int64_t rank(A x, A y) {"
        ),
        a__no("xar_init_")
    ).

%% Assert both compact paths round-trip the trait, impl and constrained generic headers unchanged,
%% the source-backed path keeping the declaration casing and the AST path the parsed lowercase names.
xar_st_t9c_cmp_ok(CmpSrc, CmpAst) ->
    case al_truthy(xar_has_all(
        CmpSrc,
        "(trait (Ord a)",
        "  (cmp ((x a) (y a)) -> i64)",
        "(impl (Ord i64)",
        "(impl (Ord str)",
        "(def (max-of (a Ord)) ((x a) (y a)) -> a",
        "(def (rank (a Eq Ord)) ((x a) (y a)) -> i64",
        "(def (tagged (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> i64 !e"
    )) of
        true ->
            xar_has_all(
                CmpAst,
                "(trait (ord a) (cmp ((x a) (y a)) -> i64)",
                "(impl (ord i64)",
                "(def cmp ((x i64) (y i64)) -> i64",
                "(def (max-of (a ord)) ((x a) (y a)) -> a",
                "(def (rank (a eq ord)) ((x a) (y a)) -> i64",
                "(def (tagged (a ord) (b show) !e)"
            );
        false -> nil
    end.

%% Alien source for the Wave-T9C edge battery: a method-free trait, an empty impl, a trait method
%% whose bare name an ordinary function already owns, an impl declared before its trait, and a
%% single-impl method reached by a bare call.
xar_st_t9c_edge_src() ->
    ("(trait (Empty a))\n" ++ "(impl (Empty i64))\n" ++ "(impl (Late i64)\n" ++ "  (def tick ((x i64)) -> i64 (fx+ x 1)))\n" ++ "(trait (Late a)\n" ++ "  (tick ((x a)) -> i64))\n" ++ "(def cmp ((a i64) (b i64)) -> i64 (fx- a b))\n" ++ "(trait (Ord a)\n" ++ "  (cmp ((x a) (y a)) -> i64))\n" ++ "(impl (Ord i64)\n" ++ "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n" ++ "(trait (Show a)\n" ++ "  (show ((x a)) -> str))\n" ++ "(impl (Show i64)\n" ++ "  (def show ((x i64)) -> str (str x)))\n" ++ "(def main () -> i64 (fx+ (cmp 5 2) (tick 1)))\n").

%% Assert the edge battery renders a method-free trait as a satisfiable concept, keeps an ordinary
%% function that owns a trait method's name as the only holder of that name, and still reaches a
%% single-impl method from a bare call.
xar_st_t9c_edge_ok(Py, Rs, GoOut, Cpp) ->
    case al_truthy(xar_has_all(
        Cpp,
        "concept Empty = true;",
        "[[nodiscard]] int64_t ord_cmp(int64_t x, int64_t y);",
        "{ ord_cmp(cmp_x, cmp_y) } -> std::convertible_to<int64_t>;",
        "[[nodiscard]] int64_t cmp(int64_t a, int64_t b) {",
        "[[nodiscard]] int64_t tick(int64_t x) {"
    )) of
        true ->
            case al_truthy(xar_st_m_chk(
                Rs,
                a__has(
                    "pub trait Empty {",
                    "pub fn cmp(a: i64, b: i64) -> i64 {",
                    "impl Ord for i64 {",
                    "pub fn tick<A: Late>(x: A) -> i64 {",
                    "    A::tick(x)"
                ),
                a__no("pub fn cmp(x: i64, y: i64)")
            )) of
                true ->
                    case al_truthy(xar_st_m_chk(
                        Py,
                        a__has(
                            "class Empty[A](Protocol):",
                            "    pass",
                            "class Empty_i64:",
                            "def cmp(a: int, b: int) -> int:",
                            "tick = late_i64_tick"
                        ),
                        a__no("cmp = ord_i64_cmp")
                    )) of
                        true ->
                            xar_st_m_chk(
                                GoOut,
                                a__has(
                                    "type Empty[A any] interface {",
                                    "var _ Empty[int64] = EmptyI64{}",
                                    "func tick(x any) int64 {"
                                ),
                                a__no("func cmp(x int64, y int64) int64 {")
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Render and live-validate the Wave-T9C edge battery, the shapes a trait with no methods, a name
%% already owned by an ordinary function, and an impl preceding its trait would otherwise break.
% !caps: (!io !fs !exec)
xar_st_t9c_edge_check(Td) ->
    Src = xar_st_t9c_edge_src(),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> al_vec([nil, "parse error in t9c edge battery"]);
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render_src(
                Src,
                Forms,
                (py("py"))(rs("rust"), go_out(':go'), cpp("cpp")),
                xar_st_m_with_val(
                    Td,
                    (rs_ok('rs-err', "t9c_edge.rs", rs, "rust"))(go_ok('go-err', "t9c_edge.go", 'go-out', "go"), cpp_ok('cpp-err', "t9c_edge_cpp.cpp", cpp, "cpp")),
                    begin
                        TxtOk = xar_st_t9c_edge_ok(py, rs, 'go-out', cpp),
                        Ok = case al_truthy('rs-ok') of
                            true ->
                                case al_truthy('go-ok') of
                                    true ->
                                        case al_truthy('cpp-ok') of true -> TxtOk; false -> nil end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        al_vec([
                            Ok,
                            (xar_st_m_okstrs(
                                ("edge-rs")('rs-ok', 'rs-err'),
                                ("edge-go")('go-ok', 'go-err'),
                                ("edge-cpp")('cpp-ok', 'cpp-err')
                            ) ++ " edge-txt=" ++ xar_st_m_tf(TxtOk))
                        ])
                    end
                )
            )
    end.

%% Wave-T9C trait parity: lightweight traits, impls for several concrete types and constrained
%% generic headers rendered idiomatically across all 8 targets, with live python3 and node runs
%% (`8:1`), Node TS stripping, `rustc`, `gofmt`, `erlc` and `g++ -std=c++20` checks.
% !caps: (!io !fs !exec)
xar_st_t9c_traits_all_langs(Td) ->
    Src = xar_st_t9c_src(),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("t9c-traits-all-langs", nil, "parse error in t9c-traits-all-langs fixture");
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render_src(Src, Forms, (py("py"))(js("js"), ts("ts"), rs("rust"), go_out(':go'), erl_out("erl"), cmp_src(':cmp-src'), cmp_ast(':cmp'), cpp_out("cpp")), xar_with_py_js_check(
                Td,
                "t9ctr",
                py,
                js,
                'py-syn-ok',
                'py-syn-err',
                'js-syn-ok',
                'js-syn-err',
                xar_st_m_with_val(
                    Td,
                    (ts_ok('ts-err', "t9c_traits.ts", ts, "ts"))(go_ok('go-err', "t9c_traits.go", 'go-out', "go"), rs_ok('rs-err', "t9c_traits.rs", rs, "rust"), erl_ok('erl-err', "alien_mod.erl", 'erl-out', "erl"), cpp_ok('cpp-err', "t9c_cpp.cpp", 'cpp-out', "cpp")),
                    begin
                        Nodeb = xar_which_cached("node", Td),
                        JsRun = xar_exec_expect_ok(
                            "node",
                            Nodeb,
                            [Nodeb, "-"],
                            (js ++ "\n" ++ xar_st_t9c_js_tail()),
                            "8:1",
                            "t9c-traits node",
                            (Td ++ "/x")
                        ),
                        PyRun = xar_st_run_py(Td, "t9c-traits python", py, xar_st_t9c_py_tail(), "8:1"),
                        PyChk = xar_st_t9c_py_ok(py),
                        JsChk = xar_st_t9c_js_ok(js),
                        TsChk = xar_st_t9c_ts_ok(ts),
                        RsChk = xar_st_t9c_rs_ok(rs),
                        GoChk = xar_st_t9c_go_ok('go-out'),
                        ErlChk = xar_st_t9c_erl_ok('erl-out'),
                        CppChk = xar_st_t9c_cpp_ok('cpp-out'),
                        CmpOk = xar_st_t9c_cmp_ok('cmp-src', 'cmp-ast'),
                        Edge = xar_st_t9c_edge_check(Td),
                        EdgeOk = al_at(Edge, 0),
                        Ok = case al_truthy('py-syn-ok') of
                            true ->
                                case al_truthy('js-syn-ok') of
                                    true ->
                                        case al_truthy('ts-ok') of
                                            true ->
                                                case al_truthy('go-ok') of
                                                    true ->
                                                        case al_truthy('rs-ok') of
                                                            true ->
                                                                case al_truthy('erl-ok') of
                                                                    true ->
                                                                        case al_truthy('cpp-ok') of
                                                                            true ->
                                                                                case al_truthy(PyRun) of
                                                                                    true ->
                                                                                        case al_truthy(JsRun) of
                                                                                            true ->
                                                                                                case al_truthy(PyChk) of
                                                                                                    true ->
                                                                                                        case al_truthy(JsChk) of
                                                                                                            true ->
                                                                                                                case al_truthy(TsChk) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(RsChk) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(GoChk) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(ErlChk) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(CppChk) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(CmpOk) of true -> EdgeOk; false -> nil end;
                                                                                                                                                    false -> nil
                                                                                                                                                end;
                                                                                                                                            false -> nil
                                                                                                                                        end;
                                                                                                                                    false -> nil
                                                                                                                                end;
                                                                                                                            false -> nil
                                                                                                                        end;
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        xar_st_report(
                            "t9c-traits-all-langs",
                            Ok,
                            case al_truthy(Ok) of
                                true -> "lightweight traits, impls and constrained generics across all 8 targets + py/js run=8:1 + TS/rustc/gofmt/erlc/g++ -std=c++20 + compact + edge battery ok";
                                false ->
                                    (xar_st_m_okstrs(
                                ("py-syn")('py-syn-ok', 'py-syn-err'),
                                ("js-syn")('js-syn-ok', 'js-syn-err'),
                                ("ts")('ts-ok', 'ts-err'),
                                ("go")('go-ok', 'go-err'),
                                ("rs")('rs-ok', 'rs-err'),
                                ("erl")('erl-ok', 'erl-err'),
                                ("cpp")('cpp-ok', 'cpp-err')
                            ) ++ xar_st_m_flags(
                                ("py-run")(PyRun),
                                ("js-run")(JsRun),
                                ("py")(PyChk),
                                ("js")(JsChk),
                                ("ts-c")(TsChk),
                                ("rs-c")(RsChk),
                                ("go-c")(GoChk),
                                ("erl-c")(ErlChk),
                                ("cpp-c")(CppChk),
                                ("cmp")(CmpOk)
                            ) ++ " " ++ al_at(Edge, 1))
                            end
                        )
                    end
                )
            ))
    end.

%% Alien fixture for W10-Render gap (a): multi-type-param same-trait calls, non-zero dispatch index,
%% local let aliasing and shadowing, local method shadowing, concrete args, and 3-param + `!e`.
xar_st_w10_a_src() ->
    ("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "(trait (Tag a) (tag-it ((k i64) (v a)) -> i64))\n" ++ "(trait (Size a) (size ((x a)) -> i64))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n" ++ "(impl (Ord bool) (def cmp ((x bool) (y bool)) -> i64 (if (equal x y) 0 1)))\n" ++ "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (if (equal x y) 0 1)))\n" ++ "(impl (Tag i64) (def tag-it ((k i64) (v i64)) -> i64 (fx+ k v)))\n" ++ "(impl (Tag bool) (def tag-it ((k i64) (v bool)) -> i64 (if (equal v t) k 0)))\n" ++ "(impl (Size i64) (def size ((x i64)) -> i64 x))\n" ++ "(data OptI64 (OptNone) (OptSome (v i64)))\n" ++ "(def (both (a Ord) (b Ord)) ((x a) (y b)) -> i64\n" ++ "  (let ((z y))\n" ++ "    (fx+ (cmp x x) (fx+ (cmp y y) (fx+ (cmp z y) (cmp 5 2))))))\n" ++ "(def (both-tag (a Tag) (b Tag)) ((x a) (y b)) -> i64\n" ++ "  (fx+ (tag-it 1 x) (tag-it 2 y)))\n" ++ "(def (shadow-var (a Ord) (b Ord)) ((x a) (y b)) -> i64\n" ++ "  (let ((x y)) (cmp x x)))\n" ++ "(def (shadow-method (a Ord)) ((x a)) -> i64\n" ++ "  (let ((cmp (lambda ((u i64)) -> i64 (fx+ u 1)))) (cmp 5)))\n" ++ "(def (concrete-let (a Ord)) ((x a)) -> i64\n" ++ "  (let ((k 5) (s \"a\")) (fx+ (cmp x x) (fx+ (cmp k 2) (fx+ (cmp (fx+ 1 2) 3) (cmp s \"b\"))))))\n" ++ "(def (shadow-bind-match (a Size)) ((x a) (o OptI64)) -> i64\n" ++ "  (fx+ (size x) (fx+ (bind (x y) (values 5 6) (fx+ (size x) y)) (match o ((OptSome x) (size x)) (OptNone 0)))))\n" ++ "(def (three-eff (a Ord) (b Ord) (c Ord) !e) ((x a) (y b) (z c)) -> i64 !e\n" ++ "  (fx+ (cmp x x) (fx+ (cmp y y) (cmp z z))))\n" ++ "(def main () -> i64\n" ++ "  (fx+ (both 10 t) (fx+ (both-tag 5 t) (fx+ (shadow-var 1 t) (fx+ (shadow-method 2) (fx+ (concrete-let 3) (fx+ (shadow-bind-match 4 (OptSome 7)) (three-eff 1 t 2))))))))\n").

%% Alien fixture for W10-Render gap (b1): impl for an undeclared trait must never invent `impl Ghost`.
xar_st_w10_b1_src() ->
    ("(impl (Ghost i64) (def boo ((x i64)) -> i64 (fx+ x 1)))\n" ++ "(def main () -> i64 (boo 5))\n").

%% Alien fixture for W10-Render gap (b2): function-typed trait params (including Self-referencing fn
%% types and repeated calls through a constrained generic) across Rust, C++20, Go, TS, Py, and Erl.
xar_st_w10_b2_src() ->
    ("(trait (Fold a)\n" ++ "  (fold1 ((x a) (f (fn (a i64) i64))) -> i64)\n" ++ "  (fold2 ((x a) (g (fn (i64) i64))) -> i64))\n" ++ "(impl (Fold i64)\n" ++ "  (def fold1 ((x i64) (f (fn (i64 i64) i64))) -> i64 (f x 1))\n" ++ "  (def fold2 ((x i64) (g (fn (i64) i64))) -> i64 (g x)))\n" ++ "(def (run-fold (a Fold)) ((x a) (f (fn (a i64) i64)) (g (fn (i64) i64))) -> i64\n" ++ "  (fx+ (fold1 x f) (fx+ (fold1 x f) (fold2 x g))))\n" ++ "(def main () -> i64\n" ++ "  (run-fold 5 (lambda ((a i64) (b i64)) -> i64 (fx+ a b)) (lambda ((n i64)) -> i64 (fx* n 2))))\n").

%% Alien fixture for W10-Render gap (c1): multi-method trait with different impl parameter names,
%% polymorphic `-> a` return, and zero-arg method across C++20, Go, TS, Py, and Erl.
xar_st_w10_c1_src() ->
    ("(trait (Pick a)\n" ++ "  (choose ((a1 a) (a2 a)) -> a)\n" ++ "  (tag ((k i64) (v a)) -> i64)\n" ++ "  (zero () -> i64))\n" ++ "(impl (Pick i64)\n" ++ "  (def choose ((x i64) (y i64)) -> i64 (if (fx> x y) x y))\n" ++ "  (def tag ((k i64) (n i64)) -> i64 (fx+ k n))\n" ++ "  (def zero () -> i64 0))\n" ++ "(impl (Pick str)\n" ++ "  (def choose ((s1 str) (s2 str)) -> str s1)\n" ++ "  (def tag ((k i64) (s str)) -> i64 (fx+ k (len s)))\n" ++ "  (def zero () -> i64 1))\n" ++ "(def main () -> i64 (fx+ (choose 3 7) (fx+ (tag 1 \"hi\") (zero))))\n").

%% Alien fixture for W10-Render gap (c2): length-indexed vectors `(vec i64 4)`, `(f64-vec 4)`,
%% `(f64-vec 8)`, and `i64` (with `(vec i64 4)` declared before `(f64-vec 4)`) plus constrained
%% generic with `!e` and sized-vector parameters.
xar_st_w10_c2_src() ->
    ("(trait (Score a)\n" ++ "  (score ((x a)) -> i64)\n" ++ "  (pair-up ((x a) (v (f64-vec 4))) -> (vec a 2)))\n" ++ "(impl (Score (vec i64 4))\n" ++ "  (def score ((x (vec i64 4))) -> i64 (fx+ (at x 0) 100))\n" ++ "  (def pair-up ((x (vec i64 4)) (v (f64-vec 4))) -> (vec (vec i64 4) 2) (vec x x)))\n" ++ "(impl (Score (f64-vec 4))\n" ++ "  (def score ((x (f64-vec 4))) -> i64 (int (f64-vec-ref x 0)))\n" ++ "  (def pair-up ((x (f64-vec 4)) (v (f64-vec 4))) -> (vec (f64-vec 4) 2) (vec x v)))\n" ++ "(impl (Score (f64-vec 8))\n" ++ "  (def score ((x (f64-vec 8))) -> i64 (fx+ (int (f64-vec-ref x 0)) 10))\n" ++ "  (def pair-up ((x (f64-vec 8)) (v (f64-vec 4))) -> (vec (f64-vec 8) 2) (vec x x)))\n" ++ "(impl (Score i64)\n" ++ "  (def score ((x i64)) -> i64 (fx+ x 1000))\n" ++ "  (def pair-up ((x i64) (v (f64-vec 4))) -> (vec i64 2) (vec x x)))\n" ++ "(def (combo (a Score) !e) ((x a) (ws (f64-vec 4)) (xs (vec a 3))) -> i64 !e\n" ++ "  (fx+ (score x) (int (f64-vec-ref ws 0))))\n" ++ "(def main () -> i64\n" ++ "  (let ((v4 (f64-vec-from-list (list 1.0 2.0 3.0 4.0)))\n" ++ "        (v8 (f64-vec-from-list (list 2.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0)))\n" ++ "        ((vi (vec i64 4)) (vec 3 4 5 6)))\n" ++ "    (fx+ (score v4) (fx+ (score v8) (fx+ (score vi) (score 4))))))\n").

%% Alien fixture for W10-Render gap (c3): inline module containing a trait, impl, and constrained def.
xar_st_w10_c3_src() ->
    ("(module m\n" ++ "  (export Ord cmp use-cmp)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n" ++ "  (def (use-cmp (a Ord)) ((x a) (y a)) -> i64 (cmp x y)))\n" ++ "(def main () -> i64 (m/use-cmp 5 3))\n").

%% Validate W10-Render gap (a) and (b1)/(b2) in Rust plus cross-backend checks on (b1)/(b2).
% !caps: (!io !fs !exec)
xar_st_w10_ab_check(Td) ->
    Sa = xar_st_w10_a_src(),
    Sb1 = xar_st_w10_b1_src(),
    Sb2 = xar_st_w10_b2_src(),
    Pa = xar_parse_lisp(Sa),
    Pb1 = xar_parse_lisp(Sb1),
    Pb2 = xar_parse_lisp(Sb2),
    case (al_null(al_car(Pa)) orelse al_null(al_car(Pb1)) orelse al_null(al_car(Pb2))) of
        true -> al_vec([nil, "parse error in w10 ab fixtures"]);
        false ->
            Rsa = xar_st_m_rs(Sa, al_cdr(Pa), "rust", nil),
            xar_st_m_render_src(
                Sb1,
                al_cdr(Pb1),
                (rsb1("rust"))(gob1(':go'), tsb1("ts"), pyb1("py")),
                xar_st_m_render_src(
                    Sb2,
                    al_cdr(Pb2),
                    (rsb2("rust"))(cppb2("cpp")),
                    xar_st_m_with_val(
                        Td,
                        (oka(ea, "w10_a.rs", Rsa, "rust"))(okb1(eb1, "w10_b1.rs", rsb1, "rust"), okb2(eb2, "w10_b2.rs", rsb2, "rust"), okcb2(ecb2, "w10_b2_cpp.cpp", cppb2, "cpp"), okgb1(egb1, "w10_b1.go", gob1, "go"), oktb1(etb1, "w10_b1.ts", tsb1, "ts")),
                        begin
                            ATxt = xar_has_all(
                                Rsa,
                                "A::cmp(x.clone(), x.clone())",
                                "B::cmp(y.clone(), y.clone())",
                                "B::cmp(z.clone(), y.clone())",
                                "cmp(5, 2)",
                                "A::tag_it(1, x.clone())",
                                "B::tag_it(2, y.clone())",
                                "B::cmp(x_2.clone(), x_2.clone())",
                                "cmp(5)",
                                "cmp(k, 2)",
                                "cmp(al_wrap((1 + 2)), 3)",
                                "cmp(s.to_string(), \"b\".to_string())",
                                "A::size(x.clone())",
                                "size(x_2)",
                                "C::cmp(z.clone(), z.clone())"
                            ),
                            B1Txt = case al_truthy(xar_st_m_chk(rsb1, a__has("pub fn ghost_i64_boo"), a__no("impl Ghost", "as Ghost"))) of
                                true ->
                                    ((not al_truthy(xar_str_contains_p(gob1, "var _ Ghost"))) andalso
                                        (not al_truthy(xar_str_contains_p(tsb1, ": Ghost<"))) andalso
                                        (not al_truthy(xar_str_contains_p(pyb1, "from typing import Protocol"))));
                                false -> nil
                            end,
                            B2Txt = case al_truthy(xar_st_m_chk(
                                rsb2,
                                a__has(
                                    "fn fold1(x: Self, f: impl Fn(Self, i64) -> i64) -> i64 where Self: Sized;",
                                    "fn fold2(x: Self, g: impl Fn(i64) -> i64) -> i64;",
                                    "A::fold1(x.clone(), &f)",
                                    "A::fold2(x.clone(), &g)"
                                ),
                                a__no("f.clone()")
                            )) of
                                true ->
                                    xar_str_contains_p(cppb2, "std::type_identity_t<std::function<int64_t(A, int64_t)>>");
                                false -> nil
                            end,
                            Ok = case al_truthy(oka) of
                                true ->
                                    case al_truthy(okb1) of
                                        true ->
                                            case al_truthy(okb2) of
                                                true ->
                                                    case al_truthy(okcb2) of
                                                        true ->
                                                            case al_truthy(okgb1) of
                                                                true ->
                                                                    case al_truthy(oktb1) of
                                                                        true ->
                                                                            case al_truthy(ATxt) of
                                                                                true ->
                                                                                    case al_truthy(B1Txt) of true -> B2Txt; false -> nil end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            al_vec([
                                Ok,
                                (xar_st_m_okstrs(
                                    ("a-rs")(oka, ea),
                                    ("b1-rs")(okb1, eb1),
                                    ("b2-rs")(okb2, eb2),
                                    ("b2-cpp")(okcb2, ecb2),
                                    ("b1-go")(okgb1, egb1),
                                    ("b1-ts")(oktb1, etb1)
                                ) ++ xar_st_m_flags(("a-txt")(ATxt), ("b1-txt")(B1Txt), ("b2-txt")(B2Txt)))
                            ])
                        end
                    )
                )
            )
    end.

%% Validate W10-Render gap (c) across C++20, Go, TS, Py, JS, and Erlang including live 1120 runs.
% !caps: (!io !fs !exec)
xar_st_w10_c_check(Td) ->
    Sc1 = xar_st_w10_c1_src(),
    Sc2 = xar_st_w10_c2_src(),
    Sc3 = xar_st_w10_c3_src(),
    Pc1 = xar_parse_lisp(Sc1),
    Pc2 = xar_parse_lisp(Sc2),
    Pc3 = xar_parse_lisp(Sc3),
    case (al_null(al_car(Pc1)) orelse al_null(al_car(Pc2)) orelse al_null(al_car(Pc3))) of
        true -> al_vec([nil, "parse error in w10 c fixtures"]);
        false ->
            xar_st_m_render_src(
                Sc1,
                al_cdr(Pc1),
                (c1_cpp("cpp"))(c1_go(':go')),
                xar_st_m_render_src(
                    Sc2,
                    al_cdr(Pc2),
                    (c2_cpp("cpp"))(c2_go(':go'), c2_ts("ts"), c2_py("py"), c2_js("js"), c2_erl("erl")),
                    xar_st_m_render_src(
                        Sc3,
                        al_cdr(Pc3),
                        (c3_erl("erl"))(c3_go(':go')),
                        begin
                            Fg1 = xar_path_join(Td, "w10_c1.go"),
                            Fg2 = xar_path_join(Td, "w10_c2.go"),
                            Fg3 = xar_path_join(Td, "w10_c3.go"),
                            Ft2 = xar_path_join(Td, "w10_c2.ts"),
                            Fe2 = xar_path_join(Td, "alien_mod.erl"),
                            write_file(Fg1, 'c1-go'),
                            write_file(Fg2, 'c2-go'),
                            write_file(Fg3, 'c3-go'),
                            write_file(Ft2, 'c2-ts'),
                            write_file(Fe2, 'c2-erl'),
                            {values, Okc1, Ec1} = xar_st_cpp_check_one(Td, "w10_c1_cpp", 'c1-cpp'),
                            {values, Okc2, Ec2} = xar_st_cpp_check_one(Td, "w10_c2_cpp", 'c2-cpp'),
                            {values, Okg1, Eg1} = xar_validate_go(Fg1),
                            {values, Okg2, Eg2} = xar_validate_go(Fg2),
                            {values, Okg3, Eg3} = xar_validate_go(Fg3),
                            {values, Okt2, Et2} = xar_validate_ts(Ft2),
                            {values, Oke2, Ee2} = xar_validate_erl(Fe2, Td),
                            xar_safe_unlink(Fe2),
                            xar_safe_unlink(xar_path_join(Td, "alien_mod.beam")),
                            write_file(Fe2, 'c3-erl'),
                            {values, Oke3, Ee3} = xar_validate_erl(Fe2, Td),
                            xar_safe_unlink(Fg1),
                            xar_safe_unlink(Fg2),
                            xar_safe_unlink(Fg3),
                            xar_safe_unlink(Ft2),
                            xar_safe_unlink(Fe2),
                            xar_safe_unlink(xar_path_join(Td, "alien_mod.beam")),
                            Nodeb = xar_which_cached("node", Td),
                            JsRun = xar_exec_expect_ok(
                                "node",
                                Nodeb,
                                [Nodeb, "-"],
                                ('c2-js' ++ "\nconsole.log(String(main()));\n"),
                                "1120",
                                "w10-c2 node",
                                (Td ++ "/x")
                            ),
                            PyRun = xar_st_run_py(Td, "w10-c2 python", 'c2-py', "print(main())\n", "1120"),
                            C1Txt = case al_truthy(xar_st_m_chk(
                                'c1-go',
                                a__has(
                                    "func choose(x any, y any) any {",
                                    "return pickStrChoose(x.(string), y.(string))",
                                    "return pickStrTag(k.(int64), n.(string))"
                                ),
                                a__no("s1.(string)")
                            )) of
                                true ->
                                    xar_str_contains_p('c1-cpp', "pick_str_zero()");
                                false -> nil
                            end,
                            C2Txt = case al_truthy(xar_has_all(
                                'c2-ts',
                                "x instanceof Float64Array && x.length === 4",
                                "x instanceof Float64Array && x.length === 8",
                                "Array.isArray(x) && x.length === 4"
                            )) of
                                true ->
                                    case al_truthy(xar_has_all(
                                        'c2-go',
                                        "len(x.([]float64 /* len=4 */)) == 4",
                                        "len(x.([]float64 /* len=8 */)) == 8",
                                        "func pairUp(x any, v any) any {"
                                    )) of
                                        true ->
                                            case al_truthy(xar_has_all(
                                                'c2-erl',
                                                "element(1, X) =:= al_vec",
                                                "length(element(2, X)) =:= 4",
                                                "length(element(2, X)) =:= 8",
                                                "is_float(hd(element(2, X)))"
                                            )) of
                                                true ->
                                                    xar_str_contains_p('c2-cpp', "score_f64_vec_8_score");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            C3Txt = case al_truthy(xar_str_contains_p('c3-erl', "m__cmp(X, Y).")) of
                                true ->
                                    xar_str_contains_p('c3-go', "return m__ordI64Cmp(x, y)");
                                false -> nil
                            end,
                            Ok = case al_truthy(Okc1) of
                                true ->
                                    case al_truthy(Okc2) of
                                        true ->
                                            case al_truthy(Okg1) of
                                                true ->
                                                    case al_truthy(Okg2) of
                                                        true ->
                                                            case al_truthy(Okg3) of
                                                                true ->
                                                                    case al_truthy(Okt2) of
                                                                        true ->
                                                                            case al_truthy(Oke2) of
                                                                                true ->
                                                                                    case al_truthy(Oke3) of
                                                                                        true ->
                                                                                            case al_truthy(PyRun) of
                                                                                                true ->
                                                                                                    case al_truthy(JsRun) of
                                                                                                        true ->
                                                                                                            case al_truthy(C1Txt) of
                                                                                                                true ->
                                                                                                                    case al_truthy(C2Txt) of true -> C3Txt; false -> nil end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            al_vec([
                                Ok,
                                (xar_st_m_okstrs(("c1-cpp")(Okc1, Ec1), ("c2-cpp")(Okc2, Ec2), ("g")(Okg1, Eg1)) ++ "/" ++ xar_okstr(Okg2, Eg2) ++ "/" ++ xar_okstr(Okg3, Eg3) ++ " ts=" ++ xar_okstr(Okt2, Et2) ++ " erl=" ++ xar_okstr(Oke2, Ee2) ++ "/" ++ xar_okstr(Oke3, Ee3) ++ xar_st_m_flags(("py-run")(PyRun), ("js-run")(JsRun), ("txt")(C1Txt)) ++ "/" ++ xar_st_m_tf(C2Txt) ++ "/" ++ xar_st_m_tf(C3Txt))
                            ])
                        end
                    )
                )
            )
    end.

%% Self-test case 44: W10-Render gaps (a) Rust multi-type-param same-trait qualification, (b) no
%% invented Rust impls for undeclared traits and `(fn ...)` trait params, and (c) multi-method,
%% effect + trait, sized-vector dispatch, and module-scoped trait fixes across all backends.
% !caps: (!io !fs !exec)
xar_st_w10_render_gaps(Td) ->
    Ab = xar_st_w10_ab_check(Td),
    Cc = xar_st_w10_c_check(Td),
    Ok = case al_truthy(al_at(Ab, 0)) of true -> al_at(Cc, 0); false -> nil end,
    xar_st_report(
        "w10-render-gaps",
        Ok,
        case al_truthy(Ok) of
            true -> "Rust multi-tp same-trait + undeclared-trait + fn-param + C++20/Go/TS/Py/Erl multi-method/eff/sized-vec/module ok (py/js run=1120)";
            false -> (al_at(Ab, 1) ++ " " ++ al_at(Cc, 1))
        end
    ).

%% Execute rendered JavaScript plus a driver tail under `node` (skipping cleanly when absent) and
%% compare trimmed stdout against `want`.
% !caps: (!io !fs !exec)
xar_st_run_js(Td, Label, Js, Tail, Want) ->
    Nodeb = xar_which_cached("node", Td),
    case (Nodeb =:= "") of
        true ->
            xar_skip("node", Label, (Td ++ "/x")),
            true;
        false ->
            R = sys_exec([Nodeb, "-"], (Js ++ "\n" ++ Tail ++ "\n")),
            ((al_car(R) =:= 0) andalso (xar_trim(al_car(al_cdr(R))) =:= Want))
    end.

%% Strip TypeScript annotations via Node `stripTypeScriptTypes` and execute under ESM Node,
%% comparing trimmed stdout against `want` (skipping cleanly when unavailable).
% !caps: (!io !fs !exec)
xar_st_run_ts(Td, Label, Ts, Tail, Want) ->
    Nodeb = xar_which_cached("node", Td),
    case (Nodeb =:= "") of
        true ->
            xar_skip("node", Label, (Td ++ "/x")),
            true;
        false ->
            Tp = xar_path_join(Td, ("run_" ++ Label ++ ".ts")),
            _W = write_file(Tp, (Ts ++ "\n" ++ Tail ++ "\n")),
            JsCmd = ("const fs=require('fs'), m=require('module'), cp=require('child_process');" ++ "if(typeof m.stripTypeScriptTypes!=='function'){process.stdout.write('NO_STRIP_TS');process.exit(0);}" ++ "const out=m.stripTypeScriptTypes(fs.readFileSync(process.argv[1],'utf8'),{mode:'transform'});" ++ "const r=cp.spawnSync(process.execPath,['--input-type=module'],{input:out,encoding:'utf8'});" ++ "if(r.status!==0){process.stderr.write(r.stderr||'ts exec failed');process.exit(r.status||1);}" ++ "process.stdout.write(r.stdout||'');"),
            R = sys_exec([Nodeb, "-e", JsCmd, Tp], ""),
            xar_safe_unlink(Tp),
            case ((al_car(R) =:= 0) andalso (al_nth(1, R) =:= "NO_STRIP_TS")) of
                true ->
                    xar_skip("node(stripTypeScriptTypes)", Label, (Td ++ "/x")),
                    true;
                false -> ((al_car(R) =:= 0) andalso (xar_trim(al_car(al_cdr(R))) =:= Want))
            end
    end.

%% Compile and execute a rendered C++20 program plus a `main()` driver under `g++ -std=c++20 -Werror`.
% !caps: (!io !fs !exec)
xar_st_run_cpp_one(Td, Stem, Cpp, Tail, Want) ->
    Cp = xar_path_join(Td, (Stem ++ ".cpp")),
    write_file(Cp, (Cpp ++ "\n" ++ Tail ++ "\n")),
    {values, Ok, _Err} = xar_compile_run_cpp("g++", Cp, Td, (Want ++ "\n")),
    xar_safe_unlink(Cp),
    Ok.

%% Render one multi-impl trait fixture to py/js/ts/erl/cpp and execute all 5 targets, asserting exact
%% Alien parity on every target.
% !caps: (!io !fs !exec)
xar_st_t10_run5(Td, Stem, Src, PyTail, JsTail, TsTail, CppTail, PyWant, JsWant, ErlWant, CppWant) ->
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> al_vec([nil, (Stem ++ ":parse-err")]);
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render_src(
                Src,
                Forms,
                (py("py"))(js("js"), ts("ts"), erl("erl"), cpp("cpp")),
                begin
                    OkPy = xar_st_run_py(Td, (Stem ++ "-py"), py, PyTail, PyWant),
                    OkJs = xar_st_run_js(Td, (Stem ++ "-js"), js, JsTail, JsWant),
                    OkTs = xar_st_run_ts(Td, (Stem ++ "-ts"), ts, TsTail, JsWant),
                    OkErl = xar_st_run_erl(Td, (Stem ++ "-erl"), erl, "alien_mod:main()", ErlWant),
                    OkCpp = xar_st_run_cpp_one(Td, (Stem ++ "_cpp"), cpp, CppTail, CppWant),
                    Ok = case al_truthy(OkPy) of
                        true ->
                            case al_truthy(OkJs) of
                                true ->
                                    case al_truthy(OkTs) of
                                        true ->
                                            case al_truthy(OkErl) of true -> OkCpp; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    al_vec([
                        Ok,
                        (Stem ++ "=" ++ case al_truthy(OkPy) of
                            true -> "P";
                            false -> "p"
                        end ++ case al_truthy(OkJs) of
                            true -> "J";
                            false -> "j"
                        end ++ case al_truthy(OkTs) of
                            true -> "T";
                            false -> "t"
                        end ++ case al_truthy(OkErl) of
                            true -> "E";
                            false -> "e"
                        end ++ case al_truthy(OkCpp) of
                            true -> "C";
                            false -> "c"
                        end)
                    ])
                end
            )
    end.

%% Self-test case 45: M4 multi-impl trait dispatch parity across Python, JS, TS, Erlang, and C++20
%% covering `sym`+`bool`, multi-`struct` (`Point`+`Box`), multi-ADT (`Color`+`Shape`+`i64`), `bool`+`str`,
%% module-scoped ADT (`geo/Color`+`i64`, M-C), and fail-closed TS dispatch on identical-field structs (M-D).
% !caps: (!io !fs !exec)
xar_st_t10_multi_impl_traits(Td) ->
    SSb = ("(trait (Rank a) (rank ((x a)) -> i64))\n" ++ "(impl (Rank sym) (def rank ((x sym)) -> i64 (len (str x))))\n" ++ "(impl (Rank bool) (def rank ((x bool)) -> i64 (if x 1 0)))\n" ++ "(def main () -> (list i64)\n" ++ "  (let (((f bool) nil))\n" ++ "    (list (rank 'abc) (rank 'z) (rank t) (rank f) (rank (equal 1 2)))))\n"),
    SSt = ("(struct Point (px i64) (py i64))\n" ++ "(struct Box (w i64) (h i64))\n" ++ "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "(impl (Ord Point) (def cmp ((x Point) (y Point)) -> i64 (- (+ (Point-px x) (Point-py x)) (+ (Point-px y) (Point-py y)))))\n" ++ "(impl (Ord Box) (def cmp ((x Box) (y Box)) -> i64 (- (* (Box-w x) (Box-h x)) (* (Box-w y) (Box-h y)))))\n" ++ "(def main () -> (list i64)\n" ++ "  (let* ((p1 (make-Point 1 2)) (p2 (make-Point 5 5)) (b1 (make-Box 2 3)) (b2 (make-Box 1 1)))\n" ++ "    (list (cmp p1 p2) (cmp p2 p1) (cmp b1 b2) (cmp b2 b2))))\n"),
    SAdt = ("(data Color (Red (shade i64)) (Blue (shade i64)))\n" ++ "(data Shape Zero (Circle (r i64)) (Square (s i64)))\n" ++ "(trait (Rank a) (rank ((x a)) -> i64))\n" ++ "(impl (Rank Color) (def rank ((x Color)) -> i64 (match x ((Red s) s) ((Blue s) (+ 100 s)))))\n" ++ "(impl (Rank Shape) (def rank ((x Shape)) -> i64 (match x (Zero 0) ((Circle r) (* 3 r)) ((Square s) (* s s)))))\n" ++ "(impl (Rank i64) (def rank ((x i64)) -> i64 (+ 1000 x)))\n" ++ "(def (twice (a Rank)) ((x a)) -> i64 (* 2 (rank x)))\n" ++ "(def main () -> (list i64)\n" ++ "  (list (rank (Red 3)) (rank (Blue 3)) (rank (Zero)) (rank (Circle 4)) (rank (Square 5)) (rank 7) (twice (Red 4)) (twice (Blue 4))))\n"),
    SBs = ("(trait (Show a) (sh ((x a)) -> str))\n" ++ "(impl (Show bool) (def sh ((x bool)) -> str (if x \"TRUE\" \"FALSE\")))\n" ++ "(impl (Show str) (def sh ((x str)) -> str (cat \"S:\" x)))\n" ++ "(def (wrap (a Show)) ((x a)) -> str (sh x))\n" ++ "(def main () -> (list str)\n" ++ "  (let (((f bool) nil))\n" ++ "    (list (sh t) (sh f) (sh (equal 1 2)) (sh \"abc\") (wrap t) (wrap f) (wrap \"hi\"))))\n"),
    SMod = ("(module geo\n" ++ "  (export Color Red Blue)\n" ++ "  (data Color (Red (shade i64)) (Blue (shade i64))))\n" ++ "(trait (Rank a) (rank ((x a)) -> i64))\n" ++ "(impl (Rank geo/Color) (def rank ((x geo/Color)) -> i64 (match x ((geo/Red s) s) ((geo/Blue s) (+ 100 s)))))\n" ++ "(impl (Rank i64) (def rank ((x i64)) -> i64 (+ 1000 x)))\n" ++ "(def main () -> (list i64) (list (rank (geo/Red 5)) (rank (geo/Blue -3)) (rank 7)))\n"),
    SDup = ("(struct Point (x i64) (y i64))\n" ++ "(struct Vec2 (x i64) (y i64))\n" ++ "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "(impl (Ord Point) (def cmp ((x Point) (y Point)) -> i64 (+ (- (Point-x x) (Point-x y)) (- (Point-y x) (Point-y y)))))\n" ++ "(impl (Ord Vec2) (def cmp ((x Vec2) (y Vec2)) -> i64 (- (* (Vec2-x x) (Vec2-y x)) (* (Vec2-x y) (Vec2-y y)))))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n" ++ "(def main () -> (list i64)\n" ++ "  (let* ((p1 (make-Point 1 2)) (p2 (make-Point 5 5)) (v1 (make-Vec2 2 3)) (v2 (make-Vec2 1 1)))\n" ++ "    (list (cmp p1 p2) (cmp v1 v2) (cmp 10 3))))\n"),
    CppVecI64 = ("#include <iostream>\n" ++ "int main() { auto v = main_(); for (size_t i = 0; i < v.size(); ++i) std::cout << (i ? \",\" : \"\") << v[i]; std::cout << \"\\n\"; return 0; }"),
    CppVecStr = CppVecI64,
    R1 = xar_st_t10_run5(
        Td,
        "t10_sb",
        SSb,
        "print(main())",
        "console.log(main().map(String).join(','));",
        "console.log(main().map(String).join(','));",
        CppVecI64,
        "[3, 1, 1, 0, 0]",
        "3,1,1,0,0",
        "[3,1,1,0,0]",
        "3,1,1,0,0"
    ),
    R2 = xar_st_t10_run5(
        Td,
        "t10_st",
        SSt,
        "make_point = Point\nmake_box = Box\npoint_px = lambda p: p.px\npoint_py = lambda p: p.py\nbox_w = lambda b: b.w\nbox_h = lambda b: b.h\nprint(main())",
        "const makePoint=(px,py)=>new Point(px,py), makeBox=(w,h)=>new Box(w,h), pointPx=p=>p.px, pointPy=p=>p.py, boxW=b=>b.w, boxH=b=>b.h; console.log(main().map(String).join(','));",
        "const makePoint=(px:bigint,py:bigint):Point=>({px,py}), makeBox=(w:bigint,h:bigint):Box=>({w,h}), pointPx=(p:Point)=>p.px, pointPy=(p:Point)=>p.py, boxW=(b:Box)=>b.w, boxH=(b:Box)=>b.h; console.log(main().map(String).join(','));",
        CppVecI64,
        "[-7, 7, 5, 0]",
        "-7,7,5,0",
        "[-7,7,5,0]",
        "-7,7,5,0"
    ),
    R3 = xar_st_t10_run5(
        Td,
        "t10_adt",
        SAdt,
        "print(main())",
        "console.log(main().map(String).join(','));",
        "console.log(main().map(String).join(','));",
        CppVecI64,
        "[3, 103, 0, 12, 25, 1007, 8, 208]",
        "3,103,0,12,25,1007,8,208",
        "[3,103,0,12,25,1007,8,208]",
        "3,103,0,12,25,1007,8,208"
    ),
    R4 = xar_st_t10_run5(
        Td,
        "t10_bs",
        SBs,
        "print(main())",
        "console.log(main().join(','));",
        "console.log(main().join(','));",
        CppVecStr,
        "['TRUE', 'FALSE', 'FALSE', 'S:abc', 'TRUE', 'FALSE', 'S:hi']",
        "TRUE,FALSE,FALSE,S:abc,TRUE,FALSE,S:hi",
        "[\"TRUE\",\"FALSE\",\"FALSE\",\"S:abc\",\"TRUE\",\"FALSE\",\"S:hi\"]",
        "TRUE,FALSE,FALSE,S:abc,TRUE,FALSE,S:hi"
    ),
    R5 = xar_st_t10_run5(
        Td,
        "t10_mod",
        SMod,
        "print(main())",
        "console.log(main().map(String).join(','));",
        "console.log(main().map(String).join(','));",
        CppVecI64,
        "[5, 97, 1007]",
        "5,97,1007",
        "[5,97,1007]",
        "5,97,1007"
    ),
    PDup = xar_parse_lisp(SDup),
    R6 = case al_null(al_car(PDup)) of
        true -> al_vec([nil, "t10_dup:parse-err"]);
        false ->
            Fs = al_cdr(PDup),
            xar_st_m_render_src(
                SDup,
                Fs,
                (py("py"))(js("js"), ts("ts"), erl("erl"), cpp("cpp")),
                begin
                    OkPy = xar_st_run_py(
                        Td,
                        "t10_dup-py",
                        py,
                        "make_point = Point\nmake_vec2 = Vec2\npoint_x = lambda p: p.x\npoint_y = lambda p: p.y\nvec2_x = lambda v: v.x\nvec2_y = lambda v: v.y\nprint(main())",
                        "[-7, 5, 7]"
                    ),
                    OkJs = xar_st_run_js(
                        Td,
                        "t10_dup-js",
                        js,
                        "const makePoint=(x,y)=>new Point(x,y), makeVec2=(x,y)=>new Vec2(x,y), pointX=p=>p.x, pointY=p=>p.y, vec2X=v=>v.x, vec2Y=v=>v.y; console.log(main().map(String).join(','));",
                        "-7,5,7"
                    ),
                    OkTsTxt = xar_st_m_chk(
                        ts,
                        a__has("ambiguous TypeScript struct dispatch for cmp: Point, Vec2"),
                        a__no("export const cmp =")
                    ),
                    OkTsRun = xar_st_run_ts(
                        Td,
                        "t10_dup-ts",
                        ts,
                        ("const makePoint=(x:bigint,y:bigint):Point=>({x,y}), makeVec2=(x:bigint,y:bigint):Vec2=>({x,y}), pointX=(p:Point)=>p.x, pointY=(p:Point)=>p.y, vec2X=(v:Vec2)=>v.x, vec2Y=(v:Vec2)=>v.y;\n" ++ "let e1='', e2='';\n" ++ "try { cmp(makePoint(1n,2n), makePoint(5n,5n)); } catch (e: any) { e1 = e.message; }\n" ++ "try { cmp(makeVec2(2n,3n), makeVec2(1n,1n)); } catch (e: any) { e2 = e.message; }\n" ++ "console.log(String(cmp(10n,3n)) + '|' + String(e1.includes('ambiguous')) + '|' + String(e2.includes('ambiguous')));\n"),
                        "7|true|true"
                    ),
                    OkErl = xar_st_run_erl(Td, "t10_dup-erl", erl, "alien_mod:main()", "[-7,5,7]"),
                    OkCpp = xar_st_run_cpp_one(Td, "t10_dup_cpp", cpp, CppVecI64, "-7,5,7"),
                    Ok6 = case al_truthy(OkPy) of
                        true ->
                            case al_truthy(OkJs) of
                                true ->
                                    case al_truthy(OkTsTxt) of
                                        true ->
                                            case al_truthy(OkTsRun) of
                                                true ->
                                                    case al_truthy(OkErl) of true -> OkCpp; false -> nil end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    al_vec([
                        Ok6,
                        ("t10_dup=" ++ case al_truthy(OkPy) of
                            true -> "P";
                            false -> "p"
                        end ++ case al_truthy(OkJs) of
                            true -> "J";
                            false -> "j"
                        end ++ case (al_truthy(OkTsTxt) andalso al_truthy(OkTsRun)) of
                            true -> "T";
                            false -> "t"
                        end ++ case al_truthy(OkErl) of
                            true -> "E";
                            false -> "e"
                        end ++ case al_truthy(OkCpp) of
                            true -> "C";
                            false -> "c"
                        end)
                    ])
                end
            )
    end,
    Ok = case al_truthy(al_at(R1, 0)) of
        true ->
            case al_truthy(al_at(R2, 0)) of
                true ->
                    case al_truthy(al_at(R3, 0)) of
                        true ->
                            case al_truthy(al_at(R4, 0)) of
                                true ->
                                    case al_truthy(al_at(R5, 0)) of true -> al_at(R6, 0); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    OkT10 = xar_st_report(
        "t10-multi-impl-traits",
        Ok,
        case al_truthy(Ok) of
            true -> "sym+bool, struct+struct, multi-ADT+i64, bool+str, module-ADT, and TS identical-field fail-closed dispatch verified across Py/JS/TS/Erl/C++20";
            false -> (al_at(R1, 1) ++ " " ++ al_at(R2, 1) ++ " " ++ al_at(R3, 1) ++ " " ++ al_at(R4, 1) ++ " " ++ al_at(R5, 1) ++ " " ++ al_at(R6, 1))
        end
    ),
    OkMod = xar_st_t9c_mod_traits(Td),
    case al_truthy(OkT10) of true -> OkMod; false -> nil end.

%% Validate and execute a rendered Go program with `go build` (printing `goCheck(7, 2)`), reporting `[SKIP]` if `go` is absent.
% !caps: (!io !fs !exec)
% -spec xar_st_run_go_ex(any(), string(), string(), string(), string()) -> any().
xar_st_run_go_ex(Td, Tag, Src, Tail, Want) ->
    Gob = xar_which_cached("go", (Td ++ "/x")),
    case (Gob =:= "") of
        true ->
            xar_skip("go", (Tag ++ " go build"), (Td ++ "/x")),
            true;
        false ->
            PkgLine = "package alien\n",
            Pos = string_find(Src, PkgLine, 0),
            MainHdr = "package main\nimport \"fmt\"\nfunc main() { fmt.Println(goCheck(7, 2)) }\n",
            Full0 = case (Pos >= 0) of
                true -> (al_sub(Src, 0, Pos) ++ MainHdr ++ al_sub(Src, al_wrap((Pos + al_len(PkgLine))), al_len(Src)));
                false -> Src
            end,
            Full = case (al_len(Tail) > 0) of
                true -> (Full0 ++ "\n" ++ Tail ++ "\n");
                false -> Full0
            end,
            Gp = xar_path_join(Td, (Tag ++ "_main.go")),
            Bin = xar_path_join(Td, (Tag ++ "_bin")),
            write_file(Gp, Full),
            Bres = sys_exec([Gob, "build", "-o", Bin, Gp], ""),
            xar_safe_unlink(Gp),
            case (not (al_car(Bres) =:= 0)) of
                true ->
                    xar_safe_unlink(Bin),
                    nil;
                false ->
                    Rres = sys_exec([Bin], ""),
                    xar_safe_unlink(Bin),
                    ((al_car(Rres) =:= 0) andalso (xar_trim(al_car(al_cdr(Rres))) =:= Want))
            end
    end.

%% Validate and execute a rendered Go program without extra helper shims.
% !caps: (!io !fs !exec)
% -spec xar_st_run_go(any(), string(), string(), string()) -> any().
xar_st_run_go(Td, Tag, Src, Want) ->
    xar_st_run_go_ex(Td, Tag, Src, "", Want).

%% Verify same-named struct impls across modules (`m/Pt` and `n/Pt` implementing `a/Show`) across
%% Python, JS, TS, Erlang, and Go with live execution and zero impl-record label collisions.
% !caps: (!io !fs !exec)
xar_st_t9c_same_struct(Td) ->
    SSameSt = ("(module a\n" ++ "  (export Show show)\n" ++ "  (trait (Show a) (show ((x a)) -> i64)))\n" ++ "(module m\n" ++ "  (import a)\n" ++ "  (export Pt mk)\n" ++ "  (struct Pt (x i64))\n" ++ "  (def mk ((x i64)) -> Pt (make-pt x))\n" ++ "  (impl (Show Pt) (def show ((p Pt)) -> i64 (+ (pt-x p) 1000))))\n" ++ "(module n\n" ++ "  (import a)\n" ++ "  (export Pt mk)\n" ++ "  (struct Pt (u i64) (v i64))\n" ++ "  (def mk ((y i64)) -> Pt (make-pt y y))\n" ++ "  (impl (Show Pt) (def show ((p Pt)) -> i64 (+ (+ (pt-u p) (pt-v p)) 100))))\n" ++ "(import a)\n" ++ "(import m :as mm)\n" ++ "(import n :as nn)\n" ++ "(def main () -> (list i64) (list (show (mm/mk 3)) (show (nn/mk 4))))\n"),
    SGoSt = ("(module a\n" ++ "  (export Show show)\n" ++ "  (trait (Show a) (show ((x a)) -> i64)))\n" ++ "(module m\n" ++ "  (import a)\n" ++ "  (export Pt mk)\n" ++ "  (struct Pt (x i64))\n" ++ "  (def mk ((x i64)) -> Pt (make-pt x))\n" ++ "  (impl (Show Pt) (def show ((p Pt)) -> i64 (+ (pt-x p) 1000))))\n" ++ "(module n\n" ++ "  (import a)\n" ++ "  (export Pt mk)\n" ++ "  (struct Pt (u i64) (v i64))\n" ++ "  (def mk ((y i64)) -> Pt (make-pt y y))\n" ++ "  (impl (Show Pt) (def show ((p Pt)) -> i64 (+ (+ (pt-u p) (pt-v p)) 100))))\n" ++ "(import a)\n" ++ "(import m :as mm)\n" ++ "(import n :as nn)\n" ++ "(def go-check ((a i64) (b i64)) -> i64 (+ (* 1000 (show (mm/mk a))) (show (nn/mk b))))\n"),
    PSt = xar_parse_lisp(SSameSt),
    PGo = xar_parse_lisp(SGoSt),
    case (al_null(al_car(PSt)) orelse al_null(al_car(PGo))) of
        true -> al_vec([nil, "same_struct=parse-err"]);
        false ->
            xar_st_m_render_src(
                SSameSt,
                al_cdr(PSt),
                (py("py"))(js("js"), ts("ts"), erl("erl")),
                begin
                    {values, GoSrc, _A, _B, _C, _D} = xar_render_go_program_src(SGoSt, al_cdr(PGo), nil),
                    Fg = xar_path_join(Td, "t9c_same_struct.go"),
                    write_file(Fg, GoSrc),
                    {values, OkGf, _EGf} = xar_validate_go(Fg),
                    xar_safe_unlink(Fg),
                    OkPyTxt = xar_has_all(py, "class A__Show_m_pt:", "class A__Show_n_pt:"),
                    OkPyRun = xar_st_run_py(
                        Td,
                        "t9c_st_py",
                        py,
                        "m__make_pt = M__Pt\nn__make_pt = N__Pt\nm__pt_x = lambda p: p.x\nn__pt_u = lambda p: p.u\nn__pt_v = lambda p: p.v\nprint(main())",
                        "[1003, 108]"
                    ),
                    OkJsTxt = xar_has_all(js, "const A__Show_m_pt =", "const A__Show_n_pt ="),
                    OkJsRun = xar_st_run_js(
                        Td,
                        "t9c_st_js",
                        js,
                        "const m__makePt=x=>new M__Pt(x), n__makePt=(u,v)=>new N__Pt(u,v), m__ptX=p=>p.x, n__ptU=p=>p.u, n__ptV=p=>p.v; console.log(main().map(String).join(','));",
                        "1003,108"
                    ),
                    OkTsRun = xar_st_run_ts(
                        Td,
                        "t9c_st_ts",
                        ts,
                        "const makePt=(a:bigint,b?:bigint):any=>b===undefined?{x:a}:{u:a,v:b}, ptX=(p:any)=>p.x, ptU=(p:any)=>p.u, ptV=(p:any)=>p.v; console.log(main().map(String).join(','));",
                        "1003,108"
                    ),
                    OkErlRun = xar_st_run_erl(Td, "t9c_st_erl", erl, "alien_mod:main()", "[1003,108]"),
                    OkGoTxt = xar_has_all(GoSrc, "type A__ShowMPt struct{}", "type A__ShowNPt struct{}"),
                    OkGoRun = xar_st_run_go_ex(
                        Td,
                        "t9c_st_go",
                        GoSrc,
                        "func m__ptX(p M__Pt) int64 { return p.X }\nfunc n__ptU(p N__Pt) int64 { return p.U }\nfunc n__ptV(p N__Pt) int64 { return p.V }",
                        "1007104"
                    ),
                    Ok = case al_truthy(OkPyTxt) of
                        true ->
                            case al_truthy(OkPyRun) of
                                true ->
                                    case al_truthy(OkJsTxt) of
                                        true ->
                                            case al_truthy(OkJsRun) of
                                                true ->
                                                    case al_truthy(OkTsRun) of
                                                        true ->
                                                            case al_truthy(OkErlRun) of
                                                                true ->
                                                                    case al_truthy(OkGf) of
                                                                        true ->
                                                                            case al_truthy(OkGoTxt) of true -> OkGoRun; false -> nil end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    al_vec([
                        Ok,
                        ("same_struct=" ++ case (al_truthy(OkPyTxt) andalso al_truthy(OkPyRun)) of
                            true -> "P";
                            false -> "p"
                        end ++ case (al_truthy(OkJsTxt) andalso al_truthy(OkJsRun)) of
                            true -> "J";
                            false -> "j"
                        end ++ case al_truthy(OkTsRun) of
                            true -> "T";
                            false -> "t"
                        end ++ case al_truthy(OkErlRun) of
                            true -> "E";
                            false -> "e"
                        end ++ case (al_truthy(OkGf) andalso al_truthy(OkGoTxt) andalso al_truthy(OkGoRun)) of
                            true -> "G";
                            false -> "g"
                        end)
                    ])
                end
            )
    end.

%% Self-test case 46: module-scoped traits, same-name traits across modules, cross-module caller impls
%% through constrained generics (C++20 prototype hoisting), and same-named struct impls across modules
%% across all 7 targets (Python, JS, TS, Rust, Go, C++20, and Erlang) with live execution checks.
% !caps: (!io !fs !exec)
xar_st_t9c_mod_traits(Td) ->
    SExp = ("(module m\n" ++ "  (export Ord)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n" ++ "  (impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y)))))\n" ++ "(import m)\n" ++ "(def main () -> (list i64) (list (cmp 7 2) (m/cmp 2 7) (cmp \"abc\" \"z\")))\n"),
    SSame = ("(module m\n" ++ "  (export Ord cmp)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y))))\n" ++ "(module n\n" ++ "  (export Ord cmp)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (+ x y))))\n" ++ "(import m :as mm)\n" ++ "(import n :as nn)\n" ++ "(def main () -> (list i64) (list (mm/cmp 7 2) (nn/cmp 7 2)))\n"),
    SCross = ("(module m\n" ++ "  (export Ord cmp)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y))))\n" ++ "(import m :only (Ord cmp))\n" ++ "(struct Box (w i64))\n" ++ "(impl (Ord Box) (def cmp ((x Box) (y Box)) -> i64 (- (box-w x) (box-w y))))\n" ++ "(def main () -> (list i64) (list (cmp 9 4) (m/cmp 1 3) (cmp (make-box 7) (make-box 2))))\n"),
    SCallerGen = ("(module m\n" ++ "  (export Ord twice)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n" ++ "  (def (twice (a Ord)) ((x a) (y a)) -> i64 (+ (cmp x y) (cmp x y))))\n" ++ "(import m)\n" ++ "(struct Box (w i64))\n" ++ "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y))))\n" ++ "(impl (Ord Box) (def cmp ((x Box) (y Box)) -> i64 (- (box-w x) (box-w y))))\n" ++ "(def main () -> (list i64) (list (twice 5 2) (twice \"abcd\" \"z\") (twice (make-box 7) (make-box 2))))\n"),
    SGo = ("(module m\n" ++ "  (export Ord)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n" ++ "  (impl (Ord str) (def cmp ((x str) (y str)) -> i64 (- (len x) (len y)))))\n" ++ "(module n\n" ++ "  (export Ord cmp)\n" ++ "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (+ x y))))\n" ++ "(import m)\n" ++ "(import n :as nn)\n" ++ "(def go-check ((a i64) (b i64)) -> i64 (+ (* 100 (cmp a b)) (+ (* 10 (m/cmp b a)) (+ (cmp \"abc\" \"z\") (nn/cmp a b)))))\n"),
    CppVecI64 = ("#include <iostream>\n" ++ "int main() { auto v = main_(); for (size_t i = 0; i < v.size(); ++i) std::cout << (i ? \",\" : \"\") << v[i]; std::cout << \"\\n\"; return 0; }"),
    R1 = xar_st_t10_run5(
        Td,
        "t9c_mod_exp",
        SExp,
        "print(main())",
        "console.log(main().map(String).join(','));",
        "console.log(main().map(String).join(','));",
        CppVecI64,
        "[5, -5, 2]",
        "5,-5,2",
        "[5,-5,2]",
        "5,-5,2"
    ),
    R2 = xar_st_t10_run5(
        Td,
        "t9c_mod_same",
        SSame,
        "print(main())",
        "console.log(main().map(String).join(','));",
        "console.log(main().map(String).join(','));",
        CppVecI64,
        "[5, 9]",
        "5,9",
        "[5,9]",
        "5,9"
    ),
    R3 = xar_st_t10_run5(
        Td,
        "t9c_mod_cross",
        SCross,
        "make_box = Box\nbox_w = lambda b: b.w\nprint(main())",
        "const makeBox=(w)=>new Box(w), boxW=b=>b.w; console.log(main().map(String).join(','));",
        "const makeBox=(w:bigint):Box=>({w}), boxW=(b:Box)=>b.w; console.log(main().map(String).join(','));",
        CppVecI64,
        "[5, -2, 5]",
        "5,-2,5",
        "[5,-2,5]",
        "5,-2,5"
    ),
    R4 = xar_st_t10_run5(
        Td,
        "t9c_mod_caller_gen",
        SCallerGen,
        "make_box = Box\nbox_w = lambda b: b.w\nprint(main())",
        "const makeBox=(w)=>new Box(w), boxW=b=>b.w; console.log(main().map(String).join(','));",
        "const makeBox=(w:bigint):Box=>({w}), boxW=(b:Box)=>b.w; console.log(main().map(String).join(','));",
        CppVecI64,
        "[6, 6, 10]",
        "6,6,10",
        "[6,6,10]",
        "6,6,10"
    ),
    R5 = xar_st_t9c_same_struct(Td),
    PSame = xar_parse_lisp(SSame),
    PCross = xar_parse_lisp(SCross),
    PGo = xar_parse_lisp(SGo),
    case (al_null(al_car(PSame)) orelse al_null(al_car(PCross)) orelse al_null(al_car(PGo))) of
        true -> xar_st_report("t9c-mod-traits", nil, "parse error in t9c-mod-traits fixtures");
        false ->
            {values, RsSame, _A1, _B1, _C1, _D1} = xar_render_program_src(SSame, al_cdr(PSame), "rust", nil),
            {values, RsCross, _A2, _B2, _C2, _D2} = xar_render_program_src(SCross, al_cdr(PCross), "rust", nil),
            {values, GoSrc, _A3, _B3, _C3, _D3} = xar_render_go_program_src(SGo, al_cdr(PGo), nil),
            Fr = xar_path_join(Td, "t9c_mod_same.rs"),
            Fg = xar_path_join(Td, "t9c_mod_traits.go"),
            write_file(Fr, RsSame),
            write_file(Fg, GoSrc),
            {values, OkRs, ERs} = xar_validate_rust(Fr, Td),
            {values, OkGf, EGf} = xar_validate_go(Fg),
            xar_safe_unlink(Fr),
            xar_safe_unlink(Fg),
            OkGoRun = xar_st_run_go(Td, "t9c_mod_go", GoSrc, "461"),
            OkRsTxt = xar_has_all(RsCross, "use crate::m::{Ord, cmp};", "impl crate::m::Ord for Box {"),
            OkGoTxt = xar_has_all(
                GoSrc,
                "type M__Ord[A any] interface {",
                "type N__Ord[A any] interface {",
                "type M__OrdI64 struct{}",
                "type N__OrdI64 struct{}",
                "func m__cmp(",
                "func n__cmp("
            ),
            Ok = case al_truthy(al_at(R1, 0)) of
                true ->
                    case al_truthy(al_at(R2, 0)) of
                        true ->
                            case al_truthy(al_at(R3, 0)) of
                                true ->
                                    case al_truthy(al_at(R4, 0)) of
                                        true ->
                                            case al_truthy(al_at(R5, 0)) of
                                                true ->
                                                    case al_truthy(OkRs) of
                                                        true ->
                                                            case al_truthy(OkGf) of
                                                                true ->
                                                                    case al_truthy(OkGoRun) of
                                                                        true ->
                                                                            case al_truthy(OkRsTxt) of true -> OkGoTxt; false -> nil end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xar_st_report(
                "t9c-mod-traits",
                Ok,
                case al_truthy(Ok) of
                    true -> "module-scoped traits (export, same-name m/n, cross-module impl, caller-side generic C++20, same-named struct impls) verified live across Py/JS/TS/Erl/C++20 + rustc + gofmt + go build";
                    false ->
                        (al_at(R1, 1) ++ " " ++ al_at(R2, 1) ++ " " ++ al_at(R3, 1) ++ " " ++ al_at(R4, 1) ++ " " ++ al_at(R5, 1) ++ " rs=" ++ xar_okstr(OkRs, ERs) ++ " gofmt=" ++ xar_okstr(OkGf, EGf) ++ " go-run=" ++ case al_truthy(OkGoRun) of
                    true -> "t";
                    false -> "nil"
                end ++ " rs-txt=" ++ case al_truthy(OkRsTxt) of
                    true -> "t";
                    false -> "nil"
                end ++ " go-txt=" ++ case al_truthy(OkGoTxt) of
                    true -> "t";
                    false -> "nil"
                end)
                end
            )
    end.

%% Executable Wave-T11 fixture: `int`/`number`/`num` signatures, single, multiple and 3-deep
%% supertraits, defaults inherited and overridden (one written with `defun`, one returning the type
%% variable from no argument), and parameterized impls over `(list a)`, nested lists and `(pair a b)`.
xar_st_t11_run_src() ->
    ("(struct Point (px i64) (py i64))\n" ++ "(trait (Eq a) (eqv ((x a) (y a)) -> bool))\n" ++ "(trait (Show a) (shw ((x a)) -> str))\n" ++ "(trait (Ord a) :super (Eq a)\n" ++ "  (lt ((x a) (y a)) -> bool)\n" ++ "  (def le ((x a) (y a)) -> bool (if (eqv x y) t (lt x y))))\n" ++ "(trait (Pretty a) :super ((Eq a) (Show a))\n" ++ "  (def pretty ((x a)) -> str (cat \"<\" (shw x) \">\"))\n" ++ "  (defun twice ((x a)) -> str (cat (shw x) (shw x))))\n" ++ "(trait (Top a) :super (Pretty a)\n" ++ "  (def top ((x a)) -> str (cat (pretty x) (twice x))))\n" ++ "(trait (Zero a)\n" ++ "  (zero () -> a)\n" ++ "  (def dup-zero () -> a (zero)))\n" ++ "(impl (Eq i64) (def eqv ((x i64) (y i64)) -> bool (= x y)))\n" ++ "(impl (Eq Point) (def eqv ((x Point) (y Point)) -> bool (and (= (Point-px x) (Point-px y)) (= (Point-py x) (Point-py y)))))\n" ++ "(impl ((a Eq)) (Eq (list a)) (def eqv ((x (list a)) (y (list a))) -> bool (and (= (len x) (len y)) (eqv (list-head-or x 0) (list-head-or y 0)))))\n" ++ "(impl ((a Eq) (b Eq)) (Eq (pair a b)) (def eqv ((x (pair a b)) (y (pair a b))) -> bool t))\n" ++ "(impl (Show i64) (def shw ((x i64)) -> str (str x)))\n" ++ "(impl (Show Point) (def shw ((x Point)) -> str (cat \"P\" (str (Point-px x)))))\n" ++ "(impl ((a Show)) (Show (list a)) (def shw ((x (list a))) -> str (cat \"L\" (str (len x)))))\n" ++ "(impl (Ord i64) (def lt ((x i64) (y i64)) -> bool (< x y)))\n" ++ "(impl (Ord Point)\n" ++ "  (def lt ((x Point) (y Point)) -> bool (< (Point-px x) (Point-px y)))\n" ++ "  (def le ((x Point) (y Point)) -> bool (<= (Point-py x) (Point-py y))))\n" ++ "(impl (Pretty i64))\n" ++ "(impl (Pretty Point) (def pretty ((x Point)) -> str (cat \"[\" (shw x) \"]\")))\n" ++ "(impl (Top i64))\n" ++ "(trait (Tag a) (tag ((x a)) -> str))\n" ++ "(impl (Tag num) (def tag ((x num)) -> str \"num\"))\n" ++ "(impl (Tag f64) (def tag ((x f64)) -> str \"f64\"))\n" ++ "(impl (Tag int) (def tag ((x int)) -> str \"int\"))\n" ++ "(impl (Zero i64) (def zero () -> i64 0))\n" ++ "(def (le3 (a Ord)) ((x a) (y a) (z a)) -> bool (and (le x y) (le y z)))\n" ++ "(def bump ((n int)) -> int (+ n 1))\n" ++ "(def keep ((k number)) -> number k)\n" ++ "(def add-num ((a num) (b num)) -> num (+ a b))\n" ++ "(def sq ((n int)) -> int (* n n))\n" ++ "(def b2i ((b bool)) -> i64 (if b 1 0))\n" ++ "(def main () -> (list i64)\n" ++ "  (let* ((p1 (make-Point 5 1)) (p2 (make-Point 1 2)) (p3 (make-Point 1 9)) (p4 (make-Point 5 2))\n" ++ "         ((l12 (list i64)) (list 1 2)) ((l15 (list i64)) (list 1 5)) ((l22 (list i64)) (list 2 2))\n" ++ "         ((n1 (list (list i64))) (list (list 1 2) (list 3))) ((n2 (list (list i64))) (list (list 9 9) (list 4))))\n" ++ "    (list (b2i (le 1 2)) (b2i (le 2 1)) (b2i (le 2 2)) (b2i (le p1 p2)) (b2i (le p3 p4))\n" ++ "          (b2i (le3 1 2 3)) (b2i (eqv l12 l15)) (b2i (eqv l12 l22)) (bump 41) (keep 7) (b2i (eqv n1 n2)) (dup-zero) (add-num 30 12))))\n" ++ "(def strs () -> (list str)\n" ++ "  (let (((l3 (list i64)) (list 1 2 3)))\n" ++ "    (list (pretty 7) (pretty (make-Point 3 4)) (twice 7) (twice (make-Point 3 4)) (shw l3) (top 5) (tag 42) (tag 3.5) (str (sq 3037000500)))))\n").

%% Typed Wave-T11 fixture whose Rust, Go and C++20 views are complete programs: every rendered
%% signature (defaults, parameterized impls, `int`, `num`, `number`) is called, and `big` / `bad`
%% must fail loudly (int overflow, int mixed with f64) instead of answering wrongly.
xar_st_t11_typed_src() ->
    ("(trait (Eq a) (eqv ((x a) (y a)) -> bool))\n" ++ "(trait (Show a) (shw ((x a)) -> i64))\n" ++ "(trait (Ord a) :super (Eq a)\n" ++ "  (lt ((x a) (y a)) -> bool)\n" ++ "  (def le ((x a) (y a)) -> bool (if (eqv x y) t (lt x y))))\n" ++ "(trait (Pretty a) :super ((Eq a) (Show a))\n" ++ "  (def pretty ((x a)) -> i64 (+ 1 (shw x)))\n" ++ "  (defun twice ((x a)) -> i64 (* 2 (shw x))))\n" ++ "(trait (Top a) :super (Pretty a)\n" ++ "  (def top ((x a)) -> i64 (+ (shw x) (pretty x))))\n" ++ "(trait (Zero a)\n" ++ "  (zero () -> a)\n" ++ "  (def unit () -> a)\n" ++ "  (def dup-zero () -> a (zero)))\n" ++ "(impl (Eq i64) (def eqv ((x i64) (y i64)) -> bool (= x y)))\n" ++ "(impl (Show i64) (def shw ((x i64)) -> i64 x))\n" ++ "(impl (Ord i64) (def lt ((x i64) (y i64)) -> bool (< x y)))\n" ++ "(impl (Pretty i64) (def twice ((x i64)) -> i64 (* 3 x)))\n" ++ "(impl (Top i64))\n" ++ "(impl (Zero i64) (def zero () -> i64 0) (def unit () -> i64 1))\n" ++ "(impl ((a Eq)) (Eq (list a)) (def eqv ((x (list a)) (y (list a))) -> bool (= (len x) (len y))))\n" ++ "(impl ((a Ord)) (Ord (list a)) (def lt ((x (list a)) (y (list a))) -> bool (< (len x) (len y))))\n" ++ "(impl ((a Eq) (b Eq)) (Eq (pair a b)) (def eqv ((x (pair a b)) (y (pair a b))) -> bool t))\n" ++ "(def (ge (a Ord)) ((x a) (y a)) -> bool (le y x))\n" ++ "(def sq ((n int)) -> int (* n n))\n" ++ "(def bump ((n int)) -> int (+ n 1))\n" ++ "(def add-num ((a num) (b number)) -> num (+ a b))\n" ++ "(def keep ((k number)) -> number k)\n" ++ "(def b2i ((b bool)) -> i64 (if b 1 0))\n" ++ "(def drive ((l1 (list i64)) (l2 (list i64)) (l3 (list i64)) (l4 (list i64))) -> i64\n" ++ "  (+ (b2i (le 1 2)) (* 10 (b2i (le 2 1))) (* 100 (b2i (eqv l1 l2))) (* 1000 (b2i (le l3 l4)))\n" ++ "     (pretty 7) (twice 7) (top 7) (b2i (ge 2 1)) (dup-zero) (unit)))\n" ++ "(def dint () -> int (bump (sq 1000)))\n" ++ "(def dnum () -> num (add-num (keep 30) 12))\n" ++ "(def big () -> int (sq (sq (sq 3037000500))))\n" ++ "(def bad () -> num (add-num 1 2.5))\n").

%% Module-scoped Wave-T11 fixture: a top-level defaulting trait implemented inside one module, and a
%% defaulting trait declared, implemented and called inside another.
xar_st_t11_mod_src() ->
    ("(trait (Eq a) (eqv ((x a) (y a)) -> bool))\n" ++ "(trait (Ord a) :super (Eq a)\n" ++ "  (lt ((x a) (y a)) -> bool)\n" ++ "  (def le ((x a) (y a)) -> bool (if (eqv x y) t (lt x y))))\n" ++ "(module m1\n" ++ "  (impl (Eq i64) (def eqv ((x i64) (y i64)) -> bool (= x y)))\n" ++ "  (impl (Ord i64) (def lt ((x i64) (y i64)) -> bool (< x y)))\n" ++ "  (def run1 () -> bool (le 1 2)))\n" ++ "(module m2\n" ++ "  (trait (Area a)\n" ++ "    (area ((x a)) -> i64)\n" ++ "    (def dbl-area ((x a)) -> i64 (* 2 (area x))))\n" ++ "  (impl (Area i64) (def area ((x i64)) -> i64 (* x x)))\n" ++ "  (def run2 () -> i64 (dbl-area 3)))\n" ++ "(def main () -> i64 (if (m1/run1) (m2/run2) 0))\n").

%% Name-collision Wave-T11 fixture: user declarations already named like every synthesized name
%% (`AlienInt`, `AlienNum`, `AlInt`, `OrdDefaults`, `Ord_i64`, `ord-default-le`).
xar_st_t11_col_src() ->
    ("(struct AlienInt (v i64))\n" ++ "(struct AlienNum (v i64))\n" ++ "(struct AlInt (v i64))\n" ++ "(struct OrdDefaults (v i64))\n" ++ "(struct Ord_i64 (v i64))\n" ++ "(def ord-default-le ((x i64) (y i64)) -> bool (= x y))\n" ++ "(trait (Eq a) (eqv ((x a) (y a)) -> bool))\n" ++ "(trait (Ord a) :super (Eq a)\n" ++ "  (lt ((x a) (y a)) -> bool)\n" ++ "  (def le ((x a) (y a)) -> bool (if (eqv x y) t (lt x y))))\n" ++ "(impl (Eq i64) (def eqv ((x i64) (y i64)) -> bool (= x y)))\n" ++ "(impl (Ord i64) (def lt ((x i64) (y i64)) -> bool (< x y)))\n" ++ "(trait (Tag a) (def tag ((x a)) -> str (str \"AlienSelfTy fn foo<T>(x)\")))\n" ++ "(impl (Tag i64))\n" ++ "(impl ((a Tag)) (Tag (list a)) (def tag ((x (list a))) -> str (str \"fn bar<U>(y)\")))\n" ++ "(trait (Fmt a) (fmt ((x a)) -> i64))\n" ++ "(impl (Fmt int) (def fmt ((x int)) -> i64 1))\n" ++ "(impl (Fmt i64) (def fmt ((x i64)) -> i64 2))\n" ++ "(def bump ((n int)) -> int (+ n 1))\n" ++ "(def fmt1 () -> i64 (fmt (bump 0)))\n" ++ "(def keep ((k num)) -> num k)\n" ++ "(def main () -> i64 (if (le 1 2) (if (ord-default-le 5 5) 2 1) 0))\n").

%% Rust driver for the typed fixture: a `main` printing every result and catching the two expected
%% panics (the view defines `al_truthy` itself).
xar_st_t11_rs_tail() ->
    ("fn main() {\n" ++ "    println!(\"{}|{}|{}\", drive(vec![1, 2], vec![3, 4], vec![1, 2], vec![5, 6, 7]), dint(), dnum());\n" ++ "    std::panic::set_hook(Box::new(|_| {}));\n" ++ "    println!(\"{}|{}\", if std::panic::catch_unwind(|| big()).is_err() { \"overflow\" } else { \"wrapped\" },\n" ++ "             if std::panic::catch_unwind(|| bad()).is_err() { \"mixed\" } else { \"silent\" });\n" ++ "}\n").

%% C++20 driver for the typed fixture, catching the two expected exceptions.
xar_st_t11_cpp_tail() ->
    ("#include <iostream>\n" ++ "int main() {\n" ++ "  std::cout << drive({1, 2}, {3, 4}, {1, 2}, {5, 6, 7}) << \"|\" << dint() << \"|\" << dnum().iv << \"\\n\";\n" ++ "  const char* a = \"wrapped\"; const char* b = \"silent\";\n" ++ "  try { (void)big(); } catch (const std::overflow_error&) { a = \"overflow\"; }\n" ++ "  try { (void)bad(); } catch (const std::domain_error&) { b = \"mixed\"; }\n" ++ "  std::cout << a << \"|\" << b << \"\\n\";\n" ++ "  return 0;\n" ++ "}\n").

%% Compile a rendered Rust program plus `tail` into a binary with `rustc` and compare its stdout with
%% `want` (reporting `[SKIP]` when `rustc` is absent).
% !caps: (!io !fs !exec)
xar_st_run_rust(Td, Stem, Rs, Tail, Want) ->
    Rc = xar_which_cached("rustc", Td),
    case (Rc =:= "") of
        true ->
            xar_skip("rustc", (Stem ++ " rust run"), (Td ++ "/x")),
            true;
        false ->
            Src = xar_path_join(Td, (Stem ++ ".rs")),
            Exe = xar_path_join(Td, (Stem ++ "_bin")),
            _W = write_file(Src, (Rs ++ "\n" ++ Tail)),
            Cr = sys_exec([Rc, "--edition=2021", "-o", Exe, Src], ""),
            xar_safe_unlink(Src),
            case (not (al_car(Cr) =:= 0)) of
                true ->
                    print(("  " ++ Stem ++ " rustc: " ++ xar_trim(al_nth(2, Cr)))),
                    nil;
                false ->
                    Rr = sys_exec([Exe], ""),
                    xar_safe_unlink(Exe),
                    ((al_car(Rr) =:= 0) andalso (xar_trim(al_car(al_cdr(Rr))) =:= Want))
            end
    end.

%% Type-check a rendered Go file as a real module with `go build` and `go vet` (offline, local
%% toolchain), reporting `[SKIP]` when `go` is absent.
% !caps: (!io !fs !exec)
xar_st_go_build(Td, Stem, GoSrc) ->
    Gob = xar_which_cached("go", Td),
    case (Gob =:= "") of
        true ->
            xar_skip("go", (Stem ++ " go build"), (Td ++ "/x")),
            true;
        false ->
            Dir = xar_path_join(Td, (Stem ++ "_go")),
            _M = sys_mkdir(Dir),
            _A = write_file(xar_path_join(Dir, "go.mod"), ("module " ++ Stem ++ "\n\ngo 1.21\n")),
            _B = write_file(xar_path_join(Dir, "view.go"), GoSrc),
            Sh = "cd \"$2\" && export GOFLAGS=-mod=mod GOTOOLCHAIN=local GOPROXY=off && \"$1\" build ./... && \"$1\" vet ./...",
            R = sys_exec(["/bin/sh", "-c", Sh, "_", Gob, Dir], ""),
            sys_exec(["/bin/rm", "-rf", "--", Dir], ""),
            case (al_car(R) =:= 0) of
                true -> true;
                false ->
                    print(("  " ++ Stem ++ " go build/vet: " ++ xar_trim((al_nth(1, R) ++ al_nth(2, R))))),
                    nil
            end
    end.

%% Assert the Python view: `Protocol` supertrait bases, concrete default methods, inherited-default
%% stubs, a monomorphized return-only default, PEP 695 constrained impl classes, checked `num` math.
xar_st_t11_py_ok(Py) ->
    xar_st_m_chk(
        Py,
        a__has(
            "class Ord[A](Eq[A], Protocol):",
            "    def le(self, x: A, y: A) -> bool:\n        return ord_default_le(x, y)",
            "class Pretty[A](Eq[A], Show[A], Protocol):",
            "class Top[A](Pretty[A], Protocol):",
            "    def twice(self, x: A) -> str:\n        return pretty_default_twice(x)",
            "def ord_i64_le(x: int, y: int) -> bool:\n    return ord_default_le(x, y)",
            "def zero_i64_dup_zero() -> int:\n    return zero()",
            "def ord_default_le[A: Ord](x: A, y: A) -> bool:",
            "class Eq_list_a[A: Eq]:",
            "class Eq_pair_a_b[A: Eq, B: Eq]:",
            "def bump(n: int) -> int:",
            "def keep(k: int | float) -> int | float:",
            "    return al_num_add(a, b)",
            "raise TypeError(\"Alien num arithmetic: cannot mix int and f64\")"
        ),
        a__no(":super", ":alien")
    ).

%% Assert the JavaScript view: JSDoc `@see` supertrait links, frozen defaults companions and stubs.
xar_st_t11_js_ok(Js) ->
    xar_st_m_chk(
        Js,
        a__has(
            " * @see Eq supertrait: every Ord impl also implements Eq<A>",
            " * @see Show supertrait: every Pretty impl also implements Show<A>",
            "const OrdDefaults = Object.freeze({ le: ordDefaultLe });",
            "const PrettyDefaults = Object.freeze({ pretty: prettyDefaultPretty, twice: prettyDefaultTwice });",
            "function ordI64Le(x, y) {\n  return ordDefaultLe(x, y);",
            "@template A @type {Eq<readonly A[]>} */",
            "/** @param {(bigint | number)} k @returns {(bigint | number)} */"
        ),
        a__no(":super", ":alien")
    ).

%% Assert the TypeScript view: `extends` interfaces, impl objects that also expose their supertrait
%% methods through lazy getters (plain and in generic factories), defaults companions, exact types.
xar_st_t11_ts_ok(Ts) ->
    xar_st_m_chk(
        Ts,
        a__has(
            "export interface Ord<A = unknown> extends Eq<A> {",
            "export interface Pretty<A = unknown> extends Eq<A>, Show<A> {",
            "export interface Top<A = unknown> extends Pretty<A> {",
            "export const OrdDefaults = { le: ordDefaultLe } as const;",
            "const Ord_i64: Ord<bigint> = { get eqv() { return Eq_i64.eqv; }, lt: ordI64Lt, le: ordI64Le };",
            "const Pretty_i64: Pretty<bigint> = { get eqv() { return Eq_i64.eqv; }, get shw() { return Show_i64.shw; }, ",
            "const Top_i64: Top<bigint> = { get pretty() { return Pretty_i64.pretty; }, ",
            "const Eq_list_a = <A extends Eq>(): Eq<readonly A[]> => ({ eqv: eqListAEqv });",
            "export function bump(n: bigint): bigint {",
            "export function keep(k: (bigint | number)): (bigint | number) {"
        ),
        a__no(":super", ":alien")
    ).

%% Assert the Rust typed view: checked `int` / `num` preamble stating the i128 limit, transitive
%% supertrait calls through `Self::`, a concrete forwarder for a non-dispatching method, and
%% `impl<...>` blocks that never strip a method's own generics or touch string literals.
xar_st_t11_rs_ok(Rs) ->
    xar_st_m_chk(
        Rs,
        a__has(
            "// Alien `int` is an exact integer; this Rust view spells it i128 (AlienInt): int arithmetic is checked and",
            "pub type AlienInt = i128;",
            "pub enum AlienNum {\n    Int(AlienInt),\n    F64(f64),\n}",
            "    a.into().checked_mul(b.into()).expect(\"Alien int overflow: exceeds the Rust view's i128 range\")",
            "pub trait Ord: Eq {",
            "pub trait Pretty: Eq + Show {",
            "pub trait Top: Pretty {",
            "    fn top(x: Self) -> i64 where Self: Sized + Clone {\n        (Self::shw(x.clone()) + Self::pretty(x.clone()))",
            "impl Pretty for i64 {\n    fn twice(x: i64) -> i64 {",
            "impl<A: Eq + Clone> Eq for Vec<A> {\n    fn eqv(x: Vec<A>, y: Vec<A>) -> bool {",
            "impl<A: Eq + Clone, B: Eq + Clone> Eq for (A, B) {",
            "pub fn dup_zero() -> i64 {\n    <i64 as Zero>::dup_zero()",
            "    fn unit() -> Self;",
            "pub fn sq(n: AlienInt) -> AlienInt {\n    al_int_mul(n, n)",
            "pub fn add_num(a: AlienNum, b: AlienNum) -> AlienNum {\n    al_num_add(a, b)",
            "    add_num(keep(al_num_from(30)), al_num_from(12))"
        ),
        a__no("AlienSelfTy", "default_", "bigint(")
    ).

%% Assert the Go typed view: checked 64-bit `AlInt`, embedded supertrait interfaces, the embeddable
%% defaults struct, impl structs embedding supertrait impls (with type arguments) and defaults,
%% `any` forwarders and unconstrained generics with a requires note.
xar_st_t11_go_ok(Go) ->
    xar_st_m_chk(
        Go,
        a__has(
            "type AlInt = int64",
            "func alIntMul(a, b AlInt) AlInt {",
            "func sq(n AlInt) AlInt {\n\treturn alIntMul(n, n)",
            "func addNum(a any, b any) any {\n\treturn alNumAdd(a, b)",
            "type Ord[A any] interface {\n\tEq[A]\n\tlt(x A, y A) bool\n\tle(x A, y A) bool\n}",
            "type Top[A any] interface {\n\tPretty[A]\n",
            "type OrdDefaults[A any] struct{}",
            "func (OrdDefaults[A]) le(x A, y A) bool {\n\treturn ordDefaultLe(x, y)",
            "type OrdI64 struct {\n\tEqI64\n\tOrdDefaults[int64]\n}",
            "type TopI64 struct {\n\tPrettyI64\n\tTopDefaults[int64]\n}",
            "type OrdListA[A any] struct {\n\tEqListA[A]\n\tOrdDefaults[[]A]\n}",
            "func (ZeroI64) dupZero() int64 {",
            "func ordDefaultLe[A any](x A, y A) bool {",
            "func ge[A any](x A, y A) bool {"
        ),
        a__no("math/big", "*big.Int", "func (OrdI64) le(")
    ).

%% Assert the Erlang view: supertrait and optional-callback notes, stub forwarding, `number()` specs.
xar_st_t11_erl_ok(Erl) ->
    xar_st_m_chk(
        Erl,
        a__has(
            "% Supertraits: Eq (every Ord impl also implements each).",
            "% Supertraits: Eq, Show (every Pretty impl also implements each).",
            "% -optional_callbacks([le/2]).",
            "% Defaults: an impl omitting a method falls back to ord_default_le/2.",
            "ord_i64_le(X, Y) ->\n    ord_default_le(X, Y).",
            "% -spec keep(number()) -> number().",
            "al_num_add(A, B) -> erlang:error({badarith, {cannot_mix_int_and_f64, A, B}})."
        ),
        a__no(":super", ":alien")
    ).

%% Assert the C++20 typed view: the checked `AlInt` preamble, supertrait-conjoined concepts, and
%% parameterized impl overloads declared unconstrained above the concept that must see them.
xar_st_t11_cpp_ok(Cpp) ->
    case al_truthy(xar_st_m_chk(
        Cpp,
        a__has(
            "using AlInt = int64_t;",
            "throw std::overflow_error(\"Alien int overflow: exceeds the C++20 view's 64-bit range\");",
            "throw std::domain_error(\"Alien num arithmetic: cannot mix int and f64 (Alien raises a type error)\");",
            "[[nodiscard]] AlInt sq(AlInt n) {\n  return al_int_mul(n, n);",
            "concept Ord = Eq<A> && requires(A lt_x, A lt_y, A le_x, A le_y) {",
            "concept Top = Pretty<A> && requires(A top_x) {",
            "template <typename A = AlVal>\n[[nodiscard]] bool eqv(std::vector<A> x, std::vector<A> y);\n",
            "// requires: Eq<A> (checked by Alien; these overloads are declared unconstrained above the concept so it can see them)",
            "[[nodiscard]] bool le(int64_t x, int64_t y) {\n  return ord_default_le(x, y);",
            "[[nodiscard]] int64_t dup_zero() {\n  return zero();",
            "[[nodiscard]] int64_t unit();"
        ),
        a__no(":super")
    )) of
        true ->
            (string_find(Cpp, "[[nodiscard]] bool eqv(std::vector<A> x, std::vector<A> y);", 0) < string_find(Cpp, "concept Eq = ", 0));
        false -> nil
    end.

%% Assert both compact paths keep `:super`, `defun` defaults and parameterized impl headers verbatim.
xar_st_t11_cmp_ok(CmpSrc, CmpAst) ->
    case al_truthy(xar_has_all(
        CmpSrc,
        "(trait (Ord a) :super (Eq a)",
        "(trait (Pretty a) :super ((Eq a) (Show a))",
        "  (def le ((x a) (y a)) -> bool (if (eqv x y) t (lt x y))))",
        "twice ((x a)) -> str (cat (shw x) (shw x))))",
        "(impl ((a Eq)) (Eq (list a))",
        "(impl ((a Eq) (b Eq)) (Eq (pair a b))",
        "(def keep ((k number)) -> number k)"
    )) of
        true ->
            xar_has_all(
                CmpAst,
                "(trait (ord a) :super (eq a)",
                "(trait (pretty a) :super ((eq a) (show a))",
                "(impl ((a eq)) (eq (list a))",
                "(def bump ((n int)) -> int"
            );
        false -> nil
    end.

%% Render one source to a target, returning only the output text.
% local
% -spec xar_st_t11_r(any(), string()) -> any().
xar_st_t11_r(Src, Lang) ->
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> "";
        false -> xar_st_m_rs(Src, al_cdr(Pres), Lang, nil)
    end.

%% Run the executable fixture on Python, JavaScript, TypeScript, Erlang and C++20 (C++20's 64-bit
%% view must throw on the exact 2^63-scale square that the other targets print).
% !caps: (!io !fs !exec)
xar_st_t11_run_check(Td) ->
    Src = xar_st_t11_run_src(),
    Want = "1,0,1,1,0,1,1,0,42,7,0,0,42|<7>,[P3],77,P3P3,L3,<5>55,int,f64,9223372037000250000",
    Py = xar_st_t11_r(Src, "py"),
    Js = xar_st_t11_r(Src, "js"),
    Ts = xar_st_t11_r(Src, "ts"),
    Erl = xar_st_t11_r(Src, "erl"),
    Cpp = xar_st_t11_r(Src, "cpp"),
    OkPy = xar_st_run_py(
        Td,
        "t11v2-py",
        Py,
        "make_point = Point\npoint_px = lambda p: p.px\npoint_py = lambda p: p.py\nprint(','.join(map(str, main())) + '|' + ','.join(strs()))",
        Want
    ),
    OkJs = xar_st_run_js(
        Td,
        "t11v2-js",
        Js,
        "const makePoint=(px,py)=>new Point(px,py), pointPx=p=>p.px, pointPy=p=>p.py; console.log(main().map(String).join(',') + '|' + strs().join(','));",
        Want
    ),
    OkTs = xar_st_run_ts(
        Td,
        "t11v2-ts",
        Ts,
        "const makePoint=(px:bigint,py:bigint):Point=>({px,py}), pointPx=(p:Point)=>p.px, pointPy=(p:Point)=>p.py; console.log(main().map(String).join(',') + '|' + strs().join(','));",
        Want
    ),
    OkErl1 = xar_st_run_erl(Td, "t11v2-erl1", Erl, "alien_mod:main()", "[1,0,1,1,0,1,1,0,42,7,0,0,42]"),
    OkErl2 = xar_st_run_erl(
        Td,
        "t11v2-erl2",
        Erl,
        "alien_mod:strs()",
        "[\"<7>\",\"[P3]\",\"77\",\"P3P3\",\"L3\",\"<5>55\",\"int\",\"f64\",\"9223372037000250000\"]"
    ),
    OkCpp = xar_st_run_cpp_one(
        Td,
        "t11v2_run",
        Cpp,
        ("#include <iostream>\n" ++ "int main() { auto v = main_(); for (size_t i = 0; i < v.size(); ++i) std::cout << (i ? \",\" : \"\") << v[i]; std::cout << \"|\"; try { (void)strs(); std::cout << \"wrapped\"; } catch (const std::overflow_error&) { std::cout << \"overflow\"; } std::cout << \"\\n\"; return 0; }"),
        "1,0,1,1,0,1,1,0,42,7,0,0,42|overflow"
    ),
    Txt = case al_truthy(xar_st_t11_py_ok(Py)) of
        true ->
            case al_truthy(xar_st_t11_js_ok(Js)) of
                true ->
                    case al_truthy(xar_st_t11_ts_ok(Ts)) of true -> xar_st_t11_erl_ok(Erl); false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    Ok = case al_truthy(OkPy) of
        true ->
            case al_truthy(OkJs) of
                true ->
                    case al_truthy(OkTs) of
                        true ->
                            case al_truthy(OkErl1) of
                                true ->
                                    case al_truthy(OkErl2) of
                                        true ->
                                            case al_truthy(OkCpp) of true -> Txt; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    al_vec([
        Ok,
        ("run:" ++ xar_st_m_flags(
            ("py")(OkPy),
            ("js")(OkJs),
            ("ts")(OkTs),
            ("erl")(case al_truthy(OkErl1) of true -> OkErl2; false -> nil end),
            ("cpp")(OkCpp),
            ("txt")(Txt)
        ))
    ]).

%% Compile and run the typed fixture's Rust and C++20 views (every signature called; overflow and
%% mixed arithmetic caught) and `go build` + `go vet` its Go view.
% !caps: (!io !fs !exec)
xar_st_t11_typed_check(Td) ->
    Src = xar_st_t11_typed_src(),
    Want = "1147|1000001|42\noverflow|mixed",
    Rs = xar_st_t11_r(Src, "rust"),
    Go = xar_st_t11_r(Src, "go"),
    Cpp = xar_st_t11_r(Src, "cpp"),
    OkRs = xar_st_run_rust(Td, "t11v2_typed", Rs, xar_st_t11_rs_tail(), Want),
    OkGo = xar_st_go_build(Td, "t11v2typed", Go),
    OkCpp = xar_st_run_cpp_one(Td, "t11v2_typed_cpp", Cpp, xar_st_t11_cpp_tail(), Want),
    Txt = case al_truthy(xar_st_t11_rs_ok(Rs)) of
        true ->
            case al_truthy(xar_st_t11_go_ok(Go)) of true -> xar_st_t11_cpp_ok(Cpp); false -> nil end;
        false -> nil
    end,
    Ok = case al_truthy(OkRs) of
        true ->
            case al_truthy(OkGo) of
                true ->
                    case al_truthy(OkCpp) of true -> Txt; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    al_vec([
        Ok,
        (" typed:" ++ xar_st_m_flags(
            ("rs")(OkRs),
            ("go")(OkGo),
            ("cpp")(OkCpp),
            ("rs-c")(xar_st_t11_rs_ok(Rs)),
            ("go-c")(xar_st_t11_go_ok(Go)),
            ("cpp-c")(xar_st_t11_cpp_ok(Cpp))
        ))
    ]).

%% Run the module-scoped fixture on Python, JavaScript, Erlang and C++20 (`18`), `go build` its Go
%% view, and check that the TypeScript view homes the shared default beside the module's impls.
% !caps: (!io !fs !exec)
xar_st_t11_mod_check(Td) ->
    Src = xar_st_t11_mod_src(),
    Py = xar_st_t11_r(Src, "py"),
    Js = xar_st_t11_r(Src, "js"),
    Ts = xar_st_t11_r(Src, "ts"),
    Erl = xar_st_t11_r(Src, "erl"),
    Cpp = xar_st_t11_r(Src, "cpp"),
    Go = xar_st_t11_r(Src, "go"),
    OkPy = xar_st_run_py(Td, "t11v2-mod-py", Py, "print(main())", "18"),
    OkJs = xar_st_run_js(Td, "t11v2-mod-js", Js, "console.log(String(main()));", "18"),
    OkErl = xar_st_run_erl(Td, "t11v2-mod-erl", Erl, "alien_mod:main()", "18"),
    OkCpp = xar_st_run_cpp_one(
        Td,
        "t11v2_mod_cpp",
        Cpp,
        "#include <iostream>\nint main() { std::cout << main_() << \"\\n\"; return 0; }",
        "18"
    ),
    OkGo = xar_st_go_build(Td, "t11v2mod", Go),
    OkTs = xar_st_m_chk(
        Ts,
        a__has(
            "export namespace m1 {",
            "    return ordDefaultLe(x, y);",
            "  function ordDefaultLe<A extends Ord>(x: A, y: A): boolean {",
            "export namespace m2 {",
            "  export const AreaDefaults = { dblArea: areaDefaultDblArea } as const;"
        ),
        a__no("m1.ordDefaultLe")
    ),
    Ok = case al_truthy(OkPy) of
        true ->
            case al_truthy(OkJs) of
                true ->
                    case al_truthy(OkErl) of
                        true ->
                            case al_truthy(OkCpp) of
                                true ->
                                    case al_truthy(OkGo) of true -> OkTs; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    al_vec([
        Ok,
        (" mod:" ++ xar_st_m_flags(
            ("py")(OkPy),
            ("js")(OkJs),
            ("erl")(OkErl),
            ("cpp")(OkCpp),
            ("go")(OkGo),
            ("ts-c")(OkTs)
        ))
    ]).

%% Check that every synthesized name steps around the user's declarations in all 7 targets (fresh
%% `AlienInt2`, `AlInt2`, `OrdDefaults2`, `Ord_i642`, `ord-default-le2`), running or compiling each
%% view, that `--annotate` shows user source only, and that names merely mentioned in a string or
%% comment emit no alias, helper or import.
% !caps: (!io !fs !exec)
xar_st_t11_col_check(Td) ->
    Src = xar_st_t11_col_src(),
    Forms = al_cdr(xar_parse_lisp(Src)),
    Py = xar_st_t11_r(Src, "py"),
    Js = xar_st_t11_r(Src, "js"),
    Ts = xar_st_t11_r(Src, "ts"),
    Erl = xar_st_t11_r(Src, "erl"),
    Cpp = xar_st_t11_r(Src, "cpp"),
    Go = xar_st_t11_r(Src, "go"),
    Rs = xar_st_t11_r(Src, "rust"),
    PyAnn = xar_st_m_rs(Src, Forms, "py", true),
    OkPy = xar_st_run_py(Td, "t11v2-col-py", Py, "print(str(main()) + ' ' + str(fmt1()))", "2 1"),
    OkJs = xar_st_run_js(Td, "t11v2-col-js", Js, "console.log(String(main()) + ' ' + String(fmt1()));", "2 1"),
    OkTs = xar_st_run_ts(Td, "t11v2-col-ts", Ts, "console.log(String(main()) + ' ' + String(fmt1()));", "2 1"),
    OkErl = xar_st_run_erl(Td, "t11v2-col-erl", Erl, "{alien_mod:main(), alien_mod:fmt1()}", "{2,1}"),
    OkCpp = xar_st_run_cpp_one(
        Td,
        "t11v2_col_cpp",
        Cpp,
        "#include <iostream>\nint main() { std::cout << main_() << \" \" << fmt1() << \"\\n\"; return 0; }",
        "2 1"
    ),
    OkGo = xar_st_go_build(Td, "t11v2col", Go),
    OkRs = begin
        {values, Ok, _E} = xar_st_m_val(Td, "t11v2_col.rs", Rs, "rust"),
        Ok
    end,
    Txt = case al_truthy(xar_has_all(
        Rs,
        "pub type AlienInt2 = i128;",
        "pub enum AlienNum2 {",
        "pub struct AlienInt {",
        "        (\"AlienSelfTy fn foo<T>(x)\").to_string()",
        "        (\"fn bar<U>(y)\").to_string()",
        "impl Fmt for AlienInt2 {"
    )) of
        true ->
            case al_truthy(xar_has_all(
                Go,
                "type AlInt2 = int64",
                "type OrdDefaults2[A any] struct{}",
                "func bump(n AlInt2) AlInt2 {"
            )) of
                true ->
                    case al_truthy(xar_has_all(Cpp, "using AlInt2 = int64_t;", "struct AlInt {")) of
                        true ->
                            case al_truthy(xar_has_all(
                                Ts,
                                "export const OrdDefaults2 = { le: ordDefaultLe2 } as const;",
                                "const Ord_i642: Ord<bigint> = {"
                            )) of
                                true ->
                                    case al_truthy(xar_has_all(
                                        Py,
                                        "class Ord_i642:",
                                        "def ord_default_le2[A: Ord](x: A, y: A) -> bool:",
                                        "def ord_default_le(x: int, y: int) -> bool:"
                                    )) of
                                        true ->
                                            xar_has_all(Erl, "ord_default_le2(X, Y) ->", "ord_default_le(X, Y) ->");
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    M1src = (";; *big.Int AlienInt AlienNum AlInt\n" ++ "(def s () -> str \"*big.Int AlienInt AlienNum AlInt al_int_add( alIntAdd( al_num_add(\")\n"),
    M1 = case al_truthy(xar_st_m_has_none(
        xar_st_t11_r(M1src, "rust"),
        "pub type AlienInt",
        "pub enum AlienNum",
        "pub fn al_int_add"
    )) of
        true ->
            case al_truthy(xar_st_m_has_none(xar_st_t11_r(M1src, "cpp"), "using AlInt", "inline AlInt al_int_add")) of
                true ->
                    case al_truthy(xar_st_m_has_none(xar_st_t11_r(M1src, "go"), "type AlInt", "math/big", "func alIntAdd")) of
                        true ->
                            xar_st_m_has_none(xar_st_t11_r(M1src, "py"), "def al_num_add");
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Ann = xar_st_m_chk(
        PyAnn,
        a__has(
            "# Alien: (def bump ((n int)) -> int (+ n 1))",
            "# Alien: (impl (ord i64) (def lt ((x i64) (y i64)) -> bool (< x y)))"
        ),
        a__no("Alien: (def- ", ":alien", "al-int")
    ),
    Ok_1 = case al_truthy(OkPy) of
        true ->
            case al_truthy(OkJs) of
                true ->
                    case al_truthy(OkTs) of
                        true ->
                            case al_truthy(OkErl) of
                                true ->
                                    case al_truthy(OkCpp) of
                                        true ->
                                            case al_truthy(OkGo) of
                                                true ->
                                                    case al_truthy(OkRs) of
                                                        true ->
                                                            case al_truthy(Txt) of
                                                                true ->
                                                                    case al_truthy(Ann) of true -> M1; false -> nil end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    al_vec([
        Ok_1,
        (" col:" ++ xar_st_m_flags(
            ("py")(OkPy),
            ("js")(OkJs),
            ("ts")(OkTs),
            ("erl")(OkErl),
            ("cpp")(OkCpp),
            ("go")(OkGo),
            ("rs")(OkRs),
            ("txt")(Txt),
            ("ann")(Ann),
            ("ast-only")(M1)
        ))
    ]).

%% Self-test case 46 (check 50): Wave-T11 exact numerics (`int`, `num`, `number`), `:super`
%% supertraits (single, multiple, 3-deep), default trait methods inherited and overridden (`def` and
%% `defun`), and parameterized impls (list, nested list, pair) across all 8 targets. Executable
%% views run to identical values under python3, node, Node TS stripping, erl and g++ -std=c++20;
%% the typed Rust view is compiled and run with every signature called, the Go views pass `go build`
%% and `go vet`, int overflow and int/f64 mixing fail loudly, module-scoped traits and name collisions
%% are rendered correctly, and both compact paths round-trip.
% !caps: (!io !fs !exec)
xar_st_t11_int_num_traits_v2(Td) ->
    R1 = xar_st_t11_run_check(Td),
    R2 = xar_st_t11_typed_check(Td),
    R3 = xar_st_t11_mod_check(Td),
    R4 = xar_st_t11_col_check(Td),
    Src = xar_st_t11_run_src(),
    Forms = al_cdr(xar_parse_lisp(Src)),
    CmpOk = xar_st_m_render_src(
        Src,
        Forms,
        (cmp_src(':cmp-src'))(cmp_ast(':cmp')),
        xar_st_t11_cmp_ok('cmp-src', 'cmp-ast')
    ),
    Ok = case al_truthy(al_at(R1, 0)) of
        true ->
            case al_truthy(al_at(R2, 0)) of
                true ->
                    case al_truthy(al_at(R3, 0)) of
                        true ->
                            case al_truthy(al_at(R4, 0)) of true -> CmpOk; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t11-int-num-traits-v2",
        Ok,
        case al_truthy(Ok) of
            true -> "int/num/number, :super (single, multiple, 3-deep), def+defun defaults inherited/overridden, list/nested/pair parameterized impls: py/js/ts/erl/c++20 run=1,0,1,1,0,1,1,0,42,7,0,0,42|..., rust+c++20 typed run=1147|1000001|42 with overflow|mixed caught, go build+vet, modules, name collisions, annotate and compact ok";
            false ->
                (al_at(R1, 1) ++ al_at(R2, 1) ++ al_at(R3, 1) ++ al_at(R4, 1) ++ " cmp=" ++ case al_truthy(CmpOk) of
            true -> "t";
            false -> "nil"
        end)
        end
    ).

%% Wave-T11 review fixture [Tools-C1]: two modules each declaring a same-name defaulting trait
%% (`Ord`, whose `le` default returns a different constant) and a same-labelled impl target
%% (`Point`, whose `Shape` impls carry different method sets), the two shapes a trait table keyed by
%% bare trait name bound to the wrong module.
xar_st_t11_fix_scope_src() ->
    ("(module ma\n" ++ "  (struct Point (px i64))\n" ++ "  (trait (Ord a)\n" ++ "    (cmp ((x a) (y a)) -> i64)\n" ++ "    (def le ((x a) (y a)) -> i64 111))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))\n" ++ "  (trait (Shape a)\n" ++ "    (area ((x a)) -> i64)\n" ++ "    (def dbl ((x a)) -> i64 (* 2 (area x))))\n" ++ "  (impl (Shape Point) (def area ((x Point)) -> i64 7))\n" ++ "  (def run () -> i64 (le 1 2)))\n" ++ "(module mb\n" ++ "  (struct Point (px i64))\n" ++ "  (trait (Ord a)\n" ++ "    (cmp ((x a) (y a)) -> i64)\n" ++ "    (def le ((x a) (y a)) -> i64 999))\n" ++ "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 0))\n" ++ "  (trait (Shape a)\n" ++ "    (area ((x a)) -> i64)\n" ++ "    (def dbl ((x a)) -> i64 (* 3 (area x)))\n" ++ "    (def trip ((x a)) -> i64 (* 30 (area x))))\n" ++ "  (impl (Shape Point) (def area ((x Point)) -> i64 5))\n" ++ "  (def run () -> i64 (le 1 2)))\n" ++ "(def main () -> i64 (ma/run))\n" ++ "(def main2 () -> i64 (mb/run))\n").

%% Assert every code target binds each module's impl to that module's own default and leaves `ma`'s
%% same-labelled `Point` impl without `mb`'s extra `trip` method.
% local
% -spec xar_st_t11_fix_scope_text(any(), any(), any(), any(), any(), any(), any()) -> boolean().
xar_st_t11_fix_scope_text(Py, Js, Ts, Go, Rs, Erl, Cpp) ->
    case al_truthy(xar_st_m_chk(
        Py,
        a__has(
            "def ma__ord_default_le[A: Ma__Ord](x: A, y: A) -> int:\n    return 111",
            "def mb__ord_default_le[A: Mb__Ord](x: A, y: A) -> int:\n    return 999",
            "def ma__ord_i64_le(x: int, y: int) -> int:\n    return ma__ord_default_le(x, y)",
            "def mb__ord_i64_le(x: int, y: int) -> int:\n    return mb__ord_default_le(x, y)"
        ),
        a__no("ma__shape_default_trip", "ma__shape_point_trip", "ma__ord_default_le2")
    )) of
        true ->
            case al_truthy(xar_st_m_chk(
                Js,
                a__has(
                    "function ma__ordDefaultLe(x, y) {\n  return 111n;",
                    "function mb__ordDefaultLe(x, y) {\n  return 999n;",
                    "const Ma__ShapeDefaults = Object.freeze({ dbl: ma__shapeDefaultDbl });",
                    "const Mb__ShapeDefaults = Object.freeze({ dbl: mb__shapeDefaultDbl, trip: mb__shapeDefaultTrip });"
                ),
                a__no("ma__shapeDefaultTrip", "ma__shapePointTrip")
            )) of
                true ->
                    case al_truthy(xar_st_m_chk(
                        Ts,
                        a__has(
                            "export namespace ma {",
                            "export namespace mb {",
                            "  function ordDefaultLe<A extends Ord>(x: A, y: A): bigint {\n    return 111n;",
                            "  function ordDefaultLe<A extends Ord>(x: A, y: A): bigint {\n    return 999n;",
                            "  export const ShapeDefaults = { dbl: shapeDefaultDbl } as const;",
                            "  export const ShapeDefaults = { dbl: shapeDefaultDbl, trip: shapeDefaultTrip } as const;"
                        ),
                        a__no("ma.ordDefaultLe", "mb.ordDefaultLe")
                    )) of
                        true ->
                            case al_truthy(xar_st_m_chk(
                                Go,
                                a__has(
                                    "func ma__ordDefaultLe[A any](x A, y A) int64 {\n\treturn 111",
                                    "func mb__ordDefaultLe[A any](x A, y A) int64 {\n\treturn 999",
                                    "func (Ma__OrdDefaults[A]) le(x A, y A) int64 {\n\treturn ma__ordDefaultLe(x, y)",
                                    "func (Mb__OrdDefaults[A]) le(x A, y A) int64 {\n\treturn mb__ordDefaultLe(x, y)",
                                    "\tMa__ShapeDefaults[Ma__Point]",
                                    "\tMb__ShapeDefaults[Mb__Point]"
                                ),
                                a__no("func (Ma__ShapeDefaults[A]) trip(", "ma__shapeDefaultTrip")
                            )) of
                                true ->
                                    case al_truthy(xar_st_m_chk(
                                        Rs,
                                        a__has(
                                            "pub mod ma {",
                                            "pub mod mb {",
                                            "        fn le(x: Self, y: Self) -> i64 where Self: Sized + Clone {\n            111",
                                            "        fn le(x: Self, y: Self) -> i64 where Self: Sized + Clone {\n            999",
                                            "            (2 * Self::area(x.clone()))",
                                            "            (3 * Self::area(x.clone()))"
                                        ),
                                        a__no("ma::ord_default_le")
                                    )) of
                                        true ->
                                            case al_truthy(xar_st_m_chk(
                                                Erl,
                                                a__has(
                                                    "ma__ord_default_le(X, Y) ->\n    111.",
                                                    "mb__ord_default_le(X, Y) ->\n    999.",
                                                    "ma__ord_i64_le(X, Y) ->\n    ma__ord_default_le(X, Y).",
                                                    "mb__ord_i64_le(X, Y) ->\n    mb__ord_default_le(X, Y)."
                                                ),
                                                a__no("ma__shape_default_trip", "ma__shape_point_trip")
                                            )) of
                                                true ->
                                                    xar_st_m_chk(
                                                        Cpp,
                                                        a__has(
                                                            "namespace ma {",
                                                            "namespace mb {",
                                                            "[[nodiscard]] int64_t ord_default_le([[maybe_unused]] A x, [[maybe_unused]] A y) {\n  return int64_t{111};",
                                                            "[[nodiscard]] int64_t ord_default_le([[maybe_unused]] A x, [[maybe_unused]] A y) {\n  return int64_t{999};",
                                                            "[[nodiscard]] int64_t shape_default_trip(A x);"
                                                        ),
                                                        a__no("}  // namespace ma\n\nnamespace mb {\n\n[[nodiscard]] int64_t trip(Point x);\n[[nodiscard]] int64_t quad(")
                                                    );
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Self-test case 47 (check 50): Wave-T11 adversarial review finding Tools-C1. Two modules declaring
%% same-name traits and same-labelled impl targets must bind each module to its own default and its
%% own method set across all 7 code targets; Python, JavaScript, Erlang and C++20 run `111,999` and
%% the Go and Rust views build.
% !caps: (!io !fs !exec)
xar_st_t11_fix_mod_trait_scope(Td) ->
    Src = xar_st_t11_fix_scope_src(),
    Py = xar_st_t11_r(Src, "py"),
    Js = xar_st_t11_r(Src, "js"),
    Ts = xar_st_t11_r(Src, "ts"),
    Go = xar_st_t11_r(Src, "go"),
    Rs = xar_st_t11_r(Src, "rust"),
    Erl = xar_st_t11_r(Src, "erl"),
    Cpp = xar_st_t11_r(Src, "cpp"),
    OkPy = xar_st_run_py(Td, "t11fix-scope-py", Py, "print(str(main()) + ',' + str(main2()))", "111,999"),
    OkJs = xar_st_run_js(
        Td,
        "t11fix-scope-js",
        Js,
        "console.log(String(main()) + ',' + String(main2()));",
        "111,999"
    ),
    OkErl = xar_st_run_erl(Td, "t11fix-scope-erl", Erl, "{alien_mod:main(), alien_mod:main2()}", "{111,999}"),
    OkCpp = xar_st_run_cpp_one(
        Td,
        "t11fix_scope_cpp",
        Cpp,
        "#include <iostream>\nint main() { std::cout << main_() << \",\" << main2() << \"\\n\"; return 0; }",
        "111,999"
    ),
    OkGo = xar_st_go_build(Td, "t11fixscope", Go),
    OkRs = begin
        {values, Ok, _E} = xar_st_m_val(Td, "t11fix_scope.rs", Rs, "rust"),
        Ok
    end,
    Txt = xar_st_t11_fix_scope_text(Py, Js, Ts, Go, Rs, Erl, Cpp),
    Ok_1 = case al_truthy(OkPy) of
        true ->
            case al_truthy(OkJs) of
                true ->
                    case al_truthy(OkErl) of
                        true ->
                            case al_truthy(OkCpp) of
                                true ->
                                    case al_truthy(OkGo) of
                                        true ->
                                            case al_truthy(OkRs) of true -> Txt; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t11-fix-mod-trait-scope",
        Ok_1,
        case al_truthy(Ok_1) of
            true -> "same-name module traits and same-labelled impl targets bind per module across py/js/ts/go/rust/erl/c++20: py/js/erl/c++20 run=111,999, go build+vet, rustc ok";
            false ->
                ("scope:" ++ xar_st_m_flags(
            ("py")(OkPy),
            ("js")(OkJs),
            ("erl")(OkErl),
            ("cpp")(OkCpp),
            ("go")(OkGo),
            ("rs")(OkRs),
            ("txt")(Txt)
        ))
        end
    ).

%% Wave-T11 review fixture [Tools-H6]: a trait default method whose body is an `(or ...)` over
%% non-boolean-headed calls, plus a parameterized impl body doing the same, the shapes whose Go view
%% returned the `any`-typed `alOr` thunk from a `bool` function and whose Rust view called `al_or`
%% with no helper defined.
xar_st_t11_fix_or_src() ->
    ("(trait (Eq a) (eqv ((x a) (y a)) -> bool))\n" ++ "(trait (Ord a) :super (Eq a)\n" ++ "  (cmp ((x a) (y a)) -> i64)\n" ++ "  (def le ((x a) (y a)) -> bool (or (eqv x y) (< (cmp x y) 0))))\n" ++ "(impl (Eq i64) (def eqv ((x i64) (y i64)) -> bool (= x y)))\n" ++ "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n" ++ "(def same ((p i64) (q i64)) -> bool (= p q))\n" ++ "(impl ((a Eq)) (Eq (list a)) (def eqv ((x (list a)) (y (list a))) -> bool (or (same 7 7) (same 1 2))))\n" ++ "(def b2i ((b bool)) -> i64 (if b 1 0))\n" ++ "(def drive () -> i64 (+ (b2i (le 1 2)) (* 10 (b2i (le 2 2))) (* 100 (b2i (le 3 2)))))\n").

%% Self-test case 48 (check 51): Wave-T11 adversarial review finding Tools-H6. A trait default and a
%% parameterized impl whose bodies are `(or ...)` over non-boolean-headed calls must compile on every
%% target: Go returns a native `bool` (never the `any`-typed `alOr` thunk) and the Rust preamble
%% defines the `al_or` its default-method and parameterized-impl bodies call.
% !caps: (!io !fs !exec)
xar_st_t11_fix_or_defaults(Td) ->
    Src = xar_st_t11_fix_or_src(),
    Py = xar_st_t11_r(Src, "py"),
    Js = xar_st_t11_r(Src, "js"),
    Ts = xar_st_t11_r(Src, "ts"),
    Go = xar_st_t11_r(Src, "go"),
    Rs = xar_st_t11_r(Src, "rust"),
    Erl = xar_st_t11_r(Src, "erl"),
    Cpp = xar_st_t11_r(Src, "cpp"),
    OkPy = xar_st_run_py(Td, "t11fix-or-py", Py, "print(drive())", "11"),
    OkJs = xar_st_run_js(Td, "t11fix-or-js", Js, "console.log(String(drive()));", "11"),
    OkTs = xar_st_run_ts(Td, "t11fix-or-ts", Ts, "console.log(String(drive()));", "11"),
    OkErl = xar_st_run_erl(Td, "t11fix-or-erl", Erl, "alien_mod:drive()", "11"),
    OkCpp = xar_st_run_cpp_one(
        Td,
        "t11fix_or_cpp",
        Cpp,
        "#include <iostream>\nint main() { std::cout << drive() << \"\\n\"; return 0; }",
        "11"
    ),
    OkGo = xar_st_go_build(Td, "t11fixor", Go),
    OkRs = xar_st_run_rust(Td, "t11fix_or", Rs, "fn main() { println!(\"{}\", drive()); }\n", "11"),
    Txt = case al_truthy(xar_st_m_chk(
        Go,
        a__has(
            "func ordDefaultLe[A any](x A, y A) bool {\n\treturn (alTruthy(eqv(x, y)) || (cmp(x, y) < 0))",
            "func eqListAEqv[A any](x []A, y []A) bool {\n\treturn (alTruthy(same(7, 7)) || alTruthy(same(1, 2)))"
        ),
        a__no("alOr(", "alAnd(")
    )) of
        true ->
            case al_truthy(xar_st_m_chk(
                Rs,
                a__has(
                    "fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } }",
                    "pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; }",
                    "        al_or(Self::eqv(x.clone(), y.clone()), || (Self::cmp(x.clone(), y.clone()) < 0))",
                    "        al_or(same(7, 7), || same(1, 2))"
                ),
                a__no("pub fn al_or")
            )) of
                true ->
                    case al_truthy(xar_st_m_chk(
                        Py,
                        a__has(
                            "def al_or(a, b): return a if al_truthy(a) else b()",
                            "    return al_or(eqv(x, y), lambda: al_bool((cmp(x, y) < 0)))",
                            "    return al_or(same(7, 7), lambda: same(1, 2))"
                        ),
                        a__no(":alien")
                    )) of
                        true ->
                            case al_truthy(xar_st_m_chk(
                                Js,
                                a__has(
                                    "const al_or = (a, b) => (al_truthy(a) ? a : b());",
                                    "  return al_or(same(7n, 7n), () => same(1n, 2n));"
                                ),
                                a__no(":alien")
                            )) of
                                true ->
                                    case al_truthy(xar_st_m_chk(
                                        Ts,
                                        a__has(
                                            "const al_or = (a: any, b: any) => (al_truthy(a) ? a : b());",
                                            "  return al_or(same(7n, 7n), () => same(1n, 2n));"
                                        ),
                                        a__no(":alien")
                                    )) of
                                        true ->
                                            case al_truthy(xar_st_m_chk(Erl, a__has("ord_default_le(X, Y) ->\n    case eqv(X, Y) of"), a__no(":alien"))) of
                                                true ->
                                                    xar_st_m_chk(
                                                        Cpp,
                                                        a__has("[[nodiscard]] bool ord_default_le(A x, A y) {\n  return (al_truthy(eqv(x, y)) || (cmp(x, y) < int64_t{0}));"),
                                                        a__no(":alien")
                                                    );
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Ok = case al_truthy(OkPy) of
        true ->
            case al_truthy(OkJs) of
                true ->
                    case al_truthy(OkTs) of
                        true ->
                            case al_truthy(OkErl) of
                                true ->
                                    case al_truthy(OkCpp) of
                                        true ->
                                            case al_truthy(OkGo) of
                                                true ->
                                                    case al_truthy(OkRs) of true -> Txt; false -> nil end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t11-fix-or-defaults",
        Ok,
        case al_truthy(Ok) of
            true -> "trait default and parameterized impl bodies using (or ...) compile and run on all 7 targets: py/js/ts/erl/c++20/rust run=11, go build+vet with native bool ||, rust preamble defines al_or";
            false ->
                ("or:" ++ xar_st_m_flags(
            ("py")(OkPy),
            ("js")(OkJs),
            ("ts")(OkTs),
            ("erl")(OkErl),
            ("cpp")(OkCpp),
            ("go")(OkGo),
            ("rs")(OkRs),
            ("txt")(Txt)
        ))
        end
    ).

%% Wave-T12 executable fixture: a closed singleton-symbol union with an exhaustive bare-key `case`,
%% a length-indexed `(f64-vec N)` kernel, and refinement aliases on parameters, struct fields and a
%% `data` variant field, all exercised by `run`, `tag` and `dot-ok`.
xar_st_t12_src() ->
    ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" ++ "(type PrivPort (Port p (<= p 1023)))\n" ++ "(type Even (i64 n (>= n 0) (= (mod n 2) 0)))\n" ++ "(type NonEmptyStr (str s (> (len s) 0)))\n" ++ "(type Method (or 'get 'post 'put 'delete))\n" ++ "(type Status 'ok)\n" ++ "(struct Endpoint (host NonEmptyStr) (port Port))\n" ++ "(struct Interval (lo i64) (hi (i64 h (>= h 0))))\n" ++ "(data Reply (Done (st Status) (num (i64 c (>= c 100)))) (Fail (msg NonEmptyStr)))\n" ++ "(def code ((m Method)) -> i64\n" ++ "  (case m ((get) 200) ((post) 201) ((put) 200) ((delete) 204)))\n" ++ "(def tag ((s Status)) -> i64 (case s ((ok) 1) (else 0)))\n" ++ "(def cells ((c (f64-vec 4))) -> (f64-vec 4) c)\n" ++ "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n" ++ "  (f64+ (f64* (f64-vec-ref a 0) (f64-vec-ref b 0)) (f64* (f64-vec-ref a 1) (f64-vec-ref b 1))))\n" ++ "(def (dot-ok N) ((a (f64-vec N)) (b (f64-vec N))) -> i64\n" ++ "  (if (f64= (dot a b) 7.0) 1 0))\n" ++ "(def ep-port ((e Endpoint)) -> Port (Endpoint-port e))\n" ++ "(def hi-of ((iv Interval)) -> i64 (Interval-hi iv))\n" ++ "(def drive ((e Endpoint) (iv Interval)) -> i64\n" ++ "  (+ (+ (code 'get) (code 'delete)) (+ (ep-port e) (hi-of iv))))\n" ++ "(def run ((h NonEmptyStr)) -> i64 (drive (make-Endpoint h 8080) (make-Interval 3 10)))\n").

%% Wave-T12 fixture for the Go view, whose `at` helper and struct field readers are untyped: the
%% same three features live in the signatures, with bodies `go build` and `go vet` accept, and
%% `(pick T N)` proves only the length variable is erased from a target's generic parameter list.
xar_st_t12_go_src() ->
    ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" ++ "(type NonEmptyStr (str s (> (len s) 0)))\n" ++ "(type Method (or 'get 'post 'put 'delete))\n" ++ "(type Status 'ok)\n" ++ "(struct Endpoint (host NonEmptyStr) (port Port))\n" ++ "(struct Interval (lo i64) (hi (i64 h (>= h 0))))\n" ++ "(def code ((m Method)) -> i64\n" ++ "  (case m ((get) 200) ((post) 201) ((put) 200) ((delete) 204)))\n" ++ "(def tag ((s Status)) -> i64 (case s ((ok) 1) (else 0)))\n" ++ "(def cells ((c (f64-vec 4))) -> (f64-vec 4) c)\n" ++ "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> (f64-vec N) a)\n" ++ "(def (pick T N) ((xs (vec T N))) -> (vec T N) xs)\n" ++ "(def mk-ep () -> Endpoint (make-Endpoint \"h\" 8080))\n" ++ "(def mk-iv () -> Interval (make-Interval 3 10))\n" ++ "(def drive2 () -> i64 (+ (code 'get) (tag 'ok)))\n").

%% Rust driver for the Wave-T12 fixture: the Rust view ships no prelude, so the harness supplies the
%% symbol type and the struct field readers it calls, then prints every result.
xar_st_t12_rs_tail() ->
    ("#[derive(Clone, PartialEq, Eq, Debug)]\n" ++ "pub struct Symbol(String);\n" ++ "fn sym(s: &str) -> Symbol { Symbol(s.to_string()) }\n" ++ "fn endpoint_port(e: Endpoint) -> Port { e.port }\n" ++ "fn interval_hi(i: Interval) -> i64 { i.hi }\n" ++ "fn main() {\n" ++ "    println!(\"{}|{}|{}\", run(\"h\".to_string()), tag(sym(\"ok\")), dot_ok(vec![1.5, 2.0], vec![4.0, 0.5]));\n" ++ "}\n").

%% C++20 driver for the Wave-T12 fixture.
xar_st_t12_cpp_tail() ->
    ("#include <iostream>\n" ++ "int main() {\n" ++ "  std::cout << run(\"h\") << \"|\" << tag(al_sym(\"ok\")) << \"|\" << dot_ok({1.5, 2.0}, {4.0, 0.5}) << \"\\n\";\n" ++ "  return 0;\n" ++ "}\n").

%% Assert the Python view: `Literal` and `Annotated` imports, singleton unions as `Literal[...]`,
%% refinements as `Annotated` tags (chained alias included), and a length variable that annotates
%% the vector without ever becoming a PEP 695 type parameter.
xar_st_t12_py_ok(Py) ->
    xar_st_m_chk(
        Py,
        a__has(
            "from typing import Annotated",
            "from typing import Literal",
            "type Port = Annotated[int, \"refine p: (and (>= p 1) (<= p 65535))\"]",
            "type PrivPort = Annotated[Port, \"refine p: (<= p 1023)\"]",
            "type Even = Annotated[int, \"refine n: (>= n 0), (= (mod n 2) 0)\"]",
            "type Method = Literal[\"get\", \"post\", \"put\", \"delete\"]",
            "type Status = Literal[\"ok\"]",
            "    hi: Annotated[int, \"refine h: (>= h 0)\"]",
            "def dot(a: Annotated[list[float], \"N\"], b: Annotated[list[float], \"N\"]) -> float:",
            "def cells(c: Annotated[list[float], 4]) -> Annotated[list[float], 4]:"
        ),
        a__no("def dot[N]", "def dot_ok[N]")
    ).

%% Assert the JavaScript view: singleton unions as JSDoc literal unions, and no block comment inside
%% a JSDoc type (a nested `*/` would close the doc comment and break the file).
xar_st_t12_js_ok(Js) ->
    xar_st_m_chk(
        Js,
        a__has(
            "/** @typedef {(\"get\" | \"post\" | \"put\" | \"delete\")} Method */",
            "/** @typedef {\"ok\"} Status */",
            "/** @typedef {bigint} Port */",
            "/** @param {Float64Array} a @param {Float64Array} b @returns {number} */"
        ),
        a__no("refine ", "len=", "@template N")
    ).

%% Assert the TypeScript view: literal-union singleton types, refinement block comments on aliases
%% and fields, `/* len=N */` on the packed vectors, and no erased length type parameter.
xar_st_t12_ts_ok(Ts) ->
    xar_st_m_chk(
        Ts,
        a__has(
            "export type Method = \"get\" | \"post\" | \"put\" | \"delete\";",
            "export type Status = \"ok\";",
            "export type Port = bigint /* refine p: (and (>= p 1) (<= p 65535)) */;",
            "export type PrivPort = Port /* refine p: (<= p 1023) */;",
            "readonly hi: bigint /* refine h: (>= h 0) */;",
            "export function dot(a: Float64Array /* len=N */, b: Float64Array /* len=N */): number {",
            "export function cells(c: Float64Array /* len=4 */): Float64Array /* len=4 */ {"
        ),
        a__no("export function dot<N>", "export function dotOk<N>")
    ).

%% Assert the Rust view: `Symbol` plus the closed member list for singleton unions, refinement
%% comments on aliases, struct and ADT fields, the literal-length array path preserved beside the
%% symbolic `Vec<f64> /* len=N */` one, and a diverging arm closing the exhaustive `case`.
xar_st_t12_rs_ok(Rs) ->
    xar_st_m_chk(
        Rs,
        a__has(
            "pub type Method = Symbol /* 'get | 'post | 'put | 'delete */;",
            "pub type Status = Symbol /* 'ok */;",
            "pub type Port = i64 /* refine p: (and (>= p 1) (<= p 65535)) */;",
            "pub hi: i64 /* refine h: (>= h 0) */,",
            "    Done(Status, i64 /* refine c: (>= c 100) */),",
            "pub fn dot(a: Vec<f64> /* len=N */, b: Vec<f64> /* len=N */) -> f64 {",
            "pub fn cells(c: [f64; 4]) -> [f64; 4] {",
            "        unreachable!(\"non-exhaustive case\")"
        ),
        a__no("pub fn dot<N>", "pub fn dot_ok<N>")
    ).

%% Assert the Go view: `AlSym` plus the member comment for singleton unions, refinement comments,
%% `/* len=N */` on both the parameter and the return type, and `(pick T N)` keeping `T` as a Go
%% type parameter while the length variable is gone.
xar_st_t12_go_ok(Go) ->
    xar_st_m_chk(
        Go,
        a__has(
            "type Method = AlSym /* 'get | 'post | 'put | 'delete */",
            "type Status = AlSym /* 'ok */",
            "type Port = int64 /* refine p: (and (>= p 1) (<= p 65535)) */",
            "\tHi int64 /* refine h: (>= h 0) */",
            "func dot(a []float64 /* len=N */, b []float64 /* len=N */) []float64 /* len=N */ {",
            "func pick[T any](xs []T /* len=N */) []T /* len=N */ {",
            "\tcase alSym(\"get\"):"
        ),
        a__no("func dot[N any]", "func pick[T any, N any]")
    ).

%% Assert the Erlang view: atom unions carry singletons natively, a refinement alias states its
%% predicate on its own `%` line (Erlang has no block comment), and the `case` is a native one.
xar_st_t12_erl_ok(Erl) ->
    xar_st_m_chk(
        Erl,
        a__has(
            "%% -type method() :: get | post | put | delete.",
            "%% -type status() :: ok.",
            "% refine p: (and (>= p 1) (<= p 65535))\n%% -type port() :: integer().",
            "% refine p: (<= p 1023)\n%% -type privport() :: port().",
            "% refine n: (>= n 0), (= (mod n 2) 0)\n%% -type even() :: integer().",
            "        get -> 200;"
        ),
        a__no("/*", "*/")
    ).

%% Assert the C++20 view: `AlSym` singleton unions, refinement comments on aliases, struct fields and
%% parameters, and `/* len=N */` beside the literal-length vectors.
xar_st_t12_cpp_ok(Cpp) ->
    xar_st_m_chk(
        Cpp,
        a__has(
            "using Method = AlSym /* 'get | 'post | 'put | 'delete */;",
            "using Status = AlSym /* 'ok */;",
            "using Port = int64_t /* refine p: (and (>= p 1) (<= p 65535)) */;",
            "  int64_t /* refine h: (>= h 0) */ hi;",
            "[[nodiscard]] double dot(std::vector<double> /* len=N */ a, std::vector<double> /* len=N */ b) {",
            "[[nodiscard]] std::vector<double> /* len=4 */ cells(std::vector<double> /* len=4 */ c) {"
        ),
        a__no("template <typename N", "typename N = AlVal")
    ).

%% Assert that both compact paths keep every Wave-T12 spelling verbatim: quoted singletons, the
%% symbolic vector length and the refinement binder with its predicates.
xar_st_t12_cmp_ok(CmpSrc, CmpAst) ->
    case al_truthy(xar_has_all(
        CmpSrc,
        "(type Port (i64 p (and (>= p 1) (<= p 65535))))",
        "(type PrivPort (Port p (<= p 1023)))",
        "(type Even (i64 n (>= n 0) (= (mod n 2) 0)))",
        "(type Method (or 'get 'post 'put 'delete))",
        "(type Status 'ok)",
        "(struct Interval (lo i64) (hi (i64 h (>= h 0))))",
        "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64"
    )) of
        true ->
            xar_has_all(
                CmpAst,
                "(type port (i64 p (and (>= p 1) (<= p 65535))))",
                "(type method (or 'get 'post 'put 'delete))",
                "(type status 'ok)",
                "(def (dot n) ((a (f64-vec n)) (b (f64-vec n))) -> f64"
            );
        false -> nil
    end.

%% Run the Wave-T12 fixture on Python, JavaScript, TypeScript, Erlang, C++20 and Rust: every view
%% must answer `8494|1|1` (the exhaustive singleton dispatch, the refined struct field, and the
%% length-indexed kernel) with no toolchain skipped.
% !caps: (!io !fs !exec)
xar_st_t12_run_check(Td) ->
    Src = xar_st_t12_src(),
    Want = "8494|1|1",
    Py = xar_st_t11_r(Src, "py"),
    Js = xar_st_t11_r(Src, "js"),
    Ts = xar_st_t11_r(Src, "ts"),
    Rs = xar_st_t11_r(Src, "rust"),
    Erl = xar_st_t11_r(Src, "erl"),
    Cpp = xar_st_t11_r(Src, "cpp"),
    ShimPy = ("make_endpoint = Endpoint\nmake_interval = Interval\n" ++ "endpoint_port = lambda e: e.port\ninterval_hi = lambda i: i.hi\n" ++ "print(str(run(\"h\")) + \"|\" + str(tag(sym(\"ok\"))) + \"|\" + str(dot_ok([1.5, 2.0], [4.0, 0.5])))"),
    ShimJs = ("const makeEndpoint = (h, p) => new Endpoint(h, p), makeInterval = (a, b) => new Interval(a, b);\n" ++ "const endpointPort = (e) => e.port, intervalHi = (i) => i.hi;\n" ++ "console.log(String(run(\"h\")) + \"|\" + String(tag(sym(\"ok\"))) + \"|\" + String(dotOk(new Float64Array([1.5, 2.0]), new Float64Array([4.0, 0.5]))));"),
    ShimTs = ("const makeEndpoint = (h: NonEmptyStr, p: Port): Endpoint => ({ host: h, port: p }), makeInterval = (a: bigint, b: bigint): Interval => ({ lo: a, hi: b });\n" ++ "const endpointPort = (e: Endpoint) => e.port, intervalHi = (i: Interval) => i.hi;\n" ++ "console.log(String(run(\"h\")) + \"|\" + String(tag(sym(\"ok\"))) + \"|\" + String(dotOk(new Float64Array([1.5, 2.0]), new Float64Array([4.0, 0.5]))));"),
    OkPy = xar_st_run_py(Td, "t12-py", Py, ShimPy, Want),
    OkJs = xar_st_run_js(Td, "t12-js", Js, ShimJs, Want),
    OkTs = xar_st_run_ts(Td, "t12-ts", Ts, ShimTs, Want),
    OkErl = xar_st_run_erl(
        Td,
        "t12-erl",
        Erl,
        "{alien_mod:run(\"h\"), alien_mod:tag(ok), alien_mod:dot_ok([1.5, 2.0], [4.0, 0.5])}",
        "{8494,1,1}"
    ),
    OkCpp = xar_st_run_cpp_one(Td, "t12_cpp", Cpp, xar_st_t12_cpp_tail(), Want),
    OkRs = xar_st_run_rust(Td, "t12_rust", Rs, xar_st_t12_rs_tail(), Want),
    Txt = case al_truthy(xar_st_t12_py_ok(Py)) of
        true ->
            case al_truthy(xar_st_t12_js_ok(Js)) of
                true ->
                    case al_truthy(xar_st_t12_ts_ok(Ts)) of
                        true ->
                            case al_truthy(xar_st_t12_rs_ok(Rs)) of
                                true ->
                                    case al_truthy(xar_st_t12_erl_ok(Erl)) of true -> xar_st_t12_cpp_ok(Cpp); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Ok = case al_truthy(OkPy) of
        true ->
            case al_truthy(OkJs) of
                true ->
                    case al_truthy(OkTs) of
                        true ->
                            case al_truthy(OkErl) of
                                true ->
                                    case al_truthy(OkCpp) of
                                        true ->
                                            case al_truthy(OkRs) of true -> Txt; false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    al_vec([
        Ok,
        ("run:" ++ xar_st_m_flags(
            ("py")(OkPy),
            ("js")(OkJs),
            ("ts")(OkTs),
            ("erl")(OkErl),
            ("cpp")(OkCpp),
            ("rs")(OkRs),
            ("txt")(Txt)
        ))
    ]).

%% Self-test case 49 (check 53): Wave-T12 singleton symbol literal types, polymorphic length-indexed
%% vectors and refinement types across all 8 targets. Six views run to `8494|1|1` under python3,
%% node, Node TS stripping, erl, g++ -std=c++20 and rustc; the Go view passes `go build` and `go vet`
%% with its length variable erased and its ordinary type parameter kept; both compact paths keep the
%% source spelling.
% !caps: (!io !fs !exec)
xar_st_t12_sym_vecn_refine(Td) ->
    R1 = xar_st_t12_run_check(Td),
    Gsrc = xar_st_t12_go_src(),
    Go = xar_st_t11_r(Gsrc, "go"),
    OkGo = xar_st_go_build(Td, "t12go", Go),
    GoTxt = xar_st_t12_go_ok(Go),
    Src = xar_st_t12_src(),
    Forms = al_cdr(xar_parse_lisp(Src)),
    CmpOk = xar_st_m_render_src(
        Src,
        Forms,
        (cmp_src(':cmp-src'))(cmp_ast(':cmp')),
        xar_st_t12_cmp_ok('cmp-src', 'cmp-ast')
    ),
    Ok = case al_truthy(al_at(R1, 0)) of
        true ->
            case al_truthy(OkGo) of
                true ->
                    case al_truthy(GoTxt) of true -> CmpOk; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t12-sym-vecn-refine",
        Ok,
        case al_truthy(Ok) of
            true -> "singleton symbol literal types, (f64-vec N) length variables and refinement types render on py/js/ts/rust/go/erlang/c++20/compact: six views run=8494|1|1, go build+vet with N erased and T kept, compact round-trips";
            false -> (al_at(R1, 1) ++ xar_st_m_flags(("go")(OkGo), ("go-txt")(GoTxt), ("cmp")(CmpOk)))
        end
    ).

%% Create and return a `sub` directory under the case dir so a co-scheduled multi-tool suite never collides with the
%% sibling case's fixture files; `[SKIP]` entries still land in the enclosing `c_<idx>/skips.log`.
% !caps: !fs
xar_st_subdir(Td, Sub) ->
    D = (Td ++ "/" ++ Sub),
    sys_mkdir(D),
    D.

%% Dispatch one numbered self-test case (1..52) in an isolated temp directory for `--st-case` worker subprocesses.
%% Cases 50 and 51 also carry the multi-tool t21c and t21b borrow suites so they run in the worker pool.
% !caps: (!io !fs !exec !try)
xar_st_run_one(Idx, Td) ->
    case Idx of
        1 -> xar_st_synthetic(Td);
        2 -> xar_st_effects_pure_by_default(Td);
        3 -> xar_st_mini_alien(Td);
        4 -> xar_st_typed_hints(Td);
        5 -> xar_st_compact();
        6 -> xar_st_contracts(Td);
        7 -> xar_st_adt_and_decreases(Td);
        8 -> xar_st_security_fixes(Td);
        9 -> xar_st_sprint234(Td);
        10 -> xar_st_fidelity(Td);
        11 -> xar_st_compact_fidelity();
        12 -> xar_st_mod_scope_and_refinements(Td);
        13 -> xar_st_bytes_case(Td);
        14 -> xar_st_shadowing(Td);
        15 -> xar_st_float_literals(Td);
        16 -> xar_st_reader_parity(Td);
        17 -> xar_st_fix3(Td);
        18 -> xar_st_thread_last(Td);
        19 -> xar_st_js_ints(Td);
        20 -> xar_st_sym_case(Td);
        21 -> xar_st_docblocks(Td);
        22 -> xar_st_go(Td);
        23 -> xar_st_erl(Td);
        24 -> xar_st_r4_10_match(Td);
        25 -> xar_st_r4_11_sem(Td);
        26 -> A = xar_st_rev_parity(Td),
        B = xar_st_audit_len_nan(Td),
        C = xar_st_render_esc_inject(Td),
        D = xar_st_render_malformed(),
        case al_truthy(A) of
            true ->
                case al_truthy(B) of true -> case al_truthy(C) of true -> D; false -> nil end; false -> nil end;
            false -> nil
        end;
        27 -> xar_st_sol_5_compact();
        28 -> xar_st_containers_and_helpers(Td);
        29 -> xar_st_wave2_typing(Td);
        30 -> xar_st_sol_1_shebang_eof(Td);
        31 -> xar_st_neon_n23_n24_n25(Td);
        32 -> xar_st_else_or_patterns(Td);
        33 -> xar_st_t7_types_all_langs(Td);
        34 -> xar_st_readable_multiline(Td);
        35 -> xar_st_neon_r1_r17(Td);
        36 -> xar_st_neon_adv_12(Td);
        37 -> xar_st_w8_bug_render(Td);
        38 -> xar_st_cpp(Td);
        39 -> xar_st_t9a_types_all_langs(Td);
        40 -> xar_st_t9a_fixes(Td);
        41 -> xar_st_cpp_regress(Td);
        42 -> xar_st_t9b_types_all_langs(Td);
        43 -> xar_st_t9c_traits_all_langs(Td);
        44 -> xar_st_w10_render_gaps(Td);
        45 -> xar_st_t10_multi_impl_traits(Td);
        46 -> xar_st_t11_int_num_traits_v2(Td);
        47 -> xar_st_t11_fix_mod_trait_scope(Td);
        48 -> xar_st_t11_fix_or_defaults(Td);
        49 -> xar_st_t12_sym_vecn_refine(Td);
        50 -> A_1 = xar_st_swift(Td),
        B_1 = xar_st_t21c(xar_st_subdir(Td, "t21c")),
        case al_truthy(A_1) of true -> B_1; false -> nil end;
        51 -> A_2 = xar_st_kotlin(Td),
        B_2 = xar_st_t18c_borrows(xar_st_subdir(Td, "t18c")),
        case al_truthy(A_2) of true -> B_2; false -> nil end;
        52 -> xar_st_t18(Td);
        _ -> nil
    end.

%% Actor worker loop that executes assigned self-test case indices in isolated `--st-case` subprocesses and reports exit status and output to the coordinator.
% !caps: (!actors !fs !exec !try)
xar_st_worker(Parent, SelfExe, Td) ->
    Idx = receive AlMsg_1 -> AlMsg_1 end,
    case (Idx =:= nil orelse Idx =:= []) of
        true -> nil;
        false ->
            Subd = (Td ++ "/c_" ++ al_str(Idx)),
            _Mk = sys_mkdir(Subd),
            Tr = al_try(fun() -> sys_exec([SelfExe, "--st-case", al_str(Idx), Subd], "") end),
            Res = case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok)) of
                true -> al_at(Tr, 1);
                false -> [-1, "", ("self-test worker exception: " ++ al_str(al_at(Tr, 1)))]
            end,
            (Parent ! al_vec([ok, self(), Idx, al_car(Res), al_car(al_cdr(Res)), al_nth(2, Res)])),
            xar_st_worker(Parent, SelfExe, Td)
    end.

%% Spawn and monitor `n` actor workers for parallel execution of renderer self-test cases.
% !caps: (!actors !fs !exec !try)
xar_st_spawn_workers(Parent, SelfExe, Td, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            Pid = spawn(fun() -> xar_st_worker(Parent, SelfExe, Td) end),
            erlang:monitor(process, Pid),
            xar_st_spawn_workers(Parent, SelfExe, Td, al_wrap((N - 1)), al_cons(Pid, Acc))
    end.

%% Send each newly spawned self-test worker its initial job (or `nil` to shut down surplus workers) and track active assignments.
% !caps: !actors
xar_st_dispatch_init(Pids, Jobs, Pend, Active) ->
    case (Pids =:= nil orelse Pids =:= []) of
        true -> {values, Jobs, Pend, Active};
        false -> case (Jobs =:= nil orelse Jobs =:= []) of
            true -> (al_car(Pids) ! nil),
            xar_st_dispatch_init(al_cdr(Pids), nil, Pend, Active);
            false -> (al_car(Pids) ! al_car(Jobs)),
            xar_st_dispatch_init(
                al_cdr(Pids),
                al_cdr(Jobs),
                al_wrap((Pend + 1)),
                al_put(Active, al_car(Pids), al_car(Jobs))
            )
        end
    end.

%% Coordinate the parallel self-test worker pool: collect results, feed remaining jobs to idle workers, and synthesize crash failures on worker `'down` messages.
% !caps: !actors
xar_st_pool_loop(Rem, Pend, Alive, Rmap, Active) ->
    case ((Pend =< 0) andalso (Alive =< 0)) of
        true -> Rmap;
        false ->
            Msg = receive AlMsg_1 -> AlMsg_1 end,
            case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= down)) of
                true -> Wpid = al_nth(1, Msg),
                Cur = maps:get(Wpid, Active, nil),
                Nalive = al_wrap((Alive - 1)),
                case (Cur =:= nil orelse Cur =:= []) of
                    true -> xar_st_pool_loop(Rem, Pend, Nalive, Rmap, Active);
                    false ->
                        xar_st_pool_loop(
                            Rem,
                            al_wrap((Pend - 1)),
                            Nalive,
                            al_put(Rmap, Cur, al_vec([ok, nil, Cur, -1, "", ("[FAIL] self-test case " ++ al_str(Cur) ++ " crashed")])),
                            maps:remove(Wpid, Active)
                        )
                end;
                false -> case ((is_tuple(Msg) andalso element(1, Msg) =:= al_vec) andalso
                    (al_len(Msg) =:= 6) andalso
                    (al_at(Msg, 0) =:= ok)) of
                    true -> Wpid_1 = al_at(Msg, 1),
                    Idx = al_at(Msg, 2),
                    Nmap = al_put(Rmap, Idx, Msg),
                    Nact = case maps:is_key(Wpid_1, Active) of
                        true -> maps:remove(Wpid_1, Active);
                        false -> Active
                    end,
                    case (Rem =:= nil orelse Rem =:= []) of
                        true ->
                            (Wpid_1 ! nil),
                            xar_st_pool_loop(nil, al_wrap((Pend - 1)), Alive, Nmap, Nact);
                        false ->
                            (Wpid_1 ! al_car(Rem)),
                            xar_st_pool_loop(al_cdr(Rem), Pend, Alive, Nmap, al_put(Nact, Wpid_1, al_car(Rem)))
                    end;
                    false -> xar_st_pool_loop(Rem, Pend, Alive, Rmap, Active)
                end
            end
    end.

%% Trim a single trailing newline from captured subprocess output so `print` does not emit extra blank lines.
% -spec xar_strip_nl1(string()) -> string().
xar_strip_nl1(S) ->
    N = al_len(S),
    case ((N > 0) andalso (al_at(S, al_wrap((N - 1))) =:= 10)) of
        true -> al_sub(S, 0, al_wrap((N - 1)));
        false -> S
    end.

%% Print buffered worker outputs in deterministic case order (1..n), tally per-case `[SKIP]` counts, and compute overall pass/fail status.
% !caps: (!io !fs)
xar_st_collect(I, N, Td, Rmap, AllOk, Nskip) ->
    case (I > N) of
        true -> {values, AllOk, Nskip};
        false ->
            M = maps:get(I, Rmap, nil),
            Subd = (Td ++ "/c_" ++ al_str(I)),
            Skp = xar_skip_count(Subd),
            case (M =:= nil orelse M =:= []) of
                true ->
                    print(("[FAIL] self-test case " ++ al_str(I) ++ " missing result")),
                    xar_st_collect(al_wrap((I + 1)), N, Td, Rmap, nil, al_wrap((Nskip + Skp)));
                false ->
                    Rc = al_at(M, 3),
                    Out = al_at(M, 4),
                    Err = al_at(M, 5),
                    case (al_len(Out) > 0) of
                        true -> print(xar_strip_nl1(Out));
                        false -> nil
                    end,
                    case (al_len(Err) > 0) of
                        true -> print(xar_strip_nl1(Err));
                        false -> nil
                    end,
                    case ((not (Rc =:= 0)) andalso (al_len(Out) =:= 0) andalso (al_len(Err) =:= 0)) of
                        true -> print(("[FAIL] self-test case " ++ al_str(I) ++ " exited rc=" ++ al_str(Rc)));
                        false -> nil
                    end,
                    xar_st_collect(
                        al_wrap((I + 1)),
                        N,
                        Td,
                        Rmap,
                        case al_truthy(AllOk) of true -> (Rc =:= 0); false -> nil end,
                        al_wrap((Nskip + Skp))
                    )
            end
    end.

%% Final verdict line: `ALL PASSED` only with zero skips, `PASSED WITH N SKIP(S)` when optional tools were absent,
%% else `FAILED`; skipped checks are never folded into the pass count.
xar_st_verdict(AllOk, Nskip) ->
    case (not al_truthy(AllOk)) of
        true -> "FAILED";
        false -> case (Nskip =:= 0) of
            true -> "ALL PASSED";
            false -> ("PASSED WITH " ++ al_str(Nskip) ++ case (Nskip =:= 1) of
    true -> " SKIP";
    false -> " SKIPS"
end)
        end
    end.

%% Orchestrate all 52 `--self-test` pool cases on 6 `--st-case` workers, merge the root and per-case skip logs,
%% print the summary and elapsed time, clean up the temp dir, and return exit code 0 (no failures) or 1.
% !caps: (!io !fs !exec !actors !try)
xar_run_self_test() ->
    Td = xar_make_temp_dir(),
    case (Td =:= nil orelse Td =:= []) of
        true ->
            xar_preflight(),
            xar_st_report("mktemp-dir", nil, "failed to create private temp dir"),
            1;
        false ->
            _Pf = xar_preflight_td(Td),
            T0 = sys_time_ns(),
            Argv0 = al_car(sys_argv()),
            SelfExe = case (is_list(Argv0) andalso (string_find(Argv0, "/", 0) >= 0)) of
                true -> Argv0;
                false -> "/proc/self/exe"
            end,
            Order = [
                52,
                51,
                50,
                15,
                46,
                49,
                45,
                41,
                40,
                42,
                43,
                44,
                38,
                39,
                37,
                35,
                36,
                48,
                47,
                32,
                33,
                34,
                6,
                10,
                12,
                16,
                21,
                22,
                28,
                29,
                30,
                31,
                3,
                2,
                20,
                14,
                8,
                9,
                4,
                19,
                1,
                7,
                13,
                17,
                18,
                23,
                24,
                25,
                26,
                27,
                5,
                11
            ],
            Pids = xar_st_spawn_workers(self(), SelfExe, Td, 6, nil),
            {values, Rem, Pend, Active} = xar_st_dispatch_init(Pids, Order, 0, #{}),
            Rmap = xar_st_pool_loop(Rem, Pend, 6, #{}, Active),
            {values, AllOk, Nskip0} = xar_st_collect(1, 52, Td, Rmap, true, 0),
            Ms = xar_format_ms((sys_time_ns() - T0)),
            Nskip = al_wrap((Nskip0 + xar_skip_count(Td))),
            print(
                ("SUMMARY: " ++ case al_truthy(AllOk) of
                    true -> "all checks PASS";
                    false -> "FAIL present"
                end ++ "; SKIP=" ++ al_str(Nskip) ++ " optional-tool checks skipped (not counted as PASS)")
            ),
            xar_rm_temp_dir(Td),
            print(("SELF-TEST " ++ xar_st_verdict(AllOk, Nskip) ++ " in " ++ Ms ++ " ms")),
            case al_truthy(AllOk) of
                true -> 0;
                false -> 1
            end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

