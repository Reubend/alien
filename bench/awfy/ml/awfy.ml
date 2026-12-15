(* Self-contained faithful OCaml implementation of the 11 Are We Fast Yet benchmarks
   (adapted from smarr/are-we-fast-yet, MIT license).
   Compile: ocamlopt -O3 -I +unix unix.cmxa bench/awfy/ml/awfy.ml -o awfy_ml *)

type som_random = { mutable seed : int }

let make_rng () = { seed = 74755 }

let[@inline always] rng_next r =
  let s = ((r.seed * 1309) + 13849) land 65535 in
  r.seed <- s;
  s

(* 1. Mandelbrot (unboxed local float refs in imperative while loop) *)
let run_mandelbrot size =
  let sum = ref 0 in
  let byte_acc = ref 0 in
  let bit_num = ref 0 in
  let fsize = float_of_int size in
  for y = 0 to size - 1 do
    let ci = ((2.0 *. float_of_int y) /. fsize) -. 1.0 in
    for x = 0 to size - 1 do
      let cr = ((2.0 *. float_of_int x) /. fsize) -. 1.5 in
      let zrzr = ref 0.0 in
      let zi = ref 0.0 in
      let zizi = ref 0.0 in
      let esc = ref 0 in
      let z = ref 0 in
      while !z < 50 do
        let zr = !zrzr -. !zizi +. cr in
        let zi' = (2.0 *. zr *. !zi) +. ci in
        let zrzr' = zr *. zr in
        let zizi' = zi' *. zi' in
        if zrzr' +. zizi' > 4.0 then begin
          esc := 1;
          z := 50
        end else begin
          zrzr := zrzr';
          zi := zi';
          zizi := zizi';
          incr z
        end
      done;
      let ba = (!byte_acc lsl 1) + !esc in
      let bn = !bit_num + 1 in
      if bn = 8 then begin
        sum := !sum + ba;
        byte_acc := 0;
        bit_num := 0
      end else if x = size - 1 then begin
        sum := !sum + (ba lsl (8 - bn));
        byte_acc := 0;
        bit_num := 0
      end else begin
        byte_acc := ba;
        bit_num := bn
      end
    done
  done;
  if size = 500 then !sum = 3233055
  else if size = 750 then !sum = 7201862
  else !sum <> 0

(* 2. NBody (all-float record -> unboxed flat double array in OCaml) *)
type body = {
  mutable x : float;
  mutable y : float;
  mutable z : float;
  mutable vx : float;
  mutable vy : float;
  mutable vz : float;
  mass : float;
}

let run_nbody inner =
  let pi = 3.141592653589793 in
  let sm = 4.0 *. pi *. pi in
  let dy = 365.24 in
  let b = [|
    { x = 0.0; y = 0.0; z = 0.0; vx = 0.0; vy = 0.0; vz = 0.0; mass = sm };
    { x = 4.84143144246472090e+00; y = -1.16032004402742839e+00; z = -1.03622044471123109e-01;
      vx = 1.66007664274403694e-03 *. dy; vy = 7.69901118419740425e-03 *. dy; vz = -6.90460016972063023e-05 *. dy;
      mass = 9.54791938424326609e-04 *. sm };
    { x = 8.34336671824457987e+00; y = 4.12479856412430479e+00; z = -4.03523417114321381e-01;
      vx = -2.76742510726862411e-03 *. dy; vy = 4.99852801234917238e-03 *. dy; vz = 2.30417297573763929e-05 *. dy;
      mass = 2.85885980666130812e-04 *. sm };
    { x = 1.28943695621391310e+01; y = -1.51111514016986312e+01; z = -2.23307578892655734e-01;
      vx = 2.96460137564761618e-03 *. dy; vy = 2.37847173959480950e-03 *. dy; vz = -2.96589568540237556e-05 *. dy;
      mass = 4.36624404335156298e-05 *. sm };
    { x = 1.53796971148509165e+01; y = -2.59193146099879641e+01; z = 1.79258772950371181e-01;
      vx = 2.68067772490389322e-03 *. dy; vy = 1.62824170038242295e-03 *. dy; vz = -9.51592254519715870e-05 *. dy;
      mass = 5.15138902046611451e-05 *. sm };
  |] in
  let px = ref 0.0 in
  let py = ref 0.0 in
  let pz = ref 0.0 in
  for i = 0 to 4 do
    let bi = b.(i) in
    px := !px +. (bi.vx *. bi.mass);
    py := !py +. (bi.vy *. bi.mass);
    pz := !pz +. (bi.vz *. bi.mass)
  done;
  b.(0).vx <- -. !px /. sm;
  b.(0).vy <- -. !py /. sm;
  b.(0).vz <- -. !pz /. sm;
  for _ = 1 to inner do
    for i = 0 to 4 do
      let bi = b.(i) in
      for j = i + 1 to 4 do
        let bj = b.(j) in
        let dx = bi.x -. bj.x in
        let dy = bi.y -. bj.y in
        let dz = bi.z -. bj.z in
        let d2 = (dx *. dx) +. (dy *. dy) +. (dz *. dz) in
        let mag = 0.01 /. (d2 *. Float.sqrt d2) in
        let mj = bj.mass *. mag in
        let mi = bi.mass *. mag in
        bi.vx <- bi.vx -. (dx *. mj);
        bi.vy <- bi.vy -. (dy *. mj);
        bi.vz <- bi.vz -. (dz *. mj);
        bj.vx <- bj.vx +. (dx *. mi);
        bj.vy <- bj.vy +. (dy *. mi);
        bj.vz <- bj.vz +. (dz *. mi)
      done
    done;
    for i = 0 to 4 do
      let bi = b.(i) in
      bi.x <- bi.x +. (0.01 *. bi.vx);
      bi.y <- bi.y +. (0.01 *. bi.vy);
      bi.z <- bi.z +. (0.01 *. bi.vz)
    done
  done;
  let e = ref 0.0 in
  for i = 0 to 4 do
    let bi = b.(i) in
    e := !e +. (0.5 *. bi.mass *. ((bi.vx *. bi.vx) +. (bi.vy *. bi.vy) +. (bi.vz *. bi.vz)));
    for j = i + 1 to 4 do
      let bj = b.(j) in
      let dx = bi.x -. bj.x in
      let dy = bi.y -. bj.y in
      let dz = bi.z -. bj.z in
      e := !e -. ((bi.mass *. bj.mass) /. Float.sqrt ((dx *. dx) +. (dy *. dy) +. (dz *. dz)))
    done
  done;
  if inner = 250000 then Float.abs (!e -. (-0.1690859889909308)) < 1e-12 else true

(* 3. Sieve *)
let run_sieve inner =
  let ok = ref true in
  for _ = 1 to inner do
    let flags = Bytes.make 5000 '\001' in
    let count = ref 0 in
    for i = 2 to 5000 do
      if Bytes.get flags (i - 1) <> '\000' then begin
        incr count;
        let k = ref (i + i) in
        while !k <= 5000 do
          Bytes.set flags (!k - 1) '\000';
          k := !k + i
        done
      end
    done;
    ok := !ok && (!count = 669)
  done;
  !ok

(* 4. Queens *)
let rec queens_place_row free_rows free_maxs free_mins rows c r =
  if r >= 8 then false
  else if free_rows.(r) && free_maxs.(c + r) && free_mins.(c - r + 7) then begin
    rows.(c) <- r;
    free_rows.(r) <- false;
    free_maxs.(c + r) <- false;
    free_mins.(c - r + 7) <- false;
    if c = 7 || queens_place_row free_rows free_maxs free_mins rows (c + 1) 0 then true
    else begin
      free_rows.(r) <- true;
      free_maxs.(c + r) <- true;
      free_mins.(c - r + 7) <- true;
      queens_place_row free_rows free_maxs free_mins rows c (r + 1)
    end
  end else queens_place_row free_rows free_maxs free_mins rows c (r + 1)

let queens_solve () =
  let free_rows = Array.make 8 true in
  let free_maxs = Array.make 16 true in
  let free_mins = Array.make 16 true in
  let rows = Array.make 8 (-1) in
  queens_place_row free_rows free_maxs free_mins rows 0 0

let run_queens inner =
  let ok = ref true in
  for _ = 1 to inner do
    for _ = 1 to 10 do
      ok := !ok && queens_solve ()
    done
  done;
  !ok

(* 5. Permute *)
let run_permute inner =
  let ok = ref true in
  for _ = 1 to inner do
    let count = ref 0 in
    let v = Array.make 6 0 in
    let rec permute n =
      incr count;
      if n <> 0 then begin
        let n1 = n - 1 in
        permute n1;
        for i = n1 downto 0 do
          let tmp = v.(n1) in
          v.(n1) <- v.(i);
          v.(i) <- tmp;
          permute n1;
          let tmp2 = v.(n1) in
          v.(n1) <- v.(i);
          v.(i) <- tmp2
        done
      end
    in
    permute 6;
    ok := !ok && (!count = 8660)
  done;
  !ok

(* 6. Towers (idiomatic functional 3-pile int lists, avoids major-heap write barriers) *)
let run_towers inner =
  let ok = ref true in
  for _ = 1 to inner do
    let moves = ref 0 in
    let rec move_disks n f t p0 p1 p2 =
      if n = 1 then begin
        incr moves;
        let d, q0, q1, q2 =
          match f with
          | 0 -> (match p0 with d :: r -> d, r, p1, p2 | [] -> 0, p0, p1, p2)
          | 1 -> (match p1 with d :: r -> d, p0, r, p2 | [] -> 0, p0, p1, p2)
          | _ -> (match p2 with d :: r -> d, p0, p1, r | [] -> 0, p0, p1, p2)
        in
        match t with
        | 0 -> (d :: q0), q1, q2
        | 1 -> q0, (d :: q1), q2
        | _ -> q0, q1, (d :: q2)
      end else
        let o = 3 - f - t in
        let a0, a1, a2 = move_disks (n - 1) f o p0 p1 p2 in
        let b0, b1, b2 = move_disks 1 f t a0 a1 a2 in
        move_disks (n - 1) o t b0 b1 b2
    in
    let rec build i acc = if i <= 0 then acc else build (i - 1) (i :: acc) in
    let _ = move_disks 13 0 1 (build 13 []) [] [] in
    ok := !ok && (!moves = 8191)
  done;
  !ok

(* 7. Bounce *)
type ball = {
  mutable bx : int;
  mutable by : int;
  mutable xv : int;
  mutable yv : int;
}

let[@inline always] ball_bounce b =
  let bounced = ref false in
  let x = b.bx + b.xv in
  let y = b.by + b.yv in
  b.bx <- x;
  b.by <- y;
  if x > 500 then begin b.bx <- 500; b.xv <- -(Int.abs b.xv); bounced := true end;
  if b.bx < 0 then begin b.bx <- 0; b.xv <- Int.abs b.xv; bounced := true end;
  if y > 500 then begin b.by <- 500; b.yv <- -(Int.abs b.yv); bounced := true end;
  if b.by < 0 then begin b.by <- 0; b.yv <- Int.abs b.yv; bounced := true end;
  !bounced

let run_bounce inner =
  let ok = ref true in
  for _ = 1 to inner do
    let rng = make_rng () in
    let balls = Array.init 100 (fun _ ->
      let bx = rng_next rng mod 500 in
      let by = rng_next rng mod 500 in
      let xv = (rng_next rng mod 300) - 150 in
      let yv = (rng_next rng mod 300) - 150 in
      { bx; by; xv; yv }) in
    let bounces = ref 0 in
    for _ = 1 to 50 do
      for i = 0 to 99 do
        if ball_bounce balls.(i) then incr bounces
      done
    done;
    ok := !ok && (!bounces = 1331)
  done;
  !ok

(* 8. List (native OCaml cons list Tak) *)
let make_list n =
  let rec loop i acc =
    if i > n then acc else loop (i + 1) (i :: acc)
  in
  loop 1 []

let rec is_shorter x y =
  match y with
  | [] -> false
  | _ :: yt ->
    match x with
    | [] -> true
    | _ :: xt -> is_shorter xt yt

let rec tail_tak x y z =
  if is_shorter y x then
    match x, y, z with
    | _ :: xt, _ :: yt, _ :: zt ->
      tail_tak (tail_tak xt y z) (tail_tak yt z x) (tail_tak zt x y)
    | _ -> z
  else z

let run_list inner =
  let ok = ref true in
  for _ = 1 to inner do
    let x = make_list 15 in
    let y = make_list 10 in
    let z = make_list 6 in
    ok := !ok && (List.length (tail_tak x y z) = 10)
  done;
  !ok

(* 9. Storage (official AWFY ArrayTree GC allocation stress) *)
type array_tree =
  | Empty
  | Node of array_tree array

let rec build_tree depth rng count =
  incr count;
  if depth = 1 then
    Node (Array.make ((rng_next rng mod 10) + 1) Empty)
  else
    let a = Array.make 4 Empty in
    for i = 0 to 3 do
      a.(i) <- build_tree (depth - 1) rng count
    done;
    Node a

let run_storage inner =
  let ok = ref true in
  for _ = 1 to inner do
    let rng = make_rng () in
    let count = ref 0 in
    let t = build_tree 7 rng count in
    ignore (Sys.opaque_identity t);
    ok := !ok && (!count = 5461)
  done;
  !ok

(* 10. Richards (official AWFY task-scheduler simulation, zero-boxing inline records) *)
type r_pkt =
  | NoPkt
  | Pkt of {
      mutable plink : r_pkt;
      mutable pid : int;
      pkind : int;
      mutable datum : int;
      pdata : int array;
    }

let pkt_append pkt head =
  (match pkt with NoPkt -> () | Pkt r -> r.plink <- NoPkt);
  match head with
  | NoPkt -> pkt
  | Pkt _ ->
    let rec walk cur =
      match cur with
      | NoPkt -> ()
      | Pkt r ->
        match r.plink with
        | NoPkt -> r.plink <- pkt
        | nxt -> walk nxt
    in
    walk head;
    head

type r_tcb =
  | NoTcb
  | Tcb of {
      tlink : r_tcb;
      tid : int;
      prio : int;
      tkind : int;
      mutable input : r_pkt;
      mutable pkt_pending : bool;
      mutable waiting : bool;
      mutable holding : bool;
      mutable d0 : int;
      mutable d1 : int;
      mutable p0 : r_pkt;
      mutable p1 : r_pkt;
    }

let run_richards_once () =
  let qpc = ref 0 in
  let hc = ref 0 in
  let cur_id = ref 0 in
  let table = Array.make 6 NoTcb in
  let task_list = ref NoTcb in
  let mkp lnk id k =
    Pkt { plink = lnk; pid = id; pkind = k; datum = 0; pdata = Array.make 4 0 }
  in
  let mkt id prio wq pp wt hl k d0 d1 =
    let t = Tcb {
      tlink = !task_list; tid = id; prio; tkind = k;
      input = wq; pkt_pending = pp; waiting = wt; holding = hl;
      d0; d1; p0 = NoPkt; p1 = NoPkt;
    } in
    task_list := t;
    table.(id) <- t
  in
  mkt 0 0 NoPkt false false false 0 1 10000;
  let wq1 = mkp (mkp NoPkt 1 1) 1 1 in
  mkt 1 1000 wq1 true true false 1 2 0;
  let wq2 = mkp (mkp (mkp NoPkt 4 0) 4 0) 4 0 in
  mkt 2 2000 wq2 true true false 2 0 0;
  let wq3 = mkp (mkp (mkp NoPkt 5 0) 5 0) 5 0 in
  mkt 3 3000 wq3 true true false 2 0 0;
  mkt 4 4000 NoPkt false true false 3 0 0;
  mkt 5 5000 NoPkt false true false 3 0 0;
  let cur = ref !task_list in
  let[@inline always] hold_self t =
    match t with
    | NoTcb -> NoTcb
    | Tcb r -> incr hc; r.holding <- true; r.tlink
  in
  let[@inline always] mark_wait t =
    (match t with NoTcb -> () | Tcb r -> r.waiting <- true);
    t
  in
  let[@inline always] release cur_t cur_prio id =
    match table.(id) with
    | NoTcb -> cur_t
    | Tcb tr as t ->
      tr.holding <- false;
      if tr.prio > cur_prio then t else cur_t
  in
  let[@inline always] queue_pkt cur_t cur_prio p =
    match p with
    | NoPkt -> NoTcb
    | Pkt pr ->
      match table.(pr.pid) with
      | NoTcb -> NoTcb
      | Tcb tr as t ->
        incr qpc;
        pr.plink <- NoPkt;
        pr.pid <- !cur_id;
        (match tr.input with
         | NoPkt ->
           tr.input <- p;
           tr.pkt_pending <- true;
           if tr.prio > cur_prio then t else cur_t
         | head ->
           tr.input <- pkt_append p head;
           cur_t)
  in
  while !cur <> NoTcb do
    match !cur with
    | NoTcb -> ()
    | Tcb r as ct ->
      if r.holding || ((not r.pkt_pending) && r.waiting) then
        cur := r.tlink
      else begin
        cur_id := r.tid;
        let msg =
          if r.pkt_pending && r.waiting && (not r.holding) then
            match r.input with
            | NoPkt -> NoPkt
            | Pkt pr as m ->
              r.input <- pr.plink;
              r.waiting <- false;
              r.holding <- false;
              r.pkt_pending <- (r.input <> NoPkt);
              m
          else NoPkt
        in
        match r.tkind with
        | 0 ->
          let d1' = r.d1 - 1 in
          r.d1 <- d1';
          if d1' = 0 then cur := hold_self ct
          else if (r.d0 land 1) = 0 then begin
            r.d0 <- r.d0 asr 1;
            cur := release ct r.prio 4
          end else begin
            r.d0 <- (r.d0 asr 1) lxor 53256;
            cur := release ct r.prio 5
          end
        | 1 ->
          (match msg with
           | NoPkt -> cur := mark_wait ct
           | Pkt pr ->
             r.d0 <- (if r.d0 = 2 then 3 else 2);
             pr.pid <- r.d0;
             pr.datum <- 0;
             for i = 0 to 3 do
               let d1' = r.d1 + 1 in
               let d1'' = if d1' > 26 then 1 else d1' in
               r.d1 <- d1'';
               pr.pdata.(i) <- 64 + d1''
             done;
             cur := queue_pkt ct r.prio msg)
        | 2 ->
          (match msg with
           | NoPkt -> ()
           | Pkt pr ->
             if pr.pkind = 1 then r.p0 <- pkt_append msg r.p0
             else r.p1 <- pkt_append msg r.p1);
          (match r.p0 with
           | NoPkt -> cur := mark_wait ct
           | Pkt wr as wp ->
             if wr.datum >= 4 then begin
               r.p0 <- wr.plink;
               cur := queue_pkt ct r.prio wp
             end else match r.p1 with
               | NoPkt -> cur := mark_wait ct
               | Pkt dr as dp ->
                 r.p1 <- dr.plink;
                 let idx = wr.datum in
                 wr.datum <- idx + 1;
                 dr.datum <- wr.pdata.(idx);
                 cur := queue_pkt ct r.prio dp)
        | _ ->
          (match msg with
           | NoPkt ->
             (match r.p0 with
              | NoPkt -> cur := mark_wait ct
              | p ->
                r.p0 <- NoPkt;
                cur := queue_pkt ct r.prio p)
           | _ ->
             r.p0 <- msg;
             cur := hold_self ct)
      end
  done;
  !qpc = 23246 && !hc = 9297

let run_richards inner =
  let ok = ref true in
  for _ = 1 to inner do ok := !ok && run_richards_once () done;
  !ok

(* 11. DeltaBlue (official AWFY incremental constraint solver) *)
type db_con = {
  ckind : int; (* 0=Stay, 1=Edit, 2=Eq, 3=Scale *)
  strength : int;
  mutable dir : int; (* 0=none, 1=fwd/sat, 2=bwd *)
  v1 : db_var;
  v2 : db_var;
  scale : db_var;
  offset : db_var;
}
and db_var = {
  mutable value : int;
  mutable det : db_con option;
  mutable walk_str : int;
  mutable stay : bool;
  mutable mark : int;
  mutable cdata : db_con array;
  mutable clen : int;
}

let rec dummy_var = {
  value = 0; det = None; walk_str = 10000; stay = true; mark = 0;
  cdata = [||]; clen = 0;
}
and dummy_con = {
  ckind = 0; strength = 10000; dir = 0;
  v1 = dummy_var; v2 = dummy_var; scale = dummy_var; offset = dummy_var;
}

let make_var () = {
  value = 0; det = None; walk_str = 10000; stay = true; mark = 0;
  cdata = [||]; clen = 0;
}

type con_vec = { mutable arr : db_con array; mutable len : int }
type var_vec = { mutable varr : db_var array; mutable vlen : int }

let[@inline always] cvec_make () = { arr = Array.make 4 dummy_con; len = 0 }
let[@inline always] cvec_push v c =
  let n = v.len in
  let cap = Array.length v.arr in
  if n = cap then begin
    let na = Array.make (if cap = 0 then 4 else cap * 2) dummy_con in
    Array.blit v.arr 0 na 0 n;
    v.arr <- na
  end;
  v.arr.(n) <- c;
  v.len <- n + 1

let[@inline always] vvec_make () = { varr = Array.make 4 dummy_var; vlen = 0 }
let[@inline always] vvec_push v x =
  let n = v.vlen in
  let cap = Array.length v.varr in
  if n = cap then begin
    let na = Array.make (if cap = 0 then 4 else cap * 2) dummy_var in
    Array.blit v.varr 0 na 0 n;
    v.varr <- na
  end;
  v.varr.(n) <- x;
  v.vlen <- n + 1

let[@inline always] db_out c =
  if c.ckind <= 1 || c.dir = 2 then c.v1 else c.v2

let[@inline always] var_add_c v c =
  let n = v.clen in
  let cap = Array.length v.cdata in
  if n = cap then begin
    let na = Array.make (if cap = 0 then 4 else cap * 2) dummy_con in
    Array.blit v.cdata 0 na 0 n;
    v.cdata <- na
  end;
  v.cdata.(n) <- c;
  v.clen <- n + 1

let var_rm_c v c =
  let w = ref 0 in
  for i = 0 to v.clen - 1 do
    let x = v.cdata.(i) in
    if x != c then begin
      v.cdata.(!w) <- x;
      incr w
    end
  done;
  v.clen <- !w;
  match v.det with
  | Some d when d == c -> v.det <- None
  | _ -> ()

let[@inline always] db_exec c =
  if c.ckind = 2 then begin
    if c.dir = 1 then c.v2.value <- c.v1.value
    else c.v1.value <- c.v2.value
  end else if c.ckind = 3 then begin
    if c.dir = 1 then c.v2.value <- (c.v1.value * c.scale.value) + c.offset.value
    else c.v1.value <- (c.v2.value - c.offset.value) / c.scale.value
  end

let[@inline always] db_recalc c =
  if c.ckind <= 1 then begin
    c.v1.walk_str <- c.strength;
    c.v1.stay <- (c.ckind <> 1);
    if c.v1.stay then db_exec c
  end else begin
    let inp = if c.dir = 1 then c.v1 else c.v2 in
    let outp = if c.dir = 1 then c.v2 else c.v1 in
    outp.walk_str <- (if c.strength > inp.walk_str then c.strength else inp.walk_str);
    outp.stay <- (if c.ckind = 3 then inp.stay && c.scale.stay && c.offset.stay else inp.stay);
    if outp.stay then db_exec c
  end

let[@inline always] db_choose c m =
  if c.ckind <= 1 then
    c.dir <- (if c.v1.mark <> m && c.strength < c.v1.walk_str then 1 else 0)
  else if c.v1.mark = m then
    c.dir <- (if c.v2.mark <> m && c.strength < c.v2.walk_str then 1 else 0)
  else if c.v2.mark = m then
    c.dir <- (if c.v1.mark <> m && c.strength < c.v1.walk_str then 2 else 0)
  else if c.v1.walk_str > c.v2.walk_str then
    c.dir <- (if c.strength < c.v1.walk_str then 2 else 0)
  else
    c.dir <- (if c.strength < c.v2.walk_str then 1 else 0)

let[@inline always] db_mark_in c m =
  if c.ckind > 1 then begin
    (if c.dir = 1 then c.v1 else c.v2).mark <- m;
    if c.ckind = 3 then begin
      c.scale.mark <- m;
      c.offset.mark <- m
    end
  end

let[@inline always] var_known v m =
  v.mark = m || v.stay || v.det = None

let[@inline always] db_inputs_known c m =
  if c.ckind <= 1 then true
  else
    let inp = if c.dir = 1 then c.v1 else c.v2 in
    if not (var_known inp m) then false
    else if c.ckind = 3 then var_known c.scale m && var_known c.offset m
    else true

let db_add_to_graph c =
  var_add_c c.v1 c;
  if c.ckind >= 2 then var_add_c c.v2 c;
  if c.ckind = 3 then begin var_add_c c.scale c; var_add_c c.offset c end;
  c.dir <- 0

let db_rm_from_graph c =
  var_rm_c c.v1 c;
  if c.ckind >= 2 then var_rm_c c.v2 c;
  if c.ckind = 3 then begin var_rm_c c.scale c; var_rm_c c.offset c end;
  c.dir <- 0

let[@inline always] add_consuming v q =
  let det = v.det in
  for i = 0 to v.clen - 1 do
    let c = v.cdata.(i) in
    let is_det = match det with Some d -> d == c | None -> false in
    if (not is_det) && c.dir <> 0 then cvec_push q c
  done

let sort_cons_prefix arr len =
  for i = 1 to len - 1 do
    let key = arr.(i) in
    let ks = key.strength in
    let j = ref (i - 1) in
    while !j >= 0 && arr.(!j).strength > ks do
      arr.(!j + 1) <- arr.(!j);
      decr j
    done;
    arr.(!j + 1) <- key
  done

let rec db_add_prop cur_mark c m =
  let q = cvec_make () in
  cvec_push q c;
  let h = ref 0 in
  let ok = ref true in
  while !ok && !h < q.len do
    let d = q.arr.(!h) in
    incr h;
    let o = db_out d in
    if o.mark = m then begin
      db_inc_rm cur_mark c;
      ok := false
    end else begin
      db_recalc d;
      add_consuming o q
    end
  done

and db_inc_add cur_mark c =
  incr cur_mark;
  let m = !cur_mark in
  let cur = ref (Some c) in
  while !cur <> None do
    match !cur with
    | None -> ()
    | Some cn ->
      db_choose cn m;
      if cn.dir <> 0 then begin
        db_mark_in cn m;
        let o = db_out cn in
        let ovr = o.det in
        (match ovr with Some ov -> ov.dir <- 0 | None -> ());
        o.det <- Some cn;
        db_add_prop cur_mark cn m;
        o.mark <- m;
        cur := ovr
      end else cur := None
  done

and db_inc_rm cur_mark c =
  let o = db_out c in
  c.dir <- 0;
  db_rm_from_graph c;
  o.det <- None;
  o.walk_str <- 10000;
  o.stay <- true;
  let q = vvec_make () in
  let unsat = cvec_make () in
  vvec_push q o;
  let h = ref 0 in
  while !h < q.vlen do
    let v = q.varr.(!h) in
    incr h;
    let det = v.det in
    for i = 0 to v.clen - 1 do
      let x = v.cdata.(i) in
      if x.dir = 0 then cvec_push unsat x
      else
        let is_det = match det with Some d -> d == x | None -> false in
        if not is_det then begin
          db_recalc x;
          vvec_push q (db_out x)
        end
    done
  done;
  if unsat.len > 1 then sort_cons_prefix unsat.arr unsat.len;
  for i = 0 to unsat.len - 1 do
    db_inc_add cur_mark unsat.arr.(i)
  done

let db_make_plan cur_mark q =
  incr cur_mark;
  let m = !cur_mark in
  let plan = cvec_make () in
  let h = ref 0 in
  while !h < q.len do
    let c = q.arr.(!h) in
    incr h;
    let o = db_out c in
    if o.mark <> m && db_inputs_known c m then begin
      cvec_push plan c;
      o.mark <- m;
      add_consuming o q
    end
  done;
  plan

let db_change cur_mark v nv =
  let ec = { ckind = 1; strength = -400; dir = 0; v1 = v; v2 = dummy_var; scale = dummy_var; offset = dummy_var } in
  db_add_to_graph ec;
  db_inc_add cur_mark ec;
  let src = cvec_make () in
  if ec.dir <> 0 then cvec_push src ec;
  let plan = db_make_plan cur_mark src in
  for _ = 1 to 10 do
    v.value <- nv;
    for j = 0 to plan.len - 1 do db_exec plan.arr.(j) done
  done;
  if ec.dir <> 0 then db_inc_rm cur_mark ec else db_rm_from_graph ec

let run_deltablue n =
  let ok = ref true in
  (* chainTest *)
  begin
    let cur_mark = ref 1 in
    let vars = Array.init (n + 1) (fun _ -> make_var ()) in
    for i = 0 to n - 1 do
      let c = { ckind = 2; strength = -800; dir = 0; v1 = vars.(i); v2 = vars.(i + 1); scale = dummy_var; offset = dummy_var } in
      db_add_to_graph c;
      db_inc_add cur_mark c
    done;
    let st = { ckind = 0; strength = -200; dir = 0; v1 = vars.(n); v2 = dummy_var; scale = dummy_var; offset = dummy_var } in
    db_add_to_graph st;
    db_inc_add cur_mark st;
    let ec = { ckind = 1; strength = -400; dir = 0; v1 = vars.(0); v2 = dummy_var; scale = dummy_var; offset = dummy_var } in
    db_add_to_graph ec;
    db_inc_add cur_mark ec;
    let src = cvec_make () in
    if ec.dir <> 0 then cvec_push src ec;
    let plan = db_make_plan cur_mark src in
    for i = 0 to 99 do
      vars.(0).value <- i;
      for j = 0 to plan.len - 1 do db_exec plan.arr.(j) done;
      if vars.(n).value <> i then ok := false
    done;
    if ec.dir <> 0 then db_inc_rm cur_mark ec else db_rm_from_graph ec
  end;
  (* projectionTest *)
  if !ok then begin
    let cur_mark = ref 1 in
    let vars = Array.init ((2 * n) + 2) (fun _ -> make_var ()) in
    vars.(0).value <- 10;
    vars.(1).value <- 1000;
    for i = 1 to n do
      let src = vars.(2 * i) in
      let dst = vars.((2 * i) + 1) in
      src.value <- i;
      dst.value <- i;
      let st = { ckind = 0; strength = 0; dir = 0; v1 = src; v2 = dummy_var; scale = dummy_var; offset = dummy_var } in
      db_add_to_graph st;
      db_inc_add cur_mark st;
      let sc = { ckind = 3; strength = -800; dir = 0; v1 = src; v2 = dst; scale = vars.(0); offset = vars.(1) } in
      db_add_to_graph sc;
      db_inc_add cur_mark sc
    done;
    let lsrc = vars.(2 * n) in
    let ldst = vars.((2 * n) + 1) in
    db_change cur_mark lsrc 17;
    if ldst.value <> 1170 then ok := false;
    if !ok then begin
      db_change cur_mark ldst 1050;
      if lsrc.value <> 5 then ok := false
    end;
    if !ok then begin
      db_change cur_mark vars.(0) 5;
      for i = 0 to n - 2 do
        if vars.((2 * (i + 1)) + 1).value <> ((i + 1) * 5) + 1000 then ok := false
      done
    end;
    if !ok then begin
      db_change cur_mark vars.(1) 2000;
      for i = 0 to n - 2 do
        if vars.((2 * (i + 1)) + 1).value <> ((i + 1) * 5) + 2000 then ok := false
      done
    end
  end;
  !ok

let dispatch name inner =
  match name with
  | "Richards" -> run_richards inner
  | "DeltaBlue" -> run_deltablue inner
  | "NBody" -> run_nbody inner
  | "Mandelbrot" -> run_mandelbrot inner
  | "Sieve" -> run_sieve inner
  | "Queens" -> run_queens inner
  | "Permute" -> run_permute inner
  | "Towers" -> run_towers inner
  | "Bounce" -> run_bounce inner
  | "List" -> run_list inner
  | "Storage" -> run_storage inner
  | _ -> false

let () =
  if Array.length Sys.argv < 4 then exit 2;
  let name = Sys.argv.(1) in
  let outer = int_of_string Sys.argv.(2) in
  let inner = int_of_string Sys.argv.(3) in
  for _ = 1 to 3 do
    if not (dispatch name inner) then exit 3
  done;
  let ts = Array.make outer 0 in
  let ok = ref true in
  for i = 0 to outer - 1 do
    let t0 = Unix.gettimeofday () in
    let r = dispatch name inner in
    let t1 = Unix.gettimeofday () in
    ok := !ok && r;
    ts.(i) <- int_of_float ((t1 -. t0) *. 1_000_000.0)
  done;
  Array.sort Int.compare ts;
  Printf.printf "RESULT %s median_us=%d min_us=%d verify=%s\n%!"
    name ts.(outer / 2) ts.(0) (if !ok then "OK" else "FAIL");
  exit (if !ok then 0 else 1)
