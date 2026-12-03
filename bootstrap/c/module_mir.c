#include "tauraro_types.h"

TrStr _pl_root(HirExpr* e);
TrStr _pl_path(HirExpr* e);
bool _pl_overlap(TrStr a, TrStr b);
bool _is_mutating_call_on(HirExpr* val, TrStr source, TrMap* mm, TrStr bpath);
void lower_stmts(MirBuilder* b, HirBlock* hb);
void lower_defers(MirBuilder* b);
bool set_contains(List_TrStr* v, TrStr s);
bool set_add(List_TrStr* v, TrStr s);
void collect_uses(HirExpr* e, List_TrStr* out);
void collect_raw_borrows(HirExpr* e, LiveSet* out);
void add_exposed(HirExpr* e, List_TrStr* gen, List_TrStr* kill);
void block_use_def(MirBlock* blk, List_TrStr* gen, List_TrStr* kill);
void block_succs(MirBlock* blk, List_i64* out);
void collect_moves(HirExpr* e, List_TrStr* out);
bool is_free_fn(TrStr n);
TrStr free_target(HirExpr* arg);
void collect_frees(HirExpr* e, List_TrStr* out);
void block_gen_own(MirBlock* blk, List_TrStr* out);
void block_moves(MirBlock* blk, List_TrStr* out);
void preds_of(MirFunction* mf, long long b, List_i64* out);
long long last_use_in_block(MirBlock* blk, TrStr name);
bool is_if_body(MirFunction* mf, HirBlock* hb);
DropSite* site_for(List_ptr* out, HirBlock* hb);
bool _pwrite_hits(List_ptr* pws, long long blk, long long idx, TrStr root, TrStr bpath);
List_bool* _reach_from(MirFunction* mf, long long start);
long long _decl_index(MirBlock* blk, TrStr name);
bool borrower_live_after(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo);
bool _borrow_live_at_creation(MirFunction* mf, List_ptr* live, BorrowEdge* a, BorrowEdge* c);
TrStr _b3_root_ident(HirExpr* e);
bool _b3_is_plain_ident(HirExpr* e);
bool _b3_nested_mut_call(HirExpr* e, TrStr pn, TrMap* mm);
void _b3_block(HirBlock* b, TrStr pn, TrMap* mm, List_TrStr* out);
void _b3_stmt(HirStmt* s, TrStr pn, TrMap* mm, List_TrStr* out);
bool _b3_pass_to_mut(HirExpr* e, TrStr pn, TrMap* sigs);
void _b3_stmt_pass(HirStmt* s, TrStr pn, TrMap* sigs, List_TrStr* out);
void _b3_block_pass(HirBlock* b, TrStr pn, TrMap* sigs, List_TrStr* out);
void _b3_aliases(HirBlock* b, List_TrStr* names);
void _b3_alias_mut(HirBlock* b, TrStr an, TrMap* mm, List_TrStr* out, TrStr pn);
TrStr set_str(List_TrStr* v);
TrStr term_str(MirTerm* t);
TrStr stmt_str(MirStmt* s);

__attribute__((malloc,returns_nonnull,hot)) MirProgram* MirProgram_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 320 "src/mir.tr"
    MirProgram* p = ((MirProgram*)_tr_obj_alloc(sizeof(MirProgram)));
#line 321 "src/mir.tr"
    { void* _cfn_t1481 = (void*)((void*)List_ptr_new()); void* _cfo_t1481 = (void*)(p->functions); p->functions = (List_ptr*)_cfn_t1481; _tr_ar_coll(_cfo_t1481, ({ static const _TrDropDesc _tdd_t1479 = {_TR_DK_OBJ, 0, _trdrop_MirFunction}; static const _TrDropDesc _tdd_t1480 = {_TR_DK_LIST_PTR, &_tdd_t1479, 0}; &_tdd_t1480; })); }
#line 322 "src/mir.tr"
    return p;
}

__attribute__((malloc,returns_nonnull,hot)) MirBuilder* MirBuilder_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 212 "src/mir.tr"
    MirBuilder* b = ((MirBuilder*)_tr_obj_alloc(sizeof(MirBuilder)));
#line 213 "src/mir.tr"
    { void* _cfn_t1484 = (void*)((void*)List_ptr_new()); void* _cfo_t1484 = (void*)(b->blocks); b->blocks = (List_ptr*)_cfn_t1484; _tr_ar_coll(_cfo_t1484, ({ static const _TrDropDesc _tdd_t1482 = {_TR_DK_OBJ, 0, _trdrop_MirBlock}; static const _TrDropDesc _tdd_t1483 = {_TR_DK_LIST_PTR, &_tdd_t1482, 0}; &_tdd_t1483; })); }
#line 214 "src/mir.tr"
    b->cur = (-1LL);
#line 215 "src/mir.tr"
    b->complete = true;
#line 216 "src/mir.tr"
    { void* _cfn_t1487 = (void*)((void*)List_ptr_new()); void* _cfo_t1487 = (void*)(b->if_bodies); b->if_bodies = (List_ptr*)_cfn_t1487; _tr_ar_coll(_cfo_t1487, ({ static const _TrDropDesc _tdd_t1485 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t1486 = {_TR_DK_LIST_PTR, &_tdd_t1485, 0}; &_tdd_t1486; })); }
#line 217 "src/mir.tr"
    b->in_unsafe = 0LL;
#line 218 "src/mir.tr"
    LiveSet* _cltmp_t1488 = LiveSet_init();
    _tr_obj_release(b->unsafe_pinned, _trdrop_LiveSet);
    b->unsafe_pinned = _cltmp_t1488;
#line 219 "src/mir.tr"
    { void* _cfn_t1490 = (void*)((void*)List_i64_new()); void* _cfo_t1490 = (void*)(b->loop_continue); b->loop_continue = (List_i64*)_cfn_t1490; _tr_ar_coll(_cfo_t1490, ({ static const _TrDropDesc _tdd_t1489 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1489; })); }
#line 220 "src/mir.tr"
    { void* _cfn_t1492 = (void*)((void*)List_i64_new()); void* _cfo_t1492 = (void*)(b->loop_break); b->loop_break = (List_i64*)_cfn_t1492; _tr_ar_coll(_cfo_t1492, ({ static const _TrDropDesc _tdd_t1491 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1491; })); }
#line 221 "src/mir.tr"
    { void* _cfn_t1495 = (void*)((void*)List_ptr_new()); void* _cfo_t1495 = (void*)(b->borrows); b->borrows = (List_ptr*)_cfn_t1495; _tr_ar_coll(_cfo_t1495, ({ static const _TrDropDesc _tdd_t1493 = {_TR_DK_OBJ, 0, _trdrop_BorrowEdge}; static const _TrDropDesc _tdd_t1494 = {_TR_DK_LIST_PTR, &_tdd_t1493, 0}; &_tdd_t1494; })); }
#line 222 "src/mir.tr"
    { void* _cfn_t1498 = (void*)((void*)List_ptr_new()); void* _cfo_t1498 = (void*)(b->pwrites); b->pwrites = (List_ptr*)_cfn_t1498; _tr_ar_coll(_cfo_t1498, ({ static const _TrDropDesc _tdd_t1496 = {_TR_DK_OBJ, 0, _trdrop_PWrite}; static const _TrDropDesc _tdd_t1497 = {_TR_DK_LIST_PTR, &_tdd_t1496, 0}; &_tdd_t1497; })); }
#line 223 "src/mir.tr"
    { void* _cfn_t1500 = (void*)((void*)List_ptr_new()); void* _cfo_t1500 = (void*)(b->defers); b->defers = (List_ptr*)_cfn_t1500; _tr_ar_coll(_cfo_t1500, ({ static const _TrDropDesc _tdd_t1499 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1499; })); }
#line 224 "src/mir.tr"
    b->in_defer = 0LL;
#line 225 "src/mir.tr"
    TrStr _sfo_t1501 = b->unchecked;
    b->unchecked = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1501);
#line 226 "src/mir.tr"
    return b;
}

__attribute__((hot)) void MirBuilder_mark_unchecked(MirBuilder* self, TrStr kind) {
#line 229 "src/mir.tr"
    if (_tr_str_eqv((self->unchecked), (_tr_str_lit_len("", 0LL)))) {
#line 229 "src/mir.tr"
        TrStr _sfo_t1502 = self->unchecked;
        self->unchecked = _tr_str_retain(kind);
        _tr_str_release(_sfo_t1502);
    }
}

__attribute__((hot)) void MirBuilder_record_borrow(MirBuilder* self, TrStr borrower, TrStr source, bool exclusive) {
#line 233 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 234 "src/mir.tr"
    TrStr _sfo_t1503 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1503);
#line 235 "src/mir.tr"
    TrStr _sfo_t1504 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1504);
#line 236 "src/mir.tr"
    e->decl_block = self->cur;
#line 237 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 238 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 239 "src/mir.tr"
    TrStr _sfo_t1505 = e->path;
    e->path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1505);
#line 240 "src/mir.tr"
    e->via_collection = false;
#line 241 "src/mir.tr"
    e->check_only = false;
#line 242 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_coll_borrow(MirBuilder* self, TrStr borrower, TrStr source, bool exclusive) {
#line 246 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 247 "src/mir.tr"
    TrStr _sfo_t1506 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1506);
#line 248 "src/mir.tr"
    TrStr _sfo_t1507 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1507);
#line 249 "src/mir.tr"
    e->decl_block = self->cur;
#line 250 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 251 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 252 "src/mir.tr"
    TrStr _sfo_t1508 = e->path;
    e->path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1508);
#line 253 "src/mir.tr"
    e->via_collection = true;
#line 254 "src/mir.tr"
    e->check_only = false;
#line 255 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_path_borrow(MirBuilder* self, TrStr borrower, TrStr source, TrStr path, bool exclusive) {
#line 261 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 262 "src/mir.tr"
    TrStr _sfo_t1509 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1509);
#line 263 "src/mir.tr"
    TrStr _sfo_t1510 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1510);
#line 264 "src/mir.tr"
    e->decl_block = self->cur;
#line 265 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 266 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 267 "src/mir.tr"
    TrStr _sfo_t1511 = e->path;
    e->path = _tr_str_retain(path);
    _tr_str_release(_sfo_t1511);
#line 268 "src/mir.tr"
    e->via_collection = true;
#line 269 "src/mir.tr"
    e->check_only = false;
#line 270 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_pwrite(MirBuilder* self, TrStr root, TrStr path) {
#line 274 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 274 "src/mir.tr"
        return;
    }
#line 275 "src/mir.tr"
    PWrite* w = ((PWrite*)_tr_obj_alloc(sizeof(PWrite)));
#line 276 "src/mir.tr"
    w->block = self->cur;
#line 277 "src/mir.tr"
    w->idx = (((MirBlock*)List_ptr_get(self->blocks, self->cur))->stmts->len - 1LL);
#line 278 "src/mir.tr"
    TrStr _sfo_t1512 = w->root;
    w->root = _tr_str_retain(root);
    _tr_str_release(_sfo_t1512);
#line 279 "src/mir.tr"
    TrStr _sfo_t1513 = w->path;
    w->path = _tr_str_retain(path);
    _tr_str_release(_sfo_t1513);
#line 280 "src/mir.tr"
    List_ptr_append(self->pwrites, _tr_obj_retain(w));
    _tr_obj_release(w, _trdrop_PWrite);
}

__attribute__((hot)) long long MirBuilder_cur_stmt_idx(MirBuilder* self) {
#line 284 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 284 "src/mir.tr"
        return (-1LL);
    }
#line 285 "src/mir.tr"
    return (((MirBlock*)List_ptr_get(self->blocks, self->cur))->stmts->len - 1LL);
}

__attribute__((hot)) long long MirBuilder_new_block(MirBuilder* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 289 "src/mir.tr"
    MirBlock* blk = ((MirBlock*)_tr_obj_alloc(sizeof(MirBlock)));
#line 290 "src/mir.tr"
    blk->id = self->blocks->len;
#line 291 "src/mir.tr"
    { void* _cfn_t1515 = (void*)((void*)List_ptr_new()); void* _cfo_t1515 = (void*)(blk->stmts); blk->stmts = (List_ptr*)_cfn_t1515; _tr_ar_coll(_cfo_t1515, ({ static const _TrDropDesc _tdd_t1514 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1514; })); }
#line 292 "src/mir.tr"
    blk->term = box_mirterm(MirTerm_make_TUnset());
#line 293 "src/mir.tr"
    List_ptr_append(self->blocks, _tr_obj_retain(blk));
#line 294 "src/mir.tr"
    long long _trret173 = blk->id;
    _tr_obj_release(blk, _trdrop_MirBlock);
    return _trret173;
}

__attribute__((hot)) void MirBuilder_push_stmt(MirBuilder* self, MirStmt s) {
#line 297 "src/mir.tr"
    if ((self->cur >= 0LL)) {
#line 298 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(self->blocks, self->cur));
#line 299 "src/mir.tr"
        ({ __auto_type _ord_t1516 = (box_mirstmt(s)); List_ptr_append(blk->stmts, _ord_t1516); });
#line 303 "src/mir.tr"
        if ((((unsigned long long)(blk->hir_block)) == ((unsigned long long)(0LL)))) {
#line 304 "src/mir.tr"
            HirBlock* _cltmp_t1517 = _tr_obj_retain(self->cur_hb);
            _tr_obj_release(blk->hir_block, _trdrop_HirBlock);
            blk->hir_block = _cltmp_t1517;
        }
    }
}

__attribute__((hot)) void MirBuilder_set_term(MirBuilder* self, MirTerm t) {
#line 307 "src/mir.tr"
    if ((self->cur >= 0LL)) {
#line 308 "src/mir.tr"
        __auto_type _asg_t1518 = box_mirterm(t);
        ((MirBlock*)List_ptr_get(self->blocks, self->cur))->term = _asg_t1518;
    }
}

__attribute__((hot)) bool MirBuilder_terminated(MirBuilder* self) {
#line 313 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 313 "src/mir.tr"
        return true;
    }
#line 314 "src/mir.tr"
    __auto_type _t1519 = (*((MirBlock*)List_ptr_get(self->blocks, self->cur))->term);
    if (_t1519.tag == MirTerm_TUnset) {
        return false;
    } else if (1) {
        __auto_type _ = _t1519;
        return true;
    }
}

__attribute__((malloc,returns_nonnull,hot)) LiveSet* LiveSet_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 935 "src/mir.tr"
    LiveSet* s = ((LiveSet*)_tr_obj_alloc(sizeof(LiveSet)));
#line 936 "src/mir.tr"
    { void* _cfn_t1521 = (void*)((void*)List_TrStr_new()); void* _cfo_t1521 = (void*)(s->items); s->items = (List_TrStr*)_cfn_t1521; _tr_ar_coll(_cfo_t1521, ({ static const _TrDropDesc _tdd_t1520 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1520; })); }
#line 937 "src/mir.tr"
    return s;
}

__attribute__((hot)) bool LiveSet_has(LiveSet* self, TrStr s) {
#line 940 "src/mir.tr"
    long long i = 0LL;
#line 941 "src/mir.tr"
    while ((i < self->items->len)) {
#line 942 "src/mir.tr"
        if (({ TrStr _cmpa_t1522 = (List_TrStr_get(self->items, i)); TrStr _cmpb_t1523 = (s); _Bool _cmpr_t1524 = _tr_str_eqv(_cmpa_t1522, _cmpb_t1523); _tr_str_release(_cmpa_t1522); _cmpr_t1524; })) {
#line 942 "src/mir.tr"
            return true;
        }
#line 943 "src/mir.tr"
        i = (i + 1LL);
    }
#line 944 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool LiveSet_add(LiveSet* self, TrStr s) {
#line 947 "src/mir.tr"
    if (LiveSet_has(self, s)) {
#line 947 "src/mir.tr"
        return false;
    }
#line 948 "src/mir.tr"
    List_TrStr_append(self->items, s);
#line 949 "src/mir.tr"
    return true;
}

__attribute__((hot)) bool LiveSet_union_in(LiveSet* self, LiveSet* other) {
#line 953 "src/mir.tr"
    bool changed = false;
#line 954 "src/mir.tr"
    long long i = 0LL;
#line 955 "src/mir.tr"
    while ((i < other->items->len)) {
#line 956 "src/mir.tr"
        if (({ TrStr _at_t1525 = (List_TrStr_get(other->items, i)); __auto_type _wr = (LiveSet_add(self, _at_t1525)); _tr_str_release(_at_t1525); _wr; })) {
#line 956 "src/mir.tr"
            changed = true;
        }
#line 957 "src/mir.tr"
        i = (i + 1LL);
    }
#line 958 "src/mir.tr"
    return changed;
}

__attribute__((hot)) bool LiveSet_union_except(LiveSet* self, LiveSet* src, LiveSet* block) {
#line 962 "src/mir.tr"
    bool changed = false;
#line 963 "src/mir.tr"
    long long i = 0LL;
#line 964 "src/mir.tr"
    while ((i < src->items->len)) {
#line 965 "src/mir.tr"
        if (({ TrStr _at_t1526 = (List_TrStr_get(src->items, i)); __auto_type _wr = ((!LiveSet_has(block, _at_t1526))); _tr_str_release(_at_t1526); _wr; })) {
#line 966 "src/mir.tr"
            if (({ TrStr _at_t1527 = (List_TrStr_get(src->items, i)); __auto_type _wr = (LiveSet_add(self, _at_t1527)); _tr_str_release(_at_t1527); _wr; })) {
#line 966 "src/mir.tr"
                changed = true;
            }
        }
#line 967 "src/mir.tr"
        i = (i + 1LL);
    }
#line 968 "src/mir.tr"
    return changed;
}

__attribute__((hot)) LiveSet* LiveSet_clone(LiveSet* self) {
#line 971 "src/mir.tr"
    LiveSet* r = LiveSet_init();
#line 972 "src/mir.tr"
    long long i = 0LL;
#line 973 "src/mir.tr"
    while ((i < self->items->len)) {
#line 974 "src/mir.tr"
        ({ TrStr _ord_t1528 = (List_TrStr_get(self->items, i)); List_TrStr_append(r->items, _ord_t1528); _tr_str_release(_ord_t1528); });
#line 975 "src/mir.tr"
        i = (i + 1LL);
    }
#line 976 "src/mir.tr"
    return r;
}

__attribute__((hot)) void LiveSet_retain_common(LiveSet* self, LiveSet* other) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 980 "src/mir.tr"
    List_TrStr* keep = (void*)List_TrStr_new();
#line 981 "src/mir.tr"
    long long i = 0LL;
#line 982 "src/mir.tr"
    while ((i < self->items->len)) {
#line 983 "src/mir.tr"
        if (({ TrStr _at_t1529 = (List_TrStr_get(self->items, i)); __auto_type _wr = (LiveSet_has(other, _at_t1529)); _tr_str_release(_at_t1529); _wr; })) {
#line 983 "src/mir.tr"
            ({ TrStr _at_t1530 = (List_TrStr_get(self->items, i)); List_TrStr_append(keep, _at_t1530); _tr_str_release(_at_t1530); });
        }
#line 984 "src/mir.tr"
        i = (i + 1LL);
    }
#line 985 "src/mir.tr"
    { void* _cfn_t1532 = (void*)(((List_TrStr*)_tr_coll_retain(keep))); void* _cfo_t1532 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t1532; _tr_ar_coll(_cfo_t1532, ({ static const _TrDropDesc _tdd_t1531 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1531; })); }
    List_TrStr_free(keep);
}

__attribute__((hot)) bool LiveSet_equals(LiveSet* self, LiveSet* other) {
#line 988 "src/mir.tr"
    if ((self->items->len != other->items->len)) {
#line 988 "src/mir.tr"
        return false;
    }
#line 989 "src/mir.tr"
    long long i = 0LL;
#line 990 "src/mir.tr"
    while ((i < self->items->len)) {
#line 991 "src/mir.tr"
        if (({ TrStr _at_t1533 = (List_TrStr_get(self->items, i)); __auto_type _wr = ((!LiveSet_has(other, _at_t1533))); _tr_str_release(_at_t1533); _wr; })) {
#line 991 "src/mir.tr"
            return false;
        }
#line 992 "src/mir.tr"
        i = (i + 1LL);
    }
#line 993 "src/mir.tr"
    return true;
}

__attribute__((hot)) void LiveSet_set_to(LiveSet* self, LiveSet* other) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 998 "src/mir.tr"
    List_TrStr* fresh = (void*)List_TrStr_new();
#line 999 "src/mir.tr"
    long long i = 0LL;
#line 1000 "src/mir.tr"
    while ((i < other->items->len)) {
#line 1001 "src/mir.tr"
        ({ TrStr _at_t1534 = (List_TrStr_get(other->items, i)); List_TrStr_append(fresh, _at_t1534); _tr_str_release(_at_t1534); });
#line 1002 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1003 "src/mir.tr"
    { void* _cfn_t1536 = (void*)(((List_TrStr*)_tr_coll_retain(fresh))); void* _cfo_t1536 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t1536; _tr_ar_coll(_cfo_t1536, ({ static const _TrDropDesc _tdd_t1535 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1535; })); }
    List_TrStr_free(fresh);
}

__attribute__((hot)) LiveSet* LiveSet_minus(LiveSet* self, LiveSet* other) {
#line 1007 "src/mir.tr"
    LiveSet* r = LiveSet_init();
#line 1008 "src/mir.tr"
    long long i = 0LL;
#line 1009 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1010 "src/mir.tr"
        if (({ TrStr _at_t1537 = (List_TrStr_get(self->items, i)); __auto_type _wr = ((!LiveSet_has(other, _at_t1537))); _tr_str_release(_at_t1537); _wr; })) {
#line 1010 "src/mir.tr"
            ({ TrStr _ord_t1538 = (List_TrStr_get(self->items, i)); List_TrStr_append(r->items, _ord_t1538); _tr_str_release(_ord_t1538); });
        }
#line 1011 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1012 "src/mir.tr"
    return r;
}

__attribute__((hot)) TrStr _pl_root(HirExpr* e) {
#line 29 "src/mir.tr"
    HirExpr* cur = e;
#line 30 "src/mir.tr"
    long long guard = 0LL;
#line 31 "src/mir.tr"
    while (((((unsigned long long)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 32 "src/mir.tr"
        __auto_type _t1539 = (*cur);
        if (_t1539.tag == HirExpr_EIdent) {
            __auto_type n = _t1539.data.EIdent.name;
            TrStr _trret168 = _tr_str_retain(n);
            return _trret168;
        } else if (_t1539.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1539.data.EPropAccess.obj;
            cur = o;
        } else if (_t1539.tag == HirExpr_EIndex) {
            __auto_type o = _t1539.data.EIndex.obj;
            cur = o;
        } else if (1) {
            __auto_type _ = _t1539;
            return _tr_str_lit_len("", 0LL);
        }
#line 37 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 38 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _pl_path(HirExpr* e) {
#line 41 "src/mir.tr"
    List_TrStr* segs = (void*)List_TrStr_new();
#line 42 "src/mir.tr"
    HirExpr* cur = e;
#line 43 "src/mir.tr"
    long long guard = 0LL;
#line 44 "src/mir.tr"
    while (((((unsigned long long)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 45 "src/mir.tr"
        __auto_type _t1540 = (*cur);
        if (_t1540.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1540.data.EPropAccess.obj;
__auto_type prop = _t1540.data.EPropAccess.prop;
#line 47 "src/mir.tr"
            List_TrStr_append(segs, prop);
#line 48 "src/mir.tr"
            cur = o;
        } else if (_t1540.tag == HirExpr_EIndex) {
            __auto_type o = _t1540.data.EIndex.obj;
#line 50 "src/mir.tr"
            List_TrStr_append(segs, _tr_str_lit_len("[]", 2LL));
#line 51 "src/mir.tr"
            cur = o;
        } else if (1) {
            __auto_type _ = _t1540;
            cur = ((HirExpr*)(0LL));
        }
#line 53 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 54 "src/mir.tr"
    TrStr out = _tr_str_lit_len("", 0LL);
#line 55 "src/mir.tr"
    long long i = (segs->len - 1LL);
#line 56 "src/mir.tr"
    while ((i >= 0LL)) {
#line 57 "src/mir.tr"
        if ((!_tr_str_eqv((out), (_tr_str_lit_len("", 0LL))))) {
#line 57 "src/mir.tr"
            ({ TrStr _ap_t1541 = (_tr_str_lit_len(".", 1LL)); _tr_str_append(&out, _ap_t1541); });
        }
#line 58 "src/mir.tr"
        ({ TrStr _ap_t1542 = (List_TrStr_get(segs, i)); _tr_str_append(&out, _ap_t1542); _tr_str_release(_ap_t1542); });
#line 59 "src/mir.tr"
        i = (i - 1LL);
    }
#line 60 "src/mir.tr"
    TrStr _trret169 = _tr_str_retain(out);
    List_TrStr_free(segs);
    _tr_str_release(out);
    return _trret169;
}

__attribute__((hot)) bool _pl_overlap(TrStr a, TrStr b) {
#line 65 "src/mir.tr"
    if ((_tr_str_eqv((a), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((b), (_tr_str_lit_len("", 0LL))))) {
#line 65 "src/mir.tr"
        return true;
    }
#line 66 "src/mir.tr"
    if (_tr_str_eqv((a), (b))) {
#line 66 "src/mir.tr"
        return true;
    }
#line 67 "src/mir.tr"
    if (_tr_str_starts_withv((a), (_tr_strx_concatv((b), (_tr_str_lit_len(".", 1LL)))))) {
#line 67 "src/mir.tr"
        return true;
    }
#line 68 "src/mir.tr"
    if (_tr_str_starts_withv((b), (_tr_strx_concatv((a), (_tr_str_lit_len(".", 1LL)))))) {
#line 68 "src/mir.tr"
        return true;
    }
#line 69 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool _is_mutating_call_on(HirExpr* val, TrStr source, TrMap* mm, TrStr bpath) {
#line 77 "src/mir.tr"
    if ((((unsigned long long)(val)) == ((unsigned long long)(0LL)))) {
#line 77 "src/mir.tr"
        return false;
    }
#line 78 "src/mir.tr"
    __auto_type _t1543 = (*val);
    if (_t1543.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1543.data.EMethodCall.obj;
__auto_type method = _t1543.data.EMethodCall.method;
#line 80 "src/mir.tr"
        if ((((unsigned long long)(obj)) == ((unsigned long long)(0LL)))) {
#line 80 "src/mir.tr"
            return false;
        }
#line 81 "src/mir.tr"
        __auto_type _t1544 = (*obj);
        if (_t1544.tag == HirExpr_EIdent) {
            __auto_type onm = _t1544.data.EIdent.name;
#line 83 "src/mir.tr"
            if ((!_tr_str_eqv((onm), (source)))) {
#line 83 "src/mir.tr"
                return false;
            }
#line 85 "src/mir.tr"
            if ((((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL))))) {
#line 86 "src/mir.tr"
                return true;
            }
#line 87 "src/mir.tr"
            bool _trret170 = ({ TrStr _dkt_t1545 = (({ TrStr _tr_cl = (_tr_strx_concatv((hir_expr_type(obj)->name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1545))); _tr_str_release(_dkt_t1545); _wr; });
            return _trret170;
        } else if (_t1544.tag == HirExpr_EPropAccess) {
#line 89 "src/mir.tr"
            if (({ TrStr _cmpa_t1546 = (_pl_root(obj)); TrStr _cmpb_t1547 = (source); _Bool _cmpr_t1548 = !_tr_str_eqv(_cmpa_t1546, _cmpb_t1547); _tr_str_release(_cmpa_t1546); _cmpr_t1548; })) {
#line 89 "src/mir.tr"
                return false;
            }
#line 90 "src/mir.tr"
            if (({ TrStr _at_t1549 = (_pl_path(obj)); __auto_type _wr = ((!_pl_overlap(_at_t1549, bpath))); _tr_str_release(_at_t1549); _wr; })) {
#line 90 "src/mir.tr"
                return false;
            }
#line 91 "src/mir.tr"
            TrStr tn = _tr_str_retain(hir_expr_type(obj)->name);
#line 92 "src/mir.tr"
            if (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL))))) {
#line 93 "src/mir.tr"
                bool _trret171 = (((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL))));
                _tr_str_release(tn);
                return _trret171;
            }
#line 94 "src/mir.tr"
            bool _trret172 = ({ TrStr _dkt_t1550 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1550))); _tr_str_release(_dkt_t1550); _wr; });
            _tr_str_release(tn);
            return _trret172;
        } else if (1) {
            __auto_type _ = _t1544;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t1543;
        return false;
    }
}

__attribute__((hot)) MirStmt* box_mirstmt(MirStmt s) {
#line 113 "src/mir.tr"
    /* unsafe block */
#line 114 "src/mir.tr"
    MirStmt* p = ((MirStmt*)_tr_c_calloc((size_t)(1LL), sizeof(MirStmt)));
#line 115 "src/mir.tr"
    (*p = s);
#line 116 "src/mir.tr"
    return p;
}

__attribute__((hot)) MirTerm* box_mirterm(MirTerm t) {
#line 119 "src/mir.tr"
    /* unsafe block */
#line 120 "src/mir.tr"
    MirTerm* p = ((MirTerm*)_tr_c_calloc((size_t)(1LL), sizeof(MirTerm)));
#line 121 "src/mir.tr"
    (*p = t);
#line 122 "src/mir.tr"
    return p;
}

__attribute__((hot)) void lower_stmts(MirBuilder* b, HirBlock* hb) {
#line 326 "src/mir.tr"
    HirBlock* saved_hb = _tr_obj_retain(b->cur_hb);
#line 327 "src/mir.tr"
    HirBlock* _cltmp_t1551 = _tr_obj_retain(hb);
    _tr_obj_release(b->cur_hb, _trdrop_HirBlock);
    b->cur_hb = _cltmp_t1551;
#line 328 "src/mir.tr"
    long long i = 0LL;
#line 329 "src/mir.tr"
    while ((i < hb->stmts->len)) {
#line 330 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 333 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 334 "src/mir.tr"
        HirStmt* sp = ((HirStmt*)List_ptr_get(hb->stmts, i));
#line 335 "src/mir.tr"
        __auto_type _t1552 = (*sp);
        if (_t1552.tag == HirStmt_SLet) {
            __auto_type nm = _t1552.data.SLet.name;
__auto_type slet_ty = _t1552.data.SLet.ty;
__auto_type val = _t1552.data.SLet.val;
#line 337 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(nm, val));
#line 342 "src/mir.tr"
            if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 343 "src/mir.tr"
                __auto_type _t1553 = (*val);
                if (_t1553.tag == HirExpr_EClosure) {
                    __auto_type ccaps = _t1553.data.EClosure.captures;
#line 345 "src/mir.tr"
                    long long cci = 0LL;
#line 346 "src/mir.tr"
                    while ((cci < ccaps->len)) {
#line 347 "src/mir.tr"
                        if ((!((HirParam*)List_ptr_get(ccaps, cci))->by_val)) {
#line 347 "src/mir.tr"
                            ({ TrStr _apt_t1554 = _tr_str_retain(((HirParam*)List_ptr_get(ccaps, cci))->name); MirBuilder_record_borrow(b, nm, _apt_t1554, false); _tr_str_release(_apt_t1554); });
                        }
#line 348 "src/mir.tr"
                        cci = (cci + 1LL);
                    }
                } else if (1) {
                    __auto_type _ = _t1553;
                    /* pass */
                }
            }
#line 353 "src/mir.tr"
            if ((slet_ty->is_borrow && (((unsigned long long)(val)) != ((unsigned long long)(0LL))))) {
#line 354 "src/mir.tr"
                bool _slet_mut = false;
#line 355 "src/mir.tr"
                __auto_type _t1555 = (*sp);
                if (_t1555.tag == HirStmt_SLet) {
                    __auto_type _sm = _t1555.data.SLet.is_mut;
                    _slet_mut = _sm;
                } else if (1) {
                    __auto_type _ = _t1555;
                    /* pass */
                }
#line 358 "src/mir.tr"
                __auto_type _t1556 = (*val);
                if (_t1556.tag == HirExpr_EIdent) {
                    __auto_type src_nm = _t1556.data.EIdent.name;
                    MirBuilder_record_borrow(b, nm, src_nm, (_slet_mut || slet_ty->is_mut_borrow));
                } else if (_t1556.tag == HirExpr_EMethodCall) {
                    __auto_type mobj = _t1556.data.EMethodCall.obj;
__auto_type mmethod = _t1556.data.EMethodCall.method;
#line 365 "src/mir.tr"
                    if ((_tr_str_eqv((mmethod), (_tr_str_lit_len("get", 3LL))) || _tr_str_eqv((mmethod), (_tr_str_lit_len("get_or", 6LL))))) {
#line 366 "src/mir.tr"
                        __auto_type _t1557 = (*mobj);
                        if (_t1557.tag == HirExpr_EIdent) {
                            __auto_type cnm = _t1557.data.EIdent.name;
                            MirBuilder_record_coll_borrow(b, nm, cnm, (_slet_mut || slet_ty->is_mut_borrow));
                        } else if (1) {
                            __auto_type _ = _t1557;
                            /* pass */
                        }
                    }
                } else if (_t1556.tag == HirExpr_EPropAccess) {
#line 371 "src/mir.tr"
                    TrStr pb_root = _pl_root(val);
#line 372 "src/mir.tr"
                    if ((!_tr_str_eqv((pb_root), (_tr_str_lit_len("", 0LL))))) {
#line 372 "src/mir.tr"
                        ({ TrStr _ord_t1558 = (_pl_path(val)); __auto_type _ord_t1559 = ((_slet_mut || slet_ty->is_mut_borrow)); MirBuilder_record_path_borrow(b, nm, pb_root, _ord_t1558, _ord_t1559); _tr_str_release(_ord_t1558); });
                    }
                    _tr_str_release(pb_root);
                } else if (_t1556.tag == HirExpr_EIndex) {
                    __auto_type iobj = _t1556.data.EIndex.obj;
#line 375 "src/mir.tr"
                    __auto_type _t1560 = (*iobj);
                    if (_t1560.tag == HirExpr_EIdent) {
                        __auto_type cnm2 = _t1560.data.EIdent.name;
                        MirBuilder_record_coll_borrow(b, nm, cnm2, (_slet_mut || slet_ty->is_mut_borrow));
                    } else if (_t1560.tag == HirExpr_EPropAccess) {
#line 381 "src/mir.tr"
                        TrStr ib_root = _pl_root(iobj);
#line 382 "src/mir.tr"
                        if ((!_tr_str_eqv((ib_root), (_tr_str_lit_len("", 0LL))))) {
#line 383 "src/mir.tr"
                            ({ TrStr _ord_t1561 = (_pl_path(iobj)); __auto_type _ord_t1562 = ((_slet_mut || slet_ty->is_mut_borrow)); MirBuilder_record_path_borrow(b, nm, ib_root, _ord_t1561, _ord_t1562); _tr_str_release(_ord_t1561); });
#line 384 "src/mir.tr"
                            ((BorrowEdge*)List_ptr_get(b->borrows, (b->borrows->len - 1LL)))->check_only = true;
                        }
                        _tr_str_release(ib_root);
                    } else if (1) {
                        __auto_type _ = _t1560;
                        /* pass */
                    }
                } else if (1) {
                    __auto_type _ = _t1556;
                    /* pass */
                }
            }
        } else if (_t1552.tag == HirStmt_SAssign) {
            __auto_type tgt = _t1552.data.SAssign.target;
__auto_type val = _t1552.data.SAssign.val;
#line 390 "src/mir.tr"
            __auto_type _t1563 = (*tgt);
            if (_t1563.tag == HirExpr_EIdent) {
                __auto_type tn = _t1563.data.EIdent.name;
                MirBuilder_push_stmt(b, MirStmt_ctor_MAssign(tn, val));
            } else if (1) {
                __auto_type _ = _t1563;
#line 393 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(val));
#line 394 "src/mir.tr"
                TrStr pw_root = _pl_root(tgt);
#line 395 "src/mir.tr"
                if ((!_tr_str_eqv((pw_root), (_tr_str_lit_len("", 0LL))))) {
#line 395 "src/mir.tr"
                    ({ TrStr _at_t1564 = (_pl_path(tgt)); MirBuilder_record_pwrite(b, pw_root, _at_t1564); _tr_str_release(_at_t1564); });
                }
#line 397 "src/mir.tr"
                if (((!_tr_str_eqv((pw_root), (_tr_str_lit_len("", 0LL)))) && hir_expr_type(tgt)->is_borrow)) {
#line 398 "src/mir.tr"
                    TrStr fr_src = _pl_root(val);
#line 399 "src/mir.tr"
                    if (((!_tr_str_eqv((fr_src), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fr_src), (pw_root))))) {
#line 400 "src/mir.tr"
                        __auto_type _t1565 = (*val);
                        if (_t1565.tag == HirExpr_EIdent) {
                            MirBuilder_record_borrow(b, pw_root, fr_src, false);
                        } else if (1) {
                            __auto_type _ = _t1565;
                            ({ TrStr _at_t1566 = (_pl_path(val)); MirBuilder_record_path_borrow(b, pw_root, fr_src, _at_t1566, false); _tr_str_release(_at_t1566); });
                        }
                    }
                }
                _tr_str_release(pw_root);
            }
        } else if (_t1552.tag == HirStmt_SExpr) {
            __auto_type e = _t1552.data.SExpr.expr;
#line 404 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(e));
#line 406 "src/mir.tr"
            __auto_type _t1567 = (*e);
            if (_t1567.tag == HirExpr_EMethodCall) {
                __auto_type hobj = _t1567.data.EMethodCall.obj;
__auto_type hm = _t1567.data.EMethodCall.method;
__auto_type hargs = _t1567.data.EMethodCall.args;
#line 408 "src/mir.tr"
                if (((_tr_str_eqv((hm), (_tr_str_lit_len("append", 6LL))) || _tr_str_eqv((hm), (_tr_str_lit_len("push", 4LL)))) || _tr_str_eqv((hm), (_tr_str_lit_len("insert", 6LL))))) {
#line 409 "src/mir.tr"
                    __auto_type _t1568 = (*hobj);
                    if (_t1568.tag == HirExpr_EIdent) {
                        __auto_type hname = _t1568.data.EIdent.name;
__auto_type hty = _t1568.data.EIdent.ty;
#line 411 "src/mir.tr"
                        if (((hty->args->len > 0LL) && (*((AstType**)List_ptr_get(hty->args, 0LL)))->is_borrow)) {
#line 412 "src/mir.tr"
                            long long hai = 0LL;
#line 413 "src/mir.tr"
                            while ((hai < hargs->len)) {
#line 414 "src/mir.tr"
                                __auto_type _t1569 = (*((HirExpr*)List_ptr_get(hargs, hai)));
                                if (_t1569.tag == HirExpr_EIdent) {
                                    __auto_type hsrc = _t1569.data.EIdent.name;
                                    MirBuilder_record_borrow(b, hname, hsrc, false);
                                } else if (1) {
                                    __auto_type _ = _t1569;
                                    /* pass */
                                }
#line 417 "src/mir.tr"
                                hai = (hai + 1LL);
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t1568;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t1567;
                /* pass */
            }
        } else if (_t1552.tag == HirStmt_SReturn) {
            __auto_type v = _t1552.data.SReturn.val;
#line 421 "src/mir.tr"
            if (((b->defers->len > 0LL) && (b->in_defer == 0LL))) {
#line 424 "src/mir.tr"
                if ((((unsigned long long)(v)) != ((unsigned long long)(0LL)))) {
#line 424 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(v));
                }
#line 425 "src/mir.tr"
                lower_defers(b);
#line 426 "src/mir.tr"
                if (MirBuilder_terminated(b)) {
#line 426 "src/mir.tr"
                    b->cur = MirBuilder_new_block(b);
                }
            }
#line 427 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TReturn(v));
        } else if (_t1552.tag == HirStmt_SIf) {
            __auto_type cond = _t1552.data.SIf.cond;
__auto_type then_b = _t1552.data.SIf.then_b;
__auto_type else_b = _t1552.data.SIf.else_b;
#line 429 "src/mir.tr"
            long long tb = MirBuilder_new_block(b);
#line 430 "src/mir.tr"
            long long eb = MirBuilder_new_block(b);
#line 431 "src/mir.tr"
            long long jb = MirBuilder_new_block(b);
#line 435 "src/mir.tr"
            if ((b->in_unsafe == 0LL)) {
#line 436 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(then_b));
#line 437 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(else_b));
            }
#line 438 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, tb, eb));
#line 439 "src/mir.tr"
            b->cur = tb;
#line 440 "src/mir.tr"
            lower_stmts(b, then_b);
#line 441 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 441 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 442 "src/mir.tr"
            b->cur = eb;
#line 443 "src/mir.tr"
            lower_stmts(b, else_b);
#line 444 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 444 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 445 "src/mir.tr"
            b->cur = jb;
        } else if (_t1552.tag == HirStmt_SWhile) {
            __auto_type cond = _t1552.data.SWhile.cond;
__auto_type body = _t1552.data.SWhile.body;
#line 447 "src/mir.tr"
            long long hdr = MirBuilder_new_block(b);
#line 448 "src/mir.tr"
            long long body_b = MirBuilder_new_block(b);
#line 449 "src/mir.tr"
            long long exit_b = MirBuilder_new_block(b);
#line 450 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(hdr));
#line 451 "src/mir.tr"
            b->cur = hdr;
#line 452 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, body_b, exit_b));
#line 453 "src/mir.tr"
            b->cur = body_b;
#line 454 "src/mir.tr"
            List_i64_append(b->loop_continue, hdr);
#line 455 "src/mir.tr"
            List_i64_append(b->loop_break, exit_b);
#line 456 "src/mir.tr"
            lower_stmts(b, body);
#line 457 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 458 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 459 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 459 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(hdr));
            }
#line 460 "src/mir.tr"
            b->cur = exit_b;
        } else if (_t1552.tag == HirStmt_SFor) {
            __auto_type fiter = _t1552.data.SFor.iter;
__auto_type fbody = _t1552.data.SFor.body;
#line 467 "src/mir.tr"
            long long for_hdr = MirBuilder_new_block(b);
#line 468 "src/mir.tr"
            long long for_body = MirBuilder_new_block(b);
#line 469 "src/mir.tr"
            long long for_exit = MirBuilder_new_block(b);
#line 470 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(for_hdr));
#line 471 "src/mir.tr"
            b->cur = for_hdr;
#line 472 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(fiter, for_body, for_exit));
#line 473 "src/mir.tr"
            b->cur = for_body;
#line 474 "src/mir.tr"
            List_i64_append(b->loop_continue, for_hdr);
#line 475 "src/mir.tr"
            List_i64_append(b->loop_break, for_exit);
#line 476 "src/mir.tr"
            lower_stmts(b, fbody);
#line 477 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 478 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 479 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 479 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(for_hdr));
            }
#line 480 "src/mir.tr"
            b->cur = for_exit;
        } else if (_t1552.tag == HirStmt_SForUnpack) {
            __auto_type fuiter = _t1552.data.SForUnpack.iter;
__auto_type fubody = _t1552.data.SForUnpack.body;
#line 482 "src/mir.tr"
            long long fu_hdr = MirBuilder_new_block(b);
#line 483 "src/mir.tr"
            long long fu_body = MirBuilder_new_block(b);
#line 484 "src/mir.tr"
            long long fu_exit = MirBuilder_new_block(b);
#line 485 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(fu_hdr));
#line 486 "src/mir.tr"
            b->cur = fu_hdr;
#line 487 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(fuiter, fu_body, fu_exit));
#line 488 "src/mir.tr"
            b->cur = fu_body;
#line 489 "src/mir.tr"
            List_i64_append(b->loop_continue, fu_hdr);
#line 490 "src/mir.tr"
            List_i64_append(b->loop_break, fu_exit);
#line 491 "src/mir.tr"
            lower_stmts(b, fubody);
#line 492 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 493 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 494 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 494 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fu_hdr));
            }
#line 495 "src/mir.tr"
            b->cur = fu_exit;
        } else if (_t1552.tag == HirStmt_STry) {
            __auto_type try_body = _t1552.data.STry.try_body;
__auto_type catches = _t1552.data.STry.catches;
__auto_type finally_b = _t1552.data.STry.finally_b;
#line 503 "src/mir.tr"
            long long try_b = MirBuilder_new_block(b);
#line 504 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 504 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_b));
            }
#line 505 "src/mir.tr"
            b->cur = try_b;
#line 506 "src/mir.tr"
            List_ptr_append(b->if_bodies, _tr_obj_retain(try_body));
#line 507 "src/mir.tr"
            lower_stmts(b, try_body);
#line 508 "src/mir.tr"
            long long tci = 0LL;
#line 509 "src/mir.tr"
            while ((tci < catches->len)) {
#line 510 "src/mir.tr"
                HirCatchClause* tcc = (*((HirCatchClause**)List_ptr_get(catches, tci)));
#line 511 "src/mir.tr"
                long long catch_b = MirBuilder_new_block(b);
#line 512 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 512 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(catch_b));
                }
#line 513 "src/mir.tr"
                b->cur = catch_b;
#line 514 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(tcc->body));
#line 515 "src/mir.tr"
                lower_stmts(b, tcc->body);
#line 516 "src/mir.tr"
                tci = (tci + 1LL);
            }
#line 517 "src/mir.tr"
            long long fin_b = MirBuilder_new_block(b);
#line 518 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 518 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fin_b));
            }
#line 519 "src/mir.tr"
            b->cur = fin_b;
#line 520 "src/mir.tr"
            List_ptr_append(b->if_bodies, _tr_obj_retain(finally_b));
#line 521 "src/mir.tr"
            lower_stmts(b, finally_b);
#line 522 "src/mir.tr"
            long long try_after = MirBuilder_new_block(b);
#line 523 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 523 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_after));
            }
#line 524 "src/mir.tr"
            b->cur = try_after;
        } else if (_t1552.tag == HirStmt_SMatch) {
            __auto_type msubj = _t1552.data.SMatch.expr;
__auto_type marms = _t1552.data.SMatch.arms;
#line 531 "src/mir.tr"
            long long m_exit = MirBuilder_new_block(b);
#line 532 "src/mir.tr"
            long long mai = 0LL;
#line 533 "src/mir.tr"
            while ((mai < marms->len)) {
#line 534 "src/mir.tr"
                HirMatchArm* marm = ((HirMatchArm*)List_ptr_get(marms, mai));
#line 535 "src/mir.tr"
                long long arm_body = MirBuilder_new_block(b);
#line 536 "src/mir.tr"
                long long arm_next = MirBuilder_new_block(b);
#line 537 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TBranch(msubj, arm_body, arm_next));
#line 538 "src/mir.tr"
                b->cur = arm_body;
#line 539 "src/mir.tr"
                if ((((unsigned long long)(marm->guard)) != ((unsigned long long)(0LL)))) {
#line 540 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(marm->guard));
                }
#line 541 "src/mir.tr"
                if ((b->in_unsafe == 0LL)) {
#line 541 "src/mir.tr"
                    List_ptr_append(b->if_bodies, _tr_obj_retain(marm->body));
                }
#line 542 "src/mir.tr"
                lower_stmts(b, marm->body);
#line 543 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 543 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(m_exit));
                }
#line 544 "src/mir.tr"
                b->cur = arm_next;
#line 545 "src/mir.tr"
                mai = (mai + 1LL);
            }
#line 546 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 546 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(m_exit));
            }
#line 547 "src/mir.tr"
            b->cur = m_exit;
        } else if (_t1552.tag == HirStmt_SAssert) {
            __auto_type acond = _t1552.data.SAssert.cond;
__auto_type amsg = _t1552.data.SAssert.msg;
#line 549 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(acond));
#line 550 "src/mir.tr"
            if ((((unsigned long long)(amsg)) != ((unsigned long long)(0LL)))) {
#line 551 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(amsg));
            }
        } else if (_t1552.tag == HirStmt_SUnsafe) {
            __auto_type ubody = _t1552.data.SUnsafe.body;
#line 571 "src/mir.tr"
            b->in_unsafe = (b->in_unsafe + 1LL);
#line 572 "src/mir.tr"
            lower_stmts(b, ubody);
#line 573 "src/mir.tr"
            b->in_unsafe = (b->in_unsafe - 1LL);
        } else if (_t1552.tag == HirStmt_SRaise) {
            __auto_type rval = _t1552.data.SRaise.val;
#line 578 "src/mir.tr"
            if ((((unsigned long long)(rval)) != ((unsigned long long)(0LL)))) {
#line 579 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(rval));
            }
        } else if (_t1552.tag == HirStmt_SWith) {
            __auto_type witems = _t1552.data.SWith.items;
__auto_type wbody = _t1552.data.SWith.body;
#line 584 "src/mir.tr"
            long long wi = 0LL;
#line 585 "src/mir.tr"
            while ((wi < witems->len)) {
#line 586 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(((HirExpr*)List_ptr_get(witems, wi))));
#line 587 "src/mir.tr"
                wi = (wi + 1LL);
            }
#line 588 "src/mir.tr"
            lower_stmts(b, wbody);
        } else if (_t1552.tag == HirStmt_SMultiLet) {
            __auto_type mlval = _t1552.data.SMultiLet.val;
#line 593 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(mlval));
        } else if (_t1552.tag == HirStmt_SLineMarker) {
            __auto_type _ = _t1552.data.SLineMarker.n;
#line 595 "src/mir.tr"
            /* pass */
        } else if (_t1552.tag == HirStmt_SAutoDrop) {
#line 597 "src/mir.tr"
            /* pass */
        } else if (_t1552.tag == HirStmt_SBreak) {
            __auto_type _ = _t1552.data.SBreak.val;
#line 605 "src/mir.tr"
            if ((b->loop_break->len > 0LL)) {
#line 606 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->loop_break, (b->loop_break->len - 1LL))));
            } else {
#line 608 "src/mir.tr"
                b->complete = false;
            }
        } else if (_t1552.tag == HirStmt_SContinue) {
#line 612 "src/mir.tr"
            if ((b->loop_continue->len > 0LL)) {
#line 613 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->loop_continue, (b->loop_continue->len - 1LL))));
            } else {
#line 615 "src/mir.tr"
                b->complete = false;
            }
        } else if (_t1552.tag == HirStmt_SPass) {
#line 622 "src/mir.tr"
            b->complete = false;
        } else if (_t1552.tag == HirStmt_SDefer) {
            __auto_type dstmt = _t1552.data.SDefer.stmt;
#line 627 "src/mir.tr"
            b->complete = false;
#line 628 "src/mir.tr"
            List_ptr_append(b->defers, dstmt);
        } else if (_t1552.tag == HirStmt_SSpawn) {
            __auto_type sexpr = _t1552.data.SSpawn.expr;
#line 631 "src/mir.tr"
            b->complete = false;
#line 632 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sexpr));
        } else if (_t1552.tag == HirStmt_STaskGroup) {
            __auto_type tgbody = _t1552.data.STaskGroup.body;
#line 635 "src/mir.tr"
            b->complete = false;
#line 636 "src/mir.tr"
            lower_stmts(b, tgbody);
        } else if (_t1552.tag == HirStmt_SGpuBlock) {
            __auto_type gbody = _t1552.data.SGpuBlock.body;
#line 638 "src/mir.tr"
            b->complete = false;
#line 639 "src/mir.tr"
            lower_stmts(b, gbody);
        } else if (_t1552.tag == HirStmt_SFree) {
            __auto_type fname = _t1552.data.SFree.name;
#line 642 "src/mir.tr"
            b->complete = false;
#line 643 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MAssign(fname, ((HirExpr*)(0LL))));
        } else if (_t1552.tag == HirStmt_SChanSelect) {
            __auto_type sarms = _t1552.data.SChanSelect.cases;
#line 647 "src/mir.tr"
            b->complete = false;
#line 648 "src/mir.tr"
            long long sel_exit = MirBuilder_new_block(b);
#line 649 "src/mir.tr"
            long long sel_entry = b->cur;
#line 650 "src/mir.tr"
            long long sai = 0LL;
#line 651 "src/mir.tr"
            while ((sai < sarms->len)) {
#line 652 "src/mir.tr"
                HirChanSelectArm* sarm = (*((HirChanSelectArm**)List_ptr_get(sarms, sai)));
#line 653 "src/mir.tr"
                long long sel_arm = MirBuilder_new_block(b);
#line 654 "src/mir.tr"
                b->cur = sel_entry;
#line 655 "src/mir.tr"
                if (((sai + 1LL) < sarms->len)) {
#line 656 "src/mir.tr"
                    long long sel_next = MirBuilder_new_block(b);
#line 657 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TBranch(sarm->chan_expr, sel_arm, sel_next));
#line 658 "src/mir.tr"
                    sel_entry = sel_next;
                } else {
#line 660 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_arm));
                }
#line 661 "src/mir.tr"
                b->cur = sel_arm;
#line 662 "src/mir.tr"
                if ((((unsigned long long)(sarm->chan_expr)) != ((unsigned long long)(0LL)))) {
#line 662 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->chan_expr));
                }
#line 663 "src/mir.tr"
                if ((((unsigned long long)(sarm->val_expr)) != ((unsigned long long)(0LL)))) {
#line 663 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->val_expr));
                }
#line 664 "src/mir.tr"
                if ((((unsigned long long)(sarm->timeout_ms)) != ((unsigned long long)(0LL)))) {
#line 664 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->timeout_ms));
                }
#line 665 "src/mir.tr"
                lower_stmts(b, sarm->body);
#line 666 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 666 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_exit));
                }
#line 667 "src/mir.tr"
                sai = (sai + 1LL);
            }
#line 668 "src/mir.tr"
            if ((sarms->len == 0LL)) {
#line 669 "src/mir.tr"
                b->cur = sel_entry;
#line 670 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_exit));
            }
#line 671 "src/mir.tr"
            b->cur = sel_exit;
        } else if (_t1552.tag == HirStmt_SAsm) {
#line 676 "src/mir.tr"
            b->complete = false;
#line 677 "src/mir.tr"
            if ((b->in_unsafe == 0LL)) {
#line 677 "src/mir.tr"
                MirBuilder_mark_unchecked(b, _tr_str_lit_len("asm", 3LL));
            }
        } else if (1) {
            __auto_type _ = _t1552;
#line 683 "src/mir.tr"
            b->complete = false;
#line 684 "src/mir.tr"
            MirBuilder_mark_unchecked(b, _tr_str_lit_len("statement", 9LL));
        }
#line 685 "src/mir.tr"
        i = (i + 1LL);
    }
#line 686 "src/mir.tr"
    HirBlock* _cltmp_t1570 = _tr_obj_retain(saved_hb);
    _tr_obj_release(b->cur_hb, _trdrop_HirBlock);
    b->cur_hb = _cltmp_t1570;
    _tr_obj_release(saved_hb, _trdrop_HirBlock);
}

__attribute__((hot)) void lower_defers(MirBuilder* b) {
#line 690 "src/mir.tr"
    if (((b->defers->len == 0LL) || (b->in_defer > 0LL))) {
#line 690 "src/mir.tr"
        return;
    }
#line 691 "src/mir.tr"
    b->in_defer = (b->in_defer + 1LL);
#line 692 "src/mir.tr"
    long long di = (b->defers->len - 1LL);
#line 693 "src/mir.tr"
    while ((di >= 0LL)) {
#line 694 "src/mir.tr"
        HirBlock* dhb = HirBlock_init();
#line 695 "src/mir.tr"
        ({ __auto_type _ord_t1571 = (((HirStmt*)List_ptr_get(b->defers, di))); List_ptr_append(dhb->stmts, _ord_t1571); });
#line 696 "src/mir.tr"
        lower_stmts(b, dhb);
#line 697 "src/mir.tr"
        di = (di - 1LL);
        _tr_obj_release(dhb, _trdrop_HirBlock);
    }
#line 698 "src/mir.tr"
    b->in_defer = (b->in_defer - 1LL);
}

__attribute__((hot)) MirFunction* lower_function(HirFunction* hf) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 701 "src/mir.tr"
    MirFunction* mf = ((MirFunction*)_tr_obj_alloc(sizeof(MirFunction)));
#line 702 "src/mir.tr"
    TrStr _sfo_t1572 = mf->name;
    mf->name = _tr_str_retain(hf->name);
    _tr_str_release(_sfo_t1572);
#line 703 "src/mir.tr"
    { void* _cfn_t1574 = (void*)((void*)List_TrStr_new()); void* _cfo_t1574 = (void*)(mf->params); mf->params = (List_TrStr*)_cfn_t1574; _tr_ar_coll(_cfo_t1574, ({ static const _TrDropDesc _tdd_t1573 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1573; })); }
#line 704 "src/mir.tr"
    long long pi = 0LL;
#line 705 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 706 "src/mir.tr"
        ({ __auto_type _ord_t1575 = (((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(mf->params, _ord_t1575); });
#line 707 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 708 "src/mir.tr"
    MirBuilder* b = MirBuilder_init();
#line 709 "src/mir.tr"
    b->cur = MirBuilder_new_block(b);
#line 710 "src/mir.tr"
    lower_stmts(b, hf->body);
#line 711 "src/mir.tr"
    if ((!MirBuilder_terminated(b))) {
#line 712 "src/mir.tr"
        lower_defers(b);
#line 713 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 713 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 714 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_make_TReturnVoid());
    }
#line 721 "src/mir.tr"
    long long rbi = 0LL;
#line 722 "src/mir.tr"
    while ((rbi < b->blocks->len)) {
#line 723 "src/mir.tr"
        MirBlock* rblk = ((MirBlock*)List_ptr_get(b->blocks, rbi));
#line 724 "src/mir.tr"
        long long rsi = 0LL;
#line 725 "src/mir.tr"
        while ((rsi < rblk->stmts->len)) {
#line 726 "src/mir.tr"
            __auto_type _t1576 = (*((MirStmt*)List_ptr_get(rblk->stmts, rsi)));
            if (_t1576.tag == MirStmt_MDeclare) {
                __auto_type rv = _t1576.data.MDeclare.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (_t1576.tag == MirStmt_MAssign) {
                __auto_type rv = _t1576.data.MAssign.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (_t1576.tag == MirStmt_MEval) {
                __auto_type rv = _t1576.data.MEval.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            }
#line 730 "src/mir.tr"
            rsi = (rsi + 1LL);
        }
#line 731 "src/mir.tr"
        __auto_type _t1577 = (*rblk->term);
        if (_t1577.tag == MirTerm_TBranch) {
            __auto_type rc = _t1577.data.TBranch.cond;
            collect_raw_borrows(rc, b->unsafe_pinned);
        } else if (_t1577.tag == MirTerm_TReturn) {
            __auto_type rv = _t1577.data.TReturn.value;
            collect_raw_borrows(rv, b->unsafe_pinned);
        } else if (1) {
            __auto_type _ = _t1577;
            /* pass */
        }
#line 735 "src/mir.tr"
        rbi = (rbi + 1LL);
    }
#line 736 "src/mir.tr"
    { void* _cfn_t1580 = (void*)(((List_ptr*)_tr_coll_retain(b->blocks))); void* _cfo_t1580 = (void*)(mf->blocks); mf->blocks = (List_ptr*)_cfn_t1580; _tr_ar_coll(_cfo_t1580, ({ static const _TrDropDesc _tdd_t1578 = {_TR_DK_OBJ, 0, _trdrop_MirBlock}; static const _TrDropDesc _tdd_t1579 = {_TR_DK_LIST_PTR, &_tdd_t1578, 0}; &_tdd_t1579; })); }
#line 737 "src/mir.tr"
    mf->complete = b->complete;
#line 738 "src/mir.tr"
    TrStr _sfo_t1581 = mf->unchecked;
    mf->unchecked = _tr_str_retain(b->unchecked);
    _tr_str_release(_sfo_t1581);
#line 739 "src/mir.tr"
    { void* _cfn_t1584 = (void*)(((List_ptr*)_tr_coll_retain(b->if_bodies))); void* _cfo_t1584 = (void*)(mf->if_bodies); mf->if_bodies = (List_ptr*)_cfn_t1584; _tr_ar_coll(_cfo_t1584, ({ static const _TrDropDesc _tdd_t1582 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t1583 = {_TR_DK_LIST_PTR, &_tdd_t1582, 0}; &_tdd_t1583; })); }
#line 740 "src/mir.tr"
    LiveSet* _cltmp_t1585 = _tr_obj_retain(b->unsafe_pinned);
    _tr_obj_release(mf->unsafe_pinned, _trdrop_LiveSet);
    mf->unsafe_pinned = _cltmp_t1585;
#line 741 "src/mir.tr"
    { void* _cfn_t1588 = (void*)(((List_ptr*)_tr_coll_retain(b->borrows))); void* _cfo_t1588 = (void*)(mf->borrows); mf->borrows = (List_ptr*)_cfn_t1588; _tr_ar_coll(_cfo_t1588, ({ static const _TrDropDesc _tdd_t1586 = {_TR_DK_OBJ, 0, _trdrop_BorrowEdge}; static const _TrDropDesc _tdd_t1587 = {_TR_DK_LIST_PTR, &_tdd_t1586, 0}; &_tdd_t1587; })); }
#line 742 "src/mir.tr"
    { void* _cfn_t1591 = (void*)(((List_ptr*)_tr_coll_retain(b->pwrites))); void* _cfo_t1591 = (void*)(mf->pwrites); mf->pwrites = (List_ptr*)_cfn_t1591; _tr_ar_coll(_cfo_t1591, ({ static const _TrDropDesc _tdd_t1589 = {_TR_DK_OBJ, 0, _trdrop_PWrite}; static const _TrDropDesc _tdd_t1590 = {_TR_DK_LIST_PTR, &_tdd_t1589, 0}; &_tdd_t1590; })); }
#line 746 "src/mir.tr"
    long long hbi = 0LL;
#line 747 "src/mir.tr"
    if ((((unsigned long long)(hf->borrow_borrowers)) == ((unsigned long long)(0LL)))) {
#line 747 "src/mir.tr"
        _tr_obj_release(b, _trdrop_MirBuilder);
        return mf;
    }
#line 748 "src/mir.tr"
    if ((((unsigned long long)(hf->borrow_sources)) == ((unsigned long long)(0LL)))) {
#line 748 "src/mir.tr"
        _tr_obj_release(b, _trdrop_MirBuilder);
        return mf;
    }
#line 749 "src/mir.tr"
    while (((hbi < hf->borrow_borrowers->len) && (hbi < hf->borrow_sources->len))) {
#line 750 "src/mir.tr"
        bool he_dup = false;
#line 751 "src/mir.tr"
        long long hdi = 0LL;
#line 752 "src/mir.tr"
        while ((hdi < mf->borrows->len)) {
#line 753 "src/mir.tr"
            if ((({ __auto_type _ord_t1592 = (((BorrowEdge*)List_ptr_get(mf->borrows, hdi))->borrower); __auto_type _wr = (({ TrStr _cmpa_t1593 = (_ord_t1592); TrStr _cmpb_t1594 = (List_TrStr_get(hf->borrow_borrowers, hbi)); _Bool _cmpr_t1595 = _tr_str_eqv(_cmpa_t1593, _cmpb_t1594); _tr_str_release(_cmpb_t1594); _cmpr_t1595; })); _wr; }) && ({ __auto_type _ord_t1596 = (((BorrowEdge*)List_ptr_get(mf->borrows, hdi))->source); __auto_type _wr = (({ TrStr _cmpa_t1597 = (_ord_t1596); TrStr _cmpb_t1598 = (List_TrStr_get(hf->borrow_sources, hbi)); _Bool _cmpr_t1599 = _tr_str_eqv(_cmpa_t1597, _cmpb_t1598); _tr_str_release(_cmpb_t1598); _cmpr_t1599; })); _wr; }))) {
#line 753 "src/mir.tr"
                he_dup = true;
            }
#line 754 "src/mir.tr"
            hdi = (hdi + 1LL);
        }
#line 755 "src/mir.tr"
        if (he_dup) {
#line 756 "src/mir.tr"
            hbi = (hbi + 1LL);
#line 757 "src/mir.tr"
            continue;
        }
#line 758 "src/mir.tr"
        BorrowEdge* he = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 759 "src/mir.tr"
        TrStr _sfo_t1600 = he->borrower;
        he->borrower = List_TrStr_get(hf->borrow_borrowers, hbi);
        _tr_str_release(_sfo_t1600);
#line 760 "src/mir.tr"
        TrStr _sfo_t1601 = he->source;
        he->source = List_TrStr_get(hf->borrow_sources, hbi);
        _tr_str_release(_sfo_t1601);
#line 761 "src/mir.tr"
        TrStr _sfo_t1602 = he->path;
        he->path = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t1602);
#line 762 "src/mir.tr"
        he->decl_idx = (-1LL);
#line 763 "src/mir.tr"
        he->check_only = false;
#line 764 "src/mir.tr"
        he->via_collection = false;
#line 765 "src/mir.tr"
        he->decl_block = (-1LL);
#line 767 "src/mir.tr"
        List_ptr_append(mf->borrows, _tr_obj_retain(he));
#line 768 "src/mir.tr"
        hbi = (hbi + 1LL);
        _tr_obj_release(he, _trdrop_BorrowEdge);
    }
#line 769 "src/mir.tr"
    _tr_obj_release(b, _trdrop_MirBuilder);
    return mf;
}

__attribute__((hot)) MirProgram* lower_program(HirProgram* hir) {
#line 772 "src/mir.tr"
    MirProgram* mp = MirProgram_init();
#line 773 "src/mir.tr"
    long long i = 0LL;
#line 774 "src/mir.tr"
    while ((i < hir->functions->len)) {
#line 775 "src/mir.tr"
        ({ MirFunction* _ord_t1603 = (lower_function(((HirFunction*)List_ptr_get(hir->functions, i)))); List_ptr_append(mp->functions, _tr_obj_retain(_ord_t1603)); _tr_obj_release(_ord_t1603, _trdrop_MirFunction); });
#line 776 "src/mir.tr"
        i = (i + 1LL);
    }
#line 777 "src/mir.tr"
    return mp;
}

__attribute__((hot)) bool set_contains(List_TrStr* v, TrStr s) {
#line 787 "src/mir.tr"
    long long i = 0LL;
#line 788 "src/mir.tr"
    while ((i < v->len)) {
#line 789 "src/mir.tr"
        if (({ TrStr _cmpa_t1604 = (List_TrStr_get(v, i)); TrStr _cmpb_t1605 = (s); _Bool _cmpr_t1606 = _tr_str_eqv(_cmpa_t1604, _cmpb_t1605); _tr_str_release(_cmpa_t1604); _cmpr_t1606; })) {
#line 789 "src/mir.tr"
            return true;
        }
#line 790 "src/mir.tr"
        i = (i + 1LL);
    }
#line 791 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool set_add(List_TrStr* v, TrStr s) {
#line 794 "src/mir.tr"
    if (set_contains(v, s)) {
#line 794 "src/mir.tr"
        return false;
    }
#line 795 "src/mir.tr"
    List_TrStr_append(v, s);
#line 796 "src/mir.tr"
    return true;
}

__attribute__((hot)) void collect_uses(HirExpr* e, List_TrStr* out) {
#line 800 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 800 "src/mir.tr"
        return;
    }
#line 801 "src/mir.tr"
    __auto_type _t1607 = (*e);
    if (_t1607.tag == HirExpr_EIdent) {
        __auto_type nm = _t1607.data.EIdent.name;
        set_add(out, nm);
    } else if (_t1607.tag == HirExpr_EBinOp) {
        __auto_type l = _t1607.data.EBinOp.left;
__auto_type r = _t1607.data.EBinOp.right;
#line 804 "src/mir.tr"
        collect_uses(l, out);
#line 805 "src/mir.tr"
        collect_uses(r, out);
    } else if (_t1607.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t1607.data.EUnaryOp.expr;
        collect_uses(x, out);
    } else if (_t1607.tag == HirExpr_ECall) {
        __auto_type callee = _t1607.data.ECall.callee;
__auto_type args = _t1607.data.ECall.args;
#line 808 "src/mir.tr"
        collect_uses(callee, out);
#line 809 "src/mir.tr"
        long long i = 0LL;
#line 810 "src/mir.tr"
        while ((i < args->len)) {
#line 811 "src/mir.tr"
            collect_uses(((HirExpr*)List_ptr_get(args, i)), out);
#line 812 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1607.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1607.data.EMethodCall.obj;
__auto_type args = _t1607.data.EMethodCall.args;
#line 814 "src/mir.tr"
        collect_uses(obj, out);
#line 815 "src/mir.tr"
        long long i = 0LL;
#line 816 "src/mir.tr"
        while ((i < args->len)) {
#line 817 "src/mir.tr"
            collect_uses(((HirExpr*)List_ptr_get(args, i)), out);
#line 818 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1607.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1607.data.EPropAccess.obj;
        collect_uses(obj, out);
    } else if (_t1607.tag == HirExpr_EIndex) {
        __auto_type obj = _t1607.data.EIndex.obj;
__auto_type idx = _t1607.data.EIndex._tr_v_index;
#line 821 "src/mir.tr"
        collect_uses(obj, out);
#line 822 "src/mir.tr"
        collect_uses(idx, out);
    } else if (_t1607.tag == HirExpr_ECast) {
        __auto_type x = _t1607.data.ECast.expr;
        collect_uses(x, out);
    } else if (_t1607.tag == HirExpr_EAwait) {
        __auto_type x = _t1607.data.EAwait.expr;
        collect_uses(x, out);
    } else if (_t1607.tag == HirExpr_EIfElse) {
        __auto_type c = _t1607.data.EIfElse.cond;
__auto_type t = _t1607.data.EIfElse.then_e;
__auto_type f = _t1607.data.EIfElse.else_e;
#line 826 "src/mir.tr"
        collect_uses(c, out);
#line 827 "src/mir.tr"
        collect_uses(t, out);
#line 828 "src/mir.tr"
        collect_uses(f, out);
    } else if (1) {
        __auto_type _ = _t1607;
        /* pass */
    }
}

__attribute__((hot)) void collect_raw_borrows(HirExpr* e, LiveSet* out) {
#line 843 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 843 "src/mir.tr"
        return;
    }
#line 844 "src/mir.tr"
    __auto_type _t1608 = (*e);
    if (_t1608.tag == HirExpr_ECast) {
        __auto_type inner = _t1608.data.ECast.expr;
__auto_type ty = _t1608.data.ECast.target_ty;
#line 846 "src/mir.tr"
        if (_tr_str_eqv((ty->name), (_tr_str_lit_len("Pointer", 7LL)))) {
#line 847 "src/mir.tr"
            __auto_type _t1609 = (*inner);
            if (_t1609.tag == HirExpr_EIdent) {
                __auto_type nm = _t1609.data.EIdent.name;
                bool _a = LiveSet_add(out, nm);
            } else if (1) {
                __auto_type _ = _t1609;
                /* pass */
            }
        }
#line 850 "src/mir.tr"
        collect_raw_borrows(inner, out);
    } else if (_t1608.tag == HirExpr_EUnaryOp) {
        __auto_type op = _t1608.data.EUnaryOp.op;
__auto_type inner = _t1608.data.EUnaryOp.expr;
#line 852 "src/mir.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("&", 1LL)))) {
#line 853 "src/mir.tr"
            __auto_type _t1610 = (*inner);
            if (_t1610.tag == HirExpr_EIdent) {
                __auto_type nm = _t1610.data.EIdent.name;
                bool _b = LiveSet_add(out, nm);
            } else if (1) {
                __auto_type _ = _t1610;
                /* pass */
            }
        }
#line 856 "src/mir.tr"
        collect_raw_borrows(inner, out);
    } else if (_t1608.tag == HirExpr_EBinOp) {
        __auto_type l = _t1608.data.EBinOp.left;
__auto_type r = _t1608.data.EBinOp.right;
#line 858 "src/mir.tr"
        collect_raw_borrows(l, out);
#line 859 "src/mir.tr"
        collect_raw_borrows(r, out);
    } else if (_t1608.tag == HirExpr_ECall) {
        __auto_type callee = _t1608.data.ECall.callee;
__auto_type args = _t1608.data.ECall.args;
#line 861 "src/mir.tr"
        collect_raw_borrows(callee, out);
#line 862 "src/mir.tr"
        long long i = 0LL;
#line 863 "src/mir.tr"
        while ((i < args->len)) {
#line 864 "src/mir.tr"
            collect_raw_borrows(((HirExpr*)List_ptr_get(args, i)), out);
#line 865 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1608.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1608.data.EMethodCall.obj;
__auto_type args = _t1608.data.EMethodCall.args;
#line 867 "src/mir.tr"
        collect_raw_borrows(obj, out);
#line 868 "src/mir.tr"
        long long i = 0LL;
#line 869 "src/mir.tr"
        while ((i < args->len)) {
#line 870 "src/mir.tr"
            collect_raw_borrows(((HirExpr*)List_ptr_get(args, i)), out);
#line 871 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1608.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1608.data.EPropAccess.obj;
        collect_raw_borrows(obj, out);
    } else if (_t1608.tag == HirExpr_EIndex) {
        __auto_type obj = _t1608.data.EIndex.obj;
__auto_type idx = _t1608.data.EIndex._tr_v_index;
#line 874 "src/mir.tr"
        collect_raw_borrows(obj, out);
#line 875 "src/mir.tr"
        collect_raw_borrows(idx, out);
    } else if (_t1608.tag == HirExpr_EAwait) {
        __auto_type x = _t1608.data.EAwait.expr;
        collect_raw_borrows(x, out);
    } else if (_t1608.tag == HirExpr_EIfElse) {
        __auto_type c = _t1608.data.EIfElse.cond;
__auto_type t = _t1608.data.EIfElse.then_e;
__auto_type f = _t1608.data.EIfElse.else_e;
#line 878 "src/mir.tr"
        collect_raw_borrows(c, out);
#line 879 "src/mir.tr"
        collect_raw_borrows(t, out);
#line 880 "src/mir.tr"
        collect_raw_borrows(f, out);
    } else if (1) {
        __auto_type _ = _t1608;
        /* pass */
    }
}

__attribute__((hot)) void add_exposed(HirExpr* e, List_TrStr* gen, List_TrStr* kill) {
#line 888 "src/mir.tr"
    List_TrStr* tmp = (void*)List_TrStr_new();
#line 889 "src/mir.tr"
    collect_uses(e, tmp);
#line 890 "src/mir.tr"
    long long i = 0LL;
#line 891 "src/mir.tr"
    while ((i < tmp->len)) {
#line 892 "src/mir.tr"
        if (({ TrStr _at_t1611 = (List_TrStr_get(tmp, i)); __auto_type _wr = ((!set_contains(kill, _at_t1611))); _tr_str_release(_at_t1611); _wr; })) {
#line 892 "src/mir.tr"
            ({ TrStr _at_t1612 = (List_TrStr_get(tmp, i)); set_add(gen, _at_t1612); _tr_str_release(_at_t1612); });
        }
#line 893 "src/mir.tr"
        i = (i + 1LL);
    }
    List_TrStr_free(tmp);
}

__attribute__((hot)) void block_use_def(MirBlock* blk, List_TrStr* gen, List_TrStr* kill) {
#line 898 "src/mir.tr"
    long long i = 0LL;
#line 899 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 900 "src/mir.tr"
        __auto_type _t1613 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t1613.tag == MirStmt_MDeclare) {
            __auto_type p = _t1613.data.MDeclare.place;
__auto_type val = _t1613.data.MDeclare.value;
#line 902 "src/mir.tr"
            add_exposed(val, gen, kill);
#line 903 "src/mir.tr"
            set_add(kill, p);
        } else if (_t1613.tag == MirStmt_MAssign) {
            __auto_type p = _t1613.data.MAssign.place;
__auto_type val = _t1613.data.MAssign.value;
#line 905 "src/mir.tr"
            add_exposed(val, gen, kill);
#line 906 "src/mir.tr"
            set_add(kill, p);
        } else if (_t1613.tag == MirStmt_MEval) {
            __auto_type val = _t1613.data.MEval.value;
            add_exposed(val, gen, kill);
        }
#line 908 "src/mir.tr"
        i = (i + 1LL);
    }
#line 909 "src/mir.tr"
    __auto_type _t1614 = (*blk->term);
    if (_t1614.tag == MirTerm_TBranch) {
        __auto_type cond = _t1614.data.TBranch.cond;
        add_exposed(cond, gen, kill);
    } else if (_t1614.tag == MirTerm_TReturn) {
        __auto_type val = _t1614.data.TReturn.value;
        add_exposed(val, gen, kill);
    } else if (1) {
        __auto_type _ = _t1614;
        /* pass */
    }
}

__attribute__((hot)) void block_succs(MirBlock* blk, List_i64* out) {
#line 915 "src/mir.tr"
    __auto_type _t1615 = (*blk->term);
    if (_t1615.tag == MirTerm_TGoto) {
        __auto_type n = _t1615.data.TGoto.target;
        List_i64_append(out, n);
    } else if (_t1615.tag == MirTerm_TBranch) {
        __auto_type t = _t1615.data.TBranch.t;
__auto_type e = _t1615.data.TBranch.e;
#line 918 "src/mir.tr"
        List_i64_append(out, t);
#line 919 "src/mir.tr"
        List_i64_append(out, e);
    } else if (1) {
        __auto_type _ = _t1615;
        /* pass */
    }
}

__attribute__((hot)) List_ptr* compute_liveness(MirFunction* mf) {
#line 1019 "src/mir.tr"
    long long n = mf->blocks->len;
#line 1020 "src/mir.tr"
    List_ptr* uses = (void*)List_ptr_new();
#line 1021 "src/mir.tr"
    List_ptr* defs = (void*)List_ptr_new();
#line 1022 "src/mir.tr"
    List_ptr* live_in = (void*)List_ptr_new();
#line 1023 "src/mir.tr"
    List_ptr* live_out = (void*)List_ptr_new();
#line 1024 "src/mir.tr"
    long long i = 0LL;
#line 1025 "src/mir.tr"
    while ((i < n)) {
#line 1026 "src/mir.tr"
        LiveSet* u = LiveSet_init();
#line 1027 "src/mir.tr"
        LiveSet* d = LiveSet_init();
#line 1028 "src/mir.tr"
        block_use_def(((MirBlock*)List_ptr_get(mf->blocks, i)), u->items, d->items);
#line 1029 "src/mir.tr"
        List_ptr_append(uses, _tr_obj_retain(u));
#line 1030 "src/mir.tr"
        List_ptr_append(defs, _tr_obj_retain(d));
#line 1031 "src/mir.tr"
        List_ptr_append(live_in, LiveSet_init());
#line 1032 "src/mir.tr"
        List_ptr_append(live_out, LiveSet_init());
#line 1033 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(u, _trdrop_LiveSet);
        _tr_obj_release(d, _trdrop_LiveSet);
    }
#line 1034 "src/mir.tr"
    bool changed = true;
#line 1035 "src/mir.tr"
    while (changed) {
#line 1036 "src/mir.tr"
        changed = false;
#line 1037 "src/mir.tr"
        long long bi = (n - 1LL);
#line 1038 "src/mir.tr"
        while ((bi >= 0LL)) {
#line 1039 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 1040 "src/mir.tr"
            List_i64* sl = (void*)List_i64_new();
#line 1041 "src/mir.tr"
            block_succs(blk, sl);
#line 1042 "src/mir.tr"
            long long si = 0LL;
#line 1043 "src/mir.tr"
            while ((si < sl->len)) {
#line 1044 "src/mir.tr"
                if (({ __auto_type _ord_t1616 = (((LiveSet*)List_ptr_get(live_out, bi))); __auto_type _ord_t1617 = (((LiveSet*)List_ptr_get(live_in, List_i64_get(sl, si)))); __auto_type _wr = (LiveSet_union_in(_ord_t1616, _ord_t1617)); _wr; })) {
#line 1044 "src/mir.tr"
                    changed = true;
                }
#line 1045 "src/mir.tr"
                si = (si + 1LL);
            }
#line 1046 "src/mir.tr"
            if (({ __auto_type _ord_t1618 = (((LiveSet*)List_ptr_get(live_in, bi))); __auto_type _ord_t1619 = (((LiveSet*)List_ptr_get(uses, bi))); __auto_type _wr = (LiveSet_union_in(_ord_t1618, _ord_t1619)); _wr; })) {
#line 1046 "src/mir.tr"
                changed = true;
            }
#line 1047 "src/mir.tr"
            if (({ __auto_type _ord_t1620 = (((LiveSet*)List_ptr_get(live_in, bi))); __auto_type _ord_t1621 = (((LiveSet*)List_ptr_get(live_out, bi))); __auto_type _ord_t1622 = (((LiveSet*)List_ptr_get(defs, bi))); __auto_type _wr = (LiveSet_union_except(_ord_t1620, _ord_t1621, _ord_t1622)); _wr; })) {
#line 1047 "src/mir.tr"
                changed = true;
            }
#line 1048 "src/mir.tr"
            bi = (bi - 1LL);
            List_i64_free(sl);
        }
    }
#line 1049 "src/mir.tr"
    List_ptr_free_obj(uses, _trdrop_LiveSet);
    List_ptr_free_obj(defs, _trdrop_LiveSet);
    List_ptr_free_obj(live_in, _trdrop_LiveSet);
    return live_out;
}

__attribute__((hot)) void collect_moves(HirExpr* e, List_TrStr* out) {
#line 1070 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1070 "src/mir.tr"
        return;
    }
#line 1071 "src/mir.tr"
    __auto_type _t1623 = (*e);
    if (_t1623.tag == HirExpr_EIdent) {
        __auto_type nm = _t1623.data.EIdent.name;
__auto_type ismv = _t1623.data.EIdent.is_move;
#line 1073 "src/mir.tr"
        if (ismv) {
#line 1073 "src/mir.tr"
            set_add(out, nm);
        }
    } else if (_t1623.tag == HirExpr_EBinOp) {
        __auto_type l = _t1623.data.EBinOp.left;
__auto_type r = _t1623.data.EBinOp.right;
#line 1075 "src/mir.tr"
        collect_moves(l, out);
#line 1076 "src/mir.tr"
        collect_moves(r, out);
    } else if (_t1623.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t1623.data.EUnaryOp.expr;
        collect_moves(x, out);
    } else if (_t1623.tag == HirExpr_ECall) {
        __auto_type callee = _t1623.data.ECall.callee;
__auto_type args = _t1623.data.ECall.args;
#line 1079 "src/mir.tr"
        collect_moves(callee, out);
#line 1080 "src/mir.tr"
        long long i = 0LL;
#line 1081 "src/mir.tr"
        while ((i < args->len)) {
#line 1082 "src/mir.tr"
            collect_moves(((HirExpr*)List_ptr_get(args, i)), out);
#line 1083 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1623.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1623.data.EMethodCall.obj;
__auto_type args = _t1623.data.EMethodCall.args;
#line 1085 "src/mir.tr"
        collect_moves(obj, out);
#line 1086 "src/mir.tr"
        long long i = 0LL;
#line 1087 "src/mir.tr"
        while ((i < args->len)) {
#line 1088 "src/mir.tr"
            collect_moves(((HirExpr*)List_ptr_get(args, i)), out);
#line 1089 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1623.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1623.data.EPropAccess.obj;
        collect_moves(obj, out);
    } else if (_t1623.tag == HirExpr_EIndex) {
        __auto_type obj = _t1623.data.EIndex.obj;
__auto_type idx = _t1623.data.EIndex._tr_v_index;
#line 1092 "src/mir.tr"
        collect_moves(obj, out);
#line 1093 "src/mir.tr"
        collect_moves(idx, out);
    } else if (_t1623.tag == HirExpr_ECast) {
        __auto_type x = _t1623.data.ECast.expr;
        collect_moves(x, out);
    } else if (_t1623.tag == HirExpr_EAwait) {
        __auto_type x = _t1623.data.EAwait.expr;
        collect_moves(x, out);
    } else if (_t1623.tag == HirExpr_EIfElse) {
        __auto_type c = _t1623.data.EIfElse.cond;
__auto_type t = _t1623.data.EIfElse.then_e;
__auto_type f = _t1623.data.EIfElse.else_e;
#line 1097 "src/mir.tr"
        collect_moves(c, out);
#line 1098 "src/mir.tr"
        collect_moves(t, out);
#line 1099 "src/mir.tr"
        collect_moves(f, out);
    } else if (1) {
        __auto_type _ = _t1623;
        /* pass */
    }
}

__attribute__((hot)) bool is_free_fn(TrStr n) {
#line 1104 "src/mir.tr"
    return (((((_tr_str_eqv((n), (_tr_str_lit_len("dealloc", 7LL))) || _tr_str_eqv((n), (_tr_str_lit_len("free", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_c_free", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_free", 8LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_str_release", 15LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_str_free", 12LL))));
}

__attribute__((hot)) TrStr free_target(HirExpr* arg) {
#line 1109 "src/mir.tr"
    if ((((unsigned long long)(arg)) == ((unsigned long long)(0LL)))) {
#line 1109 "src/mir.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 1110 "src/mir.tr"
    __auto_type _t1624 = (*arg);
    if (_t1624.tag == HirExpr_EIdent) {
        __auto_type n = _t1624.data.EIdent.name;
        TrStr _trret175 = _tr_str_retain(n);
        return _trret175;
    } else if (_t1624.tag == HirExpr_ECast) {
        __auto_type x = _t1624.data.ECast.expr;
        return free_target(x);
    } else if (1) {
        __auto_type _ = _t1624;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) void collect_frees(HirExpr* e, List_TrStr* out) {
#line 1123 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1123 "src/mir.tr"
        return;
    }
#line 1124 "src/mir.tr"
    __auto_type _t1625 = (*e);
    if (_t1625.tag == HirExpr_ECall) {
        __auto_type callee = _t1625.data.ECall.callee;
__auto_type args = _t1625.data.ECall.args;
#line 1126 "src/mir.tr"
        if ((((unsigned long long)(callee)) != ((unsigned long long)(0LL)))) {
#line 1127 "src/mir.tr"
            __auto_type _t1626 = (*callee);
            if (_t1626.tag == HirExpr_EIdent) {
                __auto_type cn = _t1626.data.EIdent.name;
#line 1129 "src/mir.tr"
                if ((is_free_fn(cn) && (args->len > 0LL))) {
#line 1130 "src/mir.tr"
                    TrStr ft = free_target(((HirExpr*)List_ptr_get(args, 0LL)));
#line 1131 "src/mir.tr"
                    if ((!_tr_str_eqv((ft), (_tr_str_lit_len("", 0LL))))) {
#line 1131 "src/mir.tr"
                        set_add(out, ft);
                    }
                }
            } else if (1) {
                __auto_type _ = _t1626;
                /* pass */
            }
        }
#line 1133 "src/mir.tr"
        collect_frees(callee, out);
#line 1134 "src/mir.tr"
        long long i = 0LL;
#line 1135 "src/mir.tr"
        while ((i < args->len)) {
#line 1136 "src/mir.tr"
            collect_frees(((HirExpr*)List_ptr_get(args, i)), out);
#line 1137 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1625.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1625.data.EMethodCall.obj;
__auto_type m = _t1625.data.EMethodCall.method;
__auto_type args = _t1625.data.EMethodCall.args;
#line 1139 "src/mir.tr"
        if (_tr_str_eqv((m), (_tr_str_lit_len("free", 4LL)))) {
#line 1140 "src/mir.tr"
            __auto_type _t1627 = (*obj);
            if (_t1627.tag == HirExpr_EIdent) {
                __auto_type on = _t1627.data.EIdent.name;
                set_add(out, on);
            } else if (1) {
                __auto_type _ = _t1627;
                /* pass */
            }
        }
#line 1143 "src/mir.tr"
        collect_frees(obj, out);
#line 1144 "src/mir.tr"
        long long j = 0LL;
#line 1145 "src/mir.tr"
        while ((j < args->len)) {
#line 1146 "src/mir.tr"
            collect_frees(((HirExpr*)List_ptr_get(args, j)), out);
#line 1147 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (_t1625.tag == HirExpr_EBinOp) {
        __auto_type l = _t1625.data.EBinOp.left;
__auto_type r = _t1625.data.EBinOp.right;
#line 1149 "src/mir.tr"
        collect_frees(l, out);
#line 1150 "src/mir.tr"
        collect_frees(r, out);
    } else if (_t1625.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t1625.data.EUnaryOp.expr;
        collect_frees(x, out);
    } else if (_t1625.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1625.data.EPropAccess.obj;
        collect_frees(obj, out);
    } else if (_t1625.tag == HirExpr_EIndex) {
        __auto_type obj = _t1625.data.EIndex.obj;
__auto_type idx = _t1625.data.EIndex._tr_v_index;
#line 1154 "src/mir.tr"
        collect_frees(obj, out);
#line 1155 "src/mir.tr"
        collect_frees(idx, out);
    } else if (_t1625.tag == HirExpr_ECast) {
        __auto_type x = _t1625.data.ECast.expr;
        collect_frees(x, out);
    } else if (_t1625.tag == HirExpr_EAwait) {
        __auto_type x = _t1625.data.EAwait.expr;
        collect_frees(x, out);
    } else if (1) {
        __auto_type _ = _t1625;
        /* pass */
    }
}

__attribute__((hot)) void block_gen_own(MirBlock* blk, List_TrStr* out) {
#line 1162 "src/mir.tr"
    long long i = 0LL;
#line 1163 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1164 "src/mir.tr"
        __auto_type _t1628 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t1628.tag == MirStmt_MDeclare) {
            __auto_type p = _t1628.data.MDeclare.place;
            set_add(out, p);
        } else if (_t1628.tag == MirStmt_MAssign) {
            __auto_type p = _t1628.data.MAssign.place;
            set_add(out, p);
        } else if (_t1628.tag == MirStmt_MEval) {
            __auto_type _ = _t1628.data.MEval.value;
            /* pass */
        }
#line 1168 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void block_moves(MirBlock* blk, List_TrStr* out) {
#line 1172 "src/mir.tr"
    long long i = 0LL;
#line 1173 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1174 "src/mir.tr"
        __auto_type _t1629 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t1629.tag == MirStmt_MDeclare) {
            __auto_type val = _t1629.data.MDeclare.value;
#line 1176 "src/mir.tr"
            collect_moves(val, out);
#line 1177 "src/mir.tr"
            collect_frees(val, out);
        } else if (_t1629.tag == MirStmt_MAssign) {
            __auto_type val = _t1629.data.MAssign.value;
#line 1179 "src/mir.tr"
            collect_moves(val, out);
#line 1180 "src/mir.tr"
            collect_frees(val, out);
        } else if (_t1629.tag == MirStmt_MEval) {
            __auto_type val = _t1629.data.MEval.value;
#line 1182 "src/mir.tr"
            collect_moves(val, out);
#line 1183 "src/mir.tr"
            collect_frees(val, out);
        }
#line 1184 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1185 "src/mir.tr"
    __auto_type _t1630 = (*blk->term);
    if (_t1630.tag == MirTerm_TBranch) {
        __auto_type cond = _t1630.data.TBranch.cond;
        collect_moves(cond, out);
    } else if (_t1630.tag == MirTerm_TReturn) {
        __auto_type val = _t1630.data.TReturn.value;
#line 1188 "src/mir.tr"
        collect_moves(val, out);
#line 1192 "src/mir.tr"
        if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 1193 "src/mir.tr"
            __auto_type _t1631 = (*val);
            if (_t1631.tag == HirExpr_EIdent) {
                __auto_type rnm = _t1631.data.EIdent.name;
                set_add(out, rnm);
            } else if (1) {
                __auto_type _ = _t1631;
                /* pass */
            }
        }
    } else if (1) {
        __auto_type _ = _t1630;
        /* pass */
    }
}

__attribute__((hot)) void preds_of(MirFunction* mf, long long b, List_i64* out) {
#line 1200 "src/mir.tr"
    long long i = 0LL;
#line 1201 "src/mir.tr"
    while ((i < mf->blocks->len)) {
#line 1202 "src/mir.tr"
        List_i64* sl = (void*)List_i64_new();
#line 1203 "src/mir.tr"
        block_succs(((MirBlock*)List_ptr_get(mf->blocks, i)), sl);
#line 1204 "src/mir.tr"
        long long j = 0LL;
#line 1205 "src/mir.tr"
        while ((j < sl->len)) {
#line 1206 "src/mir.tr"
            if ((List_i64_get(sl, j) == b)) {
#line 1206 "src/mir.tr"
                List_i64_append(out, i);
            }
#line 1207 "src/mir.tr"
            j = (j + 1LL);
        }
#line 1208 "src/mir.tr"
        i = (i + 1LL);
        List_i64_free(sl);
    }
}

__attribute__((hot)) List_ptr* compute_drops(MirFunction* mf, List_ptr* live_out) {
#line 1212 "src/mir.tr"
    long long n = mf->blocks->len;
#line 1213 "src/mir.tr"
    List_ptr* gen = (void*)List_ptr_new();
#line 1214 "src/mir.tr"
    List_ptr* kill = (void*)List_ptr_new();
#line 1215 "src/mir.tr"
    List_ptr* own_out = (void*)List_ptr_new();
#line 1216 "src/mir.tr"
    LiveSet* universe = LiveSet_init();
#line 1217 "src/mir.tr"
    long long i = 0LL;
#line 1218 "src/mir.tr"
    while ((i < n)) {
#line 1219 "src/mir.tr"
        LiveSet* g = LiveSet_init();
#line 1220 "src/mir.tr"
        LiveSet* k = LiveSet_init();
#line 1221 "src/mir.tr"
        block_gen_own(((MirBlock*)List_ptr_get(mf->blocks, i)), g->items);
#line 1222 "src/mir.tr"
        block_moves(((MirBlock*)List_ptr_get(mf->blocks, i)), k->items);
#line 1223 "src/mir.tr"
        List_ptr_append(gen, _tr_obj_retain(g));
#line 1224 "src/mir.tr"
        List_ptr_append(kill, _tr_obj_retain(k));
#line 1225 "src/mir.tr"
        bool _u = LiveSet_union_in(universe, g);
#line 1226 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(g, _trdrop_LiveSet);
        _tr_obj_release(k, _trdrop_LiveSet);
    }
#line 1228 "src/mir.tr"
    i = 0LL;
#line 1229 "src/mir.tr"
    while ((i < n)) {
#line 1230 "src/mir.tr"
        List_ptr_append(own_out, LiveSet_clone(universe));
#line 1231 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1232 "src/mir.tr"
    bool changed = true;
#line 1233 "src/mir.tr"
    while (changed) {
#line 1234 "src/mir.tr"
        changed = false;
#line 1235 "src/mir.tr"
        long long b = 0LL;
#line 1236 "src/mir.tr"
        while ((b < n)) {
#line 1237 "src/mir.tr"
            List_i64* preds = (void*)List_i64_new();
#line 1238 "src/mir.tr"
            preds_of(mf, b, preds);
#line 1239 "src/mir.tr"
            LiveSet* own_in = LiveSet_init();
#line 1240 "src/mir.tr"
            if ((preds->len > 0LL)) {
#line 1241 "src/mir.tr"
                LiveSet* _cltmp_t1632 = LiveSet_clone(((LiveSet*)List_ptr_get(own_out, List_i64_get(preds, 0LL))));
                _tr_obj_release(own_in, _trdrop_LiveSet);
                own_in = _cltmp_t1632;
#line 1242 "src/mir.tr"
                long long pi = 1LL;
#line 1243 "src/mir.tr"
                while ((pi < preds->len)) {
#line 1244 "src/mir.tr"
                    LiveSet_retain_common(own_in, ((LiveSet*)List_ptr_get(own_out, List_i64_get(preds, pi))));
#line 1245 "src/mir.tr"
                    pi = (pi + 1LL);
                }
            }
#line 1246 "src/mir.tr"
            bool _g = LiveSet_union_in(own_in, ((LiveSet*)List_ptr_get(gen, b)));
#line 1250 "src/mir.tr"
            LiveSet* owned_b = LiveSet_minus(own_in, ((LiveSet*)List_ptr_get(kill, b)));
#line 1251 "src/mir.tr"
            LiveSet* new_oo = LiveSet_clone(owned_b);
#line 1252 "src/mir.tr"
            LiveSet_retain_common(new_oo, ((LiveSet*)List_ptr_get(live_out, b)));
#line 1253 "src/mir.tr"
            if ((!LiveSet_equals(new_oo, ((LiveSet*)List_ptr_get(own_out, b))))) {
#line 1254 "src/mir.tr"
                changed = true;
#line 1255 "src/mir.tr"
                LiveSet_set_to(((LiveSet*)List_ptr_get(own_out, b)), new_oo);
            }
#line 1256 "src/mir.tr"
            b = (b + 1LL);
            _tr_obj_release(own_in, _trdrop_LiveSet);
            _tr_obj_release(owned_b, _trdrop_LiveSet);
            _tr_obj_release(new_oo, _trdrop_LiveSet);
            List_i64_free(preds);
        }
    }
#line 1258 "src/mir.tr"
    List_ptr* drops = (void*)List_ptr_new();
#line 1259 "src/mir.tr"
    i = 0LL;
#line 1260 "src/mir.tr"
    while ((i < n)) {
#line 1261 "src/mir.tr"
        List_i64* preds2 = (void*)List_i64_new();
#line 1262 "src/mir.tr"
        preds_of(mf, i, preds2);
#line 1263 "src/mir.tr"
        LiveSet* own_in2 = LiveSet_init();
#line 1264 "src/mir.tr"
        if ((preds2->len > 0LL)) {
#line 1265 "src/mir.tr"
            LiveSet* _cltmp_t1633 = LiveSet_clone(((LiveSet*)List_ptr_get(own_out, List_i64_get(preds2, 0LL))));
            _tr_obj_release(own_in2, _trdrop_LiveSet);
            own_in2 = _cltmp_t1633;
#line 1266 "src/mir.tr"
            long long pj = 1LL;
#line 1267 "src/mir.tr"
            while ((pj < preds2->len)) {
#line 1268 "src/mir.tr"
                LiveSet_retain_common(own_in2, ((LiveSet*)List_ptr_get(own_out, List_i64_get(preds2, pj))));
#line 1269 "src/mir.tr"
                pj = (pj + 1LL);
            }
        }
#line 1270 "src/mir.tr"
        bool _g2 = LiveSet_union_in(own_in2, ((LiveSet*)List_ptr_get(gen, i)));
#line 1271 "src/mir.tr"
        LiveSet* owned_i = LiveSet_minus(own_in2, ((LiveSet*)List_ptr_get(kill, i)));
#line 1272 "src/mir.tr"
        LiveSet* dead_i = LiveSet_minus(owned_i, ((LiveSet*)List_ptr_get(live_out, i)));
#line 1273 "src/mir.tr"
        List_ptr_append(drops, LiveSet_minus(dead_i, mf->unsafe_pinned));
#line 1274 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(own_in2, _trdrop_LiveSet);
        _tr_obj_release(owned_i, _trdrop_LiveSet);
        _tr_obj_release(dead_i, _trdrop_LiveSet);
        List_i64_free(preds2);
    }
#line 1275 "src/mir.tr"
    List_ptr_free_obj(gen, _trdrop_LiveSet);
    List_ptr_free_obj(kill, _trdrop_LiveSet);
    List_ptr_free_obj(own_out, _trdrop_LiveSet);
    _tr_obj_release(universe, _trdrop_LiveSet);
    return drops;
}

__attribute__((hot)) long long last_use_in_block(MirBlock* blk, TrStr name) {
#line 1292 "src/mir.tr"
    long long last = (-1LL);
#line 1293 "src/mir.tr"
    long long si = 0LL;
#line 1294 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 1295 "src/mir.tr"
        List_TrStr* tmp = (void*)List_TrStr_new();
#line 1296 "src/mir.tr"
        __auto_type _t1634 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t1634.tag == MirStmt_MDeclare) {
            __auto_type val = _t1634.data.MDeclare.value;
            collect_uses(val, tmp);
        } else if (_t1634.tag == MirStmt_MAssign) {
            __auto_type val = _t1634.data.MAssign.value;
            collect_uses(val, tmp);
        } else if (_t1634.tag == MirStmt_MEval) {
            __auto_type val = _t1634.data.MEval.value;
            collect_uses(val, tmp);
        }
#line 1300 "src/mir.tr"
        if (set_contains(tmp, name)) {
#line 1300 "src/mir.tr"
            last = si;
        }
#line 1301 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(tmp);
    }
#line 1302 "src/mir.tr"
    List_TrStr* tt = (void*)List_TrStr_new();
#line 1303 "src/mir.tr"
    __auto_type _t1635 = (*blk->term);
    if (_t1635.tag == MirTerm_TBranch) {
        __auto_type cond = _t1635.data.TBranch.cond;
        collect_uses(cond, tt);
    } else if (_t1635.tag == MirTerm_TReturn) {
        __auto_type val = _t1635.data.TReturn.value;
        collect_uses(val, tt);
    } else if (1) {
        __auto_type _ = _t1635;
        /* pass */
    }
#line 1307 "src/mir.tr"
    if (set_contains(tt, name)) {
#line 1307 "src/mir.tr"
        last = blk->stmts->len;
    }
#line 1308 "src/mir.tr"
    List_TrStr_free(tt);
    return last;
}

__attribute__((hot)) List_bool* compute_borrow_outlives(MirFunction* mf, List_ptr* live_out) {
#line 1311 "src/mir.tr"
    List_bool* out = (void*)List_bool_new();
#line 1312 "src/mir.tr"
    long long i = 0LL;
#line 1313 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1314 "src/mir.tr"
        BorrowEdge* edge = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1315 "src/mir.tr"
        bool proven = true;
#line 1317 "src/mir.tr"
        long long bi = 0LL;
#line 1318 "src/mir.tr"
        while ((bi < mf->blocks->len)) {
#line 1319 "src/mir.tr"
            LiveSet* lo = ((LiveSet*)List_ptr_get(live_out, bi));
#line 1320 "src/mir.tr"
            if ((({ TrStr _apt_t1636 = _tr_str_retain(edge->borrower); __auto_type _wr = (LiveSet_has(lo, _apt_t1636)); _tr_str_release(_apt_t1636); _wr; }) && ({ TrStr _apt_t1637 = _tr_str_retain(edge->source); __auto_type _wr = ((!LiveSet_has(lo, _apt_t1637))); _tr_str_release(_apt_t1637); _wr; }))) {
#line 1321 "src/mir.tr"
                proven = false;
            }
#line 1322 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 1328 "src/mir.tr"
        long long db = edge->decl_block;
#line 1329 "src/mir.tr"
        if (((db >= 0LL) && (db < mf->blocks->len))) {
#line 1330 "src/mir.tr"
            if (({ __auto_type _ord_t1638 = (((LiveSet*)List_ptr_get(live_out, db))); __auto_type _ord_t1639 = (edge->source); __auto_type _wr = ((!LiveSet_has(_ord_t1638, _ord_t1639))); _wr; })) {
#line 1331 "src/mir.tr"
                MirBlock* dblk = ((MirBlock*)List_ptr_get(mf->blocks, db));
#line 1332 "src/mir.tr"
                long long src_last = ({ TrStr _apt_t1640 = _tr_str_retain(edge->source); __auto_type _wr = (last_use_in_block(dblk, _apt_t1640)); _tr_str_release(_apt_t1640); _wr; });
#line 1333 "src/mir.tr"
                long long bor_last = ({ TrStr _apt_t1641 = _tr_str_retain(edge->borrower); __auto_type _wr = (last_use_in_block(dblk, _apt_t1641)); _tr_str_release(_apt_t1641); _wr; });
#line 1334 "src/mir.tr"
                if (({ __auto_type _ord_t1642 = (((LiveSet*)List_ptr_get(live_out, db))); __auto_type _ord_t1643 = (edge->borrower); __auto_type _wr = (LiveSet_has(_ord_t1642, _ord_t1643)); _wr; })) {
#line 1335 "src/mir.tr"
                    bor_last = (dblk->stmts->len + 1LL);
                }
#line 1336 "src/mir.tr"
                if ((bor_last > src_last)) {
#line 1337 "src/mir.tr"
                    proven = false;
                }
            }
        }
#line 1338 "src/mir.tr"
        List_bool_append(out, proven);
#line 1339 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1340 "src/mir.tr"
    return out;
}

__attribute__((hot)) bool is_if_body(MirFunction* mf, HirBlock* hb) {
#line 1350 "src/mir.tr"
    long long i = 0LL;
#line 1351 "src/mir.tr"
    while ((i < mf->if_bodies->len)) {
#line 1352 "src/mir.tr"
        if ((((unsigned long long)(((HirBlock*)List_ptr_get(mf->if_bodies, i)))) == ((unsigned long long)(hb)))) {
#line 1352 "src/mir.tr"
            return true;
        }
#line 1353 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1354 "src/mir.tr"
    return false;
}

__attribute__((hot)) DropSite* site_for(List_ptr* out, HirBlock* hb) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1358 "src/mir.tr"
    long long i = 0LL;
#line 1359 "src/mir.tr"
    while ((i < out->len)) {
#line 1360 "src/mir.tr"
        if ((((unsigned long long)(((DropSite*)List_ptr_get(out, i))->hir_block)) == ((unsigned long long)(hb)))) {
#line 1360 "src/mir.tr"
            return _tr_obj_retain(((DropSite*)List_ptr_get(out, i)));
        }
#line 1361 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1362 "src/mir.tr"
    DropSite* s = ((DropSite*)_tr_obj_alloc(sizeof(DropSite)));
#line 1363 "src/mir.tr"
    HirBlock* _cltmp_t1644 = _tr_obj_retain(hb);
    _tr_obj_release(s->hir_block, _trdrop_HirBlock);
    s->hir_block = _cltmp_t1644;
#line 1364 "src/mir.tr"
    { void* _cfn_t1646 = (void*)((void*)List_TrStr_new()); void* _cfo_t1646 = (void*)(s->places); s->places = (List_TrStr*)_cfn_t1646; _tr_ar_coll(_cfo_t1646, ({ static const _TrDropDesc _tdd_t1645 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1645; })); }
#line 1365 "src/mir.tr"
    List_ptr_append(out, _tr_obj_retain(s));
#line 1366 "src/mir.tr"
    return s;
}

__attribute__((hot)) List_TrStr* mir_proven_borrows(HirFunction* hf) {
#line 1374 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1375 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1376 "src/mir.tr"
    if ((!mf->complete)) {
#line 1376 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1377 "src/mir.tr"
    if ((mf->borrows->len == 0LL)) {
#line 1377 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1378 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 1379 "src/mir.tr"
    List_bool* outl = compute_borrow_outlives(mf, live);
#line 1380 "src/mir.tr"
    long long i = 0LL;
#line 1381 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1382 "src/mir.tr"
        BorrowEdge* edge = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1386 "src/mir.tr"
        bool proven = List_bool_get(outl, i);
#line 1387 "src/mir.tr"
        if (edge->check_only) {
#line 1387 "src/mir.tr"
            proven = false;
        }
#line 1393 "src/mir.tr"
        if ((proven && edge->via_collection)) {
#line 1394 "src/mir.tr"
            long long bn = 0LL;
#line 1395 "src/mir.tr"
            while ((bn < mf->blocks->len)) {
#line 1396 "src/mir.tr"
                MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1397 "src/mir.tr"
                LiveSet* lo = ((LiveSet*)List_ptr_get(live, bn));
#line 1398 "src/mir.tr"
                long long si = 0LL;
#line 1399 "src/mir.tr"
                while ((si < blk->stmts->len)) {
#line 1400 "src/mir.tr"
                    bool is_creation = false;
#line 1401 "src/mir.tr"
                    __auto_type _t1647 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
                    if (_t1647.tag == MirStmt_MDeclare) {
                        __auto_type dn = _t1647.data.MDeclare.place;
#line 1403 "src/mir.tr"
                        if (_tr_str_eqv((dn), (edge->borrower))) {
#line 1403 "src/mir.tr"
                            is_creation = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t1647;
                        /* pass */
                    }
#line 1405 "src/mir.tr"
                    if ((!is_creation)) {
#line 1406 "src/mir.tr"
                        List_TrStr* uses = (void*)List_TrStr_new();
#line 1407 "src/mir.tr"
                        __auto_type _t1648 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
                        if (_t1648.tag == MirStmt_MDeclare) {
                            __auto_type val = _t1648.data.MDeclare.value;
                            collect_uses(val, uses);
                        } else if (_t1648.tag == MirStmt_MAssign) {
                            __auto_type ap = _t1648.data.MAssign.place;
__auto_type val = _t1648.data.MAssign.value;
#line 1410 "src/mir.tr"
                            collect_uses(val, uses);
#line 1411 "src/mir.tr"
                            if (_tr_str_eqv((ap), (edge->source))) {
#line 1411 "src/mir.tr"
                                ({ TrStr _apt_t1649 = _tr_str_retain(edge->source); set_add(uses, _apt_t1649); _tr_str_release(_apt_t1649); });
                            }
                        } else if (_t1648.tag == MirStmt_MEval) {
                            __auto_type val = _t1648.data.MEval.value;
                            collect_uses(val, uses);
                        }
#line 1413 "src/mir.tr"
                        if (({ __auto_type _ord_t1651 = (mf->pwrites); TrStr _apt_t1650 = _tr_str_retain(edge->source); TrStr _apt_t1652 = _tr_str_retain(edge->path); __auto_type _wr = (_pwrite_hits(_ord_t1651, bn, si, _apt_t1650, _apt_t1652)); _tr_str_release(_apt_t1650); _tr_str_release(_apt_t1652); _wr; })) {
#line 1413 "src/mir.tr"
                            ({ TrStr _apt_t1653 = _tr_str_retain(edge->source); set_add(uses, _apt_t1653); _tr_str_release(_apt_t1653); });
                        }
#line 1414 "src/mir.tr"
                        if ((({ TrStr _apt_t1654 = _tr_str_retain(edge->source); __auto_type _wr = (set_contains(uses, _apt_t1654)); _tr_str_release(_apt_t1654); _wr; }) && ({ TrStr _apt_t1655 = _tr_str_retain(edge->borrower); __auto_type _wr = (borrower_live_after(blk, si, _apt_t1655, lo)); _tr_str_release(_apt_t1655); _wr; }))) {
#line 1415 "src/mir.tr"
                            proven = false;
                        }
                        List_TrStr_free(uses);
                    }
#line 1416 "src/mir.tr"
                    si = (si + 1LL);
                }
#line 1417 "src/mir.tr"
                bn = (bn + 1LL);
            }
        }
#line 1418 "src/mir.tr"
        if (proven) {
#line 1419 "src/mir.tr"
            ({ TrStr _apt_t1656 = _tr_str_retain(edge->borrower); List_TrStr_append(out, _apt_t1656); _tr_str_release(_apt_t1656); });
        }
#line 1420 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1421 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    if (outl) { _tr_free(outl->data); _tr_free(outl); }
    return out;
}

__attribute__((hot)) bool _pwrite_hits(List_ptr* pws, long long blk, long long idx, TrStr root, TrStr bpath) {
#line 1424 "src/mir.tr"
    long long i = 0LL;
#line 1425 "src/mir.tr"
    while ((i < pws->len)) {
#line 1426 "src/mir.tr"
        PWrite* w = ((PWrite*)List_ptr_get(pws, i));
#line 1427 "src/mir.tr"
        if (((((w->block == blk) && (w->idx == idx)) && _tr_str_eqv((w->root), (root))) && ({ TrStr _apt_t1657 = _tr_str_retain(w->path); __auto_type _wr = (_pl_overlap(_apt_t1657, bpath)); _tr_str_release(_apt_t1657); _wr; }))) {
#line 1427 "src/mir.tr"
            return true;
        }
#line 1428 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1429 "src/mir.tr"
    return false;
}

__attribute__((hot)) List_bool* _reach_from(MirFunction* mf, long long start) {
#line 1434 "src/mir.tr"
    List_bool* seen = (void*)List_bool_new();
#line 1435 "src/mir.tr"
    long long k = 0LL;
#line 1436 "src/mir.tr"
    while ((k < mf->blocks->len)) {
#line 1437 "src/mir.tr"
        List_bool_append(seen, false);
#line 1438 "src/mir.tr"
        k = (k + 1LL);
    }
#line 1439 "src/mir.tr"
    List_i64* work = (void*)List_i64_new();
#line 1440 "src/mir.tr"
    List_i64_append(work, start);
#line 1441 "src/mir.tr"
    bool first = true;
#line 1442 "src/mir.tr"
    while ((work->len > 0LL)) {
#line 1443 "src/mir.tr"
        long long cur = List_i64_get(work, (work->len - 1LL));
#line 1444 "src/mir.tr"
        List_i64_pop(work);
#line 1445 "src/mir.tr"
        List_i64* succ = (void*)List_i64_new();
#line 1446 "src/mir.tr"
        __auto_type _t1658 = (*((MirBlock*)List_ptr_get(mf->blocks, cur))->term);
        if (_t1658.tag == MirTerm_TGoto) {
            __auto_type t = _t1658.data.TGoto.target;
            List_i64_append(succ, t);
        } else if (_t1658.tag == MirTerm_TBranch) {
            __auto_type t2 = _t1658.data.TBranch.t;
__auto_type e2 = _t1658.data.TBranch.e;
#line 1449 "src/mir.tr"
            List_i64_append(succ, t2);
#line 1450 "src/mir.tr"
            List_i64_append(succ, e2);
        } else if (1) {
            __auto_type _ = _t1658;
            /* pass */
        }
#line 1452 "src/mir.tr"
        long long si = 0LL;
#line 1453 "src/mir.tr"
        while ((si < succ->len)) {
#line 1454 "src/mir.tr"
            long long nx = List_i64_get(succ, si);
#line 1455 "src/mir.tr"
            if ((((nx >= 0LL) && (nx < seen->len)) && (!List_bool_get(seen, nx)))) {
#line 1456 "src/mir.tr"
                List_bool_set(seen, nx, true);
#line 1457 "src/mir.tr"
                List_i64_append(work, nx);
            }
#line 1458 "src/mir.tr"
            si = (si + 1LL);
        }
        if (succ) { _tr_free(succ->data); _tr_free(succ); }
    }
#line 1459 "src/mir.tr"
    if (work) { _tr_free(work->data); _tr_free(work); }
    return seen;
}

__attribute__((hot)) long long _decl_index(MirBlock* blk, TrStr name) {
#line 1463 "src/mir.tr"
    long long i = 0LL;
#line 1464 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1465 "src/mir.tr"
        __auto_type _t1659 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t1659.tag == MirStmt_MDeclare) {
            __auto_type dn = _t1659.data.MDeclare.place;
#line 1467 "src/mir.tr"
            if (_tr_str_eqv((dn), (name))) {
#line 1467 "src/mir.tr"
                long long _trret176 = i;
                return _trret176;
            }
        } else if (1) {
            __auto_type _ = _t1659;
            /* pass */
        }
#line 1469 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1470 "src/mir.tr"
    return (-1LL);
}

__attribute__((hot)) bool borrower_live_after(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo) {
#line 1477 "src/mir.tr"
    long long si = (after_idx + 1LL);
#line 1478 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 1479 "src/mir.tr"
        List_TrStr* uses = (void*)List_TrStr_new();
#line 1480 "src/mir.tr"
        __auto_type _t1660 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t1660.tag == MirStmt_MDeclare) {
            __auto_type val = _t1660.data.MDeclare.value;
            collect_uses(val, uses);
        } else if (_t1660.tag == MirStmt_MAssign) {
            __auto_type val = _t1660.data.MAssign.value;
            collect_uses(val, uses);
        } else if (_t1660.tag == MirStmt_MEval) {
            __auto_type val = _t1660.data.MEval.value;
            collect_uses(val, uses);
        }
#line 1484 "src/mir.tr"
        if (set_contains(uses, name)) {
#line 1484 "src/mir.tr"
            List_TrStr_free(uses);
            return true;
        }
#line 1485 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(uses);
    }
#line 1486 "src/mir.tr"
    List_TrStr* tu = (void*)List_TrStr_new();
#line 1487 "src/mir.tr"
    __auto_type _t1661 = (*blk->term);
    if (_t1661.tag == MirTerm_TBranch) {
        __auto_type cond = _t1661.data.TBranch.cond;
        collect_uses(cond, tu);
    } else if (_t1661.tag == MirTerm_TReturn) {
        __auto_type val = _t1661.data.TReturn.value;
        collect_uses(val, tu);
    } else if (1) {
        __auto_type _ = _t1661;
        /* pass */
    }
#line 1491 "src/mir.tr"
    if (set_contains(tu, name)) {
#line 1491 "src/mir.tr"
        List_TrStr_free(tu);
        return true;
    }
#line 1492 "src/mir.tr"
    List_TrStr_free(tu);
    return LiveSet_has(lo, name);
}

__attribute__((hot)) bool _borrow_live_at_creation(MirFunction* mf, List_ptr* live, BorrowEdge* a, BorrowEdge* c) {
#line 1497 "src/mir.tr"
    if (((((a->decl_block < 0LL) || (a->decl_block >= mf->blocks->len)) || (c->decl_block < 0LL)) || (c->decl_block >= mf->blocks->len))) {
#line 1497 "src/mir.tr"
        return false;
    }
#line 1498 "src/mir.tr"
    List_bool* reach = _reach_from(mf, a->decl_block);
#line 1499 "src/mir.tr"
    if ((!List_bool_get(reach, c->decl_block))) {
#line 1499 "src/mir.tr"
        if (reach) { _tr_free(reach->data); _tr_free(reach); }
        return false;
    }
#line 1500 "src/mir.tr"
    MirBlock* cblk = ((MirBlock*)List_ptr_get(mf->blocks, c->decl_block));
#line 1501 "src/mir.tr"
    long long cidx = c->decl_idx;
#line 1502 "src/mir.tr"
    if ((cidx < 0LL)) {
#line 1502 "src/mir.tr"
        cidx = ({ TrStr _apt_t1662 = _tr_str_retain(c->borrower); __auto_type _wr = (_decl_index(cblk, _apt_t1662)); _tr_str_release(_apt_t1662); _wr; });
    }
#line 1503 "src/mir.tr"
    if ((cidx < 0LL)) {
#line 1503 "src/mir.tr"
        if (reach) { _tr_free(reach->data); _tr_free(reach); }
        return false;
    }
#line 1504 "src/mir.tr"
    bool _trret177 = ({ TrStr _apt_t1663 = _tr_str_retain(a->borrower); __auto_type _wr = (borrower_live_after(cblk, (cidx - 1LL), _apt_t1663, ((LiveSet*)List_ptr_get(live, c->decl_block)))); _tr_str_release(_apt_t1663); _wr; });
    if (reach) { _tr_free(reach->data); _tr_free(reach); }
    return _trret177;
}

__attribute__((hot)) TrStr mir_unchecked_kind(HirFunction* hf) {
#line 1513 "src/mir.tr"
    return _tr_str_retain(lower_function(hf)->unchecked);
}

__attribute__((hot)) List_TrStr* mir_borrow_conflicts(HirFunction* hf, TrMap* mutating_methods) {
#line 1516 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1517 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1520 "src/mir.tr"
    if ((!_tr_str_eqv((mf->unchecked), (_tr_str_lit_len("", 0LL))))) {
#line 1520 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1521 "src/mir.tr"
    if ((mf->borrows->len == 0LL)) {
#line 1521 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1522 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 1529 "src/mir.tr"
    long long k = 0LL;
#line 1530 "src/mir.tr"
    while ((k < mf->borrows->len)) {
#line 1531 "src/mir.tr"
        BorrowEdge* be = ((BorrowEdge*)List_ptr_get(mf->borrows, k));
#line 1533 "src/mir.tr"
        List_bool* be_reach = (void*)List_bool_new();
#line 1534 "src/mir.tr"
        long long be_didx = (-1LL);
#line 1535 "src/mir.tr"
        if (((be->decl_block >= 0LL) && (be->decl_block < mf->blocks->len))) {
#line 1536 "src/mir.tr"
            be_reach = _reach_from(mf, be->decl_block);
#line 1537 "src/mir.tr"
            be_didx = be->decl_idx;
#line 1538 "src/mir.tr"
            if ((be_didx < 0LL)) {
#line 1538 "src/mir.tr"
                be_didx = ({ __auto_type _ord_t1665 = (((MirBlock*)List_ptr_get(mf->blocks, be->decl_block))); TrStr _apt_t1664 = _tr_str_retain(be->borrower); __auto_type _wr = (_decl_index(_ord_t1665, _apt_t1664)); _tr_str_release(_apt_t1664); _wr; });
            }
        }
#line 1539 "src/mir.tr"
        long long bn = 0LL;
#line 1540 "src/mir.tr"
        while ((bn < mf->blocks->len)) {
#line 1541 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1542 "src/mir.tr"
            LiveSet* lo = ((LiveSet*)List_ptr_get(live, bn));
#line 1543 "src/mir.tr"
            long long si = 0LL;
#line 1544 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 1545 "src/mir.tr"
                MirStmt* stmt = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 1546 "src/mir.tr"
                bool after_creation = true;
#line 1547 "src/mir.tr"
                if (((be_reach->len > 0LL) && (be_didx >= 0LL))) {
#line 1548 "src/mir.tr"
                    after_creation = List_bool_get(be_reach, bn);
#line 1549 "src/mir.tr"
                    if (((bn == be->decl_block) && (si > be_didx))) {
#line 1549 "src/mir.tr"
                        after_creation = true;
                    }
                }
#line 1550 "src/mir.tr"
                if ((!after_creation)) {
#line 1551 "src/mir.tr"
                    si = (si + 1LL);
#line 1552 "src/mir.tr"
                    continue;
                }
#line 1553 "src/mir.tr"
                TrStr invalid_desc = _tr_str_lit_len("", 0LL);
#line 1554 "src/mir.tr"
                HirExpr* sval = ((HirExpr*)(0LL));
#line 1555 "src/mir.tr"
                __auto_type _t1666 = (*stmt);
                if (_t1666.tag == MirStmt_MAssign) {
                    __auto_type wp = _t1666.data.MAssign.place;
__auto_type wv = _t1666.data.MAssign.value;
#line 1557 "src/mir.tr"
                    sval = wv;
#line 1558 "src/mir.tr"
                    if (_tr_str_eqv((wp), (be->source))) {
#line 1558 "src/mir.tr"
                        TrStr _strtmp_t1667 = _tr_str_lit_len("assign to", 9LL);
                        _tr_str_release(invalid_desc);
                        invalid_desc = _strtmp_t1667;
                    }
                } else if (_t1666.tag == MirStmt_MDeclare) {
                    __auto_type dv = _t1666.data.MDeclare.value;
                    sval = dv;
                } else if (_t1666.tag == MirStmt_MEval) {
                    __auto_type ev = _t1666.data.MEval.value;
                    sval = ev;
                }
#line 1561 "src/mir.tr"
                if ((_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))) && ({ TrStr _apt_t1668 = _tr_str_retain(be->source); TrStr _apt_t1669 = _tr_str_retain(be->path); __auto_type _wr = (_is_mutating_call_on(sval, _apt_t1668, mutating_methods, _apt_t1669)); _tr_str_release(_apt_t1668); _tr_str_release(_apt_t1669); _wr; }))) {
#line 1562 "src/mir.tr"
                    TrStr _strtmp_t1670 = _tr_str_lit_len("call a mutating method on", 25LL);
                    _tr_str_release(invalid_desc);
                    invalid_desc = _strtmp_t1670;
                }
#line 1563 "src/mir.tr"
                if ((_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t1672 = (mf->pwrites); TrStr _apt_t1671 = _tr_str_retain(be->source); TrStr _apt_t1673 = _tr_str_retain(be->path); __auto_type _wr = (_pwrite_hits(_ord_t1672, bn, si, _apt_t1671, _apt_t1673)); _tr_str_release(_apt_t1671); _tr_str_release(_apt_t1673); _wr; }))) {
#line 1564 "src/mir.tr"
                    TrStr _strtmp_t1674 = _tr_str_lit_len("assign to a part of", 19LL);
                    _tr_str_release(invalid_desc);
                    invalid_desc = _strtmp_t1674;
                }
#line 1565 "src/mir.tr"
                if ((!_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))))) {
#line 1566 "src/mir.tr"
                    if (({ TrStr _apt_t1675 = _tr_str_retain(be->borrower); __auto_type _wr = (borrower_live_after(blk, si, _apt_t1675, lo)); _tr_str_release(_apt_t1675); _wr; })) {
#line 1567 "src/mir.tr"
                        ({ TrStr _at_t1676 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot ", 7LL)), (invalid_desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" '", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while it is borrowed by '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — the borrow is still live", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1676); _tr_str_release(_at_t1676); });
                    }
                } else if (be->is_exclusive) {
#line 1571 "src/mir.tr"
                    bool is_creation = false;
#line 1572 "src/mir.tr"
                    __auto_type _t1677 = (*stmt);
                    if (_t1677.tag == MirStmt_MDeclare) {
                        __auto_type dn = _t1677.data.MDeclare.place;
#line 1574 "src/mir.tr"
                        if (_tr_str_eqv((dn), (be->borrower))) {
#line 1574 "src/mir.tr"
                            is_creation = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t1677;
                        /* pass */
                    }
#line 1576 "src/mir.tr"
                    if ((!is_creation)) {
#line 1577 "src/mir.tr"
                        List_TrStr* uses = (void*)List_TrStr_new();
#line 1578 "src/mir.tr"
                        __auto_type _t1678 = (*stmt);
                        if (_t1678.tag == MirStmt_MDeclare) {
                            __auto_type val = _t1678.data.MDeclare.value;
                            collect_uses(val, uses);
                        } else if (_t1678.tag == MirStmt_MAssign) {
                            __auto_type val = _t1678.data.MAssign.value;
                            collect_uses(val, uses);
                        } else if (_t1678.tag == MirStmt_MEval) {
                            __auto_type val = _t1678.data.MEval.value;
                            collect_uses(val, uses);
                        }
#line 1582 "src/mir.tr"
                        if ((({ TrStr _apt_t1679 = _tr_str_retain(be->source); __auto_type _wr = (set_contains(uses, _apt_t1679)); _tr_str_release(_apt_t1679); _wr; }) && ({ TrStr _apt_t1680 = _tr_str_retain(be->borrower); __auto_type _wr = (borrower_live_after(blk, si, _apt_t1680, lo)); _tr_str_release(_apt_t1680); _wr; }))) {
#line 1583 "src/mir.tr"
                            ({ TrStr _at_t1681 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot use '", 12LL)), (be->source))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while it is exclusively (mut) borrowed by '", 45LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1681); _tr_str_release(_at_t1681); });
                        }
                        List_TrStr_free(uses);
                    }
                }
#line 1584 "src/mir.tr"
                si = (si + 1LL);
                _tr_str_release(invalid_desc);
            }
#line 1585 "src/mir.tr"
            bn = (bn + 1LL);
        }
#line 1586 "src/mir.tr"
        k = (k + 1LL);
        List_bool_free(be_reach);
    }
#line 1587 "src/mir.tr"
    if ((mf->borrows->len < 2LL)) {
#line 1587 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        List_ptr_free_obj(live, _trdrop_LiveSet);
        return out;
    }
#line 1588 "src/mir.tr"
    long long i = 0LL;
#line 1589 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1590 "src/mir.tr"
        BorrowEdge* bi = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1591 "src/mir.tr"
        if (((bi->decl_block >= 0LL) && (bi->decl_block < mf->blocks->len))) {
#line 1592 "src/mir.tr"
            long long j = (i + 1LL);
#line 1593 "src/mir.tr"
            while ((j < mf->borrows->len)) {
#line 1594 "src/mir.tr"
                BorrowEdge* bj = ((BorrowEdge*)List_ptr_get(mf->borrows, j));
#line 1595 "src/mir.tr"
                if ((((bj->decl_block == bi->decl_block) && _tr_str_eqv((bi->source), (bj->source))) && (bi->is_exclusive || bj->is_exclusive))) {
#line 1596 "src/mir.tr"
                    MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi->decl_block));
#line 1597 "src/mir.tr"
                    long long pi = 0LL;
#line 1598 "src/mir.tr"
                    long long pj = 0LL;
#line 1599 "src/mir.tr"
                    long long bk = 0LL;
#line 1600 "src/mir.tr"
                    while ((bk < blk->stmts->len)) {
#line 1601 "src/mir.tr"
                        __auto_type _t1682 = (*((MirStmt*)List_ptr_get(blk->stmts, bk)));
                        if (_t1682.tag == MirStmt_MDeclare) {
                            __auto_type dn = _t1682.data.MDeclare.place;
#line 1603 "src/mir.tr"
                            if (_tr_str_eqv((dn), (bi->borrower))) {
#line 1603 "src/mir.tr"
                                pi = bk;
                            }
#line 1604 "src/mir.tr"
                            if (_tr_str_eqv((dn), (bj->borrower))) {
#line 1604 "src/mir.tr"
                                pj = bk;
                            }
                        } else if (1) {
                            __auto_type _ = _t1682;
                            /* pass */
                        }
#line 1606 "src/mir.tr"
                        bk = (bk + 1LL);
                    }
#line 1607 "src/mir.tr"
                    long long ui = ({ TrStr _apt_t1683 = _tr_str_retain(bi->borrower); __auto_type _wr = (last_use_in_block(blk, _apt_t1683)); _tr_str_release(_apt_t1683); _wr; });
#line 1608 "src/mir.tr"
                    long long uj = ({ TrStr _apt_t1684 = _tr_str_retain(bj->borrower); __auto_type _wr = (last_use_in_block(blk, _apt_t1684)); _tr_str_release(_apt_t1684); _wr; });
#line 1609 "src/mir.tr"
                    if ((ui < pi)) {
#line 1609 "src/mir.tr"
                        ui = pi;
                    }
#line 1610 "src/mir.tr"
                    if ((uj < pj)) {
#line 1610 "src/mir.tr"
                        uj = pj;
                    }
#line 1611 "src/mir.tr"
                    if (((pi <= uj) && (pj <= ui))) {
#line 1612 "src/mir.tr"
                        TrStr kind = _tr_str_lit_len("a mutable borrow", 16LL);
#line 1613 "src/mir.tr"
                        if ((!(bi->is_exclusive && bj->is_exclusive))) {
#line 1613 "src/mir.tr"
                            TrStr _strtmp_t1685 = _tr_str_lit_len("a mutable and a shared borrow", 29LL);
                            _tr_str_release(kind);
                            kind = _strtmp_t1685;
                        }
#line 1614 "src/mir.tr"
                        ({ TrStr _at_t1686 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (bi->borrower))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bj->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' are ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kind)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bi->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' that are live at the same time", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1686); _tr_str_release(_at_t1686); });
                    }
                } else if (((((bj->decl_block >= 0LL) && (bj->decl_block < mf->blocks->len)) && _tr_str_eqv((bi->source), (bj->source))) && (bi->is_exclusive || bj->is_exclusive))) {
#line 1620 "src/mir.tr"
                    if ((_borrow_live_at_creation(mf, live, bi, bj) || _borrow_live_at_creation(mf, live, bj, bi))) {
#line 1621 "src/mir.tr"
                        TrStr kind2 = _tr_str_lit_len("a mutable borrow", 16LL);
#line 1622 "src/mir.tr"
                        if ((!(bi->is_exclusive && bj->is_exclusive))) {
#line 1622 "src/mir.tr"
                            TrStr _strtmp_t1687 = _tr_str_lit_len("a mutable and a shared borrow", 29LL);
                            _tr_str_release(kind2);
                            kind2 = _strtmp_t1687;
                        }
#line 1623 "src/mir.tr"
                        ({ TrStr _at_t1688 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (bi->borrower))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bj->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' are ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kind2)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bi->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' that are live at the same time", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1688); _tr_str_release(_at_t1688); });
                    }
                }
#line 1624 "src/mir.tr"
                j = (j + 1LL);
            }
        }
#line 1625 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1626 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    return out;
}

__attribute__((hot)) List_TrStr* mir_shared_ref_param_violations(HirFunction* hf, TrMap* mutating_methods) {
#line 1633 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1635 "src/mir.tr"
    List_TrStr* shps = (void*)List_TrStr_new();
#line 1636 "src/mir.tr"
    long long pi = 0LL;
#line 1637 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 1638 "src/mir.tr"
        AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 1639 "src/mir.tr"
        if ((pty->is_borrow && (!pty->is_mut_borrow))) {
#line 1640 "src/mir.tr"
            ({ TrStr _apt_t1689 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(shps, _apt_t1689); _tr_str_release(_apt_t1689); });
        }
#line 1641 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 1642 "src/mir.tr"
    if ((shps->len == 0LL)) {
#line 1642 "src/mir.tr"
        List_TrStr_free(shps);
        return out;
    }
#line 1643 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1644 "src/mir.tr"
    long long sk = 0LL;
#line 1645 "src/mir.tr"
    while ((sk < shps->len)) {
#line 1646 "src/mir.tr"
        TrStr pn = List_TrStr_get(shps, sk);
#line 1647 "src/mir.tr"
        long long bn = 0LL;
#line 1648 "src/mir.tr"
        while ((bn < mf->blocks->len)) {
#line 1649 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1650 "src/mir.tr"
            long long si = 0LL;
#line 1651 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 1652 "src/mir.tr"
                MirStmt* stmt = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 1653 "src/mir.tr"
                HirExpr* sval = ((HirExpr*)(0LL));
#line 1654 "src/mir.tr"
                TrStr desc = _tr_str_lit_len("", 0LL);
#line 1655 "src/mir.tr"
                __auto_type _t1690 = (*stmt);
                if (_t1690.tag == MirStmt_MAssign) {
                    __auto_type wp = _t1690.data.MAssign.place;
__auto_type wv = _t1690.data.MAssign.value;
#line 1657 "src/mir.tr"
                    sval = wv;
#line 1658 "src/mir.tr"
                    if (_tr_str_eqv((wp), (pn))) {
#line 1658 "src/mir.tr"
                        TrStr _strtmp_t1691 = _tr_str_lit_len("reassign", 8LL);
                        _tr_str_release(desc);
                        desc = _strtmp_t1691;
                    }
                } else if (_t1690.tag == MirStmt_MDeclare) {
                    __auto_type dv = _t1690.data.MDeclare.value;
                    sval = dv;
                } else if (_t1690.tag == MirStmt_MEval) {
                    __auto_type ev = _t1690.data.MEval.value;
                    sval = ev;
                }
#line 1661 "src/mir.tr"
                if ((_tr_str_eqv((desc), (_tr_str_lit_len("", 0LL))) && _is_mutating_call_on(sval, pn, mutating_methods, _tr_str_lit_len("", 0LL)))) {
#line 1662 "src/mir.tr"
                    TrStr _strtmp_t1692 = _tr_str_lit_len("call a mutating method on", 25LL);
                    _tr_str_release(desc);
                    desc = _strtmp_t1692;
                }
#line 1663 "src/mir.tr"
                if ((!_tr_str_eqv((desc), (_tr_str_lit_len("", 0LL))))) {
#line 1664 "src/mir.tr"
                    ({ TrStr _at_t1693 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot ", 7LL)), (desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" '", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1693); _tr_str_release(_at_t1693); });
                }
#line 1665 "src/mir.tr"
                si = (si + 1LL);
                _tr_str_release(desc);
            }
#line 1666 "src/mir.tr"
            bn = (bn + 1LL);
        }
#line 1667 "src/mir.tr"
        sk = (sk + 1LL);
        _tr_str_release(pn);
    }
#line 1668 "src/mir.tr"
    List_TrStr_free(shps);
    _tr_obj_release(mf, _trdrop_MirFunction);
    return out;
}

__attribute__((hot)) TrStr _b3_root_ident(HirExpr* e) {
#line 1675 "src/mir.tr"
    HirExpr* cur = e;
#line 1676 "src/mir.tr"
    long long guard = 0LL;
#line 1677 "src/mir.tr"
    while (((((unsigned long long)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 1678 "src/mir.tr"
        __auto_type _t1694 = (*cur);
        if (_t1694.tag == HirExpr_EIdent) {
            __auto_type n = _t1694.data.EIdent.name;
            TrStr _trret178 = _tr_str_retain(n);
            return _trret178;
        } else if (_t1694.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1694.data.EPropAccess.obj;
            cur = o;
        } else if (_t1694.tag == HirExpr_EIndex) {
            __auto_type o = _t1694.data.EIndex.obj;
            cur = o;
        } else if (1) {
            __auto_type _ = _t1694;
            return _tr_str_lit_len("", 0LL);
        }
#line 1683 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 1684 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool _b3_is_plain_ident(HirExpr* e) {
#line 1687 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1687 "src/mir.tr"
        return false;
    }
#line 1688 "src/mir.tr"
    __auto_type _t1695 = (*e);
    if (_t1695.tag == HirExpr_EIdent) {
        return true;
    } else if (1) {
        __auto_type _ = _t1695;
        return false;
    }
}

__attribute__((hot)) bool _b3_nested_mut_call(HirExpr* e, TrStr pn, TrMap* mm) {
#line 1693 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1693 "src/mir.tr"
        return false;
    }
#line 1694 "src/mir.tr"
    __auto_type _t1696 = (*e);
    if (_t1696.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1696.data.EMethodCall.obj;
__auto_type method = _t1696.data.EMethodCall.method;
#line 1696 "src/mir.tr"
        if ((((unsigned long long)(obj)) == ((unsigned long long)(0LL)))) {
#line 1696 "src/mir.tr"
            return false;
        }
#line 1697 "src/mir.tr"
        if (_b3_is_plain_ident(obj)) {
#line 1697 "src/mir.tr"
            return false;
        }
#line 1698 "src/mir.tr"
        if (({ TrStr _cmpa_t1697 = (_b3_root_ident(obj)); TrStr _cmpb_t1698 = (pn); _Bool _cmpr_t1699 = !_tr_str_eqv(_cmpa_t1697, _cmpb_t1698); _tr_str_release(_cmpa_t1697); _cmpr_t1699; })) {
#line 1698 "src/mir.tr"
            return false;
        }
#line 1699 "src/mir.tr"
        TrStr tn = _tr_str_retain(hir_expr_type(obj)->name);
#line 1700 "src/mir.tr"
        if (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL))))) {
#line 1701 "src/mir.tr"
            bool _trret179 = (((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL))));
            _tr_str_release(tn);
            return _trret179;
        }
#line 1702 "src/mir.tr"
        bool _trret180 = ({ TrStr _dkt_t1700 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1700))); _tr_str_release(_dkt_t1700); _wr; });
        _tr_str_release(tn);
        return _trret180;
    } else if (1) {
        __auto_type _ = _t1696;
        return false;
    }
}

__attribute__((hot)) void _b3_block(HirBlock* b, TrStr pn, TrMap* mm, List_TrStr* out) {
#line 1706 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 1706 "src/mir.tr"
        return;
    }
#line 1707 "src/mir.tr"
    long long i = 0LL;
#line 1708 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 1709 "src/mir.tr"
        _b3_stmt(((HirStmt*)List_ptr_get(b->stmts, i)), pn, mm, out);
#line 1710 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_stmt(HirStmt* s, TrStr pn, TrMap* mm, List_TrStr* out) {
#line 1713 "src/mir.tr"
    if ((((unsigned long long)(s)) == ((unsigned long long)(0LL)))) {
#line 1713 "src/mir.tr"
        return;
    }
#line 1714 "src/mir.tr"
    __auto_type _t1701 = (*s);
    if (_t1701.tag == HirStmt_SAssign) {
        __auto_type tgt = _t1701.data.SAssign.target;
__auto_type val = _t1701.data.SAssign.val;
#line 1716 "src/mir.tr"
        if ((((((unsigned long long)(tgt)) != ((unsigned long long)(0LL))) && (!_b3_is_plain_ident(tgt))) && ({ TrStr _cmpa_t1702 = (_b3_root_ident(tgt)); TrStr _cmpb_t1703 = (pn); _Bool _cmpr_t1704 = _tr_str_eqv(_cmpa_t1702, _cmpb_t1703); _tr_str_release(_cmpa_t1702); _cmpr_t1704; }))) {
#line 1717 "src/mir.tr"
            ({ TrStr _at_t1705 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot assign through '", 23LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1705); _tr_str_release(_at_t1705); });
        } else if (_b3_nested_mut_call(val, pn, mm)) {
#line 1719 "src/mir.tr"
            ({ TrStr _at_t1706 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1706); _tr_str_release(_at_t1706); });
        }
    } else if (_t1701.tag == HirStmt_SExpr) {
        __auto_type e = _t1701.data.SExpr.expr;
#line 1721 "src/mir.tr"
        if (_b3_nested_mut_call(e, pn, mm)) {
#line 1722 "src/mir.tr"
            ({ TrStr _at_t1707 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1707); _tr_str_release(_at_t1707); });
        }
    } else if (_t1701.tag == HirStmt_SLet) {
        __auto_type v = _t1701.data.SLet.val;
#line 1724 "src/mir.tr"
        if (_b3_nested_mut_call(v, pn, mm)) {
#line 1725 "src/mir.tr"
            ({ TrStr _at_t1708 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1708); _tr_str_release(_at_t1708); });
        }
    } else if (_t1701.tag == HirStmt_SIf) {
        __auto_type tb = _t1701.data.SIf.then_b;
__auto_type eb = _t1701.data.SIf.else_b;
#line 1727 "src/mir.tr"
        _b3_block(tb, pn, mm, out);
#line 1728 "src/mir.tr"
        _b3_block(eb, pn, mm, out);
    } else if (_t1701.tag == HirStmt_SWhile) {
        __auto_type body = _t1701.data.SWhile.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1701.tag == HirStmt_SFor) {
        __auto_type body = _t1701.data.SFor.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1701.tag == HirStmt_SForUnpack) {
        __auto_type body = _t1701.data.SForUnpack.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1701.tag == HirStmt_SUnsafe) {
        __auto_type body = _t1701.data.SUnsafe.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1701.tag == HirStmt_SWith) {
        __auto_type body = _t1701.data.SWith.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1701.tag == HirStmt_SMatch) {
        __auto_type arms = _t1701.data.SMatch.arms;
#line 1735 "src/mir.tr"
        long long i = 0LL;
#line 1736 "src/mir.tr"
        while ((i < arms->len)) {
#line 1737 "src/mir.tr"
            _b3_block(((HirMatchArm*)List_ptr_get(arms, i))->body, pn, mm, out);
#line 1738 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1701.tag == HirStmt_STry) {
        __auto_type tb = _t1701.data.STry.try_body;
__auto_type catches = _t1701.data.STry.catches;
__auto_type fb = _t1701.data.STry.finally_b;
#line 1740 "src/mir.tr"
        _b3_block(tb, pn, mm, out);
#line 1741 "src/mir.tr"
        long long i = 0LL;
#line 1742 "src/mir.tr"
        while ((i < catches->len)) {
#line 1743 "src/mir.tr"
            _b3_block((*((HirCatchClause**)List_ptr_get(catches, i)))->body, pn, mm, out);
#line 1744 "src/mir.tr"
            i = (i + 1LL);
        }
#line 1745 "src/mir.tr"
        _b3_block(fb, pn, mm, out);
    } else if (_t1701.tag == HirStmt_SDefer) {
        __auto_type inner = _t1701.data.SDefer.stmt;
        _b3_stmt(inner, pn, mm, out);
    } else if (1) {
        __auto_type _ = _t1701;
        /* pass */
    }
}

__attribute__((hot)) bool _b3_pass_to_mut(HirExpr* e, TrStr pn, TrMap* sigs) {
#line 1751 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1751 "src/mir.tr"
        return false;
    }
#line 1752 "src/mir.tr"
    __auto_type _t1709 = (*e);
    if (_t1709.tag == HirExpr_ECall) {
        __auto_type callee = _t1709.data.ECall.callee;
__auto_type args = _t1709.data.ECall.args;
#line 1754 "src/mir.tr"
        __auto_type _t1710 = (*callee);
        if (_t1710.tag == HirExpr_EIdent) {
            __auto_type fnm = _t1710.data.EIdent.name;
#line 1756 "src/mir.tr"
            if (_tr_dict_contains(sigs, _tr_strz(fnm))) {
#line 1757 "src/mir.tr"
                AstType* sg = ((AstType*)(uintptr_t)_tr_dict_get(sigs, _tr_strz(fnm)));
#line 1758 "src/mir.tr"
                long long k = 0LL;
#line 1759 "src/mir.tr"
                while (((k < args->len) && (k < (sg->args->len - 1LL)))) {
#line 1760 "src/mir.tr"
                    AstType** pt = ((AstType**)List_ptr_get(sg->args, k));
#line 1761 "src/mir.tr"
                    if (((((unsigned long long)(pt)) != ((unsigned long long)(0LL))) && (*pt)->is_mut_borrow)) {
#line 1762 "src/mir.tr"
                        __auto_type _t1711 = (*((HirExpr*)List_ptr_get(args, k)));
                        if (_t1711.tag == HirExpr_EIdent) {
                            __auto_type an = _t1711.data.EIdent.name;
#line 1764 "src/mir.tr"
                            if (_tr_str_eqv((an), (pn))) {
#line 1764 "src/mir.tr"
                                return true;
                            }
                        } else if (1) {
                            __auto_type _ = _t1711;
                            /* pass */
                        }
                    }
#line 1766 "src/mir.tr"
                    k = (k + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t1710;
            /* pass */
        }
#line 1768 "src/mir.tr"
        long long j = 0LL;
#line 1769 "src/mir.tr"
        while ((j < args->len)) {
#line 1770 "src/mir.tr"
            if (_b3_pass_to_mut(((HirExpr*)List_ptr_get(args, j)), pn, sigs)) {
#line 1770 "src/mir.tr"
                return true;
            }
#line 1771 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t1709;
        /* pass */
    }
#line 1773 "src/mir.tr"
    return false;
}

__attribute__((hot)) void _b3_stmt_pass(HirStmt* s, TrStr pn, TrMap* sigs, List_TrStr* out) {
#line 1776 "src/mir.tr"
    if ((((unsigned long long)(s)) == ((unsigned long long)(0LL)))) {
#line 1776 "src/mir.tr"
        return;
    }
#line 1777 "src/mir.tr"
    __auto_type _t1712 = (*s);
    if (_t1712.tag == HirStmt_SExpr) {
        __auto_type e = _t1712.data.SExpr.expr;
#line 1779 "src/mir.tr"
        if (_b3_pass_to_mut(e, pn, sigs)) {
#line 1779 "src/mir.tr"
            ({ TrStr _at_t1713 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1713); _tr_str_release(_at_t1713); });
        }
    } else if (_t1712.tag == HirStmt_SLet) {
        __auto_type v = _t1712.data.SLet.val;
#line 1781 "src/mir.tr"
        if (_b3_pass_to_mut(v, pn, sigs)) {
#line 1781 "src/mir.tr"
            ({ TrStr _at_t1714 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1714); _tr_str_release(_at_t1714); });
        }
    } else if (_t1712.tag == HirStmt_SAssign) {
        __auto_type v = _t1712.data.SAssign.val;
#line 1783 "src/mir.tr"
        if (_b3_pass_to_mut(v, pn, sigs)) {
#line 1783 "src/mir.tr"
            ({ TrStr _at_t1715 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1715); _tr_str_release(_at_t1715); });
        }
    } else if (_t1712.tag == HirStmt_SIf) {
        __auto_type tb = _t1712.data.SIf.then_b;
__auto_type eb = _t1712.data.SIf.else_b;
#line 1785 "src/mir.tr"
        _b3_block_pass(tb, pn, sigs, out);
#line 1786 "src/mir.tr"
        _b3_block_pass(eb, pn, sigs, out);
    } else if (_t1712.tag == HirStmt_SWhile) {
        __auto_type body = _t1712.data.SWhile.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1712.tag == HirStmt_SFor) {
        __auto_type body = _t1712.data.SFor.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1712.tag == HirStmt_SForUnpack) {
        __auto_type body = _t1712.data.SForUnpack.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1712.tag == HirStmt_SUnsafe) {
        __auto_type body = _t1712.data.SUnsafe.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1712.tag == HirStmt_SWith) {
        __auto_type body = _t1712.data.SWith.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1712.tag == HirStmt_SMatch) {
        __auto_type arms = _t1712.data.SMatch.arms;
#line 1793 "src/mir.tr"
        long long i = 0LL;
#line 1794 "src/mir.tr"
        while ((i < arms->len)) {
#line 1795 "src/mir.tr"
            _b3_block_pass(((HirMatchArm*)List_ptr_get(arms, i))->body, pn, sigs, out);
#line 1796 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1712.tag == HirStmt_STry) {
        __auto_type tb = _t1712.data.STry.try_body;
__auto_type catches = _t1712.data.STry.catches;
__auto_type fb = _t1712.data.STry.finally_b;
#line 1798 "src/mir.tr"
        _b3_block_pass(tb, pn, sigs, out);
#line 1799 "src/mir.tr"
        long long i = 0LL;
#line 1800 "src/mir.tr"
        while ((i < catches->len)) {
#line 1801 "src/mir.tr"
            _b3_block_pass((*((HirCatchClause**)List_ptr_get(catches, i)))->body, pn, sigs, out);
#line 1802 "src/mir.tr"
            i = (i + 1LL);
        }
#line 1803 "src/mir.tr"
        _b3_block_pass(fb, pn, sigs, out);
    } else if (1) {
        __auto_type _ = _t1712;
        /* pass */
    }
}

__attribute__((hot)) void _b3_block_pass(HirBlock* b, TrStr pn, TrMap* sigs, List_TrStr* out) {
#line 1807 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 1807 "src/mir.tr"
        return;
    }
#line 1808 "src/mir.tr"
    long long i = 0LL;
#line 1809 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 1810 "src/mir.tr"
        _b3_stmt_pass(((HirStmt*)List_ptr_get(b->stmts, i)), pn, sigs, out);
#line 1811 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_aliases(HirBlock* b, List_TrStr* names) {
#line 1816 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 1816 "src/mir.tr"
        return;
    }
#line 1817 "src/mir.tr"
    long long i = 0LL;
#line 1818 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 1819 "src/mir.tr"
        __auto_type _t1716 = (*((HirStmt*)List_ptr_get(b->stmts, i)));
        if (_t1716.tag == HirStmt_SLet) {
            __auto_type ln = _t1716.data.SLet.name;
__auto_type lv = _t1716.data.SLet.val;
#line 1821 "src/mir.tr"
            if ((((unsigned long long)(lv)) != ((unsigned long long)(0LL)))) {
#line 1822 "src/mir.tr"
                __auto_type _t1717 = (*lv);
                if (_t1717.tag == HirExpr_EIdent) {
                    __auto_type src = _t1717.data.EIdent.name;
#line 1824 "src/mir.tr"
                    long long k = 0LL;
#line 1825 "src/mir.tr"
                    bool known = false;
#line 1826 "src/mir.tr"
                    bool already = false;
#line 1827 "src/mir.tr"
                    while ((k < names->len)) {
#line 1828 "src/mir.tr"
                        if (({ TrStr _cmpa_t1718 = (List_TrStr_get(names, k)); TrStr _cmpb_t1719 = (src); _Bool _cmpr_t1720 = _tr_str_eqv(_cmpa_t1718, _cmpb_t1719); _tr_str_release(_cmpa_t1718); _cmpr_t1720; })) {
#line 1828 "src/mir.tr"
                            known = true;
                        }
#line 1829 "src/mir.tr"
                        if (({ TrStr _cmpa_t1721 = (List_TrStr_get(names, k)); TrStr _cmpb_t1722 = (ln); _Bool _cmpr_t1723 = _tr_str_eqv(_cmpa_t1721, _cmpb_t1722); _tr_str_release(_cmpa_t1721); _cmpr_t1723; })) {
#line 1829 "src/mir.tr"
                            already = true;
                        }
#line 1830 "src/mir.tr"
                        k = (k + 1LL);
                    }
#line 1831 "src/mir.tr"
                    if ((known && (!already))) {
#line 1831 "src/mir.tr"
                        List_TrStr_append(names, ln);
                    }
                } else if (1) {
                    __auto_type _ = _t1717;
                    /* pass */
                }
            }
        } else if (_t1716.tag == HirStmt_SIf) {
            __auto_type tb = _t1716.data.SIf.then_b;
__auto_type eb = _t1716.data.SIf.else_b;
#line 1834 "src/mir.tr"
            _b3_aliases(tb, names);
#line 1835 "src/mir.tr"
            _b3_aliases(eb, names);
        } else if (_t1716.tag == HirStmt_SWhile) {
            __auto_type body = _t1716.data.SWhile.body;
            _b3_aliases(body, names);
        } else if (_t1716.tag == HirStmt_SFor) {
            __auto_type body = _t1716.data.SFor.body;
            _b3_aliases(body, names);
        } else if (1) {
            __auto_type _ = _t1716;
            /* pass */
        }
#line 1839 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_alias_mut(HirBlock* b, TrStr an, TrMap* mm, List_TrStr* out, TrStr pn) {
#line 1843 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 1843 "src/mir.tr"
        return;
    }
#line 1844 "src/mir.tr"
    long long i = 0LL;
#line 1845 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 1846 "src/mir.tr"
        HirStmt* st = ((HirStmt*)List_ptr_get(b->stmts, i));
#line 1847 "src/mir.tr"
        HirExpr* ev = ((HirExpr*)(0LL));
#line 1848 "src/mir.tr"
        __auto_type _t1724 = (*st);
        if (_t1724.tag == HirStmt_SExpr) {
            __auto_type e = _t1724.data.SExpr.expr;
            ev = e;
        } else if (_t1724.tag == HirStmt_SLet) {
            __auto_type lv = _t1724.data.SLet.val;
            ev = lv;
        } else if (_t1724.tag == HirStmt_SAssign) {
            __auto_type av = _t1724.data.SAssign.val;
            ev = av;
        } else if (_t1724.tag == HirStmt_SIf) {
            __auto_type tb = _t1724.data.SIf.then_b;
__auto_type eb = _t1724.data.SIf.else_b;
#line 1853 "src/mir.tr"
            _b3_alias_mut(tb, an, mm, out, pn);
#line 1854 "src/mir.tr"
            _b3_alias_mut(eb, an, mm, out, pn);
        } else if (_t1724.tag == HirStmt_SWhile) {
            __auto_type body = _t1724.data.SWhile.body;
            _b3_alias_mut(body, an, mm, out, pn);
        } else if (_t1724.tag == HirStmt_SFor) {
            __auto_type body = _t1724.data.SFor.body;
            _b3_alias_mut(body, an, mm, out, pn);
        } else if (1) {
            __auto_type _ = _t1724;
            /* pass */
        }
#line 1858 "src/mir.tr"
        if (_is_mutating_call_on(ev, an, mm, _tr_str_lit_len("", 0LL))) {
#line 1859 "src/mir.tr"
            ({ TrStr _at_t1725 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on '", 34LL)), (an))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', an alias of '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a SHARED `ref` parameter (read-only)", 41LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1725); _tr_str_release(_at_t1725); });
        }
#line 1860 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) List_TrStr* mir_shared_ref_param_field_writes(HirFunction* hf, TrMap* mm, TrMap* sigs) {
#line 1863 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1864 "src/mir.tr"
    long long pi = 0LL;
#line 1865 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 1866 "src/mir.tr"
        AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 1867 "src/mir.tr"
        if ((pty->is_borrow && (!pty->is_mut_borrow))) {
#line 1868 "src/mir.tr"
            TrStr pn = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name);
#line 1869 "src/mir.tr"
            _b3_block(hf->body, pn, mm, out);
#line 1870 "src/mir.tr"
            List_TrStr* names = (void*)List_TrStr_new();
#line 1871 "src/mir.tr"
            List_TrStr_append(names, pn);
#line 1872 "src/mir.tr"
            _b3_aliases(hf->body, names);
#line 1873 "src/mir.tr"
            long long ni = 0LL;
#line 1874 "src/mir.tr"
            while ((ni < names->len)) {
#line 1875 "src/mir.tr"
                ({ __auto_type _ord_t1727 = (hf->body); TrStr _at_t1726 = (List_TrStr_get(names, ni)); _b3_block_pass(_ord_t1727, _at_t1726, sigs, out); _tr_str_release(_at_t1726); });
#line 1876 "src/mir.tr"
                if ((ni > 0LL)) {
#line 1876 "src/mir.tr"
                    ({ __auto_type _ord_t1729 = (hf->body); TrStr _at_t1728 = (List_TrStr_get(names, ni)); _b3_alias_mut(_ord_t1729, _at_t1728, mm, out, pn); _tr_str_release(_at_t1728); });
                }
#line 1877 "src/mir.tr"
                ni = (ni + 1LL);
            }
            List_TrStr_free(names);
        }
#line 1878 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 1879 "src/mir.tr"
    return out;
}

__attribute__((hot)) List_ptr* mir_if_drop_plan(HirFunction* hf) {
#line 1882 "src/mir.tr"
    List_ptr* out = (void*)List_ptr_new();
#line 1883 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1884 "src/mir.tr"
    if ((!mf->complete)) {
#line 1884 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1885 "src/mir.tr"
    if ((mf->if_bodies->len == 0LL)) {
#line 1885 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1886 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 1887 "src/mir.tr"
    List_ptr* drops = compute_drops(mf, live);
#line 1893 "src/mir.tr"
    long long bi = 0LL;
#line 1894 "src/mir.tr"
    while ((bi < mf->blocks->len)) {
#line 1895 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 1896 "src/mir.tr"
        if (((((unsigned long long)(blk->hir_block)) != ((unsigned long long)(0LL))) && is_if_body(mf, blk->hir_block))) {
#line 1897 "src/mir.tr"
            LiveSet* dd = ((LiveSet*)List_ptr_get(drops, blk->id));
#line 1898 "src/mir.tr"
            long long pi = 0LL;
#line 1899 "src/mir.tr"
            while ((pi < dd->items->len)) {
#line 1900 "src/mir.tr"
                DropSite* site = site_for(out, blk->hir_block);
#line 1901 "src/mir.tr"
                ({ __auto_type _ord_t1731 = (site->places); TrStr _at_t1730 = (List_TrStr_get(dd->items, pi)); set_add(_ord_t1731, _at_t1730); _tr_str_release(_at_t1730); });
#line 1902 "src/mir.tr"
                pi = (pi + 1LL);
            }
        }
#line 1903 "src/mir.tr"
        bi = (bi + 1LL);
    }
#line 1904 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_ptr_free_obj(drops, _trdrop_LiveSet);
    return out;
}

__attribute__((hot)) TrStr set_str(List_TrStr* v) {
#line 1907 "src/mir.tr"
    TrStr s = _tr_str_lit_len("{", 1LL);
#line 1908 "src/mir.tr"
    long long i = 0LL;
#line 1909 "src/mir.tr"
    while ((i < v->len)) {
#line 1910 "src/mir.tr"
        if ((i > 0LL)) {
#line 1910 "src/mir.tr"
            TrStr _strtmp_t1733 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t1733;
        }
#line 1911 "src/mir.tr"
        TrStr _strtmp_t1735 = ({ TrStr _tr_cr = (List_TrStr_get(v, i)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t1735;
#line 1912 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1913 "src/mir.tr"
    TrStr _trret181 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
    _tr_str_release(s);
    return _trret181;
}

__attribute__((hot)) TrStr term_str(MirTerm* t) {
#line 1917 "src/mir.tr"
    __auto_type _t1736 = (*t);
    if (_t1736.tag == MirTerm_TGoto) {
        __auto_type n = _t1736.data.TGoto.target;
        return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(n)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("goto bb", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t1736.tag == MirTerm_TBranch) {
        __auto_type tt = _t1736.data.TBranch.t;
__auto_type ee = _t1736.data.TBranch.e;
        return ({ __auto_type _ord_t1737 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("branch <cond> ? bb", 18LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" : bb", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t1737); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ee)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t1736.tag == MirTerm_TReturn) {
        __auto_type _ = _t1736.data.TReturn.value;
        return _tr_str_lit_len("return <expr>", 13LL);
    } else if (_t1736.tag == MirTerm_TReturnVoid) {
        return _tr_str_lit_len("return", 6LL);
    } else if (_t1736.tag == MirTerm_TUnset) {
        return _tr_str_lit_len("<unset>", 7LL);
    }
#line 1923 "src/mir.tr"
    return _tr_str_lit_len("<?>", 3LL);
}

__attribute__((hot)) TrStr stmt_str(MirStmt* s) {
#line 1926 "src/mir.tr"
    __auto_type _t1738 = (*s);
    if (_t1738.tag == MirStmt_MDeclare) {
        __auto_type p = _t1738.data.MDeclare.place;
        TrStr _trret182 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("let ", 4LL)), (p))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = <expr>", 9LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret182;
    } else if (_t1738.tag == MirStmt_MAssign) {
        __auto_type p = _t1738.data.MAssign.place;
        TrStr _trret183 = _tr_strx_concatv((p), (_tr_str_lit_len(" = <expr>", 9LL)));
        return _trret183;
    } else if (_t1738.tag == MirStmt_MEval) {
        __auto_type _ = _t1738.data.MEval.value;
        return _tr_str_lit_len("eval <expr>", 11LL);
    }
#line 1930 "src/mir.tr"
    return _tr_str_lit_len("<?>", 3LL);
}

__attribute__((hot)) TrStr dump_mir(MirProgram* mp) {
#line 1933 "src/mir.tr"
    TrStr out = _tr_str_lit_len("", 0LL);
#line 1934 "src/mir.tr"
    long long fi = 0LL;
#line 1935 "src/mir.tr"
    while ((fi < mp->functions->len)) {
#line 1936 "src/mir.tr"
        MirFunction* f = ((MirFunction*)List_ptr_get(mp->functions, fi));
#line 1937 "src/mir.tr"
        TrStr tag = _tr_str_lit_len(" [complete]", 11LL);
#line 1938 "src/mir.tr"
        if ((!f->complete)) {
#line 1938 "src/mir.tr"
            TrStr _strtmp_t1739 = _tr_str_lit_len(" [INCOMPLETE - falls back to HIR]", 33LL);
            _tr_str_release(tag);
            tag = _strtmp_t1739;
        }
#line 1939 "src/mir.tr"
        if ((!_tr_str_eqv((f->unchecked), (_tr_str_lit_len("", 0LL))))) {
#line 1939 "src/mir.tr"
            ({ TrStr _ap_t1740 = (_tr_str_lit_len(" [UNCHECKED: ", 13LL)); TrStr _ap_t1741 = (f->unchecked); TrStr _ap_t1742 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&tag, _ap_t1740); _tr_str_append(&tag, _ap_t1741); _tr_str_append(&tag, _ap_t1742); });
        }
#line 1940 "src/mir.tr"
        ({ TrStr _ap_t1743 = (_tr_str_lit_len("fn ", 3LL)); TrStr _ap_t1744 = (f->name); TrStr _ap_t1745 = (_tr_str_lit_len("(", 1LL)); TrStr _ap_t1746 = (_tr_str_wrap(_tr_int_to_str((long long)(f->params->len)))); TrStr _ap_t1747 = (_tr_str_lit_len(" params), ", 10LL)); TrStr _ap_t1748 = (_tr_str_wrap(_tr_int_to_str((long long)(f->blocks->len)))); TrStr _ap_t1749 = (_tr_str_lit_len(" blocks", 7LL)); TrStr _ap_t1750 = (tag); TrStr _ap_t1751 = (_tr_str_lit_len(":\n", 2LL)); _tr_str_append(&out, _ap_t1743); _tr_str_append(&out, _ap_t1744); _tr_str_append(&out, _ap_t1745); _tr_str_append(&out, _ap_t1746); _tr_str_append(&out, _ap_t1747); _tr_str_append(&out, _ap_t1748); _tr_str_append(&out, _ap_t1749); _tr_str_append(&out, _ap_t1750); _tr_str_append(&out, _ap_t1751); _tr_str_release(_ap_t1746); _tr_str_release(_ap_t1748); });
#line 1941 "src/mir.tr"
        List_ptr* live = compute_liveness(f);
#line 1942 "src/mir.tr"
        List_ptr* drops = compute_drops(f, live);
#line 1944 "src/mir.tr"
        if ((f->borrows->len > 0LL)) {
#line 1945 "src/mir.tr"
            List_bool* outl = compute_borrow_outlives(f, live);
#line 1946 "src/mir.tr"
            long long ei = 0LL;
#line 1947 "src/mir.tr"
            while ((ei < f->borrows->len)) {
#line 1948 "src/mir.tr"
                BorrowEdge* ed = ((BorrowEdge*)List_ptr_get(f->borrows, ei));
#line 1949 "src/mir.tr"
                TrStr verdict = _tr_str_lit_len("NEEDS-EXTENSION", 15LL);
#line 1950 "src/mir.tr"
                if (List_bool_get(outl, ei)) {
#line 1950 "src/mir.tr"
                    TrStr _strtmp_t1752 = _tr_str_lit_len("PROVEN", 6LL);
                    _tr_str_release(verdict);
                    verdict = _strtmp_t1752;
                }
#line 1951 "src/mir.tr"
                ({ TrStr _ap_t1753 = (_tr_str_lit_len("  ; borrow ", 11LL)); TrStr _ap_t1754 = (ed->borrower); TrStr _ap_t1755 = (_tr_str_lit_len(" <- ", 4LL)); TrStr _ap_t1756 = (ed->source); TrStr _ap_t1757 = (_tr_str_lit_len(" : ", 3LL)); TrStr _ap_t1758 = (verdict); TrStr _ap_t1759 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t1753); _tr_str_append(&out, _ap_t1754); _tr_str_append(&out, _ap_t1755); _tr_str_append(&out, _ap_t1756); _tr_str_append(&out, _ap_t1757); _tr_str_append(&out, _ap_t1758); _tr_str_append(&out, _ap_t1759); });
#line 1952 "src/mir.tr"
                ei = (ei + 1LL);
                _tr_str_release(verdict);
            }
        }
#line 1953 "src/mir.tr"
        long long bi = 0LL;
#line 1954 "src/mir.tr"
        while ((bi < f->blocks->len)) {
#line 1955 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(f->blocks, bi));
#line 1956 "src/mir.tr"
            ({ TrStr _ap_t1760 = (_tr_str_lit_len("  bb", 4LL)); TrStr _ap_t1761 = (_tr_str_wrap(_tr_int_to_str((long long)(blk->id)))); TrStr _ap_t1762 = (_tr_str_lit_len(":\n", 2LL)); _tr_str_append(&out, _ap_t1760); _tr_str_append(&out, _ap_t1761); _tr_str_append(&out, _ap_t1762); _tr_str_release(_ap_t1761); });
#line 1957 "src/mir.tr"
            long long si = 0LL;
#line 1958 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 1959 "src/mir.tr"
                ({ TrStr _ap_t1763 = (_tr_str_lit_len("    ", 4LL)); TrStr _ap_t1764 = (stmt_str(((MirStmt*)List_ptr_get(blk->stmts, si)))); TrStr _ap_t1765 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t1763); _tr_str_append(&out, _ap_t1764); _tr_str_append(&out, _ap_t1765); _tr_str_release(_ap_t1764); });
#line 1960 "src/mir.tr"
                si = (si + 1LL);
            }
#line 1961 "src/mir.tr"
            ({ TrStr _ap_t1766 = (_tr_str_lit_len("    ", 4LL)); TrStr _ap_t1767 = (term_str(blk->term)); TrStr _ap_t1768 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t1766); _tr_str_append(&out, _ap_t1767); _tr_str_append(&out, _ap_t1768); _tr_str_release(_ap_t1767); });
#line 1962 "src/mir.tr"
            TrStr _strtmp_t1772 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((out), (_tr_str_lit_len("    ; live_out ", 15LL)))); TrStr _tr_cr = (set_str(((LiveSet*)List_ptr_get(live, blk->id))->items)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\n", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(out);
            out = _strtmp_t1772;
#line 1963 "src/mir.tr"
            ({ TrStr _ap_t1773 = (_tr_str_lit_len("    ; drop ", 11LL)); TrStr _ap_t1774 = (set_str(((LiveSet*)List_ptr_get(drops, blk->id))->items)); TrStr _ap_t1775 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t1773); _tr_str_append(&out, _ap_t1774); _tr_str_append(&out, _ap_t1775); _tr_str_release(_ap_t1774); });
#line 1964 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 1965 "src/mir.tr"
        fi = (fi + 1LL);
        _tr_str_release(tag);
        List_ptr_free_obj(drops, _trdrop_LiveSet);
    }
#line 1966 "src/mir.tr"
    TrStr _trret184 = _tr_str_retain(out);
    _tr_str_release(out);
    return _trret184;
}

