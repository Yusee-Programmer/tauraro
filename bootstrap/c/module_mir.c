#include "tauraro_types.h"

TrStr _pl_root(HirExpr* e);
TrStr _pl_path(HirExpr* e);
TrStr _pl_index_seg(HirExpr* ix);
TrStr _pl_index_key_b(MirBuilder* b, HirExpr* ix);
TrStr _pl_index_seg_b(MirBuilder* b, HirExpr* ix);
TrStr _pl_path_b(MirBuilder* b, HirExpr* e);
void _ix_cond_facts(MirBuilder* b, HirExpr* c, bool want);
bool _pl_sym_distinct(TrStr a, TrStr b);
bool _pl_seg_may_alias(TrStr a, TrStr b);
bool _pl_overlap(TrStr a, TrStr b);
bool _is_mutating_call_on(HirExpr* val, TrStr source, TrMap* mm, TrStr bpath);
void _ix_count(MirBuilder* b, TrStr n);
void _ix_scan(MirBuilder* b, HirBlock* hb);
void _ix_scan_stmt(MirBuilder* b, HirStmt* sp);
bool _ix_block_exits(HirBlock* hb);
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
#line 480 "src/mir.tr"
    MirProgram* p = ((MirProgram*)_tr_obj_alloc(sizeof(MirProgram)));
#line 481 "src/mir.tr"
    { void* _cfn_t1809 = (void*)((void*)List_ptr_new()); void* _cfo_t1809 = (void*)(p->functions); p->functions = (List_ptr*)_cfn_t1809; _tr_ar_coll(_cfo_t1809, ({ static const _TrDropDesc _tdd_t1807 = {_TR_DK_OBJ, 0, _trdrop_MirFunction}; static const _TrDropDesc _tdd_t1808 = {_TR_DK_LIST_PTR, &_tdd_t1807, 0}; &_tdd_t1808; })); }
#line 482 "src/mir.tr"
    return p;
}

__attribute__((malloc,returns_nonnull,hot)) MirBuilder* MirBuilder_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 365 "src/mir.tr"
    MirBuilder* b = ((MirBuilder*)_tr_obj_alloc(sizeof(MirBuilder)));
#line 366 "src/mir.tr"
    { void* _cfn_t1812 = (void*)((void*)List_ptr_new()); void* _cfo_t1812 = (void*)(b->blocks); b->blocks = (List_ptr*)_cfn_t1812; _tr_ar_coll(_cfo_t1812, ({ static const _TrDropDesc _tdd_t1810 = {_TR_DK_OBJ, 0, _trdrop_MirBlock}; static const _TrDropDesc _tdd_t1811 = {_TR_DK_LIST_PTR, &_tdd_t1810, 0}; &_tdd_t1811; })); }
#line 367 "src/mir.tr"
    b->cur = (-1LL);
#line 368 "src/mir.tr"
    b->complete = true;
#line 369 "src/mir.tr"
    { void* _cfn_t1815 = (void*)((void*)List_ptr_new()); void* _cfo_t1815 = (void*)(b->if_bodies); b->if_bodies = (List_ptr*)_cfn_t1815; _tr_ar_coll(_cfo_t1815, ({ static const _TrDropDesc _tdd_t1813 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t1814 = {_TR_DK_LIST_PTR, &_tdd_t1813, 0}; &_tdd_t1814; })); }
#line 370 "src/mir.tr"
    b->in_unsafe = 0LL;
#line 371 "src/mir.tr"
    LiveSet* _cltmp_t1816 = LiveSet_init();
    _tr_obj_release(b->unsafe_pinned, _trdrop_LiveSet);
    b->unsafe_pinned = _cltmp_t1816;
#line 372 "src/mir.tr"
    { void* _cfn_t1818 = (void*)((void*)List_i64_new()); void* _cfo_t1818 = (void*)(b->loop_continue); b->loop_continue = (List_i64*)_cfn_t1818; _tr_ar_coll(_cfo_t1818, ({ static const _TrDropDesc _tdd_t1817 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1817; })); }
#line 373 "src/mir.tr"
    { void* _cfn_t1820 = (void*)((void*)List_i64_new()); void* _cfo_t1820 = (void*)(b->loop_break); b->loop_break = (List_i64*)_cfn_t1820; _tr_ar_coll(_cfo_t1820, ({ static const _TrDropDesc _tdd_t1819 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t1819; })); }
#line 374 "src/mir.tr"
    { void* _cfn_t1823 = (void*)((void*)List_ptr_new()); void* _cfo_t1823 = (void*)(b->borrows); b->borrows = (List_ptr*)_cfn_t1823; _tr_ar_coll(_cfo_t1823, ({ static const _TrDropDesc _tdd_t1821 = {_TR_DK_OBJ, 0, _trdrop_BorrowEdge}; static const _TrDropDesc _tdd_t1822 = {_TR_DK_LIST_PTR, &_tdd_t1821, 0}; &_tdd_t1822; })); }
#line 375 "src/mir.tr"
    { void* _cfn_t1826 = (void*)((void*)List_ptr_new()); void* _cfo_t1826 = (void*)(b->pwrites); b->pwrites = (List_ptr*)_cfn_t1826; _tr_ar_coll(_cfo_t1826, ({ static const _TrDropDesc _tdd_t1824 = {_TR_DK_OBJ, 0, _trdrop_PWrite}; static const _TrDropDesc _tdd_t1825 = {_TR_DK_LIST_PTR, &_tdd_t1824, 0}; &_tdd_t1825; })); }
#line 376 "src/mir.tr"
    { void* _cfn_t1828 = (void*)((void*)List_ptr_new()); void* _cfo_t1828 = (void*)(b->defers); b->defers = (List_ptr*)_cfn_t1828; _tr_ar_coll(_cfo_t1828, ({ static const _TrDropDesc _tdd_t1827 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1827; })); }
#line 377 "src/mir.tr"
    b->in_defer = 0LL;
#line 378 "src/mir.tr"
    TrStr _sfo_t1829 = b->unchecked;
    b->unchecked = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1829);
#line 379 "src/mir.tr"
    { void* _cfn_t1832 = (void*)(_tr_dict_new(8LL)); void* _cfo_t1832 = (void*)(b->ix_canon); b->ix_canon = (TrMap*)_cfn_t1832; _tr_ar_coll(_cfo_t1832, ({ static const _TrDropDesc _tdd_t1830 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t1831 = {_TR_DK_DICT, &_tdd_t1830, 0}; &_tdd_t1831; })); }
#line 380 "src/mir.tr"
    { void* _cfn_t1834 = (void*)(_tr_dict_new(8LL)); void* _cfo_t1834 = (void*)(b->ix_stable); b->ix_stable = (TrMap*)_cfn_t1834; _tr_ar_coll(_cfo_t1834, ({ static const _TrDropDesc _tdd_t1833 = {_TR_DK_DICT, 0, 0}; &_tdd_t1833; })); }
#line 381 "src/mir.tr"
    { void* _cfn_t1836 = (void*)((void*)List_TrStr_new()); void* _cfo_t1836 = (void*)(b->ix_facts); b->ix_facts = (List_TrStr*)_cfn_t1836; _tr_ar_coll(_cfo_t1836, ({ static const _TrDropDesc _tdd_t1835 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1835; })); }
#line 382 "src/mir.tr"
    b->ix_off = 0LL;
#line 383 "src/mir.tr"
    return b;
}

__attribute__((hot)) void MirBuilder_mark_unchecked(MirBuilder* self, TrStr kind) {
#line 386 "src/mir.tr"
    if (_tr_str_eqv((self->unchecked), (_tr_str_lit_len("", 0LL)))) {
#line 386 "src/mir.tr"
        TrStr _sfo_t1837 = self->unchecked;
        self->unchecked = _tr_str_retain(kind);
        _tr_str_release(_sfo_t1837);
    }
}

__attribute__((hot)) void MirBuilder_record_borrow(MirBuilder* self, TrStr borrower, TrStr source, bool exclusive) {
#line 390 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 391 "src/mir.tr"
    TrStr _sfo_t1838 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1838);
#line 392 "src/mir.tr"
    TrStr _sfo_t1839 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1839);
#line 393 "src/mir.tr"
    e->decl_block = self->cur;
#line 394 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 395 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 396 "src/mir.tr"
    TrStr _sfo_t1840 = e->path;
    e->path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1840);
#line 397 "src/mir.tr"
    e->via_collection = false;
#line 398 "src/mir.tr"
    e->check_only = false;
#line 399 "src/mir.tr"
    TrStr _sfo_t1841 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1841);
#line 400 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_coll_borrow(MirBuilder* self, TrStr borrower, TrStr source, bool exclusive) {
#line 404 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 405 "src/mir.tr"
    TrStr _sfo_t1842 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1842);
#line 406 "src/mir.tr"
    TrStr _sfo_t1843 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1843);
#line 407 "src/mir.tr"
    e->decl_block = self->cur;
#line 408 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 409 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 410 "src/mir.tr"
    TrStr _sfo_t1844 = e->path;
    e->path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1844);
#line 411 "src/mir.tr"
    e->via_collection = true;
#line 412 "src/mir.tr"
    e->check_only = false;
#line 413 "src/mir.tr"
    TrStr _sfo_t1845 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1845);
#line 414 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_path_borrow(MirBuilder* self, TrStr borrower, TrStr source, TrStr path, bool exclusive) {
#line 420 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 421 "src/mir.tr"
    TrStr _sfo_t1846 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t1846);
#line 422 "src/mir.tr"
    TrStr _sfo_t1847 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t1847);
#line 423 "src/mir.tr"
    e->decl_block = self->cur;
#line 424 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 425 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 426 "src/mir.tr"
    TrStr _sfo_t1848 = e->path;
    e->path = _tr_str_retain(path);
    _tr_str_release(_sfo_t1848);
#line 427 "src/mir.tr"
    e->via_collection = true;
#line 428 "src/mir.tr"
    e->check_only = false;
#line 429 "src/mir.tr"
    TrStr _sfo_t1849 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t1849);
#line 430 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_pwrite(MirBuilder* self, TrStr root, TrStr path) {
#line 434 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 434 "src/mir.tr"
        return;
    }
#line 435 "src/mir.tr"
    PWrite* w = ((PWrite*)_tr_obj_alloc(sizeof(PWrite)));
#line 436 "src/mir.tr"
    w->block = self->cur;
#line 437 "src/mir.tr"
    w->idx = (((MirBlock*)List_ptr_get(self->blocks, self->cur))->stmts->len - 1LL);
#line 438 "src/mir.tr"
    TrStr _sfo_t1850 = w->root;
    w->root = _tr_str_retain(root);
    _tr_str_release(_sfo_t1850);
#line 439 "src/mir.tr"
    TrStr _sfo_t1851 = w->path;
    w->path = _tr_str_retain(path);
    _tr_str_release(_sfo_t1851);
#line 440 "src/mir.tr"
    List_ptr_append(self->pwrites, _tr_obj_retain(w));
    _tr_obj_release(w, _trdrop_PWrite);
}

__attribute__((hot)) long long MirBuilder_cur_stmt_idx(MirBuilder* self) {
#line 444 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 444 "src/mir.tr"
        return (-1LL);
    }
#line 445 "src/mir.tr"
    return (((MirBlock*)List_ptr_get(self->blocks, self->cur))->stmts->len - 1LL);
}

__attribute__((hot)) long long MirBuilder_new_block(MirBuilder* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 449 "src/mir.tr"
    MirBlock* blk = ((MirBlock*)_tr_obj_alloc(sizeof(MirBlock)));
#line 450 "src/mir.tr"
    blk->id = self->blocks->len;
#line 451 "src/mir.tr"
    { void* _cfn_t1853 = (void*)((void*)List_ptr_new()); void* _cfo_t1853 = (void*)(blk->stmts); blk->stmts = (List_ptr*)_cfn_t1853; _tr_ar_coll(_cfo_t1853, ({ static const _TrDropDesc _tdd_t1852 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t1852; })); }
#line 452 "src/mir.tr"
    blk->term = box_mirterm(MirTerm_make_TUnset());
#line 453 "src/mir.tr"
    List_ptr_append(self->blocks, _tr_obj_retain(blk));
#line 454 "src/mir.tr"
    long long _trret193 = blk->id;
    _tr_obj_release(blk, _trdrop_MirBlock);
    return _trret193;
}

__attribute__((hot)) void MirBuilder_push_stmt(MirBuilder* self, MirStmt s) {
#line 457 "src/mir.tr"
    if ((self->cur >= 0LL)) {
#line 458 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(self->blocks, self->cur));
#line 459 "src/mir.tr"
        ({ __auto_type _ord_t1854 = (box_mirstmt(s)); List_ptr_append(blk->stmts, _ord_t1854); });
#line 463 "src/mir.tr"
        if ((((unsigned long long)(blk->hir_block)) == ((unsigned long long)(0LL)))) {
#line 464 "src/mir.tr"
            HirBlock* _cltmp_t1855 = _tr_obj_retain(self->cur_hb);
            _tr_obj_release(blk->hir_block, _trdrop_HirBlock);
            blk->hir_block = _cltmp_t1855;
        }
    }
}

__attribute__((hot)) void MirBuilder_set_term(MirBuilder* self, MirTerm t) {
#line 467 "src/mir.tr"
    if ((self->cur >= 0LL)) {
#line 468 "src/mir.tr"
        __auto_type _asg_t1856 = box_mirterm(t);
        ((MirBlock*)List_ptr_get(self->blocks, self->cur))->term = _asg_t1856;
    }
}

__attribute__((hot)) bool MirBuilder_terminated(MirBuilder* self) {
#line 473 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 473 "src/mir.tr"
        return true;
    }
#line 474 "src/mir.tr"
    __auto_type _t1857 = (*((MirBlock*)List_ptr_get(self->blocks, self->cur))->term);
    if (_t1857.tag == MirTerm_TUnset) {
        return false;
    } else if (1) {
        __auto_type _ = _t1857;
        return true;
    }
}

__attribute__((malloc,returns_nonnull,hot)) LiveSet* LiveSet_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1214 "src/mir.tr"
    LiveSet* s = ((LiveSet*)_tr_obj_alloc(sizeof(LiveSet)));
#line 1215 "src/mir.tr"
    { void* _cfn_t1859 = (void*)((void*)List_TrStr_new()); void* _cfo_t1859 = (void*)(s->items); s->items = (List_TrStr*)_cfn_t1859; _tr_ar_coll(_cfo_t1859, ({ static const _TrDropDesc _tdd_t1858 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1858; })); }
#line 1216 "src/mir.tr"
    return s;
}

__attribute__((hot)) bool LiveSet_has(LiveSet* self, TrStr s) {
#line 1219 "src/mir.tr"
    long long i = 0LL;
#line 1220 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1221 "src/mir.tr"
        if (({ TrStr _cmpa_t1860 = (List_TrStr_get(self->items, i)); TrStr _cmpb_t1861 = (s); _Bool _cmpr_t1862 = _tr_str_eqv(_cmpa_t1860, _cmpb_t1861); _tr_str_release(_cmpa_t1860); _cmpr_t1862; })) {
#line 1221 "src/mir.tr"
            return true;
        }
#line 1222 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1223 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool LiveSet_add(LiveSet* self, TrStr s) {
#line 1226 "src/mir.tr"
    if (LiveSet_has(self, s)) {
#line 1226 "src/mir.tr"
        return false;
    }
#line 1227 "src/mir.tr"
    List_TrStr_append(self->items, s);
#line 1228 "src/mir.tr"
    return true;
}

__attribute__((hot)) bool LiveSet_union_in(LiveSet* self, LiveSet* other) {
#line 1232 "src/mir.tr"
    bool changed = false;
#line 1233 "src/mir.tr"
    long long i = 0LL;
#line 1234 "src/mir.tr"
    while ((i < other->items->len)) {
#line 1235 "src/mir.tr"
        if (({ TrStr _at_t1863 = (List_TrStr_get(other->items, i)); __auto_type _wr = (LiveSet_add(self, _at_t1863)); _tr_str_release(_at_t1863); _wr; })) {
#line 1235 "src/mir.tr"
            changed = true;
        }
#line 1236 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1237 "src/mir.tr"
    return changed;
}

__attribute__((hot)) bool LiveSet_union_except(LiveSet* self, LiveSet* src, LiveSet* block) {
#line 1241 "src/mir.tr"
    bool changed = false;
#line 1242 "src/mir.tr"
    long long i = 0LL;
#line 1243 "src/mir.tr"
    while ((i < src->items->len)) {
#line 1244 "src/mir.tr"
        if (({ TrStr _at_t1864 = (List_TrStr_get(src->items, i)); __auto_type _wr = ((!LiveSet_has(block, _at_t1864))); _tr_str_release(_at_t1864); _wr; })) {
#line 1245 "src/mir.tr"
            if (({ TrStr _at_t1865 = (List_TrStr_get(src->items, i)); __auto_type _wr = (LiveSet_add(self, _at_t1865)); _tr_str_release(_at_t1865); _wr; })) {
#line 1245 "src/mir.tr"
                changed = true;
            }
        }
#line 1246 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1247 "src/mir.tr"
    return changed;
}

__attribute__((hot)) LiveSet* LiveSet_clone(LiveSet* self) {
#line 1250 "src/mir.tr"
    LiveSet* r = LiveSet_init();
#line 1251 "src/mir.tr"
    long long i = 0LL;
#line 1252 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1253 "src/mir.tr"
        ({ TrStr _ord_t1866 = (List_TrStr_get(self->items, i)); List_TrStr_append(r->items, _ord_t1866); _tr_str_release(_ord_t1866); });
#line 1254 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1255 "src/mir.tr"
    return r;
}

__attribute__((hot)) void LiveSet_retain_common(LiveSet* self, LiveSet* other) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1259 "src/mir.tr"
    List_TrStr* keep = (void*)List_TrStr_new();
#line 1260 "src/mir.tr"
    long long i = 0LL;
#line 1261 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1262 "src/mir.tr"
        if (({ TrStr _at_t1867 = (List_TrStr_get(self->items, i)); __auto_type _wr = (LiveSet_has(other, _at_t1867)); _tr_str_release(_at_t1867); _wr; })) {
#line 1262 "src/mir.tr"
            ({ TrStr _at_t1868 = (List_TrStr_get(self->items, i)); List_TrStr_append(keep, _at_t1868); _tr_str_release(_at_t1868); });
        }
#line 1263 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1264 "src/mir.tr"
    { void* _cfn_t1870 = (void*)(((List_TrStr*)_tr_coll_retain(keep))); void* _cfo_t1870 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t1870; _tr_ar_coll(_cfo_t1870, ({ static const _TrDropDesc _tdd_t1869 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1869; })); }
    List_TrStr_free(keep);
}

__attribute__((hot)) bool LiveSet_equals(LiveSet* self, LiveSet* other) {
#line 1267 "src/mir.tr"
    if ((self->items->len != other->items->len)) {
#line 1267 "src/mir.tr"
        return false;
    }
#line 1268 "src/mir.tr"
    long long i = 0LL;
#line 1269 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1270 "src/mir.tr"
        if (({ TrStr _at_t1871 = (List_TrStr_get(self->items, i)); __auto_type _wr = ((!LiveSet_has(other, _at_t1871))); _tr_str_release(_at_t1871); _wr; })) {
#line 1270 "src/mir.tr"
            return false;
        }
#line 1271 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1272 "src/mir.tr"
    return true;
}

__attribute__((hot)) void LiveSet_set_to(LiveSet* self, LiveSet* other) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1277 "src/mir.tr"
    List_TrStr* fresh = (void*)List_TrStr_new();
#line 1278 "src/mir.tr"
    long long i = 0LL;
#line 1279 "src/mir.tr"
    while ((i < other->items->len)) {
#line 1280 "src/mir.tr"
        ({ TrStr _at_t1872 = (List_TrStr_get(other->items, i)); List_TrStr_append(fresh, _at_t1872); _tr_str_release(_at_t1872); });
#line 1281 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1282 "src/mir.tr"
    { void* _cfn_t1874 = (void*)(((List_TrStr*)_tr_coll_retain(fresh))); void* _cfo_t1874 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t1874; _tr_ar_coll(_cfo_t1874, ({ static const _TrDropDesc _tdd_t1873 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1873; })); }
    List_TrStr_free(fresh);
}

__attribute__((hot)) LiveSet* LiveSet_minus(LiveSet* self, LiveSet* other) {
#line 1286 "src/mir.tr"
    LiveSet* r = LiveSet_init();
#line 1287 "src/mir.tr"
    long long i = 0LL;
#line 1288 "src/mir.tr"
    while ((i < self->items->len)) {
#line 1289 "src/mir.tr"
        if (({ TrStr _at_t1875 = (List_TrStr_get(self->items, i)); __auto_type _wr = ((!LiveSet_has(other, _at_t1875))); _tr_str_release(_at_t1875); _wr; })) {
#line 1289 "src/mir.tr"
            ({ TrStr _ord_t1876 = (List_TrStr_get(self->items, i)); List_TrStr_append(r->items, _ord_t1876); _tr_str_release(_ord_t1876); });
        }
#line 1290 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1291 "src/mir.tr"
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
        __auto_type _t1877 = (*cur);
        if (_t1877.tag == HirExpr_EIdent) {
            __auto_type n = _t1877.data.EIdent.name;
            TrStr _trret183 = _tr_str_retain(n);
            return _trret183;
        } else if (_t1877.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1877.data.EPropAccess.obj;
            cur = o;
        } else if (_t1877.tag == HirExpr_EIndex) {
            __auto_type o = _t1877.data.EIndex.obj;
            cur = o;
        } else if (1) {
            __auto_type _ = _t1877;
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
        __auto_type _t1878 = (*cur);
        if (_t1878.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1878.data.EPropAccess.obj;
__auto_type prop = _t1878.data.EPropAccess.prop;
#line 47 "src/mir.tr"
            List_TrStr_append(segs, prop);
#line 48 "src/mir.tr"
            cur = o;
        } else if (_t1878.tag == HirExpr_EIndex) {
            __auto_type o = _t1878.data.EIndex.obj;
__auto_type ix = _t1878.data.EIndex._tr_v_index;
#line 50 "src/mir.tr"
            ({ TrStr _at_t1879 = (_pl_index_seg(ix)); List_TrStr_append(segs, _at_t1879); _tr_str_release(_at_t1879); });
#line 51 "src/mir.tr"
            cur = o;
        } else if (1) {
            __auto_type _ = _t1878;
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
            ({ TrStr _ap_t1880 = (_tr_str_lit_len(".", 1LL)); _tr_str_append(&out, _ap_t1880); });
        }
#line 58 "src/mir.tr"
        ({ TrStr _ap_t1881 = (List_TrStr_get(segs, i)); _tr_str_append(&out, _ap_t1881); _tr_str_release(_ap_t1881); });
#line 59 "src/mir.tr"
        i = (i - 1LL);
    }
#line 60 "src/mir.tr"
    TrStr _trret184 = _tr_str_retain(out);
    List_TrStr_free(segs);
    _tr_str_release(out);
    return _trret184;
}

__attribute__((hot)) TrStr _pl_index_seg(HirExpr* ix) {
#line 65 "src/mir.tr"
    if ((((unsigned long long)(ix)) == ((unsigned long long)(0LL)))) {
#line 65 "src/mir.tr"
        return _tr_str_lit_len("[]", 2LL);
    }
#line 66 "src/mir.tr"
    __auto_type _t1882 = (*ix);
    if (_t1882.tag == HirExpr_ELitInt) {
        __auto_type v = _t1882.data.ELitInt.val;
#line 68 "src/mir.tr"
        if ((v >= 0LL)) {
#line 68 "src/mir.tr"
            return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(v)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        }
    } else if (1) {
        __auto_type _ = _t1882;
        /* pass */
    }
#line 70 "src/mir.tr"
    return _tr_str_lit_len("[]", 2LL);
}

__attribute__((hot)) TrStr _pl_index_key_b(MirBuilder* b, HirExpr* ix) {
#line 81 "src/mir.tr"
    if (((((unsigned long long)(ix)) == ((unsigned long long)(0LL))) || (b->ix_off > 0LL))) {
#line 81 "src/mir.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 82 "src/mir.tr"
    __auto_type _t1883 = (*ix);
    if (_t1883.tag == HirExpr_EIdent) {
        __auto_type n = _t1883.data.EIdent.name;
#line 84 "src/mir.tr"
        if (_tr_dict_contains(b->ix_canon, _tr_strz(n))) {
#line 84 "src/mir.tr"
            TrStr _trret185 = _tr_str_retain(_tr_str_unbox(_tr_dict_get(b->ix_canon, _tr_strz(n))));
            return _trret185;
        }
    } else if (_t1883.tag == HirExpr_EBinOp) {
        __auto_type op = _t1883.data.EBinOp.op;
__auto_type l = _t1883.data.EBinOp.left;
__auto_type r = _t1883.data.EBinOp.right;
#line 86 "src/mir.tr"
        if (((!_tr_str_eqv((op), (_tr_str_lit_len("+", 1LL)))) && (!_tr_str_eqv((op), (_tr_str_lit_len("-", 1LL)))))) {
#line 86 "src/mir.tr"
            return _tr_str_lit_len("", 0LL);
        }
#line 87 "src/mir.tr"
        TrStr kn = _tr_str_lit_len("", 0LL);
#line 88 "src/mir.tr"
        long long kc = 0LL;
#line 89 "src/mir.tr"
        bool have_c = false;
#line 90 "src/mir.tr"
        __auto_type _t1884 = (*l);
        if (_t1884.tag == HirExpr_EIdent) {
            __auto_type ln = _t1884.data.EIdent.name;
#line 92 "src/mir.tr"
            if (_tr_dict_contains(b->ix_canon, _tr_strz(ln))) {
#line 92 "src/mir.tr"
                TrStr _strtmp_t1885 = _tr_str_retain(_tr_str_unbox(_tr_dict_get(b->ix_canon, _tr_strz(ln))));
                _tr_str_release(kn);
                kn = _strtmp_t1885;
            }
        } else if (_t1884.tag == HirExpr_ELitInt) {
            __auto_type lv = _t1884.data.ELitInt.val;
#line 94 "src/mir.tr"
            if (_tr_str_eqv((op), (_tr_str_lit_len("+", 1LL)))) {
#line 95 "src/mir.tr"
                kc = lv;
#line 96 "src/mir.tr"
                have_c = true;
            }
        } else if (1) {
            __auto_type _ = _t1884;
            /* pass */
        }
#line 98 "src/mir.tr"
        __auto_type _t1886 = (*r);
        if (_t1886.tag == HirExpr_EIdent) {
            __auto_type rn = _t1886.data.EIdent.name;
#line 100 "src/mir.tr"
            if (((_tr_str_eqv((kn), (_tr_str_lit_len("", 0LL))) && have_c) && _tr_dict_contains(b->ix_canon, _tr_strz(rn)))) {
#line 100 "src/mir.tr"
                TrStr _strtmp_t1887 = _tr_str_retain(_tr_str_unbox(_tr_dict_get(b->ix_canon, _tr_strz(rn))));
                _tr_str_release(kn);
                kn = _strtmp_t1887;
            } else {
#line 101 "src/mir.tr"
                _tr_str_release(kn);
                return _tr_str_lit_len("", 0LL);
            }
        } else if (_t1886.tag == HirExpr_ELitInt) {
            __auto_type rv = _t1886.data.ELitInt.val;
#line 103 "src/mir.tr"
            if (have_c) {
#line 103 "src/mir.tr"
                _tr_str_release(kn);
                return _tr_str_lit_len("", 0LL);
            }
#line 104 "src/mir.tr"
            kc = rv;
#line 105 "src/mir.tr"
            if (_tr_str_eqv((op), (_tr_str_lit_len("-", 1LL)))) {
#line 105 "src/mir.tr"
                kc = (0LL - rv);
            }
        } else if (1) {
            __auto_type _ = _t1886;
            _tr_str_release(kn);
            return _tr_str_lit_len("", 0LL);
        }
#line 107 "src/mir.tr"
        if (_tr_str_eqv((kn), (_tr_str_lit_len("", 0LL)))) {
#line 107 "src/mir.tr"
            _tr_str_release(kn);
            return _tr_str_lit_len("", 0LL);
        }
#line 108 "src/mir.tr"
        long long at = _tr_str_index_ofv((kn), (_tr_str_lit_len("@", 1LL)));
#line 109 "src/mir.tr"
        if ((at < 0LL)) {
#line 109 "src/mir.tr"
            _tr_str_release(kn);
            return _tr_str_lit_len("", 0LL);
        }
#line 110 "src/mir.tr"
        TrStr _trret186 = ({ __auto_type _ord_t1888 = (({ TrStr _tr_cl = (_tr_str_slicev((kn), 0LL, at)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("@", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t1888); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)((_tr_str_to_int(_tr_strz(_tr_str_slicev((kn), (at + 1LL), _tr_str_lenv((kn))))) + kc))))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
        _tr_str_release(kn);
        return _trret186;
    } else if (1) {
        __auto_type _ = _t1883;
        /* pass */
    }
#line 112 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _pl_index_seg_b(MirBuilder* b, HirExpr* ix) {
#line 115 "src/mir.tr"
    TrStr k = _pl_index_key_b(b, ix);
#line 116 "src/mir.tr"
    if (_tr_str_eqv((k), (_tr_str_lit_len("", 0LL)))) {
#line 116 "src/mir.tr"
        TrStr _trret187 = _pl_index_seg(ix);
        _tr_str_release(k);
        return _trret187;
    }
#line 117 "src/mir.tr"
    TrStr seg = _tr_strx_concatv((_tr_str_lit_len("[$", 2LL)), (k));
#line 118 "src/mir.tr"
    long long fi = 0LL;
#line 119 "src/mir.tr"
    while ((fi < b->ix_facts->len)) {
#line 120 "src/mir.tr"
        TrStr f = List_TrStr_get(b->ix_facts, fi);
#line 121 "src/mir.tr"
        long long bang = _tr_str_index_ofv((f), (_tr_str_lit_len("!", 1LL)));
#line 122 "src/mir.tr"
        if (({ TrStr _cmpa_t1889 = (_tr_str_slicev((f), 0LL, bang)); TrStr _cmpb_t1890 = (k); _Bool _cmpr_t1891 = _tr_str_eqv(_cmpa_t1889, _cmpb_t1890); _tr_str_release(_cmpa_t1889); _cmpr_t1891; })) {
#line 122 "src/mir.tr"
            ({ TrStr _ap_t1892 = (_tr_str_lit_len("#", 1LL)); TrStr _ap_t1893 = (_tr_str_slicev((f), (bang + 1LL), _tr_str_lenv((f)))); _tr_str_append(&seg, _ap_t1892); _tr_str_append(&seg, _ap_t1893); _tr_str_release(_ap_t1893); });
        } else if (({ TrStr _cmpa_t1894 = (_tr_str_slicev((f), (bang + 1LL), _tr_str_lenv((f)))); TrStr _cmpb_t1895 = (k); _Bool _cmpr_t1896 = _tr_str_eqv(_cmpa_t1894, _cmpb_t1895); _tr_str_release(_cmpa_t1894); _cmpr_t1896; })) {
#line 123 "src/mir.tr"
            ({ TrStr _ap_t1897 = (_tr_str_lit_len("#", 1LL)); TrStr _ap_t1898 = (_tr_str_slicev((f), 0LL, bang)); _tr_str_append(&seg, _ap_t1897); _tr_str_append(&seg, _ap_t1898); _tr_str_release(_ap_t1898); });
        }
#line 124 "src/mir.tr"
        fi = (fi + 1LL);
        _tr_str_release(f);
    }
#line 125 "src/mir.tr"
    TrStr _trret188 = _tr_strx_concatv((seg), (_tr_str_lit_len("]", 1LL)));
    _tr_str_release(k);
    _tr_str_release(seg);
    return _trret188;
}

__attribute__((hot)) TrStr _pl_path_b(MirBuilder* b, HirExpr* e) {
#line 129 "src/mir.tr"
    List_TrStr* segs = (void*)List_TrStr_new();
#line 130 "src/mir.tr"
    HirExpr* cur = e;
#line 131 "src/mir.tr"
    long long guard = 0LL;
#line 132 "src/mir.tr"
    while (((((unsigned long long)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 133 "src/mir.tr"
        __auto_type _t1899 = (*cur);
        if (_t1899.tag == HirExpr_EPropAccess) {
            __auto_type o = _t1899.data.EPropAccess.obj;
__auto_type prop = _t1899.data.EPropAccess.prop;
#line 135 "src/mir.tr"
            List_TrStr_append(segs, prop);
#line 136 "src/mir.tr"
            cur = o;
        } else if (_t1899.tag == HirExpr_EIndex) {
            __auto_type o = _t1899.data.EIndex.obj;
__auto_type ix = _t1899.data.EIndex._tr_v_index;
#line 138 "src/mir.tr"
            ({ TrStr _at_t1900 = (_pl_index_seg_b(b, ix)); List_TrStr_append(segs, _at_t1900); _tr_str_release(_at_t1900); });
#line 139 "src/mir.tr"
            cur = o;
        } else if (1) {
            __auto_type _ = _t1899;
            cur = ((HirExpr*)(0LL));
        }
#line 141 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 142 "src/mir.tr"
    TrStr out = _tr_str_lit_len("", 0LL);
#line 143 "src/mir.tr"
    long long i = (segs->len - 1LL);
#line 144 "src/mir.tr"
    while ((i >= 0LL)) {
#line 145 "src/mir.tr"
        if ((!_tr_str_eqv((out), (_tr_str_lit_len("", 0LL))))) {
#line 145 "src/mir.tr"
            ({ TrStr _ap_t1901 = (_tr_str_lit_len(".", 1LL)); _tr_str_append(&out, _ap_t1901); });
        }
#line 146 "src/mir.tr"
        ({ TrStr _ap_t1902 = (List_TrStr_get(segs, i)); _tr_str_append(&out, _ap_t1902); _tr_str_release(_ap_t1902); });
#line 147 "src/mir.tr"
        i = (i - 1LL);
    }
#line 148 "src/mir.tr"
    TrStr _trret189 = _tr_str_retain(out);
    List_TrStr_free(segs);
    _tr_str_release(out);
    return _trret189;
}

__attribute__((hot)) void _ix_cond_facts(MirBuilder* b, HirExpr* c, bool want) {
#line 153 "src/mir.tr"
    if ((((unsigned long long)(c)) == ((unsigned long long)(0LL)))) {
#line 153 "src/mir.tr"
        return;
    }
#line 154 "src/mir.tr"
    __auto_type _t1903 = (*c);
    if (_t1903.tag == HirExpr_EUnaryOp) {
        __auto_type op = _t1903.data.EUnaryOp.op;
__auto_type inner = _t1903.data.EUnaryOp.expr;
#line 156 "src/mir.tr"
        if ((_tr_str_eqv((op), (_tr_str_lit_len("not", 3LL))) || _tr_str_eqv((op), (_tr_str_lit_len("!", 1LL))))) {
#line 156 "src/mir.tr"
            _ix_cond_facts(b, inner, (!want));
        }
    } else if (_t1903.tag == HirExpr_EBinOp) {
        __auto_type op = _t1903.data.EBinOp.op;
__auto_type l = _t1903.data.EBinOp.left;
__auto_type r = _t1903.data.EBinOp.right;
#line 158 "src/mir.tr"
        if (((_tr_str_eqv((op), (_tr_str_lit_len("and", 3LL))) && want) || (_tr_str_eqv((op), (_tr_str_lit_len("or", 2LL))) && (!want)))) {
#line 159 "src/mir.tr"
            _ix_cond_facts(b, l, want);
#line 160 "src/mir.tr"
            _ix_cond_facts(b, r, want);
#line 161 "src/mir.tr"
            return;
        }
#line 162 "src/mir.tr"
        bool ne = false;
#line 163 "src/mir.tr"
        if ((want && ((_tr_str_eqv((op), (_tr_str_lit_len("!=", 2LL))) || _tr_str_eqv((op), (_tr_str_lit_len("<", 1LL)))) || _tr_str_eqv((op), (_tr_str_lit_len(">", 1LL)))))) {
#line 163 "src/mir.tr"
            ne = true;
        }
#line 164 "src/mir.tr"
        if (((!want) && ((_tr_str_eqv((op), (_tr_str_lit_len("==", 2LL))) || _tr_str_eqv((op), (_tr_str_lit_len("<=", 2LL)))) || _tr_str_eqv((op), (_tr_str_lit_len(">=", 2LL)))))) {
#line 164 "src/mir.tr"
            ne = true;
        }
#line 165 "src/mir.tr"
        if ((!ne)) {
#line 165 "src/mir.tr"
            return;
        }
#line 166 "src/mir.tr"
        TrStr kl = _pl_index_key_b(b, l);
#line 167 "src/mir.tr"
        TrStr kr = _pl_index_key_b(b, r);
#line 168 "src/mir.tr"
        if ((((!_tr_str_eqv((kl), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((kr), (_tr_str_lit_len("", 0LL))))) && (!_tr_str_eqv((kl), (kr))))) {
#line 168 "src/mir.tr"
            ({ TrStr _at_t1904 = (({ TrStr _tr_cl = (_tr_strx_concatv((kl), (_tr_str_lit_len("!", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kr)); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(b->ix_facts, _at_t1904); _tr_str_release(_at_t1904); });
        }
        _tr_str_release(kl);
        _tr_str_release(kr);
    } else if (1) {
        __auto_type _ = _t1903;
        /* pass */
    }
}

__attribute__((hot)) bool _pl_sym_distinct(TrStr a, TrStr b) {
#line 173 "src/mir.tr"
    List_TrStr* pa = _tr_str_splitv((_tr_str_slicev((a), 2LL, (_tr_str_lenv((a)) - 1LL))), (_tr_str_lit_len("#", 1LL)));
#line 174 "src/mir.tr"
    List_TrStr* pb = _tr_str_splitv((_tr_str_slicev((b), 2LL, (_tr_str_lenv((b)) - 1LL))), (_tr_str_lit_len("#", 1LL)));
#line 175 "src/mir.tr"
    TrStr ka = List_TrStr_get(pa, 0LL);
#line 176 "src/mir.tr"
    TrStr kb = List_TrStr_get(pb, 0LL);
#line 177 "src/mir.tr"
    if (_tr_str_eqv((ka), (kb))) {
#line 177 "src/mir.tr"
        List_TrStr_free(pa);
        List_TrStr_free(pb);
        _tr_str_release(ka);
        _tr_str_release(kb);
        return false;
    }
#line 178 "src/mir.tr"
    long long aa = _tr_str_index_ofv((ka), (_tr_str_lit_len("@", 1LL)));
#line 179 "src/mir.tr"
    long long ab = _tr_str_index_ofv((kb), (_tr_str_lit_len("@", 1LL)));
#line 180 "src/mir.tr"
    if ((((aa > 0LL) && (ab > 0LL)) && ({ __auto_type _ord_t1905 = (_tr_str_slicev((ka), 0LL, aa)); __auto_type _wr = (({ TrStr _cmpa_t1906 = (_ord_t1905); TrStr _cmpb_t1907 = (_tr_str_slicev((kb), 0LL, ab)); _Bool _cmpr_t1908 = _tr_str_eqv(_cmpa_t1906, _cmpb_t1907); _tr_str_release(_cmpa_t1906); _tr_str_release(_cmpb_t1907); _cmpr_t1908; })); _wr; }))) {
#line 180 "src/mir.tr"
        List_TrStr_free(pa);
        List_TrStr_free(pb);
        _tr_str_release(ka);
        _tr_str_release(kb);
        return true;
    }
#line 181 "src/mir.tr"
    long long i = 1LL;
#line 182 "src/mir.tr"
    while ((i < pa->len)) {
#line 183 "src/mir.tr"
        if (({ TrStr _cmpa_t1909 = (List_TrStr_get(pa, i)); TrStr _cmpb_t1910 = (kb); _Bool _cmpr_t1911 = _tr_str_eqv(_cmpa_t1909, _cmpb_t1910); _tr_str_release(_cmpa_t1909); _cmpr_t1911; })) {
#line 183 "src/mir.tr"
            List_TrStr_free(pa);
            List_TrStr_free(pb);
            _tr_str_release(ka);
            _tr_str_release(kb);
            return true;
        }
#line 184 "src/mir.tr"
        i = (i + 1LL);
    }
#line 185 "src/mir.tr"
    i = 1LL;
#line 186 "src/mir.tr"
    while ((i < pb->len)) {
#line 187 "src/mir.tr"
        if (({ TrStr _cmpa_t1912 = (List_TrStr_get(pb, i)); TrStr _cmpb_t1913 = (ka); _Bool _cmpr_t1914 = _tr_str_eqv(_cmpa_t1912, _cmpb_t1913); _tr_str_release(_cmpa_t1912); _cmpr_t1914; })) {
#line 187 "src/mir.tr"
            List_TrStr_free(pa);
            List_TrStr_free(pb);
            _tr_str_release(ka);
            _tr_str_release(kb);
            return true;
        }
#line 188 "src/mir.tr"
        i = (i + 1LL);
    }
#line 189 "src/mir.tr"
    List_TrStr_free(pa);
    List_TrStr_free(pb);
    _tr_str_release(ka);
    _tr_str_release(kb);
    return false;
}

__attribute__((hot)) bool _pl_seg_may_alias(TrStr a, TrStr b) {
#line 194 "src/mir.tr"
    if (_tr_str_eqv((a), (b))) {
#line 194 "src/mir.tr"
        return true;
    }
#line 195 "src/mir.tr"
    if ((_tr_str_starts_withv((a), (_tr_str_lit_len("[", 1LL))) && _tr_str_starts_withv((b), (_tr_str_lit_len("[", 1LL))))) {
#line 196 "src/mir.tr"
        if ((_tr_str_starts_withv((a), (_tr_str_lit_len("[$", 2LL))) || _tr_str_starts_withv((b), (_tr_str_lit_len("[$", 2LL))))) {
#line 197 "src/mir.tr"
            if ((_tr_str_starts_withv((a), (_tr_str_lit_len("[$", 2LL))) && _tr_str_starts_withv((b), (_tr_str_lit_len("[$", 2LL))))) {
#line 197 "src/mir.tr"
                return (!_pl_sym_distinct(a, b));
            }
#line 198 "src/mir.tr"
            return true;
        }
#line 199 "src/mir.tr"
        return (_tr_str_eqv((a), (_tr_str_lit_len("[]", 2LL))) || _tr_str_eqv((b), (_tr_str_lit_len("[]", 2LL))));
    }
#line 200 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool _pl_overlap(TrStr a, TrStr b) {
#line 206 "src/mir.tr"
    if ((_tr_str_eqv((a), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((b), (_tr_str_lit_len("", 0LL))))) {
#line 206 "src/mir.tr"
        return true;
    }
#line 207 "src/mir.tr"
    if (_tr_str_eqv((a), (b))) {
#line 207 "src/mir.tr"
        return true;
    }
#line 208 "src/mir.tr"
    List_TrStr* sa = _tr_str_splitv((a), (_tr_str_lit_len(".", 1LL)));
#line 209 "src/mir.tr"
    List_TrStr* sb = _tr_str_splitv((b), (_tr_str_lit_len(".", 1LL)));
#line 210 "src/mir.tr"
    long long n = sa->len;
#line 211 "src/mir.tr"
    if ((sb->len < n)) {
#line 211 "src/mir.tr"
        n = sb->len;
    }
#line 212 "src/mir.tr"
    long long i = 0LL;
#line 213 "src/mir.tr"
    while ((i < n)) {
#line 214 "src/mir.tr"
        if (({ TrStr _at_t1915 = (List_TrStr_get(sa, i)); TrStr _at_t1916 = (List_TrStr_get(sb, i)); __auto_type _wr = ((!_pl_seg_may_alias(_at_t1915, _at_t1916))); _tr_str_release(_at_t1915); _tr_str_release(_at_t1916); _wr; })) {
#line 214 "src/mir.tr"
            List_TrStr_free(sa);
            List_TrStr_free(sb);
            return false;
        }
#line 215 "src/mir.tr"
        i = (i + 1LL);
    }
#line 216 "src/mir.tr"
    List_TrStr_free(sa);
    List_TrStr_free(sb);
    return true;
}

__attribute__((hot)) bool _is_mutating_call_on(HirExpr* val, TrStr source, TrMap* mm, TrStr bpath) {
#line 224 "src/mir.tr"
    if ((((unsigned long long)(val)) == ((unsigned long long)(0LL)))) {
#line 224 "src/mir.tr"
        return false;
    }
#line 225 "src/mir.tr"
    __auto_type _t1917 = (*val);
    if (_t1917.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1917.data.EMethodCall.obj;
__auto_type method = _t1917.data.EMethodCall.method;
#line 227 "src/mir.tr"
        if ((((unsigned long long)(obj)) == ((unsigned long long)(0LL)))) {
#line 227 "src/mir.tr"
            return false;
        }
#line 228 "src/mir.tr"
        __auto_type _t1918 = (*obj);
        if (_t1918.tag == HirExpr_EIdent) {
            __auto_type onm = _t1918.data.EIdent.name;
#line 230 "src/mir.tr"
            if ((!_tr_str_eqv((onm), (source)))) {
#line 230 "src/mir.tr"
                return false;
            }
#line 232 "src/mir.tr"
            if ((((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL))))) {
#line 233 "src/mir.tr"
                return true;
            }
#line 234 "src/mir.tr"
            bool _trret190 = ({ TrStr _dkt_t1919 = (({ TrStr _tr_cl = (_tr_strx_concatv((hir_expr_type(obj)->name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1919))); _tr_str_release(_dkt_t1919); _wr; });
            return _trret190;
        } else if (_t1918.tag == HirExpr_EPropAccess) {
#line 236 "src/mir.tr"
            if (({ TrStr _cmpa_t1920 = (_pl_root(obj)); TrStr _cmpb_t1921 = (source); _Bool _cmpr_t1922 = !_tr_str_eqv(_cmpa_t1920, _cmpb_t1921); _tr_str_release(_cmpa_t1920); _cmpr_t1922; })) {
#line 236 "src/mir.tr"
                return false;
            }
#line 237 "src/mir.tr"
            if (({ TrStr _at_t1923 = (_pl_path(obj)); __auto_type _wr = ((!_pl_overlap(_at_t1923, bpath))); _tr_str_release(_at_t1923); _wr; })) {
#line 237 "src/mir.tr"
                return false;
            }
#line 238 "src/mir.tr"
            TrStr tn = _tr_str_retain(hir_expr_type(obj)->name);
#line 239 "src/mir.tr"
            if (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL))))) {
#line 240 "src/mir.tr"
                bool _trret191 = (((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL))));
                _tr_str_release(tn);
                return _trret191;
            }
#line 241 "src/mir.tr"
            bool _trret192 = ({ TrStr _dkt_t1924 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t1924))); _tr_str_release(_dkt_t1924); _wr; });
            _tr_str_release(tn);
            return _trret192;
        } else if (1) {
            __auto_type _ = _t1918;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t1917;
        return false;
    }
}

__attribute__((hot)) MirStmt* box_mirstmt(MirStmt s) {
#line 260 "src/mir.tr"
    { /* unsafe block */
#line 261 "src/mir.tr"
        MirStmt* p = ((MirStmt*)_tr_c_calloc((size_t)(1LL), sizeof(MirStmt)));
#line 262 "src/mir.tr"
        (*p = s);
#line 263 "src/mir.tr"
        return p;
    }
}

__attribute__((hot)) MirTerm* box_mirterm(MirTerm t) {
#line 266 "src/mir.tr"
    { /* unsafe block */
#line 267 "src/mir.tr"
        MirTerm* p = ((MirTerm*)_tr_c_calloc((size_t)(1LL), sizeof(MirTerm)));
#line 268 "src/mir.tr"
        (*p = t);
#line 269 "src/mir.tr"
        return p;
    }
}

__attribute__((hot)) void _ix_count(MirBuilder* b, TrStr n) {
#line 487 "src/mir.tr"
    if (_tr_dict_contains(b->ix_stable, _tr_strz(n))) {
#line 487 "src/mir.tr"
        ({ __auto_type _ord_t1925 = ((((long long)(uintptr_t)_tr_dict_get(b->ix_stable, _tr_strz(n))) + 1LL)); _tr_dict_set(b->ix_stable, _tr_strz(n), _ord_t1925); });
    } else {
#line 488 "src/mir.tr"
        _tr_dict_set(b->ix_stable, _tr_strz(n), 1LL);
    }
}

__attribute__((hot)) void _ix_scan(MirBuilder* b, HirBlock* hb) {
#line 491 "src/mir.tr"
    long long i = 0LL;
#line 492 "src/mir.tr"
    while ((i < hb->stmts->len)) {
#line 493 "src/mir.tr"
        _ix_scan_stmt(b, ((HirStmt*)List_ptr_get(hb->stmts, i)));
#line 494 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _ix_scan_stmt(MirBuilder* b, HirStmt* sp) {
#line 497 "src/mir.tr"
    if ((((unsigned long long)(sp)) == ((unsigned long long)(0LL)))) {
#line 497 "src/mir.tr"
        return;
    }
#line 498 "src/mir.tr"
    __auto_type _t1926 = (*sp);
    if (_t1926.tag == HirStmt_SLet) {
        __auto_type n = _t1926.data.SLet.name;
        _ix_count(b, n);
    } else if (_t1926.tag == HirStmt_SMultiLet) {
        __auto_type ns = _t1926.data.SMultiLet.names;
#line 501 "src/mir.tr"
        long long k = 0LL;
#line 502 "src/mir.tr"
        while ((k < ns->len)) {
#line 503 "src/mir.tr"
            ({ TrStr _at_t1927 = (List_TrStr_get(ns, k)); _ix_count(b, _at_t1927); _tr_str_release(_at_t1927); });
#line 504 "src/mir.tr"
            ({ TrStr _at_t1928 = (List_TrStr_get(ns, k)); _ix_count(b, _at_t1928); _tr_str_release(_at_t1928); });
#line 505 "src/mir.tr"
            k = (k + 1LL);
        }
    } else if (_t1926.tag == HirStmt_SIf) {
        __auto_type t = _t1926.data.SIf.then_b;
__auto_type e = _t1926.data.SIf.else_b;
#line 507 "src/mir.tr"
        _ix_scan(b, t);
#line 508 "src/mir.tr"
        _ix_scan(b, e);
    } else if (_t1926.tag == HirStmt_SWhile) {
        __auto_type body = _t1926.data.SWhile.body;
        _ix_scan(b, body);
    } else if (_t1926.tag == HirStmt_SFor) {
        __auto_type v = _t1926.data.SFor.var;
__auto_type body = _t1926.data.SFor.body;
#line 511 "src/mir.tr"
        _ix_count(b, v);
#line 512 "src/mir.tr"
        _ix_count(b, v);
#line 513 "src/mir.tr"
        _ix_scan(b, body);
    } else if (_t1926.tag == HirStmt_SForUnpack) {
        __auto_type vs = _t1926.data.SForUnpack.vars;
__auto_type body = _t1926.data.SForUnpack.body;
#line 515 "src/mir.tr"
        long long k2 = 0LL;
#line 516 "src/mir.tr"
        while ((k2 < vs->len)) {
#line 517 "src/mir.tr"
            ({ TrStr _at_t1929 = (List_TrStr_get(vs, k2)); _ix_count(b, _at_t1929); _tr_str_release(_at_t1929); });
#line 518 "src/mir.tr"
            ({ TrStr _at_t1930 = (List_TrStr_get(vs, k2)); _ix_count(b, _at_t1930); _tr_str_release(_at_t1930); });
#line 519 "src/mir.tr"
            k2 = (k2 + 1LL);
        }
#line 520 "src/mir.tr"
        _ix_scan(b, body);
    } else if (_t1926.tag == HirStmt_SMatch) {
        __auto_type arms = _t1926.data.SMatch.arms;
#line 522 "src/mir.tr"
        long long k3 = 0LL;
#line 523 "src/mir.tr"
        while ((k3 < arms->len)) {
#line 524 "src/mir.tr"
            _ix_scan(b, ((HirMatchArm*)List_ptr_get(arms, k3))->body);
#line 525 "src/mir.tr"
            k3 = (k3 + 1LL);
        }
    } else if (_t1926.tag == HirStmt_STry) {
        __auto_type tb = _t1926.data.STry.try_body;
__auto_type cs = _t1926.data.STry.catches;
__auto_type fb = _t1926.data.STry.finally_b;
#line 527 "src/mir.tr"
        _ix_scan(b, tb);
#line 528 "src/mir.tr"
        long long k4 = 0LL;
#line 529 "src/mir.tr"
        while ((k4 < cs->len)) {
#line 530 "src/mir.tr"
            HirCatchClause* cc = (*((HirCatchClause**)List_ptr_get(cs, k4)));
#line 531 "src/mir.tr"
            ({ TrStr _apt_t1931 = _tr_str_retain(cc->err_name); _ix_count(b, _apt_t1931); _tr_str_release(_apt_t1931); });
#line 532 "src/mir.tr"
            ({ TrStr _apt_t1932 = _tr_str_retain(cc->err_name); _ix_count(b, _apt_t1932); _tr_str_release(_apt_t1932); });
#line 533 "src/mir.tr"
            _ix_scan(b, cc->body);
#line 534 "src/mir.tr"
            k4 = (k4 + 1LL);
        }
#line 535 "src/mir.tr"
        _ix_scan(b, fb);
    } else if (_t1926.tag == HirStmt_SWith) {
        __auto_type als = _t1926.data.SWith.aliases;
__auto_type body = _t1926.data.SWith.body;
#line 537 "src/mir.tr"
        long long k5 = 0LL;
#line 538 "src/mir.tr"
        while ((k5 < als->len)) {
#line 539 "src/mir.tr"
            ({ TrStr _at_t1933 = (List_TrStr_get(als, k5)); _ix_count(b, _at_t1933); _tr_str_release(_at_t1933); });
#line 540 "src/mir.tr"
            ({ TrStr _at_t1934 = (List_TrStr_get(als, k5)); _ix_count(b, _at_t1934); _tr_str_release(_at_t1934); });
#line 541 "src/mir.tr"
            k5 = (k5 + 1LL);
        }
#line 542 "src/mir.tr"
        _ix_scan(b, body);
    } else if (_t1926.tag == HirStmt_SUnsafe) {
        __auto_type body = _t1926.data.SUnsafe.body;
        _ix_scan(b, body);
    } else if (_t1926.tag == HirStmt_STaskGroup) {
        __auto_type body = _t1926.data.STaskGroup.body;
        _ix_scan(b, body);
    } else if (_t1926.tag == HirStmt_SGpuBlock) {
        __auto_type body = _t1926.data.SGpuBlock.body;
        _ix_scan(b, body);
    } else if (_t1926.tag == HirStmt_SDefer) {
        __auto_type ds = _t1926.data.SDefer.stmt;
        _ix_scan_stmt(b, ds);
    } else if (_t1926.tag == HirStmt_SChanSelect) {
        __auto_type arms2 = _t1926.data.SChanSelect.cases;
#line 548 "src/mir.tr"
        long long k6 = 0LL;
#line 549 "src/mir.tr"
        while ((k6 < arms2->len)) {
#line 550 "src/mir.tr"
            HirChanSelectArm* sa = (*((HirChanSelectArm**)List_ptr_get(arms2, k6)));
#line 551 "src/mir.tr"
            if ((!_tr_str_eqv((sa->var_name), (_tr_str_lit_len("", 0LL))))) {
#line 552 "src/mir.tr"
                ({ TrStr _apt_t1935 = _tr_str_retain(sa->var_name); _ix_count(b, _apt_t1935); _tr_str_release(_apt_t1935); });
#line 553 "src/mir.tr"
                ({ TrStr _apt_t1936 = _tr_str_retain(sa->var_name); _ix_count(b, _apt_t1936); _tr_str_release(_apt_t1936); });
            }
#line 554 "src/mir.tr"
            _ix_scan(b, sa->body);
#line 555 "src/mir.tr"
            k6 = (k6 + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t1926;
        /* pass */
    }
}

__attribute__((hot)) bool _ix_block_exits(HirBlock* hb) {
#line 560 "src/mir.tr"
    long long i = (hb->stmts->len - 1LL);
#line 561 "src/mir.tr"
    while ((i >= 0LL)) {
#line 562 "src/mir.tr"
        __auto_type _t1937 = (*((HirStmt*)List_ptr_get(hb->stmts, i)));
        if (_t1937.tag == HirStmt_SLineMarker) {
            __auto_type _ = _t1937.data.SLineMarker.n;
            /* pass */
        } else if (_t1937.tag == HirStmt_SReturn) {
            __auto_type _ = _t1937.data.SReturn.val;
            return true;
        } else if (_t1937.tag == HirStmt_SRaise) {
            __auto_type _ = _t1937.data.SRaise.val;
            return true;
        } else if (_t1937.tag == HirStmt_SBreak) {
            __auto_type _ = _t1937.data.SBreak.val;
            return true;
        } else if (_t1937.tag == HirStmt_SContinue) {
            return true;
        } else if (1) {
            __auto_type _ = _t1937;
            return false;
        }
#line 569 "src/mir.tr"
        i = (i - 1LL);
    }
#line 570 "src/mir.tr"
    return false;
}

__attribute__((hot)) void lower_stmts(MirBuilder* b, HirBlock* hb) {
#line 574 "src/mir.tr"
    HirBlock* saved_hb = _tr_obj_retain(b->cur_hb);
#line 575 "src/mir.tr"
    long long saved_facts = b->ix_facts->len;
#line 576 "src/mir.tr"
    HirBlock* _cltmp_t1938 = _tr_obj_retain(hb);
    _tr_obj_release(b->cur_hb, _trdrop_HirBlock);
    b->cur_hb = _cltmp_t1938;
#line 577 "src/mir.tr"
    long long i = 0LL;
#line 578 "src/mir.tr"
    while ((i < hb->stmts->len)) {
#line 579 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 582 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 583 "src/mir.tr"
        HirStmt* sp = ((HirStmt*)List_ptr_get(hb->stmts, i));
#line 584 "src/mir.tr"
        __auto_type _t1939 = (*sp);
        if (_t1939.tag == HirStmt_SLet) {
            __auto_type nm = _t1939.data.SLet.name;
__auto_type slet_m = _t1939.data.SLet.is_mut;
__auto_type slet_ty = _t1939.data.SLet.ty;
__auto_type val = _t1939.data.SLet.val;
#line 586 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(nm, val));
#line 589 "src/mir.tr"
            if ((((((!slet_m) && (!slet_ty->is_borrow)) && (b->loop_continue->len == 0LL)) && _tr_dict_contains(b->ix_stable, _tr_strz(nm))) && (((long long)(uintptr_t)_tr_dict_get(b->ix_stable, _tr_strz(nm))) == 1LL))) {
#line 590 "src/mir.tr"
                TrStr sk = _pl_index_key_b(b, val);
#line 591 "src/mir.tr"
                if (_tr_str_eqv((sk), (_tr_str_lit_len("", 0LL)))) {
#line 591 "src/mir.tr"
                    TrStr _strtmp_t1940 = _tr_strx_concatv((nm), (_tr_str_lit_len("@0", 2LL)));
                    _tr_str_release(sk);
                    sk = _strtmp_t1940;
                }
#line 592 "src/mir.tr"
                _tr_dict_set_str(b->ix_canon, _tr_strz(nm), _tr_str_box(_tr_str_retain(sk)));
                _tr_str_release(sk);
            }
#line 597 "src/mir.tr"
            if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 598 "src/mir.tr"
                __auto_type _t1941 = (*val);
                if (_t1941.tag == HirExpr_EClosure) {
                    __auto_type ccaps = _t1941.data.EClosure.captures;
#line 600 "src/mir.tr"
                    long long cci = 0LL;
#line 601 "src/mir.tr"
                    while ((cci < ccaps->len)) {
#line 602 "src/mir.tr"
                        if ((!((HirParam*)List_ptr_get(ccaps, cci))->by_val)) {
#line 602 "src/mir.tr"
                            ({ TrStr _apt_t1942 = _tr_str_retain(((HirParam*)List_ptr_get(ccaps, cci))->name); MirBuilder_record_borrow(b, nm, _apt_t1942, false); _tr_str_release(_apt_t1942); });
                        }
#line 603 "src/mir.tr"
                        cci = (cci + 1LL);
                    }
                } else if (1) {
                    __auto_type _ = _t1941;
                    /* pass */
                }
            }
#line 608 "src/mir.tr"
            if ((slet_ty->is_borrow && (((unsigned long long)(val)) != ((unsigned long long)(0LL))))) {
#line 609 "src/mir.tr"
                bool _slet_mut = false;
#line 610 "src/mir.tr"
                __auto_type _t1943 = (*sp);
                if (_t1943.tag == HirStmt_SLet) {
                    __auto_type _sm = _t1943.data.SLet.is_mut;
                    _slet_mut = _sm;
                } else if (1) {
                    __auto_type _ = _t1943;
                    /* pass */
                }
#line 613 "src/mir.tr"
                __auto_type _t1944 = (*val);
                if (_t1944.tag == HirExpr_EIdent) {
                    __auto_type src_nm = _t1944.data.EIdent.name;
                    MirBuilder_record_borrow(b, nm, src_nm, (_slet_mut || slet_ty->is_mut_borrow));
                } else if (_t1944.tag == HirExpr_EMethodCall) {
                    __auto_type mobj = _t1944.data.EMethodCall.obj;
__auto_type mmethod = _t1944.data.EMethodCall.method;
#line 620 "src/mir.tr"
                    if ((_tr_str_eqv((mmethod), (_tr_str_lit_len("get", 3LL))) || _tr_str_eqv((mmethod), (_tr_str_lit_len("get_or", 6LL))))) {
#line 621 "src/mir.tr"
                        __auto_type _t1945 = (*mobj);
                        if (_t1945.tag == HirExpr_EIdent) {
                            __auto_type cnm = _t1945.data.EIdent.name;
                            MirBuilder_record_coll_borrow(b, nm, cnm, (_slet_mut || slet_ty->is_mut_borrow));
                        } else if (1) {
                            __auto_type _ = _t1945;
                            /* pass */
                        }
                    }
                } else if (_t1944.tag == HirExpr_EPropAccess) {
#line 626 "src/mir.tr"
                    TrStr pb_root = _pl_root(val);
#line 627 "src/mir.tr"
                    if ((!_tr_str_eqv((pb_root), (_tr_str_lit_len("", 0LL))))) {
#line 627 "src/mir.tr"
                        ({ TrStr _ord_t1946 = (_pl_path_b(b, val)); __auto_type _ord_t1947 = ((_slet_mut || slet_ty->is_mut_borrow)); MirBuilder_record_path_borrow(b, nm, pb_root, _ord_t1946, _ord_t1947); _tr_str_release(_ord_t1946); });
                    }
                    _tr_str_release(pb_root);
                } else if (_t1944.tag == HirExpr_EIndex) {
                    __auto_type iobj = _t1944.data.EIndex.obj;
#line 630 "src/mir.tr"
                    __auto_type _t1948 = (*iobj);
                    if (_t1948.tag == HirExpr_EIdent) {
                        __auto_type cnm2 = _t1948.data.EIdent.name;
#line 632 "src/mir.tr"
                        MirBuilder_record_coll_borrow(b, nm, cnm2, (_slet_mut || slet_ty->is_mut_borrow));
#line 633 "src/mir.tr"
                        __auto_type _asg_t1949 = _pl_path_b(b, val);
                        ((BorrowEdge*)List_ptr_get(b->borrows, (b->borrows->len - 1LL)))->chk_path = _tr_str_retain(_asg_t1949);
                        _tr_str_release(_asg_t1949);
                    } else if (_t1948.tag == HirExpr_EPropAccess) {
#line 638 "src/mir.tr"
                        TrStr ib_root = _pl_root(iobj);
#line 639 "src/mir.tr"
                        if ((!_tr_str_eqv((ib_root), (_tr_str_lit_len("", 0LL))))) {
#line 640 "src/mir.tr"
                            ({ TrStr _ord_t1950 = (_pl_path_b(b, val)); __auto_type _ord_t1951 = ((_slet_mut || slet_ty->is_mut_borrow)); MirBuilder_record_path_borrow(b, nm, ib_root, _ord_t1950, _ord_t1951); _tr_str_release(_ord_t1950); });
#line 641 "src/mir.tr"
                            ((BorrowEdge*)List_ptr_get(b->borrows, (b->borrows->len - 1LL)))->check_only = true;
                        }
                        _tr_str_release(ib_root);
                    } else if (1) {
                        __auto_type _ = _t1948;
                        /* pass */
                    }
                } else if (1) {
                    __auto_type _ = _t1944;
                    /* pass */
                }
            }
        } else if (_t1939.tag == HirStmt_SAssign) {
            __auto_type tgt = _t1939.data.SAssign.target;
__auto_type val = _t1939.data.SAssign.val;
#line 647 "src/mir.tr"
            __auto_type _t1952 = (*tgt);
            if (_t1952.tag == HirExpr_EIdent) {
                __auto_type tn = _t1952.data.EIdent.name;
                MirBuilder_push_stmt(b, MirStmt_ctor_MAssign(tn, val));
            } else if (1) {
                __auto_type _ = _t1952;
#line 650 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(val));
#line 651 "src/mir.tr"
                TrStr pw_root = _pl_root(tgt);
#line 652 "src/mir.tr"
                if ((!_tr_str_eqv((pw_root), (_tr_str_lit_len("", 0LL))))) {
#line 652 "src/mir.tr"
                    ({ TrStr _at_t1953 = (_pl_path_b(b, tgt)); MirBuilder_record_pwrite(b, pw_root, _at_t1953); _tr_str_release(_at_t1953); });
                }
#line 654 "src/mir.tr"
                if (((!_tr_str_eqv((pw_root), (_tr_str_lit_len("", 0LL)))) && hir_expr_type(tgt)->is_borrow)) {
#line 655 "src/mir.tr"
                    TrStr fr_src = _pl_root(val);
#line 656 "src/mir.tr"
                    if (((!_tr_str_eqv((fr_src), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fr_src), (pw_root))))) {
#line 657 "src/mir.tr"
                        __auto_type _t1954 = (*val);
                        if (_t1954.tag == HirExpr_EIdent) {
                            MirBuilder_record_borrow(b, pw_root, fr_src, false);
                        } else if (1) {
                            __auto_type _ = _t1954;
                            ({ TrStr _at_t1955 = (_pl_path_b(b, val)); MirBuilder_record_path_borrow(b, pw_root, fr_src, _at_t1955, false); _tr_str_release(_at_t1955); });
                        }
                    }
                    _tr_str_release(fr_src);
                }
                _tr_str_release(pw_root);
            }
        } else if (_t1939.tag == HirStmt_SExpr) {
            __auto_type e = _t1939.data.SExpr.expr;
#line 661 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(e));
#line 663 "src/mir.tr"
            __auto_type _t1956 = (*e);
            if (_t1956.tag == HirExpr_EMethodCall) {
                __auto_type hobj = _t1956.data.EMethodCall.obj;
__auto_type hm = _t1956.data.EMethodCall.method;
__auto_type hargs = _t1956.data.EMethodCall.args;
#line 665 "src/mir.tr"
                if (((_tr_str_eqv((hm), (_tr_str_lit_len("append", 6LL))) || _tr_str_eqv((hm), (_tr_str_lit_len("push", 4LL)))) || _tr_str_eqv((hm), (_tr_str_lit_len("insert", 6LL))))) {
#line 666 "src/mir.tr"
                    __auto_type _t1957 = (*hobj);
                    if (_t1957.tag == HirExpr_EIdent) {
                        __auto_type hname = _t1957.data.EIdent.name;
__auto_type hty = _t1957.data.EIdent.ty;
#line 668 "src/mir.tr"
                        if (((hty->args->len > 0LL) && (*((AstType**)List_ptr_get(hty->args, 0LL)))->is_borrow)) {
#line 669 "src/mir.tr"
                            long long hai = 0LL;
#line 670 "src/mir.tr"
                            while ((hai < hargs->len)) {
#line 671 "src/mir.tr"
                                __auto_type _t1958 = (*((HirExpr*)List_ptr_get(hargs, hai)));
                                if (_t1958.tag == HirExpr_EIdent) {
                                    __auto_type hsrc = _t1958.data.EIdent.name;
                                    MirBuilder_record_borrow(b, hname, hsrc, false);
                                } else if (1) {
                                    __auto_type _ = _t1958;
                                    /* pass */
                                }
#line 674 "src/mir.tr"
                                hai = (hai + 1LL);
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t1957;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t1956;
                /* pass */
            }
        } else if (_t1939.tag == HirStmt_SReturn) {
            __auto_type v = _t1939.data.SReturn.val;
#line 678 "src/mir.tr"
            if (((b->defers->len > 0LL) && (b->in_defer == 0LL))) {
#line 681 "src/mir.tr"
                if ((((unsigned long long)(v)) != ((unsigned long long)(0LL)))) {
#line 681 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(v));
                }
#line 682 "src/mir.tr"
                lower_defers(b);
#line 683 "src/mir.tr"
                if (MirBuilder_terminated(b)) {
#line 683 "src/mir.tr"
                    b->cur = MirBuilder_new_block(b);
                }
            }
#line 684 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TReturn(v));
        } else if (_t1939.tag == HirStmt_SIf) {
            __auto_type cond = _t1939.data.SIf.cond;
__auto_type then_b = _t1939.data.SIf.then_b;
__auto_type else_b = _t1939.data.SIf.else_b;
#line 686 "src/mir.tr"
            long long tb = MirBuilder_new_block(b);
#line 687 "src/mir.tr"
            long long eb = MirBuilder_new_block(b);
#line 688 "src/mir.tr"
            long long jb = MirBuilder_new_block(b);
#line 692 "src/mir.tr"
            if ((b->in_unsafe == 0LL)) {
#line 693 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(then_b));
#line 694 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(else_b));
            }
#line 695 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, tb, eb));
#line 696 "src/mir.tr"
            long long if_facts = b->ix_facts->len;
#line 697 "src/mir.tr"
            b->cur = tb;
#line 698 "src/mir.tr"
            _ix_cond_facts(b, cond, true);
#line 699 "src/mir.tr"
            lower_stmts(b, then_b);
#line 700 "src/mir.tr"
            while ((b->ix_facts->len > if_facts)) {
#line 700 "src/mir.tr"
                List_TrStr_pop(b->ix_facts);
            }
#line 701 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 701 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 702 "src/mir.tr"
            b->cur = eb;
#line 703 "src/mir.tr"
            _ix_cond_facts(b, cond, false);
#line 704 "src/mir.tr"
            lower_stmts(b, else_b);
#line 705 "src/mir.tr"
            while ((b->ix_facts->len > if_facts)) {
#line 705 "src/mir.tr"
                List_TrStr_pop(b->ix_facts);
            }
#line 706 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 706 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 707 "src/mir.tr"
            b->cur = jb;
#line 709 "src/mir.tr"
            if (((else_b->stmts->len == 0LL) && _ix_block_exits(then_b))) {
#line 709 "src/mir.tr"
                _ix_cond_facts(b, cond, false);
            }
        } else if (_t1939.tag == HirStmt_SWhile) {
            __auto_type cond = _t1939.data.SWhile.cond;
__auto_type body = _t1939.data.SWhile.body;
#line 711 "src/mir.tr"
            long long hdr = MirBuilder_new_block(b);
#line 712 "src/mir.tr"
            long long body_b = MirBuilder_new_block(b);
#line 713 "src/mir.tr"
            long long exit_b = MirBuilder_new_block(b);
#line 714 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(hdr));
#line 715 "src/mir.tr"
            b->cur = hdr;
#line 716 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, body_b, exit_b));
#line 717 "src/mir.tr"
            b->cur = body_b;
#line 718 "src/mir.tr"
            List_i64_append(b->loop_continue, hdr);
#line 719 "src/mir.tr"
            List_i64_append(b->loop_break, exit_b);
#line 720 "src/mir.tr"
            lower_stmts(b, body);
#line 721 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 722 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 723 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 723 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(hdr));
            }
#line 724 "src/mir.tr"
            b->cur = exit_b;
        } else if (_t1939.tag == HirStmt_SFor) {
            __auto_type fiter = _t1939.data.SFor.iter;
__auto_type fbody = _t1939.data.SFor.body;
#line 731 "src/mir.tr"
            long long for_hdr = MirBuilder_new_block(b);
#line 732 "src/mir.tr"
            long long for_body = MirBuilder_new_block(b);
#line 733 "src/mir.tr"
            long long for_exit = MirBuilder_new_block(b);
#line 734 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(for_hdr));
#line 735 "src/mir.tr"
            b->cur = for_hdr;
#line 736 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(fiter, for_body, for_exit));
#line 737 "src/mir.tr"
            b->cur = for_body;
#line 738 "src/mir.tr"
            List_i64_append(b->loop_continue, for_hdr);
#line 739 "src/mir.tr"
            List_i64_append(b->loop_break, for_exit);
#line 740 "src/mir.tr"
            lower_stmts(b, fbody);
#line 741 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 742 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 743 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 743 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(for_hdr));
            }
#line 744 "src/mir.tr"
            b->cur = for_exit;
        } else if (_t1939.tag == HirStmt_SForUnpack) {
            __auto_type fuiter = _t1939.data.SForUnpack.iter;
__auto_type fubody = _t1939.data.SForUnpack.body;
#line 746 "src/mir.tr"
            long long fu_hdr = MirBuilder_new_block(b);
#line 747 "src/mir.tr"
            long long fu_body = MirBuilder_new_block(b);
#line 748 "src/mir.tr"
            long long fu_exit = MirBuilder_new_block(b);
#line 749 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(fu_hdr));
#line 750 "src/mir.tr"
            b->cur = fu_hdr;
#line 751 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(fuiter, fu_body, fu_exit));
#line 752 "src/mir.tr"
            b->cur = fu_body;
#line 753 "src/mir.tr"
            List_i64_append(b->loop_continue, fu_hdr);
#line 754 "src/mir.tr"
            List_i64_append(b->loop_break, fu_exit);
#line 755 "src/mir.tr"
            lower_stmts(b, fubody);
#line 756 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 757 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 758 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 758 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fu_hdr));
            }
#line 759 "src/mir.tr"
            b->cur = fu_exit;
        } else if (_t1939.tag == HirStmt_STry) {
            __auto_type try_body = _t1939.data.STry.try_body;
__auto_type catches = _t1939.data.STry.catches;
__auto_type finally_b = _t1939.data.STry.finally_b;
#line 767 "src/mir.tr"
            long long try_b = MirBuilder_new_block(b);
#line 768 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 768 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_b));
            }
#line 769 "src/mir.tr"
            b->cur = try_b;
#line 770 "src/mir.tr"
            List_ptr_append(b->if_bodies, _tr_obj_retain(try_body));
#line 771 "src/mir.tr"
            lower_stmts(b, try_body);
#line 772 "src/mir.tr"
            long long tci = 0LL;
#line 773 "src/mir.tr"
            while ((tci < catches->len)) {
#line 774 "src/mir.tr"
                HirCatchClause* tcc = (*((HirCatchClause**)List_ptr_get(catches, tci)));
#line 775 "src/mir.tr"
                long long catch_b = MirBuilder_new_block(b);
#line 776 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 776 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(catch_b));
                }
#line 777 "src/mir.tr"
                b->cur = catch_b;
#line 778 "src/mir.tr"
                List_ptr_append(b->if_bodies, _tr_obj_retain(tcc->body));
#line 779 "src/mir.tr"
                lower_stmts(b, tcc->body);
#line 780 "src/mir.tr"
                tci = (tci + 1LL);
            }
#line 781 "src/mir.tr"
            long long fin_b = MirBuilder_new_block(b);
#line 782 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 782 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fin_b));
            }
#line 783 "src/mir.tr"
            b->cur = fin_b;
#line 784 "src/mir.tr"
            List_ptr_append(b->if_bodies, _tr_obj_retain(finally_b));
#line 785 "src/mir.tr"
            lower_stmts(b, finally_b);
#line 786 "src/mir.tr"
            long long try_after = MirBuilder_new_block(b);
#line 787 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 787 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_after));
            }
#line 788 "src/mir.tr"
            b->cur = try_after;
        } else if (_t1939.tag == HirStmt_SMatch) {
            __auto_type msubj = _t1939.data.SMatch.expr;
__auto_type marms = _t1939.data.SMatch.arms;
#line 795 "src/mir.tr"
            long long m_exit = MirBuilder_new_block(b);
#line 796 "src/mir.tr"
            long long mai = 0LL;
#line 797 "src/mir.tr"
            while ((mai < marms->len)) {
#line 798 "src/mir.tr"
                HirMatchArm* marm = ((HirMatchArm*)List_ptr_get(marms, mai));
#line 799 "src/mir.tr"
                long long arm_body = MirBuilder_new_block(b);
#line 800 "src/mir.tr"
                long long arm_next = MirBuilder_new_block(b);
#line 801 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TBranch(msubj, arm_body, arm_next));
#line 802 "src/mir.tr"
                b->cur = arm_body;
#line 803 "src/mir.tr"
                if ((((unsigned long long)(marm->guard)) != ((unsigned long long)(0LL)))) {
#line 804 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(marm->guard));
                }
#line 805 "src/mir.tr"
                if ((b->in_unsafe == 0LL)) {
#line 805 "src/mir.tr"
                    List_ptr_append(b->if_bodies, _tr_obj_retain(marm->body));
                }
#line 806 "src/mir.tr"
                b->ix_off = (b->ix_off + 1LL);
#line 807 "src/mir.tr"
                lower_stmts(b, marm->body);
#line 808 "src/mir.tr"
                b->ix_off = (b->ix_off - 1LL);
#line 809 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 809 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(m_exit));
                }
#line 810 "src/mir.tr"
                b->cur = arm_next;
#line 811 "src/mir.tr"
                mai = (mai + 1LL);
            }
#line 812 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 812 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(m_exit));
            }
#line 813 "src/mir.tr"
            b->cur = m_exit;
        } else if (_t1939.tag == HirStmt_SAssert) {
            __auto_type acond = _t1939.data.SAssert.cond;
__auto_type amsg = _t1939.data.SAssert.msg;
#line 815 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(acond));
#line 816 "src/mir.tr"
            if ((((unsigned long long)(amsg)) != ((unsigned long long)(0LL)))) {
#line 817 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(amsg));
            }
        } else if (_t1939.tag == HirStmt_SUnsafe) {
            __auto_type ubody = _t1939.data.SUnsafe.body;
#line 837 "src/mir.tr"
            b->in_unsafe = (b->in_unsafe + 1LL);
#line 838 "src/mir.tr"
            lower_stmts(b, ubody);
#line 839 "src/mir.tr"
            b->in_unsafe = (b->in_unsafe - 1LL);
        } else if (_t1939.tag == HirStmt_SRaise) {
            __auto_type rval = _t1939.data.SRaise.val;
#line 844 "src/mir.tr"
            if ((((unsigned long long)(rval)) != ((unsigned long long)(0LL)))) {
#line 845 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(rval));
            }
        } else if (_t1939.tag == HirStmt_SWith) {
            __auto_type witems = _t1939.data.SWith.items;
__auto_type wbody = _t1939.data.SWith.body;
#line 850 "src/mir.tr"
            long long wi = 0LL;
#line 851 "src/mir.tr"
            while ((wi < witems->len)) {
#line 852 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(((HirExpr*)List_ptr_get(witems, wi))));
#line 853 "src/mir.tr"
                wi = (wi + 1LL);
            }
#line 854 "src/mir.tr"
            lower_stmts(b, wbody);
        } else if (_t1939.tag == HirStmt_SMultiLet) {
            __auto_type mlval = _t1939.data.SMultiLet.val;
#line 859 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(mlval));
        } else if (_t1939.tag == HirStmt_SLineMarker) {
            __auto_type _ = _t1939.data.SLineMarker.n;
#line 861 "src/mir.tr"
            /* pass */
        } else if (_t1939.tag == HirStmt_SAutoDrop) {
#line 863 "src/mir.tr"
            /* pass */
        } else if (_t1939.tag == HirStmt_SBreak) {
            __auto_type _ = _t1939.data.SBreak.val;
#line 871 "src/mir.tr"
            if ((b->loop_break->len > 0LL)) {
#line 872 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->loop_break, (b->loop_break->len - 1LL))));
            } else {
#line 874 "src/mir.tr"
                b->complete = false;
            }
        } else if (_t1939.tag == HirStmt_SContinue) {
#line 878 "src/mir.tr"
            if ((b->loop_continue->len > 0LL)) {
#line 879 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->loop_continue, (b->loop_continue->len - 1LL))));
            } else {
#line 881 "src/mir.tr"
                b->complete = false;
            }
        } else if (_t1939.tag == HirStmt_SPass) {
#line 888 "src/mir.tr"
            b->complete = false;
        } else if (_t1939.tag == HirStmt_SDefer) {
            __auto_type dstmt = _t1939.data.SDefer.stmt;
#line 893 "src/mir.tr"
            b->complete = false;
#line 894 "src/mir.tr"
            List_ptr_append(b->defers, dstmt);
        } else if (_t1939.tag == HirStmt_SSpawn) {
            __auto_type sexpr = _t1939.data.SSpawn.expr;
#line 897 "src/mir.tr"
            b->complete = false;
#line 898 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sexpr));
        } else if (_t1939.tag == HirStmt_STaskGroup) {
            __auto_type tgbody = _t1939.data.STaskGroup.body;
#line 901 "src/mir.tr"
            b->complete = false;
#line 902 "src/mir.tr"
            lower_stmts(b, tgbody);
        } else if (_t1939.tag == HirStmt_SGpuBlock) {
            __auto_type gbody = _t1939.data.SGpuBlock.body;
#line 904 "src/mir.tr"
            b->complete = false;
#line 905 "src/mir.tr"
            lower_stmts(b, gbody);
        } else if (_t1939.tag == HirStmt_SFree) {
            __auto_type fname = _t1939.data.SFree.name;
#line 908 "src/mir.tr"
            b->complete = false;
#line 909 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MAssign(fname, ((HirExpr*)(0LL))));
        } else if (_t1939.tag == HirStmt_SChanSelect) {
            __auto_type sarms = _t1939.data.SChanSelect.cases;
#line 913 "src/mir.tr"
            b->complete = false;
#line 914 "src/mir.tr"
            long long sel_exit = MirBuilder_new_block(b);
#line 915 "src/mir.tr"
            long long sel_entry = b->cur;
#line 916 "src/mir.tr"
            long long sai = 0LL;
#line 917 "src/mir.tr"
            while ((sai < sarms->len)) {
#line 918 "src/mir.tr"
                HirChanSelectArm* sarm = (*((HirChanSelectArm**)List_ptr_get(sarms, sai)));
#line 919 "src/mir.tr"
                long long sel_arm = MirBuilder_new_block(b);
#line 920 "src/mir.tr"
                b->cur = sel_entry;
#line 921 "src/mir.tr"
                if (((sai + 1LL) < sarms->len)) {
#line 922 "src/mir.tr"
                    long long sel_next = MirBuilder_new_block(b);
#line 923 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TBranch(sarm->chan_expr, sel_arm, sel_next));
#line 924 "src/mir.tr"
                    sel_entry = sel_next;
                } else {
#line 926 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_arm));
                }
#line 927 "src/mir.tr"
                b->cur = sel_arm;
#line 928 "src/mir.tr"
                if ((((unsigned long long)(sarm->chan_expr)) != ((unsigned long long)(0LL)))) {
#line 928 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->chan_expr));
                }
#line 929 "src/mir.tr"
                if ((((unsigned long long)(sarm->val_expr)) != ((unsigned long long)(0LL)))) {
#line 929 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->val_expr));
                }
#line 930 "src/mir.tr"
                if ((((unsigned long long)(sarm->timeout_ms)) != ((unsigned long long)(0LL)))) {
#line 930 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->timeout_ms));
                }
#line 931 "src/mir.tr"
                lower_stmts(b, sarm->body);
#line 932 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 932 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_exit));
                }
#line 933 "src/mir.tr"
                sai = (sai + 1LL);
            }
#line 934 "src/mir.tr"
            if ((sarms->len == 0LL)) {
#line 935 "src/mir.tr"
                b->cur = sel_entry;
#line 936 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_exit));
            }
#line 937 "src/mir.tr"
            b->cur = sel_exit;
        } else if (_t1939.tag == HirStmt_SAsm) {
#line 942 "src/mir.tr"
            b->complete = false;
#line 943 "src/mir.tr"
            if ((b->in_unsafe == 0LL)) {
#line 943 "src/mir.tr"
                MirBuilder_mark_unchecked(b, _tr_str_lit_len("asm", 3LL));
            }
        } else if (1) {
            __auto_type _ = _t1939;
#line 949 "src/mir.tr"
            b->complete = false;
#line 950 "src/mir.tr"
            MirBuilder_mark_unchecked(b, _tr_str_lit_len("statement", 9LL));
        }
#line 951 "src/mir.tr"
        i = (i + 1LL);
    }
#line 952 "src/mir.tr"
    while ((b->ix_facts->len > saved_facts)) {
#line 952 "src/mir.tr"
        List_TrStr_pop(b->ix_facts);
    }
#line 953 "src/mir.tr"
    HirBlock* _cltmp_t1959 = _tr_obj_retain(saved_hb);
    _tr_obj_release(b->cur_hb, _trdrop_HirBlock);
    b->cur_hb = _cltmp_t1959;
    _tr_obj_release(saved_hb, _trdrop_HirBlock);
}

__attribute__((hot)) void lower_defers(MirBuilder* b) {
#line 957 "src/mir.tr"
    if (((b->defers->len == 0LL) || (b->in_defer > 0LL))) {
#line 957 "src/mir.tr"
        return;
    }
#line 958 "src/mir.tr"
    b->in_defer = (b->in_defer + 1LL);
#line 959 "src/mir.tr"
    long long di = (b->defers->len - 1LL);
#line 960 "src/mir.tr"
    while ((di >= 0LL)) {
#line 961 "src/mir.tr"
        HirBlock* dhb = HirBlock_init();
#line 962 "src/mir.tr"
        ({ __auto_type _ord_t1960 = (((HirStmt*)List_ptr_get(b->defers, di))); List_ptr_append(dhb->stmts, _ord_t1960); });
#line 963 "src/mir.tr"
        lower_stmts(b, dhb);
#line 964 "src/mir.tr"
        di = (di - 1LL);
        _tr_obj_release(dhb, _trdrop_HirBlock);
    }
#line 965 "src/mir.tr"
    b->in_defer = (b->in_defer - 1LL);
}

__attribute__((hot)) MirFunction* lower_function(HirFunction* hf) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 968 "src/mir.tr"
    MirFunction* mf = ((MirFunction*)_tr_obj_alloc(sizeof(MirFunction)));
#line 969 "src/mir.tr"
    TrStr _sfo_t1961 = mf->name;
    mf->name = _tr_str_retain(hf->name);
    _tr_str_release(_sfo_t1961);
#line 970 "src/mir.tr"
    { void* _cfn_t1963 = (void*)((void*)List_TrStr_new()); void* _cfo_t1963 = (void*)(mf->params); mf->params = (List_TrStr*)_cfn_t1963; _tr_ar_coll(_cfo_t1963, ({ static const _TrDropDesc _tdd_t1962 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t1962; })); }
#line 971 "src/mir.tr"
    long long pi = 0LL;
#line 972 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 973 "src/mir.tr"
        ({ __auto_type _ord_t1964 = (((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(mf->params, _ord_t1964); });
#line 974 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 975 "src/mir.tr"
    MirBuilder* b = MirBuilder_init();
#line 976 "src/mir.tr"
    b->cur = MirBuilder_new_block(b);
#line 977 "src/mir.tr"
    if (hf->is_unsafe) {
#line 977 "src/mir.tr"
        b->in_unsafe = 1LL;
    }
#line 978 "src/mir.tr"
    long long ixp = 0LL;
#line 979 "src/mir.tr"
    while ((ixp < hf->params->len)) {
#line 980 "src/mir.tr"
        ({ TrStr _apt_t1965 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, ixp))->name); _ix_count(b, _apt_t1965); _tr_str_release(_apt_t1965); });
#line 981 "src/mir.tr"
        ixp = (ixp + 1LL);
    }
#line 982 "src/mir.tr"
    _ix_scan(b, hf->body);
#line 983 "src/mir.tr"
    ixp = 0LL;
#line 984 "src/mir.tr"
    while ((ixp < hf->params->len)) {
#line 985 "src/mir.tr"
        HirParam* ixpp = ((HirParam*)List_ptr_get(hf->params, ixp));
#line 986 "src/mir.tr"
        if (((!ixpp->ty->is_borrow) && (((long long)(uintptr_t)_tr_dict_get(b->ix_stable, _tr_strz(ixpp->name))) == 1LL))) {
#line 986 "src/mir.tr"
            ({ TrStr _dvt_t1966 = (_tr_strx_concatv((ixpp->name), (_tr_str_lit_len("@0", 2LL)))); _tr_dict_set_str(b->ix_canon, _tr_strz(ixpp->name), _tr_str_box(_tr_str_retain(_dvt_t1966))); _tr_str_release(_dvt_t1966); });
        }
#line 987 "src/mir.tr"
        ixp = (ixp + 1LL);
    }
#line 988 "src/mir.tr"
    lower_stmts(b, hf->body);
#line 989 "src/mir.tr"
    if ((!MirBuilder_terminated(b))) {
#line 990 "src/mir.tr"
        lower_defers(b);
#line 991 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 991 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 992 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_make_TReturnVoid());
    }
#line 999 "src/mir.tr"
    long long rbi = 0LL;
#line 1000 "src/mir.tr"
    while ((rbi < b->blocks->len)) {
#line 1001 "src/mir.tr"
        MirBlock* rblk = ((MirBlock*)List_ptr_get(b->blocks, rbi));
#line 1002 "src/mir.tr"
        long long rsi = 0LL;
#line 1003 "src/mir.tr"
        while ((rsi < rblk->stmts->len)) {
#line 1004 "src/mir.tr"
            __auto_type _t1967 = (*((MirStmt*)List_ptr_get(rblk->stmts, rsi)));
            if (_t1967.tag == MirStmt_MDeclare) {
                __auto_type rv = _t1967.data.MDeclare.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (_t1967.tag == MirStmt_MAssign) {
                __auto_type rv = _t1967.data.MAssign.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (_t1967.tag == MirStmt_MEval) {
                __auto_type rv = _t1967.data.MEval.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            }
#line 1008 "src/mir.tr"
            rsi = (rsi + 1LL);
        }
#line 1009 "src/mir.tr"
        __auto_type _t1968 = (*rblk->term);
        if (_t1968.tag == MirTerm_TBranch) {
            __auto_type rc = _t1968.data.TBranch.cond;
            collect_raw_borrows(rc, b->unsafe_pinned);
        } else if (_t1968.tag == MirTerm_TReturn) {
            __auto_type rv = _t1968.data.TReturn.value;
            collect_raw_borrows(rv, b->unsafe_pinned);
        } else if (1) {
            __auto_type _ = _t1968;
            /* pass */
        }
#line 1013 "src/mir.tr"
        rbi = (rbi + 1LL);
    }
#line 1014 "src/mir.tr"
    { void* _cfn_t1971 = (void*)(((List_ptr*)_tr_coll_retain(b->blocks))); void* _cfo_t1971 = (void*)(mf->blocks); mf->blocks = (List_ptr*)_cfn_t1971; _tr_ar_coll(_cfo_t1971, ({ static const _TrDropDesc _tdd_t1969 = {_TR_DK_OBJ, 0, _trdrop_MirBlock}; static const _TrDropDesc _tdd_t1970 = {_TR_DK_LIST_PTR, &_tdd_t1969, 0}; &_tdd_t1970; })); }
#line 1015 "src/mir.tr"
    mf->complete = b->complete;
#line 1016 "src/mir.tr"
    TrStr _sfo_t1972 = mf->unchecked;
    mf->unchecked = _tr_str_retain(b->unchecked);
    _tr_str_release(_sfo_t1972);
#line 1017 "src/mir.tr"
    { void* _cfn_t1975 = (void*)(((List_ptr*)_tr_coll_retain(b->if_bodies))); void* _cfo_t1975 = (void*)(mf->if_bodies); mf->if_bodies = (List_ptr*)_cfn_t1975; _tr_ar_coll(_cfo_t1975, ({ static const _TrDropDesc _tdd_t1973 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t1974 = {_TR_DK_LIST_PTR, &_tdd_t1973, 0}; &_tdd_t1974; })); }
#line 1018 "src/mir.tr"
    LiveSet* _cltmp_t1976 = _tr_obj_retain(b->unsafe_pinned);
    _tr_obj_release(mf->unsafe_pinned, _trdrop_LiveSet);
    mf->unsafe_pinned = _cltmp_t1976;
#line 1019 "src/mir.tr"
    { void* _cfn_t1979 = (void*)(((List_ptr*)_tr_coll_retain(b->borrows))); void* _cfo_t1979 = (void*)(mf->borrows); mf->borrows = (List_ptr*)_cfn_t1979; _tr_ar_coll(_cfo_t1979, ({ static const _TrDropDesc _tdd_t1977 = {_TR_DK_OBJ, 0, _trdrop_BorrowEdge}; static const _TrDropDesc _tdd_t1978 = {_TR_DK_LIST_PTR, &_tdd_t1977, 0}; &_tdd_t1978; })); }
#line 1020 "src/mir.tr"
    { void* _cfn_t1982 = (void*)(((List_ptr*)_tr_coll_retain(b->pwrites))); void* _cfo_t1982 = (void*)(mf->pwrites); mf->pwrites = (List_ptr*)_cfn_t1982; _tr_ar_coll(_cfo_t1982, ({ static const _TrDropDesc _tdd_t1980 = {_TR_DK_OBJ, 0, _trdrop_PWrite}; static const _TrDropDesc _tdd_t1981 = {_TR_DK_LIST_PTR, &_tdd_t1980, 0}; &_tdd_t1981; })); }
#line 1024 "src/mir.tr"
    long long hbi = 0LL;
#line 1025 "src/mir.tr"
    if ((((unsigned long long)(hf->borrow_borrowers)) == ((unsigned long long)(0LL)))) {
#line 1025 "src/mir.tr"
        _tr_obj_release(b, _trdrop_MirBuilder);
        return mf;
    }
#line 1026 "src/mir.tr"
    if ((((unsigned long long)(hf->borrow_sources)) == ((unsigned long long)(0LL)))) {
#line 1026 "src/mir.tr"
        _tr_obj_release(b, _trdrop_MirBuilder);
        return mf;
    }
#line 1027 "src/mir.tr"
    while (((hbi < hf->borrow_borrowers->len) && (hbi < hf->borrow_sources->len))) {
#line 1028 "src/mir.tr"
        bool he_dup = false;
#line 1029 "src/mir.tr"
        long long hdi = 0LL;
#line 1030 "src/mir.tr"
        while ((hdi < mf->borrows->len)) {
#line 1031 "src/mir.tr"
            if ((({ __auto_type _ord_t1983 = (((BorrowEdge*)List_ptr_get(mf->borrows, hdi))->borrower); __auto_type _wr = (({ TrStr _cmpa_t1984 = (_ord_t1983); TrStr _cmpb_t1985 = (List_TrStr_get(hf->borrow_borrowers, hbi)); _Bool _cmpr_t1986 = _tr_str_eqv(_cmpa_t1984, _cmpb_t1985); _tr_str_release(_cmpb_t1985); _cmpr_t1986; })); _wr; }) && ({ __auto_type _ord_t1987 = (((BorrowEdge*)List_ptr_get(mf->borrows, hdi))->source); __auto_type _wr = (({ TrStr _cmpa_t1988 = (_ord_t1987); TrStr _cmpb_t1989 = (List_TrStr_get(hf->borrow_sources, hbi)); _Bool _cmpr_t1990 = _tr_str_eqv(_cmpa_t1988, _cmpb_t1989); _tr_str_release(_cmpb_t1989); _cmpr_t1990; })); _wr; }))) {
#line 1031 "src/mir.tr"
                he_dup = true;
            }
#line 1032 "src/mir.tr"
            hdi = (hdi + 1LL);
        }
#line 1033 "src/mir.tr"
        if (he_dup) {
#line 1034 "src/mir.tr"
            hbi = (hbi + 1LL);
#line 1035 "src/mir.tr"
            continue;
        }
#line 1036 "src/mir.tr"
        BorrowEdge* he = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 1037 "src/mir.tr"
        TrStr _sfo_t1991 = he->borrower;
        he->borrower = List_TrStr_get(hf->borrow_borrowers, hbi);
        _tr_str_release(_sfo_t1991);
#line 1038 "src/mir.tr"
        TrStr _sfo_t1992 = he->source;
        he->source = List_TrStr_get(hf->borrow_sources, hbi);
        _tr_str_release(_sfo_t1992);
#line 1039 "src/mir.tr"
        TrStr _sfo_t1993 = he->path;
        he->path = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t1993);
#line 1040 "src/mir.tr"
        he->decl_idx = (-1LL);
#line 1041 "src/mir.tr"
        he->check_only = false;
#line 1042 "src/mir.tr"
        TrStr _sfo_t1994 = he->chk_path;
        he->chk_path = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t1994);
#line 1043 "src/mir.tr"
        he->via_collection = false;
#line 1044 "src/mir.tr"
        he->decl_block = (-1LL);
#line 1046 "src/mir.tr"
        List_ptr_append(mf->borrows, _tr_obj_retain(he));
#line 1047 "src/mir.tr"
        hbi = (hbi + 1LL);
        _tr_obj_release(he, _trdrop_BorrowEdge);
    }
#line 1048 "src/mir.tr"
    _tr_obj_release(b, _trdrop_MirBuilder);
    return mf;
}

__attribute__((hot)) MirProgram* lower_program(HirProgram* hir) {
#line 1051 "src/mir.tr"
    MirProgram* mp = MirProgram_init();
#line 1052 "src/mir.tr"
    long long i = 0LL;
#line 1053 "src/mir.tr"
    while ((i < hir->functions->len)) {
#line 1054 "src/mir.tr"
        ({ MirFunction* _ord_t1995 = (lower_function(((HirFunction*)List_ptr_get(hir->functions, i)))); List_ptr_append(mp->functions, _tr_obj_retain(_ord_t1995)); _tr_obj_release(_ord_t1995, _trdrop_MirFunction); });
#line 1055 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1056 "src/mir.tr"
    return mp;
}

__attribute__((hot)) bool set_contains(List_TrStr* v, TrStr s) {
#line 1066 "src/mir.tr"
    long long i = 0LL;
#line 1067 "src/mir.tr"
    while ((i < v->len)) {
#line 1068 "src/mir.tr"
        if (({ TrStr _cmpa_t1996 = (List_TrStr_get(v, i)); TrStr _cmpb_t1997 = (s); _Bool _cmpr_t1998 = _tr_str_eqv(_cmpa_t1996, _cmpb_t1997); _tr_str_release(_cmpa_t1996); _cmpr_t1998; })) {
#line 1068 "src/mir.tr"
            return true;
        }
#line 1069 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1070 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool set_add(List_TrStr* v, TrStr s) {
#line 1073 "src/mir.tr"
    if (set_contains(v, s)) {
#line 1073 "src/mir.tr"
        return false;
    }
#line 1074 "src/mir.tr"
    List_TrStr_append(v, s);
#line 1075 "src/mir.tr"
    return true;
}

__attribute__((hot)) void collect_uses(HirExpr* e, List_TrStr* out) {
#line 1079 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1079 "src/mir.tr"
        return;
    }
#line 1080 "src/mir.tr"
    __auto_type _t1999 = (*e);
    if (_t1999.tag == HirExpr_EIdent) {
        __auto_type nm = _t1999.data.EIdent.name;
        set_add(out, nm);
    } else if (_t1999.tag == HirExpr_EBinOp) {
        __auto_type l = _t1999.data.EBinOp.left;
__auto_type r = _t1999.data.EBinOp.right;
#line 1083 "src/mir.tr"
        collect_uses(l, out);
#line 1084 "src/mir.tr"
        collect_uses(r, out);
    } else if (_t1999.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t1999.data.EUnaryOp.expr;
        collect_uses(x, out);
    } else if (_t1999.tag == HirExpr_ECall) {
        __auto_type callee = _t1999.data.ECall.callee;
__auto_type args = _t1999.data.ECall.args;
#line 1087 "src/mir.tr"
        collect_uses(callee, out);
#line 1088 "src/mir.tr"
        long long i = 0LL;
#line 1089 "src/mir.tr"
        while ((i < args->len)) {
#line 1090 "src/mir.tr"
            collect_uses(((HirExpr*)List_ptr_get(args, i)), out);
#line 1091 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1999.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t1999.data.EMethodCall.obj;
__auto_type args = _t1999.data.EMethodCall.args;
#line 1093 "src/mir.tr"
        collect_uses(obj, out);
#line 1094 "src/mir.tr"
        long long i = 0LL;
#line 1095 "src/mir.tr"
        while ((i < args->len)) {
#line 1096 "src/mir.tr"
            collect_uses(((HirExpr*)List_ptr_get(args, i)), out);
#line 1097 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t1999.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t1999.data.EPropAccess.obj;
        collect_uses(obj, out);
    } else if (_t1999.tag == HirExpr_EIndex) {
        __auto_type obj = _t1999.data.EIndex.obj;
__auto_type idx = _t1999.data.EIndex._tr_v_index;
#line 1100 "src/mir.tr"
        collect_uses(obj, out);
#line 1101 "src/mir.tr"
        collect_uses(idx, out);
    } else if (_t1999.tag == HirExpr_ECast) {
        __auto_type x = _t1999.data.ECast.expr;
        collect_uses(x, out);
    } else if (_t1999.tag == HirExpr_EAwait) {
        __auto_type x = _t1999.data.EAwait.expr;
        collect_uses(x, out);
    } else if (_t1999.tag == HirExpr_EIfElse) {
        __auto_type c = _t1999.data.EIfElse.cond;
__auto_type t = _t1999.data.EIfElse.then_e;
__auto_type f = _t1999.data.EIfElse.else_e;
#line 1105 "src/mir.tr"
        collect_uses(c, out);
#line 1106 "src/mir.tr"
        collect_uses(t, out);
#line 1107 "src/mir.tr"
        collect_uses(f, out);
    } else if (1) {
        __auto_type _ = _t1999;
        /* pass */
    }
}

__attribute__((hot)) void collect_raw_borrows(HirExpr* e, LiveSet* out) {
#line 1122 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1122 "src/mir.tr"
        return;
    }
#line 1123 "src/mir.tr"
    __auto_type _t2000 = (*e);
    if (_t2000.tag == HirExpr_ECast) {
        __auto_type inner = _t2000.data.ECast.expr;
__auto_type ty = _t2000.data.ECast.target_ty;
#line 1125 "src/mir.tr"
        if (_tr_str_eqv((ty->name), (_tr_str_lit_len("Pointer", 7LL)))) {
#line 1126 "src/mir.tr"
            __auto_type _t2001 = (*inner);
            if (_t2001.tag == HirExpr_EIdent) {
                __auto_type nm = _t2001.data.EIdent.name;
                bool _a = LiveSet_add(out, nm);
            } else if (1) {
                __auto_type _ = _t2001;
                /* pass */
            }
        }
#line 1129 "src/mir.tr"
        collect_raw_borrows(inner, out);
    } else if (_t2000.tag == HirExpr_EUnaryOp) {
        __auto_type op = _t2000.data.EUnaryOp.op;
__auto_type inner = _t2000.data.EUnaryOp.expr;
#line 1131 "src/mir.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("&", 1LL)))) {
#line 1132 "src/mir.tr"
            __auto_type _t2002 = (*inner);
            if (_t2002.tag == HirExpr_EIdent) {
                __auto_type nm = _t2002.data.EIdent.name;
                bool _b = LiveSet_add(out, nm);
            } else if (1) {
                __auto_type _ = _t2002;
                /* pass */
            }
        }
#line 1135 "src/mir.tr"
        collect_raw_borrows(inner, out);
    } else if (_t2000.tag == HirExpr_EBinOp) {
        __auto_type l = _t2000.data.EBinOp.left;
__auto_type r = _t2000.data.EBinOp.right;
#line 1137 "src/mir.tr"
        collect_raw_borrows(l, out);
#line 1138 "src/mir.tr"
        collect_raw_borrows(r, out);
    } else if (_t2000.tag == HirExpr_ECall) {
        __auto_type callee = _t2000.data.ECall.callee;
__auto_type args = _t2000.data.ECall.args;
#line 1140 "src/mir.tr"
        collect_raw_borrows(callee, out);
#line 1141 "src/mir.tr"
        long long i = 0LL;
#line 1142 "src/mir.tr"
        while ((i < args->len)) {
#line 1143 "src/mir.tr"
            collect_raw_borrows(((HirExpr*)List_ptr_get(args, i)), out);
#line 1144 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2000.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2000.data.EMethodCall.obj;
__auto_type args = _t2000.data.EMethodCall.args;
#line 1146 "src/mir.tr"
        collect_raw_borrows(obj, out);
#line 1147 "src/mir.tr"
        long long i = 0LL;
#line 1148 "src/mir.tr"
        while ((i < args->len)) {
#line 1149 "src/mir.tr"
            collect_raw_borrows(((HirExpr*)List_ptr_get(args, i)), out);
#line 1150 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2000.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2000.data.EPropAccess.obj;
        collect_raw_borrows(obj, out);
    } else if (_t2000.tag == HirExpr_EIndex) {
        __auto_type obj = _t2000.data.EIndex.obj;
__auto_type idx = _t2000.data.EIndex._tr_v_index;
#line 1153 "src/mir.tr"
        collect_raw_borrows(obj, out);
#line 1154 "src/mir.tr"
        collect_raw_borrows(idx, out);
    } else if (_t2000.tag == HirExpr_EAwait) {
        __auto_type x = _t2000.data.EAwait.expr;
        collect_raw_borrows(x, out);
    } else if (_t2000.tag == HirExpr_EIfElse) {
        __auto_type c = _t2000.data.EIfElse.cond;
__auto_type t = _t2000.data.EIfElse.then_e;
__auto_type f = _t2000.data.EIfElse.else_e;
#line 1157 "src/mir.tr"
        collect_raw_borrows(c, out);
#line 1158 "src/mir.tr"
        collect_raw_borrows(t, out);
#line 1159 "src/mir.tr"
        collect_raw_borrows(f, out);
    } else if (1) {
        __auto_type _ = _t2000;
        /* pass */
    }
}

__attribute__((hot)) void add_exposed(HirExpr* e, List_TrStr* gen, List_TrStr* kill) {
#line 1167 "src/mir.tr"
    List_TrStr* tmp = (void*)List_TrStr_new();
#line 1168 "src/mir.tr"
    collect_uses(e, tmp);
#line 1169 "src/mir.tr"
    long long i = 0LL;
#line 1170 "src/mir.tr"
    while ((i < tmp->len)) {
#line 1171 "src/mir.tr"
        if (({ TrStr _at_t2003 = (List_TrStr_get(tmp, i)); __auto_type _wr = ((!set_contains(kill, _at_t2003))); _tr_str_release(_at_t2003); _wr; })) {
#line 1171 "src/mir.tr"
            ({ TrStr _at_t2004 = (List_TrStr_get(tmp, i)); set_add(gen, _at_t2004); _tr_str_release(_at_t2004); });
        }
#line 1172 "src/mir.tr"
        i = (i + 1LL);
    }
    List_TrStr_free(tmp);
}

__attribute__((hot)) void block_use_def(MirBlock* blk, List_TrStr* gen, List_TrStr* kill) {
#line 1177 "src/mir.tr"
    long long i = 0LL;
#line 1178 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1179 "src/mir.tr"
        __auto_type _t2005 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t2005.tag == MirStmt_MDeclare) {
            __auto_type p = _t2005.data.MDeclare.place;
__auto_type val = _t2005.data.MDeclare.value;
#line 1181 "src/mir.tr"
            add_exposed(val, gen, kill);
#line 1182 "src/mir.tr"
            set_add(kill, p);
        } else if (_t2005.tag == MirStmt_MAssign) {
            __auto_type p = _t2005.data.MAssign.place;
__auto_type val = _t2005.data.MAssign.value;
#line 1184 "src/mir.tr"
            add_exposed(val, gen, kill);
#line 1185 "src/mir.tr"
            set_add(kill, p);
        } else if (_t2005.tag == MirStmt_MEval) {
            __auto_type val = _t2005.data.MEval.value;
            add_exposed(val, gen, kill);
        }
#line 1187 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1188 "src/mir.tr"
    __auto_type _t2006 = (*blk->term);
    if (_t2006.tag == MirTerm_TBranch) {
        __auto_type cond = _t2006.data.TBranch.cond;
        add_exposed(cond, gen, kill);
    } else if (_t2006.tag == MirTerm_TReturn) {
        __auto_type val = _t2006.data.TReturn.value;
        add_exposed(val, gen, kill);
    } else if (1) {
        __auto_type _ = _t2006;
        /* pass */
    }
}

__attribute__((hot)) void block_succs(MirBlock* blk, List_i64* out) {
#line 1194 "src/mir.tr"
    __auto_type _t2007 = (*blk->term);
    if (_t2007.tag == MirTerm_TGoto) {
        __auto_type n = _t2007.data.TGoto.target;
        List_i64_append(out, n);
    } else if (_t2007.tag == MirTerm_TBranch) {
        __auto_type t = _t2007.data.TBranch.t;
__auto_type e = _t2007.data.TBranch.e;
#line 1197 "src/mir.tr"
        List_i64_append(out, t);
#line 1198 "src/mir.tr"
        List_i64_append(out, e);
    } else if (1) {
        __auto_type _ = _t2007;
        /* pass */
    }
}

__attribute__((hot)) List_ptr* compute_liveness(MirFunction* mf) {
#line 1298 "src/mir.tr"
    long long n = mf->blocks->len;
#line 1299 "src/mir.tr"
    List_ptr* uses = (void*)List_ptr_new();
#line 1300 "src/mir.tr"
    List_ptr* defs = (void*)List_ptr_new();
#line 1301 "src/mir.tr"
    List_ptr* live_in = (void*)List_ptr_new();
#line 1302 "src/mir.tr"
    List_ptr* live_out = (void*)List_ptr_new();
#line 1303 "src/mir.tr"
    long long i = 0LL;
#line 1304 "src/mir.tr"
    while ((i < n)) {
#line 1305 "src/mir.tr"
        LiveSet* u = LiveSet_init();
#line 1306 "src/mir.tr"
        LiveSet* d = LiveSet_init();
#line 1307 "src/mir.tr"
        block_use_def(((MirBlock*)List_ptr_get(mf->blocks, i)), u->items, d->items);
#line 1308 "src/mir.tr"
        List_ptr_append(uses, _tr_obj_retain(u));
#line 1309 "src/mir.tr"
        List_ptr_append(defs, _tr_obj_retain(d));
#line 1310 "src/mir.tr"
        List_ptr_append(live_in, LiveSet_init());
#line 1311 "src/mir.tr"
        List_ptr_append(live_out, LiveSet_init());
#line 1312 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(u, _trdrop_LiveSet);
        _tr_obj_release(d, _trdrop_LiveSet);
    }
#line 1313 "src/mir.tr"
    bool changed = true;
#line 1314 "src/mir.tr"
    while (changed) {
#line 1315 "src/mir.tr"
        changed = false;
#line 1316 "src/mir.tr"
        long long bi = (n - 1LL);
#line 1317 "src/mir.tr"
        while ((bi >= 0LL)) {
#line 1318 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 1319 "src/mir.tr"
            List_i64* sl = (void*)List_i64_new();
#line 1320 "src/mir.tr"
            block_succs(blk, sl);
#line 1321 "src/mir.tr"
            long long si = 0LL;
#line 1322 "src/mir.tr"
            while ((si < sl->len)) {
#line 1323 "src/mir.tr"
                if (({ __auto_type _ord_t2008 = (((LiveSet*)List_ptr_get(live_out, bi))); __auto_type _ord_t2009 = (((LiveSet*)List_ptr_get(live_in, List_i64_get(sl, si)))); __auto_type _wr = (LiveSet_union_in(_ord_t2008, _ord_t2009)); _wr; })) {
#line 1323 "src/mir.tr"
                    changed = true;
                }
#line 1324 "src/mir.tr"
                si = (si + 1LL);
            }
#line 1325 "src/mir.tr"
            if (({ __auto_type _ord_t2010 = (((LiveSet*)List_ptr_get(live_in, bi))); __auto_type _ord_t2011 = (((LiveSet*)List_ptr_get(uses, bi))); __auto_type _wr = (LiveSet_union_in(_ord_t2010, _ord_t2011)); _wr; })) {
#line 1325 "src/mir.tr"
                changed = true;
            }
#line 1326 "src/mir.tr"
            if (({ __auto_type _ord_t2012 = (((LiveSet*)List_ptr_get(live_in, bi))); __auto_type _ord_t2013 = (((LiveSet*)List_ptr_get(live_out, bi))); __auto_type _ord_t2014 = (((LiveSet*)List_ptr_get(defs, bi))); __auto_type _wr = (LiveSet_union_except(_ord_t2012, _ord_t2013, _ord_t2014)); _wr; })) {
#line 1326 "src/mir.tr"
                changed = true;
            }
#line 1327 "src/mir.tr"
            bi = (bi - 1LL);
            List_i64_free(sl);
        }
    }
#line 1328 "src/mir.tr"
    List_ptr_free_obj(uses, _trdrop_LiveSet);
    List_ptr_free_obj(defs, _trdrop_LiveSet);
    List_ptr_free_obj(live_in, _trdrop_LiveSet);
    return live_out;
}

__attribute__((hot)) void collect_moves(HirExpr* e, List_TrStr* out) {
#line 1349 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1349 "src/mir.tr"
        return;
    }
#line 1350 "src/mir.tr"
    __auto_type _t2015 = (*e);
    if (_t2015.tag == HirExpr_EIdent) {
        __auto_type nm = _t2015.data.EIdent.name;
__auto_type ismv = _t2015.data.EIdent.is_move;
#line 1352 "src/mir.tr"
        if (ismv) {
#line 1352 "src/mir.tr"
            set_add(out, nm);
        }
    } else if (_t2015.tag == HirExpr_EBinOp) {
        __auto_type l = _t2015.data.EBinOp.left;
__auto_type r = _t2015.data.EBinOp.right;
#line 1354 "src/mir.tr"
        collect_moves(l, out);
#line 1355 "src/mir.tr"
        collect_moves(r, out);
    } else if (_t2015.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2015.data.EUnaryOp.expr;
        collect_moves(x, out);
    } else if (_t2015.tag == HirExpr_ECall) {
        __auto_type callee = _t2015.data.ECall.callee;
__auto_type args = _t2015.data.ECall.args;
#line 1358 "src/mir.tr"
        collect_moves(callee, out);
#line 1359 "src/mir.tr"
        long long i = 0LL;
#line 1360 "src/mir.tr"
        while ((i < args->len)) {
#line 1361 "src/mir.tr"
            collect_moves(((HirExpr*)List_ptr_get(args, i)), out);
#line 1362 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2015.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2015.data.EMethodCall.obj;
__auto_type args = _t2015.data.EMethodCall.args;
#line 1364 "src/mir.tr"
        collect_moves(obj, out);
#line 1365 "src/mir.tr"
        long long i = 0LL;
#line 1366 "src/mir.tr"
        while ((i < args->len)) {
#line 1367 "src/mir.tr"
            collect_moves(((HirExpr*)List_ptr_get(args, i)), out);
#line 1368 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2015.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2015.data.EPropAccess.obj;
        collect_moves(obj, out);
    } else if (_t2015.tag == HirExpr_EIndex) {
        __auto_type obj = _t2015.data.EIndex.obj;
__auto_type idx = _t2015.data.EIndex._tr_v_index;
#line 1371 "src/mir.tr"
        collect_moves(obj, out);
#line 1372 "src/mir.tr"
        collect_moves(idx, out);
    } else if (_t2015.tag == HirExpr_ECast) {
        __auto_type x = _t2015.data.ECast.expr;
        collect_moves(x, out);
    } else if (_t2015.tag == HirExpr_EAwait) {
        __auto_type x = _t2015.data.EAwait.expr;
        collect_moves(x, out);
    } else if (_t2015.tag == HirExpr_EIfElse) {
        __auto_type c = _t2015.data.EIfElse.cond;
__auto_type t = _t2015.data.EIfElse.then_e;
__auto_type f = _t2015.data.EIfElse.else_e;
#line 1376 "src/mir.tr"
        collect_moves(c, out);
#line 1377 "src/mir.tr"
        collect_moves(t, out);
#line 1378 "src/mir.tr"
        collect_moves(f, out);
    } else if (1) {
        __auto_type _ = _t2015;
        /* pass */
    }
}

__attribute__((hot)) bool is_free_fn(TrStr n) {
#line 1383 "src/mir.tr"
    return (((((_tr_str_eqv((n), (_tr_str_lit_len("dealloc", 7LL))) || _tr_str_eqv((n), (_tr_str_lit_len("free", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_c_free", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_free", 8LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_str_release", 15LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_str_free", 12LL))));
}

__attribute__((hot)) TrStr free_target(HirExpr* arg) {
#line 1388 "src/mir.tr"
    if ((((unsigned long long)(arg)) == ((unsigned long long)(0LL)))) {
#line 1388 "src/mir.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 1389 "src/mir.tr"
    __auto_type _t2016 = (*arg);
    if (_t2016.tag == HirExpr_EIdent) {
        __auto_type n = _t2016.data.EIdent.name;
        TrStr _trret195 = _tr_str_retain(n);
        return _trret195;
    } else if (_t2016.tag == HirExpr_ECast) {
        __auto_type x = _t2016.data.ECast.expr;
        return free_target(x);
    } else if (1) {
        __auto_type _ = _t2016;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) void collect_frees(HirExpr* e, List_TrStr* out) {
#line 1402 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 1402 "src/mir.tr"
        return;
    }
#line 1403 "src/mir.tr"
    __auto_type _t2017 = (*e);
    if (_t2017.tag == HirExpr_ECall) {
        __auto_type callee = _t2017.data.ECall.callee;
__auto_type args = _t2017.data.ECall.args;
#line 1405 "src/mir.tr"
        if ((((unsigned long long)(callee)) != ((unsigned long long)(0LL)))) {
#line 1406 "src/mir.tr"
            __auto_type _t2018 = (*callee);
            if (_t2018.tag == HirExpr_EIdent) {
                __auto_type cn = _t2018.data.EIdent.name;
#line 1408 "src/mir.tr"
                if ((is_free_fn(cn) && (args->len > 0LL))) {
#line 1409 "src/mir.tr"
                    TrStr ft = free_target(((HirExpr*)List_ptr_get(args, 0LL)));
#line 1410 "src/mir.tr"
                    if ((!_tr_str_eqv((ft), (_tr_str_lit_len("", 0LL))))) {
#line 1410 "src/mir.tr"
                        set_add(out, ft);
                    }
                    _tr_str_release(ft);
                }
            } else if (1) {
                __auto_type _ = _t2018;
                /* pass */
            }
        }
#line 1412 "src/mir.tr"
        collect_frees(callee, out);
#line 1413 "src/mir.tr"
        long long i = 0LL;
#line 1414 "src/mir.tr"
        while ((i < args->len)) {
#line 1415 "src/mir.tr"
            collect_frees(((HirExpr*)List_ptr_get(args, i)), out);
#line 1416 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2017.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2017.data.EMethodCall.obj;
__auto_type m = _t2017.data.EMethodCall.method;
__auto_type args = _t2017.data.EMethodCall.args;
#line 1418 "src/mir.tr"
        if (_tr_str_eqv((m), (_tr_str_lit_len("free", 4LL)))) {
#line 1419 "src/mir.tr"
            __auto_type _t2019 = (*obj);
            if (_t2019.tag == HirExpr_EIdent) {
                __auto_type on = _t2019.data.EIdent.name;
                set_add(out, on);
            } else if (1) {
                __auto_type _ = _t2019;
                /* pass */
            }
        }
#line 1422 "src/mir.tr"
        collect_frees(obj, out);
#line 1423 "src/mir.tr"
        long long j = 0LL;
#line 1424 "src/mir.tr"
        while ((j < args->len)) {
#line 1425 "src/mir.tr"
            collect_frees(((HirExpr*)List_ptr_get(args, j)), out);
#line 1426 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (_t2017.tag == HirExpr_EBinOp) {
        __auto_type l = _t2017.data.EBinOp.left;
__auto_type r = _t2017.data.EBinOp.right;
#line 1428 "src/mir.tr"
        collect_frees(l, out);
#line 1429 "src/mir.tr"
        collect_frees(r, out);
    } else if (_t2017.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2017.data.EUnaryOp.expr;
        collect_frees(x, out);
    } else if (_t2017.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2017.data.EPropAccess.obj;
        collect_frees(obj, out);
    } else if (_t2017.tag == HirExpr_EIndex) {
        __auto_type obj = _t2017.data.EIndex.obj;
__auto_type idx = _t2017.data.EIndex._tr_v_index;
#line 1433 "src/mir.tr"
        collect_frees(obj, out);
#line 1434 "src/mir.tr"
        collect_frees(idx, out);
    } else if (_t2017.tag == HirExpr_ECast) {
        __auto_type x = _t2017.data.ECast.expr;
        collect_frees(x, out);
    } else if (_t2017.tag == HirExpr_EAwait) {
        __auto_type x = _t2017.data.EAwait.expr;
        collect_frees(x, out);
    } else if (1) {
        __auto_type _ = _t2017;
        /* pass */
    }
}

__attribute__((hot)) void block_gen_own(MirBlock* blk, List_TrStr* out) {
#line 1441 "src/mir.tr"
    long long i = 0LL;
#line 1442 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1443 "src/mir.tr"
        __auto_type _t2020 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t2020.tag == MirStmt_MDeclare) {
            __auto_type p = _t2020.data.MDeclare.place;
            set_add(out, p);
        } else if (_t2020.tag == MirStmt_MAssign) {
            __auto_type p = _t2020.data.MAssign.place;
            set_add(out, p);
        } else if (_t2020.tag == MirStmt_MEval) {
            __auto_type _ = _t2020.data.MEval.value;
            /* pass */
        }
#line 1447 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void block_moves(MirBlock* blk, List_TrStr* out) {
#line 1451 "src/mir.tr"
    long long i = 0LL;
#line 1452 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1453 "src/mir.tr"
        __auto_type _t2021 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t2021.tag == MirStmt_MDeclare) {
            __auto_type val = _t2021.data.MDeclare.value;
#line 1455 "src/mir.tr"
            collect_moves(val, out);
#line 1456 "src/mir.tr"
            collect_frees(val, out);
        } else if (_t2021.tag == MirStmt_MAssign) {
            __auto_type val = _t2021.data.MAssign.value;
#line 1458 "src/mir.tr"
            collect_moves(val, out);
#line 1459 "src/mir.tr"
            collect_frees(val, out);
        } else if (_t2021.tag == MirStmt_MEval) {
            __auto_type val = _t2021.data.MEval.value;
#line 1461 "src/mir.tr"
            collect_moves(val, out);
#line 1462 "src/mir.tr"
            collect_frees(val, out);
        }
#line 1463 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1464 "src/mir.tr"
    __auto_type _t2022 = (*blk->term);
    if (_t2022.tag == MirTerm_TBranch) {
        __auto_type cond = _t2022.data.TBranch.cond;
        collect_moves(cond, out);
    } else if (_t2022.tag == MirTerm_TReturn) {
        __auto_type val = _t2022.data.TReturn.value;
#line 1467 "src/mir.tr"
        collect_moves(val, out);
#line 1471 "src/mir.tr"
        if ((((unsigned long long)(val)) != ((unsigned long long)(0LL)))) {
#line 1472 "src/mir.tr"
            __auto_type _t2023 = (*val);
            if (_t2023.tag == HirExpr_EIdent) {
                __auto_type rnm = _t2023.data.EIdent.name;
                set_add(out, rnm);
            } else if (1) {
                __auto_type _ = _t2023;
                /* pass */
            }
        }
    } else if (1) {
        __auto_type _ = _t2022;
        /* pass */
    }
}

__attribute__((hot)) void preds_of(MirFunction* mf, long long b, List_i64* out) {
#line 1479 "src/mir.tr"
    long long i = 0LL;
#line 1480 "src/mir.tr"
    while ((i < mf->blocks->len)) {
#line 1481 "src/mir.tr"
        List_i64* sl = (void*)List_i64_new();
#line 1482 "src/mir.tr"
        block_succs(((MirBlock*)List_ptr_get(mf->blocks, i)), sl);
#line 1483 "src/mir.tr"
        long long j = 0LL;
#line 1484 "src/mir.tr"
        while ((j < sl->len)) {
#line 1485 "src/mir.tr"
            if ((List_i64_get(sl, j) == b)) {
#line 1485 "src/mir.tr"
                List_i64_append(out, i);
            }
#line 1486 "src/mir.tr"
            j = (j + 1LL);
        }
#line 1487 "src/mir.tr"
        i = (i + 1LL);
        List_i64_free(sl);
    }
}

__attribute__((hot)) List_ptr* compute_drops(MirFunction* mf, List_ptr* live_out) {
#line 1491 "src/mir.tr"
    long long n = mf->blocks->len;
#line 1492 "src/mir.tr"
    List_ptr* gen = (void*)List_ptr_new();
#line 1493 "src/mir.tr"
    List_ptr* kill = (void*)List_ptr_new();
#line 1494 "src/mir.tr"
    List_ptr* own_out = (void*)List_ptr_new();
#line 1495 "src/mir.tr"
    LiveSet* universe = LiveSet_init();
#line 1496 "src/mir.tr"
    long long i = 0LL;
#line 1497 "src/mir.tr"
    while ((i < n)) {
#line 1498 "src/mir.tr"
        LiveSet* g = LiveSet_init();
#line 1499 "src/mir.tr"
        LiveSet* k = LiveSet_init();
#line 1500 "src/mir.tr"
        block_gen_own(((MirBlock*)List_ptr_get(mf->blocks, i)), g->items);
#line 1501 "src/mir.tr"
        block_moves(((MirBlock*)List_ptr_get(mf->blocks, i)), k->items);
#line 1502 "src/mir.tr"
        List_ptr_append(gen, _tr_obj_retain(g));
#line 1503 "src/mir.tr"
        List_ptr_append(kill, _tr_obj_retain(k));
#line 1504 "src/mir.tr"
        bool _u = LiveSet_union_in(universe, g);
#line 1505 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(g, _trdrop_LiveSet);
        _tr_obj_release(k, _trdrop_LiveSet);
    }
#line 1507 "src/mir.tr"
    i = 0LL;
#line 1508 "src/mir.tr"
    while ((i < n)) {
#line 1509 "src/mir.tr"
        List_ptr_append(own_out, LiveSet_clone(universe));
#line 1510 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1511 "src/mir.tr"
    bool changed = true;
#line 1512 "src/mir.tr"
    while (changed) {
#line 1513 "src/mir.tr"
        changed = false;
#line 1514 "src/mir.tr"
        long long b = 0LL;
#line 1515 "src/mir.tr"
        while ((b < n)) {
#line 1516 "src/mir.tr"
            List_i64* preds = (void*)List_i64_new();
#line 1517 "src/mir.tr"
            preds_of(mf, b, preds);
#line 1518 "src/mir.tr"
            LiveSet* own_in = LiveSet_init();
#line 1519 "src/mir.tr"
            if ((preds->len > 0LL)) {
#line 1520 "src/mir.tr"
                LiveSet* _cltmp_t2024 = LiveSet_clone(((LiveSet*)List_ptr_get(own_out, List_i64_get(preds, 0LL))));
                _tr_obj_release(own_in, _trdrop_LiveSet);
                own_in = _cltmp_t2024;
#line 1521 "src/mir.tr"
                long long pi = 1LL;
#line 1522 "src/mir.tr"
                while ((pi < preds->len)) {
#line 1523 "src/mir.tr"
                    LiveSet_retain_common(own_in, ((LiveSet*)List_ptr_get(own_out, List_i64_get(preds, pi))));
#line 1524 "src/mir.tr"
                    pi = (pi + 1LL);
                }
            }
#line 1525 "src/mir.tr"
            bool _g = LiveSet_union_in(own_in, ((LiveSet*)List_ptr_get(gen, b)));
#line 1529 "src/mir.tr"
            LiveSet* owned_b = LiveSet_minus(own_in, ((LiveSet*)List_ptr_get(kill, b)));
#line 1530 "src/mir.tr"
            LiveSet* new_oo = LiveSet_clone(owned_b);
#line 1531 "src/mir.tr"
            LiveSet_retain_common(new_oo, ((LiveSet*)List_ptr_get(live_out, b)));
#line 1532 "src/mir.tr"
            if ((!LiveSet_equals(new_oo, ((LiveSet*)List_ptr_get(own_out, b))))) {
#line 1533 "src/mir.tr"
                changed = true;
#line 1534 "src/mir.tr"
                LiveSet_set_to(((LiveSet*)List_ptr_get(own_out, b)), new_oo);
            }
#line 1535 "src/mir.tr"
            b = (b + 1LL);
            _tr_obj_release(own_in, _trdrop_LiveSet);
            _tr_obj_release(owned_b, _trdrop_LiveSet);
            _tr_obj_release(new_oo, _trdrop_LiveSet);
            List_i64_free(preds);
        }
    }
#line 1537 "src/mir.tr"
    List_ptr* drops = (void*)List_ptr_new();
#line 1538 "src/mir.tr"
    i = 0LL;
#line 1539 "src/mir.tr"
    while ((i < n)) {
#line 1540 "src/mir.tr"
        List_i64* preds2 = (void*)List_i64_new();
#line 1541 "src/mir.tr"
        preds_of(mf, i, preds2);
#line 1542 "src/mir.tr"
        LiveSet* own_in2 = LiveSet_init();
#line 1543 "src/mir.tr"
        if ((preds2->len > 0LL)) {
#line 1544 "src/mir.tr"
            LiveSet* _cltmp_t2025 = LiveSet_clone(((LiveSet*)List_ptr_get(own_out, List_i64_get(preds2, 0LL))));
            _tr_obj_release(own_in2, _trdrop_LiveSet);
            own_in2 = _cltmp_t2025;
#line 1545 "src/mir.tr"
            long long pj = 1LL;
#line 1546 "src/mir.tr"
            while ((pj < preds2->len)) {
#line 1547 "src/mir.tr"
                LiveSet_retain_common(own_in2, ((LiveSet*)List_ptr_get(own_out, List_i64_get(preds2, pj))));
#line 1548 "src/mir.tr"
                pj = (pj + 1LL);
            }
        }
#line 1549 "src/mir.tr"
        bool _g2 = LiveSet_union_in(own_in2, ((LiveSet*)List_ptr_get(gen, i)));
#line 1550 "src/mir.tr"
        LiveSet* owned_i = LiveSet_minus(own_in2, ((LiveSet*)List_ptr_get(kill, i)));
#line 1551 "src/mir.tr"
        LiveSet* dead_i = LiveSet_minus(owned_i, ((LiveSet*)List_ptr_get(live_out, i)));
#line 1552 "src/mir.tr"
        List_ptr_append(drops, LiveSet_minus(dead_i, mf->unsafe_pinned));
#line 1553 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(own_in2, _trdrop_LiveSet);
        _tr_obj_release(owned_i, _trdrop_LiveSet);
        _tr_obj_release(dead_i, _trdrop_LiveSet);
        List_i64_free(preds2);
    }
#line 1554 "src/mir.tr"
    List_ptr_free_obj(gen, _trdrop_LiveSet);
    List_ptr_free_obj(kill, _trdrop_LiveSet);
    List_ptr_free_obj(own_out, _trdrop_LiveSet);
    _tr_obj_release(universe, _trdrop_LiveSet);
    return drops;
}

__attribute__((hot)) long long last_use_in_block(MirBlock* blk, TrStr name) {
#line 1571 "src/mir.tr"
    long long last = (-1LL);
#line 1572 "src/mir.tr"
    long long si = 0LL;
#line 1573 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 1574 "src/mir.tr"
        List_TrStr* tmp = (void*)List_TrStr_new();
#line 1575 "src/mir.tr"
        __auto_type _t2026 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t2026.tag == MirStmt_MDeclare) {
            __auto_type val = _t2026.data.MDeclare.value;
            collect_uses(val, tmp);
        } else if (_t2026.tag == MirStmt_MAssign) {
            __auto_type val = _t2026.data.MAssign.value;
            collect_uses(val, tmp);
        } else if (_t2026.tag == MirStmt_MEval) {
            __auto_type val = _t2026.data.MEval.value;
            collect_uses(val, tmp);
        }
#line 1579 "src/mir.tr"
        if (set_contains(tmp, name)) {
#line 1579 "src/mir.tr"
            last = si;
        }
#line 1580 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(tmp);
    }
#line 1581 "src/mir.tr"
    List_TrStr* tt = (void*)List_TrStr_new();
#line 1582 "src/mir.tr"
    __auto_type _t2027 = (*blk->term);
    if (_t2027.tag == MirTerm_TBranch) {
        __auto_type cond = _t2027.data.TBranch.cond;
        collect_uses(cond, tt);
    } else if (_t2027.tag == MirTerm_TReturn) {
        __auto_type val = _t2027.data.TReturn.value;
        collect_uses(val, tt);
    } else if (1) {
        __auto_type _ = _t2027;
        /* pass */
    }
#line 1586 "src/mir.tr"
    if (set_contains(tt, name)) {
#line 1586 "src/mir.tr"
        last = blk->stmts->len;
    }
#line 1587 "src/mir.tr"
    List_TrStr_free(tt);
    return last;
}

__attribute__((hot)) List_bool* compute_borrow_outlives(MirFunction* mf, List_ptr* live_out) {
#line 1590 "src/mir.tr"
    List_bool* out = (void*)List_bool_new();
#line 1591 "src/mir.tr"
    long long i = 0LL;
#line 1592 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1593 "src/mir.tr"
        BorrowEdge* edge = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1594 "src/mir.tr"
        bool proven = true;
#line 1596 "src/mir.tr"
        long long bi = 0LL;
#line 1597 "src/mir.tr"
        while ((bi < mf->blocks->len)) {
#line 1598 "src/mir.tr"
            LiveSet* lo = ((LiveSet*)List_ptr_get(live_out, bi));
#line 1599 "src/mir.tr"
            if ((({ TrStr _apt_t2028 = _tr_str_retain(edge->borrower); __auto_type _wr = (LiveSet_has(lo, _apt_t2028)); _tr_str_release(_apt_t2028); _wr; }) && ({ TrStr _apt_t2029 = _tr_str_retain(edge->source); __auto_type _wr = ((!LiveSet_has(lo, _apt_t2029))); _tr_str_release(_apt_t2029); _wr; }))) {
#line 1600 "src/mir.tr"
                proven = false;
            }
#line 1601 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 1607 "src/mir.tr"
        long long db = edge->decl_block;
#line 1608 "src/mir.tr"
        if (((db >= 0LL) && (db < mf->blocks->len))) {
#line 1609 "src/mir.tr"
            if (({ __auto_type _ord_t2030 = (((LiveSet*)List_ptr_get(live_out, db))); __auto_type _ord_t2031 = (edge->source); __auto_type _wr = ((!LiveSet_has(_ord_t2030, _ord_t2031))); _wr; })) {
#line 1610 "src/mir.tr"
                MirBlock* dblk = ((MirBlock*)List_ptr_get(mf->blocks, db));
#line 1611 "src/mir.tr"
                long long src_last = ({ TrStr _apt_t2032 = _tr_str_retain(edge->source); __auto_type _wr = (last_use_in_block(dblk, _apt_t2032)); _tr_str_release(_apt_t2032); _wr; });
#line 1612 "src/mir.tr"
                long long bor_last = ({ TrStr _apt_t2033 = _tr_str_retain(edge->borrower); __auto_type _wr = (last_use_in_block(dblk, _apt_t2033)); _tr_str_release(_apt_t2033); _wr; });
#line 1613 "src/mir.tr"
                if (({ __auto_type _ord_t2034 = (((LiveSet*)List_ptr_get(live_out, db))); __auto_type _ord_t2035 = (edge->borrower); __auto_type _wr = (LiveSet_has(_ord_t2034, _ord_t2035)); _wr; })) {
#line 1614 "src/mir.tr"
                    bor_last = (dblk->stmts->len + 1LL);
                }
#line 1615 "src/mir.tr"
                if ((bor_last > src_last)) {
#line 1616 "src/mir.tr"
                    proven = false;
                }
            }
        }
#line 1617 "src/mir.tr"
        List_bool_append(out, proven);
#line 1618 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1619 "src/mir.tr"
    return out;
}

__attribute__((hot)) bool is_if_body(MirFunction* mf, HirBlock* hb) {
#line 1629 "src/mir.tr"
    long long i = 0LL;
#line 1630 "src/mir.tr"
    while ((i < mf->if_bodies->len)) {
#line 1631 "src/mir.tr"
        if ((((unsigned long long)(((HirBlock*)List_ptr_get(mf->if_bodies, i)))) == ((unsigned long long)(hb)))) {
#line 1631 "src/mir.tr"
            return true;
        }
#line 1632 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1633 "src/mir.tr"
    return false;
}

__attribute__((hot)) DropSite* site_for(List_ptr* out, HirBlock* hb) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1637 "src/mir.tr"
    long long i = 0LL;
#line 1638 "src/mir.tr"
    while ((i < out->len)) {
#line 1639 "src/mir.tr"
        if ((((unsigned long long)(((DropSite*)List_ptr_get(out, i))->hir_block)) == ((unsigned long long)(hb)))) {
#line 1639 "src/mir.tr"
            return _tr_obj_retain(((DropSite*)List_ptr_get(out, i)));
        }
#line 1640 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1641 "src/mir.tr"
    DropSite* s = ((DropSite*)_tr_obj_alloc(sizeof(DropSite)));
#line 1642 "src/mir.tr"
    HirBlock* _cltmp_t2036 = _tr_obj_retain(hb);
    _tr_obj_release(s->hir_block, _trdrop_HirBlock);
    s->hir_block = _cltmp_t2036;
#line 1643 "src/mir.tr"
    { void* _cfn_t2038 = (void*)((void*)List_TrStr_new()); void* _cfo_t2038 = (void*)(s->places); s->places = (List_TrStr*)_cfn_t2038; _tr_ar_coll(_cfo_t2038, ({ static const _TrDropDesc _tdd_t2037 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2037; })); }
#line 1644 "src/mir.tr"
    List_ptr_append(out, _tr_obj_retain(s));
#line 1645 "src/mir.tr"
    return s;
}

__attribute__((hot)) List_TrStr* mir_proven_borrows(HirFunction* hf) {
#line 1653 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1654 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1655 "src/mir.tr"
    if ((!mf->complete)) {
#line 1655 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1656 "src/mir.tr"
    if ((mf->borrows->len == 0LL)) {
#line 1656 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1657 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 1658 "src/mir.tr"
    List_bool* outl = compute_borrow_outlives(mf, live);
#line 1659 "src/mir.tr"
    long long i = 0LL;
#line 1660 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1661 "src/mir.tr"
        BorrowEdge* edge = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1665 "src/mir.tr"
        bool proven = List_bool_get(outl, i);
#line 1666 "src/mir.tr"
        if (edge->check_only) {
#line 1666 "src/mir.tr"
            proven = false;
        }
#line 1672 "src/mir.tr"
        if ((proven && edge->via_collection)) {
#line 1673 "src/mir.tr"
            long long bn = 0LL;
#line 1674 "src/mir.tr"
            while ((bn < mf->blocks->len)) {
#line 1675 "src/mir.tr"
                MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1676 "src/mir.tr"
                LiveSet* lo = ((LiveSet*)List_ptr_get(live, bn));
#line 1677 "src/mir.tr"
                long long si = 0LL;
#line 1678 "src/mir.tr"
                while ((si < blk->stmts->len)) {
#line 1679 "src/mir.tr"
                    bool is_creation = false;
#line 1680 "src/mir.tr"
                    __auto_type _t2039 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
                    if (_t2039.tag == MirStmt_MDeclare) {
                        __auto_type dn = _t2039.data.MDeclare.place;
#line 1682 "src/mir.tr"
                        if (_tr_str_eqv((dn), (edge->borrower))) {
#line 1682 "src/mir.tr"
                            is_creation = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t2039;
                        /* pass */
                    }
#line 1684 "src/mir.tr"
                    if ((!is_creation)) {
#line 1685 "src/mir.tr"
                        List_TrStr* uses = (void*)List_TrStr_new();
#line 1686 "src/mir.tr"
                        __auto_type _t2040 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
                        if (_t2040.tag == MirStmt_MDeclare) {
                            __auto_type val = _t2040.data.MDeclare.value;
                            collect_uses(val, uses);
                        } else if (_t2040.tag == MirStmt_MAssign) {
                            __auto_type ap = _t2040.data.MAssign.place;
__auto_type val = _t2040.data.MAssign.value;
#line 1689 "src/mir.tr"
                            collect_uses(val, uses);
#line 1690 "src/mir.tr"
                            if (_tr_str_eqv((ap), (edge->source))) {
#line 1690 "src/mir.tr"
                                ({ TrStr _apt_t2041 = _tr_str_retain(edge->source); set_add(uses, _apt_t2041); _tr_str_release(_apt_t2041); });
                            }
                        } else if (_t2040.tag == MirStmt_MEval) {
                            __auto_type val = _t2040.data.MEval.value;
                            collect_uses(val, uses);
                        }
#line 1692 "src/mir.tr"
                        if (({ __auto_type _ord_t2043 = (mf->pwrites); TrStr _apt_t2042 = _tr_str_retain(edge->source); TrStr _apt_t2044 = _tr_str_retain(edge->path); __auto_type _wr = (_pwrite_hits(_ord_t2043, bn, si, _apt_t2042, _apt_t2044)); _tr_str_release(_apt_t2042); _tr_str_release(_apt_t2044); _wr; })) {
#line 1692 "src/mir.tr"
                            ({ TrStr _apt_t2045 = _tr_str_retain(edge->source); set_add(uses, _apt_t2045); _tr_str_release(_apt_t2045); });
                        }
#line 1693 "src/mir.tr"
                        if ((({ TrStr _apt_t2046 = _tr_str_retain(edge->source); __auto_type _wr = (set_contains(uses, _apt_t2046)); _tr_str_release(_apt_t2046); _wr; }) && ({ TrStr _apt_t2047 = _tr_str_retain(edge->borrower); __auto_type _wr = (borrower_live_after(blk, si, _apt_t2047, lo)); _tr_str_release(_apt_t2047); _wr; }))) {
#line 1694 "src/mir.tr"
                            proven = false;
                        }
                        List_TrStr_free(uses);
                    }
#line 1695 "src/mir.tr"
                    si = (si + 1LL);
                }
#line 1696 "src/mir.tr"
                bn = (bn + 1LL);
            }
        }
#line 1697 "src/mir.tr"
        if (proven) {
#line 1698 "src/mir.tr"
            ({ TrStr _apt_t2048 = _tr_str_retain(edge->borrower); List_TrStr_append(out, _apt_t2048); _tr_str_release(_apt_t2048); });
        }
#line 1699 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1700 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_bool_free(outl);
    List_ptr_free_obj(live, _trdrop_LiveSet);
    return out;
}

__attribute__((hot)) bool _pwrite_hits(List_ptr* pws, long long blk, long long idx, TrStr root, TrStr bpath) {
#line 1703 "src/mir.tr"
    long long i = 0LL;
#line 1704 "src/mir.tr"
    while ((i < pws->len)) {
#line 1705 "src/mir.tr"
        PWrite* w = ((PWrite*)List_ptr_get(pws, i));
#line 1706 "src/mir.tr"
        if (((((w->block == blk) && (w->idx == idx)) && _tr_str_eqv((w->root), (root))) && ({ TrStr _apt_t2049 = _tr_str_retain(w->path); __auto_type _wr = (_pl_overlap(_apt_t2049, bpath)); _tr_str_release(_apt_t2049); _wr; }))) {
#line 1706 "src/mir.tr"
            return true;
        }
#line 1707 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1708 "src/mir.tr"
    return false;
}

__attribute__((hot)) List_bool* _reach_from(MirFunction* mf, long long start) {
#line 1713 "src/mir.tr"
    List_bool* seen = (void*)List_bool_new();
#line 1714 "src/mir.tr"
    long long k = 0LL;
#line 1715 "src/mir.tr"
    while ((k < mf->blocks->len)) {
#line 1716 "src/mir.tr"
        List_bool_append(seen, false);
#line 1717 "src/mir.tr"
        k = (k + 1LL);
    }
#line 1718 "src/mir.tr"
    List_i64* work = (void*)List_i64_new();
#line 1719 "src/mir.tr"
    List_i64_append(work, start);
#line 1720 "src/mir.tr"
    bool first = true;
#line 1721 "src/mir.tr"
    while ((work->len > 0LL)) {
#line 1722 "src/mir.tr"
        long long cur = List_i64_get(work, (work->len - 1LL));
#line 1723 "src/mir.tr"
        List_i64_pop(work);
#line 1724 "src/mir.tr"
        List_i64* succ = (void*)List_i64_new();
#line 1725 "src/mir.tr"
        __auto_type _t2050 = (*((MirBlock*)List_ptr_get(mf->blocks, cur))->term);
        if (_t2050.tag == MirTerm_TGoto) {
            __auto_type t = _t2050.data.TGoto.target;
            List_i64_append(succ, t);
        } else if (_t2050.tag == MirTerm_TBranch) {
            __auto_type t2 = _t2050.data.TBranch.t;
__auto_type e2 = _t2050.data.TBranch.e;
#line 1728 "src/mir.tr"
            List_i64_append(succ, t2);
#line 1729 "src/mir.tr"
            List_i64_append(succ, e2);
        } else if (1) {
            __auto_type _ = _t2050;
            /* pass */
        }
#line 1731 "src/mir.tr"
        long long si = 0LL;
#line 1732 "src/mir.tr"
        while ((si < succ->len)) {
#line 1733 "src/mir.tr"
            long long nx = List_i64_get(succ, si);
#line 1734 "src/mir.tr"
            if ((((nx >= 0LL) && (nx < seen->len)) && (!List_bool_get(seen, nx)))) {
#line 1735 "src/mir.tr"
                List_bool_set(seen, nx, true);
#line 1736 "src/mir.tr"
                List_i64_append(work, nx);
            }
#line 1737 "src/mir.tr"
            si = (si + 1LL);
        }
        if (succ) { _tr_free(succ->data); _tr_free(succ); }
    }
#line 1738 "src/mir.tr"
    if (work) { _tr_free(work->data); _tr_free(work); }
    return seen;
}

__attribute__((hot)) long long _decl_index(MirBlock* blk, TrStr name) {
#line 1742 "src/mir.tr"
    long long i = 0LL;
#line 1743 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 1744 "src/mir.tr"
        __auto_type _t2051 = (*((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t2051.tag == MirStmt_MDeclare) {
            __auto_type dn = _t2051.data.MDeclare.place;
#line 1746 "src/mir.tr"
            if (_tr_str_eqv((dn), (name))) {
#line 1746 "src/mir.tr"
                long long _trret196 = i;
                return _trret196;
            }
        } else if (1) {
            __auto_type _ = _t2051;
            /* pass */
        }
#line 1748 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1749 "src/mir.tr"
    return (-1LL);
}

__attribute__((hot)) bool borrower_live_after(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo) {
#line 1756 "src/mir.tr"
    long long si = (after_idx + 1LL);
#line 1757 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 1758 "src/mir.tr"
        List_TrStr* uses = (void*)List_TrStr_new();
#line 1759 "src/mir.tr"
        __auto_type _t2052 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t2052.tag == MirStmt_MDeclare) {
            __auto_type val = _t2052.data.MDeclare.value;
            collect_uses(val, uses);
        } else if (_t2052.tag == MirStmt_MAssign) {
            __auto_type val = _t2052.data.MAssign.value;
            collect_uses(val, uses);
        } else if (_t2052.tag == MirStmt_MEval) {
            __auto_type val = _t2052.data.MEval.value;
            collect_uses(val, uses);
        }
#line 1763 "src/mir.tr"
        if (set_contains(uses, name)) {
#line 1763 "src/mir.tr"
            List_TrStr_free(uses);
            return true;
        }
#line 1764 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(uses);
    }
#line 1765 "src/mir.tr"
    List_TrStr* tu = (void*)List_TrStr_new();
#line 1766 "src/mir.tr"
    __auto_type _t2053 = (*blk->term);
    if (_t2053.tag == MirTerm_TBranch) {
        __auto_type cond = _t2053.data.TBranch.cond;
        collect_uses(cond, tu);
    } else if (_t2053.tag == MirTerm_TReturn) {
        __auto_type val = _t2053.data.TReturn.value;
        collect_uses(val, tu);
    } else if (1) {
        __auto_type _ = _t2053;
        /* pass */
    }
#line 1770 "src/mir.tr"
    if (set_contains(tu, name)) {
#line 1770 "src/mir.tr"
        List_TrStr_free(tu);
        return true;
    }
#line 1771 "src/mir.tr"
    List_TrStr_free(tu);
    return LiveSet_has(lo, name);
}

__attribute__((hot)) bool borrower_live_after_k(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo) {
#line 1777 "src/mir.tr"
    long long si = (after_idx + 1LL);
#line 1778 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 1779 "src/mir.tr"
        List_TrStr* uses = (void*)List_TrStr_new();
#line 1780 "src/mir.tr"
        TrStr defd = _tr_str_lit_len("", 0LL);
#line 1781 "src/mir.tr"
        __auto_type _t2054 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t2054.tag == MirStmt_MDeclare) {
            __auto_type dp = _t2054.data.MDeclare.place;
__auto_type val = _t2054.data.MDeclare.value;
#line 1783 "src/mir.tr"
            collect_uses(val, uses);
#line 1784 "src/mir.tr"
            TrStr _strtmp_t2055 = _tr_str_retain(dp);
            _tr_str_release(defd);
            defd = _strtmp_t2055;
        } else if (_t2054.tag == MirStmt_MAssign) {
            __auto_type ap = _t2054.data.MAssign.place;
__auto_type val = _t2054.data.MAssign.value;
#line 1786 "src/mir.tr"
            collect_uses(val, uses);
#line 1787 "src/mir.tr"
            TrStr _strtmp_t2056 = _tr_str_retain(ap);
            _tr_str_release(defd);
            defd = _strtmp_t2056;
        } else if (_t2054.tag == MirStmt_MEval) {
            __auto_type val = _t2054.data.MEval.value;
            collect_uses(val, uses);
        }
#line 1789 "src/mir.tr"
        if (set_contains(uses, name)) {
#line 1789 "src/mir.tr"
            _tr_str_release(defd);
            List_TrStr_free(uses);
            return true;
        }
#line 1790 "src/mir.tr"
        if (_tr_str_eqv((defd), (name))) {
#line 1790 "src/mir.tr"
            _tr_str_release(defd);
            List_TrStr_free(uses);
            return false;
        }
#line 1791 "src/mir.tr"
        si = (si + 1LL);
        _tr_str_release(defd);
        List_TrStr_free(uses);
    }
#line 1792 "src/mir.tr"
    return borrower_live_after(blk, blk->stmts->len, name, lo);
}

__attribute__((hot)) bool _borrow_live_at_creation(MirFunction* mf, List_ptr* live, BorrowEdge* a, BorrowEdge* c) {
#line 1797 "src/mir.tr"
    if (((((a->decl_block < 0LL) || (a->decl_block >= mf->blocks->len)) || (c->decl_block < 0LL)) || (c->decl_block >= mf->blocks->len))) {
#line 1797 "src/mir.tr"
        return false;
    }
#line 1798 "src/mir.tr"
    List_bool* reach = _reach_from(mf, a->decl_block);
#line 1799 "src/mir.tr"
    if ((!List_bool_get(reach, c->decl_block))) {
#line 1799 "src/mir.tr"
        List_bool_free(reach);
        return false;
    }
#line 1800 "src/mir.tr"
    MirBlock* cblk = ((MirBlock*)List_ptr_get(mf->blocks, c->decl_block));
#line 1801 "src/mir.tr"
    long long cidx = c->decl_idx;
#line 1802 "src/mir.tr"
    if ((cidx < 0LL)) {
#line 1802 "src/mir.tr"
        cidx = ({ TrStr _apt_t2057 = _tr_str_retain(c->borrower); __auto_type _wr = (_decl_index(cblk, _apt_t2057)); _tr_str_release(_apt_t2057); _wr; });
    }
#line 1803 "src/mir.tr"
    if ((cidx < 0LL)) {
#line 1803 "src/mir.tr"
        List_bool_free(reach);
        return false;
    }
#line 1804 "src/mir.tr"
    bool _trret197 = ({ TrStr _apt_t2058 = _tr_str_retain(a->borrower); __auto_type _wr = (borrower_live_after(cblk, (cidx - 1LL), _apt_t2058, ((LiveSet*)List_ptr_get(live, c->decl_block)))); _tr_str_release(_apt_t2058); _wr; });
    List_bool_free(reach);
    return _trret197;
}

__attribute__((hot)) TrStr mir_unchecked_kind(HirFunction* hf) {
#line 1813 "src/mir.tr"
    return _tr_str_retain(lower_function(hf)->unchecked);
}

__attribute__((hot)) void _add_ref_store_edges(MirFunction* mf, TrMap* mm) {
#line 1818 "src/mir.tr"
    long long bn = 0LL;
#line 1819 "src/mir.tr"
    while ((bn < mf->blocks->len)) {
#line 1820 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1821 "src/mir.tr"
        long long si = 0LL;
#line 1822 "src/mir.tr"
        while ((si < blk->stmts->len)) {
#line 1823 "src/mir.tr"
            __auto_type _t2059 = (*((MirStmt*)List_ptr_get(blk->stmts, si)));
            if (_t2059.tag == MirStmt_MEval) {
                __auto_type v = _t2059.data.MEval.value;
#line 1825 "src/mir.tr"
                if ((((unsigned long long)(v)) != ((unsigned long long)(0LL)))) {
#line 1826 "src/mir.tr"
                    __auto_type _t2060 = (*v);
                    if (_t2060.tag == HirExpr_EMethodCall) {
                        __auto_type o = _t2060.data.EMethodCall.obj;
__auto_type m = _t2060.data.EMethodCall.method;
__auto_type args = _t2060.data.EMethodCall.args;
#line 1828 "src/mir.tr"
                        if ((((unsigned long long)(o)) != ((unsigned long long)(0LL)))) {
#line 1829 "src/mir.tr"
                            __auto_type _t2061 = (*o);
                            if (_t2061.tag == HirExpr_EIdent) {
                                __auto_type on = _t2061.data.EIdent.name;
__auto_type oty = _t2061.data.EIdent.ty;
#line 1831 "src/mir.tr"
                                long long k = 0LL;
#line 1832 "src/mir.tr"
                                while ((k < args->len)) {
#line 1833 "src/mir.tr"
                                    if (({ __auto_type _ord_t2062 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@rs:", 4LL)), (oty->name))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _dkt_t2063 = (({ TrStr _tr_cl = (_ord_t2062); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(k)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t2063))); _tr_str_release(_dkt_t2063); _wr; })) {
#line 1834 "src/mir.tr"
                                        __auto_type _t2064 = (*((HirExpr*)List_ptr_get(args, k)));
                                        if (_t2064.tag == HirExpr_EIdent) {
                                            __auto_type an = _t2064.data.EIdent.name;
#line 1836 "src/mir.tr"
                                            if ((!_tr_str_eqv((an), (on)))) {
#line 1837 "src/mir.tr"
                                                BorrowEdge* re = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 1838 "src/mir.tr"
                                                TrStr _sfo_t2065 = re->borrower;
                                                re->borrower = _tr_str_retain(on);
                                                _tr_str_release(_sfo_t2065);
#line 1839 "src/mir.tr"
                                                TrStr _sfo_t2066 = re->source;
                                                re->source = _tr_str_retain(an);
                                                _tr_str_release(_sfo_t2066);
#line 1840 "src/mir.tr"
                                                re->decl_block = bn;
#line 1841 "src/mir.tr"
                                                re->decl_idx = si;
#line 1842 "src/mir.tr"
                                                re->is_exclusive = false;
#line 1843 "src/mir.tr"
                                                TrStr _sfo_t2067 = re->path;
                                                re->path = _tr_str_lit_len("", 0LL);
                                                _tr_str_release(_sfo_t2067);
#line 1844 "src/mir.tr"
                                                TrStr _sfo_t2068 = re->chk_path;
                                                re->chk_path = _tr_str_lit_len("", 0LL);
                                                _tr_str_release(_sfo_t2068);
#line 1845 "src/mir.tr"
                                                re->check_only = true;
#line 1846 "src/mir.tr"
                                                re->via_collection = false;
#line 1847 "src/mir.tr"
                                                List_ptr_append(mf->borrows, _tr_obj_retain(re));
                                                _tr_obj_release(re, _trdrop_BorrowEdge);
                                            }
                                        } else if (1) {
                                            __auto_type _ = _t2064;
                                            /* pass */
                                        }
                                    }
#line 1849 "src/mir.tr"
                                    k = (k + 1LL);
                                }
                            } else if (1) {
                                __auto_type _ = _t2061;
                                /* pass */
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t2060;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t2059;
                /* pass */
            }
#line 1853 "src/mir.tr"
            si = (si + 1LL);
        }
#line 1854 "src/mir.tr"
        bn = (bn + 1LL);
    }
}

__attribute__((hot)) void _add_reborrow_edges(MirFunction* mf) {
#line 1860 "src/mir.tr"
    long long cap = ((mf->borrows->len * 4LL) + 8LL);
#line 1861 "src/mir.tr"
    long long i = 0LL;
#line 1862 "src/mir.tr"
    while (((i < mf->borrows->len) && (mf->borrows->len < cap))) {
#line 1863 "src/mir.tr"
        BorrowEdge* outer = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1864 "src/mir.tr"
        if ((_tr_str_eqv((outer->path), (_tr_str_lit_len("", 0LL))) && (!outer->via_collection))) {
#line 1865 "src/mir.tr"
            long long n = mf->borrows->len;
#line 1866 "src/mir.tr"
            long long j = 0LL;
#line 1867 "src/mir.tr"
            while ((j < n)) {
#line 1868 "src/mir.tr"
                BorrowEdge* inner = ((BorrowEdge*)List_ptr_get(mf->borrows, j));
#line 1869 "src/mir.tr"
                if (((_tr_str_eqv((inner->borrower), (outer->source)) && (!_tr_str_eqv((inner->source), (outer->borrower)))) && (!_tr_str_eqv((inner->source), (outer->source))))) {
#line 1870 "src/mir.tr"
                    bool dup = false;
#line 1871 "src/mir.tr"
                    long long d = 0LL;
#line 1872 "src/mir.tr"
                    while ((d < mf->borrows->len)) {
#line 1873 "src/mir.tr"
                        BorrowEdge* ex = ((BorrowEdge*)List_ptr_get(mf->borrows, d));
#line 1874 "src/mir.tr"
                        if ((((_tr_str_eqv((ex->borrower), (outer->borrower)) && _tr_str_eqv((ex->source), (inner->source))) && _tr_str_eqv((ex->path), (inner->path))) && _tr_str_eqv((ex->chk_path), (inner->chk_path)))) {
#line 1874 "src/mir.tr"
                            dup = true;
                        }
#line 1875 "src/mir.tr"
                        d = (d + 1LL);
                    }
#line 1876 "src/mir.tr"
                    if (((!dup) && (mf->borrows->len < cap))) {
#line 1877 "src/mir.tr"
                        BorrowEdge* re = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 1878 "src/mir.tr"
                        TrStr _sfo_t2069 = re->borrower;
                        re->borrower = _tr_str_retain(outer->borrower);
                        _tr_str_release(_sfo_t2069);
#line 1879 "src/mir.tr"
                        TrStr _sfo_t2070 = re->source;
                        re->source = _tr_str_retain(inner->source);
                        _tr_str_release(_sfo_t2070);
#line 1880 "src/mir.tr"
                        re->decl_block = outer->decl_block;
#line 1881 "src/mir.tr"
                        re->decl_idx = outer->decl_idx;
#line 1882 "src/mir.tr"
                        re->is_exclusive = outer->is_exclusive;
#line 1883 "src/mir.tr"
                        TrStr _sfo_t2071 = re->path;
                        re->path = _tr_str_retain(inner->path);
                        _tr_str_release(_sfo_t2071);
#line 1884 "src/mir.tr"
                        TrStr _sfo_t2072 = re->chk_path;
                        re->chk_path = _tr_str_retain(inner->chk_path);
                        _tr_str_release(_sfo_t2072);
#line 1885 "src/mir.tr"
                        re->check_only = true;
#line 1886 "src/mir.tr"
                        re->via_collection = inner->via_collection;
#line 1887 "src/mir.tr"
                        List_ptr_append(mf->borrows, _tr_obj_retain(re));
                        _tr_obj_release(re, _trdrop_BorrowEdge);
                    }
                }
#line 1888 "src/mir.tr"
                j = (j + 1LL);
            }
        }
#line 1889 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) List_TrStr* mir_borrow_conflicts(HirFunction* hf, TrMap* mutating_methods) {
#line 1892 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 1893 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 1896 "src/mir.tr"
    if ((!_tr_str_eqv((mf->unchecked), (_tr_str_lit_len("", 0LL))))) {
#line 1896 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1897 "src/mir.tr"
    _add_ref_store_edges(mf, mutating_methods);
#line 1898 "src/mir.tr"
    if ((mf->borrows->len == 0LL)) {
#line 1898 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 1899 "src/mir.tr"
    _add_reborrow_edges(mf);
#line 1900 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 1907 "src/mir.tr"
    long long k = 0LL;
#line 1908 "src/mir.tr"
    while ((k < mf->borrows->len)) {
#line 1909 "src/mir.tr"
        BorrowEdge* be = ((BorrowEdge*)List_ptr_get(mf->borrows, k));
#line 1911 "src/mir.tr"
        List_bool* be_reach = (void*)List_bool_new();
#line 1912 "src/mir.tr"
        long long be_didx = (-1LL);
#line 1913 "src/mir.tr"
        if (((be->decl_block >= 0LL) && (be->decl_block < mf->blocks->len))) {
#line 1914 "src/mir.tr"
            be_reach = _reach_from(mf, be->decl_block);
#line 1915 "src/mir.tr"
            be_didx = be->decl_idx;
#line 1916 "src/mir.tr"
            if ((be_didx < 0LL)) {
#line 1916 "src/mir.tr"
                be_didx = ({ __auto_type _ord_t2074 = (((MirBlock*)List_ptr_get(mf->blocks, be->decl_block))); TrStr _apt_t2073 = _tr_str_retain(be->borrower); __auto_type _wr = (_decl_index(_ord_t2074, _apt_t2073)); _tr_str_release(_apt_t2073); _wr; });
            }
        }
#line 1917 "src/mir.tr"
        long long bn = 0LL;
#line 1918 "src/mir.tr"
        while ((bn < mf->blocks->len)) {
#line 1919 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 1920 "src/mir.tr"
            LiveSet* lo = ((LiveSet*)List_ptr_get(live, bn));
#line 1921 "src/mir.tr"
            long long si = 0LL;
#line 1922 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 1923 "src/mir.tr"
                MirStmt* stmt = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 1924 "src/mir.tr"
                bool after_creation = true;
#line 1925 "src/mir.tr"
                if (((be_reach->len > 0LL) && (be_didx >= 0LL))) {
#line 1926 "src/mir.tr"
                    after_creation = List_bool_get(be_reach, bn);
#line 1927 "src/mir.tr"
                    if (((bn == be->decl_block) && (si > be_didx))) {
#line 1927 "src/mir.tr"
                        after_creation = true;
                    }
                }
#line 1928 "src/mir.tr"
                if ((!after_creation)) {
#line 1929 "src/mir.tr"
                    si = (si + 1LL);
#line 1930 "src/mir.tr"
                    continue;
                }
#line 1931 "src/mir.tr"
                TrStr invalid_desc = _tr_str_lit_len("", 0LL);
#line 1932 "src/mir.tr"
                HirExpr* sval = ((HirExpr*)(0LL));
#line 1933 "src/mir.tr"
                __auto_type _t2075 = (*stmt);
                if (_t2075.tag == MirStmt_MAssign) {
                    __auto_type wp = _t2075.data.MAssign.place;
__auto_type wv = _t2075.data.MAssign.value;
#line 1935 "src/mir.tr"
                    sval = wv;
#line 1936 "src/mir.tr"
                    if (_tr_str_eqv((wp), (be->source))) {
#line 1936 "src/mir.tr"
                        TrStr _strtmp_t2076 = _tr_str_lit_len("assign to", 9LL);
                        _tr_str_release(invalid_desc);
                        invalid_desc = _strtmp_t2076;
                    }
                } else if (_t2075.tag == MirStmt_MDeclare) {
                    __auto_type dv = _t2075.data.MDeclare.value;
                    sval = dv;
                } else if (_t2075.tag == MirStmt_MEval) {
                    __auto_type ev = _t2075.data.MEval.value;
                    sval = ev;
                }
#line 1939 "src/mir.tr"
                if ((_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))) && ({ TrStr _apt_t2077 = _tr_str_retain(be->source); TrStr _apt_t2078 = _tr_str_retain(be->path); __auto_type _wr = (_is_mutating_call_on(sval, _apt_t2077, mutating_methods, _apt_t2078)); _tr_str_release(_apt_t2077); _tr_str_release(_apt_t2078); _wr; }))) {
#line 1940 "src/mir.tr"
                    TrStr _strtmp_t2079 = _tr_str_lit_len("call a mutating method on", 25LL);
                    _tr_str_release(invalid_desc);
                    invalid_desc = _strtmp_t2079;
                }
#line 1941 "src/mir.tr"
                TrStr be_cp = _tr_str_retain(be->path);
#line 1942 "src/mir.tr"
                if ((!_tr_str_eqv((be->chk_path), (_tr_str_lit_len("", 0LL))))) {
#line 1942 "src/mir.tr"
                    TrStr _strtmp_t2080 = _tr_str_retain(be->chk_path);
                    _tr_str_release(be_cp);
                    be_cp = _strtmp_t2080;
                }
#line 1943 "src/mir.tr"
                if ((_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t2082 = (mf->pwrites); TrStr _apt_t2081 = _tr_str_retain(be->source); __auto_type _wr = (_pwrite_hits(_ord_t2082, bn, si, _apt_t2081, be_cp)); _tr_str_release(_apt_t2081); _wr; }))) {
#line 1944 "src/mir.tr"
                    TrStr _strtmp_t2083 = _tr_str_lit_len("assign to a part of", 19LL);
                    _tr_str_release(invalid_desc);
                    invalid_desc = _strtmp_t2083;
                }
#line 1945 "src/mir.tr"
                if ((!_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))))) {
#line 1946 "src/mir.tr"
                    if (({ TrStr _apt_t2084 = _tr_str_retain(be->borrower); __auto_type _wr = (borrower_live_after_k(blk, si, _apt_t2084, lo)); _tr_str_release(_apt_t2084); _wr; })) {
#line 1947 "src/mir.tr"
                        ({ TrStr _at_t2085 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot ", 7LL)), (invalid_desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" '", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while it is borrowed by '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — the borrow is still live", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2085); _tr_str_release(_at_t2085); });
                    }
                } else if (be->is_exclusive) {
#line 1951 "src/mir.tr"
                    bool is_creation = false;
#line 1952 "src/mir.tr"
                    __auto_type _t2086 = (*stmt);
                    if (_t2086.tag == MirStmt_MDeclare) {
                        __auto_type dn = _t2086.data.MDeclare.place;
#line 1954 "src/mir.tr"
                        if (_tr_str_eqv((dn), (be->borrower))) {
#line 1954 "src/mir.tr"
                            is_creation = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t2086;
                        /* pass */
                    }
#line 1956 "src/mir.tr"
                    if ((!is_creation)) {
#line 1957 "src/mir.tr"
                        List_TrStr* uses = (void*)List_TrStr_new();
#line 1958 "src/mir.tr"
                        __auto_type _t2087 = (*stmt);
                        if (_t2087.tag == MirStmt_MDeclare) {
                            __auto_type val = _t2087.data.MDeclare.value;
                            collect_uses(val, uses);
                        } else if (_t2087.tag == MirStmt_MAssign) {
                            __auto_type val = _t2087.data.MAssign.value;
                            collect_uses(val, uses);
                        } else if (_t2087.tag == MirStmt_MEval) {
                            __auto_type val = _t2087.data.MEval.value;
                            collect_uses(val, uses);
                        }
#line 1962 "src/mir.tr"
                        if ((({ TrStr _apt_t2088 = _tr_str_retain(be->source); __auto_type _wr = (set_contains(uses, _apt_t2088)); _tr_str_release(_apt_t2088); _wr; }) && ({ TrStr _apt_t2089 = _tr_str_retain(be->borrower); __auto_type _wr = (borrower_live_after_k(blk, si, _apt_t2089, lo)); _tr_str_release(_apt_t2089); _wr; }))) {
#line 1963 "src/mir.tr"
                            ({ TrStr _at_t2090 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot use '", 12LL)), (be->source))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' while it is exclusively (mut) borrowed by '", 45LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (be->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2090); _tr_str_release(_at_t2090); });
                        }
                        List_TrStr_free(uses);
                    }
                }
#line 1964 "src/mir.tr"
                si = (si + 1LL);
                _tr_str_release(invalid_desc);
                _tr_str_release(be_cp);
            }
#line 1965 "src/mir.tr"
            bn = (bn + 1LL);
        }
#line 1966 "src/mir.tr"
        k = (k + 1LL);
        List_bool_free(be_reach);
    }
#line 1967 "src/mir.tr"
    if ((mf->borrows->len < 2LL)) {
#line 1967 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        List_ptr_free_obj(live, _trdrop_LiveSet);
        return out;
    }
#line 1968 "src/mir.tr"
    long long i = 0LL;
#line 1969 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 1970 "src/mir.tr"
        BorrowEdge* bi = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 1971 "src/mir.tr"
        if (((bi->decl_block >= 0LL) && (bi->decl_block < mf->blocks->len))) {
#line 1972 "src/mir.tr"
            long long j = (i + 1LL);
#line 1973 "src/mir.tr"
            while ((j < mf->borrows->len)) {
#line 1974 "src/mir.tr"
                BorrowEdge* bj = ((BorrowEdge*)List_ptr_get(mf->borrows, j));
#line 1975 "src/mir.tr"
                if ((((bj->decl_block == bi->decl_block) && _tr_str_eqv((bi->source), (bj->source))) && (bi->is_exclusive || bj->is_exclusive))) {
#line 1976 "src/mir.tr"
                    MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi->decl_block));
#line 1977 "src/mir.tr"
                    long long pi = 0LL;
#line 1978 "src/mir.tr"
                    long long pj = 0LL;
#line 1979 "src/mir.tr"
                    long long bk = 0LL;
#line 1980 "src/mir.tr"
                    while ((bk < blk->stmts->len)) {
#line 1981 "src/mir.tr"
                        __auto_type _t2091 = (*((MirStmt*)List_ptr_get(blk->stmts, bk)));
                        if (_t2091.tag == MirStmt_MDeclare) {
                            __auto_type dn = _t2091.data.MDeclare.place;
#line 1983 "src/mir.tr"
                            if (_tr_str_eqv((dn), (bi->borrower))) {
#line 1983 "src/mir.tr"
                                pi = bk;
                            }
#line 1984 "src/mir.tr"
                            if (_tr_str_eqv((dn), (bj->borrower))) {
#line 1984 "src/mir.tr"
                                pj = bk;
                            }
                        } else if (1) {
                            __auto_type _ = _t2091;
                            /* pass */
                        }
#line 1986 "src/mir.tr"
                        bk = (bk + 1LL);
                    }
#line 1987 "src/mir.tr"
                    long long ui = ({ TrStr _apt_t2092 = _tr_str_retain(bi->borrower); __auto_type _wr = (last_use_in_block(blk, _apt_t2092)); _tr_str_release(_apt_t2092); _wr; });
#line 1988 "src/mir.tr"
                    long long uj = ({ TrStr _apt_t2093 = _tr_str_retain(bj->borrower); __auto_type _wr = (last_use_in_block(blk, _apt_t2093)); _tr_str_release(_apt_t2093); _wr; });
#line 1989 "src/mir.tr"
                    if ((ui < pi)) {
#line 1989 "src/mir.tr"
                        ui = pi;
                    }
#line 1990 "src/mir.tr"
                    if ((uj < pj)) {
#line 1990 "src/mir.tr"
                        uj = pj;
                    }
#line 1991 "src/mir.tr"
                    if (((pi <= uj) && (pj <= ui))) {
#line 1992 "src/mir.tr"
                        TrStr kind = _tr_str_lit_len("a mutable borrow", 16LL);
#line 1993 "src/mir.tr"
                        if ((!(bi->is_exclusive && bj->is_exclusive))) {
#line 1993 "src/mir.tr"
                            TrStr _strtmp_t2094 = _tr_str_lit_len("a mutable and a shared borrow", 29LL);
                            _tr_str_release(kind);
                            kind = _strtmp_t2094;
                        }
#line 1994 "src/mir.tr"
                        ({ TrStr _at_t2095 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (bi->borrower))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bj->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' are ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kind)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bi->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' that are live at the same time", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2095); _tr_str_release(_at_t2095); });
                        _tr_str_release(kind);
                    }
                } else if (((((bj->decl_block >= 0LL) && (bj->decl_block < mf->blocks->len)) && _tr_str_eqv((bi->source), (bj->source))) && (bi->is_exclusive || bj->is_exclusive))) {
#line 2000 "src/mir.tr"
                    if ((_borrow_live_at_creation(mf, live, bi, bj) || _borrow_live_at_creation(mf, live, bj, bi))) {
#line 2001 "src/mir.tr"
                        TrStr kind2 = _tr_str_lit_len("a mutable borrow", 16LL);
#line 2002 "src/mir.tr"
                        if ((!(bi->is_exclusive && bj->is_exclusive))) {
#line 2002 "src/mir.tr"
                            TrStr _strtmp_t2096 = _tr_str_lit_len("a mutable and a shared borrow", 29LL);
                            _tr_str_release(kind2);
                            kind2 = _strtmp_t2096;
                        }
#line 2003 "src/mir.tr"
                        ({ TrStr _at_t2097 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (bi->borrower))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bj->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' are ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (kind2)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (bi->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' that are live at the same time", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2097); _tr_str_release(_at_t2097); });
                        _tr_str_release(kind2);
                    }
                }
#line 2004 "src/mir.tr"
                j = (j + 1LL);
            }
        }
#line 2005 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2006 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_ptr_free_obj(live, _trdrop_LiveSet);
    return out;
}

__attribute__((hot)) List_TrStr* mir_shared_ref_param_violations(HirFunction* hf, TrMap* mutating_methods) {
#line 2013 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 2015 "src/mir.tr"
    List_TrStr* shps = (void*)List_TrStr_new();
#line 2016 "src/mir.tr"
    long long pi = 0LL;
#line 2017 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 2018 "src/mir.tr"
        AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 2019 "src/mir.tr"
        if ((pty->is_borrow && (!pty->is_mut_borrow))) {
#line 2020 "src/mir.tr"
            ({ TrStr _apt_t2098 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(shps, _apt_t2098); _tr_str_release(_apt_t2098); });
        }
#line 2021 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 2022 "src/mir.tr"
    if ((shps->len == 0LL)) {
#line 2022 "src/mir.tr"
        List_TrStr_free(shps);
        return out;
    }
#line 2023 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 2024 "src/mir.tr"
    long long sk = 0LL;
#line 2025 "src/mir.tr"
    while ((sk < shps->len)) {
#line 2026 "src/mir.tr"
        TrStr pn = List_TrStr_get(shps, sk);
#line 2027 "src/mir.tr"
        long long bn = 0LL;
#line 2028 "src/mir.tr"
        while ((bn < mf->blocks->len)) {
#line 2029 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 2030 "src/mir.tr"
            long long si = 0LL;
#line 2031 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 2032 "src/mir.tr"
                MirStmt* stmt = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 2033 "src/mir.tr"
                HirExpr* sval = ((HirExpr*)(0LL));
#line 2034 "src/mir.tr"
                TrStr desc = _tr_str_lit_len("", 0LL);
#line 2035 "src/mir.tr"
                __auto_type _t2099 = (*stmt);
                if (_t2099.tag == MirStmt_MAssign) {
                    __auto_type wp = _t2099.data.MAssign.place;
__auto_type wv = _t2099.data.MAssign.value;
#line 2037 "src/mir.tr"
                    sval = wv;
#line 2038 "src/mir.tr"
                    if (_tr_str_eqv((wp), (pn))) {
#line 2038 "src/mir.tr"
                        TrStr _strtmp_t2100 = _tr_str_lit_len("reassign", 8LL);
                        _tr_str_release(desc);
                        desc = _strtmp_t2100;
                    }
                } else if (_t2099.tag == MirStmt_MDeclare) {
                    __auto_type dv = _t2099.data.MDeclare.value;
                    sval = dv;
                } else if (_t2099.tag == MirStmt_MEval) {
                    __auto_type ev = _t2099.data.MEval.value;
                    sval = ev;
                }
#line 2041 "src/mir.tr"
                if ((_tr_str_eqv((desc), (_tr_str_lit_len("", 0LL))) && _is_mutating_call_on(sval, pn, mutating_methods, _tr_str_lit_len("", 0LL)))) {
#line 2042 "src/mir.tr"
                    TrStr _strtmp_t2101 = _tr_str_lit_len("call a mutating method on", 25LL);
                    _tr_str_release(desc);
                    desc = _strtmp_t2101;
                }
#line 2043 "src/mir.tr"
                if ((!_tr_str_eqv((desc), (_tr_str_lit_len("", 0LL))))) {
#line 2044 "src/mir.tr"
                    ({ TrStr _at_t2102 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot ", 7LL)), (desc))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" '", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2102); _tr_str_release(_at_t2102); });
                }
#line 2045 "src/mir.tr"
                si = (si + 1LL);
                _tr_str_release(desc);
            }
#line 2046 "src/mir.tr"
            bn = (bn + 1LL);
        }
#line 2047 "src/mir.tr"
        sk = (sk + 1LL);
        _tr_str_release(pn);
    }
#line 2048 "src/mir.tr"
    List_TrStr_free(shps);
    _tr_obj_release(mf, _trdrop_MirFunction);
    return out;
}

__attribute__((hot)) TrStr _b3_root_ident(HirExpr* e) {
#line 2055 "src/mir.tr"
    HirExpr* cur = e;
#line 2056 "src/mir.tr"
    long long guard = 0LL;
#line 2057 "src/mir.tr"
    while (((((unsigned long long)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 2058 "src/mir.tr"
        __auto_type _t2103 = (*cur);
        if (_t2103.tag == HirExpr_EIdent) {
            __auto_type n = _t2103.data.EIdent.name;
            TrStr _trret198 = _tr_str_retain(n);
            return _trret198;
        } else if (_t2103.tag == HirExpr_EPropAccess) {
            __auto_type o = _t2103.data.EPropAccess.obj;
            cur = o;
        } else if (_t2103.tag == HirExpr_EIndex) {
            __auto_type o = _t2103.data.EIndex.obj;
            cur = o;
        } else if (1) {
            __auto_type _ = _t2103;
            return _tr_str_lit_len("", 0LL);
        }
#line 2063 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 2064 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool _b3_is_plain_ident(HirExpr* e) {
#line 2067 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 2067 "src/mir.tr"
        return false;
    }
#line 2068 "src/mir.tr"
    __auto_type _t2104 = (*e);
    if (_t2104.tag == HirExpr_EIdent) {
        return true;
    } else if (1) {
        __auto_type _ = _t2104;
        return false;
    }
}

__attribute__((hot)) bool _b3_nested_mut_call(HirExpr* e, TrStr pn, TrMap* mm) {
#line 2073 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 2073 "src/mir.tr"
        return false;
    }
#line 2074 "src/mir.tr"
    __auto_type _t2105 = (*e);
    if (_t2105.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2105.data.EMethodCall.obj;
__auto_type method = _t2105.data.EMethodCall.method;
#line 2076 "src/mir.tr"
        if ((((unsigned long long)(obj)) == ((unsigned long long)(0LL)))) {
#line 2076 "src/mir.tr"
            return false;
        }
#line 2077 "src/mir.tr"
        if (_b3_is_plain_ident(obj)) {
#line 2077 "src/mir.tr"
            return false;
        }
#line 2078 "src/mir.tr"
        if (({ TrStr _cmpa_t2106 = (_b3_root_ident(obj)); TrStr _cmpb_t2107 = (pn); _Bool _cmpr_t2108 = !_tr_str_eqv(_cmpa_t2106, _cmpb_t2107); _tr_str_release(_cmpa_t2106); _cmpr_t2108; })) {
#line 2078 "src/mir.tr"
            return false;
        }
#line 2079 "src/mir.tr"
        TrStr tn = _tr_str_retain(hir_expr_type(obj)->name);
#line 2080 "src/mir.tr"
        if (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL))))) {
#line 2081 "src/mir.tr"
            bool _trret199 = (((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL))));
            _tr_str_release(tn);
            return _trret199;
        }
#line 2082 "src/mir.tr"
        bool _trret200 = ({ TrStr _dkt_t2109 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_contains(mm, _tr_strz(_dkt_t2109))); _tr_str_release(_dkt_t2109); _wr; });
        _tr_str_release(tn);
        return _trret200;
    } else if (1) {
        __auto_type _ = _t2105;
        return false;
    }
}

__attribute__((hot)) void _b3_block(HirBlock* b, TrStr pn, TrMap* mm, List_TrStr* out) {
#line 2086 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 2086 "src/mir.tr"
        return;
    }
#line 2087 "src/mir.tr"
    long long i = 0LL;
#line 2088 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 2089 "src/mir.tr"
        _b3_stmt(((HirStmt*)List_ptr_get(b->stmts, i)), pn, mm, out);
#line 2090 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_stmt(HirStmt* s, TrStr pn, TrMap* mm, List_TrStr* out) {
#line 2093 "src/mir.tr"
    if ((((unsigned long long)(s)) == ((unsigned long long)(0LL)))) {
#line 2093 "src/mir.tr"
        return;
    }
#line 2094 "src/mir.tr"
    __auto_type _t2110 = (*s);
    if (_t2110.tag == HirStmt_SAssign) {
        __auto_type tgt = _t2110.data.SAssign.target;
__auto_type val = _t2110.data.SAssign.val;
#line 2096 "src/mir.tr"
        if ((((((unsigned long long)(tgt)) != ((unsigned long long)(0LL))) && (!_b3_is_plain_ident(tgt))) && ({ TrStr _cmpa_t2111 = (_b3_root_ident(tgt)); TrStr _cmpb_t2112 = (pn); _Bool _cmpr_t2113 = _tr_str_eqv(_cmpa_t2111, _cmpb_t2112); _tr_str_release(_cmpa_t2111); _cmpr_t2113; }))) {
#line 2097 "src/mir.tr"
            ({ TrStr _at_t2114 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot assign through '", 23LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2114); _tr_str_release(_at_t2114); });
        } else if (_b3_nested_mut_call(val, pn, mm)) {
#line 2099 "src/mir.tr"
            ({ TrStr _at_t2115 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2115); _tr_str_release(_at_t2115); });
        }
    } else if (_t2110.tag == HirStmt_SExpr) {
        __auto_type e = _t2110.data.SExpr.expr;
#line 2101 "src/mir.tr"
        if (_b3_nested_mut_call(e, pn, mm)) {
#line 2102 "src/mir.tr"
            ({ TrStr _at_t2116 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2116); _tr_str_release(_at_t2116); });
        }
    } else if (_t2110.tag == HirStmt_SLet) {
        __auto_type v = _t2110.data.SLet.val;
#line 2104 "src/mir.tr"
        if (_b3_nested_mut_call(v, pn, mm)) {
#line 2105 "src/mir.tr"
            ({ TrStr _at_t2117 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2117); _tr_str_release(_at_t2117); });
        }
    } else if (_t2110.tag == HirStmt_SIf) {
        __auto_type tb = _t2110.data.SIf.then_b;
__auto_type eb = _t2110.data.SIf.else_b;
#line 2107 "src/mir.tr"
        _b3_block(tb, pn, mm, out);
#line 2108 "src/mir.tr"
        _b3_block(eb, pn, mm, out);
    } else if (_t2110.tag == HirStmt_SWhile) {
        __auto_type body = _t2110.data.SWhile.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2110.tag == HirStmt_SFor) {
        __auto_type body = _t2110.data.SFor.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2110.tag == HirStmt_SForUnpack) {
        __auto_type body = _t2110.data.SForUnpack.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2110.tag == HirStmt_SUnsafe) {
        __auto_type body = _t2110.data.SUnsafe.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2110.tag == HirStmt_SWith) {
        __auto_type body = _t2110.data.SWith.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2110.tag == HirStmt_SMatch) {
        __auto_type arms = _t2110.data.SMatch.arms;
#line 2115 "src/mir.tr"
        long long i = 0LL;
#line 2116 "src/mir.tr"
        while ((i < arms->len)) {
#line 2117 "src/mir.tr"
            _b3_block(((HirMatchArm*)List_ptr_get(arms, i))->body, pn, mm, out);
#line 2118 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2110.tag == HirStmt_STry) {
        __auto_type tb = _t2110.data.STry.try_body;
__auto_type catches = _t2110.data.STry.catches;
__auto_type fb = _t2110.data.STry.finally_b;
#line 2120 "src/mir.tr"
        _b3_block(tb, pn, mm, out);
#line 2121 "src/mir.tr"
        long long i = 0LL;
#line 2122 "src/mir.tr"
        while ((i < catches->len)) {
#line 2123 "src/mir.tr"
            _b3_block((*((HirCatchClause**)List_ptr_get(catches, i)))->body, pn, mm, out);
#line 2124 "src/mir.tr"
            i = (i + 1LL);
        }
#line 2125 "src/mir.tr"
        _b3_block(fb, pn, mm, out);
    } else if (_t2110.tag == HirStmt_SDefer) {
        __auto_type inner = _t2110.data.SDefer.stmt;
        _b3_stmt(inner, pn, mm, out);
    } else if (1) {
        __auto_type _ = _t2110;
        /* pass */
    }
}

__attribute__((hot)) bool _b3_pass_to_mut(HirExpr* e, TrStr pn, TrMap* sigs) {
#line 2131 "src/mir.tr"
    if ((((unsigned long long)(e)) == ((unsigned long long)(0LL)))) {
#line 2131 "src/mir.tr"
        return false;
    }
#line 2132 "src/mir.tr"
    __auto_type _t2118 = (*e);
    if (_t2118.tag == HirExpr_ECall) {
        __auto_type callee = _t2118.data.ECall.callee;
__auto_type args = _t2118.data.ECall.args;
#line 2134 "src/mir.tr"
        __auto_type _t2119 = (*callee);
        if (_t2119.tag == HirExpr_EIdent) {
            __auto_type fnm = _t2119.data.EIdent.name;
#line 2136 "src/mir.tr"
            if (_tr_dict_contains(sigs, _tr_strz(fnm))) {
#line 2137 "src/mir.tr"
                AstType* sg = ((AstType*)(uintptr_t)_tr_dict_get(sigs, _tr_strz(fnm)));
#line 2138 "src/mir.tr"
                long long k = 0LL;
#line 2139 "src/mir.tr"
                while (((k < args->len) && (k < (sg->args->len - 1LL)))) {
#line 2140 "src/mir.tr"
                    AstType** pt = ((AstType**)List_ptr_get(sg->args, k));
#line 2141 "src/mir.tr"
                    if (((((unsigned long long)(pt)) != ((unsigned long long)(0LL))) && (*pt)->is_mut_borrow)) {
#line 2142 "src/mir.tr"
                        __auto_type _t2120 = (*((HirExpr*)List_ptr_get(args, k)));
                        if (_t2120.tag == HirExpr_EIdent) {
                            __auto_type an = _t2120.data.EIdent.name;
#line 2144 "src/mir.tr"
                            if (_tr_str_eqv((an), (pn))) {
#line 2144 "src/mir.tr"
                                return true;
                            }
                        } else if (1) {
                            __auto_type _ = _t2120;
                            /* pass */
                        }
                    }
#line 2146 "src/mir.tr"
                    k = (k + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t2119;
            /* pass */
        }
#line 2148 "src/mir.tr"
        long long j = 0LL;
#line 2149 "src/mir.tr"
        while ((j < args->len)) {
#line 2150 "src/mir.tr"
            if (_b3_pass_to_mut(((HirExpr*)List_ptr_get(args, j)), pn, sigs)) {
#line 2150 "src/mir.tr"
                return true;
            }
#line 2151 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t2118;
        /* pass */
    }
#line 2153 "src/mir.tr"
    return false;
}

__attribute__((hot)) void _b3_stmt_pass(HirStmt* s, TrStr pn, TrMap* sigs, List_TrStr* out) {
#line 2156 "src/mir.tr"
    if ((((unsigned long long)(s)) == ((unsigned long long)(0LL)))) {
#line 2156 "src/mir.tr"
        return;
    }
#line 2157 "src/mir.tr"
    __auto_type _t2121 = (*s);
    if (_t2121.tag == HirStmt_SExpr) {
        __auto_type e = _t2121.data.SExpr.expr;
#line 2159 "src/mir.tr"
        if (_b3_pass_to_mut(e, pn, sigs)) {
#line 2159 "src/mir.tr"
            ({ TrStr _at_t2122 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2122); _tr_str_release(_at_t2122); });
        }
    } else if (_t2121.tag == HirStmt_SLet) {
        __auto_type v = _t2121.data.SLet.val;
#line 2161 "src/mir.tr"
        if (_b3_pass_to_mut(v, pn, sigs)) {
#line 2161 "src/mir.tr"
            ({ TrStr _at_t2123 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2123); _tr_str_release(_at_t2123); });
        }
    } else if (_t2121.tag == HirStmt_SAssign) {
        __auto_type v = _t2121.data.SAssign.val;
#line 2163 "src/mir.tr"
        if (_b3_pass_to_mut(v, pn, sigs)) {
#line 2163 "src/mir.tr"
            ({ TrStr _at_t2124 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2124); _tr_str_release(_at_t2124); });
        }
    } else if (_t2121.tag == HirStmt_SIf) {
        __auto_type tb = _t2121.data.SIf.then_b;
__auto_type eb = _t2121.data.SIf.else_b;
#line 2165 "src/mir.tr"
        _b3_block_pass(tb, pn, sigs, out);
#line 2166 "src/mir.tr"
        _b3_block_pass(eb, pn, sigs, out);
    } else if (_t2121.tag == HirStmt_SWhile) {
        __auto_type body = _t2121.data.SWhile.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2121.tag == HirStmt_SFor) {
        __auto_type body = _t2121.data.SFor.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2121.tag == HirStmt_SForUnpack) {
        __auto_type body = _t2121.data.SForUnpack.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2121.tag == HirStmt_SUnsafe) {
        __auto_type body = _t2121.data.SUnsafe.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2121.tag == HirStmt_SWith) {
        __auto_type body = _t2121.data.SWith.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2121.tag == HirStmt_SMatch) {
        __auto_type arms = _t2121.data.SMatch.arms;
#line 2173 "src/mir.tr"
        long long i = 0LL;
#line 2174 "src/mir.tr"
        while ((i < arms->len)) {
#line 2175 "src/mir.tr"
            _b3_block_pass(((HirMatchArm*)List_ptr_get(arms, i))->body, pn, sigs, out);
#line 2176 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2121.tag == HirStmt_STry) {
        __auto_type tb = _t2121.data.STry.try_body;
__auto_type catches = _t2121.data.STry.catches;
__auto_type fb = _t2121.data.STry.finally_b;
#line 2178 "src/mir.tr"
        _b3_block_pass(tb, pn, sigs, out);
#line 2179 "src/mir.tr"
        long long i = 0LL;
#line 2180 "src/mir.tr"
        while ((i < catches->len)) {
#line 2181 "src/mir.tr"
            _b3_block_pass((*((HirCatchClause**)List_ptr_get(catches, i)))->body, pn, sigs, out);
#line 2182 "src/mir.tr"
            i = (i + 1LL);
        }
#line 2183 "src/mir.tr"
        _b3_block_pass(fb, pn, sigs, out);
    } else if (1) {
        __auto_type _ = _t2121;
        /* pass */
    }
}

__attribute__((hot)) void _b3_block_pass(HirBlock* b, TrStr pn, TrMap* sigs, List_TrStr* out) {
#line 2187 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 2187 "src/mir.tr"
        return;
    }
#line 2188 "src/mir.tr"
    long long i = 0LL;
#line 2189 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 2190 "src/mir.tr"
        _b3_stmt_pass(((HirStmt*)List_ptr_get(b->stmts, i)), pn, sigs, out);
#line 2191 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_aliases(HirBlock* b, List_TrStr* names) {
#line 2196 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 2196 "src/mir.tr"
        return;
    }
#line 2197 "src/mir.tr"
    long long i = 0LL;
#line 2198 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 2199 "src/mir.tr"
        __auto_type _t2125 = (*((HirStmt*)List_ptr_get(b->stmts, i)));
        if (_t2125.tag == HirStmt_SLet) {
            __auto_type ln = _t2125.data.SLet.name;
__auto_type lv = _t2125.data.SLet.val;
#line 2201 "src/mir.tr"
            if ((((unsigned long long)(lv)) != ((unsigned long long)(0LL)))) {
#line 2202 "src/mir.tr"
                __auto_type _t2126 = (*lv);
                if (_t2126.tag == HirExpr_EIdent) {
                    __auto_type src = _t2126.data.EIdent.name;
#line 2204 "src/mir.tr"
                    long long k = 0LL;
#line 2205 "src/mir.tr"
                    bool known = false;
#line 2206 "src/mir.tr"
                    bool already = false;
#line 2207 "src/mir.tr"
                    while ((k < names->len)) {
#line 2208 "src/mir.tr"
                        if (({ TrStr _cmpa_t2127 = (List_TrStr_get(names, k)); TrStr _cmpb_t2128 = (src); _Bool _cmpr_t2129 = _tr_str_eqv(_cmpa_t2127, _cmpb_t2128); _tr_str_release(_cmpa_t2127); _cmpr_t2129; })) {
#line 2208 "src/mir.tr"
                            known = true;
                        }
#line 2209 "src/mir.tr"
                        if (({ TrStr _cmpa_t2130 = (List_TrStr_get(names, k)); TrStr _cmpb_t2131 = (ln); _Bool _cmpr_t2132 = _tr_str_eqv(_cmpa_t2130, _cmpb_t2131); _tr_str_release(_cmpa_t2130); _cmpr_t2132; })) {
#line 2209 "src/mir.tr"
                            already = true;
                        }
#line 2210 "src/mir.tr"
                        k = (k + 1LL);
                    }
#line 2211 "src/mir.tr"
                    if ((known && (!already))) {
#line 2211 "src/mir.tr"
                        List_TrStr_append(names, ln);
                    }
                } else if (1) {
                    __auto_type _ = _t2126;
                    /* pass */
                }
            }
        } else if (_t2125.tag == HirStmt_SIf) {
            __auto_type tb = _t2125.data.SIf.then_b;
__auto_type eb = _t2125.data.SIf.else_b;
#line 2214 "src/mir.tr"
            _b3_aliases(tb, names);
#line 2215 "src/mir.tr"
            _b3_aliases(eb, names);
        } else if (_t2125.tag == HirStmt_SWhile) {
            __auto_type body = _t2125.data.SWhile.body;
            _b3_aliases(body, names);
        } else if (_t2125.tag == HirStmt_SFor) {
            __auto_type body = _t2125.data.SFor.body;
            _b3_aliases(body, names);
        } else if (1) {
            __auto_type _ = _t2125;
            /* pass */
        }
#line 2219 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_alias_mut(HirBlock* b, TrStr an, TrMap* mm, List_TrStr* out, TrStr pn) {
#line 2223 "src/mir.tr"
    if ((((unsigned long long)(b)) == ((unsigned long long)(0LL)))) {
#line 2223 "src/mir.tr"
        return;
    }
#line 2224 "src/mir.tr"
    long long i = 0LL;
#line 2225 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 2226 "src/mir.tr"
        HirStmt* st = ((HirStmt*)List_ptr_get(b->stmts, i));
#line 2227 "src/mir.tr"
        HirExpr* ev = ((HirExpr*)(0LL));
#line 2228 "src/mir.tr"
        __auto_type _t2133 = (*st);
        if (_t2133.tag == HirStmt_SExpr) {
            __auto_type e = _t2133.data.SExpr.expr;
            ev = e;
        } else if (_t2133.tag == HirStmt_SLet) {
            __auto_type lv = _t2133.data.SLet.val;
            ev = lv;
        } else if (_t2133.tag == HirStmt_SAssign) {
            __auto_type av = _t2133.data.SAssign.val;
            ev = av;
        } else if (_t2133.tag == HirStmt_SIf) {
            __auto_type tb = _t2133.data.SIf.then_b;
__auto_type eb = _t2133.data.SIf.else_b;
#line 2233 "src/mir.tr"
            _b3_alias_mut(tb, an, mm, out, pn);
#line 2234 "src/mir.tr"
            _b3_alias_mut(eb, an, mm, out, pn);
        } else if (_t2133.tag == HirStmt_SWhile) {
            __auto_type body = _t2133.data.SWhile.body;
            _b3_alias_mut(body, an, mm, out, pn);
        } else if (_t2133.tag == HirStmt_SFor) {
            __auto_type body = _t2133.data.SFor.body;
            _b3_alias_mut(body, an, mm, out, pn);
        } else if (1) {
            __auto_type _ = _t2133;
            /* pass */
        }
#line 2238 "src/mir.tr"
        if (_is_mutating_call_on(ev, an, mm, _tr_str_lit_len("", 0LL))) {
#line 2239 "src/mir.tr"
            ({ TrStr _at_t2134 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on '", 34LL)), (an))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("', an alias of '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' — '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("' is a SHARED `ref` parameter (read-only)", 41LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2134); _tr_str_release(_at_t2134); });
        }
#line 2240 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) List_TrStr* mir_shared_ref_param_field_writes(HirFunction* hf, TrMap* mm, TrMap* sigs) {
#line 2243 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 2244 "src/mir.tr"
    long long pi = 0LL;
#line 2245 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 2246 "src/mir.tr"
        AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 2247 "src/mir.tr"
        if ((pty->is_borrow && (!pty->is_mut_borrow))) {
#line 2248 "src/mir.tr"
            TrStr pn = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name);
#line 2249 "src/mir.tr"
            _b3_block(hf->body, pn, mm, out);
#line 2250 "src/mir.tr"
            List_TrStr* names = (void*)List_TrStr_new();
#line 2251 "src/mir.tr"
            List_TrStr_append(names, pn);
#line 2252 "src/mir.tr"
            _b3_aliases(hf->body, names);
#line 2253 "src/mir.tr"
            long long ni = 0LL;
#line 2254 "src/mir.tr"
            while ((ni < names->len)) {
#line 2255 "src/mir.tr"
                ({ __auto_type _ord_t2136 = (hf->body); TrStr _at_t2135 = (List_TrStr_get(names, ni)); _b3_block_pass(_ord_t2136, _at_t2135, sigs, out); _tr_str_release(_at_t2135); });
#line 2256 "src/mir.tr"
                if ((ni > 0LL)) {
#line 2256 "src/mir.tr"
                    ({ __auto_type _ord_t2138 = (hf->body); TrStr _at_t2137 = (List_TrStr_get(names, ni)); _b3_alias_mut(_ord_t2138, _at_t2137, mm, out, pn); _tr_str_release(_at_t2137); });
                }
#line 2257 "src/mir.tr"
                ni = (ni + 1LL);
            }
            _tr_str_release(pn);
            List_TrStr_free(names);
        }
#line 2258 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 2259 "src/mir.tr"
    return out;
}

__attribute__((hot)) List_ptr* mir_if_drop_plan(HirFunction* hf) {
#line 2262 "src/mir.tr"
    List_ptr* out = (void*)List_ptr_new();
#line 2263 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 2264 "src/mir.tr"
    if ((!mf->complete)) {
#line 2264 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 2265 "src/mir.tr"
    if ((mf->if_bodies->len == 0LL)) {
#line 2265 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 2266 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 2267 "src/mir.tr"
    List_ptr* drops = compute_drops(mf, live);
#line 2273 "src/mir.tr"
    long long bi = 0LL;
#line 2274 "src/mir.tr"
    while ((bi < mf->blocks->len)) {
#line 2275 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 2276 "src/mir.tr"
        if (((((unsigned long long)(blk->hir_block)) != ((unsigned long long)(0LL))) && is_if_body(mf, blk->hir_block))) {
#line 2277 "src/mir.tr"
            LiveSet* dd = ((LiveSet*)List_ptr_get(drops, blk->id));
#line 2278 "src/mir.tr"
            long long pi = 0LL;
#line 2279 "src/mir.tr"
            while ((pi < dd->items->len)) {
#line 2280 "src/mir.tr"
                DropSite* site = site_for(out, blk->hir_block);
#line 2281 "src/mir.tr"
                ({ __auto_type _ord_t2140 = (site->places); TrStr _at_t2139 = (List_TrStr_get(dd->items, pi)); set_add(_ord_t2140, _at_t2139); _tr_str_release(_at_t2139); });
#line 2282 "src/mir.tr"
                pi = (pi + 1LL);
            }
        }
#line 2283 "src/mir.tr"
        bi = (bi + 1LL);
    }
#line 2284 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_ptr_free_obj(drops, _trdrop_LiveSet);
    List_ptr_free_obj(live, _trdrop_LiveSet);
    return out;
}

__attribute__((hot)) TrStr set_str(List_TrStr* v) {
#line 2287 "src/mir.tr"
    TrStr s = _tr_str_lit_len("{", 1LL);
#line 2288 "src/mir.tr"
    long long i = 0LL;
#line 2289 "src/mir.tr"
    while ((i < v->len)) {
#line 2290 "src/mir.tr"
        if ((i > 0LL)) {
#line 2290 "src/mir.tr"
            TrStr _strtmp_t2142 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t2142;
        }
#line 2291 "src/mir.tr"
        TrStr _strtmp_t2144 = ({ TrStr _tr_cr = (List_TrStr_get(v, i)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t2144;
#line 2292 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2293 "src/mir.tr"
    TrStr _trret201 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
    _tr_str_release(s);
    return _trret201;
}

__attribute__((hot)) TrStr term_str(MirTerm* t) {
#line 2297 "src/mir.tr"
    __auto_type _t2145 = (*t);
    if (_t2145.tag == MirTerm_TGoto) {
        __auto_type n = _t2145.data.TGoto.target;
        return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(n)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("goto bb", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t2145.tag == MirTerm_TBranch) {
        __auto_type tt = _t2145.data.TBranch.t;
__auto_type ee = _t2145.data.TBranch.e;
        return ({ __auto_type _ord_t2146 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("branch <cond> ? bb", 18LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" : bb", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t2146); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ee)))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t2145.tag == MirTerm_TReturn) {
        __auto_type _ = _t2145.data.TReturn.value;
        return _tr_str_lit_len("return <expr>", 13LL);
    } else if (_t2145.tag == MirTerm_TReturnVoid) {
        return _tr_str_lit_len("return", 6LL);
    } else if (_t2145.tag == MirTerm_TUnset) {
        return _tr_str_lit_len("<unset>", 7LL);
    }
#line 2303 "src/mir.tr"
    return _tr_str_lit_len("<?>", 3LL);
}

__attribute__((hot)) TrStr stmt_str(MirStmt* s) {
#line 2306 "src/mir.tr"
    __auto_type _t2147 = (*s);
    if (_t2147.tag == MirStmt_MDeclare) {
        __auto_type p = _t2147.data.MDeclare.place;
        TrStr _trret202 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("let ", 4LL)), (p))); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len(" = <expr>", 9LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret202;
    } else if (_t2147.tag == MirStmt_MAssign) {
        __auto_type p = _t2147.data.MAssign.place;
        TrStr _trret203 = _tr_strx_concatv((p), (_tr_str_lit_len(" = <expr>", 9LL)));
        return _trret203;
    } else if (_t2147.tag == MirStmt_MEval) {
        __auto_type _ = _t2147.data.MEval.value;
        return _tr_str_lit_len("eval <expr>", 11LL);
    }
#line 2310 "src/mir.tr"
    return _tr_str_lit_len("<?>", 3LL);
}

__attribute__((hot)) TrStr dump_mir(MirProgram* mp) {
#line 2313 "src/mir.tr"
    TrStr out = _tr_str_lit_len("", 0LL);
#line 2314 "src/mir.tr"
    long long fi = 0LL;
#line 2315 "src/mir.tr"
    while ((fi < mp->functions->len)) {
#line 2316 "src/mir.tr"
        MirFunction* f = ((MirFunction*)List_ptr_get(mp->functions, fi));
#line 2317 "src/mir.tr"
        TrStr tag = _tr_str_lit_len(" [complete]", 11LL);
#line 2318 "src/mir.tr"
        if ((!f->complete)) {
#line 2318 "src/mir.tr"
            TrStr _strtmp_t2148 = _tr_str_lit_len(" [INCOMPLETE - falls back to HIR]", 33LL);
            _tr_str_release(tag);
            tag = _strtmp_t2148;
        }
#line 2319 "src/mir.tr"
        if ((!_tr_str_eqv((f->unchecked), (_tr_str_lit_len("", 0LL))))) {
#line 2319 "src/mir.tr"
            ({ TrStr _ap_t2149 = (_tr_str_lit_len(" [UNCHECKED: ", 13LL)); TrStr _ap_t2150 = (f->unchecked); TrStr _ap_t2151 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&tag, _ap_t2149); _tr_str_append(&tag, _ap_t2150); _tr_str_append(&tag, _ap_t2151); });
        }
#line 2320 "src/mir.tr"
        ({ TrStr _ap_t2152 = (_tr_str_lit_len("fn ", 3LL)); TrStr _ap_t2153 = (f->name); TrStr _ap_t2154 = (_tr_str_lit_len("(", 1LL)); TrStr _ap_t2155 = (_tr_str_wrap(_tr_int_to_str((long long)(f->params->len)))); TrStr _ap_t2156 = (_tr_str_lit_len(" params), ", 10LL)); TrStr _ap_t2157 = (_tr_str_wrap(_tr_int_to_str((long long)(f->blocks->len)))); TrStr _ap_t2158 = (_tr_str_lit_len(" blocks", 7LL)); TrStr _ap_t2159 = (tag); TrStr _ap_t2160 = (_tr_str_lit_len(":\n", 2LL)); _tr_str_append(&out, _ap_t2152); _tr_str_append(&out, _ap_t2153); _tr_str_append(&out, _ap_t2154); _tr_str_append(&out, _ap_t2155); _tr_str_append(&out, _ap_t2156); _tr_str_append(&out, _ap_t2157); _tr_str_append(&out, _ap_t2158); _tr_str_append(&out, _ap_t2159); _tr_str_append(&out, _ap_t2160); _tr_str_release(_ap_t2155); _tr_str_release(_ap_t2157); });
#line 2321 "src/mir.tr"
        List_ptr* live = compute_liveness(f);
#line 2322 "src/mir.tr"
        List_ptr* drops = compute_drops(f, live);
#line 2324 "src/mir.tr"
        if ((f->borrows->len > 0LL)) {
#line 2325 "src/mir.tr"
            List_bool* outl = compute_borrow_outlives(f, live);
#line 2326 "src/mir.tr"
            long long ei = 0LL;
#line 2327 "src/mir.tr"
            while ((ei < f->borrows->len)) {
#line 2328 "src/mir.tr"
                BorrowEdge* ed = ((BorrowEdge*)List_ptr_get(f->borrows, ei));
#line 2329 "src/mir.tr"
                TrStr verdict = _tr_str_lit_len("NEEDS-EXTENSION", 15LL);
#line 2330 "src/mir.tr"
                if (List_bool_get(outl, ei)) {
#line 2330 "src/mir.tr"
                    TrStr _strtmp_t2161 = _tr_str_lit_len("PROVEN", 6LL);
                    _tr_str_release(verdict);
                    verdict = _strtmp_t2161;
                }
#line 2331 "src/mir.tr"
                ({ TrStr _ap_t2162 = (_tr_str_lit_len("  ; borrow ", 11LL)); TrStr _ap_t2163 = (ed->borrower); TrStr _ap_t2164 = (_tr_str_lit_len(" <- ", 4LL)); TrStr _ap_t2165 = (ed->source); TrStr _ap_t2166 = (_tr_str_lit_len(" : ", 3LL)); TrStr _ap_t2167 = (verdict); TrStr _ap_t2168 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t2162); _tr_str_append(&out, _ap_t2163); _tr_str_append(&out, _ap_t2164); _tr_str_append(&out, _ap_t2165); _tr_str_append(&out, _ap_t2166); _tr_str_append(&out, _ap_t2167); _tr_str_append(&out, _ap_t2168); });
#line 2332 "src/mir.tr"
                ei = (ei + 1LL);
                _tr_str_release(verdict);
            }
            List_bool_free(outl);
        }
#line 2333 "src/mir.tr"
        long long bi = 0LL;
#line 2334 "src/mir.tr"
        while ((bi < f->blocks->len)) {
#line 2335 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(f->blocks, bi));
#line 2336 "src/mir.tr"
            ({ TrStr _ap_t2169 = (_tr_str_lit_len("  bb", 4LL)); TrStr _ap_t2170 = (_tr_str_wrap(_tr_int_to_str((long long)(blk->id)))); TrStr _ap_t2171 = (_tr_str_lit_len(":\n", 2LL)); _tr_str_append(&out, _ap_t2169); _tr_str_append(&out, _ap_t2170); _tr_str_append(&out, _ap_t2171); _tr_str_release(_ap_t2170); });
#line 2337 "src/mir.tr"
            long long si = 0LL;
#line 2338 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 2339 "src/mir.tr"
                ({ TrStr _ap_t2172 = (_tr_str_lit_len("    ", 4LL)); TrStr _ap_t2173 = (stmt_str(((MirStmt*)List_ptr_get(blk->stmts, si)))); TrStr _ap_t2174 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t2172); _tr_str_append(&out, _ap_t2173); _tr_str_append(&out, _ap_t2174); _tr_str_release(_ap_t2173); });
#line 2340 "src/mir.tr"
                si = (si + 1LL);
            }
#line 2341 "src/mir.tr"
            ({ TrStr _ap_t2175 = (_tr_str_lit_len("    ", 4LL)); TrStr _ap_t2176 = (term_str(blk->term)); TrStr _ap_t2177 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t2175); _tr_str_append(&out, _ap_t2176); _tr_str_append(&out, _ap_t2177); _tr_str_release(_ap_t2176); });
#line 2342 "src/mir.tr"
            TrStr _strtmp_t2181 = ({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((out), (_tr_str_lit_len("    ; live_out ", 15LL)))); TrStr _tr_cr = (set_str(((LiveSet*)List_ptr_get(live, blk->id))->items)); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv(_tr_cl, (_tr_str_lit_len("\n", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(out);
            out = _strtmp_t2181;
#line 2343 "src/mir.tr"
            ({ TrStr _ap_t2182 = (_tr_str_lit_len("    ; drop ", 11LL)); TrStr _ap_t2183 = (set_str(((LiveSet*)List_ptr_get(drops, blk->id))->items)); TrStr _ap_t2184 = (_tr_str_lit_len("\n", 1LL)); _tr_str_append(&out, _ap_t2182); _tr_str_append(&out, _ap_t2183); _tr_str_append(&out, _ap_t2184); _tr_str_release(_ap_t2183); });
#line 2344 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 2345 "src/mir.tr"
        fi = (fi + 1LL);
        _tr_str_release(tag);
        List_ptr_free_obj(drops, _trdrop_LiveSet);
        List_ptr_free_obj(live, _trdrop_LiveSet);
    }
#line 2346 "src/mir.tr"
    TrStr _trret204 = _tr_str_retain(out);
    _tr_str_release(out);
    return _trret204;
}

