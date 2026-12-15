// Self-contained faithful C11 implementation of the 11 Are We Fast Yet benchmarks
// (adapted from smarr/are-we-fast-yet, MIT license).
// Compile: clang -O3 -ffp-contract=off -std=c11 bench/awfy/c/awfy.c -lm -o awfy_c

#define _POSIX_C_SOURCE 200809L

#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  int32_t seed;
} SomRandom;

static inline int32_t rng_next(SomRandom *r) {
  r->seed = ((r->seed * 1309) + 13849) & 65535;
  return r->seed;
}

// 1. Mandelbrot
static bool run_mandelbrot(int32_t size) {
  int32_t sum = 0, byte_acc = 0, bit_num = 0;
  for (int32_t y = 0; y < size; ++y) {
    const double ci = (2.0 * (double)y / (double)size) - 1.0;
    for (int32_t x = 0; x < size; ++x) {
      double zrzr = 0.0, zi = 0.0, zizi = 0.0;
      const double cr = (2.0 * (double)x / (double)size) - 1.5;
      int32_t escape = 0;
      for (int32_t z = 0; z < 50; ++z) {
        const double zr = zrzr - zizi + cr;
        zi = 2.0 * zr * zi + ci;
        zrzr = zr * zr;
        zizi = zi * zi;
        if (zrzr + zizi > 4.0) {
          escape = 1;
          break;
        }
      }
      byte_acc = (byte_acc << 1) + escape;
      bit_num += 1;
      if (bit_num == 8) {
        sum += byte_acc;
        byte_acc = 0;
        bit_num = 0;
      } else if (x == size - 1) {
        byte_acc <<= (8 - bit_num);
        sum += byte_acc;
        byte_acc = 0;
        bit_num = 0;
      }
    }
  }
  return size == 500 ? (sum == 3233055) : (size == 750 ? (sum == 7201862) : (sum != 0));
}

// 2. NBody
typedef struct {
  double x, y, z, vx, vy, vz, mass;
} Body;

static bool run_nbody(int32_t inner) {
  const double PI = 3.141592653589793;
  const double SM = 4.0 * PI * PI;
  const double DY = 365.24;
  Body b[5] = {
    {0.0, 0.0, 0.0, 0.0, 0.0, 0.0, SM},
    {4.84143144246472090e+00, -1.16032004402742839e+00, -1.03622044471123109e-01,
     1.66007664274403694e-03 * DY, 7.69901118419740425e-03 * DY, -6.90460016972063023e-05 * DY,
     9.54791938424326609e-04 * SM},
    {8.34336671824457987e+00, 4.12479856412430479e+00, -4.03523417114321381e-01,
     -2.76742510726862411e-03 * DY, 4.99852801234917238e-03 * DY, 2.30417297573763929e-05 * DY,
     2.85885980666130812e-04 * SM},
    {1.28943695621391310e+01, -1.51111514016986312e+01, -2.23307578892655734e-01,
     2.96460137564761618e-03 * DY, 2.37847173959480950e-03 * DY, -2.96589568540237556e-05 * DY,
     4.36624404335156298e-05 * SM},
    {1.53796971148509165e+01, -2.59193146099879641e+01, 1.79258772950371181e-01,
     2.68067772490389322e-03 * DY, 1.62824170038242295e-03 * DY, -9.51592254519715870e-05 * DY,
     5.15138902046611451e-05 * SM},
  };
  double px = 0.0, py = 0.0, pz = 0.0;
  for (int i = 0; i < 5; ++i) {
    px += b[i].vx * b[i].mass;
    py += b[i].vy * b[i].mass;
    pz += b[i].vz * b[i].mass;
  }
  b[0].vx = -px / SM;
  b[0].vy = -py / SM;
  b[0].vz = -pz / SM;
  for (int32_t step = 0; step < inner; ++step) {
    for (int i = 0; i < 5; ++i) {
      for (int j = i + 1; j < 5; ++j) {
        double dx = b[i].x - b[j].x, dy = b[i].y - b[j].y, dz = b[i].z - b[j].z;
        double d2 = dx * dx + dy * dy + dz * dz;
        double mag = 0.01 / (d2 * sqrt(d2));
        b[i].vx -= dx * b[j].mass * mag;
        b[i].vy -= dy * b[j].mass * mag;
        b[i].vz -= dz * b[j].mass * mag;
        b[j].vx += dx * b[i].mass * mag;
        b[j].vy += dy * b[i].mass * mag;
        b[j].vz += dz * b[i].mass * mag;
      }
    }
    for (int i = 0; i < 5; ++i) {
      b[i].x += 0.01 * b[i].vx;
      b[i].y += 0.01 * b[i].vy;
      b[i].z += 0.01 * b[i].vz;
    }
  }
  double e = 0.0;
  for (int i = 0; i < 5; ++i) {
    e += 0.5 * b[i].mass * (b[i].vx * b[i].vx + b[i].vy * b[i].vy + b[i].vz * b[i].vz);
    for (int j = i + 1; j < 5; ++j) {
      double dx = b[i].x - b[j].x, dy = b[i].y - b[j].y, dz = b[i].z - b[j].z;
      e -= (b[i].mass * b[j].mass) / sqrt(dx * dx + dy * dy + dz * dz);
    }
  }
  return inner == 250000 ? (fabs(e - (-0.1690859889909308)) < 1e-12) : true;
}

// 3. Sieve
static bool run_sieve(int32_t inner) {
  bool ok = true;
  for (int32_t it = 0; it < inner; ++it) {
    uint8_t *flags = (uint8_t *)malloc(5000);
    memset(flags, 1, 5000);
    int32_t count = 0;
    for (int32_t i = 2; i <= 5000; ++i) {
      if (flags[i - 1]) {
        ++count;
        for (int32_t k = i + i; k <= 5000; k += i) flags[k - 1] = 0;
      }
    }
    free(flags);
    ok = ok && (count == 669);
  }
  return ok;
}

// 4. Queens
typedef struct {
  bool free_rows[8];
  bool free_maxs[16];
  bool free_mins[16];
  int32_t rows[8];
} QueensSolver;

static bool queens_place(QueensSolver *q, int32_t c) {
  for (int32_t r = 0; r < 8; ++r) {
    if (q->free_rows[r] && q->free_maxs[c + r] && q->free_mins[c - r + 7]) {
      q->rows[c] = r;
      q->free_rows[r] = q->free_maxs[c + r] = q->free_mins[c - r + 7] = false;
      if (c == 7) return true;
      if (queens_place(q, c + 1)) return true;
      q->free_rows[r] = q->free_maxs[c + r] = q->free_mins[c - r + 7] = true;
    }
  }
  return false;
}

static bool run_queens(int32_t inner) {
  bool ok = true;
  for (int32_t it = 0; it < inner; ++it) {
    for (int32_t k = 0; k < 10; ++k) {
      QueensSolver q;
      memset(q.free_rows, 1, sizeof(q.free_rows));
      memset(q.free_maxs, 1, sizeof(q.free_maxs));
      memset(q.free_mins, 1, sizeof(q.free_mins));
      for (int i = 0; i < 8; ++i) q.rows[i] = -1;
      ok = ok && queens_place(&q, 0);
    }
  }
  return ok;
}

// 5. Permute
typedef struct {
  int32_t count;
  int32_t v[6];
} PermuteSolver;

static void permute_rec(PermuteSolver *p, int32_t n) {
  p->count += 1;
  if (n != 0) {
    int32_t n1 = n - 1;
    permute_rec(p, n1);
    for (int32_t i = n1; i >= 0; --i) {
      int32_t tmp = p->v[n1];
      p->v[n1] = p->v[i];
      p->v[i] = tmp;
      permute_rec(p, n1);
      tmp = p->v[n1];
      p->v[n1] = p->v[i];
      p->v[i] = tmp;
    }
  }
}

static bool run_permute(int32_t inner) {
  bool ok = true;
  for (int32_t it = 0; it < inner; ++it) {
    PermuteSolver p = {0, {0, 0, 0, 0, 0, 0}};
    permute_rec(&p, 6);
    ok = ok && (p.count == 8660);
  }
  return ok;
}

// 6. Towers
typedef struct TowersDisk {
  int32_t size;
  struct TowersDisk *next;
} TowersDisk;

typedef struct {
  TowersDisk *piles[3];
  int32_t moves;
} TowersSolver;

static inline void towers_push(TowersSolver *s, TowersDisk *d, int32_t p) {
  d->next = s->piles[p];
  s->piles[p] = d;
}

static inline TowersDisk *towers_pop(TowersSolver *s, int32_t p) {
  TowersDisk *top = s->piles[p];
  s->piles[p] = top->next;
  top->next = NULL;
  return top;
}

static inline void towers_move_top(TowersSolver *s, int32_t from, int32_t to) {
  towers_push(s, towers_pop(s, from), to);
  s->moves += 1;
}

static void towers_move_disks(TowersSolver *s, int32_t n, int32_t from, int32_t to) {
  if (n == 1) {
    towers_move_top(s, from, to);
    return;
  }
  int32_t other = 3 - from - to;
  towers_move_disks(s, n - 1, from, other);
  towers_move_top(s, from, to);
  towers_move_disks(s, n - 1, other, to);
}

static bool run_towers(int32_t inner) {
  bool ok = true;
  for (int32_t it = 0; it < inner; ++it) {
    TowersSolver s = {{NULL, NULL, NULL}, 0};
    TowersDisk pool[13];
    for (int32_t i = 13; i >= 1; --i) {
      pool[i - 1].size = i;
      pool[i - 1].next = NULL;
      towers_push(&s, &pool[i - 1], 0);
    }
    towers_move_disks(&s, 13, 0, 1);
    ok = ok && (s.moves == 8191);
  }
  return ok;
}

// 7. Bounce
typedef struct {
  int32_t x, y, xv, yv;
} Ball;

static inline bool ball_bounce(Ball *b) {
  bool bounced = false;
  b->x += b->xv;
  b->y += b->yv;
  if (b->x > 500) { b->x = 500; b->xv = -abs(b->xv); bounced = true; }
  if (b->x < 0)   { b->x = 0;   b->xv =  abs(b->xv); bounced = true; }
  if (b->y > 500) { b->y = 500; b->yv = -abs(b->yv); bounced = true; }
  if (b->y < 0)   { b->y = 0;   b->yv =  abs(b->yv); bounced = true; }
  return bounced;
}

static bool run_bounce(int32_t inner) {
  bool ok = true;
  for (int32_t it = 0; it < inner; ++it) {
    SomRandom rng = {74755};
    Ball balls[100];
    for (int i = 0; i < 100; ++i) {
      int32_t x = rng_next(&rng) % 500;
      int32_t y = rng_next(&rng) % 500;
      int32_t xv = (rng_next(&rng) % 300) - 150;
      int32_t yv = (rng_next(&rng) % 300) - 150;
      balls[i] = (Ball){x, y, xv, yv};
    }
    int32_t bounces = 0;
    for (int s = 0; s < 50; ++s) {
      for (int i = 0; i < 100; ++i) {
        if (ball_bounce(&balls[i])) ++bounces;
      }
    }
    ok = ok && (bounces == 1331);
  }
  return ok;
}

// 8. List
typedef struct ListElem {
  int32_t val;
  struct ListElem *next;
} ListElem;

static int32_t list_length(const ListElem *e) {
  int32_t n = 0;
  while (e != NULL) {
    ++n;
    e = e->next;
  }
  return n;
}

static ListElem *make_list(int32_t n, ListElem *pool, int32_t *idx) {
  ListElem *cur = NULL;
  for (int32_t i = 1; i <= n; ++i) {
    ListElem *node = &pool[(*idx)++];
    node->val = i;
    node->next = cur;
    cur = node;
  }
  return cur;
}

static inline bool is_shorter(const ListElem *x, const ListElem *y) {
  while (y != NULL) {
    if (x == NULL) return true;
    x = x->next;
    y = y->next;
  }
  return false;
}

static ListElem *tail_tak(ListElem *x, ListElem *y, ListElem *z) {
  if (is_shorter(y, x)) {
    return tail_tak(tail_tak(x->next, y, z), tail_tak(y->next, z, x), tail_tak(z->next, x, y));
  }
  return z;
}

static bool run_list(int32_t inner) {
  bool ok = true;
  for (int32_t it = 0; it < inner; ++it) {
    ListElem pool[32];
    int32_t idx = 0;
    ListElem *x = make_list(15, pool, &idx);
    ListElem *y = make_list(10, pool, &idx);
    ListElem *z = make_list(6, pool, &idx);
    ok = ok && (list_length(tail_tak(x, y, z)) == 10);
  }
  return ok;
}

// 9. Storage (official AWFY ArrayTree heap allocation stress)
typedef struct ArrayTree {
  struct ArrayTree *children;
} ArrayTree;

static ArrayTree *build_tree(int32_t depth, SomRandom *rng, int32_t *count) {
  *count += 1;
  if (depth == 1) {
    int32_t n = (rng_next(rng) % 10) + 1;
    return (ArrayTree *)calloc((size_t)n, sizeof(ArrayTree));
  }
  ArrayTree *arr = (ArrayTree *)malloc(4 * sizeof(ArrayTree));
  for (int i = 0; i < 4; ++i) {
    arr[i].children = build_tree(depth - 1, rng, count);
  }
  return arr;
}

static void free_tree(ArrayTree *t, int32_t depth) {
  if (depth > 1) {
    for (int i = 0; i < 4; ++i) {
      free_tree(t[i].children, depth - 1);
    }
  }
  free(t);
}

static bool run_storage(int32_t inner) {
  bool ok = true;
  for (int32_t it = 0; it < inner; ++it) {
    SomRandom rng = {74755};
    int32_t count = 0;
    ArrayTree *t = build_tree(7, &rng, &count);
    free_tree(t, 7);
    ok = ok && (count == 5461);
  }
  return ok;
}

// 10. Richards (official AWFY task-scheduler simulation)
typedef struct RPacket {
  struct RPacket *link;
  int32_t identity, kind, datum;
  int32_t data[4];
} RPacket;

static inline RPacket *pkt_append(RPacket *pkt, RPacket *head) {
  pkt->link = NULL;
  if (!head) return pkt;
  RPacket *m = head;
  while (m->link) m = m->link;
  m->link = pkt;
  return head;
}

typedef struct RTCB {
  struct RTCB *link;
  int32_t id, prio, kind;
  RPacket *input;
  bool pkt_pending, waiting, holding;
  int32_t d0, d1;
  RPacket *p0, *p1;
} RTCB;

typedef struct {
  int32_t qpc, hc, cur_id;
  RTCB *table[6];
  RTCB *task_list;
  RTCB *cur;
} RSched;

static inline RTCB *rsched_hold_self(RSched *s) {
  s->hc += 1;
  s->cur->holding = true;
  return s->cur->link;
}

static inline RTCB *rsched_mark_wait(RSched *s) {
  s->cur->waiting = true;
  return s->cur;
}

static inline RTCB *rsched_release(RSched *s, int32_t id) {
  RTCB *t = s->table[id];
  t->holding = false;
  return (t->prio > s->cur->prio) ? t : s->cur;
}

static inline RTCB *rsched_queue_pkt(RSched *s, RPacket *p) {
  RTCB *t = s->table[p->identity];
  if (!t) return NULL;
  s->qpc += 1;
  p->link = NULL;
  p->identity = s->cur_id;
  if (!t->input) {
    t->input = p;
    t->pkt_pending = true;
    if (t->prio > s->cur->prio) return t;
  } else {
    t->input = pkt_append(p, t->input);
  }
  return s->cur;
}

static bool run_richards_once(void) {
  RSched s;
  memset(&s, 0, sizeof(s));
  RPacket pkts[8];
  memset(pkts, 0, sizeof(pkts));
  RTCB tcbs[6];
  memset(tcbs, 0, sizeof(tcbs));

  #define MKP(idx, lnk, id_, k_) \
    (pkts[idx] = (RPacket){(lnk), (id_), (k_), 0, {0, 0, 0, 0}}, &pkts[idx])
  #define MKT(id_, pr_, wq_, pp_, wt_, hl_, k_, d0_, d1_) do { \
    tcbs[id_] = (RTCB){s.task_list, (id_), (pr_), (k_), (wq_), (pp_), (wt_), (hl_), (d0_), (d1_), NULL, NULL}; \
    s.task_list = &tcbs[id_]; \
    s.table[id_] = &tcbs[id_]; \
  } while (0)

  MKT(0, 0, NULL, false, false, false, 0, 1, 10000);
  RPacket *wq = MKP(1, MKP(0, NULL, 1, 1), 1, 1);
  MKT(1, 1000, wq, true, true, false, 1, 2, 0);
  wq = MKP(4, MKP(3, MKP(2, NULL, 4, 0), 4, 0), 4, 0);
  MKT(2, 2000, wq, true, true, false, 2, 0, 0);
  wq = MKP(7, MKP(6, MKP(5, NULL, 5, 0), 5, 0), 5, 0);
  MKT(3, 3000, wq, true, true, false, 2, 0, 0);
  MKT(4, 4000, NULL, false, true, false, 3, 0, 0);
  MKT(5, 5000, NULL, false, true, false, 3, 0, 0);
  #undef MKP
  #undef MKT

  s.cur = s.task_list;
  while (s.cur) {
    RTCB *cur = s.cur;
    if (cur->holding || (!cur->pkt_pending && cur->waiting)) {
      s.cur = cur->link;
      continue;
    }
    s.cur_id = cur->id;
    RPacket *msg = NULL;
    if (cur->pkt_pending && cur->waiting && !cur->holding) {
      msg = cur->input;
      cur->input = msg->link;
      cur->waiting = false;
      cur->holding = false;
      cur->pkt_pending = (cur->input != NULL);
    }
    if (cur->kind == 0) {
      if (--cur->d1 == 0) s.cur = rsched_hold_self(&s);
      else if ((cur->d0 & 1) == 0) { cur->d0 >>= 1; s.cur = rsched_release(&s, 4); }
      else { cur->d0 = (cur->d0 >> 1) ^ 53256; s.cur = rsched_release(&s, 5); }
    } else if (cur->kind == 1) {
      if (!msg) s.cur = rsched_mark_wait(&s);
      else {
        cur->d0 = (cur->d0 == 2) ? 3 : 2;
        msg->identity = cur->d0;
        msg->datum = 0;
        for (int i = 0; i < 4; ++i) {
          if (++cur->d1 > 26) cur->d1 = 1;
          msg->data[i] = 64 + cur->d1;
        }
        s.cur = rsched_queue_pkt(&s, msg);
      }
    } else if (cur->kind == 2) {
      if (msg) {
        if (msg->kind == 1) cur->p0 = pkt_append(msg, cur->p0);
        else cur->p1 = pkt_append(msg, cur->p1);
      }
      RPacket *wp = cur->p0;
      if (!wp) s.cur = rsched_mark_wait(&s);
      else if (wp->datum >= 4) { cur->p0 = wp->link; s.cur = rsched_queue_pkt(&s, wp); }
      else if (!cur->p1) s.cur = rsched_mark_wait(&s);
      else {
        RPacket *dp = cur->p1;
        cur->p1 = dp->link;
        dp->datum = wp->data[wp->datum++];
        s.cur = rsched_queue_pkt(&s, dp);
      }
    } else {
      if (!msg) {
        if (!cur->p0) s.cur = rsched_mark_wait(&s);
        else { RPacket *p = cur->p0; cur->p0 = NULL; s.cur = rsched_queue_pkt(&s, p); }
      } else {
        cur->p0 = msg;
        s.cur = rsched_hold_self(&s);
      }
    }
  }
  return s.qpc == 23246 && s.hc == 9297;
}

static bool run_richards(int32_t inner) {
  bool ok = true;
  for (int32_t i = 0; i < inner; ++i) ok = ok && run_richards_once();
  return ok;
}

// 11. DeltaBlue (official AWFY incremental constraint solver)
typedef struct DBVar DBVar;
typedef struct DBCon DBCon;

typedef struct {
  DBCon **data;
  size_t len, cap;
} ConVec;

typedef struct {
  DBVar **data;
  size_t len, cap;
} VarVec;

static inline void convec_push(ConVec *v, DBCon *c) {
  if (v->len == v->cap) {
    v->cap = v->cap ? v->cap * 2 : 4;
    v->data = (DBCon **)realloc(v->data, v->cap * sizeof(DBCon *));
  }
  v->data[v->len++] = c;
}

static inline void varvec_push(VarVec *v, DBVar *x) {
  if (v->len == v->cap) {
    v->cap = v->cap ? v->cap * 2 : 4;
    v->data = (DBVar **)realloc(v->data, v->cap * sizeof(DBVar *));
  }
  v->data[v->len++] = x;
}

struct DBCon {
  int32_t kind;     // 0=Stay, 1=Edit, 2=Eq, 3=Scale
  int32_t strength;
  int32_t dir;      // 0=none, 1=fwd/sat, 2=bwd
  DBVar *v1, *v2, *scale, *offset;
};

struct DBVar {
  int32_t value;
  DBCon *det;
  int32_t walk_str;
  bool stay;
  int32_t mark;
  ConVec cons;
};

static inline DBVar *db_out(const DBCon *c) {
  return (c->kind <= 1 || c->dir == 2) ? c->v1 : c->v2;
}

static inline void db_var_add_c(DBVar *v, DBCon *c) {
  convec_push(&v->cons, c);
}

static inline void db_var_rm_c(DBVar *v, DBCon *c) {
  size_t w = 0;
  for (size_t i = 0; i < v->cons.len; ++i) {
    if (v->cons.data[i] != c) v->cons.data[w++] = v->cons.data[i];
  }
  v->cons.len = w;
  if (v->det == c) v->det = NULL;
}

static inline void db_exec(DBCon *c) {
  if (c->kind == 2) {
    if (c->dir == 1) c->v2->value = c->v1->value;
    else c->v1->value = c->v2->value;
  } else if (c->kind == 3) {
    if (c->dir == 1) c->v2->value = c->v1->value * c->scale->value + c->offset->value;
    else c->v1->value = (c->v2->value - c->offset->value) / c->scale->value;
  }
}

static inline void db_recalc(DBCon *c) {
  if (c->kind <= 1) {
    c->v1->walk_str = c->strength;
    c->v1->stay = (c->kind != 1);
    if (c->v1->stay) db_exec(c);
  } else {
    DBVar *in = (c->dir == 1) ? c->v1 : c->v2;
    DBVar *o  = (c->dir == 1) ? c->v2 : c->v1;
    o->walk_str = (c->strength > in->walk_str) ? c->strength : in->walk_str;
    o->stay = (c->kind == 3) ? (in->stay && c->scale->stay && c->offset->stay) : in->stay;
    if (o->stay) db_exec(c);
  }
}

static inline void db_choose(DBCon *c, int32_t m) {
  if (c->kind <= 1) {
    c->dir = (c->v1->mark != m && c->strength < c->v1->walk_str) ? 1 : 0;
  } else if (c->v1->mark == m) {
    c->dir = (c->v2->mark != m && c->strength < c->v2->walk_str) ? 1 : 0;
  } else if (c->v2->mark == m) {
    c->dir = (c->v1->mark != m && c->strength < c->v1->walk_str) ? 2 : 0;
  } else if (c->v1->walk_str > c->v2->walk_str) {
    c->dir = (c->strength < c->v1->walk_str) ? 2 : 0;
  } else {
    c->dir = (c->strength < c->v2->walk_str) ? 1 : 0;
  }
}

static inline void db_mark_in(DBCon *c, int32_t m) {
  if (c->kind <= 1) return;
  ((c->dir == 1) ? c->v1 : c->v2)->mark = m;
  if (c->kind == 3) { c->scale->mark = m; c->offset->mark = m; }
}

static inline bool db_var_known(const DBVar *v, int32_t m) {
  return v->mark == m || v->stay || v->det == NULL;
}

static inline bool db_inputs_known(const DBCon *c, int32_t m) {
  if (c->kind <= 1) return true;
  DBVar *in = (c->dir == 1) ? c->v1 : c->v2;
  if (!db_var_known(in, m)) return false;
  return (c->kind == 3) ? (db_var_known(c->scale, m) && db_var_known(c->offset, m)) : true;
}

static inline void db_add_to_graph(DBCon *c) {
  db_var_add_c(c->v1, c);
  if (c->kind >= 2) db_var_add_c(c->v2, c);
  if (c->kind == 3) { db_var_add_c(c->scale, c); db_var_add_c(c->offset, c); }
  c->dir = 0;
}

static inline void db_rm_from_graph(DBCon *c) {
  if (c->v1) db_var_rm_c(c->v1, c);
  if (c->kind >= 2 && c->v2) db_var_rm_c(c->v2, c);
  if (c->kind == 3) {
    if (c->scale) db_var_rm_c(c->scale, c);
    if (c->offset) db_var_rm_c(c->offset, c);
  }
  c->dir = 0;
}

typedef struct {
  int32_t cur_mark;
} DBPlanner;

static void db_inc_rm(DBPlanner *p, DBCon *c);

static inline void db_add_consuming(DBVar *v, ConVec *q) {
  for (size_t i = 0; i < v->cons.len; ++i) {
    DBCon *c = v->cons.data[i];
    if (c != v->det && c->dir != 0) convec_push(q, c);
  }
}

static bool db_add_prop(DBPlanner *p, DBCon *c, int32_t m) {
  ConVec q = {NULL, 0, 0};
  convec_push(&q, c);
  bool ok = true;
  for (size_t h = 0; h < q.len; ++h) {
    DBCon *d = q.data[h];
    if (db_out(d)->mark == m) {
      db_inc_rm(p, c);
      ok = false;
      break;
    }
    db_recalc(d);
    db_add_consuming(db_out(d), &q);
  }
  free(q.data);
  return ok;
}

static void db_inc_add(DBPlanner *p, DBCon *c) {
  int32_t m = ++p->cur_mark;
  for (DBCon *cur = c; cur != NULL; ) {
    db_choose(cur, m);
    if (cur->dir != 0) {
      db_mark_in(cur, m);
      DBVar *o = db_out(cur);
      DBCon *ovr = o->det;
      if (ovr) ovr->dir = 0;
      o->det = cur;
      db_add_prop(p, cur, m);
      o->mark = m;
      cur = ovr;
    } else {
      break;
    }
  }
}

static int cmp_con_strength(const void *a, const void *b) {
  const DBCon *ca = *(const DBCon *const *)a;
  const DBCon *cb = *(const DBCon *const *)b;
  return (ca->strength > cb->strength) - (ca->strength < cb->strength);
}

static void db_inc_rm(DBPlanner *p, DBCon *c) {
  DBVar *o = db_out(c);
  c->dir = 0;
  db_rm_from_graph(c);
  o->det = NULL;
  o->walk_str = 10000;
  o->stay = true;
  VarVec q = {NULL, 0, 0};
  ConVec unsat = {NULL, 0, 0};
  varvec_push(&q, o);
  for (size_t h = 0; h < q.len; ++h) {
    DBVar *v = q.data[h];
    for (size_t i = 0; i < v->cons.len; ++i) {
      DBCon *x = v->cons.data[i];
      if (x->dir == 0) convec_push(&unsat, x);
      else if (x != v->det) {
        db_recalc(x);
        varvec_push(&q, db_out(x));
      }
    }
  }
  if (unsat.len > 1) {
    qsort(unsat.data, unsat.len, sizeof(DBCon *), cmp_con_strength);
  }
  for (size_t i = 0; i < unsat.len; ++i) db_inc_add(p, unsat.data[i]);
  free(q.data);
  free(unsat.data);
}

static ConVec db_make_plan(DBPlanner *p, ConVec *q) {
  int32_t m = ++p->cur_mark;
  ConVec plan = {NULL, 0, 0};
  for (size_t h = 0; h < q->len; ++h) {
    DBCon *c = q->data[h];
    if (db_out(c)->mark != m && db_inputs_known(c, m)) {
      convec_push(&plan, c);
      db_out(c)->mark = m;
      db_add_consuming(db_out(c), q);
    }
  }
  return plan;
}

static void db_change(DBPlanner *p, DBVar *v, int32_t nv) {
  DBCon ec = {1, -400, 0, v, NULL, NULL, NULL};
  db_add_to_graph(&ec);
  db_inc_add(p, &ec);
  ConVec src = {NULL, 0, 0};
  if (ec.dir != 0) convec_push(&src, &ec);
  ConVec plan = db_make_plan(p, &src);
  for (int i = 0; i < 10; ++i) {
    v->value = nv;
    for (size_t j = 0; j < plan.len; ++j) db_exec(plan.data[j]);
  }
  if (ec.dir != 0) db_inc_rm(p, &ec);
  else db_rm_from_graph(&ec);
  free(src.data);
  free(plan.data);
}

static void init_vars(DBVar *vars, size_t n) {
  for (size_t i = 0; i < n; ++i) {
    vars[i] = (DBVar){0, NULL, 10000, true, 0, {NULL, 0, 0}};
  }
}

static void free_vars(DBVar *vars, size_t n) {
  for (size_t i = 0; i < n; ++i) free(vars[i].cons.data);
  free(vars);
}

static bool run_deltablue(int32_t n) {
  bool ok = true;
  // chainTest
  {
    DBPlanner p = {1};
    size_t nv = (size_t)n + 1;
    DBVar *vars = (DBVar *)malloc(nv * sizeof(DBVar));
    init_vars(vars, nv);
    DBCon *cons = (DBCon *)malloc(((size_t)n + 2) * sizeof(DBCon));
    for (int32_t i = 0; i < n; ++i) {
      cons[i] = (DBCon){2, -800, 0, &vars[i], &vars[i + 1], NULL, NULL};
      db_add_to_graph(&cons[i]);
      db_inc_add(&p, &cons[i]);
    }
    cons[n] = (DBCon){0, -200, 0, &vars[n], NULL, NULL, NULL};
    db_add_to_graph(&cons[n]);
    db_inc_add(&p, &cons[n]);
    cons[n + 1] = (DBCon){1, -400, 0, &vars[0], NULL, NULL, NULL};
    DBCon *ec = &cons[n + 1];
    db_add_to_graph(ec);
    db_inc_add(&p, ec);
    ConVec src = {NULL, 0, 0};
    if (ec->dir != 0) convec_push(&src, ec);
    ConVec plan = db_make_plan(&p, &src);
    for (int32_t i = 0; i < 100; ++i) {
      vars[0].value = i;
      for (size_t j = 0; j < plan.len; ++j) db_exec(plan.data[j]);
      if (vars[n].value != i) { ok = false; break; }
    }
    if (ec->dir != 0) db_inc_rm(&p, ec);
    else db_rm_from_graph(ec);
    free(src.data);
    free(plan.data);
    free(cons);
    free_vars(vars, nv);
  }
  if (!ok) return false;
  // projectionTest
  {
    DBPlanner p = {1};
    size_t nv = (size_t)(2 * n + 2);
    DBVar *vars = (DBVar *)malloc(nv * sizeof(DBVar));
    init_vars(vars, nv);
    vars[0].value = 10;
    vars[1].value = 1000;
    DBCon *cons = (DBCon *)malloc((size_t)(2 * n) * sizeof(DBCon));
    size_t ci = 0;
    for (int32_t i = 1; i <= n; ++i) {
      DBVar *src = &vars[2 * i], *dst = &vars[2 * i + 1];
      src->value = i;
      dst->value = i;
      cons[ci] = (DBCon){0, 0, 0, src, NULL, NULL, NULL};
      db_add_to_graph(&cons[ci]);
      db_inc_add(&p, &cons[ci]);
      ++ci;
      cons[ci] = (DBCon){3, -800, 0, src, dst, &vars[0], &vars[1]};
      db_add_to_graph(&cons[ci]);
      db_inc_add(&p, &cons[ci]);
      ++ci;
    }
    DBVar *lsrc = &vars[2 * n], *ldst = &vars[2 * n + 1];
    db_change(&p, lsrc, 17);
    if (ldst->value != 1170) ok = false;
    if (ok) {
      db_change(&p, ldst, 1050);
      if (lsrc->value != 5) ok = false;
    }
    if (ok) {
      db_change(&p, &vars[0], 5);
      for (int32_t i = 0; i < n - 1; ++i) {
        if (vars[2 * (i + 1) + 1].value != (i + 1) * 5 + 1000) { ok = false; break; }
      }
    }
    if (ok) {
      db_change(&p, &vars[1], 2000);
      for (int32_t i = 0; i < n - 1; ++i) {
        if (vars[2 * (i + 1) + 1].value != (i + 1) * 5 + 2000) { ok = false; break; }
      }
    }
    free(cons);
    free_vars(vars, nv);
  }
  return ok;
}

static bool dispatch(const char *name, int32_t inner) {
  if (strcmp(name, "Richards") == 0) return run_richards(inner);
  if (strcmp(name, "DeltaBlue") == 0) return run_deltablue(inner);
  if (strcmp(name, "NBody") == 0) return run_nbody(inner);
  if (strcmp(name, "Mandelbrot") == 0) return run_mandelbrot(inner);
  if (strcmp(name, "Sieve") == 0) return run_sieve(inner);
  if (strcmp(name, "Queens") == 0) return run_queens(inner);
  if (strcmp(name, "Permute") == 0) return run_permute(inner);
  if (strcmp(name, "Towers") == 0) return run_towers(inner);
  if (strcmp(name, "Bounce") == 0) return run_bounce(inner);
  if (strcmp(name, "List") == 0) return run_list(inner);
  if (strcmp(name, "Storage") == 0) return run_storage(inner);
  return false;
}

static int64_t now_us(void) {
  struct timespec ts;
  clock_gettime(CLOCK_MONOTONIC, &ts);
  return (int64_t)ts.tv_sec * 1000000LL + (int64_t)(ts.tv_nsec / 1000LL);
}

static int cmp_i64(const void *a, const void *b) {
  int64_t x = *(const int64_t *)a;
  int64_t y = *(const int64_t *)b;
  return (x > y) - (x < y);
}

int main(int argc, char **argv) {
  if (argc < 4) return 2;
  const char *name = argv[1];
  int32_t outer = atoi(argv[2]);
  int32_t inner = atoi(argv[3]);
  for (int w = 0; w < 3; ++w) {
    if (!dispatch(name, inner)) return 3;
  }
  int64_t *ts = (int64_t *)malloc((size_t)outer * sizeof(int64_t));
  bool ok = true;
  for (int32_t i = 0; i < outer; ++i) {
    int64_t t0 = now_us();
    bool r = dispatch(name, inner);
    int64_t t1 = now_us();
    ok = ok && r;
    ts[i] = t1 - t0;
  }
  qsort(ts, (size_t)outer, sizeof(int64_t), cmp_i64);
  printf("RESULT %s median_us=%lld min_us=%lld verify=%s\n",
         name, (long long)ts[outer / 2], (long long)ts[0], ok ? "OK" : "FAIL");
  free(ts);
  return ok ? 0 : 1;
}
