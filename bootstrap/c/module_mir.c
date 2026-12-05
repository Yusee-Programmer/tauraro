#include "tauraro_types.h"

TrStr _pl_root(HirExpr* e);
TrStr _pl_path(HirExpr* e);
TrStr _pl_index_seg(HirExpr* ix);
bool _pl_seg_may_alias(TrStr a, TrStr b);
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
bool borrower_live_after_k(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo);
bool _borrow_live_at_creation(MirFunction* mf, List_ptr* live, BorrowEdge* a, BorrowEdge* c);
void _add_ref_store_edges(MirFunction* mf, TrMap* mm);
void _add_reborrow_edges(MirFunction* mf);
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
#line 350 "src/mir.tr"
    MirProgram* p = ((MirProgram*)_tr_obj_alloc(sizeof(MirProgram)));
#line 351 "src/mir.tr"
    { void* _cfn_t1511 = (void*)((void*)List_ptr_new()); void* _cfo_t1511 = (void*)(p->functions); p->functions = (List_ptr*)_cfn_t1511; _tr_ar_coll(_cfo_t1511, ({ static const _TrDropDesc _tdd_t1509 = {_TR_DK_OBJ, 0, _trdrop_MirFunction}; static const _TrDropDesc _tdd_t1510 = {_TR_DK_LIST_PTR, &_tdd_t1509, 0}; &_tdd_t1510; })); }
#line 352 "src/mir.tr"
    return p;
}

__attribute__((malloc,returns_nonnull,hot)) MirBuilder* MirBuilder_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 239 "src/mir.tr"
    MirBuilder* b = ((MirBuilder*)_tr_obj_alloc(sizeof(MirBuilder)));
#line 240 "src/mir.tr"
    { void* _cfn_t1514 = (void*)((void*)List_ptr_new()); void* _cfo_t1514 = (void*)(b->blocks); b->blocks = (List_ptr*)_cfn_t1514; _tr_ar_coll(_cfo_t1514, ({ static const _TrDropDesc _tdd_t1512 = {_TR_DK_OBJ, 0, _trdrop_MirBlock}; static const _TrDropDesc _tdd_t1513 = {_TR_DK_LIST_PTR, &_tdd_t1512, 0}; &_tdd_t1513; })); }
#line 241 "src/mir.tr"
    b->cur = (-1LL);
#line 242 "src/mir.tr"
    b->complete = true;
#line 243 "src/mir.tr"
    { void* _cfn_t1517 = (void*)((void*)List_ptr_new()); void* _cfo_t1517 = (void*)(b->if_bodies); b->if_bodies = (List_ptr*)_cfn_t1517; _tr_ar_coll(_cfo_t1517, ({ static const _TrDropDesc _tdd_t1515 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t1516 = {_TR_DK_LIST_PTR, &_tdd_t1515, 0}; &_tdd_t1516; })); }
#line 244 "src/mir.tr"
    b->in_unsafe = 0LL;
#line 245 "src/mir.tr"
    LiveSet* _cltmp_t1518 = LiveSet_init();
    _tr_obj_release(b->unsafe_pinned, _trdrop_LiveSet);
    b->unsafe_pinned = _cltmp_t1518;
#line 246 "src/mir.tr"
    { void* _cfn_t1520 = (void*)((void*)List_i64_new()); void* _cfo_t1520 = (void*)(b->loop_continue); b->loop_continue = (List_i64*)_cfn_t1520; _tr_ar_coll(_cfo_t1520, ({ static const _TrDropDesc _tdd_t1519 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1519; })); }
#line 247 "src/mir.tr"
    { void* _cfn_t1522 = (void*)((void*)List_i64_new()); void* _cfo_t1522 = (void*)(b->loop_break); b->loop_break = (List_i64*)_cfn_t1522; _tr_ar_coll(_cfo_t1522, ({ static const _TrDropDesc _tdd_t1521 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1521; })); }
#line 248 "src/mir.tr"
    { void* _cfn_t1525 = (void*)((void*)List_ptr_new()); void* _cfo_t1525 = (void*)(b->borrows); b->borrows = (List_ptr*)_cfn_t1525; _tr_ar_coll(_cfo_t1525, ({ static const _TrDropDesc _tdd_t1523 = {_TR_DK_OBJ, 0, _trdrop_BorrowEdge}; static const _TrDropDesc _tdd_t1524 = {_TR_DK_LIST_PTR, &_tdd_t1523, 0}; &_tdd_t1524; })); }
#line 249 "src/mir.tr"
    { void* _cfn_t1528 = (void*)((void*)List_ptr_new()); void* _cfo_t1528 = (void*)(b->pwrites); b->pwrites = (List_ptr*)_cfn_t1528; _tr_ar_coll(_cfo_t1528, ({ static const _TrDropDesc _tdd_t1526 = {_TR_DK_OBJ, 0, _trdrop_PWrite}; static const _TrDropDesc _tdd_t1527 = {_TR_DK_LIST_PTR, &_tdd_t1526, 0}; &_tdd_t1527; })); }
#line 250 "src/mir.tr"
    { void* _cfn_t1530 = (void*)((void*)List_ptr_new()); void* _cfo_t1530 = (void*)(b->defers); b->defers = (List_ptr*)_cfn_t1530; _tr_ar_coll(_cfo_t1530, ({ static const _TrDropDesc _tdd_t1529 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1529; })); }
#line 251 "src/mir.tr"
    b->in_defer = 0LL;
#line 252 "src/mir.tr"
    TrStr _sfo_t1531 = b->unchecked;
    b->unchecked = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1531);
#line 253 "src/mir.tr"
    return b;
}

__attribute__((hot)) void MirBuilder_mark_unchecked(MirBuilder* self, TrStr kind) {
#line 256 "src/mir.tr"
    if (_tr_str_eqv((self->unchecked), (_tr_str_lit_len("", 0LL)))) {
#line 256 "src/mir.tr"
        TrStr _sfo_t1532 = self->unchecked;
        self->unchecked = _tr_str_retain(kind);
        _tr_str_release(_sfo_t1532);
    }
}

__attribute__((hot)) void MirBuilder_record_borrow(MirBuilder* self, TrStr borrower, TrStr source, bool exclusive) {
#line 260 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 261 "src/mir.tr"
    TrStr _sfo_t1533 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1533);
#line 262 "src/mir.tr"
    TrStr _sfo_t1534 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1534);
#line 263 "src/mir.tr"
    e->decl_block = self->cur;
#line 264 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 265 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 266 "src/mir.tr"
    TrStr _sfo_t1535 = e->path;
    e->path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1535);
#line 267 "src/mir.tr"
    e->via_collection = false;
#line 268 "src/mir.tr"
    e->check_only = false;
#line 269 "src/mir.tr"
    TrStr _sfo_t1536 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1536);
#line 270 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_coll_borrow(MirBuilder* self, TrStr borrower, TrStr source, bool exclusive) {
#line 274 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 275 "src/mir.tr"
    TrStr _sfo_t1537 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1537);
#line 276 "src/mir.tr"
    TrStr _sfo_t1538 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1538);
#line 277 "src/mir.tr"
    e->decl_block = self->cur;
#line 278 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 279 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 280 "src/mir.tr"
    TrStr _sfo_t1539 = e->path;
    e->path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1539);
#line 281 "src/mir.tr"
    e->via_collection = true;
#line 282 "src/mir.tr"
    e->check_only = false;
#line 283 "src/mir.tr"
    TrStr _sfo_t1540 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1540);
#line 284 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_path_borrow(MirBuilder* self, TrStr borrower, TrStr source, TrStr path, bool exclusive) {
#line 290 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 291 "src/mir.tr"
    TrStr _sfo_t1541 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1541);
#line 292 "src/mir.tr"
    TrStr _sfo_t1542 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1542);
#line 293 "src/mir.tr"
    e->decl_block = self->cur;
#line 294 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 295 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 296 "src/mir.tr"
    TrStr _sfo_t1543 = e->path;
    e->path = _tr_str_retain(path);
    _tr_str_release(_sfo_t1543);
#line 297 "src/mir.tr"
    e->via_collection = true;
#line 298 "src/mir.tr"
    e->check_only = false;
#line 299 "src/mir.tr"
    TrStr _sfo_t1544 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1544);
#line 300 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_pwrite(MirBuilder* self, TrStr root, TrStr path) {
#line 304 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 304 "src/mir.tr"
        return;
    }
#line 305 "src/mir.tr"
    PWrite* w = ((PWrite*)_tr_obj_alloc(sizeof(PWrite)));
#line 306 "src/mir.tr"
    w->block = self->cur;
#line 307 "src/mir.tr"
    w->idx = (((MirBlock*)List_ptr_get(self->blocks, self->cur))->stmts->len - 1LL);
#line 308 "src/mir.tr"
    TrStr _sfo_t1545 = w->root;
    w->root = _tr_str_retain(root);
    _tr_str_release(_sfo_t1545);
#line 309 "src/mir.tr"
    TrStr _sfo_t1546 = w->path;
    w->path = _tr_str_retain(path);
    _tr_str_release(_sfo_t1546);
#line 310 "src/mir.tr"
    List_ptr_append(self->pwrites, _tr_obj_retain(w));
    _tr_obj_release(w, _trdrop_PWrite);
}

__attribute__((hot)) long long MirBuilder_cur_stmt_idx(MirBuilder* self) {
#line 314 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 314 "src/mir.tr"
        return (-1LL);
    }
#line 315 "src/mir.tr"
    return (((MirBlock*)List_ptr_get(self->blocks, self->cur))->stmts->len - 1LL);
}

__attribute__((hot)) long long MirBuilder_new_block(MirBuilder* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 319 "src/mir.tr"
    MirBlock* blk = ((MirBlock*)_tr_obj_alloc(sizeof(MirBlock)));
#line 320 "src/mir.tr"
    blk->id = self->blocks->len;
#line 321 "src/mir.tr"
    { void* _cfn_t1548 = (void*)((void*)List_ptr_new()); void* _cfo_t1548 = (void*)(blk->stmts); blk->stmts = (List_ptr*)_cfn_t1548; _tr_ar_coll(_cfo_t1548, ({ static const _TrDropDesc _tdd_t1547 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1547; })); }
#line 322 "src/mir.tr"
    blk->term = box_mirterm(MirTerm_make_TUnset());
#line 323 "src/mir.tr"
    List_ptr_append(self->blocks, _tr_obj_retain(blk));
#line 324 "src/mir.tr"
    long long _trret173 = blk->id;
    _tr_obj_release(blk, _trdrop_MirBlock);
    return _trret173;
}

__attribute__((hot)) void MirBuilder_push_stmt(MirBuilder* self, MirStmt s) {
#line 327 "src/mir.tr"
    if ((self->cur >= 0LL)) {
#line 328 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(self->blocks, self->cur));
#line 329 "src/mir.tr"
        ({ __auto_type _ord_t1549 = (box_mirstmt(s)); List_ptr_append(blk->stmts, _ord_t1549); });
#line 333 "src/mir.tr"
        if ((((unsigned long long)(blk->hir_block)) == ((unsigned long long)(0LL)))) {
#line 334 "src/mir.tr"
            HirBlock* _cltmp_t1550 = _tr_obj_retain(self->cur_hb);
            _tr_obj_release(blk->hir_block, _trdrop_HirBlock);
            blk->hir_block = _cltmp_t1550;
        }
    }
}

__attribute__((hot)) void MirBuilder_set_term(MirBuilder* self, MirTerm t) {
#line 337 "src/mir.tr"
    if ((self->cur >= 0LL)) {
#line 338 "src/mir.tr"
        __auto_type _asg_t1551 = box_mirterm(t);
        ((MirBlock*)List_ptr_get(self->blocks, self->cur))->term = _asg_t1551;
    }
}

__attribute__((hot)) bool MirBuilder_terminated(MirBuilder* self) {
#line 343 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 343 "src/mir.tr"
        return true;
    }
#line 344 "src/mir.tr"
    __auto_type _t1552 = (*((MirBlock*)List_ptr_get(self->blocks, self->cur))->term);
    if (_t1552.tag == MirTerm_TUnset) {
        return false;
    } else if (1) {
        __auto_type _ = _t1552;
        return true;
    }
}

__attribute__((malloc,returns_nonnull,hot)) LiveSet* LiveSet_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 969 "src/mir.tr"
    LiveSet* s = ((LiveSet*)_tr_obj_alloc(sizeof(LiveSet)));
#line 970 "src/mir.tr"
    { void* _cfn_t1554 = (void*)((void*)List_TrStr_new()); void* _cfo_t1554 = (void*)(s->items); s->items = (List_TrStr*)_cfn_t1554; _tr_ar_coll(_cfo_t1554, ({ static const _TrDropDesc _tdd_t1553 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1553; })); }
#line 971 "src/mir.tr"
    return s;
}

__attribute__((hot)) bool LiveSet_has(LiveSet* self, TrStr s) {
#line 974 "src/mir.tr"
    long long i = 0LL;
#line 975 "src/mir.tr"
    while ((i < self->items->len)) {
#line 976 "src/mir.tr"
        if (({ TrStr _cmpa_t1555 = (List_TrStr_get(self->items, i)); TrStr _cmpb_t1556 = (s); _Bool _cmpr_t1557 = _tr_str_eqv(_cmpa_t1555, _cmpb_t1556); _tr_str_release(_cmpa_t1555); _cmpr_t1557; })) {
#line 976 "src/mir.tr"
            return true;
        }
#line 977 "src/mir.tr"
        i = (i + 1LL);
    }
#line 978 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool LiveSet_add(LiveSet* self, TrStr s) {
#line 981 "src/mir.tr"
    if (LiveSet_has(self, s)) {
#line 981 "src/mir.tr"
        return false;
    }
#line 982 "src/mir.tr"
    List_TrStr_append(self->items, s);
#line 983 "src/mir.tr"
    return true;
}

__attribute__((hot)) bool LiveSet_union_in(LiveSet* self, LiveSet* other) {
#line 987 "src/mir.tr"
    bool changed = false;
#line 988 "src/mir.tr"
    long long i = 0LL;
#line 989 "src/mir.tr"
    while ((i < other->items->len)) {
#line 990 "src/mir.tr"
        if (({ TrStr _at_t1558 = (List_TrStr_get(other->items, i)); __auto_type _wr = (LiveSet_add(self, _at_t1558)); _tr_str_release(_at_t1558); _wr; })) {
#line 990 "src/mir.tr"
            changed = true;
        }
#line 991 "src/mir.tr"
        i = (i + 1LL);
    }
#line 992 "src/mir.tr"
    return changed;
}

__attribute__((hot)) bool LiveSet_union_except(LiveSet* self, LiveSet* src, LiveSet* block) {
#line 996 "src/mir.tr"
    bool changed = false;
#line 997 "src/mir.tr"
    long long i = 0LL;
#line 998 "src/mir.tr"
    while ((i < src->items->len)) {
#line 999 "src/mir.tr"
        if (({ TrStr _at_t1559 = (List_TrStr_get(src->items, i)); __auto_type _wr = ((!LiveSet_has(block, _at_t1559))); _tr_str_release(_at_t1559); _wr; })) {
#line 1000 "src/mir.tr"
            if (({ TrStr _at_t1560 = (List_TrStr_get(src->items, i)); __auto_type _wr = (LiveSet_add(self, _at_t1560)); _tr_str_release(_at_t1560); _wr; })) {
#line 1000 "src/mir.tr"
                changed = true;
            }
        }
#line 1001 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1002 "src/mir.tr"
    return changed;
}

__attribute__((hot)) LiveSet* LiveSet_clone(LiveSet* self) {
#line 1005 "src/mir.tr"
    LiveSet* r = LiveSet_init();
#line 1006 "src/mir.tr"
    long long i = 0LL;
#line 1007 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1008 "src/mir.tr"
        ({ TrStr _ord_t1561 = (List_TrStr_get(self->items, i)); List_TrStr_append(r->items, _ord_t1561); _tr_str_release(_ord_t1561); });
#line 1009 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1010 "src/mir.tr"
    return r;
}

__attribute__((hot)) void LiveSet_retain_common(LiveSet* self, LiveSet* other) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1014 "src/mir.tr"
    List_TrStr* keep = (void*)List_TrStr_new();
#line 1015 "src/mir.tr"
    long long i = 0LL;
#line 1016 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1017 "src/mir.tr"
        if (({ TrStr _at_t1562 = (List_TrStr_get(self->items, i)); __auto_type _wr = (LiveSet_has(other, _at_t1562)); _tr_str_release(_at_t1562); _wr; })) {
#line 1017 "src/mir.tr"
            ({ TrStr _at_t1563 = (List_TrStr_get(self->items, i)); List_TrStr_append(keep, _at_t1563); _tr_str_release(_at_t1563); });
        }
#line 1018 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1019 "src/mir.tr"
    { void* _cfn_t1565 = (void*)(((List_TrStr*)_tr_coll_retain(keep))); void* _cfo_t1565 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t1565; _tr_ar_coll(_cfo_t1565, ({ static const _TrDropDesc _tdd_t1564 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1564; })); }
    List_TrStr_free(keep);
}

__attribute__((hot)) bool LiveSet_equals(LiveSet* self, LiveSet* other) {
#line 1022 "src/mir.tr"
    if ((self->items->len != other->items->len)) {
#line 1022 "src/mir.tr"
        return false;
    }
#line 1023 "src/mir.tr"
    long long i = 0LL;
#line 1024 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1025 "src/mir.tr"
        if (({ TrStr _at_t1566 = (List_TrStr_get(self->items, i)); __auto_type _wr = ((!LiveSet_has(other, _at_t1566))); _tr_str_release(_at_t1566); _wr; })) {
#line 1025 "src/mir.tr"
            return false;
        }
#line 1026 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1027 "src/mir.tr"
    return true;
}

__attribute__((hot)) void LiveSet_set_to(LiveSet* self, LiveSet* other) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1032 "src/mir.tr"
    List_TrStr* fresh = (void*)List_TrStr_new();
#line 1033 "src/mir.tr"
    long long i = 0LL;
#line 1034 "src/mir.tr"
    while ((i < other->items->len)) {
#line 1035 "src/mir.tr"
        ({ TrStr _at_t1567 = (List_TrStr_get(other->items, i)); List_TrStr_append(fresh, _at_t1567); _tr_str_release(_at_t1567); });
#line 1036 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1037 "src/mir.tr"
    { void* _cfn_t1569 = (void*)(((List_TrStr*)_tr_coll_retain(fresh))); void* _cfo_t1569 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t1569; _tr_ar_coll(_cfo_t1569, ({ static const _TrDropDesc _tdd_t1568 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1568; })); }
    List_TrStr_free(fresh);
}

__attribute__((hot)) LiveSet* LiveSet_minus(LiveSet* self, LiveSet* other) {
#line 1041 "src/mir.tr"
    LiveSet* r = LiveSet_init();
#line 1042 "src/mir.tr"
    long long i = 0LL;
#line 1043 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1044 "src/mir.tr"
        if (({ TrStr _at_t1570 = (List_TrStr_get(self->items, i)); __auto_type _wr = ((!LiveSet_has(other, _at_t1570))); _tr_str_release(_at_t1570); _wr; })) {
#line 1044 "src/mir.tr"
            ({ TrStr _ord_t1571 = (List_TrStr_get(self->items, i)); List_TrStr_append(r->items, _ord_t1571); _tr_str_release(_ord_t1571); });
        }
#line 1045 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1046 "src/mir.tr"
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
        __auto_type _t1572 = (*cur);
        if (_t1572.tag == HirExpr_EIdent) {
            __auto_type n = _t1572.data.EIdent.name;
            TrStr _trret168 = _tr_str_retain(n);
            return _trret168;
        } else if (_t1572.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1572.data.EPropAccess.obj;
            cur = o;
        } else if (_t1572.tag == HirExpr_EIndex) {
            __auto_type o = _t1572.data.EIndex.obj;
            cur = o;
        } else if (1) {
            __auto_type _ = _t1572;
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
        __auto_type _t1573 = (*cur);
        if (_t1573.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1573.data.EPropAccess.obj;
__auto_type prop = _t1573.data.EPropAccess.prop;
#line 47 "src/mir.tr"
            List_TrStr_append(segs, prop);
#line 48 "src/mir.tr"
            cur = o;
        } else if (_t1573.tag == HirExpr_EIndex) {
            __auto_type o = _t1573.data.EIndex.obj;
__auto_type ix = _t1573.data.EIndex._tr_v_index;
#line 50 "src/mir.tr"
            ({ TrStr _at_t1574 = (_pl_index_seg(ix)); List_TrStr_append(segs, _at_t1574); _tr_str_release(_at_t1574); });
#line 51 "src/mir.tr"
            cur = o;
        } else if (1) {
            __auto_type _ = _t1573;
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
            ({ TrStr _ap_t1575 = (_tr_str_lit_len(".", 1LL)); _tr_str_append(&out, _ap_t1575); });
        }
#line 58 "src/mir.tr"
        ({ TrStr _ap_t1576 = (List_TrStr_get(segs, i)); _tr_str_append(&out, _ap_t1576); _tr_str_release(_ap_t1576); });
#line 59 "src/mir.tr"
        i = (i - 1LL);
    }
#line 60 "src/mir.tr"
    TrStr _trret169 = _tr_str_retain(out);
    List_TrStr_free(segs);
    _tr_str_release(out);
    return _trret169;
}

__attribute__((hot)) TrStr _pl_index_seg(HirExpr* ix) {
#line 65 "src/mir.tr"
    if ((((unsigned long long)(ix)) == ((unsigned long long)(0LL)))) {
#line 65 "src/mir.tr"
        return _tr_str_lit_len("[]", 2LL);
    }
#line 66 "src/mir.tr"
    __auto_type _t1577 = (*ix);
    if (_t1577.tag == HirExpr_ELitInt) {
        __auto_type v = _t1577.data.ELitInt.val;
#line 68 "src/mir.tr"
        if ((v >= 0LL)) {
#line 68 "src/mir.tr"
            return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(v)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        }
    } else if (1) {
        __auto_type _ = _t1577;
        /* pass */
    }
#line 70 "src/mir.tr"
    return _tr_str_lit_len("[]", 2LL);
}

__attribute__((hot)) bool _pl_seg_may_alias(TrStr a, TrStr b) {
#line 75 "src/mir.tr"
    if (_tr_str_eqv((a), (b))) {
#line 75 "src/mir.tr"
        return true;
    }
#line 76 "src/mir.tr"
    if ((_tr_str_starts_withv((a), (_tr_str_lit_len("[", 1LL))) && _tr_str_starts_withv((b), (_tr_str_lit_len("[", 1LL))))) {
#line 77 "src/mir.tr"
        return (_tr_str_eqv((a), (_tr_str_lit_len("[]", 2LL))) || _tr_str_eqv((b), (_tr_str_lit_len("[]", 2LL))));
    }
#line 78 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool _pl_overlap(TrStr a, TrStr b) {
#line 84 "src/mir.tr"
    if ((_tr_str_eqv((a), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((b), (_tr_str_lit_len("", 0LL))))) {
#line 84 "src/mir.tr"
        return true;
    }
#line 85 "src/mir.tr"
    if (_tr_str_eqv((a), (b))) {
#line 85 "src/mir.tr"
        return true;
    }
#line 86 "src/mir.tr"
    List_TrStr* sa = _tr_str_splitv((a), (_tr_str_lit_len(".", 1LL)));
#line 87 "src/mir.tr"
    List_TrStr* sb = _tr_str_splitv((b), (_tr_str_lit_len(".", 1LL)));
#line 88 "src/mir.tr"
    long long n = sa->len;
#line 89 "src/mir.tr"
    if ((sb->len < n)) {
#line 89 "src/mir.tr"
        n = sb->len;
    }
#line 90 "src/mir.tr"
    long long i = 0LL;
#line 91 "src/mir.tr"
    while ((i < n)) {
#line 92 "src/mir.tr"
        if (({ TrStr _at_t1578 = (List_TrStr_get(sa, i)); TrStr _at_t1579 = (List_TrStr_get(sb, i)); __auto_type _wr = ((!_pl_seg_may_alias(_at_t1578, _at_t1579))); _tr_str_release(_at_t1578); _tr_str_release(_at_t1579); _wr; })) {
#line 92 "src/mir.tr"
            List_TrStr_free(sa);
            List_TrStr_free(sb);
            return false;
        }
#line 93 "src/mir.tr"
        i = (i + 1LL);
    }
#line 94 "src/mir.tr"
    List_TrStr_free(sa);
    List_TrStr_free(sb);
    return true;
}

__attribute__((hot)) bool _is_mutating_call_on(HirExpr* val, TrStr source, TrMap* mm, TrStr bpath) {
#line 102 "src/mir.tr"
    if ((((unsigned long long)(val)) == ((unsigned long long)(0LL)))) {
#line 102 "src/mir.tr"
        return false;
    }
#line 103 "src/mir.tr"
    __auto_type _t1580 = (*val);
    if (_t1580.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1580.data.EMethodCall.obj;
__auto_type method = _t1580.data.EMethodCall.method;
#line 105 "src/mir.tr"
        if ((((unsigned long long)(obj)) == ((unsigned long long)(0LL)))) {
#line 105 "src/mir.tr"
            return false;
        }
#line 106 "src/mir.tr"
        __auto_type _t1581 = (*obj);
        if (_t1581.tag == HirExpr_EIdent) {
            __auto_type onm = _t1581.data.EIdent.name;
#line 108 "src/mir.tr"
            if ((!_tr_str_eqv((onm), (source)))) {
#line 108 "src/mir.tr"
                return false;
            }
#line 110 "src/mir.tr"
            if ((((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL))))) {
#line 111 "src/mir.tr"
                return true;
            }
#line 112 "src/mir.tr"
            bool _trret170 = ({ TrStr _dkt_t1582 = (({ TrStr _tr_cl = (_tr_strx_concatv((hir_expr_type(obj)->name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1582))); _tr_str_release(_dkt_t1582); _wr; });
            return _trret170;
        } else if (_t1581.tag == HirExpr_EPropAccess) {
#line 114 "src/mir.tr"
            if (({ TrStr _cmpa_t1583 = (_pl_root(obj)); TrStr _cmpb_t1584 = (source); _Bool _cmpr_t1585 = !_tr_str_eqv(_cmpa_t1583, _cmpb_t1584); _tr_str_release(_cmpa_t1583); _cmpr_t1585; })) {
#line 114 "src/mir.tr"
                return false;
            }
#line 115 "src/mir.tr"
            if (({ TrStr _at_t1586 = (_pl_path(obj)); __auto_type _wr = ((!_pl_overlap(_at_t1586, bpath))); _tr_str_release(_at_t1586); _wr; })) {
#line 115 "src/mir.tr"
                return false;
            }
#line 116 "src/mir.tr"
            TrStr tn = _tr_str_retain(hir_expr_type(obj)->name);
#line 117 "src/mir.tr"
            if (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL))))) {
#line 118 "src/mir.tr"
                bool _trret171 = (((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL))));
                _tr_str_release(tn);
                return _trret171;
            }
#line 119 "src/mir.tr"
            bool _trret172 = ({ TrStr _dkt_t1587 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1587))); _tr_str_release(_dkt_t1587); _wr; });
            _tr_str_release(tn);
            return _trret172;
        } else if (1) {
            __auto_type _ = _t1581;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t1580;
        return false;
    }
}

__attribute__((hot)) MirStmt* box_mirstmt(MirStmt s) {
#line 138 "src/mir.tr"
    { /* unsafe block */
#line 139 "src/mir.tr"
        MirStmt* p = ((MirStmt*)_tr_c_calloc((size_t)(1LL), sizeof(MirStmt)));
#line 140 "src/mir.tr"
        (*p = s);
#line 141 "src/mir.tr"
        return p;
    }
}

__attribute__((hot)) MirTerm* box_mirterm(MirTerm t) {
#line 144 "src/mir.tr"
    { /* unsafe block */
#line 145 "src/mir.tr"
        MirTerm* p = ((MirTerm*)_tr_c_calloc((size_t)(1LL), sizeof(MirTerm)));
#line 146 "src/mir.tr"
        (*p = t);
#line 147 "src/mir.tr"
        return p;
    }
}

__attribute__((hot)) void lower_stmts(MirBuilder* b, HirBlock* hb) {
#line 356 "src/mir.tr"
    HirBlock* saved_hb = _tr_obj_retain(b->cur_hb);
#line 357 "src/mir.tr"
    HirBlock* _cltmp_t1588 = _tr_obj_retain(hb);
    _tr_obj_release(b->cur_hb, _trdrop_HirBlock);
    b->cur_hb = _cltmp_t1588;
#line 358 "src/mir.tr"
    long long i = 0LL;
#line 359 "src/mir.tr"
    while ((i < hb->stmts->len)) {
#line 360 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 363 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 364 "src/mir.tr"
        HirStmt* sp = ((HirStmt*)List_ptr_get(hb->stmts, i));
#line 365 "src/mir.tr"
        __auto_type _t1589 = (*sp);
        if (_t1589.tag == HirStmt_SLet) {
            __auto_type nm = _t1589.data.SLet.name;
__auto_type slet_ty = _t1589.data.SLet.ty;
__auto_type val = _t1589.data.SLet.val;
#line 367 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(nm, val));
#line 372 "src/mir.tr"
            if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 373 "src/mir.tr"
                __auto_type _t1590 = (*val);
                if (_t1590.tag == HirExpr_EClosure) {
                    __auto_type ccaps = _t1590.data.EClosure.captures;
#line 375 "src/mir.tr"
                    long long cci = 0LL;
#line 376 "src/mir.tr"
                    while ((cci < ccaps->len)) {
#line 377 "src/mir.tr"
                        if ((!((HirParam*)List_ptr_get(ccaps, cci))->by_val)) {
#line 377 "src/mir.tr"
                            ({ TrStr _apt_t1591 = _tr_str_retain(((HirParam*)List_ptr_get(ccaps, cci))->name); MirBuilder_record_borrow(b, nm, _apt_t1591, false); _tr_str_release(_apt_t1591); });
                        }
#line 378 "src/mir.tr"
                        cci = (cci + 1LL);
                    }
                } else if (1) {
                    __auto_type _ = _t1590;
                    /* pass */
                }
            }
#line 383 "src/mir.tr"
            if ((slet_ty->is_borrow && (((unsigned long long)(val)) != ((unsigned long long)(0LL))))) {
#line 384 "src/mir.tr"
                bool _slet_mut = false;
#line 385 "src/mir.tr"
                __auto_type _t1592 = (*sp);
                if (_t1592.tag == HirStmt_SLet) {
                    __auto_type _sm = _t1592.data.SLet.is_mut;
                    _slet_mut = _sm;
                } else if (1) {
                    __auto_type _ = _t1592;
                    /* pass */
                }
#line 388 "src/mir.tr"
                __auto_type _t1593 = (*val);
                if (_t1593.tag == HirExpr_EIdent) {
                    __auto_type src_nm = _t1593.data.EIdent.name;
                    MirBuilder_record_borrow(b, nm, src_nm, (_slet_mut || slet_ty->is_mut_borrow));
                } else if (_t1593.tag == HirExpr_EMethodCall) {
                    __auto_type mobj = _t1593.data.EMethodCall.obj;
__auto_type mmethod = _t1593.data.EMethodCall.method;
#line 395 "src/mir.tr"
                    if ((_tr_str_eqv((mmethod), (_tr_str_lit_len("get", 3LL))) || _tr_str_eqv((mmethod), (_tr_str_lit_len("get_or", 6LL))))) {
#line 396 "src/mir.tr"
                        __auto_type _t1594 = (*mobj);
                        if (_t1594.tag == HirExpr_EIdent) {
                            __auto_type cnm = _t1594.data.EIdent.name;
                            MirBuilder_record_coll_borrow(b, nm, cnm, (_slet_mut || slet_ty->is_mut_borrow));
                        } else if (1) {
                            __auto_type _ = _t1594;
                            /* pass */
                        }
                    }
                } else if (_t1593.tag == HirExpr_EPropAccess) {
#line 401 "src/mir.tr"
                    TrStr pb_root = _pl_root(val);
#line 402 "src/mir.tr"
                    if ((!_tr_str_eqv((pb_root), (_tr_str_lit_len("", 0LL))))) {
#line 402 "src/mir.tr"
                        ({ TrStr _ord_t1595 = (_pl_path(val)); __auto_type _ord_t1596 = ((_slet_mut || slet_ty->is_mut_borrow)); MirBuilder_record_path_borrow(b, nm, pb_root, _ord_t1595, _ord_t1596); _tr_str_release(_ord_t1595); });
                    }
                    _tr_str_release(pb_root);
                } else if (_t1593.tag == HirExpr_EIndex) {
                    __auto_type iobj = _t1593.data.EIndex.obj;
#line 405 "src/mir.tr"
                    __auto_type _t1597 = (*iobj);
                    if (_t1597.tag == HirExpr_EIdent) {
                        __auto_type cnm2 = _t1597.data.EIdent.name;
#line 407 "src/mir.tr"
                        MirBuilder_record_coll_borrow(b, nm, cnm2, (_slet_mut || slet_ty->is_mut_borrow));
#line 408 "src/mir.tr"
                        __auto_type _asg_t1598 = _pl_path(val);
                        ((BorrowEdge*)List_ptr_get(b->borrows, (b->borrows->len - 1LL)))->chk_path = _tr_str_retain(_asg_t1598);
                        _tr_str_release(_asg_t1598);
                    } else if (_t1597.tag == HirExpr_EPropAccess) {
#line 413 "src/mir.tr"
                        TrStr ib_root = _pl_root(iobj);
#line 414 "src/mir.tr"
                        if ((!_tr_str_eqv((ib_root), (_tr_str_lit_len("", 0LL))))) {
#line 415 "src/mir.tr"
                            ({ TrStr _ord_t1599 = (_pl_path(val)); __auto_type _ord_t1600 = ((_slet_mut || slet_ty->is_mut_borrow)); MirBuilder_record_path_borrow(b, nm, ib_root, _ord_t1599, _ord_t1600); _tr_str_release(_ord_t1599); });
#line 416 "src/mir.tr"
                            ((BorrowEdge*)List_ptr_get(b->borrows, (b->borrows->len - 1LL)))->check_only = true;
                        }
                        _tr_str_release(ib_root);
                    } else if (1) {
                        __auto_type _ = _t1597;
                        /* pass */
                    }
                } else if (1) {
                    __auto_type _ = _t1593;
                    /* pass */
                }
            }
        } else if (_t1589.tag == HirStmt_SAssign) {
            __auto_type tgt = _t1589.data.SAssign.target;
__auto_type val = _t1589.data.SAssign.val;
#line 422 "src/mir.tr"
            __auto_type _t1601 = (*tgt);
            if (_t1601.tag == HirExpr_EIdent) {
                __auto_type tn = _t1601.data.EIdent.name;
                MirBuilder_push_stmt(b, MirStmt_ctor_MAssign(tn, val));
            } else if (1) {
                __auto_type _ = _t1601;
#line 425 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(val));
#line 426 "src/mir.tr"
                TrStr pw_root = _pl_root(tgt);
#line 427 "src/mir.tr"
                if ((!_tr_str_eqv((pw_root), (_tr_str_lit_len("", 0LL))))) {
#line 427 "src/mir.tr"
                    ({ TrStr _at_t1602 = (_pl_path(tgt)); MirBuilder_record_pwrite(b, pw_root, _at_t1602); _tr_str_release(_at_t1602); });
                }
#line 429 "src/mir.tr"
                if (((!_tr_str_eqv((pw_root), (_tr_str_lit_len("", 0LL)))) && hir_expr_type(tgt)->is_borrow)) {
#line 430 "src/mir.tr"
                    TrStr fr_src = _pl_root(val);
#line 431 "src/mir.tr"
                    if (((!_tr_str_eqv((fr_src), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fr_src), (pw_root))))) {
#line 432 "src/mir.tr"
                        __auto_type _t1603 = (*val);
                        if (_t1603.tag == HirExpr_EIdent) {
                            MirBuilder_record_borrow(b, pw_root, fr_src, false);
                        } else if (1) {
                            __auto_type _ = _t1603;
                            ({ TrStr _at_t1604 = (_pl_path(val)); MirBuilder_record_path_borrow(b, pw_root, fr_src, _at_t1604, false); _tr_str_release(_at_t1604); });
                        }
                    }
                    _tr_str_release(fr_src);
                }
                _tr_str_release(pw_root);
            }
        } else if (_t1589.tag == HirStmt_SExpr) {
            __auto_type e = _t1589.data.SExpr.expr;
#line 436 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(e));
#line 438 "src/mir.tr"
            __auto_type _t1605 = (*e);
            if (_t1605.tag == HirExpr_EMethodCall) {
                __auto_type hobj = _t1605.data.EMethodCall.obj;
__auto_type hm = _t1605.data.EMethodCall.method;
__auto_type hargs = _t1605.data.EMethodCall.args;
#line 440 "src/mir.tr"
                if (((_tr_str_eqv((hm), (_tr_str_lit_len("append", 6LL))) || _tr_str_eqv((hm), (_tr_str_lit_len("push", 4LL)))) || _tr_str_eqv((hm), (_tr_str_lit_len("insert", 6LL))))) {
#line 441 "src/mir.tr"
                    __auto_type _t1606 = (*hobj);
                    if (_t1606.tag == HirExpr_EIdent) {
                        __auto_type hname = _t1606.data.EIdent.name;
__auto_type hty = _t1606.data.EIdent.ty;
#line 443 "src/mir.tr"
                        if (((hty->args->len > 0LL) && (*((AstType**)List_ptr_get(hty->args, 0LL)))->is_borrow)) {
#line 444 "src/mir.tr"
                            long long hai = 0LL;
#line 445 "src/mir.tr"
                            while ((hai < hargs->len)) {
#line 446 "src/mir.tr"
                                __auto_type _t1607 = (*((HirExpr*)List_ptr_get(hargs, hai)));
                                if (_t1607.tag == HirExpr_EIdent) {
                                    __auto_type hsrc = _t1607.data.EIdent.name;
                                    MirBuilder_record_borrow(b, hname, hsrc, false);
                                } else if (1) {
                                    __auto_type _ = _t1607;
                                    /* pass */
                                }
#line 449 "src/mir.tr"
                                hai = (hai + 1LL);
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t1606;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t1605;
                /* pass */
            }
        } else if (_t1589.tag == HirStmt_SReturn) {
            __auto_type v = _t1589.data.SReturn.val;
#line 453 "src/mir.tr"
            if (((b->defers->len > 0LL) && (b->in_defer == 0LL))) {
#line 456 "src/mir.tr"
                if ((((unsigned long long)(v)) != ((unsigned long long)(0LL)))) {
#line 456 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(v));
                }
#line 457 "src/mir.tr"
                lower_defers(b);
#line 458 "src/mir.tr"
                if (MirBuilder_terminated(b)) {
#line 458 "src/mir.tr"
                    b->cur = MirBuilder_new_block(b);
                }
            }
#line 459 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TReturn(v));
        } else if (_t1589.tag == HirStmt_SIf) {
            __auto_type cond = _t1589.data.SIf.cond;
__auto_type then_b = _t1589.data.SIf.then_b;
__auto_type else_b = _t1589.data.SIf.else_b;
#line 461 "src/mir.tr"
            long long tb = MirBuilder_new_block(b);
#line 462 "src/mir.tr"
            long long eb = MirBuilder_new_block(b);
#line 463 "src/mir.tr"
            long long jb = MirBuilder_new_block(b);
#line 467 "src/mir.tr"
            if ((b->in_unsafe == 0LL)) {
#line 468 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(then_b));
#line 469 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(else_b));
            }
#line 470 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, tb, eb));
#line 471 "src/mir.tr"
            b->cur = tb;
#line 472 "src/mir.tr"
            lower_stmts(b, then_b);
#line 473 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 473 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 474 "src/mir.tr"
            b->cur = eb;
#line 475 "src/mir.tr"
            lower_stmts(b, else_b);
#line 476 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 476 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 477 "src/mir.tr"
            b->cur = jb;
        } else if (_t1589.tag == HirStmt_SWhile) {
            __auto_type cond = _t1589.data.SWhile.cond;
__auto_type body = _t1589.data.SWhile.body;
#line 479 "src/mir.tr"
            long long hdr = MirBuilder_new_block(b);
#line 480 "src/mir.tr"
            long long body_b = MirBuilder_new_block(b);
#line 481 "src/mir.tr"
            long long exit_b = MirBuilder_new_block(b);
#line 482 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(hdr));
#line 483 "src/mir.tr"
            b->cur = hdr;
#line 484 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, body_b, exit_b));
#line 485 "src/mir.tr"
            b->cur = body_b;
#line 486 "src/mir.tr"
            List_i64_append(b->loop_continue, hdr);
#line 487 "src/mir.tr"
            List_i64_append(b->loop_break, exit_b);
#line 488 "src/mir.tr"
            lower_stmts(b, body);
#line 489 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 490 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 491 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 491 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(hdr));
            }
#line 492 "src/mir.tr"
            b->cur = exit_b;
        } else if (_t1589.tag == HirStmt_SFor) {
            __auto_type fiter = _t1589.data.SFor.iter;
__auto_type fbody = _t1589.data.SFor.body;
#line 499 "src/mir.tr"
            long long for_hdr = MirBuilder_new_block(b);
#line 500 "src/mir.tr"
            long long for_body = MirBuilder_new_block(b);
#line 501 "src/mir.tr"
            long long for_exit = MirBuilder_new_block(b);
#line 502 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(for_hdr));
#line 503 "src/mir.tr"
            b->cur = for_hdr;
#line 504 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(fiter, for_body, for_exit));
#line 505 "src/mir.tr"
            b->cur = for_body;
#line 506 "src/mir.tr"
            List_i64_append(b->loop_continue, for_hdr);
#line 507 "src/mir.tr"
            List_i64_append(b->loop_break, for_exit);
#line 508 "src/mir.tr"
            lower_stmts(b, fbody);
#line 509 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 510 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 511 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 511 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(for_hdr));
            }
#line 512 "src/mir.tr"
            b->cur = for_exit;
        } else if (_t1589.tag == HirStmt_SForUnpack) {
            __auto_type fuiter = _t1589.data.SForUnpack.iter;
__auto_type fubody = _t1589.data.SForUnpack.body;
#line 514 "src/mir.tr"
            long long fu_hdr = MirBuilder_new_block(b);
#line 515 "src/mir.tr"
            long long fu_body = MirBuilder_new_block(b);
#line 516 "src/mir.tr"
            long long fu_exit = MirBuilder_new_block(b);
#line 517 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(fu_hdr));
#line 518 "src/mir.tr"
            b->cur = fu_hdr;
#line 519 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(fuiter, fu_body, fu_exit));
#line 520 "src/mir.tr"
            b->cur = fu_body;
#line 521 "src/mir.tr"
            List_i64_append(b->loop_continue, fu_hdr);
#line 522 "src/mir.tr"
            List_i64_append(b->loop_break, fu_exit);
#line 523 "src/mir.tr"
            lower_stmts(b, fubody);
#line 524 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 525 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 526 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 526 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fu_hdr));
            }
#line 527 "src/mir.tr"
            b->cur = fu_exit;
        } else if (_t1589.tag == HirStmt_STry) {
            __auto_type try_body = _t1589.data.STry.try_body;
__auto_type catches = _t1589.data.STry.catches;
__auto_type finally_b = _t1589.data.STry.finally_b;
#line 535 "src/mir.tr"
            long long try_b = MirBuilder_new_block(b);
#line 536 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 536 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_b));
            }
#line 537 "src/mir.tr"
            b->cur = try_b;
#line 538 "src/mir.tr"
            List_ptr_append(b->if_bodies, _tr_obj_retain(try_body));
#line 539 "src/mir.tr"
            lower_stmts(b, try_body);
#line 540 "src/mir.tr"
            long long tci = 0LL;
#line 541 "src/mir.tr"
            while ((tci < catches->len)) {
#line 542 "src/mir.tr"
                HirCatchClause* tcc = (*((HirCatchClause**)List_ptr_get(catches, tci)));
#line 543 "src/mir.tr"
                long long catch_b = MirBuilder_new_block(b);
#line 544 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 544 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(catch_b));
                }
#line 545 "src/mir.tr"
                b->cur = catch_b;
#line 546 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(tcc->body));
#line 547 "src/mir.tr"
                lower_stmts(b, tcc->body);
#line 548 "src/mir.tr"
                tci = (tci + 1LL);
            }
#line 549 "src/mir.tr"
            long long fin_b = MirBuilder_new_block(b);
#line 550 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 550 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fin_b));
            }
#line 551 "src/mir.tr"
            b->cur = fin_b;
#line 552 "src/mir.tr"
            List_ptr_append(b->if_bodies, _tr_obj_retain(finally_b));
#line 553 "src/mir.tr"
            lower_stmts(b, finally_b);
#line 554 "src/mir.tr"
            long long try_after = MirBuilder_new_block(b);
#line 555 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 555 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_after));
            }
#line 556 "src/mir.tr"
            b->cur = try_after;
        } else if (_t1589.tag == HirStmt_SMatch) {
            __auto_type msubj = _t1589.data.SMatch.expr;
__auto_type marms = _t1589.data.SMatch.arms;
#line 563 "src/mir.tr"
            long long m_exit = MirBuilder_new_block(b);
#line 564 "src/mir.tr"
            long long mai = 0LL;
#line 565 "src/mir.tr"
            while ((mai < marms->len)) {
#line 566 "src/mir.tr"
                HirMatchArm* marm = ((HirMatchArm*)List_ptr_get(marms, mai));
#line 567 "src/mir.tr"
                long long arm_body = MirBuilder_new_block(b);
#line 568 "src/mir.tr"
                long long arm_next = MirBuilder_new_block(b);
#line 569 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TBranch(msubj, arm_body, arm_next));
#line 570 "src/mir.tr"
                b->cur = arm_body;
#line 571 "src/mir.tr"
                if ((((unsigned long long)(marm->guard)) != ((unsigned long long)(0LL)))) {
#line 572 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(marm->guard));
                }
#line 573 "src/mir.tr"
                if ((b->in_unsafe == 0LL)) {
#line 573 "src/mir.tr"
                    List_ptr_append(b->if_bodies, _tr_obj_retain(marm->body));
                }
#line 574 "src/mir.tr"
                lower_stmts(b, marm->body);
#line 575 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 575 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(m_exit));
                }
#line 576 "src/mir.tr"
                b->cur = arm_next;
#line 577 "src/mir.tr"
                mai = (mai + 1LL);
            }
#line 578 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 578 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(m_exit));
            }
#line 579 "src/mir.tr"
            b->cur = m_exit;
        } else if (_t1589.tag == HirStmt_SAssert) {
            __auto_type acond = _t1589.data.SAssert.cond;
__auto_type amsg = _t1589.data.SAssert.msg;
#line 581 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(acond));
#line 582 "src/mir.tr"
            if ((((unsigned long long)(amsg)) != ((unsigned long long)(0LL)))) {
#line 583 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(amsg));
            }
        } else if (_t1589.tag == HirStmt_SUnsafe) {
            __auto_type ubody = _t1589.data.SUnsafe.body;
#line 603 "src/mir.tr"
            b->in_unsafe = (b->in_unsafe + 1LL);
#line 604 "src/mir.tr"
            lower_stmts(b, ubody);
#line 605 "src/mir.tr"
            b->in_unsafe = (b->in_unsafe - 1LL);
        } else if (_t1589.tag == HirStmt_SRaise) {
            __auto_type rval = _t1589.data.SRaise.val;
#line 610 "src/mir.tr"
            if ((((unsigned long long)(rval)) != ((unsigned long long)(0LL)))) {
#line 611 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(rval));
            }
        } else if (_t1589.tag == HirStmt_SWith) {
            __auto_type witems = _t1589.data.SWith.items;
__auto_type wbody = _t1589.data.SWith.body;
#line 616 "src/mir.tr"
            long long wi = 0LL;
#line 617 "src/mir.tr"
            while ((wi < witems->len)) {
#line 618 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(((HirExpr*)List_ptr_get(witems, wi))));
#line 619 "src/mir.tr"
                wi = (wi + 1LL);
            }
#line 620 "src/mir.tr"
            lower_stmts(b, wbody);
        } else if (_t1589.tag == HirStmt_SMultiLet) {
            __auto_type mlval = _t1589.data.SMultiLet.val;
#line 625 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(mlval));
        } else if (_t1589.tag == HirStmt_SLineMarker) {
            __auto_type _ = _t1589.data.SLineMarker.n;
#line 627 "src/mir.tr"
            /* pass */
        } else if (_t1589.tag == HirStmt_SAutoDrop) {
#line 629 "src/mir.tr"
            /* pass */
        } else if (_t1589.tag == HirStmt_SBreak) {
            __auto_type _ = _t1589.data.SBreak.val;
#line 637 "src/mir.tr"
            if ((b->loop_break->len > 0LL)) {
#line 638 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->loop_break, (b->loop_break->len - 1LL))));
            } else {
#line 640 "src/mir.tr"
                b->complete = false;
            }
        } else if (_t1589.tag == HirStmt_SContinue) {
#line 644 "src/mir.tr"
            if ((b->loop_continue->len > 0LL)) {
#line 645 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->loop_continue, (b->loop_continue->len - 1LL))));
            } else {
#line 647 "src/mir.tr"
                b->complete = false;
            }
        } else if (_t1589.tag == HirStmt_SPass) {
#line 654 "src/mir.tr"
            b->complete = false;
        } else if (_t1589.tag == HirStmt_SDefer) {
            __auto_type dstmt = _t1589.data.SDefer.stmt;
#line 659 "src/mir.tr"
            b->complete = false;
#line 660 "src/mir.tr"
            List_ptr_append(b->defers, dstmt);
        } else if (_t1589.tag == HirStmt_SSpawn) {
            __auto_type sexpr = _t1589.data.SSpawn.expr;
#line 663 "src/mir.tr"
            b->complete = false;
#line 664 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sexpr));
        } else if (_t1589.tag == HirStmt_STaskGroup) {
            __auto_type tgbody = _t1589.data.STaskGroup.body;
#line 667 "src/mir.tr"
            b->complete = false;
#line 668 "src/mir.tr"
            lower_stmts(b, tgbody);
        } else if (_t1589.tag == HirStmt_SGpuBlock) {
            __auto_type gbody = _t1589.data.SGpuBlock.body;
#line 670 "src/mir.tr"
            b->complete = false;
#line 671 "src/mir.tr"
            lower_stmts(b, gbody);
        } else if (_t1589.tag == HirStmt_SFree) {
            __auto_type fname = _t1589.data.SFree.name;
#line 674 "src/mir.tr"
            b->complete = false;
#line 675 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MAssign(fname, ((HirExpr*)(0LL))));
        } else if (_t1589.tag == HirStmt_SChanSelect) {
            __auto_type sarms = _t1589.data.SChanSelect.cases;
#line 679 "src/mir.tr"
            b->complete = false;
#line 680 "src/mir.tr"
            long long sel_exit = MirBuilder_new_block(b);
#line 681 "src/mir.tr"
            long long sel_entry = b->cur;
#line 682 "src/mir.tr"
            long long sai = 0LL;
#line 683 "src/mir.tr"
            while ((sai < sarms->len)) {
#line 684 "src/mir.tr"
                HirChanSelectArm* sarm = (*((HirChanSelectArm**)List_ptr_get(sarms, sai)));
#line 685 "src/mir.tr"
                long long sel_arm = MirBuilder_new_block(b);
#line 686 "src/mir.tr"
                b->cur = sel_entry;
#line 687 "src/mir.tr"
                if (((sai + 1LL) < sarms->len)) {
#line 688 "src/mir.tr"
                    long long sel_next = MirBuilder_new_block(b);
#line 689 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TBranch(sarm->chan_expr, sel_arm, sel_next));
#line 690 "src/mir.tr"
                    sel_entry = sel_next;
                } else {
#line 692 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_arm));
                }
#line 693 "src/mir.tr"
                b->cur = sel_arm;
#line 694 "src/mir.tr"
                if ((((unsigned long long)(sarm->chan_expr)) != ((unsigned long long)(0LL)))) {
#line 694 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->chan_expr));
                }
#line 695 "src/mir.tr"
                if ((((unsigned long long)(sarm->val_expr)) != ((unsigned long long)(0LL)))) {
#line 695 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->val_expr));
                }
#line 696 "src/mir.tr"
                if ((((unsigned long long)(sarm->timeout_ms)) != ((unsigned long long)(0LL)))) {
#line 696 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->timeout_ms));
                }
#line 697 "src/mir.tr"
                lower_stmts(b, sarm->body);
#line 698 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 698 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_exit));
                }
#line 699 "src/mir.tr"
                sai = (sai + 1LL);
            }
#line 700 "src/mir.tr"
            if ((sarms->len == 0LL)) {
#line 701 "src/mir.tr"
                b->cur = sel_entry;
#line 702 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_exit));
            }
#line 703 "src/mir.tr"
            b->cur = sel_exit;
        } else if (_t1589.tag == HirStmt_SAsm) {
#line 708 "src/mir.tr"
            b->complete = false;
#line 709 "src/mir.tr"
            if ((b->in_unsafe == 0LL)) {
#line 709 "src/mir.tr"
                MirBuilder_mark_unchecked(b, _tr_str_lit_len("asm", 3LL));
            }
        } else if (1) {
            __auto_type _ = _t1589;
#line 715 "src/mir.tr"
            b->complete = false;
#line 716 "src/mir.tr"
            MirBuilder_mark_unchecked(b, _tr_str_lit_len("statement", 9LL));
        }
#line 717 "src/mir.tr"
        i = (i + 1LL);
    }
#line 718 "src/mir.tr"
    HirBlock* _cltmp_t1608 = _tr_obj_retain(saved_hb);
    _tr_obj_release(b->cur_hb, _trdrop_HirBlock);
    b->cur_hb = _cltmp_t1608;
    _tr_obj_release(saved_hb, _trdrop_HirBlock);
}

__attribute__((hot)) void lower_defers(MirBuilder* b) {
#line 722 "src/mir.tr"
    if (((b->defers->len == 0LL) || (b->in_defer > 0LL))) {
#line 722 "src/mir.tr"
        return;
    }
#line 723 "src/mir.tr"
    b->in_defer = (b->in_defer + 1LL);
#line 724 "src/mir.tr"
    long long di = (b->defers->len - 1LL);
#line 725 "src/mir.tr"
    while ((di >= 0LL)) {
#line 726 "src/mir.tr"
        HirBlock* dhb = HirBlock_init();
#line 727 "src/mir.tr"
        ({ __auto_type _ord_t1609 = (((HirStmt*)List_ptr_get(b->defers, di))); List_ptr_append(dhb->stmts, _ord_t1609); });
#line 728 "src/mir.tr"
        lower_stmts(b, dhb);
#line 729 "src/mir.tr"
        di = (di - 1LL);
        _tr_obj_release(dhb, _trdrop_HirBlock);
    }
#line 730 "src/mir.tr"
    b->in_defer = (b->in_defer - 1LL);
}

__attribute__((hot)) MirFunction* lower_function(HirFunction* hf) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 733 "src/mir.tr"
    MirFunction* mf = ((MirFunction*)_tr_obj_alloc(sizeof(MirFunction)));
#line 734 "src/mir.tr"
    TrStr _sfo_t1610 = mf->name;
    mf->name = _tr_str_retain(hf->name);
    _tr_str_release(_sfo_t1610);
#line 735 "src/mir.tr"
    { void* _cfn_t1612 = (void*)((void*)List_TrStr_new()); void* _cfo_t1612 = (void*)(mf->params); mf->params = (List_TrStr*)_cfn_t1612; _tr_ar_coll(_cfo_t1612, ({ static const _TrDropDesc _tdd_t1611 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1611; })); }
#line 736 "src/mir.tr"
    long long pi = 0LL;
#line 737 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 738 "src/mir.tr"
        ({ __auto_type _ord_t1613 = (((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(mf->params, _ord_t1613); });
#line 739 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 740 "src/mir.tr"
    MirBuilder* b = MirBuilder_init();
#line 741 "src/mir.tr"
    b->cur = MirBuilder_new_block(b);
#line 742 "src/mir.tr"
    if (hf->is_unsafe) {
#line 742 "src/mir.tr"
        b->in_unsafe = 1LL;
    }
#line 743 "src/mir.tr"
    lower_stmts(b, hf->body);
#line 744 "src/mir.tr"
    if ((!MirBuilder_terminated(b))) {
#line 745 "src/mir.tr"
        lower_defers(b);
#line 746 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 746 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 747 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_make_TReturnVoid());
    }
#line 754 "src/mir.tr"
    long long rbi = 0LL;
#line 755 "src/mir.tr"
    while ((rbi < b->blocks->len)) {
#line 756 "src/mir.tr"
        MirBlock* rblk = ((MirBlock*)List_ptr_get(b->blocks, rbi));
#line 757 "src/mir.tr"
        long long rsi = 0LL;
#line 758 "src/mir.tr"
        while ((rsi < rblk->stmts->len)) {
#line 759 "src/mir.tr"
            __auto_type _t1614 = (*((MirStmt*)List_ptr_get(rblk->stmts, rsi)));
            if (_t1614.tag == MirStmt_MDeclare) {
                __auto_type rv = _t1614.data.MDeclare.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (_t1614.tag == MirStmt_MAssign) {
                __auto_type rv = _t1614.data.MAssign.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (_t1614.tag == MirStmt_MEval) {
                __auto_type rv = _t1614.data.MEval.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            }
#line 763 "src/mir.tr"
            rsi = (rsi + 1LL);
        }
#line 764 "src/mir.tr"
        __auto_type _t1615 = (*rblk->term);
        if (_t1615.tag == MirTerm_TBranch) {
            __auto_type rc = _t1615.data.TBranch.cond;
            collect_raw_borrows(rc, b->unsafe_pinned);
        } else if (_t1615.tag == MirTerm_TReturn) {
            __auto_type rv = _t1615.data.TReturn.value;
            collect_raw_borrows(rv, b->unsafe_pinned);
        } else if (1) {
            __auto_type _ = _t1615;
            /* pass */
        }
#line 768 "src/mir.tr"
        rbi = (rbi + 1LL);
    }
#line 769 "src/mir.tr"
    { void* _cfn_t1618 = (void*)(((List_ptr*)_tr_coll_retain(b->blocks))); void* _cfo_t1618 = (void*)(mf->blocks); mf->blocks = (List_ptr*)_cfn_t1618; _tr_ar_coll(_cfo_t1618, ({ static const _TrDropDesc _tdd_t1616 = {_TR_DK_OBJ, 0, _trdrop_MirBlock}; static const _TrDropDesc _tdd_t1617 = {_TR_DK_LIST_PTR, &_tdd_t1616, 0}; &_tdd_t1617; })); }
#line 770 "src/mir.tr"
    mf->complete = b->complete;
#line 771 "src/mir.tr"
    TrStr _sfo_t1619 = mf->unchecked;
    mf->unchecked = _tr_str_retain(b->unchecked);
    _tr_str_release(_sfo_t1619);
#line 772 "src/mir.tr"
    { void* _cfn_t1622 = (void*)(((List_ptr*)_tr_coll_retain(b->if_bodies))); void* _cfo_t1622 = (void*)(mf->if_bodies); mf->if_bodies = (List_ptr*)_cfn_t1622; _tr_ar_coll(_cfo_t1622, ({ static const _TrDropDesc _tdd_t1620 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t1621 = {_TR_DK_LIST_PTR, &_tdd_t1620, 0}; &_tdd_t1621; })); }
#line 773 "src/mir.tr"
    LiveSet* _cltmp_t1623 = _tr_obj_retain(b->unsafe_pinned);
    _tr_obj_release(mf->unsafe_pinned, _trdrop_LiveSet);
    mf->unsafe_pinned = _cltmp_t1623;
#line 774 "src/mir.tr"
    { void* _cfn_t1626 = (void*)(((List_ptr*)_tr_coll_retain(b->borrows))); void* _cfo_t1626 = (void*)(mf->borrows); mf->borrows = (List_ptr*)_cfn_t1626; _tr_ar_coll(_cfo_t1626, ({ static const _TrDropDesc _tdd_t1624 = {_TR_DK_OBJ, 0, _trdrop_BorrowEdge}; static const _TrDropDesc _tdd_t1625 = {_TR_DK_LIST_PTR, &_tdd_t1624, 0}; &_tdd_t1625; })); }
#line 775 "src/mir.tr"
    { void* _cfn_t1629 = (void*)(((List_ptr*)_tr_coll_retain(b->pwrites))); void* _cfo_t1629 = (void*)(mf->pwrites); mf->pwrites = (List_ptr*)_cfn_t1629; _tr_ar_coll(_cfo_t1629, ({ static const _TrDropDesc _tdd_t1627 = {_TR_DK_OBJ, 0, _trdrop_PWrite}; static const _TrDropDesc _tdd_t1628 = {_TR_DK_LIST_PTR, &_tdd_t1627, 0}; &_tdd_t1628; })); }
#line 779 "src/mir.tr"
    long long hbi = 0LL;
#line 780 "src/mir.tr"
    if ((((unsigned long long)(hf->borrow_borrowers)) == ((unsigned long long)(0LL)))) {
#line 780 "src/mir.tr"
        _tr_obj_release(b, _trdrop_MirBuilder);
        return mf;
    }
#line 781 "src/mir.tr"
    if ((((unsigned long long)(hf->borrow_sources)) == ((unsigned long long)(0LL)))) {
#line 781 "src/mir.tr"
        _tr_obj_release(b, _trdrop_MirBuilder);
        return mf;
    }
#line 782 "src/mir.tr"
    while (((hbi < hf->borrow_borrowers->len) && (hbi < hf->borrow_sources->len))) {
#line 783 "src/mir.tr"
        bool he_dup = false;
#line 784 "src/mir.tr"
        long long hdi = 0LL;
#line 785 "src/mir.tr"
        while ((hdi < mf->borrows->len)) {
#line 786 "src/mir.tr"
            if ((({ __auto_type _ord_t1630 = (((BorrowEdge*)List_ptr_get(mf->borrows, hdi))->borrower); __auto_type _wr = (({ TrStr _cmpa_t1631 = (_ord_t1630); TrStr _cmpb_t1632 = (List_TrStr_get(hf->borrow_borrowers, hbi)); _Bool _cmpr_t1633 = _tr_str_eqv(_cmpa_t1631, _cmpb_t1632); _tr_str_release(_cmpb_t1632); _cmpr_t1633; })); _wr; }) && ({ __auto_type _ord_t1634 = (((BorrowEdge*)List_ptr_get(mf->borrows, hdi))->source); __auto_type _wr = (({ TrStr _cmpa_t1635 = (_ord_t1634); TrStr _cmpb_t1636 = (List_TrStr_get(hf->borrow_sources, hbi)); _Bool _cmpr_t1637 = _tr_str_eqv(_cmpa_t1635, _cmpb_t1636); _tr_str_release(_cmpb_t1636); _cmpr_t1637; })); _wr; }))) {
#line 786 "src/mir.tr"
                he_dup = true;
            }
#line 787 "src/mir.tr"
            hdi = (hdi + 1LL);
        }
#line 788 "src/mir.tr"
        if (he_dup) {
#line 789 "src/mir.tr"
            hbi = (hbi + 1LL);
#line 790 "src/mir.tr"
            continue;
        }
#line 791 "src/mir.tr"
        BorrowEdge* he = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 792 "src/mir.tr"
        TrStr _sfo_t1638 = he->borrower;
        he->borrower = List_TrStr_get(hf->borrow_borrowers, hbi);
        _tr_str_release(_sfo_t1638);
#line 793 "src/mir.tr"
        TrStr _sfo_t1639 = he->source;
        he->source = List_TrStr_get(hf->borrow_sources, hbi);
        _tr_str_release(_sfo_t1639);
#line 794 "src/mir.tr"
        TrStr _sfo_t1640 = he->path;
        he->path = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t1640);
#line 795 "src/mir.tr"
        he->decl_idx = (-1LL);
#line 796 "src/mir.tr"
        he->check_only = false;
#line 797 "src/mir.tr"
        TrStr _sfo_t1641 = he->chk_path;
        he->chk_path = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t1641);
#line 798 "src/mir.tr"
        he->via_collection = false;
#line 799 "src/mir.tr"
        he->decl_block = (-1LL);
#line 801 "src/mir.tr"
        List_ptr_append(mf->borrows, _tr_obj_retain(he));
#line 802 "src/mir.tr"
        hbi = (hbi + 1LL);
        _tr_obj_release(he, _trdrop_BorrowEdge);
    }
#line 803 "src/mir.tr"
    _tr_obj_release(b, _trdrop_MirBuilder);
    return mf;
}

__attribute__((hot)) MirProgram* lower_program(HirProgram* hir) {
#line 806 "src/mir.tr"
    MirProgram* mp = MirProgram_init();
#line 807 "src/mir.tr"
    long long i = 0LL;
#line 808 "src/mir.tr"
    while ((i < hir->functions->len)) {
#line 809 "src/mir.tr"
        ({ MirFunction* _ord_t1642 = (lower_function(((HirFunction*)List_ptr_get(hir->functions, i)))); List_ptr_append(mp->functions, _tr_obj_retain(_ord_t1642)); _tr_obj_release(_ord_t1642, _trdrop_MirFunction); });
#line 810 "src/mir.tr"
        i = (i + 1LL);
    }
#line 811 "src/mir.tr"
    return mp;
}

__attribute__((hot)) bool set_contains(List_TrStr* v, TrStr s) {
#line 821 "src/mir.tr"
    long long i = 0LL;
#line 822 "src/mir.tr"
    while ((i < v->len)) {
#line 823 "src/mir.tr"
        if (({ TrStr _cmpa_t1643 = (List_TrStr_get(v, i)); TrStr _cmpb_t1644 = (s); _Bool _cmpr_t1645 = _tr_str_eqv(_cmpa_t1643, _cmpb_t1644); _tr_str_release(_cmpa_t1643); _cmpr_t1645; })) {
#line 823 "src/mir.tr"
            return true;
        }
#line 824 "src/mir.tr"
        i = (i + 1LL);
    }
#line 825 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool set_add(List_TrStr* v, TrStr s) {
#line 828 "src/mir.tr"
    if (set_contains(v, s)) {
#line 828 "src/mir.tr"
        return false;
    }
#line 829 "src/mir.tr"
    List_TrStr_append(v, s);
#line 830 "src/mir.tr"
    return true;
}

__attribute__((hot)) void collect_uses(HirExpr* e, List_TrStr* out) {
#line 834 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 834 "src/mir.tr"
        return;
    }
#line 835 "src/mir.tr"
    __auto_type _t1646 = (*e);
    if (_t1646.tag == HirExpr_EIdent) {
        __auto_type nm = _t1646.data.EIdent.name;
        set_add(out, nm);
    } else if (_t1646.tag == HirExpr_EBinOp) {
        __auto_type l = _t1646.data.EBinOp.left;
__auto_type r = _t1646.data.EBinOp.right;
#line 838 "src/mir.tr"
        collect_uses(l, out);
#line 839 "src/mir.tr"
        collect_uses(r, out);
    } else if (_t1646.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t1646.data.EUnaryOp.expr;
        collect_uses(x, out);
    } else if (_t1646.tag == HirExpr_ECall) {
        __auto_type callee = _t1646.data.ECall.callee;
__auto_type args = _t1646.data.ECall.args;
#line 842 "src/mir.tr"
        collect_uses(callee, out);
#line 843 "src/mir.tr"
        long long i = 0LL;
#line 844 "src/mir.tr"
        while ((i < args->len)) {
#line 845 "src/mir.tr"
            collect_uses(((HirExpr*)List_ptr_get(args, i)), out);
#line 846 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1646.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1646.data.EMethodCall.obj;
__auto_type args = _t1646.data.EMethodCall.args;
#line 848 "src/mir.tr"
        collect_uses(obj, out);
#line 849 "src/mir.tr"
        long long i = 0LL;
#line 850 "src/mir.tr"
        while ((i < args->len)) {
#line 851 "src/mir.tr"
            collect_uses(((HirExpr*)List_ptr_get(args, i)), out);
#line 852 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1646.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1646.data.EPropAccess.obj;
        collect_uses(obj, out);
    } else if (_t1646.tag == HirExpr_EIndex) {
        __auto_type obj = _t1646.data.EIndex.obj;
__auto_type idx = _t1646.data.EIndex._tr_v_index;
#line 855 "src/mir.tr"
        collect_uses(obj, out);
#line 856 "src/mir.tr"
        collect_uses(idx, out);
    } else if (_t1646.tag == HirExpr_ECast) {
        __auto_type x = _t1646.data.ECast.expr;
        collect_uses(x, out);
    } else if (_t1646.tag == HirExpr_EAwait) {
        __auto_type x = _t1646.data.EAwait.expr;
        collect_uses(x, out);
    } else if (_t1646.tag == HirExpr_EIfElse) {
        __auto_type c = _t1646.data.EIfElse.cond;
__auto_type t = _t1646.data.EIfElse.then_e;
__auto_type f = _t1646.data.EIfElse.else_e;
#line 860 "src/mir.tr"
        collect_uses(c, out);
#line 861 "src/mir.tr"
        collect_uses(t, out);
#line 862 "src/mir.tr"
        collect_uses(f, out);
    } else if (1) {
        __auto_type _ = _t1646;
        /* pass */
    }
}

__attribute__((hot)) void collect_raw_borrows(HirExpr* e, LiveSet* out) {
#line 877 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 877 "src/mir.tr"
        return;
    }
#line 878 "src/mir.tr"
    __auto_type _t1647 = (*e);
    if (_t1647.tag == HirExpr_ECast) {
        __auto_type inner = _t1647.data.ECast.expr;
__auto_type ty = _t1647.data.ECast.target_ty;
#line 880 "src/mir.tr"
        if (_tr_str_eqv((ty->name), (_tr_str_lit_len("Pointer", 7LL)))) {
#line 881 "src/mir.tr"
            __auto_type _t1648 = (*inner);
            if (_t1648.tag == HirExpr_EIdent) {
                __auto_type nm = _t1648.data.EIdent.name;
                bool _a = LiveSet_add(out, nm);
            } else if (1) {
                __auto_type _ = _t1648;
                /* pass */
            }
        }
#line 884 "src/mir.tr"
        collect_raw_borrows(inner, out);
    } else if (_t1647.tag == HirExpr_EUnaryOp) {
        __auto_type op = _t1647.data.EUnaryOp.op;
__auto_type inner = _t1647.data.EUnaryOp.expr;
#line 886 "src/mir.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("&", 1LL)))) {
#line 887 "src/mir.tr"
            __auto_type _t1649 = (*inner);
            if (_t1649.tag == HirExpr_EIdent) {
                __auto_type nm = _t1649.data.EIdent.name;
                bool _b = LiveSet_add(out, nm);
            } else if (1) {
                __auto_type _ = _t1649;
                /* pass */
            }
        }
#line 890 "src/mir.tr"
        collect_raw_borrows(inner, out);
    } else if (_t1647.tag == HirExpr_EBinOp) {
        __auto_type l = _t1647.data.EBinOp.left;
__auto_type r = _t1647.data.EBinOp.right;
#line 892 "src/mir.tr"
        collect_raw_borrows(l, out);
#line 893 "src/mir.tr"
        collect_raw_borrows(r, out);
    } else if (_t1647.tag == HirExpr_ECall) {
        __auto_type callee = _t1647.data.ECall.callee;
__auto_type args = _t1647.data.ECall.args;
#line 895 "src/mir.tr"
        collect_raw_borrows(callee, out);
#line 896 "src/mir.tr"
        long long i = 0LL;
#line 897 "src/mir.tr"
        while ((i < args->len)) {
#line 898 "src/mir.tr"
            collect_raw_borrows(((HirExpr*)List_ptr_get(args, i)), out);
#line 899 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1647.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1647.data.EMethodCall.obj;
__auto_type args = _t1647.data.EMethodCall.args;
#line 901 "src/mir.tr"
        collect_raw_borrows(obj, out);
#line 902 "src/mir.tr"
        long long i = 0LL;
#line 903 "src/mir.tr"
        while ((i < args->len)) {
#line 904 "src/mir.tr"
            collect_raw_borrows(((HirExpr*)List_ptr_get(args, i)), out);
#line 905 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1647.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1647.data.EPropAccess.obj;
        collect_raw_borrows(obj, out);
    } else if (_t1647.tag == HirExpr_EIndex) {
        __auto_type obj = _t1647.data.EIndex.obj;
__auto_type idx = _t1647.data.EIndex._tr_v_index;
#line 908 "src/mir.tr"
        collect_raw_borrows(obj, out);
#line 909 "src/mir.tr"
        collect_raw_borrows(idx, out);
    } else if (_t1647.tag == HirExpr_EAwait) {
        __auto_type x = _t1647.data.EAwait.expr;
        collect_raw_borrows(x, out);
    } else if (_t1647.tag == HirExpr_EIfElse) {
        __auto_type c = _t1647.data.EIfElse.cond;
__auto_type t = _t1647.data.EIfElse.then_e;
__auto_type f = _t1647.data.EIfElse.else_e;
#line 912 "src/mir.tr"
        collect_raw_borrows(c, out);
#line 913 "src/mir.tr"
        collect_raw_borrows(t, out);
#line 914 "src/mir.tr"
        collect_raw_borrows(f, out);
    } else if (1) {
        __auto_type _ = _t1647;
        /* pass */
    }
}

__attribute__((hot)) void add_exposed(HirExpr* e, List_TrStr* gen, List_TrStr* kill) {
#line 922 "src/mir.tr"
    List_TrStr* tmp = (void*)List_TrStr_new();
#line 923 "src/mir.tr"
    collect_uses(e, tmp);
#line 924 "src/mir.tr"
    long long i = 0LL;
#line 925 "src/mir.tr"
    while ((i < tmp->len)) {
#line 926 "src/mir.tr"
        if (({ TrStr _at_t1650 = (List_TrStr_get(tmp, i)); __auto_type _wr = ((!set_contains(kill, _at_t1650))); _tr_str_release(_at_t1650); _wr; })) {
#line 926 "src/mir.tr"
            ({ TrStr _at_t1651 = (List_TrStr_get(tmp, i)); set_add(gen, _at_t1651); _tr_str_release(_at_t1651); });
        }
#line 927 "src/mir.tr"
        i = (i + 1LL);
    }
    List_TrStr_free(tmp);
}

__attribute__((hot)) void block_use_def(MirBlock* blk, List_TrStr* gen, List_TrStr* kill) {
#line 932 "src/mir.tr"
    long long i = 0LL;
#line 933 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 934 "src/mir.tr"
        __auto_type _t1652 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t1652.tag == MirStmt_MDeclare) {
            __auto_type p = _t1652.data.MDeclare.place;
__auto_type val = _t1652.data.MDeclare.value;
#line 936 "src/mir.tr"
            add_exposed(val, gen, kill);
#line 937 "src/mir.tr"
            set_add(kill, p);
        } else if (_t1652.tag == MirStmt_MAssign) {
            __auto_type p = _t1652.data.MAssign.place;
__auto_type val = _t1652.data.MAssign.value;
#line 939 "src/mir.tr"
            add_exposed(val, gen, kill);
#line 940 "src/mir.tr"
            set_add(kill, p);
        } else if (_t1652.tag == MirStmt_MEval) {
            __auto_type val = _t1652.data.MEval.value;
            add_exposed(val, gen, kill);
        }
#line 942 "src/mir.tr"
        i = (i + 1LL);
    }
#line 943 "src/mir.tr"
    __auto_type _t1653 = (*blk->term);
    if (_t1653.tag == MirTerm_TBranch) {
        __auto_type cond = _t1653.data.TBranch.cond;
        add_exposed(cond, gen, kill);
    } else if (_t1653.tag == MirTerm_TReturn) {
        __auto_type val = _t1653.data.TReturn.value;
        add_exposed(val, gen, kill);
    } else if (1) {
        __auto_type _ = _t1653;
        /* pass */
    }
}

__attribute__((hot)) void block_succs(MirBlock* blk, List_i64* out) {
#line 949 "src/mir.tr"
    __auto_type _t1654 = (*blk->term);
    if (_t1654.tag == MirTerm_TGoto) {
        __auto_type n = _t1654.data.TGoto.target;
        List_i64_append(out, n);
    } else if (_t1654.tag == MirTerm_TBranch) {
        __auto_type t = _t1654.data.TBranch.t;
__auto_type e = _t1654.data.TBranch.e;
#line 952 "src/mir.tr"
        List_i64_append(out, t);
#line 953 "src/mir.tr"
        List_i64_append(out, e);
    } else if (1) {
        __auto_type _ = _t1654;
        /* pass */
    }
}

__attribute__((hot)) List_ptr* compute_liveness(MirFunction* mf) {
#line 1053 "src/mir.tr"
    long long n = mf->blocks->len;
#line 1054 "src/mir.tr"
    List_ptr* uses = (void*)List_ptr_new();
#line 1055 "src/mir.tr"
    List_ptr* defs = (void*)List_ptr_new();
#line 1056 "src/mir.tr"
    List_ptr* live_in = (void*)List_ptr_new();
#line 1057 "src/mir.tr"
    List_ptr* live_out = (void*)List_ptr_new();
#line 1058 "src/mir.tr"
    long long i = 0LL;
#line 1059 "src/mir.tr"
    while ((i < n)) {
#line 1060 "src/mir.tr"
        LiveSet* u = LiveSet_init();
#line 1061 "src/mir.tr"
        LiveSet* d = LiveSet_init();
#line 1062 "src/mir.tr"
        block_use_def(((MirBlock*)List_ptr_get(mf->blocks, i)), u->items, d->items);
#line 1063 "src/mir.tr"
        List_ptr_append(uses, _tr_obj_retain(u));
#line 1064 "src/mir.tr"
        List_ptr_append(defs, _tr_obj_retain(d));
#line 1065 "src/mir.tr"
        List_ptr_append(live_in, LiveSet_init());
#line 1066 "src/mir.tr"
        List_ptr_append(live_out, LiveSet_init());
#line 1067 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(u, _trdrop_LiveSet);
        _tr_obj_release(d, _trdrop_LiveSet);
    }
#line 1068 "src/mir.tr"
    bool changed = true;
#line 1069 "src/mir.tr"
    while (changed) {
#line 1070 "src/mir.tr"
        changed = false;
#line 1071 "src/mir.tr"
        long long bi = (n - 1LL);
#line 1072 "src/mir.tr"
        while ((bi >= 0LL)) {
#line 1073 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 1074 "src/mir.tr"
            List_i64* sl = (void*)List_i64_new();
#line 1075 "src/mir.tr"
            block_succs(blk, sl);
#line 1076 "src/mir.tr"
            long long si = 0LL;
#line 1077 "src/mir.tr"
            while ((si < sl->len)) {
#line 1078 "src/mir.tr"
                if (({ __auto_type _ord_t1655 = (((LiveSet*)List_ptr_get(live_out, bi))); __auto_type _ord_t1656 = (((LiveSet*)List_ptr_get(live_in, List_i64_get(sl, si)))); __auto_type _wr = (LiveSet_union_in(_ord_t1655, _ord_t1656)); _wr; })) {
#line 1078 "src/mir.tr"
                    changed = true;
                }
#line 1079 "src/mir.tr"
                si = (si + 1LL);
            }
#line 1080 "src/mir.tr"
            if (({ __auto_type _ord_t1657 = (((LiveSet*)List_ptr_get(live_in, bi))); __auto_type _ord_t1658 = (((LiveSet*)List_ptr_get(uses, bi))); __auto_type _wr = (LiveSet_union_in(_ord_t1657, _ord_t1658)); _wr; })) {
#line 1080 "src/mir.tr"
                changed = true;
            }
#line 1081 "src/mir.tr"
            if (({ __auto_type _ord_t1659 = (((LiveSet*)List_ptr_get(live_in, bi))); __auto_type _ord_t1660 = (((LiveSet*)List_ptr_get(live_out, bi))); __auto_type _ord_t1661 = (((LiveSet*)List_ptr_get(defs, bi))); __auto_type _wr = (LiveSet_union_except(_ord_t1659, _ord_t1660, _ord_t1661)); _wr; })) {
#line 1081 "src/mir.tr"
                changed = true;
            }
#line 1082 "src/mir.tr"
            bi = (bi - 1LL);
            List_i64_free(sl);
        }
    }
#line 1083 "src/mir.tr"
    List_ptr_free_obj(uses, _trdrop_LiveSet);
    List_ptr_free_obj(defs, _trdrop_LiveSet);
    List_ptr_free_obj(live_in, _trdrop_LiveSet);
    return live_out;
}

__attribute__((hot)) void collect_moves(HirExpr* e, List_TrStr* out) {
#line 1104 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1104 "src/mir.tr"
        return;
    }
#line 1105 "src/mir.tr"
    __auto_type _t1662 = (*e);
    if (_t1662.tag == HirExpr_EIdent) {
        __auto_type nm = _t1662.data.EIdent.name;
__auto_type ismv = _t1662.data.EIdent.is_move;
#line 1107 "src/mir.tr"
        if (ismv) {
#line 1107 "src/mir.tr"
            set_add(out, nm);
        }
    } else if (_t1662.tag == HirExpr_EBinOp) {
        __auto_type l = _t1662.data.EBinOp.left;
__auto_type r = _t1662.data.EBinOp.right;
#line 1109 "src/mir.tr"
        collect_moves(l, out);
#line 1110 "src/mir.tr"
        collect_moves(r, out);
    } else if (_t1662.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t1662.data.EUnaryOp.expr;
        collect_moves(x, out);
    } else if (_t1662.tag == HirExpr_ECall) {
        __auto_type callee = _t1662.data.ECall.callee;
__auto_type args = _t1662.data.ECall.args;
#line 1113 "src/mir.tr"
        collect_moves(callee, out);
#line 1114 "src/mir.tr"
        long long i = 0LL;
#line 1115 "src/mir.tr"
        while ((i < args->len)) {
#line 1116 "src/mir.tr"
            collect_moves(((HirExpr*)List_ptr_get(args, i)), out);
#line 1117 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1662.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1662.data.EMethodCall.obj;
__auto_type args = _t1662.data.EMethodCall.args;
#line 1119 "src/mir.tr"
        collect_moves(obj, out);
#line 1120 "src/mir.tr"
        long long i = 0LL;
#line 1121 "src/mir.tr"
        while ((i < args->len)) {
#line 1122 "src/mir.tr"
            collect_moves(((HirExpr*)List_ptr_get(args, i)), out);
#line 1123 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1662.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1662.data.EPropAccess.obj;
        collect_moves(obj, out);
    } else if (_t1662.tag == HirExpr_EIndex) {
        __auto_type obj = _t1662.data.EIndex.obj;
__auto_type idx = _t1662.data.EIndex._tr_v_index;
#line 1126 "src/mir.tr"
        collect_moves(obj, out);
#line 1127 "src/mir.tr"
        collect_moves(idx, out);
    } else if (_t1662.tag == HirExpr_ECast) {
        __auto_type x = _t1662.data.ECast.expr;
        collect_moves(x, out);
    } else if (_t1662.tag == HirExpr_EAwait) {
        __auto_type x = _t1662.data.EAwait.expr;
        collect_moves(x, out);
    } else if (_t1662.tag == HirExpr_EIfElse) {
        __auto_type c = _t1662.data.EIfElse.cond;
__auto_type t = _t1662.data.EIfElse.then_e;
__auto_type f = _t1662.data.EIfElse.else_e;
#line 1131 "src/mir.tr"
        collect_moves(c, out);
#line 1132 "src/mir.tr"
        collect_moves(t, out);
#line 1133 "src/mir.tr"
        collect_moves(f, out);
    } else if (1) {
        __auto_type _ = _t1662;
        /* pass */
    }
}

__attribute__((hot)) bool is_free_fn(TrStr n) {
#line 1138 "src/mir.tr"
    return (((((_tr_str_eqv((n), (_tr_str_lit_len("dealloc", 7LL))) || _tr_str_eqv((n), (_tr_str_lit_len("free", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_c_free", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_free", 8LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_str_release", 15LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_str_free", 12LL))));
}

__attribute__((hot)) TrStr free_target(HirExpr* arg) {
#line 1143 "src/mir.tr"
    if ((((unsigned long long)(arg)) == ((unsigned long long)(0LL)))) {
#line 1143 "src/mir.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 1144 "src/mir.tr"
    __auto_type _t1663 = (*arg);
    if (_t1663.tag == HirExpr_EIdent) {
        __auto_type n = _t1663.data.EIdent.name;
        TrStr _trret175 = _tr_str_retain(n);
        return _trret175;
    } else if (_t1663.tag == HirExpr_ECast) {
        __auto_type x = _t1663.data.ECast.expr;
        return free_target(x);
    } else if (1) {
        __auto_type _ = _t1663;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) void collect_frees(HirExpr* e, List_TrStr* out) {
#line 1157 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1157 "src/mir.tr"
        return;
    }
#line 1158 "src/mir.tr"
    __auto_type _t1664 = (*e);
    if (_t1664.tag == HirExpr_ECall) {
        __auto_type callee = _t1664.data.ECall.callee;
__auto_type args = _t1664.data.ECall.args;
#line 1160 "src/mir.tr"
        if ((((unsigned long long)(callee)) != ((unsigned long long)(0LL)))) {
#line 1161 "src/mir.tr"
            __auto_type _t1665 = (*callee);
            if (_t1665.tag == HirExpr_EIdent) {
                __auto_type cn = _t1665.data.EIdent.name;
#line 1163 "src/mir.tr"
                if ((is_free_fn(cn) && (args->len > 0LL))) {
#line 1164 "src/mir.tr"
                    TrStr ft = free_target(((HirExpr*)List_ptr_get(args, 0LL)));
#line 1165 "src/mir.tr"
                    if ((!_tr_str_eqv((ft), (_tr_str_lit_len("", 0LL))))) {
#line 1165 "src/mir.tr"
                        set_add(out, ft);
                    }
                    _tr_str_release(ft);
                }
            } else if (1) {
                __auto_type _ = _t1665;
                /* pass */
            }
        }
#line 1167 "src/mir.tr"
        collect_frees(callee, out);
#line 1168 "src/mir.tr"
        long long i = 0LL;
#line 1169 "src/mir.tr"
        while ((i < args->len)) {
#line 1170 "src/mir.tr"
            collect_frees(((HirExpr*)List_ptr_get(args, i)), out);
#line 1171 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1664.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1664.data.EMethodCall.obj;
__auto_type m = _t1664.data.EMethodCall.method;
__auto_type args = _t1664.data.EMethodCall.args;
#line 1173 "src/mir.tr"
        if (_tr_str_eqv((m), (_tr_str_lit_len("free", 4LL)))) {
#line 1174 "src/mir.tr"
            __auto_type _t1666 = (*obj);
            if (_t1666.tag == HirExpr_EIdent) {
                __auto_type on = _t1666.data.EIdent.name;
                set_add(out, on);
            } else if (1) {
                __auto_type _ = _t1666;
                /* pass */
            }
        }
#line 1177 "src/mir.tr"
        collect_frees(obj, out);
#line 1178 "src/mir.tr"
        long long j = 0LL;
#line 1179 "src/mir.tr"
        while ((j < args->len)) {
#line 1180 "src/mir.tr"
            collect_frees(((HirExpr*)List_ptr_get(args, j)), out);
#line 1181 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (_t1664.tag == HirExpr_EBinOp) {
        __auto_type l = _t1664.data.EBinOp.left;
__auto_type r = _t1664.data.EBinOp.right;
#line 1183 "src/mir.tr"
        collect_frees(l, out);
#line 1184 "src/mir.tr"
        collect_frees(r, out);
    } else if (_t1664.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t1664.data.EUnaryOp.expr;
        collect_frees(x, out);
    } else if (_t1664.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1664.data.EPropAccess.obj;
        collect_frees(obj, out);
    } else if (_t1664.tag == HirExpr_EIndex) {
        __auto_type obj = _t1664.data.EIndex.obj;
__auto_type idx = _t1664.data.EIndex._tr_v_index;
#line 1188 "src/mir.tr"
        collect_frees(obj, out);
#line 1189 "src/mir.tr"
        collect_frees(idx, out);
    } else if (_t1664.tag == HirExpr_ECast) {
        __auto_type x = _t1664.data.ECast.expr;
        collect_frees(x, out);
    } else if (_t1664.tag == HirExpr_EAwait) {
        __auto_type x = _t1664.data.EAwait.expr;
        collect_frees(x, out);
    } else if (1) {
        __auto_type _ = _t1664;
        /* pass */
    }
}

__attribute__((hot)) void block_gen_own(MirBlock* blk, List_TrStr* out) {
#line 1196 "src/mir.tr"
    long long i = 0LL;
#line 1197 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1198 "src/mir.tr"
        __auto_type _t1667 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t1667.tag == MirStmt_MDeclare) {
            __auto_type p = _t1667.data.MDeclare.place;
            set_add(out, p);
        } else if (_t1667.tag == MirStmt_MAssign) {
            __auto_type p = _t1667.data.MAssign.place;
            set_add(out, p);
        } else if (_t1667.tag == MirStmt_MEval) {
            __auto_type _ = _t1667.data.MEval.value;
            /* pass */
        }
#line 1202 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void block_moves(MirBlock* blk, List_TrStr* out) {
#line 1206 "src/mir.tr"
    long long i = 0LL;
#line 1207 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1208 "src/mir.tr"
        __auto_type _t1668 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t1668.tag == MirStmt_MDeclare) {
            __auto_type val = _t1668.data.MDeclare.value;
#line 1210 "src/mir.tr"
            collect_moves(val, out);
#line 1211 "src/mir.tr"
            collect_frees(val, out);
        } else if (_t1668.tag == MirStmt_MAssign) {
            __auto_type val = _t1668.data.MAssign.value;
#line 1213 "src/mir.tr"
            collect_moves(val, out);
#line 1214 "src/mir.tr"
            collect_frees(val, out);
        } else if (_t1668.tag == MirStmt_MEval) {
            __auto_type val = _t1668.data.MEval.value;
#line 1216 "src/mir.tr"
            collect_moves(val, out);
#line 1217 "src/mir.tr"
            collect_frees(val, out);
        }
#line 1218 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1219 "src/mir.tr"
    __auto_type _t1669 = (*blk->term);
    if (_t1669.tag == MirTerm_TBranch) {
        __auto_type cond = _t1669.data.TBranch.cond;
        collect_moves(cond, out);
    } else if (_t1669.tag == MirTerm_TReturn) {
        __auto_type val = _t1669.data.TReturn.value;
#line 1222 "src/mir.tr"
        collect_moves(val, out);
#line 1226 "src/mir.tr"
        if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 1227 "src/mir.tr"
            __auto_type _t1670 = (*val);
            if (_t1670.tag == HirExpr_EIdent) {
                __auto_type rnm = _t1670.data.EIdent.name;
                set_add(out, rnm);
            } else if (1) {
                __auto_type _ = _t1670;
                /* pass */
            }
        }
    } else if (1) {
        __auto_type _ = _t1669;
        /* pass */
    }
}

__attribute__((hot)) void preds_of(MirFunction* mf, long long b, List_i64* out) {
#line 1234 "src/mir.tr"
    long long i = 0LL;
#line 1235 "src/mir.tr"
    while ((i < mf->blocks->len)) {
#line 1236 "src/mir.tr"
        List_i64* sl = (void*)List_i64_new();
#line 1237 "src/mir.tr"
        block_succs(((MirBlock*)List_ptr_get(mf->blocks, i)), sl);
#line 1238 "src/mir.tr"
        long long j = 0LL;
#line 1239 "src/mir.tr"
        while ((j < sl->len)) {
#line 1240 "src/mir.tr"
            if ((List_i64_get(sl, j) == b)) {
#line 1240 "src/mir.tr"
                List_i64_append(out, i);
            }
#line 1241 "src/mir.tr"
            j = (j + 1LL);
        }
#line 1242 "src/mir.tr"
        i = (i + 1LL);
        List_i64_free(sl);
    }
}

__attribute__((hot)) List_ptr* compute_drops(MirFunction* mf, List_ptr* live_out) {
#line 1246 "src/mir.tr"
    long long n = mf->blocks->len;
#line 1247 "src/mir.tr"
    List_ptr* gen = (void*)List_ptr_new();
#line 1248 "src/mir.tr"
    List_ptr* kill = (void*)List_ptr_new();
#line 1249 "src/mir.tr"
    List_ptr* own_out = (void*)List_ptr_new();
#line 1250 "src/mir.tr"
    LiveSet* universe = LiveSet_init();
#line 1251 "src/mir.tr"
    long long i = 0LL;
#line 1252 "src/mir.tr"
    while ((i < n)) {
#line 1253 "src/mir.tr"
        LiveSet* g = LiveSet_init();
#line 1254 "src/mir.tr"
        LiveSet* k = LiveSet_init();
#line 1255 "src/mir.tr"
        block_gen_own(((MirBlock*)List_ptr_get(mf->blocks, i)), g->items);
#line 1256 "src/mir.tr"
        block_moves(((MirBlock*)List_ptr_get(mf->blocks, i)), k->items);
#line 1257 "src/mir.tr"
        List_ptr_append(gen, _tr_obj_retain(g));
#line 1258 "src/mir.tr"
        List_ptr_append(kill, _tr_obj_retain(k));
#line 1259 "src/mir.tr"
        bool _u = LiveSet_union_in(universe, g);
#line 1260 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(g, _trdrop_LiveSet);
        _tr_obj_release(k, _trdrop_LiveSet);
    }
#line 1262 "src/mir.tr"
    i = 0LL;
#line 1263 "src/mir.tr"
    while ((i < n)) {
#line 1264 "src/mir.tr"
        List_ptr_append(own_out, LiveSet_clone(universe));
#line 1265 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1266 "src/mir.tr"
    bool changed = true;
#line 1267 "src/mir.tr"
    while (changed) {
#line 1268 "src/mir.tr"
        changed = false;
#line 1269 "src/mir.tr"
        long long b = 0LL;
#line 1270 "src/mir.tr"
        while ((b < n)) {
#line 1271 "src/mir.tr"
            List_i64* preds = (void*)List_i64_new();
#line 1272 "src/mir.tr"
            preds_of(mf, b, preds);
#line 1273 "src/mir.tr"
            LiveSet* own_in = LiveSet_init();
#line 1274 "src/mir.tr"
            if ((preds->len > 0LL)) {
#line 1275 "src/mir.tr"
                LiveSet* _cltmp_t1671 = LiveSet_clone(((LiveSet*)List_ptr_get(own_out, List_i64_get(preds, 0LL))));
                _tr_obj_release(own_in, _trdrop_LiveSet);
                own_in = _cltmp_t1671;
#line 1276 "src/mir.tr"
                long long pi = 1LL;
#line 1277 "src/mir.tr"
                while ((pi < preds->len)) {
#line 1278 "src/mir.tr"
                    LiveSet_retain_common(own_in, ((LiveSet*)List_ptr_get(own_out, List_i64_get(preds, pi))));
#line 1279 "src/mir.tr"
                    pi = (pi + 1LL);
                }
            }
#line 1280 "src/mir.tr"
            bool _g = LiveSet_union_in(own_in, ((LiveSet*)List_ptr_get(gen, b)));
#line 1284 "src/mir.tr"
            LiveSet* owned_b = LiveSet_minus(own_in, ((LiveSet*)List_ptr_get(kill, b)));
#line 1285 "src/mir.tr"
            LiveSet* new_oo = LiveSet_clone(owned_b);
#line 1286 "src/mir.tr"
            LiveSet_retain_common(new_oo, ((LiveSet*)List_ptr_get(live_out, b)));
#line 1287 "src/mir.tr"
            if ((!LiveSet_equals(new_oo, ((LiveSet*)List_ptr_get(own_out, b))))) {
#line 1288 "src/mir.tr"
                changed = true;
#line 1289 "src/mir.tr"
                LiveSet_set_to(((LiveSet*)List_ptr_get(own_out, b)), new_oo);
            }
#line 1290 "src/mir.tr"
            b = (b + 1LL);
            _tr_obj_release(own_in, _trdrop_LiveSet);
            _tr_obj_release(owned_b, _trdrop_LiveSet);
            _tr_obj_release(new_oo, _trdrop_LiveSet);
            List_i64_free(preds);
        }
    }
#line 1292 "src/mir.tr"
    List_ptr* drops = (void*)List_ptr_new();
#line 1293 "src/mir.tr"
    i = 0LL;
#line 1294 "src/mir.tr"
    while ((i < n)) {
#line 1295 "src/mir.tr"
        List_i64* preds2 = (void*)List_i64_new();
#line 1296 "src/mir.tr"
        preds_of(mf, i, preds2);
#line 1297 "src/mir.tr"
        LiveSet* own_in2 = LiveSet_init();
#line 1298 "src/mir.tr"
        if ((preds2->len > 0LL)) {
#line 1299 "src/mir.tr"
            LiveSet* _cltmp_t1672 = LiveSet_clone(((LiveSet*)List_ptr_get(own_out, List_i64_get(preds2, 0LL))));
            _tr_obj_release(own_in2, _trdrop_LiveSet);
            own_in2 = _cltmp_t1672;
#line 1300 "src/mir.tr"
            long long pj = 1LL;
#line 1301 "src/mir.tr"
            while ((pj < preds2->len)) {
#line 1302 "src/mir.tr"
                LiveSet_retain_common(own_in2, ((LiveSet*)List_ptr_get(own_out, List_i64_get(preds2, pj))));
#line 1303 "src/mir.tr"
                pj = (pj + 1LL);
            }
        }
#line 1304 "src/mir.tr"
        bool _g2 = LiveSet_union_in(own_in2, ((LiveSet*)List_ptr_get(gen, i)));
#line 1305 "src/mir.tr"
        LiveSet* owned_i = LiveSet_minus(own_in2, ((LiveSet*)List_ptr_get(kill, i)));
#line 1306 "src/mir.tr"
        LiveSet* dead_i = LiveSet_minus(owned_i, ((LiveSet*)List_ptr_get(live_out, i)));
#line 1307 "src/mir.tr"
        List_ptr_append(drops, LiveSet_minus(dead_i, mf->unsafe_pinned));
#line 1308 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(own_in2, _trdrop_LiveSet);
        _tr_obj_release(owned_i, _trdrop_LiveSet);
        _tr_obj_release(dead_i, _trdrop_LiveSet);
        List_i64_free(preds2);
    }
#line 1309 "src/mir.tr"
    List_ptr_free_obj(gen, _trdrop_LiveSet);
    List_ptr_free_obj(kill, _trdrop_LiveSet);
    List_ptr_free_obj(own_out, _trdrop_LiveSet);
    _tr_obj_release(universe, _trdrop_LiveSet);
    return drops;
}

__attribute__((hot)) long long last_use_in_block(MirBlock* blk, TrStr name) {
#line 1326 "src/mir.tr"
    long long last = (-1LL);
#line 1327 "src/mir.tr"
    long long si = 0LL;
#line 1328 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 1329 "src/mir.tr"
        List_TrStr* tmp = (void*)List_TrStr_new();
#line 1330 "src/mir.tr"
        __auto_type _t1673 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t1673.tag == MirStmt_MDeclare) {
            __auto_type val = _t1673.data.MDeclare.value;
            collect_uses(val, tmp);
        } else if (_t1673.tag == MirStmt_MAssign) {
            __auto_type val = _t1673.data.MAssign.value;
            collect_uses(val, tmp);
        } else if (_t1673.tag == MirStmt_MEval) {
            __auto_type val = _t1673.data.MEval.value;
            collect_uses(val, tmp);
        }
#line 1334 "src/mir.tr"
        if (set_contains(tmp, name)) {
#line 1334 "src/mir.tr"
            last = si;
        }
#line 1335 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(tmp);
    }
#line 1336 "src/mir.tr"
    List_TrStr* tt = (void*)List_TrStr_new();
#line 1337 "src/mir.tr"
    __auto_type _t1674 = (*blk->term);
    if (_t1674.tag == MirTerm_TBranch) {
        __auto_type cond = _t1674.data.TBranch.cond;
        collect_uses(cond, tt);
    } else if (_t1674.tag == MirTerm_TReturn) {
        __auto_type val = _t1674.data.TReturn.value;
        collect_uses(val, tt);
    } else if (1) {
        __auto_type _ = _t1674;
        /* pass */
    }
#line 1341 "src/mir.tr"
    if (set_contains(tt, name)) {
#line 1341 "src/mir.tr"
        last = blk->stmts->len;
    }
#line 1342 "src/mir.tr"
    List_TrStr_free(tt);
    return last;
}

__attribute__((hot)) List_bool* compute_borrow_outlives(MirFunction* mf, List_ptr* live_out) {
#line 1345 "src/mir.tr"
    List_bool* out = (void*)List_bool_new();
#line 1346 "src/mir.tr"
    long long i = 0LL;
#line 1347 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1348 "src/mir.tr"
        BorrowEdge* edge = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1349 "src/mir.tr"
        bool proven = true;
#line 1351 "src/mir.tr"
        long long bi = 0LL;
#line 1352 "src/mir.tr"
        while ((bi < mf->blocks->len)) {
#line 1353 "src/mir.tr"
            LiveSet* lo = ((LiveSet*)List_ptr_get(live_out, bi));
#line 1354 "src/mir.tr"
            if ((({ TrStr _apt_t1675 = _tr_str_retain(edge->borrower); __auto_type _wr = (LiveSet_has(lo, _apt_t1675)); _tr_str_release(_apt_t1675); _wr; }) && ({ TrStr _apt_t1676 = _tr_str_retain(edge->source); __auto_type _wr = ((!LiveSet_has(lo, _apt_t1676))); _tr_str_release(_apt_t1676); _wr; }))) {
#line 1355 "src/mir.tr"
                proven = false;
            }
#line 1356 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 1362 "src/mir.tr"
        long long db = edge->decl_block;
#line 1363 "src/mir.tr"
        if (((db >= 0LL) && (db < mf->blocks->len))) {
#line 1364 "src/mir.tr"
            if (({ __auto_type _ord_t1677 = (((LiveSet*)List_ptr_get(live_out, db))); __auto_type _ord_t1678 = (edge->source); __auto_type _wr = ((!LiveSet_has(_ord_t1677, _ord_t1678))); _wr; })) {
#line 1365 "src/mir.tr"
                MirBlock* dblk = ((MirBlock*)List_ptr_get(mf->blocks, db));
#line 1366 "src/mir.tr"
                long long src_last = ({ TrStr _apt_t1679 = _tr_str_retain(edge->source); __auto_type _wr = (last_use_in_block(dblk, _apt_t1679)); _tr_str_release(_apt_t1679); _wr; });
#line 1367 "src/mir.tr"
                long long bor_last = ({ TrStr _apt_t1680 = _tr_str_retain(edge->borrower); __auto_type _wr = (last_use_in_block(dblk, _apt_t1680)); _tr_str_release(_apt_t1680); _wr; });
#line 1368 "src/mir.tr"
                if (({ __auto_type _ord_t1681 = (((LiveSet*)List_ptr_get(live_out, db))); __auto_type _ord_t1682 = (edge->borrower); __auto_type _wr = (LiveSet_has(_ord_t1681, _ord_t1682)); _wr; })) {
#line 1369 "src/mir.tr"
                    bor_last = (dblk->stmts->len + 1LL);
                }
#line 1370 "src/mir.tr"
                if ((bor_last > src_last)) {
#line 1371 "src/mir.tr"
                    proven = false;
                }
            }
        }
#line 1372 "src/mir.tr"
        List_bool_append(out, proven);
#line 1373 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1374 "src/mir.tr"
    return out;
}

__attribute__((hot)) bool is_if_body(MirFunction* mf, HirBlock* hb) {
#line 1384 "src/mir.tr"
    long long i = 0LL;
#line 1385 "src/mir.tr"
    while ((i < mf->if_bodies->len)) {
#line 1386 "src/mir.tr"
        if ((((unsigned long long)(((HirBlock*)List_ptr_get(mf->if_bodies, i)))) == ((unsigned long long)(hb)))) {
#line 1386 "src/mir.tr"
            return true;
        }
#line 1387 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1388 "src/mir.tr"
    return false;
}

__attribute__((hot)) DropSite* site_for(List_ptr* out, HirBlock* hb) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1392 "src/mir.tr"
    long long i = 0LL;
#line 1393 "src/mir.tr"
    while ((i < out->len)) {
#line 1394 "src/mir.tr"
        if ((((unsigned long long)(((DropSite*)List_ptr_get(out, i))->hir_block)) == ((unsigned long long)(hb)))) {
#line 1394 "src/mir.tr"
            return _tr_obj_retain(((DropSite*)List_ptr_get(out, i)));
        }
#line 1395 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1396 "src/mir.tr"
    DropSite* s = ((DropSite*)_tr_obj_alloc(sizeof(DropSite)));
#line 1397 "src/mir.tr"
    HirBlock* _cltmp_t1683 = _tr_obj_retain(hb);
    _tr_obj_release(s->hir_block, _trdrop_HirBlock);
    s->hir_block = _cltmp_t1683;
#line 1398 "src/mir.tr"
    { void* _cfn_t1685 = (void*)((void*)List_TrStr_new()); void* _cfo_t1685 = (void*)(s->places); s->places = (List_TrStr*)_cfn_t1685; _tr_ar_coll(_cfo_t1685, ({ static const _TrDropDesc _tdd_t1684 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1684; })); }
#line 1399 "src/mir.tr"
    List_ptr_append(out, _tr_obj_retain(s));
#line 1400 "src/mir.tr"
    return s;
}

__attribute__((hot)) List_TrStr* mir_proven_borrows(HirFunction* hf) {
#line 1408 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1409 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1410 "src/mir.tr"
    if ((!mf->complete)) {
#line 1410 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1411 "src/mir.tr"
    if ((mf->borrows->len == 0LL)) {
#line 1411 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1412 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 1413 "src/mir.tr"
    List_bool* outl = compute_borrow_outlives(mf, live);
#line 1414 "src/mir.tr"
    long long i = 0LL;
#line 1415 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1416 "src/mir.tr"
        BorrowEdge* edge = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1420 "src/mir.tr"
        bool proven = List_bool_get(outl, i);
#line 1421 "src/mir.tr"
        if (edge->check_only) {
#line 1421 "src/mir.tr"
            proven = false;
        }
#line 1427 "src/mir.tr"
        if ((proven && edge->via_collection)) {
#line 1428 "src/mir.tr"
            long long bn = 0LL;
#line 1429 "src/mir.tr"
            while ((bn < mf->blocks->len)) {
#line 1430 "src/mir.tr"
                MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1431 "src/mir.tr"
                LiveSet* lo = ((LiveSet*)List_ptr_get(live, bn));
#line 1432 "src/mir.tr"
                long long si = 0LL;
#line 1433 "src/mir.tr"
                while ((si < blk->stmts->len)) {
#line 1434 "src/mir.tr"
                    bool is_creation = false;
#line 1435 "src/mir.tr"
                    __auto_type _t1686 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
                    if (_t1686.tag == MirStmt_MDeclare) {
                        __auto_type dn = _t1686.data.MDeclare.place;
#line 1437 "src/mir.tr"
                        if (_tr_str_eqv((dn), (edge->borrower))) {
#line 1437 "src/mir.tr"
                            is_creation = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t1686;
                        /* pass */
                    }
#line 1439 "src/mir.tr"
                    if ((!is_creation)) {
#line 1440 "src/mir.tr"
                        List_TrStr* uses = (void*)List_TrStr_new();
#line 1441 "src/mir.tr"
                        __auto_type _t1687 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
                        if (_t1687.tag == MirStmt_MDeclare) {
                            __auto_type val = _t1687.data.MDeclare.value;
                            collect_uses(val, uses);
                        } else if (_t1687.tag == MirStmt_MAssign) {
                            __auto_type ap = _t1687.data.MAssign.place;
__auto_type val = _t1687.data.MAssign.value;
#line 1444 "src/mir.tr"
                            collect_uses(val, uses);
#line 1445 "src/mir.tr"
                            if (_tr_str_eqv((ap), (edge->source))) {
#line 1445 "src/mir.tr"
                                ({ TrStr _apt_t1688 = _tr_str_retain(edge->source); set_add(uses, _apt_t1688); _tr_str_release(_apt_t1688); });
                            }
                        } else if (_t1687.tag == MirStmt_MEval) {
                            __auto_type val = _t1687.data.MEval.value;
                            collect_uses(val, uses);
                        }
#line 1447 "src/mir.tr"
                        if (({ __auto_type _ord_t1690 = (mf->pwrites); TrStr _apt_t1689 = _tr_str_retain(edge->source); TrStr _apt_t1691 = _tr_str_retain(edge->path); __auto_type _wr = (_pwrite_hits(_ord_t1690, bn, si, _apt_t1689, _apt_t1691)); _tr_str_release(_apt_t1689); _tr_str_release(_apt_t1691); _wr; })) {
#line 1447 "src/mir.tr"
                            ({ TrStr _apt_t1692 = _tr_str_retain(edge->source); set_add(uses, _apt_t1692); _tr_str_release(_apt_t1692); });
                        }
#line 1448 "src/mir.tr"
                        if ((({ TrStr _apt_t1693 = _tr_str_retain(edge->source); __auto_type _wr = (set_contains(uses, _apt_t1693)); _tr_str_release(_apt_t1693); _wr; }) && ({ TrStr _apt_t1694 = _tr_str_retain(edge->borrower); __auto_type _wr = (borrower_live_after(blk, si, _apt_t1694, lo)); _tr_str_release(_apt_t1694); _wr; }))) {
#line 1449 "src/mir.tr"
                            proven = false;
                        }
                        List_TrStr_free(uses);
                    }
#line 1450 "src/mir.tr"
                    si = (si + 1LL);
                }
#line 1451 "src/mir.tr"
                bn = (bn + 1LL);
            }
        }
#line 1452 "src/mir.tr"
        if (proven) {
#line 1453 "src/mir.tr"
            ({ TrStr _apt_t1695 = _tr_str_retain(edge->borrower); List_TrStr_append(out, _apt_t1695); _tr_str_release(_apt_t1695); });
        }
#line 1454 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1455 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_bool_free(outl);
    List_ptr_free_obj(live, _trdrop_LiveSet);
    return out;
}

__attribute__((hot)) bool _pwrite_hits(List_ptr* pws, long long blk, long long idx, TrStr root, TrStr bpath) {
#line 1458 "src/mir.tr"
    long long i = 0LL;
#line 1459 "src/mir.tr"
    while ((i < pws->len)) {
#line 1460 "src/mir.tr"
        PWrite* w = ((PWrite*)List_ptr_get(pws, i));
#line 1461 "src/mir.tr"
        if (((((w->block == blk) && (w->idx == idx)) && _tr_str_eqv((w->root), (root))) && ({ TrStr _apt_t1696 = _tr_str_retain(w->path); __auto_type _wr = (_pl_overlap(_apt_t1696, bpath)); _tr_str_release(_apt_t1696); _wr; }))) {
#line 1461 "src/mir.tr"
            return true;
        }
#line 1462 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1463 "src/mir.tr"
    return false;
}

__attribute__((hot)) List_bool* _reach_from(MirFunction* mf, long long start) {
#line 1468 "src/mir.tr"
    List_bool* seen = (void*)List_bool_new();
#line 1469 "src/mir.tr"
    long long k = 0LL;
#line 1470 "src/mir.tr"
    while ((k < mf->blocks->len)) {
#line 1471 "src/mir.tr"
        List_bool_append(seen, false);
#line 1472 "src/mir.tr"
        k = (k + 1LL);
    }
#line 1473 "src/mir.tr"
    List_i64* work = (void*)List_i64_new();
#line 1474 "src/mir.tr"
    List_i64_append(work, start);
#line 1475 "src/mir.tr"
    bool first = true;
#line 1476 "src/mir.tr"
    while ((work->len > 0LL)) {
#line 1477 "src/mir.tr"
        long long cur = List_i64_get(work, (work->len - 1LL));
#line 1478 "src/mir.tr"
        List_i64_pop(work);
#line 1479 "src/mir.tr"
        List_i64* succ = (void*)List_i64_new();
#line 1480 "src/mir.tr"
        __auto_type _t1697 = (*((MirBlock*)List_ptr_get(mf->blocks, cur))->term);
        if (_t1697.tag == MirTerm_TGoto) {
            __auto_type t = _t1697.data.TGoto.target;
            List_i64_append(succ, t);
        } else if (_t1697.tag == MirTerm_TBranch) {
            __auto_type t2 = _t1697.data.TBranch.t;
__auto_type e2 = _t1697.data.TBranch.e;
#line 1483 "src/mir.tr"
            List_i64_append(succ, t2);
#line 1484 "src/mir.tr"
            List_i64_append(succ, e2);
        } else if (1) {
            __auto_type _ = _t1697;
            /* pass */
        }
#line 1486 "src/mir.tr"
        long long si = 0LL;
#line 1487 "src/mir.tr"
        while ((si < succ->len)) {
#line 1488 "src/mir.tr"
            long long nx = List_i64_get(succ, si);
#line 1489 "src/mir.tr"
            if ((((nx >= 0LL) && (nx < seen->len)) && (!List_bool_get(seen, nx)))) {
#line 1490 "src/mir.tr"
                List_bool_set(seen, nx, true);
#line 1491 "src/mir.tr"
                List_i64_append(work, nx);
            }
#line 1492 "src/mir.tr"
            si = (si + 1LL);
        }
        if (succ) { _tr_free(succ->data); _tr_free(succ); }
    }
#line 1493 "src/mir.tr"
    if (work) { _tr_free(work->data); _tr_free(work); }
    return seen;
}

__attribute__((hot)) long long _decl_index(MirBlock* blk, TrStr name) {
#line 1497 "src/mir.tr"
    long long i = 0LL;
#line 1498 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1499 "src/mir.tr"
        __auto_type _t1698 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t1698.tag == MirStmt_MDeclare) {
            __auto_type dn = _t1698.data.MDeclare.place;
#line 1501 "src/mir.tr"
            if (_tr_str_eqv((dn), (name))) {
#line 1501 "src/mir.tr"
                long long _trret176 = i;
                return _trret176;
            }
        } else if (1) {
            __auto_type _ = _t1698;
            /* pass */
        }
#line 1503 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1504 "src/mir.tr"
    return (-1LL);
}

__attribute__((hot)) bool borrower_live_after(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo) {
#line 1511 "src/mir.tr"
    long long si = (after_idx + 1LL);
#line 1512 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 1513 "src/mir.tr"
        List_TrStr* uses = (void*)List_TrStr_new();
#line 1514 "src/mir.tr"
        __auto_type _t1699 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t1699.tag == MirStmt_MDeclare) {
            __auto_type val = _t1699.data.MDeclare.value;
            collect_uses(val, uses);
        } else if (_t1699.tag == MirStmt_MAssign) {
            __auto_type val = _t1699.data.MAssign.value;
            collect_uses(val, uses);
        } else if (_t1699.tag == MirStmt_MEval) {
            __auto_type val = _t1699.data.MEval.value;
            collect_uses(val, uses);
        }
#line 1518 "src/mir.tr"
        if (set_contains(uses, name)) {
#line 1518 "src/mir.tr"
            List_TrStr_free(uses);
            return true;
        }
#line 1519 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(uses);
    }
#line 1520 "src/mir.tr"
    List_TrStr* tu = (void*)List_TrStr_new();
#line 1521 "src/mir.tr"
    __auto_type _t1700 = (*blk->term);
    if (_t1700.tag == MirTerm_TBranch) {
        __auto_type cond = _t1700.data.TBranch.cond;
        collect_uses(cond, tu);
    } else if (_t1700.tag == MirTerm_TReturn) {
        __auto_type val = _t1700.data.TReturn.value;
        collect_uses(val, tu);
    } else if (1) {
        __auto_type _ = _t1700;
        /* pass */
    }
#line 1525 "src/mir.tr"
    if (set_contains(tu, name)) {
#line 1525 "src/mir.tr"
        List_TrStr_free(tu);
        return true;
    }
#line 1526 "src/mir.tr"
    List_TrStr_free(tu);
    return LiveSet_has(lo, name);
}

__attribute__((hot)) bool borrower_live_after_k(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo) {
#line 1532 "src/mir.tr"
    long long si = (after_idx + 1LL);
#line 1533 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 1534 "src/mir.tr"
        List_TrStr* uses = (void*)List_TrStr_new();
#line 1535 "src/mir.tr"
        TrStr defd = _tr_str_lit_len("", 0LL);
#line 1536 "src/mir.tr"
        __auto_type _t1701 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t1701.tag == MirStmt_MDeclare) {
            __auto_type dp = _t1701.data.MDeclare.place;
__auto_type val = _t1701.data.MDeclare.value;
#line 1538 "src/mir.tr"
            collect_uses(val, uses);
#line 1539 "src/mir.tr"
            TrStr _strtmp_t1702 = _tr_str_retain(dp);
            _tr_str_release(defd);
            defd = _strtmp_t1702;
        } else if (_t1701.tag == MirStmt_MAssign) {
            __auto_type ap = _t1701.data.MAssign.place;
__auto_type val = _t1701.data.MAssign.value;
#line 1541 "src/mir.tr"
            collect_uses(val, uses);
#line 1542 "src/mir.tr"
            TrStr _strtmp_t1703 = _tr_str_retain(ap);
            _tr_str_release(defd);
            defd = _strtmp_t1703;
        } else if (_t1701.tag == MirStmt_MEval) {
            __auto_type val = _t1701.data.MEval.value;
            collect_uses(val, uses);
        }
#line 1544 "src/mir.tr"
        if (set_contains(uses, name)) {
#line 1544 "src/mir.tr"
            _tr_str_release(defd);
            List_TrStr_free(uses);
            return true;
        }
#line 1545 "src/mir.tr"
        if (_tr_str_eqv((defd), (name))) {
#line 1545 "src/mir.tr"
            _tr_str_release(defd);
            List_TrStr_free(uses);
            return false;
        }
#line 1546 "src/mir.tr"
        si = (si + 1LL);
        _tr_str_release(defd);
        List_TrStr_free(uses);
    }
#line 1547 "src/mir.tr"
    return borrower_live_after(blk, blk->stmts->len, name, lo);
}

__attribute__((hot)) bool _borrow_live_at_creation(MirFunction* mf, List_ptr* live, BorrowEdge* a, BorrowEdge* c) {
#line 1552 "src/mir.tr"
    if (((((a->decl_block < 0LL) || (a->decl_block >= mf->blocks->len)) || (c->decl_block < 0LL)) || (c->decl_block >= mf->blocks->len))) {
#line 1552 "src/mir.tr"
        return false;
    }
#line 1553 "src/mir.tr"
    List_bool* reach = _reach_from(mf, a->decl_block);
#line 1554 "src/mir.tr"
    if ((!List_bool_get(reach, c->decl_block))) {
#line 1554 "src/mir.tr"
        List_bool_free(reach);
        return false;
    }
#line 1555 "src/mir.tr"
    MirBlock* cblk = ((MirBlock*)List_ptr_get(mf->blocks, c->decl_block));
#line 1556 "src/mir.tr"
    long long cidx = c->decl_idx;
#line 1557 "src/mir.tr"
    if ((cidx < 0LL)) {
#line 1557 "src/mir.tr"
        cidx = ({ TrStr _apt_t1704 = _tr_str_retain(c->borrower); __auto_type _wr = (_decl_index(cblk, _apt_t1704)); _tr_str_release(_apt_t1704); _wr; });
    }
#line 1558 "src/mir.tr"
    if ((cidx < 0LL)) {
#line 1558 "src/mir.tr"
        List_bool_free(reach);
        return false;
    }
#line 1559 "src/mir.tr"
    bool _trret177 = ({ TrStr _apt_t1705 = _tr_str_retain(a->borrower); __auto_type _wr = (borrower_live_after(cblk, (cidx - 1LL), _apt_t1705, ((LiveSet*)List_ptr_get(live, c->decl_block)))); _tr_str_release(_apt_t1705); _wr; });
    List_bool_free(reach);
    return _trret177;
}

__attribute__((hot)) TrStr mir_unchecked_kind(HirFunction* hf) {
#line 1568 "src/mir.tr"
    return _tr_str_retain(lower_function(hf)->unchecked);
}

__attribute__((hot)) void _add_ref_store_edges(MirFunction* mf, TrMap* mm) {
#line 1573 "src/mir.tr"
    long long bn = 0LL;
#line 1574 "src/mir.tr"
    while ((bn < mf->blocks->len)) {
#line 1575 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1576 "src/mir.tr"
        long long si = 0LL;
#line 1577 "src/mir.tr"
        while ((si < blk->stmts->len)) {
#line 1578 "src/mir.tr"
            __auto_type _t1706 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
            if (_t1706.tag == MirStmt_MEval) {
                __auto_type v = _t1706.data.MEval.value;
#line 1580 "src/mir.tr"
                if ((((unsigned long long)(v)) != ((unsigned long long)(0LL)))) {
#line 1581 "src/mir.tr"
                    __auto_type _t1707 = (*v);
                    if (_t1707.tag == HirExpr_EMethodCall) {
                        __auto_type o = _t1707.data.EMethodCall.obj;
__auto_type m = _t1707.data.EMethodCall.method;
__auto_type args = _t1707.data.EMethodCall.args;
#line 1583 "src/mir.tr"
                        if ((((unsigned long long)(o)) != ((unsigned long long)(0LL)))) {
#line 1584 "src/mir.tr"
                            __auto_type _t1708 = (*o);
                            if (_t1708.tag == HirExpr_EIdent) {
                                __auto_type on = _t1708.data.EIdent.name;
__auto_type oty = _t1708.data.EIdent.ty;
#line 1586 "src/mir.tr"
                                long long k = 0LL;
#line 1587 "src/mir.tr"
                                while ((k < args->len)) {
#line 1588 "src/mir.tr"
                                    if (({ __auto_type _ord_t1709 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@rs:", 4LL)), (oty->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _dkt_t1710 = (({ TrStr _tr_cl = (_ord_t1709); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(k)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1710))); _tr_str_release(_dkt_t1710); _wr; })) {
#line 1589 "src/mir.tr"
                                        __auto_type _t1711 = (*((HirExpr*)List_ptr_get(args, k)));
                                        if (_t1711.tag == HirExpr_EIdent) {
                                            __auto_type an = _t1711.data.EIdent.name;
#line 1591 "src/mir.tr"
                                            if ((!_tr_str_eqv((an), (on)))) {
#line 1592 "src/mir.tr"
                                                BorrowEdge* re = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 1593 "src/mir.tr"
                                                TrStr _sfo_t1712 = re->borrower;
                                                re->borrower = _tr_str_retain(on);
                                                _tr_str_release(_sfo_t1712);
#line 1594 "src/mir.tr"
                                                TrStr _sfo_t1713 = re->source;
                                                re->source = _tr_str_retain(an);
                                                _tr_str_release(_sfo_t1713);
#line 1595 "src/mir.tr"
                                                re->decl_block = bn;
#line 1596 "src/mir.tr"
                                                re->decl_idx = si;
#line 1597 "src/mir.tr"
                                                re->is_exclusive = false;
#line 1598 "src/mir.tr"
                                                TrStr _sfo_t1714 = re->path;
                                                re->path = _tr_str_lit_len("", 0LL);
                                                _tr_str_release(_sfo_t1714);
#line 1599 "src/mir.tr"
                                                TrStr _sfo_t1715 = re->chk_path;
                                                re->chk_path = _tr_str_lit_len("", 0LL);
                                                _tr_str_release(_sfo_t1715);
#line 1600 "src/mir.tr"
                                                re->check_only = true;
#line 1601 "src/mir.tr"
                                                re->via_collection = false;
#line 1602 "src/mir.tr"
                                                List_ptr_append(mf->borrows, _tr_obj_retain(re));
                                                _tr_obj_release(re, _trdrop_BorrowEdge);
                                            }
                                        } else if (1) {
                                            __auto_type _ = _t1711;
                                            /* pass */
                                        }
                                    }
#line 1604 "src/mir.tr"
                                    k = (k + 1LL);
                                }
                            } else if (1) {
                                __auto_type _ = _t1708;
                                /* pass */
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t1707;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t1706;
                /* pass */
            }
#line 1608 "src/mir.tr"
            si = (si + 1LL);
        }
#line 1609 "src/mir.tr"
        bn = (bn + 1LL);
    }
}

__attribute__((hot)) void _add_reborrow_edges(MirFunction* mf) {
#line 1615 "src/mir.tr"
    long long cap = ((mf->borrows->len * 4LL) + 8LL);
#line 1616 "src/mir.tr"
    long long i = 0LL;
#line 1617 "src/mir.tr"
    while (((i < mf->borrows->len) && (mf->borrows->len < cap))) {
#line 1618 "src/mir.tr"
        BorrowEdge* outer = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1619 "src/mir.tr"
        if ((_tr_str_eqv((outer->path), (_tr_str_lit_len("", 0LL))) && (!outer->via_collection))) {
#line 1620 "src/mir.tr"
            long long n = mf->borrows->len;
#line 1621 "src/mir.tr"
            long long j = 0LL;
#line 1622 "src/mir.tr"
            while ((j < n)) {
#line 1623 "src/mir.tr"
                BorrowEdge* inner = ((BorrowEdge*)List_ptr_get(mf->borrows, j));
#line 1624 "src/mir.tr"
                if (((_tr_str_eqv((inner->borrower), (outer->source)) && (!_tr_str_eqv((inner->source), (outer->borrower)))) && (!_tr_str_eqv((inner->source), (outer->source))))) {
#line 1625 "src/mir.tr"
                    bool dup = false;
#line 1626 "src/mir.tr"
                    long long d = 0LL;
#line 1627 "src/mir.tr"
                    while ((d < mf->borrows->len)) {
#line 1628 "src/mir.tr"
                        BorrowEdge* ex = ((BorrowEdge*)List_ptr_get(mf->borrows, d));
#line 1629 "src/mir.tr"
                        if ((((_tr_str_eqv((ex->borrower), (outer->borrower)) && _tr_str_eqv((ex->source), (inner->source))) && _tr_str_eqv((ex->path), (inner->path))) && _tr_str_eqv((ex->chk_path), (inner->chk_path)))) {
#line 1629 "src/mir.tr"
                            dup = true;
                        }
#line 1630 "src/mir.tr"
                        d = (d + 1LL);
                    }
#line 1631 "src/mir.tr"
                    if (((!dup) && (mf->borrows->len < cap))) {
#line 1632 "src/mir.tr"
                        BorrowEdge* re = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 1633 "src/mir.tr"
                        TrStr _sfo_t1716 = re->borrower;
                        re->borrower = _tr_str_retain(outer->borrower);
                        _tr_str_release(_sfo_t1716);
#line 1634 "src/mir.tr"
                        TrStr _sfo_t1717 = re->source;
                        re->source = _tr_str_retain(inner->source);
                        _tr_str_release(_sfo_t1717);
#line 1635 "src/mir.tr"
                        re->decl_block = outer->decl_block;
#line 1636 "src/mir.tr"
                        re->decl_idx = outer->decl_idx;
#line 1637 "src/mir.tr"
                        re->is_exclusive = outer->is_exclusive;
#line 1638 "src/mir.tr"
                        TrStr _sfo_t1718 = re->path;
                        re->path = _tr_str_retain(inner->path);
                        _tr_str_release(_sfo_t1718);
#line 1639 "src/mir.tr"
                        TrStr _sfo_t1719 = re->chk_path;
                        re->chk_path = _tr_str_retain(inner->chk_path);
                        _tr_str_release(_sfo_t1719);
#line 1640 "src/mir.tr"
                        re->check_only = true;
#line 1641 "src/mir.tr"
                        re->via_collection = inner->via_collection;
#line 1642 "src/mir.tr"
                        List_ptr_append(mf->borrows, _tr_obj_retain(re));
                        _tr_obj_release(re, _trdrop_BorrowEdge);
                    }
                }
#line 1643 "src/mir.tr"
                j = (j + 1LL);
            }
        }
#line 1644 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) List_TrStr* mir_borrow_conflicts(HirFunction* hf, TrMap* mutating_methods) {
#line 1647 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1648 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1651 "src/mir.tr"
    if ((!_tr_str_eqv((mf->unchecked), (_tr_str_lit_len("", 0LL))))) {
#line 1651 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1652 "src/mir.tr"
    _add_ref_store_edges(mf, mutating_methods);
#line 1653 "src/mir.tr"
    if ((mf->borrows->len == 0LL)) {
#line 1653 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1654 "src/mir.tr"
    _add_reborrow_edges(mf);
#line 1655 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 1662 "src/mir.tr"
    long long k = 0LL;
#line 1663 "src/mir.tr"
    while ((k < mf->borrows->len)) {
#line 1664 "src/mir.tr"
        BorrowEdge* be = ((BorrowEdge*)List_ptr_get(mf->borrows, k));
#line 1666 "src/mir.tr"
        List_bool* be_reach = (void*)List_bool_new();
#line 1667 "src/mir.tr"
        long long be_didx = (-1LL);
#line 1668 "src/mir.tr"
        if (((be->decl_block >= 0LL) && (be->decl_block < mf->blocks->len))) {
#line 1669 "src/mir.tr"
            be_reach = _reach_from(mf, be->decl_block);
#line 1670 "src/mir.tr"
            be_didx = be->decl_idx;
#line 1671 "src/mir.tr"
            if ((be_didx < 0LL)) {
#line 1671 "src/mir.tr"
                be_didx = ({ __auto_type _ord_t1721 = (((MirBlock*)List_ptr_get(mf->blocks, be->decl_block))); TrStr _apt_t1720 = _tr_str_retain(be->borrower); __auto_type _wr = (_decl_index(_ord_t1721, _apt_t1720)); _tr_str_release(_apt_t1720); _wr; });
            }
        }
#line 1672 "src/mir.tr"
        long long bn = 0LL;
#line 1673 "src/mir.tr"
        while ((bn < mf->blocks->len)) {
#line 1674 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1675 "src/mir.tr"
            LiveSet* lo = ((LiveSet*)List_ptr_get(live, bn));
#line 1676 "src/mir.tr"
            long long si = 0LL;
#line 1677 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 1678 "src/mir.tr"
                MirStmt* stmt = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 1679 "src/mir.tr"
                bool after_creation = true;
#line 1680 "src/mir.tr"
                if (((be_reach->len > 0LL) && (be_didx >= 0LL))) {
#line 1681 "src/mir.tr"
                    after_creation = List_bool_get(be_reach, bn);
#line 1682 "src/mir.tr"
                    if (((bn == be->decl_block) && (si > be_didx))) {
#line 1682 "src/mir.tr"
                        after_creation = true;
                    }
                }
#line 1683 "src/mir.tr"
                if ((!after_creation)) {
#line 1684 "src/mir.tr"
                    si = (si + 1LL);
#line 1685 "src/mir.tr"
                    continue;
                }
#line 1686 "src/mir.tr"
                TrStr invalid_desc = _tr_str_lit_len("", 0LL);
#line 1687 "src/mir.tr"
                HirExpr* sval = ((HirExpr*)(0LL));
#line 1688 "src/mir.tr"
                __auto_type _t1722 = (*stmt);
                if (_t1722.tag == MirStmt_MAssign) {
                    __auto_type wp = _t1722.data.MAssign.place;
__auto_type wv = _t1722.data.MAssign.value;
#line 1690 "src/mir.tr"
                    sval = wv;
#line 1691 "src/mir.tr"
                    if (_tr_str_eqv((wp), (be->source))) {
#line 1691 "src/mir.tr"
                        TrStr _strtmp_t1723 = _tr_str_lit_len("assign to", 9LL);
                        _tr_str_release(invalid_desc);
                        invalid_desc = _strtmp_t1723;
                    }
                } else if (_t1722.tag == MirStmt_MDeclare) {
                    __auto_type dv = _t1722.data.MDeclare.value;
                    sval = dv;
                } else if (_t1722.tag == MirStmt_MEval) {
                    __auto_type ev = _t1722.data.MEval.value;
                    sval = ev;
                }
#line 1694 "src/mir.tr"
                if ((_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))) && ({ TrStr _apt_t1724 = _tr_str_retain(be->source); TrStr _apt_t1725 = _tr_str_retain(be->path); __auto_type _wr = (_is_mutating_call_on(sval, _apt_t1724, mutating_methods, _apt_t1725)); _tr_str_release(_apt_t1724); _tr_str_release(_apt_t1725); _wr; }))) {
#line 1695 "src/mir.tr"
                    TrStr _strtmp_t1726 = _tr_str_lit_len("call a mutating method on", 25LL);
                    _tr_str_release(invalid_desc);
                    invalid_desc = _strtmp_t1726;
                }
#line 1696 "src/mir.tr"
                TrStr be_cp = _tr_str_retain(be->path);
#line 1697 "src/mir.tr"
                if ((!_tr_str_eqv((be->chk_path), (_tr_str_lit_len("", 0LL))))) {
#line 1697 "src/mir.tr"
                    TrStr _strtmp_t1727 = _tr_str_retain(be->chk_path);
                    _tr_str_release(be_cp);
                    be_cp = _strtmp_t1727;
                }
#line 1698 "src/mir.tr"
                if ((_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t1729 = (mf->pwrites); TrStr _apt_t1728 = _tr_str_retain(be->source); __auto_type _wr = (_pwrite_hits(_ord_t1729, bn, si, _apt_t1728, be_cp)); _tr_str_release(_apt_t1728); _wr; }))) {
#line 1699 "src/mir.tr"
                    TrStr _strtmp_t1730 = _tr_str_lit_len("assign to a part of", 19LL);
                    _tr_str_release(invalid_desc);
                    invalid_desc = _strtmp_t1730;
                }
#line 1700 "src/mir.tr"
                if ((!_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))))) {
#line 1701 "src/mir.tr"
                    if (({ TrStr _apt_t1731 = _tr_str_retain(be->borrower); __auto_type _wr = (borrower_live_after_k(blk, si, _apt_t1731, lo)); _tr_str_release(_apt_t1731); _wr; })) {
#line 1702 "src/mir.tr"
                        ({ TrStr _at_t1732 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot ", 7LL)), (invalid_desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" '", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while it is borrowed by '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — the borrow is still live", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1732); _tr_str_release(_at_t1732); });
                    }
                } else if (be->is_exclusive) {
#line 1706 "src/mir.tr"
                    bool is_creation = false;
#line 1707 "src/mir.tr"
                    __auto_type _t1733 = (*stmt);
                    if (_t1733.tag == MirStmt_MDeclare) {
                        __auto_type dn = _t1733.data.MDeclare.place;
#line 1709 "src/mir.tr"
                        if (_tr_str_eqv((dn), (be->borrower))) {
#line 1709 "src/mir.tr"
                            is_creation = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t1733;
                        /* pass */
                    }
#line 1711 "src/mir.tr"
                    if ((!is_creation)) {
#line 1712 "src/mir.tr"
                        List_TrStr* uses = (void*)List_TrStr_new();
#line 1713 "src/mir.tr"
                        __auto_type _t1734 = (*stmt);
                        if (_t1734.tag == MirStmt_MDeclare) {
                            __auto_type val = _t1734.data.MDeclare.value;
                            collect_uses(val, uses);
                        } else if (_t1734.tag == MirStmt_MAssign) {
                            __auto_type val = _t1734.data.MAssign.value;
                            collect_uses(val, uses);
                        } else if (_t1734.tag == MirStmt_MEval) {
                            __auto_type val = _t1734.data.MEval.value;
                            collect_uses(val, uses);
                        }
#line 1717 "src/mir.tr"
                        if ((({ TrStr _apt_t1735 = _tr_str_retain(be->source); __auto_type _wr = (set_contains(uses, _apt_t1735)); _tr_str_release(_apt_t1735); _wr; }) && ({ TrStr _apt_t1736 = _tr_str_retain(be->borrower); __auto_type _wr = (borrower_live_after_k(blk, si, _apt_t1736, lo)); _tr_str_release(_apt_t1736); _wr; }))) {
#line 1718 "src/mir.tr"
                            ({ TrStr _at_t1737 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot use '", 12LL)), (be->source))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while it is exclusively (mut) borrowed by '", 45LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1737); _tr_str_release(_at_t1737); });
                        }
                        List_TrStr_free(uses);
                    }
                }
#line 1719 "src/mir.tr"
                si = (si + 1LL);
                _tr_str_release(invalid_desc);
                _tr_str_release(be_cp);
            }
#line 1720 "src/mir.tr"
            bn = (bn + 1LL);
        }
#line 1721 "src/mir.tr"
        k = (k + 1LL);
        List_bool_free(be_reach);
    }
#line 1722 "src/mir.tr"
    if ((mf->borrows->len < 2LL)) {
#line 1722 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        List_ptr_free_obj(live, _trdrop_LiveSet);
        return out;
    }
#line 1723 "src/mir.tr"
    long long i = 0LL;
#line 1724 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1725 "src/mir.tr"
        BorrowEdge* bi = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1726 "src/mir.tr"
        if (((bi->decl_block >= 0LL) && (bi->decl_block < mf->blocks->len))) {
#line 1727 "src/mir.tr"
            long long j = (i + 1LL);
#line 1728 "src/mir.tr"
            while ((j < mf->borrows->len)) {
#line 1729 "src/mir.tr"
                BorrowEdge* bj = ((BorrowEdge*)List_ptr_get(mf->borrows, j));
#line 1730 "src/mir.tr"
                if ((((bj->decl_block == bi->decl_block) && _tr_str_eqv((bi->source), (bj->source))) && (bi->is_exclusive || bj->is_exclusive))) {
#line 1731 "src/mir.tr"
                    MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi->decl_block));
#line 1732 "src/mir.tr"
                    long long pi = 0LL;
#line 1733 "src/mir.tr"
                    long long pj = 0LL;
#line 1734 "src/mir.tr"
                    long long bk = 0LL;
#line 1735 "src/mir.tr"
                    while ((bk < blk->stmts->len)) {
#line 1736 "src/mir.tr"
                        __auto_type _t1738 = (*((MirStmt*)List_ptr_get(blk->stmts, bk)));
                        if (_t1738.tag == MirStmt_MDeclare) {
                            __auto_type dn = _t1738.data.MDeclare.place;
#line 1738 "src/mir.tr"
                            if (_tr_str_eqv((dn), (bi->borrower))) {
#line 1738 "src/mir.tr"
                                pi = bk;
                            }
#line 1739 "src/mir.tr"
                            if (_tr_str_eqv((dn), (bj->borrower))) {
#line 1739 "src/mir.tr"
                                pj = bk;
                            }
                        } else if (1) {
                            __auto_type _ = _t1738;
                            /* pass */
                        }
#line 1741 "src/mir.tr"
                        bk = (bk + 1LL);
                    }
#line 1742 "src/mir.tr"
                    long long ui = ({ TrStr _apt_t1739 = _tr_str_retain(bi->borrower); __auto_type _wr = (last_use_in_block(blk, _apt_t1739)); _tr_str_release(_apt_t1739); _wr; });
#line 1743 "src/mir.tr"
                    long long uj = ({ TrStr _apt_t1740 = _tr_str_retain(bj->borrower); __auto_type _wr = (last_use_in_block(blk, _apt_t1740)); _tr_str_release(_apt_t1740); _wr; });
#line 1744 "src/mir.tr"
                    if ((ui < pi)) {
#line 1744 "src/mir.tr"
                        ui = pi;
                    }
#line 1745 "src/mir.tr"
                    if ((uj < pj)) {
#line 1745 "src/mir.tr"
                        uj = pj;
                    }
#line 1746 "src/mir.tr"
                    if (((pi <= uj) && (pj <= ui))) {
#line 1747 "src/mir.tr"
                        TrStr kind = _tr_str_lit_len("a mutable borrow", 16LL);
#line 1748 "src/mir.tr"
                        if ((!(bi->is_exclusive && bj->is_exclusive))) {
#line 1748 "src/mir.tr"
                            TrStr _strtmp_t1741 = _tr_str_lit_len("a mutable and a shared borrow", 29LL);
                            _tr_str_release(kind);
                            kind = _strtmp_t1741;
                        }
#line 1749 "src/mir.tr"
                        ({ TrStr _at_t1742 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (bi->borrower))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bj->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' are ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kind)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bi->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' that are live at the same time", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1742); _tr_str_release(_at_t1742); });
                        _tr_str_release(kind);
                    }
                } else if (((((bj->decl_block >= 0LL) && (bj->decl_block < mf->blocks->len)) && _tr_str_eqv((bi->source), (bj->source))) && (bi->is_exclusive || bj->is_exclusive))) {
#line 1755 "src/mir.tr"
                    if ((_borrow_live_at_creation(mf, live, bi, bj) || _borrow_live_at_creation(mf, live, bj, bi))) {
#line 1756 "src/mir.tr"
                        TrStr kind2 = _tr_str_lit_len("a mutable borrow", 16LL);
#line 1757 "src/mir.tr"
                        if ((!(bi->is_exclusive && bj->is_exclusive))) {
#line 1757 "src/mir.tr"
                            TrStr _strtmp_t1743 = _tr_str_lit_len("a mutable and a shared borrow", 29LL);
                            _tr_str_release(kind2);
                            kind2 = _strtmp_t1743;
                        }
#line 1758 "src/mir.tr"
                        ({ TrStr _at_t1744 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (bi->borrower))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bj->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' are ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kind2)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bi->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' that are live at the same time", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1744); _tr_str_release(_at_t1744); });
                        _tr_str_release(kind2);
                    }
                }
#line 1759 "src/mir.tr"
                j = (j + 1LL);
            }
        }
#line 1760 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1761 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_ptr_free_obj(live, _trdrop_LiveSet);
    return out;
}

__attribute__((hot)) List_TrStr* mir_shared_ref_param_violations(HirFunction* hf, TrMap* mutating_methods) {
#line 1768 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1770 "src/mir.tr"
    List_TrStr* shps = (void*)List_TrStr_new();
#line 1771 "src/mir.tr"
    long long pi = 0LL;
#line 1772 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 1773 "src/mir.tr"
        AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 1774 "src/mir.tr"
        if ((pty->is_borrow && (!pty->is_mut_borrow))) {
#line 1775 "src/mir.tr"
            ({ TrStr _apt_t1745 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(shps, _apt_t1745); _tr_str_release(_apt_t1745); });
        }
#line 1776 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 1777 "src/mir.tr"
    if ((shps->len == 0LL)) {
#line 1777 "src/mir.tr"
        List_TrStr_free(shps);
        return out;
    }
#line 1778 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1779 "src/mir.tr"
    long long sk = 0LL;
#line 1780 "src/mir.tr"
    while ((sk < shps->len)) {
#line 1781 "src/mir.tr"
        TrStr pn = List_TrStr_get(shps, sk);
#line 1782 "src/mir.tr"
        long long bn = 0LL;
#line 1783 "src/mir.tr"
        while ((bn < mf->blocks->len)) {
#line 1784 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1785 "src/mir.tr"
            long long si = 0LL;
#line 1786 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 1787 "src/mir.tr"
                MirStmt* stmt = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 1788 "src/mir.tr"
                HirExpr* sval = ((HirExpr*)(0LL));
#line 1789 "src/mir.tr"
                TrStr desc = _tr_str_lit_len("", 0LL);
#line 1790 "src/mir.tr"
                __auto_type _t1746 = (*stmt);
                if (_t1746.tag == MirStmt_MAssign) {
                    __auto_type wp = _t1746.data.MAssign.place;
__auto_type wv = _t1746.data.MAssign.value;
#line 1792 "src/mir.tr"
                    sval = wv;
#line 1793 "src/mir.tr"
                    if (_tr_str_eqv((wp), (pn))) {
#line 1793 "src/mir.tr"
                        TrStr _strtmp_t1747 = _tr_str_lit_len("reassign", 8LL);
                        _tr_str_release(desc);
                        desc = _strtmp_t1747;
                    }
                } else if (_t1746.tag == MirStmt_MDeclare) {
                    __auto_type dv = _t1746.data.MDeclare.value;
                    sval = dv;
                } else if (_t1746.tag == MirStmt_MEval) {
                    __auto_type ev = _t1746.data.MEval.value;
                    sval = ev;
                }
#line 1796 "src/mir.tr"
                if ((_tr_str_eqv((desc), (_tr_str_lit_len("", 0LL))) && _is_mutating_call_on(sval, pn, mutating_methods, _tr_str_lit_len("", 0LL)))) {
#line 1797 "src/mir.tr"
                    TrStr _strtmp_t1748 = _tr_str_lit_len("call a mutating method on", 25LL);
                    _tr_str_release(desc);
                    desc = _strtmp_t1748;
                }
#line 1798 "src/mir.tr"
                if ((!_tr_str_eqv((desc), (_tr_str_lit_len("", 0LL))))) {
#line 1799 "src/mir.tr"
                    ({ TrStr _at_t1749 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot ", 7LL)), (desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" '", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1749); _tr_str_release(_at_t1749); });
                }
#line 1800 "src/mir.tr"
                si = (si + 1LL);
                _tr_str_release(desc);
            }
#line 1801 "src/mir.tr"
            bn = (bn + 1LL);
        }
#line 1802 "src/mir.tr"
        sk = (sk + 1LL);
        _tr_str_release(pn);
    }
#line 1803 "src/mir.tr"
    List_TrStr_free(shps);
    _tr_obj_release(mf, _trdrop_MirFunction);
    return out;
}

__attribute__((hot)) TrStr _b3_root_ident(HirExpr* e) {
#line 1810 "src/mir.tr"
    HirExpr* cur = e;
#line 1811 "src/mir.tr"
    long long guard = 0LL;
#line 1812 "src/mir.tr"
    while (((((unsigned long long)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 1813 "src/mir.tr"
        __auto_type _t1750 = (*cur);
        if (_t1750.tag == HirExpr_EIdent) {
            __auto_type n = _t1750.data.EIdent.name;
            TrStr _trret178 = _tr_str_retain(n);
            return _trret178;
        } else if (_t1750.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1750.data.EPropAccess.obj;
            cur = o;
        } else if (_t1750.tag == HirExpr_EIndex) {
            __auto_type o = _t1750.data.EIndex.obj;
            cur = o;
        } else if (1) {
            __auto_type _ = _t1750;
            return _tr_str_lit_len("", 0LL);
        }
#line 1818 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 1819 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool _b3_is_plain_ident(HirExpr* e) {
#line 1822 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1822 "src/mir.tr"
        return false;
    }
#line 1823 "src/mir.tr"
    __auto_type _t1751 = (*e);
    if (_t1751.tag == HirExpr_EIdent) {
        return true;
    } else if (1) {
        __auto_type _ = _t1751;
        return false;
    }
}

__attribute__((hot)) bool _b3_nested_mut_call(HirExpr* e, TrStr pn, TrMap* mm) {
#line 1828 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1828 "src/mir.tr"
        return false;
    }
#line 1829 "src/mir.tr"
    __auto_type _t1752 = (*e);
    if (_t1752.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1752.data.EMethodCall.obj;
__auto_type method = _t1752.data.EMethodCall.method;
#line 1831 "src/mir.tr"
        if ((((unsigned long long)(obj)) == ((unsigned long long)(0LL)))) {
#line 1831 "src/mir.tr"
            return false;
        }
#line 1832 "src/mir.tr"
        if (_b3_is_plain_ident(obj)) {
#line 1832 "src/mir.tr"
            return false;
        }
#line 1833 "src/mir.tr"
        if (({ TrStr _cmpa_t1753 = (_b3_root_ident(obj)); TrStr _cmpb_t1754 = (pn); _Bool _cmpr_t1755 = !_tr_str_eqv(_cmpa_t1753, _cmpb_t1754); _tr_str_release(_cmpa_t1753); _cmpr_t1755; })) {
#line 1833 "src/mir.tr"
            return false;
        }
#line 1834 "src/mir.tr"
        TrStr tn = _tr_str_retain(hir_expr_type(obj)->name);
#line 1835 "src/mir.tr"
        if (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL))))) {
#line 1836 "src/mir.tr"
            bool _trret179 = (((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL))));
            _tr_str_release(tn);
            return _trret179;
        }
#line 1837 "src/mir.tr"
        bool _trret180 = ({ TrStr _dkt_t1756 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1756))); _tr_str_release(_dkt_t1756); _wr; });
        _tr_str_release(tn);
        return _trret180;
    } else if (1) {
        __auto_type _ = _t1752;
        return false;
    }
}

__attribute__((hot)) void _b3_block(HirBlock* b, TrStr pn, TrMap* mm, List_TrStr* out) {
#line 1841 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 1841 "src/mir.tr"
        return;
    }
#line 1842 "src/mir.tr"
    long long i = 0LL;
#line 1843 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 1844 "src/mir.tr"
        _b3_stmt(((HirStmt*)List_ptr_get(b->stmts, i)), pn, mm, out);
#line 1845 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_stmt(HirStmt* s, TrStr pn, TrMap* mm, List_TrStr* out) {
#line 1848 "src/mir.tr"
    if ((((unsigned long long)(s)) == ((unsigned long long)(0LL)))) {
#line 1848 "src/mir.tr"
        return;
    }
#line 1849 "src/mir.tr"
    __auto_type _t1757 = (*s);
    if (_t1757.tag == HirStmt_SAssign) {
        __auto_type tgt = _t1757.data.SAssign.target;
__auto_type val = _t1757.data.SAssign.val;
#line 1851 "src/mir.tr"
        if ((((((unsigned long long)(tgt)) != ((unsigned long long)(0LL))) && (!_b3_is_plain_ident(tgt))) && ({ TrStr _cmpa_t1758 = (_b3_root_ident(tgt)); TrStr _cmpb_t1759 = (pn); _Bool _cmpr_t1760 = _tr_str_eqv(_cmpa_t1758, _cmpb_t1759); _tr_str_release(_cmpa_t1758); _cmpr_t1760; }))) {
#line 1852 "src/mir.tr"
            ({ TrStr _at_t1761 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot assign through '", 23LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1761); _tr_str_release(_at_t1761); });
        } else if (_b3_nested_mut_call(val, pn, mm)) {
#line 1854 "src/mir.tr"
            ({ TrStr _at_t1762 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1762); _tr_str_release(_at_t1762); });
        }
    } else if (_t1757.tag == HirStmt_SExpr) {
        __auto_type e = _t1757.data.SExpr.expr;
#line 1856 "src/mir.tr"
        if (_b3_nested_mut_call(e, pn, mm)) {
#line 1857 "src/mir.tr"
            ({ TrStr _at_t1763 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1763); _tr_str_release(_at_t1763); });
        }
    } else if (_t1757.tag == HirStmt_SLet) {
        __auto_type v = _t1757.data.SLet.val;
#line 1859 "src/mir.tr"
        if (_b3_nested_mut_call(v, pn, mm)) {
#line 1860 "src/mir.tr"
            ({ TrStr _at_t1764 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1764); _tr_str_release(_at_t1764); });
        }
    } else if (_t1757.tag == HirStmt_SIf) {
        __auto_type tb = _t1757.data.SIf.then_b;
__auto_type eb = _t1757.data.SIf.else_b;
#line 1862 "src/mir.tr"
        _b3_block(tb, pn, mm, out);
#line 1863 "src/mir.tr"
        _b3_block(eb, pn, mm, out);
    } else if (_t1757.tag == HirStmt_SWhile) {
        __auto_type body = _t1757.data.SWhile.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1757.tag == HirStmt_SFor) {
        __auto_type body = _t1757.data.SFor.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1757.tag == HirStmt_SForUnpack) {
        __auto_type body = _t1757.data.SForUnpack.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1757.tag == HirStmt_SUnsafe) {
        __auto_type body = _t1757.data.SUnsafe.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1757.tag == HirStmt_SWith) {
        __auto_type body = _t1757.data.SWith.body;
        _b3_block(body, pn, mm, out);
    } else if (_t1757.tag == HirStmt_SMatch) {
        __auto_type arms = _t1757.data.SMatch.arms;
#line 1870 "src/mir.tr"
        long long i = 0LL;
#line 1871 "src/mir.tr"
        while ((i < arms->len)) {
#line 1872 "src/mir.tr"
            _b3_block(((HirMatchArm*)List_ptr_get(arms, i))->body, pn, mm, out);
#line 1873 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1757.tag == HirStmt_STry) {
        __auto_type tb = _t1757.data.STry.try_body;
__auto_type catches = _t1757.data.STry.catches;
__auto_type fb = _t1757.data.STry.finally_b;
#line 1875 "src/mir.tr"
        _b3_block(tb, pn, mm, out);
#line 1876 "src/mir.tr"
        long long i = 0LL;
#line 1877 "src/mir.tr"
        while ((i < catches->len)) {
#line 1878 "src/mir.tr"
            _b3_block((*((HirCatchClause**)List_ptr_get(catches, i)))->body, pn, mm, out);
#line 1879 "src/mir.tr"
            i = (i + 1LL);
        }
#line 1880 "src/mir.tr"
        _b3_block(fb, pn, mm, out);
    } else if (_t1757.tag == HirStmt_SDefer) {
        __auto_type inner = _t1757.data.SDefer.stmt;
        _b3_stmt(inner, pn, mm, out);
    } else if (1) {
        __auto_type _ = _t1757;
        /* pass */
    }
}

__attribute__((hot)) bool _b3_pass_to_mut(HirExpr* e, TrStr pn, TrMap* sigs) {
#line 1886 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1886 "src/mir.tr"
        return false;
    }
#line 1887 "src/mir.tr"
    __auto_type _t1765 = (*e);
    if (_t1765.tag == HirExpr_ECall) {
        __auto_type callee = _t1765.data.ECall.callee;
__auto_type args = _t1765.data.ECall.args;
#line 1889 "src/mir.tr"
        __auto_type _t1766 = (*callee);
        if (_t1766.tag == HirExpr_EIdent) {
            __auto_type fnm = _t1766.data.EIdent.name;
#line 1891 "src/mir.tr"
            if (_tr_dict_contains(sigs, _tr_strz(fnm))) {
#line 1892 "src/mir.tr"
                AstType* sg = ((AstType*)(uintptr_t)_tr_dict_get(sigs, _tr_strz(fnm)));
#line 1893 "src/mir.tr"
                long long k = 0LL;
#line 1894 "src/mir.tr"
                while (((k < args->len) && (k < (sg->args->len - 1LL)))) {
#line 1895 "src/mir.tr"
                    AstType** pt = ((AstType**)List_ptr_get(sg->args, k));
#line 1896 "src/mir.tr"
                    if (((((unsigned long long)(pt)) != ((unsigned long long)(0LL))) && (*pt)->is_mut_borrow)) {
#line 1897 "src/mir.tr"
                        __auto_type _t1767 = (*((HirExpr*)List_ptr_get(args, k)));
                        if (_t1767.tag == HirExpr_EIdent) {
                            __auto_type an = _t1767.data.EIdent.name;
#line 1899 "src/mir.tr"
                            if (_tr_str_eqv((an), (pn))) {
#line 1899 "src/mir.tr"
                                return true;
                            }
                        } else if (1) {
                            __auto_type _ = _t1767;
                            /* pass */
                        }
                    }
#line 1901 "src/mir.tr"
                    k = (k + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t1766;
            /* pass */
        }
#line 1903 "src/mir.tr"
        long long j = 0LL;
#line 1904 "src/mir.tr"
        while ((j < args->len)) {
#line 1905 "src/mir.tr"
            if (_b3_pass_to_mut(((HirExpr*)List_ptr_get(args, j)), pn, sigs)) {
#line 1905 "src/mir.tr"
                return true;
            }
#line 1906 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t1765;
        /* pass */
    }
#line 1908 "src/mir.tr"
    return false;
}

__attribute__((hot)) void _b3_stmt_pass(HirStmt* s, TrStr pn, TrMap* sigs, List_TrStr* out) {
#line 1911 "src/mir.tr"
    if ((((unsigned long long)(s)) == ((unsigned long long)(0LL)))) {
#line 1911 "src/mir.tr"
        return;
    }
#line 1912 "src/mir.tr"
    __auto_type _t1768 = (*s);
    if (_t1768.tag == HirStmt_SExpr) {
        __auto_type e = _t1768.data.SExpr.expr;
#line 1914 "src/mir.tr"
        if (_b3_pass_to_mut(e, pn, sigs)) {
#line 1914 "src/mir.tr"
            ({ TrStr _at_t1769 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1769); _tr_str_release(_at_t1769); });
        }
    } else if (_t1768.tag == HirStmt_SLet) {
        __auto_type v = _t1768.data.SLet.val;
#line 1916 "src/mir.tr"
        if (_b3_pass_to_mut(v, pn, sigs)) {
#line 1916 "src/mir.tr"
            ({ TrStr _at_t1770 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1770); _tr_str_release(_at_t1770); });
        }
    } else if (_t1768.tag == HirStmt_SAssign) {
        __auto_type v = _t1768.data.SAssign.val;
#line 1918 "src/mir.tr"
        if (_b3_pass_to_mut(v, pn, sigs)) {
#line 1918 "src/mir.tr"
            ({ TrStr _at_t1771 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1771); _tr_str_release(_at_t1771); });
        }
    } else if (_t1768.tag == HirStmt_SIf) {
        __auto_type tb = _t1768.data.SIf.then_b;
__auto_type eb = _t1768.data.SIf.else_b;
#line 1920 "src/mir.tr"
        _b3_block_pass(tb, pn, sigs, out);
#line 1921 "src/mir.tr"
        _b3_block_pass(eb, pn, sigs, out);
    } else if (_t1768.tag == HirStmt_SWhile) {
        __auto_type body = _t1768.data.SWhile.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1768.tag == HirStmt_SFor) {
        __auto_type body = _t1768.data.SFor.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1768.tag == HirStmt_SForUnpack) {
        __auto_type body = _t1768.data.SForUnpack.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1768.tag == HirStmt_SUnsafe) {
        __auto_type body = _t1768.data.SUnsafe.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1768.tag == HirStmt_SWith) {
        __auto_type body = _t1768.data.SWith.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t1768.tag == HirStmt_SMatch) {
        __auto_type arms = _t1768.data.SMatch.arms;
#line 1928 "src/mir.tr"
        long long i = 0LL;
#line 1929 "src/mir.tr"
        while ((i < arms->len)) {
#line 1930 "src/mir.tr"
            _b3_block_pass(((HirMatchArm*)List_ptr_get(arms, i))->body, pn, sigs, out);
#line 1931 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1768.tag == HirStmt_STry) {
        __auto_type tb = _t1768.data.STry.try_body;
__auto_type catches = _t1768.data.STry.catches;
__auto_type fb = _t1768.data.STry.finally_b;
#line 1933 "src/mir.tr"
        _b3_block_pass(tb, pn, sigs, out);
#line 1934 "src/mir.tr"
        long long i = 0LL;
#line 1935 "src/mir.tr"
        while ((i < catches->len)) {
#line 1936 "src/mir.tr"
            _b3_block_pass((*((HirCatchClause**)List_ptr_get(catches, i)))->body, pn, sigs, out);
#line 1937 "src/mir.tr"
            i = (i + 1LL);
        }
#line 1938 "src/mir.tr"
        _b3_block_pass(fb, pn, sigs, out);
    } else if (1) {
        __auto_type _ = _t1768;
        /* pass */
    }
}

__attribute__((hot)) void _b3_block_pass(HirBlock* b, TrStr pn, TrMap* sigs, List_TrStr* out) {
#line 1942 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 1942 "src/mir.tr"
        return;
    }
#line 1943 "src/mir.tr"
    long long i = 0LL;
#line 1944 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 1945 "src/mir.tr"
        _b3_stmt_pass(((HirStmt*)List_ptr_get(b->stmts, i)), pn, sigs, out);
#line 1946 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_aliases(HirBlock* b, List_TrStr* names) {
#line 1951 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 1951 "src/mir.tr"
        return;
    }
#line 1952 "src/mir.tr"
    long long i = 0LL;
#line 1953 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 1954 "src/mir.tr"
        __auto_type _t1772 = (*((HirStmt*)List_ptr_get(b->stmts, i)));
        if (_t1772.tag == HirStmt_SLet) {
            __auto_type ln = _t1772.data.SLet.name;
__auto_type lv = _t1772.data.SLet.val;
#line 1956 "src/mir.tr"
            if ((((unsigned long long)(lv)) != ((unsigned long long)(0LL)))) {
#line 1957 "src/mir.tr"
                __auto_type _t1773 = (*lv);
                if (_t1773.tag == HirExpr_EIdent) {
                    __auto_type src = _t1773.data.EIdent.name;
#line 1959 "src/mir.tr"
                    long long k = 0LL;
#line 1960 "src/mir.tr"
                    bool known = false;
#line 1961 "src/mir.tr"
                    bool already = false;
#line 1962 "src/mir.tr"
                    while ((k < names->len)) {
#line 1963 "src/mir.tr"
                        if (({ TrStr _cmpa_t1774 = (List_TrStr_get(names, k)); TrStr _cmpb_t1775 = (src); _Bool _cmpr_t1776 = _tr_str_eqv(_cmpa_t1774, _cmpb_t1775); _tr_str_release(_cmpa_t1774); _cmpr_t1776; })) {
#line 1963 "src/mir.tr"
                            known = true;
                        }
#line 1964 "src/mir.tr"
                        if (({ TrStr _cmpa_t1777 = (List_TrStr_get(names, k)); TrStr _cmpb_t1778 = (ln); _Bool _cmpr_t1779 = _tr_str_eqv(_cmpa_t1777, _cmpb_t1778); _tr_str_release(_cmpa_t1777); _cmpr_t1779; })) {
#line 1964 "src/mir.tr"
                            already = true;
                        }
#line 1965 "src/mir.tr"
                        k = (k + 1LL);
                    }
#line 1966 "src/mir.tr"
                    if ((known && (!already))) {
#line 1966 "src/mir.tr"
                        List_TrStr_append(names, ln);
                    }
                } else if (1) {
                    __auto_type _ = _t1773;
                    /* pass */
                }
            }
        } else if (_t1772.tag == HirStmt_SIf) {
            __auto_type tb = _t1772.data.SIf.then_b;
__auto_type eb = _t1772.data.SIf.else_b;
#line 1969 "src/mir.tr"
            _b3_aliases(tb, names);
#line 1970 "src/mir.tr"
            _b3_aliases(eb, names);
        } else if (_t1772.tag == HirStmt_SWhile) {
            __auto_type body = _t1772.data.SWhile.body;
            _b3_aliases(body, names);
        } else if (_t1772.tag == HirStmt_SFor) {
            __auto_type body = _t1772.data.SFor.body;
            _b3_aliases(body, names);
        } else if (1) {
            __auto_type _ = _t1772;
            /* pass */
        }
#line 1974 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_alias_mut(HirBlock* b, TrStr an, TrMap* mm, List_TrStr* out, TrStr pn) {
#line 1978 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 1978 "src/mir.tr"
        return;
    }
#line 1979 "src/mir.tr"
    long long i = 0LL;
#line 1980 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 1981 "src/mir.tr"
        HirStmt* st = ((HirStmt*)List_ptr_get(b->stmts, i));
#line 1982 "src/mir.tr"
        HirExpr* ev = ((HirExpr*)(0LL));
#line 1983 "src/mir.tr"
        __auto_type _t1780 = (*st);
        if (_t1780.tag == HirStmt_SExpr) {
            __auto_type e = _t1780.data.SExpr.expr;
            ev = e;
        } else if (_t1780.tag == HirStmt_SLet) {
            __auto_type lv = _t1780.data.SLet.val;
            ev = lv;
        } else if (_t1780.tag == HirStmt_SAssign) {
            __auto_type av = _t1780.data.SAssign.val;
            ev = av;
        } else if (_t1780.tag == HirStmt_SIf) {
            __auto_type tb = _t1780.data.SIf.then_b;
__auto_type eb = _t1780.data.SIf.else_b;
#line 1988 "src/mir.tr"
            _b3_alias_mut(tb, an, mm, out, pn);
#line 1989 "src/mir.tr"
            _b3_alias_mut(eb, an, mm, out, pn);
        } else if (_t1780.tag == HirStmt_SWhile) {
            __auto_type body = _t1780.data.SWhile.body;
            _b3_alias_mut(body, an, mm, out, pn);
        } else if (_t1780.tag == HirStmt_SFor) {
            __auto_type body = _t1780.data.SFor.body;
            _b3_alias_mut(body, an, mm, out, pn);
        } else if (1) {
            __auto_type _ = _t1780;
            /* pass */
        }
#line 1993 "src/mir.tr"
        if (_is_mutating_call_on(ev, an, mm, _tr_str_lit_len("", 0LL))) {
#line 1994 "src/mir.tr"
            ({ TrStr _at_t1781 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on '", 34LL)), (an))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', an alias of '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a SHARED `ref` parameter (read-only)", 41LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t1781); _tr_str_release(_at_t1781); });
        }
#line 1995 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) List_TrStr* mir_shared_ref_param_field_writes(HirFunction* hf, TrMap* mm, TrMap* sigs) {
#line 1998 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1999 "src/mir.tr"
    long long pi = 0LL;
#line 2000 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 2001 "src/mir.tr"
        AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 2002 "src/mir.tr"
        if ((pty->is_borrow && (!pty->is_mut_borrow))) {
#line 2003 "src/mir.tr"
            TrStr pn = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name);
#line 2004 "src/mir.tr"
            _b3_block(hf->body, pn, mm, out);
#line 2005 "src/mir.tr"
            List_TrStr* names = (void*)List_TrStr_new();
#line 2006 "src/mir.tr"
            List_TrStr_append(names, pn);
#line 2007 "src/mir.tr"
            _b3_aliases(hf->body, names);
#line 2008 "src/mir.tr"
            long long ni = 0LL;
#line 2009 "src/mir.tr"
            while ((ni < names->len)) {
#line 2010 "src/mir.tr"
                ({ __auto_type _ord_t1783 = (hf->body); TrStr _at_t1782 = (List_TrStr_get(names, ni)); _b3_block_pass(_ord_t1783, _at_t1782, sigs, out); _tr_str_release(_at_t1782); });
#line 2011 "src/mir.tr"
                if ((ni > 0LL)) {
#line 2011 "src/mir.tr"
                    ({ __auto_type _ord_t1785 = (hf->body); TrStr _at_t1784 = (List_TrStr_get(names, ni)); _b3_alias_mut(_ord_t1785, _at_t1784, mm, out, pn); _tr_str_release(_at_t1784); });
                }
#line 2012 "src/mir.tr"
                ni = (ni + 1LL);
            }
            _tr_str_release(pn);
            List_TrStr_free(names);
        }
#line 2013 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 2014 "src/mir.tr"
    return out;
}

__attribute__((hot)) List_ptr* mir_if_drop_plan(HirFunction* hf) {
#line 2017 "src/mir.tr"
    List_ptr* out = (void*)List_ptr_new();
#line 2018 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 2019 "src/mir.tr"
    if ((!mf->complete)) {
#line 2019 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 2020 "src/mir.tr"
    if ((mf->if_bodies->len == 0LL)) {
#line 2020 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 2021 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 2022 "src/mir.tr"
    List_ptr* drops = compute_drops(mf, live);
#line 2028 "src/mir.tr"
    long long bi = 0LL;
#line 2029 "src/mir.tr"
    while ((bi < mf->blocks->len)) {
#line 2030 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 2031 "src/mir.tr"
        if (((((unsigned long long)(blk->hir_block)) != ((unsigned long long)(0LL))) && is_if_body(mf, blk->hir_block))) {
#line 2032 "src/mir.tr"
            LiveSet* dd = ((LiveSet*)List_ptr_get(drops, blk->id));
#line 2033 "src/mir.tr"
            long long pi = 0LL;
#line 2034 "src/mir.tr"
            while ((pi < dd->items->len)) {
#line 2035 "src/mir.tr"
                DropSite* site = site_for(out, blk->hir_block);
#line 2036 "src/mir.tr"
                ({ __auto_type _ord_t1787 = (site->places); TrStr _at_t1786 = (List_TrStr_get(dd->items, pi)); set_add(_ord_t1787, _at_t1786); _tr_str_release(_at_t1786); });
#line 2037 "src/mir.tr"
                pi = (pi + 1LL);
            }
        }
#line 2038 "src/mir.tr"
        bi = (bi + 1LL);
    }
#line 2039 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_ptr_free_obj(drops, _trdrop_LiveSet);
    List_ptr_free_obj(live, _trdrop_LiveSet);
    return out;
}

__attribute__((hot)) TrStr set_str(List_TrStr* v) {
#line 2042 "src/mir.tr"
    TrStr s = _tr_str_lit_len("{", 1LL);
#line 2043 "src/mir.tr"
    long long i = 0LL;
#line 2044 "src/mir.tr"
    while ((i < v->len)) {
#line 2045 "src/mir.tr"
        if ((i > 0LL)) {
#line 2045 "src/mir.tr"
            TrStr _strtmp_t1789 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t1789;
        }
#line 2046 "src/mir.tr"
        TrStr _strtmp_t1791 = ({ TrStr _tr_cr = (List_TrStr_get(v, i)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t1791;
#line 2047 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2048 "src/mir.tr"
    TrStr _trret181 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
    _tr_str_release(s);
    return _trret181;
}

__attribute__((hot)) TrStr term_str(MirTerm* t) {
#line 2052 "src/mir.tr"
    __auto_type _t1792 = (*t);
    if (_t1792.tag == MirTerm_TGoto) {
        __auto_type n = _t1792.data.TGoto.target;
        return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(n)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("goto bb", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t1792.tag == MirTerm_TBranch) {
        __auto_type tt = _t1792.data.TBranch.t;
__auto_type ee = _t1792.data.TBranch.e;
        return ({ __auto_type _ord_t1793 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("branch <cond> ? bb", 18LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" : bb", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t1793); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ee)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t1792.tag == MirTerm_TReturn) {
        __auto_type _ = _t1792.data.TReturn.value;
        return _tr_str_lit_len("return <expr>", 13LL);
    } else if (_t1792.tag == MirTerm_TReturnVoid) {
        return _tr_str_lit_len("return", 6LL);
    } else if (_t1792.tag == MirTerm_TUnset) {
        return _tr_str_lit_len("<unset>", 7LL);
    }
#line 2058 "src/mir.tr"
    return _tr_str_lit_len("<?>", 3LL);
}

__attribute__((hot)) TrStr stmt_str(MirStmt* s) {
#line 2061 "src/mir.tr"
    __auto_type _t1794 = (*s);
    if (_t1794.tag == MirStmt_MDeclare) {
        __auto_type p = _t1794.data.MDeclare.place;
        TrStr _trret182 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("let ", 4LL)), (p))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = <expr>", 9LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret182;
    } else if (_t1794.tag == MirStmt_MAssign) {
        __auto_type p = _t1794.data.MAssign.place;
        TrStr _trret183 = _tr_strx_concatv((p), (_tr_str_lit_len(" = <expr>", 9LL)));
        return _trret183;
    } else if (_t1794.tag == MirStmt_MEval) {
        __auto_type _ = _t1794.data.MEval.value;
        return _tr_str_lit_len("eval <expr>", 11LL);
    }
#line 2065 "src/mir.tr"
    return _tr_str_lit_len("<?>", 3LL);
}

__attribute__((hot)) TrStr dump_mir(MirProgram* mp) {
#line 2068 "src/mir.tr"
    TrStr out = _tr_str_lit_len("", 0LL);
#line 2069 "src/mir.tr"
    long long fi = 0LL;
#line 2070 "src/mir.tr"
    while ((fi < mp->functions->len)) {
#line 2071 "src/mir.tr"
        MirFunction* f = ((MirFunction*)List_ptr_get(mp->functions, fi));
#line 2072 "src/mir.tr"
        TrStr tag = _tr_str_lit_len(" [complete]", 11LL);
#line 2073 "src/mir.tr"
        if ((!f->complete)) {
#line 2073 "src/mir.tr"
            TrStr _strtmp_t1795 = _tr_str_lit_len(" [INCOMPLETE - falls back to HIR]", 33LL);
            _tr_str_release(tag);
            tag = _strtmp_t1795;
        }
#line 2074 "src/mir.tr"
        if ((!_tr_str_eqv((f->unchecked), (_tr_str_lit_len("", 0LL))))) {
#line 2074 "src/mir.tr"
            ({ TrStr _ap_t1796 = (_tr_str_lit_len(" [UNCHECKED: ", 13LL)); TrStr _ap_t1797 = (f->unchecked); TrStr _ap_t1798 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&tag, _ap_t1796); _tr_str_append(&tag, _ap_t1797); _tr_str_append(&tag, _ap_t1798); });
        }
#line 2075 "src/mir.tr"
        ({ TrStr _ap_t1799 = (_tr_str_lit_len("fn ", 3LL)); TrStr _ap_t1800 = (f->name); TrStr _ap_t1801 = (_tr_str_lit_len("(", 1LL)); TrStr _ap_t1802 = (_tr_str_wrap(_tr_int_to_str((long long)(f->params->len)))); TrStr _ap_t1803 = (_tr_str_lit_len(" params), ", 10LL)); TrStr _ap_t1804 = (_tr_str_wrap(_tr_int_to_str((long long)(f->blocks->len)))); TrStr _ap_t1805 = (_tr_str_lit_len(" blocks", 7LL)); TrStr _ap_t1806 = (tag); TrStr _ap_t1807 = (_tr_str_lit_len(":\n", 2LL)); _tr_str_append(&out, _ap_t1799); _tr_str_append(&out, _ap_t1800); _tr_str_append(&out, _ap_t1801); _tr_str_append(&out, _ap_t1802); _tr_str_append(&out, _ap_t1803); _tr_str_append(&out, _ap_t1804); _tr_str_append(&out, _ap_t1805); _tr_str_append(&out, _ap_t1806); _tr_str_append(&out, _ap_t1807); _tr_str_release(_ap_t1802); _tr_str_release(_ap_t1804); });
#line 2076 "src/mir.tr"
        List_ptr* live = compute_liveness(f);
#line 2077 "src/mir.tr"
        List_ptr* drops = compute_drops(f, live);
#line 2079 "src/mir.tr"
        if ((f->borrows->len > 0LL)) {
#line 2080 "src/mir.tr"
            List_bool* outl = compute_borrow_outlives(f, live);
#line 2081 "src/mir.tr"
            long long ei = 0LL;
#line 2082 "src/mir.tr"
            while ((ei < f->borrows->len)) {
#line 2083 "src/mir.tr"
                BorrowEdge* ed = ((BorrowEdge*)List_ptr_get(f->borrows, ei));
#line 2084 "src/mir.tr"
                TrStr verdict = _tr_str_lit_len("NEEDS-EXTENSION", 15LL);
#line 2085 "src/mir.tr"
                if (List_bool_get(outl, ei)) {
#line 2085 "src/mir.tr"
                    TrStr _strtmp_t1808 = _tr_str_lit_len("PROVEN", 6LL);
                    _tr_str_release(verdict);
                    verdict = _strtmp_t1808;
                }
#line 2086 "src/mir.tr"
                ({ TrStr _ap_t1809 = (_tr_str_lit_len("  ; borrow ", 11LL)); TrStr _ap_t1810 = (ed->borrower); TrStr _ap_t1811 = (_tr_str_lit_len(" <- ", 4LL)); TrStr _ap_t1812 = (ed->source); TrStr _ap_t1813 = (_tr_str_lit_len(" : ", 3LL)); TrStr _ap_t1814 = (verdict); TrStr _ap_t1815 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t1809); _tr_str_append(&out, _ap_t1810); _tr_str_append(&out, _ap_t1811); _tr_str_append(&out, _ap_t1812); _tr_str_append(&out, _ap_t1813); _tr_str_append(&out, _ap_t1814); _tr_str_append(&out, _ap_t1815); });
#line 2087 "src/mir.tr"
                ei = (ei + 1LL);
                _tr_str_release(verdict);
            }
            List_bool_free(outl);
        }
#line 2088 "src/mir.tr"
        long long bi = 0LL;
#line 2089 "src/mir.tr"
        while ((bi < f->blocks->len)) {
#line 2090 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(f->blocks, bi));
#line 2091 "src/mir.tr"
            ({ TrStr _ap_t1816 = (_tr_str_lit_len("  bb", 4LL)); TrStr _ap_t1817 = (_tr_str_wrap(_tr_int_to_str((long long)(blk->id)))); TrStr _ap_t1818 = (_tr_str_lit_len(":\n", 2LL)); _tr_str_append(&out, _ap_t1816); _tr_str_append(&out, _ap_t1817); _tr_str_append(&out, _ap_t1818); _tr_str_release(_ap_t1817); });
#line 2092 "src/mir.tr"
            long long si = 0LL;
#line 2093 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 2094 "src/mir.tr"
                ({ TrStr _ap_t1819 = (_tr_str_lit_len("    ", 4LL)); TrStr _ap_t1820 = (stmt_str(((MirStmt*)List_ptr_get(blk->stmts, si)))); TrStr _ap_t1821 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t1819); _tr_str_append(&out, _ap_t1820); _tr_str_append(&out, _ap_t1821); _tr_str_release(_ap_t1820); });
#line 2095 "src/mir.tr"
                si = (si + 1LL);
            }
#line 2096 "src/mir.tr"
            ({ TrStr _ap_t1822 = (_tr_str_lit_len("    ", 4LL)); TrStr _ap_t1823 = (term_str(blk->term)); TrStr _ap_t1824 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t1822); _tr_str_append(&out, _ap_t1823); _tr_str_append(&out, _ap_t1824); _tr_str_release(_ap_t1823); });
#line 2097 "src/mir.tr"
            TrStr _strtmp_t1828 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((out), (_tr_str_lit_len("    ; live_out ", 15LL)))); TrStr _tr_cr = (set_str(((LiveSet*)List_ptr_get(live, blk->id))->items)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\n", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(out);
            out = _strtmp_t1828;
#line 2098 "src/mir.tr"
            ({ TrStr _ap_t1829 = (_tr_str_lit_len("    ; drop ", 11LL)); TrStr _ap_t1830 = (set_str(((LiveSet*)List_ptr_get(drops, blk->id))->items)); TrStr _ap_t1831 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t1829); _tr_str_append(&out, _ap_t1830); _tr_str_append(&out, _ap_t1831); _tr_str_release(_ap_t1830); });
#line 2099 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 2100 "src/mir.tr"
        fi = (fi + 1LL);
        _tr_str_release(tag);
        List_ptr_free_obj(drops, _trdrop_LiveSet);
        List_ptr_free_obj(live, _trdrop_LiveSet);
    }
#line 2101 "src/mir.tr"
    TrStr _trret184 = _tr_str_retain(out);
    _tr_str_release(out);
    return _trret184;
}

