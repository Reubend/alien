/* Full two-pass AMBP v1 reconciler and transactional iOS host adapter. */
#include "am_ios_reconciler.h"
#include "am_ios_index.h"
#include "am_ambp_stream.h"

#if defined(__STDC_HOSTED__) && __STDC_HOSTED__ &&                         \
    (defined(__unix__) || defined(__APPLE__))
#include <pthread.h>
#define IOS_HAS_OWNER_THREAD 1
#endif

#if !defined(AM_HOST_ALLOC) && !defined(AM_NO_HOST_ALLOC) &&                   \
    defined(__STDC_HOSTED__)
#if __STDC_HOSTED__
#define AM_HOST_ALLOC 1
#endif
#endif
#ifdef AM_HOST_ALLOC
#include <stdlib.h>
#define ios_calloc(n, s) calloc((n), (s))
#define ios_realloc(p, s) realloc((p), (s))
#define ios_free(p) free((p))
#else
extern void *calloc(size_t, size_t);
extern void *realloc(void *, size_t);
extern void free(void *);
#define ios_calloc(n, s) calloc((n), (s))
#define ios_realloc(p, s) realloc((p), (s))
#define ios_free(p) free((p))
#endif

#define IOS_EVENT_SLOTS (AM_EV_KIND_MAX_UI + 1U)
#define IOS_NODE_EMPTY  ((uint8_t)AM_VIEW_KIND_COUNT_UI)

typedef struct {
  uint8_t *bytes;
  uint16_t len;
} IosString;

typedef enum {
  AM_ROLE_MAIN_ROOT = 1,
  AM_ROLE_CHILD = 2,
  AM_ROLE_PRES_ROOT = 3,
  AM_ROLE_DETACHED_NEW = 4
} IosNodeRole;

typedef struct {
  uint32_t node_id;
  uint8_t kind;
  uint8_t frame_role;
  uint32_t parent_id;
  uint32_t *children;
  uint32_t child_count, child_cap;
  uint32_t handlers[IOS_EVENT_SLOTS];
  uint32_t field_id;
  int32_t scroll_content_h;
  int32_t x, y, w, h;
  uint32_t committed_text_rev, local_text_rev;
  int64_t scroll_target_y_q4;
  uint32_t scroll_jump_seq, last_scroll_sample_seq;
  uint32_t last_create, last_frame;
  const uint8_t *text;
  uint16_t text_len;
  bool has_frame, owns_children, reparented, has_native_kind;
  bool saw_text, saw_text_rev, saw_list_window, saw_scroll_to, scroll_restore;
  AmIosListWindow list;
} ShadowNode;

typedef struct {
  uint32_t screen_id, root_id;
  uint8_t kind;
  IosString title;
} ShadowPresentation;

typedef struct {
  uint32_t list_id;
  int64_t logical_scroll_y_q4;
  uint32_t sent_scroll_gen, sent_sample_seq, sent_jump_seq;
} PendingScroll;

typedef struct {
  AmIosIndexEntry *entries;
  uint32_t cap, count;
} IosIndex;

/* The staging tree contains only touched IDs. A deleted entry masks its
 * committed counterpart; untouched IDs and child arrays are borrowed. */
typedef struct ShadowTree {
  const struct ShadowTree *base;
  ShadowNode *nodes;
  IosIndex ids, fields, lists;
  uint32_t count, cap, root_id;
  ShadowPresentation present[AM_IOS_MAX_PRESENT_DEPTH];
  uint8_t present_count;
  bool owns_present, oom;
} ShadowTree;

struct AmIosHost {
  AmApp *app;
  uint32_t profile;
  AMUIKitOps ops;
  void *ops_ctx;
  ShadowTree live, stage;
  uint32_t committed_view_epoch, committed_frame_seq;
  uint32_t measure_env_gen;
  int32_t display_scale_q4;
  int32_t w3_vp_w, w3_vp_h, w3_safe_top, w3_safe_bot, w3_safe_left, w3_safe_right, w3_kb_bot;
  bool w3_has_env;
  bool pending_w3_env;
  int32_t prev_scale_q4;
  int32_t pend_w3_w, pend_w3_h, pend_w3_st, pend_w3_sb, pend_w3_sl, pend_w3_sr, pend_w3_kb;
  /* §A.5.4 bounded 16-cap drop-newest deep-link FIFO. */
  struct {
    uint32_t code_epoch;
    uint16_t len;
    uint8_t  route[2049];
  } dl_fifo[16];
  uint32_t dl_head;
  uint32_t dl_count;
  uint64_t next_bind_incarnation;
  AmBpOp *decoded_ops;
  uint32_t decoded_ops_cap;
  PendingScroll *pending_scrolls;
  uint32_t pending_scroll_count, pending_scroll_cap;
  bool apply_in_progress, bulk_update_in_progress, full_reset_in_progress, deferred_destroy, needs_full_reset;
  /* Wave 13B: shared AMBS v2 + direct AMBP monotonic host gate (lazy 64 KiB buffer). */
  AmAmbsHostGate ambs_gate;
  uint8_t *ambs_buf;
  bool ambs_gate_active;
  /* Wave 14C: optional lazy variable-height LazyList (0 B in AM_SLAB_WIDGET). */
  AmVarList varlist;
  int32_t *varlist_heights;
  int64_t *varlist_bit;
  bool varlist_inited;
#if !defined(ALIEN_TOUCH_RELEASE) && !defined(ALIEN_TOUCH_AOT_ONLY)
  /* Dev-only AmDevTape (heap-owned, ~130 KiB, lazily allocated by
   * am_ios_host_tape_start, freed in destroy_now). tape_pending borrows the
   * raw AMEV buffer of the step_raw turn in flight so finish_turn records it
   * only once the turn has committed. */
  AmDevTape *dev_tape;
  bool dev_tape_recording;
  const uint8_t *tape_pending;
  size_t tape_pending_len;
#endif
#ifdef IOS_HAS_OWNER_THREAD
  pthread_t owner_thread;
#endif
};

static bool on_owner_thread(const AmIosHost *h) {
  if (h == NULL)
    return false;
#ifdef IOS_HAS_OWNER_THREAD
  return pthread_equal(h->owner_thread, pthread_self()) != 0;
#else
  return true;
#endif
}

static int owner_status(const AmIosHost *h) {
  return h == NULL ? AM_ERR_INVALID
                   : (on_owner_thread(h) ? AM_OK : AM_ERR_THREAD);
}

static uint32_t pending_slot(const AmIosHost *h, uint32_t list_id) {
  for (uint32_t i = 0; i < h->pending_scroll_count; ++i)
    if (h->pending_scrolls[i].list_id == list_id)
      return i;
  return UINT32_MAX;
}

static void pending_remove(AmIosHost *h, uint32_t slot) {
  h->pending_scrolls[slot] = h->pending_scrolls[--h->pending_scroll_count];
}

static PendingScroll *pending_get(AmIosHost *h, uint32_t list_id) {
  uint32_t slot = pending_slot(h, list_id);
  if (slot != UINT32_MAX)
    return &h->pending_scrolls[slot];
  PendingScroll *p;
  if (h->pending_scroll_count == h->pending_scroll_cap) {
    uint32_t cap = h->pending_scroll_cap == 0U ? 8U : h->pending_scroll_cap * 2U;
    if (cap < h->pending_scroll_cap)
      return NULL;
    p = (PendingScroll *)ios_realloc(h->pending_scrolls,
                                     (size_t)cap * sizeof(PendingScroll));
    if (p == NULL)
      return NULL;
    h->pending_scrolls = p;
    h->pending_scroll_cap = cap;
  }
  p = &h->pending_scrolls[h->pending_scroll_count++];
  am_memset(p, 0, sizeof(*p));
  p->list_id = list_id;
  return p;
}

static void retire_scroll_acks(AmIosHost *h, const AmPatchEnvelope *env) {
  for (uint32_t i = 0; i < env->committed_scroll_ack_count; ++i) {
    const AmScrollAckReceipt *ack = &env->committed_scroll_acks[i];
    uint32_t slot = pending_slot(h, ack->list_id);
    if (slot == UINT32_MAX)
      continue;
    const PendingScroll *p = &h->pending_scrolls[slot];
    if (p->sent_scroll_gen == ack->origin_scroll_gen &&
        p->sent_sample_seq == ack->sample_seq)
      pending_remove(h, slot);
  }
}

static void string_clear(IosString *s) {
  ios_free(s->bytes);
  s->bytes = NULL;
  s->len = 0;
}

static int string_set(IosString *s, const uint8_t *p, uint16_t len) {
  uint8_t *copy = NULL;
  if (len != 0U) {
    copy = (uint8_t *)ios_calloc(len, 1U);
    if (copy == NULL)
      return AM_ERR_OOM;
    am_memcpy(copy, p, len);
  }
  string_clear(s);
  s->bytes = copy;
  s->len = len;
  return AM_OK;
}

static uint32_t index_get(const IosIndex *m, uint32_t key) {
  return ios_index_get(m->entries, m->cap, key);
}

static bool index_reserve(IosIndex *m, uint64_t count) {
  if (count > UINT32_MAX / 2U)
    return false;
  if (count <= m->cap / 2U)
    return true;
  uint64_t cap = m->cap ? m->cap : 16U;
  while (cap / 2U < count)
    cap *= 2U;
  if (cap > UINT32_MAX || cap > SIZE_MAX / sizeof(*m->entries))
    return false;
  AmIosIndexEntry *p = ios_calloc((size_t)cap, sizeof(*p));
  if (!p)
    return false;
  for (uint32_t i = 0; i < m->cap; ++i)
    if (m->entries[i].key)
      ios_index_put(p, (uint32_t)cap, m->entries[i].key, m->entries[i].value);
  ios_free(m->entries);
  m->entries = p;
  m->cap = (uint32_t)cap;
  return true;
}

/* Callers reserve and establish absence before adding an entry. */
static void index_add(IosIndex *m, uint32_t key, uint32_t value) {
  ios_index_put(m->entries, m->cap, key, value);
  ++m->count;
}

static void index_remove(IosIndex *m, uint32_t key) {
  ios_index_erase(m->entries, m->cap, key);
  --m->count;
}

static void present_clear(ShadowTree *t) {
  if (t->owns_present)
    for (uint32_t i = 0; i < t->present_count; ++i)
      string_clear(&t->present[i].title);
  t->present_count = 0;
  t->owns_present = false;
}

static void tree_clear(ShadowTree *t) {
  for (uint32_t i = 0; i < t->count; ++i)
    if (t->nodes[i].owns_children)
      ios_free(t->nodes[i].children);
  present_clear(t);
  ios_free(t->nodes);
  ios_free(t->ids.entries);
  ios_free(t->fields.entries);
  ios_free(t->lists.entries);
  am_memset(t, 0, sizeof(*t));
}

static ShadowNode *node_local(ShadowTree *t, uint32_t id) {
  uint32_t slot = index_get(&t->ids, id);
  return slot ? &t->nodes[slot - 1U] : NULL;
}

static const ShadowNode *node_find_c(const ShadowTree *t, uint32_t id) {
  uint32_t slot = index_get(&t->ids, id);
  if (slot) {
    const ShadowNode *n = &t->nodes[slot - 1U];
    return n->kind == IOS_NODE_EMPTY ? NULL : n;
  }
  return t->base ? node_find_c(t->base, id) : NULL;
}

static bool tree_reserve(ShadowTree *t, uint64_t count) {
  if (count > UINT32_MAX)
    return false;
  if (!index_reserve(&t->ids, count))
    return false;
  if (count <= t->cap)
    return true;
  uint64_t cap = t->cap ? t->cap : 16U;
  while (cap < count)
    cap *= 2U;
  if (cap > UINT32_MAX || cap > SIZE_MAX / sizeof(*t->nodes))
    return false;
  ShadowNode *p = ios_realloc(t->nodes, (size_t)cap * sizeof(*p));
  if (!p)
    return false;
  t->nodes = p;
  t->cap = (uint32_t)cap;
  return true;
}

static ShadowNode *node_append(ShadowTree *t, uint32_t id) {
  if (!tree_reserve(t, (uint64_t)t->count + 1U)) {
    t->oom = true;
    return NULL;
  }
  index_add(&t->ids, id, ++t->count);
  return &t->nodes[t->count - 1U];
}

/* Copy scalars on first write; children remain borrowed until edited. */
static ShadowNode *node_stage(ShadowTree *t, uint32_t id) {
  ShadowNode *n = node_local(t, id);
  if (n)
    return n->kind == IOS_NODE_EMPTY ? NULL : n;
  const ShadowNode *old = t->base ? node_find_c(t->base, id) : NULL;
  if (!old || !(n = node_append(t, id)))
    return NULL;
  *n = *old;
  n->owns_children = false;
  n->saw_text = n->saw_text_rev = n->saw_list_window = n->saw_scroll_to = false;
  n->last_create = n->last_frame = 0;
  n->reparented = false;
  return n;
}

static int tree_create(ShadowTree *t, uint32_t id, uint8_t kind, uint32_t op) {
  /* A committed ID may not be recycled in the same frame. */
  if (t->base && node_find_c(t->base, id))
    return AM_ERR_INVALID;
  ShadowNode *n = node_local(t, id);
  if (n && n->kind != IOS_NODE_EMPTY)
    return AM_ERR_INVALID;
  if (!n && !(n = node_append(t, id)))
    return AM_ERR_OOM;
  am_memset(n, 0, sizeof(*n));
  n->node_id = id;
  n->kind = kind;
  n->frame_role = AM_ROLE_DETACHED_NEW;
  n->last_create = op;
  n->scroll_content_h = am_prop_i32_default(AM_PROP_SCROLL_CONTENT_H);
  return AM_OK;
}

/* Compact the vector and repair the moved slot's index. This is separate
 * from releasing a committed node: a delta tombstone owns no resources. */
static void tree_remove_slot(ShadowTree *t, ShadowNode *n) {
  index_remove(&t->ids, n->node_id);
  ShadowNode *last = &t->nodes[--t->count];
  if (n != last) {
    *n = *last;
    ios_index_put(t->ids.entries, t->ids.cap, n->node_id,
                  (uint32_t)(n - t->nodes) + 1U);
  }
}

static void tree_erase(ShadowTree *t, ShadowNode *n) {
  if (n->kind == AM_VIEW_TEXT_FIELD)
    index_remove(&t->fields, n->field_id);
  if (n->kind == AM_VIEW_LAZY_LIST)
    index_remove(&t->lists, n->list.list_id);
  ios_free(n->children);
  tree_remove_slot(t, n);
}

static void stage_discard(ShadowTree *t) {
  /* Dense stages are cheaper to clear in bulk; a small stage after a large
   * frame must not sweep the retained high-water capacity. */
  bool dense = t->count >= t->ids.cap / 4U;
  if (dense && t->count)
    am_memset(t->ids.entries, 0, (size_t)t->ids.cap * sizeof(*t->ids.entries));
  for (uint32_t i = 0; i < t->count; ++i) {
    ShadowNode *n = &t->nodes[i];
    if (!dense)
      index_remove(&t->ids, n->node_id);
    if (n->owns_children)
      ios_free(n->children);
    /* Validation may have installed only a prefix of the new identities. */
    if (n->kind == AM_VIEW_TEXT_FIELD && index_get(&t->fields, n->field_id) == n->node_id)
      index_remove(&t->fields, n->field_id);
    if (n->kind == AM_VIEW_LAZY_LIST && index_get(&t->lists, n->list.list_id) == n->node_id)
      index_remove(&t->lists, n->list.list_id);
  }
  t->count = t->ids.count = t->root_id = 0;
  t->base = NULL;
  t->oom = false;
  present_clear(t);
}

static bool is_present_root(const ShadowTree *t, uint32_t id) {
  for (uint32_t i = 0; i < t->present_count; ++i)
    if (t->present[i].root_id == id)
      return true;
  return false;
}

static int tree_destroy(ShadowTree *t, uint32_t id) {
  ShadowNode *n = node_stage(t, id);
  if (!n || n->parent_id || n->child_count || t->root_id == id ||
      is_present_root(t, id))
    return AM_ERR_INVALID;
  if (n->owns_children)
    ios_free(n->children);
  n->children = NULL;
  n->owns_children = false;
  n->kind = IOS_NODE_EMPTY;
  return AM_OK;
}

static bool ancestor(const ShadowTree *t, uint32_t a, uint32_t id) {
  for (uint32_t k = 0; id != 0U && k <= AM_MAX_TREE_DEPTH; ++k) {
    if (id == a)
      return true;
    const ShadowNode *n = node_find_c(t, id);
    if (n == NULL)
      return false;
    id = n->parent_id;
  }
  return id != 0U;
}
static uint32_t up_depth(const ShadowTree *t, uint32_t id) {
  uint32_t d = 0;
  while (id != 0U && d <= AM_MAX_TREE_DEPTH) {
    const ShadowNode *n = node_find_c(t, id);
    if (!n)
      break;
    id = n->parent_id;
    d++;
  }
  return d;
}
static uint32_t height(const ShadowTree *t, uint32_t id, uint32_t guard) {
  if (guard > AM_MAX_TREE_DEPTH)
    return AM_MAX_TREE_DEPTH + 1U;
  const ShadowNode *n = node_find_c(t, id);
  if (!n)
    return AM_MAX_TREE_DEPTH + 1U;
  uint32_t best = 0;
  for (uint32_t i = 0; i < n->child_count; ++i) {
    uint32_t h = height(t, n->children[i], guard + 1U);
    if (h > best)
      best = h;
  }
  return best + 1U;
}

/* Both writes may grow the stage vector. Acquire pointers only after both
 * entries are staged, so realloc cannot invalidate either pointer. */
static bool stage_pair(ShadowTree *t, uint32_t pid, uint32_t cid,
                       ShadowNode **p, ShadowNode **c) {
  if (!node_stage(t, pid) || !node_stage(t, cid))
    return false;
  *p = node_local(t, pid);
  *c = node_local(t, cid);
  return true;
}

static bool children_write(ShadowNode *n, uint32_t count) {
  uint32_t cap = n->child_cap;
  if (n->owns_children && count <= cap)
    return true;
  if (count > cap)
    cap = cap ? cap * 2U : 4U;
  uint32_t *p = ios_realloc(n->owns_children ? n->children : NULL,
                            (size_t)cap * sizeof(*p));
  if (!p)
    return false;
  if (!n->owns_children && n->child_count)
    am_memcpy(p, n->children, (size_t)n->child_count * sizeof(*p));
  n->children = p;
  n->child_cap = cap;
  n->owns_children = true;
  return true;
}

static int insert_child(ShadowTree *t, uint32_t pid, uint32_t cid,
                        uint32_t at) {
  ShadowNode *p, *c;
  if (!stage_pair(t, pid, cid, &p, &c))
    return AM_ERR_INVALID;
  if (!p || !c || c->parent_id != 0U || cid == t->root_id ||
      is_present_root(t, cid) ||
      (c->frame_role != AM_ROLE_CHILD &&
       c->frame_role != AM_ROLE_DETACHED_NEW) || at > p->child_count ||
      p->child_count >= AM_MAX_CHILDREN || ancestor(t, cid, pid))
    return AM_ERR_INVALID;
  if (up_depth(t, pid) + height(t, cid, 0) > AM_MAX_TREE_DEPTH)
    return AM_ERR_INVALID;
  if (!children_write(p, p->child_count + 1U))
    return AM_ERR_OOM;
  if (at < p->child_count)
    am_memmove(p->children + at + 1U, p->children + at,
               (size_t)(p->child_count - at) * sizeof(uint32_t));
  p->children[at] = cid;
  p->child_count++;
  c->parent_id = pid;
  c->reparented = true;
  c->frame_role = AM_ROLE_CHILD;
  return AM_OK;
}
static int remove_child(ShadowTree *t, uint32_t pid, uint32_t cid) {
  ShadowNode *p, *c;
  if (!stage_pair(t, pid, cid, &p, &c) || c->parent_id != pid)
    return AM_ERR_INVALID;
  uint32_t at = 0;
  while (at < p->child_count && p->children[at] != cid)
    at++;
  if (at == p->child_count)
    return AM_ERR_INVALID;
  if (!children_write(p, p->child_count))
    return AM_ERR_OOM;
  if (++at < p->child_count)
    am_memmove(p->children + at - 1U, p->children + at,
               (size_t)(p->child_count - at) * sizeof(uint32_t));
  p->child_count--;
  c->parent_id = 0;
  c->reparented = true;
  return AM_OK;
}
static int move_child(ShadowTree *t, uint32_t pid, uint32_t cid, uint32_t to) {
  ShadowNode *p = node_stage(t, pid);
  const ShadowNode *c = node_find_c(t, cid);
  if (!p || !c || c->parent_id != pid || to >= p->child_count)
    return AM_ERR_INVALID;
  uint32_t from = 0;
  while (from < p->child_count && p->children[from] != cid)
    from++;
  if (from == p->child_count)
    return AM_ERR_INVALID;
  if (from == to)
    return AM_OK;
  if (!children_write(p, p->child_count))
    return AM_ERR_OOM;
  uint32_t val = p->children[from];
  if (from < to)
    am_memmove(p->children + from, p->children + from + 1U,
               (size_t)(to - from) * sizeof(uint32_t));
  else if (from > to)
    am_memmove(p->children + to + 1U, p->children + to,
               (size_t)(from - to) * sizeof(uint32_t));
  p->children[to] = val;
  return AM_OK;
}

static int parse_present(ShadowTree *t, const AmBpOp *op) {
  if (op->a > AM_IOS_MAX_PRESENT_DEPTH)
    return AM_ERR_INVALID;
  present_clear(t);
  t->owns_present = true;
  const uint8_t *p = op->payload + 1U;
  for (uint32_t i = 0; i < op->a; ++i) {
    ShadowPresentation *e = &t->present[i];
    e->screen_id = am_rd_u32(p);
    e->root_id = am_rd_u32(p + 4);
    e->kind = p[8];
    uint16_t n = am_rd_u16(p + 9);
    ShadowNode *root = node_stage(t, e->root_id);
    if (!root ||
        (root->frame_role != AM_ROLE_PRES_ROOT &&
         root->frame_role != AM_ROLE_DETACHED_NEW))
      return AM_ERR_INVALID;
    root->frame_role = AM_ROLE_PRES_ROOT;
    e->title = (IosString){0};
    int rc = string_set(&e->title, p + 11, n);
    if (rc != AM_OK)
      return rc;
    t->present_count++;
    p += 11U + n;
  }
  return AM_OK;
}

/* Field and list identities are immutable per node. A new owner can reuse
 * an identity only if this delta removes the committed owner. */
static int validate_identity(ShadowTree *t, IosIndex *m, const IosIndex *base,
                             uint32_t key, uint32_t id) {
  if (!key)
    return AM_ERR_INVALID;
  uint32_t old = base ? index_get(base, key) : 0U;
  if (old == id)
    return AM_OK;
  if (index_get(m, key) || (old && node_find_c(t, old)))
    return AM_ERR_DUP_KEY;
  if (!index_reserve(m, (uint64_t)m->count + 1U))
    return AM_ERR_OOM;
  index_add(m, key, id);
  return AM_OK;
}

static int64_t projected_y(const ShadowNode *parent, int32_t y) {
  return parent && parent->kind == AM_VIEW_LAZY_LIST
             ? parent->list.window_origin_y_q4 - parent->list.logical_base_y_q4 + y
             : y;
}

/* Off-delta nodes were already validated. Every child-list edit stages the
 * parent, and SET_FRAME also stages any lazy parent whose rows it affects. */
static int validate_final(const AmIosHost *host, ShadowTree *t) {
  const ShadowNode *root = t->root_id ? node_find_c(t, t->root_id) : NULL;
  if (t->root_id && (!root || root->parent_id != 0U))
    return AM_ERR_INVALID;
  for (uint32_t i = 0; i < t->present_count; ++i) {
    const ShadowPresentation *e = &t->present[i];
    const ShadowNode *n = node_find_c(t, e->root_id);
    if (!n || n->parent_id != 0U || e->root_id == t->root_id)
      return AM_ERR_INVALID;
    for (uint32_t j = 0; j < i; ++j)
      if (t->present[j].root_id == e->root_id ||
          t->present[j].screen_id == e->screen_id)
        return AM_ERR_INVALID;
  }
  for (uint32_t i = 0; i < t->count; ++i) {
    ShadowNode *n = &t->nodes[i];
    if (n->kind == AM_VIEW_NATIVE && (n->child_count != 0U || !n->has_native_kind))
      return AM_ERR_INVALID;
    if (n->kind == AM_VIEW_TEXT_FIELD) {
      if (n->saw_text != n->saw_text_rev)
        return AM_ERR_INVALID;
      int rc = validate_identity(t, &t->fields, t->base ? &t->base->fields : NULL,
                                 n->field_id, n->node_id);
      if (rc != AM_OK)
        return rc;
    }
    if (n->kind == AM_VIEW_LAZY_LIST) {
      int rc = validate_identity(t, &t->lists, t->base ? &t->base->lists : NULL,
                                 n->list.list_id, n->node_id);
      if (rc != AM_OK)
        return rc;
      const ShadowNode *old = t->base ? node_find_c(t->base, n->node_id) : NULL;
      if (n->last_frame && !n->saw_list_window &&
          (!old || !old->has_frame || old->h != n->h))
        return AM_ERR_INVALID;
      if (n->list.total_items > AM_MAX_LAZY_TOTAL ||
          n->list.item_h_q4 < AM_LAZY_ITEM_H_MIN ||
          n->list.item_h_q4 > AM_LAZY_ITEM_H_MAX ||
          n->list.first_idx > n->list.end_idx ||
          n->list.end_idx > n->list.total_items ||
          n->list.end_idx - n->list.first_idx > AM_MAX_LAZY_ROWS)
        return AM_ERR_INVALID;
      int64_t expect_content = (int64_t)n->list.total_items * n->list.item_h_q4;
      int64_t expect_origin = (int64_t)n->list.first_idx * n->list.item_h_q4;
      if (n->list.content_h_q4 != expect_content ||
          n->list.window_origin_y_q4 != expect_origin)
        return AM_ERR_INVALID;
      int64_t span =
          (int64_t)(n->list.end_idx - n->list.first_idx) * n->list.item_h_q4;
      if (span * host->display_scale_q4 > AM_WINDOW_SPAN_MAX_PX * INT64_C(256))
        return AM_ERR_INVALID;
      int64_t max_scroll = expect_content - n->h;
      if (max_scroll < 0)
        max_scroll = 0;
      if (n->list.restore_scroll_y_q4 < 0 ||
          n->list.restore_scroll_y_q4 > max_scroll)
        return AM_ERR_INVALID;
      if (!am_lazy_is_viewport_covered(
              n->list.restore_scroll_y_q4, expect_content, n->h,
              n->list.logical_base_y_q4,
              am_lazy_phys_surface_q4(host->display_scale_q4), expect_origin,
              span))
        return AM_ERR_INVALID;
      if (n->child_count != n->list.end_idx - n->list.first_idx)
        return AM_ERR_INVALID;
      for (uint32_t k = 0; k < n->child_count; ++k) {
        const ShadowNode *r = node_find_c(t, n->children[k]);
        if (!r || !r->has_frame ||
            r->y != (int32_t)((int64_t)k * n->list.item_h_q4) ||
            r->h != n->list.item_h_q4 ||
            projected_y(n, r->y) < AM_Q4_COORD_MIN ||
            projected_y(n, r->y) > AM_Q4_COORD_MAX)
          return AM_ERR_INVALID;
      }
      if (n->saw_scroll_to &&
          (!n->saw_list_window || n->list.jump_seq != n->scroll_jump_seq ||
           n->list.restore_scroll_y_q4 !=
               am_clamp_i64(n->scroll_target_y_q4, 0, max_scroll)))
        return AM_ERR_INVALID;
      n->scroll_target_y_q4 = am_clamp_i64(n->scroll_target_y_q4, 0, max_scroll);
    } else if (n->kind == AM_VIEW_SCROLL_VIEW) {
      int64_t ch = n->scroll_content_h;
      if (ch * host->display_scale_q4 > AM_PHYS_SCROLL_MAX_PX * INT64_C(256))
        return AM_ERR_OVERFLOW;
      int64_t max_scroll = ch > n->h ? ch - n->h : 0;
      n->scroll_target_y_q4 = am_clamp_i64(n->scroll_target_y_q4, 0, max_scroll);
    }
  }
  return AM_OK;
}

typedef struct {
  uint16_t flags;
  uint32_t epoch, seq, count, frame_run;
  uint64_t next_bind;
  bool may_have_lazy;
} PatchHeader;

static void write_shadow_frame(ShadowNode *n, const AmBpOp *op,
                               uint32_t number) {
  n->last_frame = number;
  n->x = op->x;
  n->y = op->y;
  n->w = op->w;
  n->h = op->h;
  n->has_frame = true;
}

/* An ordinary frame on an unstaged, retained node need not copy the whole
 * node. Journal the live slot while we have only frames and no lazy lists.
 * Before any non-frame op, fold the run into the overlay so later edits
 * still see earlier geometry (including if they introduce a lazy list). */
static int stage_frame(ShadowTree *cand, AmBpOp *op, PatchHeader *h, uint32_t i) {
  ShadowNode *n;
  if (cand->base && !h->may_have_lazy) {
    n = node_local(cand, op->node_id);
    if (!n) {
      uint32_t slot = index_get(&cand->base->ids, op->node_id);
      if (!slot)
        return AM_ERR_INVALID;
      if (cand->base->nodes[slot - 1U].kind != AM_VIEW_SCROLL_VIEW) {
        op->a = slot;
        if (h->frame_run == h->count)
          h->frame_run = i;
        return AM_OK;
      }
      n = node_stage(cand, op->node_id);
    }
  } else {
    n = node_stage(cand, op->node_id);
  }
  if (!n || n->kind == IOS_NODE_EMPTY)
    return AM_ERR_INVALID;
  write_shadow_frame(n, op, i + 1U);
  if (h->may_have_lazy) {
    const ShadowNode *parent = node_find_c(cand, n->parent_id);
    /* Row-only frame updates can invalidate otherwise untouched lists. */
    if (parent && parent->kind == AM_VIEW_LAZY_LIST)
      (void)node_stage(cand, parent->node_id);
  }
  return AM_OK;
}

static int flush_frame_run(ShadowTree *cand, const AmBpOp *ops,
                           uint32_t first, uint32_t end) {
  for (uint32_t j = first; j < end; ++j) {
    if (ops[j].a) {
      ShadowNode *n = node_stage(cand, ops[j].node_id);
      if (!n)
        return AM_ERR_OOM;
      write_shadow_frame(n, &ops[j], j + 1U);
    }
  }
  return AM_OK;
}

/* The parsed header bounds count before we reserve reusable replay storage. */
static bool reserve_decoded_ops(AmIosHost *host, uint32_t count) {
  if (count > AM_MAX_PATCH_OPS)
    return false;
  if (count <= host->decoded_ops_cap)
    return true;
  uint32_t cap = host->decoded_ops_cap ? host->decoded_ops_cap : 16U;
  while (cap < count) {
    if (cap > UINT32_MAX / 2U) {
      cap = count;
      break;
    }
    cap *= 2U;
  }
  if ((uint64_t)cap * sizeof(*host->decoded_ops) > SIZE_MAX)
    return false;
  AmBpOp *p = ios_realloc(host->decoded_ops, (size_t)cap * sizeof(*p));
  if (!p)
    return false;
  host->decoded_ops = p;
  host->decoded_ops_cap = cap;
  return true;
}

/* For text pairs, reuse the property's otherwise empty `a` field for the
 * 1-based stage slot. Slots survive growth and same-frame destroy/recreate. */
static int pass1(AmIosHost *host, const uint8_t *buf, size_t len,
                 PatchHeader *h, ShadowTree *cand) {
  int rc =
      am_ambp_parse_header(buf, len, &h->flags, &h->epoch, &h->seq, &h->count);
  if (rc != AM_OK)
    return rc;
  bool reset = (h->flags & AMBP_FLAG_FULL_RESET) != 0U;
  if (reset) {
    if (h->seq != 1U || (host->committed_view_epoch != 0U &&
                         h->epoch == host->committed_view_epoch))
      return AM_ERR_INVALID;
  } else if (host->needs_full_reset || h->epoch != host->committed_view_epoch ||
             h->seq != host->committed_frame_seq + 1U)
    return AM_ERR_INVALID;
  if (!reserve_decoded_ops(host, h->count))
    return AM_ERR_OOM;
  if (!reset) {
    cand->base = &host->live;
    cand->root_id = host->live.root_id;
    cand->present_count = host->live.present_count;
    am_memcpy(cand->present, host->live.present,
              (size_t)cand->present_count * sizeof(*cand->present));
  }
  h->frame_run = h->count;
  h->may_have_lazy = cand->base && cand->base->lists.count;
  uint64_t next_bind = host->next_bind_incarnation;
  size_t pos = AM_AMBP_HDR_SIZE;
  for (uint32_t i = 0; i < h->count && rc == AM_OK; ++i) {
    AmBpOp *decoded = &host->decoded_ops[i];
    rc = am_ambp_next_op_profile(host->profile, buf, len, &pos, decoded);
    if (rc != AM_OK)
      break;
    const AmBpOp op = *decoded;
    if (op.op != AM_BP_SET_FRAME && h->frame_run != h->count) {
      rc = flush_frame_run(cand, host->decoded_ops, h->frame_run, i);
      if (rc != AM_OK)
        break;
      h->frame_run = h->count;
    }
    ShadowNode *n;
    switch (op.op) {
    case AM_BP_CREATE:
      h->may_have_lazy |= op.a == AM_VIEW_LAZY_LIST;
      rc = tree_create(cand, op.node_id, (uint8_t)op.a, i + 1U);
      break;
    case AM_BP_SET_ROOT:
      if (op.node_id) {
        ShadowNode *root = node_stage(cand, op.node_id);
        if (!root || root->parent_id ||
            (root->frame_role != AM_ROLE_MAIN_ROOT &&
             root->frame_role != AM_ROLE_DETACHED_NEW)) {
          rc = AM_ERR_INVALID;
          break;
        }
        root->frame_role = AM_ROLE_MAIN_ROOT;
      }
      cand->root_id = op.node_id;
      break;
    case AM_BP_PRESENT_STACK:
      rc = op.a && !host->ops.present_stack ? AM_IOS_ERR_UNSUPPORTED
                                           : parse_present(cand, decoded);
      break;
    case AM_BP_REMOVE_CHILD:
      rc = remove_child(cand, op.a, op.b);
      break;
    case AM_BP_DESTROY:
      rc = tree_destroy(cand, op.node_id);
      break;
    case AM_BP_MOVE_CHILD:
      rc = move_child(cand, op.a, op.b, op.c);
      break;
    case AM_BP_INSERT_CHILD:
      rc = insert_child(cand, op.a, op.b, op.c);
      break;
    case AM_BP_SET_PROP_I32: {
      const ShadowNode *view = node_find_c(cand, op.node_id);
      if (!view) {
        rc = AM_ERR_INVALID;
        break;
      }
      if (view->kind == AM_VIEW_TEXT_FIELD &&
          (op.prop_id == AM_PROP_FIELD_ID || op.prop_id == AM_PROP_TEXT_REV)) {
        n = node_stage(cand, op.node_id);
        if (!n)
          break;
        if (op.prop_id == AM_PROP_FIELD_ID) {
          uint32_t field_id = (uint32_t)op.i32;
          if (!field_id || (n->field_id && n->field_id != field_id))
            rc = AM_ERR_INVALID;
          else
            n->field_id = field_id;
        } else {
          decoded->a = (uint32_t)(n - cand->nodes) + 1U;
          n->saw_text_rev = true;
          n->committed_text_rev = (uint32_t)op.i32;
        }
      } else if (view->kind == AM_VIEW_SCROLL_VIEW &&
                 op.prop_id == AM_PROP_SCROLL_CONTENT_H) {
        n = node_stage(cand, op.node_id);
        if (n)
          n->scroll_content_h = op.i32;
      }
      break;
    }
    case AM_BP_SET_PROP_STR: {
      const ShadowNode *view = node_find_c(cand, op.node_id);
      if (!view) {
        rc = AM_ERR_INVALID;
        break;
      }
      /* UTF-8 is validated by the decoder. Only a text field's final pair
       * needs staging, and the bytes are borrowed until Pass 2 completes. */
      if (op.prop_id == AM_PROP_TEXT && view->kind == AM_VIEW_TEXT_FIELD) {
        n = node_stage(cand, op.node_id);
        if (n) {
          decoded->a = (uint32_t)(n - cand->nodes) + 1U;
          n->saw_text = true;
          n->text = op.str;
          n->text_len = (uint16_t)op.str_len;
        }
      } else if (op.prop_id == AM_PROP_NATIVE_KIND) {
        if (view->kind != AM_VIEW_NATIVE ||
            !am_ascii_id_valid(op.str, op.str_len, AM_NATIVE_KIND_MAX_BYTES)) {
          rc = AM_ERR_INVALID;
          break;
        }
        n = node_stage(cand, op.node_id);
        if (n)
          n->has_native_kind = true;
      } else if (op.prop_id == AM_PROP_NATIVE_CONFIG) {
        if (view->kind != AM_VIEW_NATIVE || op.str_len > AM_NATIVE_CONFIG_MAX_BYTES ||
            am_bytes_have_nul(op.str, op.str_len)) {
          rc = AM_ERR_INVALID;
          break;
        }
      }
      break;
    }
    case AM_BP_UNSET_PROP: {
      const ShadowNode *view = node_find_c(cand, op.node_id);
      if (!view ||
          (view->kind == AM_VIEW_NATIVE && op.prop_id == AM_PROP_NATIVE_KIND) ||
          (view->kind == AM_VIEW_TEXT_FIELD &&
           (op.prop_id == AM_PROP_TEXT || op.prop_id == AM_PROP_TEXT_REV ||
            op.prop_id == AM_PROP_FIELD_ID))) {
        rc = AM_ERR_INVALID;
        break;
      }
      if (view->kind == AM_VIEW_SCROLL_VIEW && op.prop_id == AM_PROP_SCROLL_CONTENT_H) {
        n = node_stage(cand, op.node_id);
        if (n)
          n->scroll_content_h = am_prop_i32_default(op.prop_id);
      }
      break;
    }
    case AM_BP_BIND_EVENT:
      n = node_stage(cand, op.node_id);
      if (!n || !am_profile_event_bindable(host->profile, n->kind, op.a)) {
        rc = AM_ERR_INVALID;
        break;
      }
      if (op.a != AM_EV_TAP && host->ops.bind_event == NULL) {
        rc = AM_IOS_ERR_UNSUPPORTED;
        break;
      }
      n->handlers[op.a] = op.b;
      if (op.a == AM_EV_SCROLL) {
        if (next_bind == UINT64_MAX) {
          rc = AM_ERR_EPOCH_EXHAUSTED;
          break;
        }
        n->list.bind_incarnation = ++next_bind;
        n->last_scroll_sample_seq = 0;
      }
      break;
    case AM_BP_SET_FRAME:
      rc = stage_frame(cand, decoded, h, i);
      break;
    case AM_BP_LIST_WINDOW: {
      n = node_stage(cand, op.node_id);
      if (!n || n->kind != AM_VIEW_LAZY_LIST || host->ops.list_window == NULL) {
        rc = n ? AM_IOS_ERR_UNSUPPORTED : AM_ERR_INVALID;
        break;
      }
      if (n->list.list_id && n->list.list_id != op.list_id) {
        rc = AM_ERR_INVALID;
        break;
      }
      /* The decoder already checked the geometry and exact origin/content
       * height before we use them to derive the logical base (R15 H-2). */
      bool provenance_reset =
          reset || n->list.list_id == 0U || n->list.scroll_gen != op.scroll_gen ||
          n->list.jump_seq != op.jump_seq;
      if (provenance_reset) {
        if (next_bind == UINT64_MAX) {
          rc = AM_ERR_EPOCH_EXHAUSTED;
          break;
        }
        n->list.bind_incarnation = ++next_bind;
        n->last_scroll_sample_seq = 0;
      }
      n->list.list_id = op.list_id;
      n->list.total_items = op.total;
      n->list.first_idx = op.first;
      n->list.end_idx = op.end;
      n->list.item_h_q4 = op.item_h;
      n->list.content_h_q4 = op.content_h;
      n->list.window_origin_y_q4 = op.origin;
      n->list.restore_scroll_y_q4 = op.restore;
      n->list.scroll_gen = op.scroll_gen;
      n->list.jump_seq = op.jump_seq;
      n->list.logical_base_y_q4 = am_lazy_logical_base_q4(
          op.origin, (int64_t)(op.end - op.first) * op.item_h, op.content_h,
          host->display_scale_q4);
      n->saw_list_window = true;
      break;
    }
    case AM_BP_SCROLL_TO:
    case AM_BP_SCROLL_RESTORE:
      n = node_stage(cand, op.node_id);
      if (!n ||
          (n->kind != AM_VIEW_LAZY_LIST && n->kind != AM_VIEW_SCROLL_VIEW) ||
          host->ops.scroll_to == NULL) {
        rc = n ? AM_IOS_ERR_UNSUPPORTED : AM_ERR_INVALID;
        break;
      }
      if (op.op == AM_BP_SCROLL_RESTORE && !reset) {
        rc = AM_ERR_INVALID;
        break;
      }
      n->saw_scroll_to = true;
      n->scroll_restore = op.op == AM_BP_SCROLL_RESTORE;
      n->scroll_target_y_q4 = op.target;
      if (n->kind == AM_VIEW_SCROLL_VIEW && n->scroll_jump_seq != op.jump_seq) {
        if (next_bind == UINT64_MAX) {
          rc = AM_ERR_EPOCH_EXHAUSTED;
          break;
        }
        n->list.bind_incarnation = ++next_bind;
        n->last_scroll_sample_seq = 0;
      }
      n->scroll_jump_seq = op.jump_seq;
      break;
    default:
      rc = AM_ERR_INVALID;
      break;
    }
  }
  if (cand->oom)
    return AM_ERR_OOM;
  if (rc == AM_OK && pos != len)
    rc = AM_ERR_INVALID;
  h->next_bind = next_bind;
  return rc == AM_OK ? validate_final(host, cand) : rc;
}

static int callback_result(AmIosHost *h, int rc) {
  if (h->deferred_destroy || rc != AM_OK)
    return AM_IOS_ERR_HOST_APPLY;
  return AM_OK;
}

static int project_frame(AmIosHost *host, const ShadowNode *n,
                         const ShadowNode *parent) {
  return callback_result(host, host->ops.set_frame(
      host->ops_ctx, n->node_id, n->x, (int32_t)projected_y(parent, n->y), n->w, n->h));
}

/* Project only surviving incarnations. A window always precedes the scroll
 * it supplies the physical base for, even when the wire ops were reordered. */
static int pass2_deferred(AmIosHost *host, const ShadowTree *cand,
                          bool may_have_lazy) {
  int rc = AM_OK;
  for (uint32_t i = 0; i < cand->count && rc == AM_OK; ++i) {
    const ShadowNode *n = &cand->nodes[i];
    if (n->kind == IOS_NODE_EMPTY)
      continue;
    if (n->saw_text) {
      rc = callback_result(host, host->ops.set_prop_str(
          host->ops_ctx, n->node_id, AM_PROP_TEXT, n->text, n->text_len));
      if (rc == AM_OK)
        rc = callback_result(host, host->ops.set_prop_i32(
            host->ops_ctx, n->node_id, AM_PROP_TEXT_REV,
            am_u32_to_i32(n->committed_text_rev)));
    }
    if (rc == AM_OK && n->saw_list_window) {
      rc = callback_result(host, host->ops.list_window(host->ops_ctx, n->node_id, &n->list));
      for (uint32_t c = 0; c < n->child_count && rc == AM_OK; ++c)
        rc = project_frame(host, node_find_c(cand, n->children[c]), n);
    }
    if (rc == AM_OK && n->saw_scroll_to)
      rc = callback_result(host, host->ops.scroll_to(
          host->ops_ctx, n->node_id, n->scroll_target_y_q4, n->scroll_jump_seq,
          n->list.bind_incarnation, n->scroll_restore));
    if (rc != AM_OK || !may_have_lazy || !n->has_frame ||
        (!n->last_frame && !n->reparented))
      continue;
    const ShadowNode *parent = node_find_c(cand, n->parent_id);
    if (parent && parent->kind == AM_VIEW_LAZY_LIST) {
      if (!parent->saw_list_window)
        rc = project_frame(host, n, parent);
    } else if (!n->last_frame && cand->base) {
      /* A retained view leaving a lazy list has an old projected y. */
      const ShadowNode *old = node_find_c(cand->base, n->node_id);
      const ShadowNode *old_parent = old ? node_find_c(cand->base, old->parent_id) : NULL;
      if (old_parent && old_parent->kind == AM_VIEW_LAZY_LIST)
        rc = project_frame(host, n, NULL);
    }
  }
  return rc;
}

/* Replay only after Pass 1 validated the full buffer. String slices borrow
 * the caller's patch bytes until this synchronous replay completes. */
static int pass2(AmIosHost *host, const PatchHeader *h, const ShadowTree *cand) {
  int rc = AM_OK;
  bool prev_full_reset = host->full_reset_in_progress;
  if ((h->flags & AMBP_FLAG_FULL_RESET) != 0U) {
    host->full_reset_in_progress = true;
    rc = callback_result(host, host->ops.reset_all(host->ops_ctx));
    if (rc != AM_OK) {
      host->full_reset_in_progress = prev_full_reset;
      return rc;
    }
  }
  for (uint32_t i = 0; i < h->count && rc == AM_OK; ++i) {
    const AmBpOp op = host->decoded_ops[i];
    switch (op.op) {
    case AM_BP_CREATE:
      rc = host->ops.create_view(host->ops_ctx, op.node_id, (AmViewKind)op.a);
      break;
    case AM_BP_SET_ROOT:
      rc = host->ops.set_root(host->ops_ctx, op.node_id);
      break;
    case AM_BP_PRESENT_STACK:
      /* UIKit presentation is a commit-boundary operation. The roots must
       * first receive all children, props, frames, and list windows. */
      break;
    case AM_BP_REMOVE_CHILD:
      rc = host->ops.remove_child(host->ops_ctx, op.a, op.b);
      break;
    case AM_BP_DESTROY:
      rc = host->ops.destroy_view(host->ops_ctx, op.node_id);
      break;
    case AM_BP_MOVE_CHILD:
      rc = host->ops.move_child(host->ops_ctx, op.a, op.b, op.c);
      break;
    case AM_BP_INSERT_CHILD:
      rc = host->ops.insert_child(host->ops_ctx, op.a, op.b, op.c);
      break;
    case AM_BP_SET_PROP_I32:
    case AM_BP_SET_PROP_STR: {
      if (op.a) {
        const ShadowNode *n = &cand->nodes[op.a - 1U];
        if (n->kind == AM_VIEW_TEXT_FIELD && i + 1U > n->last_create)
          break; /* Defer only the surviving incarnation's text pair. */
      }
      rc = op.op == AM_BP_SET_PROP_I32
               ? host->ops.set_prop_i32(host->ops_ctx, op.node_id, op.prop_id, op.i32)
               : host->ops.set_prop_str(host->ops_ctx, op.node_id, op.prop_id,
                                        op.str, (uint16_t)op.str_len);
      break;
    }
    case AM_BP_UNSET_PROP:
      rc = host->ops.unset_prop(host->ops_ctx, op.node_id, op.prop_id);
      break;
    case AM_BP_BIND_EVENT: {
      const ShadowNode *n = op.a == AM_EV_SCROLL ? node_find_c(cand, op.node_id) : NULL;
      if (n && i + 1U < n->last_create)
        n = NULL;
      uint32_t gen =
          n && n->kind == AM_VIEW_LAZY_LIST ? n->list.scroll_gen : 0U;
      if (host->ops.bind_event)
        rc = host->ops.bind_event(
            host->ops_ctx, op.node_id, (uint8_t)op.a, op.b, h->epoch,
            n ? n->list.bind_incarnation : 0U, gen,
            n && n->kind == AM_VIEW_LAZY_LIST ? n->list.jump_seq
                                               : (n ? n->scroll_jump_seq : 0U));
      else
        rc = host->ops.bind_tap(host->ops_ctx, op.node_id, op.b, h->epoch);
      break;
    }
    case AM_BP_SET_FRAME:
      rc = host->ops.set_frame(host->ops_ctx, op.node_id, op.x, op.y, op.w,
                               op.h);
      break;
    case AM_BP_LIST_WINDOW:
    case AM_BP_SCROLL_TO:
    case AM_BP_SCROLL_RESTORE:
      break; /* Deferred until all surviving views and their frames exist. */
    default:
      rc = AM_ERR_INVALID;
      break;
    }
    rc = callback_result(host, rc);
  }
  if (rc == AM_OK)
    rc = pass2_deferred(host, cand, h->may_have_lazy);
  if (rc == AM_OK && cand->owns_present) {
    AmIosPresentation entries[AM_IOS_MAX_PRESENT_DEPTH];
    for (uint32_t i = 0; i < cand->present_count; ++i) {
      entries[i].screen_id = cand->present[i].screen_id;
      entries[i].root_node_id = cand->present[i].root_id;
      entries[i].pres_kind = cand->present[i].kind;
      entries[i].title_utf8 = cand->present[i].title.bytes;
      entries[i].title_len = cand->present[i].title.len;
    }
    rc = host->ops.present_stack
             ? host->ops.present_stack(host->ops_ctx, entries,
                                       cand->present_count, h->epoch)
             : (cand->present_count == 0U ? AM_OK : AM_IOS_ERR_UNSUPPORTED);
    rc = callback_result(host, rc);
  }
  host->full_reset_in_progress = prev_full_reset;
  return rc == AM_OK ? AM_OK : AM_IOS_ERR_HOST_APPLY;
}

static int measure_once(AmIosHost *host, const AmMeasureEnvelope *m,
                        AmPatchEnvelope *patch, AmMeasureEnvelope *next) {
  if (!host->ops.measure_text || !m->ammq_bytes ||
      m->ammq_len < AM_AMMQ_HDR_SIZE)
    return AM_IOS_ERR_UNSUPPORTED;
  const uint8_t *q = m->ammq_bytes;
  uint32_t count = am_rd_u32(q + 20);
  size_t qp = AM_AMMQ_HDR_SIZE;
  if (am_rd_u32(q) != AM_MAGIC_AMMQ || am_rd_u16(q + 4) != AM_PROTO_VERSION ||
      am_rd_u64(q + 8) != m->pending_token ||
      am_rd_u32(q + 16) != host->measure_env_gen ||
      count > AM_MAX_MEASURE_BATCH)
    return AM_ERR_MEASURE_ENV;
  size_t bytes = AM_AMMR_HDR_SIZE + (size_t)count * 12U;
  uint8_t *r = (uint8_t *)ios_calloc(bytes, 1U);
  if (!r)
    return AM_ERR_OOM;
  am_ammr_write_header(r, bytes, am_rd_u16(q + 6), m->pending_token,
                       host->measure_env_gen, count);
  int rc = AM_OK;
  for (uint32_t i = 0; i < count && rc == AM_OK; ++i) {
    if (m->ammq_len - qp < 20U) {
      rc = AM_ERR_INVALID;
      break;
    }
    uint16_t sl = am_rd_u16(q + qp + 18);
    if (m->ammq_len - qp - 20U < sl) {
      rc = AM_ERR_INVALID;
      break;
    }
    int32_t w = 0, hh = 0;
    rc = host->ops.measure_text(host->ops_ctx, am_rd_u16(q + qp + 4),
                                am_rd_u16(q + qp + 6), am_rd_i32(q + qp + 8),
                                am_rd_i32(q + qp + 12), am_rd_u16(q + qp + 16),
                                q + qp + 20, sl, &w, &hh);
    /* measure_text asked to destroy the host: stop measuring and never feed
     * this round to the core; finish_turn aborts the turn and frees the host
     * once the turn has unwound (Neon HIGH-2). */
    if (host->deferred_destroy) {
      rc = AM_IOS_ERR_HOST_APPLY;
      break;
    }
    if (rc == AM_OK &&
        (w < 0 || hh < 0 || w > AM_Q4_COORD_MAX || hh > AM_Q4_COORD_MAX))
      rc = AM_ERR_INVALID;
    uint8_t *d = r + AM_AMMR_HDR_SIZE + (size_t)i * 12U;
    am_wr_u32(d, am_rd_u32(q + qp));
    am_wr_i32(d + 4, w);
    am_wr_i32(d + 8, hh);
    qp += 20U + sl;
  }
  if (rc == AM_OK && qp != m->ammq_len)
    rc = AM_ERR_INVALID;
  if (rc == AM_OK && am_rd_u32(q + 16) != host->measure_env_gen)
    rc = AM_ERR_STALE;
  if (rc == AM_OK)
    rc = am_app_provide_measures(host->app, m->pending_token, r, bytes, patch,
                                 next);
  ios_free(r);
  return rc;
}

static void destroy_now(AmIosHost *h) {
  if (!h)
    return;
  tree_clear(&h->stage);
  tree_clear(&h->live);
  ios_free(h->pending_scrolls);
  ios_free(h->decoded_ops);
  ios_free(h->ambs_buf);
  ios_free(h->varlist_heights);
  ios_free(h->varlist_bit);
  h->varlist_heights = NULL;
  h->varlist_bit = NULL;
  h->varlist_inited = false;
#if !defined(ALIEN_TOUCH_RELEASE) && !defined(ALIEN_TOUCH_AOT_ONLY)
  ios_free(h->dev_tape);
#endif
  if (h->app)
    am_app_destroy(h->app);
  ios_free(h);
}
static bool ops_ok(const AMUIKitOps *o) {
  return o && o->reset_all && o->create_view && o->destroy_view &&
         o->set_root && o->insert_child && o->remove_child && o->move_child &&
         o->set_frame && o->set_prop_i32 && o->set_prop_str && o->unset_prop &&
         o->bind_tap;
}

AmIosHost *am_ios_host_create(uint32_t mask, const AMUIKitOps *ops, void *ctx) {
  return am_ios_host_create_with_config_profile(AM_PROFILE_LEGACY_V1, mask, ops, ctx, &AM_SLAB_MAX);
}

AmIosHost *am_ios_host_create_with_config(uint32_t mask, const AMUIKitOps *ops,
                                           void *ctx, const AmSlabConfig *cfg) {
  return am_ios_host_create_with_config_profile(AM_PROFILE_LEGACY_V1, mask, ops, ctx, cfg);
}

AmIosHost *am_ios_host_create_with_config_profile(uint32_t profile, uint32_t mask,
                                                   const AMUIKitOps *ops, void *ctx,
                                                   const AmSlabConfig *cfg) {
  if (!am_profile_valid(profile) || !ops_ok(ops) || !am_slab_config_valid(cfg))
    return NULL;
  AmIosHost *h = (AmIosHost *)ios_calloc(1, sizeof(*h));
  if (!h)
    return NULL;
  h->app = am_app_create_with_config_profile(profile, mask, cfg);
  if (!h->app) {
    ios_free(h);
    return NULL;
  }
  h->profile = profile;
  h->ops = *ops;
  h->ops_ctx = ctx;
#ifdef IOS_HAS_OWNER_THREAD
  h->owner_thread = pthread_self();
#endif
  h->measure_env_gen = 1;
  h->display_scale_q4 = AM_SCALE_Q4_MIN;
  return h;
}

uint32_t am_ios_host_profile(const AmIosHost *h) {
  return on_owner_thread(h) ? h->profile : 0U;
}
void am_ios_host_destroy(AmIosHost *h) {
  if (!h || !on_owner_thread(h))
    return;
  if (h->apply_in_progress) {
    h->deferred_destroy = true;
    return;
  }
  destroy_now(h);
}
#ifndef ALIEN_TOUCH_AOT_ONLY
int am_ios_host_load_bytecode(AmIosHost *h, const uint8_t *b, size_t n) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app || !b || !n)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  return am_app_load_bytecode(h->app, b, n);
}
#endif
int am_ios_host_register_aot(AmIosHost *h, const AmAotVTable *v) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app || !v)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  return am_app_register_aot(h->app, v);
}

static void node_publish(ShadowNode *n) {
  if (n->frame_role == AM_ROLE_DETACHED_NEW)
    n->frame_role = AM_ROLE_CHILD;
  n->owns_children = true;
  n->saw_list_window = false;
  n->text = NULL;
}

/* Reserve before invoking native callbacks. Publication is allocation-free
 * and leaves the committed tree readable throughout Pass 2. */
static bool stage_reserve_publish(ShadowTree *live, const ShadowTree *stage) {
  uint64_t count = live->count;
  for (uint32_t i = 0; i < stage->count; ++i) {
    const ShadowNode *n = &stage->nodes[i];
    if (n->kind == IOS_NODE_EMPTY)
      count -= node_find_c(live, n->node_id) != NULL;
    else
      count += n->last_create != 0U;
  }
  return tree_reserve(live, count) &&
         index_reserve(&live->fields, (uint64_t)live->fields.count + stage->fields.count) &&
         index_reserve(&live->lists, (uint64_t)live->lists.count + stage->lists.count);
}

static void stage_publish(ShadowTree *live, ShadowTree *stage) {
  if (!stage->base) {
    for (uint32_t i = 0; i < stage->count;) {
      if (stage->nodes[i].kind == IOS_NODE_EMPTY)
        tree_remove_slot(stage, &stage->nodes[i]);
      else
        node_publish(&stage->nodes[i++]);
    }
    ShadowTree old = *live;
    *live = *stage;
    *stage = old;
  } else {
    for (uint32_t i = 0; i < stage->count; ++i) {
      ShadowNode *n = &stage->nodes[i];
      if (n->kind == IOS_NODE_EMPTY) {
        ShadowNode *old = node_local(live, n->node_id);
        if (old)
          tree_erase(live, old);
      }
    }
    for (uint32_t i = 0; i < stage->count; ++i) {
      ShadowNode *n = &stage->nodes[i];
      if (n->kind == IOS_NODE_EMPTY)
        continue;
      ShadowNode *dst;
      if (n->last_create) {
        index_add(&live->ids, n->node_id, ++live->count);
        dst = &live->nodes[live->count - 1U];
        if (n->kind == AM_VIEW_TEXT_FIELD)
          index_add(&live->fields, n->field_id, n->node_id);
        if (n->kind == AM_VIEW_LAZY_LIST)
          index_add(&live->lists, n->list.list_id, n->node_id);
      } else {
        dst = node_local(live, n->node_id);
        if (n->owns_children)
          ios_free(dst->children);
      }
      *dst = *n;
      node_publish(dst);
      n->owns_children = false;
    }
    live->root_id = stage->root_id;
    if (stage->owns_present) {
      present_clear(live);
      live->present_count = stage->present_count;
      am_memcpy(live->present, stage->present,
                (size_t)stage->present_count * sizeof(*stage->present));
      live->owns_present = true;
      stage->owns_present = false;
    }
  }
  stage_discard(stage);
}

/* Pass 1, Pass 2 and publication for one patch. The caller holds
 * apply_in_progress through core commit and any native reset. */
static int apply_patch_locked(AmIosHost *h, const AmPatchEnvelope *e,
                              bool *need_reset, bool commit_turn) {
  if (need_reset)
    *need_reset = false;
  if (!e || !e->patch_bytes)
    return AM_ERR_INVALID;
  if (e->measure_env_gen && e->measure_env_gen != h->measure_env_gen)
    return AM_ERR_STALE;
  PatchHeader ph;
  ShadowTree *cand = &h->stage;
  int rc = pass1(h, e->patch_bytes, e->patch_len, &ph, cand);
  if (rc == AM_OK && cand->base && !stage_reserve_publish(&h->live, cand))
    rc = AM_ERR_OOM;
  if (rc != AM_OK) {
    stage_discard(cand);
    return rc;
  }
  /* A failed native attempt may already have exposed these incarnations to
   * callbacks. Never hand them out again, even on a reset retry. */
  h->next_bind_incarnation = ph.next_bind;
  rc = pass2(h, &ph, cand);
  if (rc == AM_OK && e->measure_env_gen != 0U &&
      e->measure_env_gen != h->measure_env_gen)
    rc = AM_ERR_STALE;
  if (rc == AM_OK && commit_turn)
    rc = am_app_commit(h->app, e->pending_token);
  if (rc != AM_OK) {
    if (!h->deferred_destroy)
      (void)h->ops.reset_all(h->ops_ctx);
    stage_discard(cand);
    tree_clear(&h->live);
    h->needs_full_reset = true;
    if (need_reset)
      *need_reset = true;
  } else {
    /* A committed newer jump supersedes an unacked drag even when it was
     * delivered by LIST_WINDOW alone (e.g. reset). A rebase or remount with
     * unchanged jump provenance must leave the drag pending. */
    for (uint32_t i = 0; i < cand->count && h->pending_scroll_count; ++i) {
      const ShadowNode *n = &cand->nodes[i];
      if (n->kind != AM_VIEW_LAZY_LIST || !n->saw_list_window)
        continue;
      uint32_t slot = pending_slot(h, n->list.list_id);
      bool explicit_jump = n->saw_scroll_to && !n->scroll_restore;
      if (slot != UINT32_MAX &&
          (explicit_jump || n->list.jump_seq > h->pending_scrolls[slot].sent_jump_seq))
        pending_remove(h, slot);
    }
    /* The final journal run has no later edits that could stage or erase
     * these slots. Commit geometry before stage_publish can compact them. */
    for (uint32_t i = ph.frame_run; i < ph.count; ++i) {
      const AmBpOp *op = &h->decoded_ops[i];
      if (op->a)
        write_shadow_frame(&h->live.nodes[op->a - 1U], op, i + 1U);
    }
    stage_publish(&h->live, cand);
    h->committed_view_epoch = ph.epoch;
    h->committed_frame_seq = ph.seq;
    h->needs_full_reset = false;
  }
  return rc;
}

static int ensure_ambs_gate(AmIosHost *h, bool need_buf) {
  if (!h->ambs_gate_active) {
    int rc = am_ambs_gate_init(&h->ambs_gate, h->ambs_buf, h->ambs_buf ? 65536U : 0U);
    if (rc != AM_OK)
      return rc;
    h->ambs_gate_active = true;
  }
  if (need_buf && !h->ambs_buf) {
    h->ambs_buf = (uint8_t *)ios_calloc(1U, 65536U);
    if (!h->ambs_buf)
      return AM_ERR_OOM;
    h->ambs_gate.dst = h->ambs_buf;
    h->ambs_gate.dst_cap = 65536U;
    h->ambs_gate.reader.dst = h->ambs_buf;
    h->ambs_gate.reader.dst_cap = 65536U;
  }
  return AM_OK;
}

int am_ios_host_apply_patch_gated(AmIosHost *h, const AmPatchEnvelope *e,
                                  bool *need_reset) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (need_reset)
    *need_reset = false;
  if (!e || !e->patch_bytes)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  int grc = ensure_ambs_gate(h, false);
  if (grc != AM_OK)
    return grc;
  uint32_t epoch = 0U, seq = 0U;
  grc = am_ambs_gate_admit_direct(&h->ambs_gate, e->patch_bytes, e->patch_len, &epoch, &seq);
  if (grc != AM_OK)
    return grc;
  h->apply_in_progress = true;
  int rc = apply_patch_locked(h, e, need_reset, false);
  if (rc == AM_OK)
    rc = am_ambs_gate_commit_direct(&h->ambs_gate, epoch, seq);
  h->apply_in_progress = false;
  if (h->deferred_destroy)
    destroy_now(h);
  return rc;
}

int am_ios_host_apply_ambs_chunk(AmIosHost *h, const uint8_t *chunk, size_t len,
                                 bool *need_reset) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (need_reset)
    *need_reset = false;
  if (!chunk || len == 0U || len > 65536U + AM_AMBS_HDR_SIZE)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  int rc = ensure_ambs_gate(h, true);
  if (rc != AM_OK)
    return rc;
  const uint8_t *bp = NULL;
  uint32_t bp_len = 0U, epoch = 0U, seq = 0U;
  rc = am_ambs_gate_feed_chunk(&h->ambs_gate, chunk, (uint32_t)len, &bp, &bp_len, &epoch, &seq);
  if (rc != AM_OK)
    return rc; /* AM_STATUS_PATCH_PENDING (2) or fail-closed negative AmStatus */
  AmPatchEnvelope env;
  am_memset(&env, 0, sizeof(env));
  env.patch_bytes = bp;
  env.patch_len = bp_len;
  h->apply_in_progress = true;
  rc = apply_patch_locked(h, &env, need_reset, false);
  if (rc == AM_OK)
    rc = am_ambs_gate_commit_ambs(&h->ambs_gate, epoch, seq);
  else
    am_ambs_gate_abort_inflight(&h->ambs_gate);
  h->apply_in_progress = false;
  if (h->deferred_destroy)
    destroy_now(h);
  return rc;
}

int am_ios_host_varlist_init(AmIosHost *h, uint32_t count, int32_t default_h_q4) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (count == 0U || count > AM_VARLIST_MAX_ITEMS)
    return AM_ERR_INVALID;
  /* Allocate-before-free atomic re-init: prior valid list stays intact on OOM. */
  int32_t *nh = (int32_t *)ios_calloc((size_t)count, sizeof(int32_t));
  if (!nh)
    return AM_ERR_OOM;
  int64_t *nb = (int64_t *)ios_calloc((size_t)count + 1U, sizeof(int64_t));
  if (!nb) {
    ios_free(nh);
    return AM_ERR_OOM;
  }
  AmVarList next;
  am_memset(&next, 0, sizeof(next));
  int rc = am_varlist_init(&next, nh, nb, count, count, NULL, default_h_q4);
  if (rc != AM_OK) {
    ios_free(nh);
    ios_free(nb);
    return rc;
  }
  ios_free(h->varlist_heights);
  ios_free(h->varlist_bit);
  h->varlist_heights = nh;
  h->varlist_bit = nb;
  h->varlist = next;
  h->varlist_inited = true;
  return AM_OK;
}

int am_ios_host_varlist_set_height_anchored(AmIosHost *h, uint32_t idx, int32_t new_h_q4,
                                            uint32_t anchor_idx, int64_t old_scroll_q4,
                                            int64_t viewport_h_q4, int64_t *out_delta,
                                            int64_t *out_new_scroll) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->varlist_inited)
    return AM_ERR_INVALID;
  return am_varlist_set_height_anchored(&h->varlist, idx, new_h_q4, anchor_idx,
                                        old_scroll_q4, viewport_h_q4,
                                        out_delta, out_new_scroll);
}

int am_ios_host_varlist_window(const AmIosHost *h, int64_t scroll_y_q4, int64_t viewport_h_q4,
                               uint32_t overscan, AmVarListWindow *out) {
  if (!out)
    return AM_ERR_INVALID;
  *out = (AmVarListWindow){0};
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->varlist_inited)
    return AM_ERR_INVALID;
  return am_varlist_window_checked(&h->varlist, scroll_y_q4, viewport_h_q4, overscan, out);
}

int am_ios_host_sticky_header(const AmPrimSection *sections, size_t count, int64_t scroll_y_q4,
                              AmPrimPinned *out) {
  if (!out)
    return AM_ERR_INVALID;
  if (scroll_y_q4 < -AM_VARLIST_COORD_MAX || scroll_y_q4 > AM_VARLIST_COORD_MAX)
    return AM_ERR_INVALID;
  if (count == 0U)
    return 0;
  if (!sections || count > 4096U)
    return AM_ERR_INVALID;
  for (size_t i = 0U; i < count; ++i) {
    if (sections[i].top < -AM_VARLIST_COORD_MAX || sections[i].top > AM_VARLIST_COORD_MAX ||
        sections[i].height < 0 || sections[i].height > AM_PRIM_MAX_EXTENT_Q4 ||
        (i > 0U && sections[i].top < sections[i - 1U].top)) {
      return AM_ERR_INVALID;
    }
  }
  return am_prim_sticky_header(sections, count, scroll_y_q4, out) ? 1 : 0;
}

int am_ios_host_apply_patch(AmIosHost *h, const AmPatchEnvelope *e,
                            bool *need_reset) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (h->ambs_gate_active)
    return am_ios_host_apply_patch_gated(h, e, need_reset);
  if (need_reset)
    *need_reset = false;
  /* A patch applied from inside a host callback (a UIKit op or measure_text)
   * would replace the live tree under the turn that is running (Neon HIGH-2). */
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  h->apply_in_progress = true;
  int rc = apply_patch_locked(h, e, need_reset, false);
  h->apply_in_progress = false;
  if (h->deferred_destroy)
    destroy_now(h);
  return rc;
}

/* Measure rounds, patch apply and commit/abort of one staged turn; runs with
 * apply_in_progress held by finish_turn. */
static int finish_turn_locked(AmIosHost *h, int rc, AmPatchEnvelope *p,
                              AmMeasureEnvelope *m) {
  uint32_t rounds = 0;
  while (rc == AM_STATUS_MEASURE_PENDING) {
    if (++rounds > 16U) {
      am_app_abort(h->app, m->pending_token, AM_ABORT_VALIDATION);
      return AM_ERR_MEASURE_LIMIT;
    }
    uint64_t tok = m->pending_token;
    rc = measure_once(h, m, p, m);
    if (rc < 0) {
      am_app_abort(h->app, tok, AM_ABORT_VALIDATION);
      return rc;
    }
  }
  if (rc != AM_STATUS_PATCH_PENDING)
    return rc;
  /* Async quarantine is a core-only receipt at the current sequence, not a
   * new UI frame. Do not reject it or consume a frame number. */
  if (p->patch_len == AM_AMBP_HDR_SIZE && p->consumed_count) {
    PatchHeader ph;
    if (am_ambp_parse_header(p->patch_bytes, p->patch_len, &ph.flags, &ph.epoch,
                            &ph.seq, &ph.count) == AM_OK &&
        !ph.flags && !ph.count && ph.epoch == am_app_committed_view_epoch(h->app) &&
        ph.seq == am_app_committed_frame_seq(h->app))
      return am_app_commit(h->app, p->pending_token);
  }
  bool reset = false;
  int ar = apply_patch_locked(h, p, &reset, true);
  if (ar != AM_OK)
    am_app_abort(h->app, p->pending_token,
                 reset ? AM_ABORT_HOST_RESET : AM_ABORT_VALIDATION);
  else
    retire_scroll_acks(h, p);
  return ar;
}

/* Run the rest of a staged turn as ONE host callback window: every
 * measure_text and UIKit callback sees apply_in_progress, so a re-entrant
 * apply, step, reload or viewport call is refused with AM_ERR_BUSY and a
 * destroy is deferred until the turn has unwound (Neon HIGH-2). Callers must
 * not touch h after a turn during which it may have been destroyed. The
 * `bulk` flag publishes bulk_update_in_progress to UIKit callbacks (so
 * applyVisualProps skips animations during hot_reload) and is cleared
 * before any deferred destroy_now, so the Objective-C host never queries
 * the flag through a freed AmIosHost on the UAF path (w6 HIGH). On any
 * abort/error/EBUSY/destroy path the flag is guaranteed to reset to false
 * before this helper returns, so a subsequent event step is never
 * misdiagnosed as still-bulk. */
#if !defined(ALIEN_TOUCH_RELEASE) && !defined(ALIEN_TOUCH_AOT_ONLY)
/* Append the committed step_raw turn to the gesture tape. Only a step that
 * staged a turn (rc PATCH/MEASURE pending) which then committed counts: a
 * batch the core dropped as stale returns AM_OK without changing State. A
 * full tape stops recording so it never claims a trajectory it missed. */
static void tape_note_turn(AmIosHost *h, int rc, int out) {
  const uint8_t *b = h->tape_pending;
  size_t n = h->tape_pending_len;
  h->tape_pending = NULL;
  h->tape_pending_len = 0U;
  if (b == NULL || out != AM_OK || !h->dev_tape_recording || h->dev_tape == NULL ||
      (rc != AM_STATUS_PATCH_PENDING && rc != AM_STATUS_MEASURE_PENDING))
    return;
  if (am_dev_tape_record(h->dev_tape, b, n) != AM_OK)
    h->dev_tape_recording = false;
}
#endif

static int finish_turn(AmIosHost *h, int rc, AmPatchEnvelope *p,
                       AmMeasureEnvelope *m, const AmEvRec *origin, bool bulk) {
  h->apply_in_progress = true;
  if (bulk)
    h->bulk_update_in_progress = true;
  int out = finish_turn_locked(h, rc, p, m);
#if !defined(ALIEN_TOUCH_RELEASE) && !defined(ALIEN_TOUCH_AOT_ONLY)
  tape_note_turn(h, rc, out);
#endif
  /* Record successful local revisions before a callback's deferred destroy.
   * IDs are only stable within the epoch where the edit was accepted. */
  if (out == AM_OK && origin && origin->kind == AM_EV_TEXT_CHANGE &&
      h->committed_view_epoch == (uint32_t)origin->arg3) {
    ShadowNode *n = node_local(&h->live, origin->target_node_id);
    uint32_t rev = (uint32_t)origin->arg1;
    if (n && n->kind == AM_VIEW_TEXT_FIELD && rev > n->local_text_rev)
      n->local_text_rev = rev;
  }
  /* Commit or rollback staged Wave-3 viewport/scale env before deferred_destroy frees h. */
  if (h->pending_w3_env) {
    h->pending_w3_env = false;
    if (out == AM_OK) {
      h->w3_vp_w = h->pend_w3_w; h->w3_vp_h = h->pend_w3_h;
      h->w3_safe_top = h->pend_w3_st; h->w3_safe_bot = h->pend_w3_sb;
      h->w3_safe_left = h->pend_w3_sl; h->w3_safe_right = h->pend_w3_sr;
      h->w3_kb_bot = h->pend_w3_kb; h->w3_has_env = true;
    } else {
      h->display_scale_q4 = h->prev_scale_q4;
    }
  }
  h->apply_in_progress = false;
  /* Clear bulk_update_in_progress BEFORE destroy_now: writing to the flag
   * after the host is freed would be a use-after-free (w6 HIGH). */
  if (bulk)
    h->bulk_update_in_progress = false;
  if (h->deferred_destroy)
    destroy_now(h);
  return out;
}

static int step_raw(AmIosHost *h, const uint8_t *b, size_t n,
                    const AmEvRec *origin) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app || !b || n < AM_AMEV_HDR_SIZE || n > AM_EVENT_BUF_MAX_BYTES)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  AmPatchEnvelope p;
  AmMeasureEnvelope m;
  am_memset(&p, 0, sizeof(p));
  am_memset(&m, 0, sizeof(m));
#if !defined(ALIEN_TOUCH_RELEASE) && !defined(ALIEN_TOUCH_AOT_ONLY)
  if (h->dev_tape_recording) {
    h->tape_pending = b;
    h->tape_pending_len = n;
  }
#endif
  return finish_turn(h, am_app_step(h->app, b, n, &p, &m), &p, &m, origin,
                     false);
}

int am_ios_host_step_raw(AmIosHost *h, const uint8_t *b, size_t n) {
  return step_raw(h, b, n, NULL);
}

#if !defined(ALIEN_TOUCH_RELEASE) && !defined(ALIEN_TOUCH_AOT_ONLY)
int am_ios_host_hot_reload(AmIosHost *h, const uint8_t *b, size_t n,
                           const uint8_t *vp, size_t vn) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app || !b)
    return AM_ERR_INVALID;
  /* A reload issued from inside a host callback would start a nested turn
   * and apply a second patch over the one being applied (R15 M-4). */
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  AmPatchEnvelope p;
  AmMeasureEnvelope m;
  am_memset(&p, 0, sizeof(p));
  am_memset(&m, 0, sizeof(m));
  /* finish_turn flips bulk_update_in_progress across the whole callback
   * window and clears it before any destroy_now so a measure_text that
   * requests destroy does not leave the flag writable through a freed
   * AmIosHost (w6 HIGH UAF). */
  return finish_turn(h, am_app_hot_reload(h->app, b, n, vp, vn, &p, &m), &p,
                     &m, NULL, true);
}
int am_ios_host_hot_reload_diff(AmIosHost *h, const uint8_t *b, size_t n,
                                const uint8_t *vp, size_t vn) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app || !b)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  AmPatchEnvelope p;
  AmMeasureEnvelope m;
  am_memset(&p, 0, sizeof(p));
  am_memset(&m, 0, sizeof(m));
  return finish_turn(h, am_app_hot_reload_diff(h->app, b, n, vp, vn, &p, &m),
                     &p, &m, NULL, true);
}
int am_ios_host_hot_reload_authenticated(AmIosHost *h, AmReloadAuth *a,
                                         const uint8_t *r, size_t rn,
                                         const uint8_t *vp, size_t vn,
                                         uint8_t mac[32]) {
  /* The host MAC is an output on every path: never leave caller garbage in
   * it when the request is refused before reaching the core. */
  if (mac != NULL)
    am_memset(mac, 0, 32);
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app || !a || !r)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  AmPatchEnvelope p;
  AmMeasureEnvelope m;
  am_memset(&p, 0, sizeof(p));
  am_memset(&m, 0, sizeof(m));
  return finish_turn(
      h, am_app_hot_reload_authenticated(h->app, a, r, rn, vp, vn, &p, &m, mac),
      &p, &m, NULL, true);
}
int am_ios_host_hot_reload_live(AmIosHost *h, const uint8_t *b, size_t n,
                                uint32_t flags, AmLiveReloadReport *rep) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app || !b)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  AmPatchEnvelope p;
  AmMeasureEnvelope m;
  am_memset(&p, 0, sizeof(p));
  am_memset(&m, 0, sizeof(m));
  if (rep != NULL)
    am_memset(rep, 0, sizeof(*rep));
  return finish_turn(
      h, am_app_hot_reload_live(h->app, b, n, NULL, 0, flags, &p, &m, rep), &p,
      &m, NULL, true);
}

/* Dev-only AmDevTape: checkpoint the committed State, then record every
 * committed raw AMEV turn until stopped or the 64-turn tape is full. */
int am_ios_host_tape_start(AmIosHost *h) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  h->dev_tape_recording = false;
  if (h->dev_tape == NULL) {
    h->dev_tape = (AmDevTape *)ios_calloc(1, sizeof(AmDevTape));
    if (h->dev_tape == NULL)
      return AM_ERR_OOM;
  }
  am_dev_tape_init(h->dev_tape);
  int rc = am_dev_tape_checkpoint(h->dev_tape, h->app);
  if (rc != AM_OK) {
    am_dev_tape_init(h->dev_tape);
    return rc;
  }
  h->dev_tape_recording = true;
  return AM_OK;
}
int am_ios_host_tape_stop(AmIosHost *h) {
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  h->dev_tape_recording = false;
  return AM_OK;
}
uint32_t am_ios_host_tape_count(const AmIosHost *h) {
  if (!h || !on_owner_thread(h) || h->dev_tape == NULL)
    return 0U;
  return h->dev_tape->turn_count;
}
bool am_ios_host_tape_recording(const AmIosHost *h) {
  return h && on_owner_thread(h) && h->dev_tape_recording;
}
int am_ios_host_tape_replay_reload(AmIosHost *h, const uint8_t *b, size_t n,
                                   uint32_t flags, AmTapeReplayReport *rep) {
  if (rep != NULL) {
    am_memset(rep, 0, sizeof(*rep));
    rep->failed_turn_idx = -1;
  }
  int guard = owner_status(h);
  if (guard != AM_OK)
    return guard;
  if (!h->app || !b || !n)
    return AM_ERR_INVALID;
  if (h->apply_in_progress)
    return AM_ERR_BUSY;
  if (h->dev_tape == NULL || !h->dev_tape->has_ckpt)
    return AM_ERR_INVALID;
  AmPatchEnvelope p;
  AmMeasureEnvelope m;
  am_memset(&p, 0, sizeof(p));
  am_memset(&m, 0, sizeof(m));
  /* The replayed turns are already on the tape: finish_turn records only
   * step_raw turns, so a replay never re-appends its own history. */
  return finish_turn(h,
                     am_dev_tape_replay_reload(h->app, h->dev_tape, b, n, flags,
                                               &p, &m, rep),
                     &p, &m, NULL, true);
}
#endif

bool am_ios_host_is_bulk_update(const AmIosHost *h) {
  return h && on_owner_thread(h) && h->bulk_update_in_progress;
}

bool am_ios_host_is_full_reset(const AmIosHost *h) {
  return h && on_owner_thread(h) && h->full_reset_in_progress;
}

#include "am_ios_reconciler_events.h"
