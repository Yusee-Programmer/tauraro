#include "tauraro_types.h"

TrStr _pl_root(HirExpr* e);
TrStr _pl_path(HirExpr* e);
TrStr _pl_index_seg(HirExpr* ix);
bool _ix_loop_active(MirBuilder* b, TrStr n);
TrStr _ix_name_key(MirBuilder* b, TrStr n);
TrStr _pl_index_key_b(MirBuilder* b, HirExpr* ix);
TrStr _pl_index_seg_b(MirBuilder* b, HirExpr* ix);
TrStr _pl_path_b(MirBuilder* b, HirExpr* e);
TrStr _pl_path_bl(MirBuilder* b, HirExpr* e);
void _ix_range_facts(MirBuilder* b, TrStr v, HirExpr* it);
void _ix_cond_facts(MirBuilder* b, HirExpr* c, bool want);
bool _pl_sym_distinct(TrStr a, TrStr b);
bool _pl_seg_may_alias(TrStr a, TrStr b);
bool _pl_overlap(TrStr a, TrStr b);
bool _is_mutating_call_on(HirExpr* val, TrStr source, TrMap* mm, TrStr bpath);
void _ix_count(MirBuilder* b, TrStr n);
void _ix_scan(MirBuilder* b, HirBlock* hb);
void _ix_scan_stmt(MirBuilder* b, HirStmt* sp);
HirStmt _raise_view(HirStmt s);
bool _ix_block_exits(HirBlock* hb);
void lower_enclosing_finallies(MirBuilder* b, long long min_loop_depth);
bool _expr_has_cf(HirExpr* e);
void _lower_pat_bindings(MirBuilder* b, Pattern pat, HirExpr* subj);
void lower_try_total(MirBuilder* b, HirBlock* try_body, List_ptr* catches, HirBlock* finally_b);
void lower_expr_effects(MirBuilder* b, HirExpr* e);
bool _needs_anf_temp(HirExpr* e);
void _anf_bind_operand(MirBuilder* b, HirExpr* e);
void anf_lower_children(MirBuilder* b, HirExpr* e);
void lower_stmts(MirBuilder* b, HirBlock* hb);
void lower_defers(MirBuilder* b);
MirFunction* lower_function_ex(HirFunction* hf, bool total_mode);
bool set_contains(List_TrStr* v, TrStr s);
bool set_add(List_TrStr* v, TrStr s);
void collect_uses(HirExpr* e, List_TrStr* out);
void collect_raw_borrows(HirExpr* e, LiveSet* out);
void add_exposed_ex(HirExpr* e, List_TrStr* gen, List_TrStr* kill, bool total_mode);
void block_use_def_ex(MirBlock* blk, List_TrStr* gen, List_TrStr* kill, bool total_mode);
void block_succs(MirBlock* blk, List_i64* out);
void collect_moves(HirExpr* e, List_TrStr* out);
void collect_moves_ex(HirExpr* e, List_TrStr* out, bool total_mode);
bool is_free_fn(TrStr n);
TrStr free_target(HirExpr* arg);
void collect_frees(HirExpr* e, List_TrStr* out);
void block_gen_own(MirBlock* blk, List_TrStr* out);
void block_moves(MirBlock* blk, List_TrStr* out);
void block_moves_ex(MirBlock* blk, List_TrStr* out, bool total_mode);
void preds_of(MirFunction* mf, long long b, List_i64* out);
long long last_use_in_block(MirBlock* blk, TrStr name);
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
bool _mir_is_value_elem_read(HirExpr* e, TrStr nm);
bool _mir_only_value_reads(HirExpr* e, TrStr nm);
bool _mir_expr_consumes_name(HirExpr* e, TrStr nm, TrMap* consumes);
bool _mir_fn_consumes_param(MirFunction* f, TrStr pname, TrMap* consumes);
bool _mir_ret_expr_owned(HirExpr* e, TrMap* returns_owned);
bool _is_scalar_tyname(TrStr tn);
bool _is_rc_ty(AstType* ty);
bool _is_raii_ty(AstType* ty);
List_bool* _perceus_reachable(MirFunction* mf);
bool _is_storing_method(TrStr m);
void _perceus_add_edge_drop(PerceusFunction* pf, long long from_bb, long long to_bb, bool is_err, TrStr place);
bool _take_one_dup(List_TrStr* buf, TrStr name);

__attribute__((malloc,returns_nonnull,hot)) MirProgram* MirProgram_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 592 "src/mir.tr"
    MirProgram* p = ((MirProgram*)_tr_obj_alloc(sizeof(MirProgram)));
#line 593 "src/mir.tr"
    { void* _cfn_t2463 = (void*)((void*)List_ptr_new()); void* _cfo_t2463 = (void*)(p->functions); p->functions = (List_ptr*)_cfn_t2463; _tr_ar_coll(_cfo_t2463, ({ static const _TrDropDesc _tdd_t2461 = {_TR_DK_OBJ, 0, _trdrop_MirFunction}; static const _TrDropDesc _tdd_t2462 = {_TR_DK_LIST_PTR, &_tdd_t2461, 0}; &_tdd_t2462; })); }
#line 594 "src/mir.tr"
    return p;
}

__attribute__((malloc,returns_nonnull,hot)) MirBuilder* MirBuilder_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 456 "src/mir.tr"
    MirBuilder* b = ((MirBuilder*)_tr_obj_alloc(sizeof(MirBuilder)));
#line 457 "src/mir.tr"
    { void* _cfn_t2466 = (void*)((void*)List_ptr_new()); void* _cfo_t2466 = (void*)(b->blocks); b->blocks = (List_ptr*)_cfn_t2466; _tr_ar_coll(_cfo_t2466, ({ static const _TrDropDesc _tdd_t2464 = {_TR_DK_OBJ, 0, _trdrop_MirBlock}; static const _TrDropDesc _tdd_t2465 = {_TR_DK_LIST_PTR, &_tdd_t2464, 0}; &_tdd_t2465; })); }
#line 458 "src/mir.tr"
    b->cur = (-1LL);
#line 459 "src/mir.tr"
    b->complete = true;
#line 460 "src/mir.tr"
    b->in_unsafe = 0LL;
#line 461 "src/mir.tr"
    LiveSet* _cltmp_t2467 = LiveSet_init();
    _tr_obj_release(b->unsafe_pinned, _trdrop_LiveSet);
    b->unsafe_pinned = _cltmp_t2467;
#line 462 "src/mir.tr"
    { void* _cfn_t2469 = (void*)((void*)List_i64_new()); void* _cfo_t2469 = (void*)(b->loop_continue); b->loop_continue = (List_i64*)_cfn_t2469; _tr_ar_coll(_cfo_t2469, ({ static const _TrDropDesc _tdd_t2468 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2468; })); }
#line 463 "src/mir.tr"
    { void* _cfn_t2471 = (void*)((void*)List_i64_new()); void* _cfo_t2471 = (void*)(b->loop_break); b->loop_break = (List_i64*)_cfn_t2471; _tr_ar_coll(_cfo_t2471, ({ static const _TrDropDesc _tdd_t2470 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2470; })); }
#line 464 "src/mir.tr"
    { void* _cfn_t2474 = (void*)((void*)List_ptr_new()); void* _cfo_t2474 = (void*)(b->borrows); b->borrows = (List_ptr*)_cfn_t2474; _tr_ar_coll(_cfo_t2474, ({ static const _TrDropDesc _tdd_t2472 = {_TR_DK_OBJ, 0, _trdrop_BorrowEdge}; static const _TrDropDesc _tdd_t2473 = {_TR_DK_LIST_PTR, &_tdd_t2472, 0}; &_tdd_t2473; })); }
#line 465 "src/mir.tr"
    { void* _cfn_t2477 = (void*)((void*)List_ptr_new()); void* _cfo_t2477 = (void*)(b->pwrites); b->pwrites = (List_ptr*)_cfn_t2477; _tr_ar_coll(_cfo_t2477, ({ static const _TrDropDesc _tdd_t2475 = {_TR_DK_OBJ, 0, _trdrop_PWrite}; static const _TrDropDesc _tdd_t2476 = {_TR_DK_LIST_PTR, &_tdd_t2475, 0}; &_tdd_t2476; })); }
#line 466 "src/mir.tr"
    { void* _cfn_t2479 = (void*)((void*)List_ptr_new()); void* _cfo_t2479 = (void*)(b->defers); b->defers = (List_ptr*)_cfn_t2479; _tr_ar_coll(_cfo_t2479, ({ static const _TrDropDesc _tdd_t2478 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t2478; })); }
#line 467 "src/mir.tr"
    b->in_defer = 0LL;
#line 468 "src/mir.tr"
    { void* _cfn_t2481 = (void*)((void*)List_i64_new()); void* _cfo_t2481 = (void*)(b->try_catch_targets); b->try_catch_targets = (List_i64*)_cfn_t2481; _tr_ar_coll(_cfo_t2481, ({ static const _TrDropDesc _tdd_t2480 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2480; })); }
#line 469 "src/mir.tr"
    { void* _cfn_t2484 = (void*)((void*)List_ptr_new()); void* _cfo_t2484 = (void*)(b->try_finally_blocks); b->try_finally_blocks = (List_ptr*)_cfn_t2484; _tr_ar_coll(_cfo_t2484, ({ static const _TrDropDesc _tdd_t2482 = {_TR_DK_OBJ, 0, _trdrop_HirBlock}; static const _TrDropDesc _tdd_t2483 = {_TR_DK_LIST_PTR, &_tdd_t2482, 0}; &_tdd_t2483; })); }
#line 470 "src/mir.tr"
    { void* _cfn_t2486 = (void*)((void*)List_i64_new()); void* _cfo_t2486 = (void*)(b->try_loop_depth); b->try_loop_depth = (List_i64*)_cfn_t2486; _tr_ar_coll(_cfo_t2486, ({ static const _TrDropDesc _tdd_t2485 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2485; })); }
#line 471 "src/mir.tr"
    b->in_finally = 0LL;
#line 472 "src/mir.tr"
    b->anf_count = 0LL;
#line 473 "src/mir.tr"
    TrStr _sfo_t2487 = b->unchecked;
    b->unchecked = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2487);
#line 474 "src/mir.tr"
    b->total = true;
#line 475 "src/mir.tr"
    TrStr _sfo_t2488 = b->non_total_reason;
    b->non_total_reason = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2488);
#line 476 "src/mir.tr"
    b->total_mode = false;
#line 477 "src/mir.tr"
    { void* _cfn_t2490 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2490 = (void*)(b->place_rc); b->place_rc = (TrMap*)_cfn_t2490; _tr_ar_coll(_cfo_t2490, ({ static const _TrDropDesc _tdd_t2489 = {_TR_DK_DICT, 0, 0}; &_tdd_t2489; })); }
#line 478 "src/mir.tr"
    LiveSet* _cltmp_t2491 = LiveSet_init();
    _tr_obj_release(b->raii_pinned, _trdrop_LiveSet);
    b->raii_pinned = _cltmp_t2491;
#line 479 "src/mir.tr"
    { void* _cfn_t2494 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2494 = (void*)(b->ix_canon); b->ix_canon = (TrMap*)_cfn_t2494; _tr_ar_coll(_cfo_t2494, ({ static const _TrDropDesc _tdd_t2492 = {_TR_DK_STRBOX, 0, 0}; static const _TrDropDesc _tdd_t2493 = {_TR_DK_DICT, &_tdd_t2492, 0}; &_tdd_t2493; })); }
#line 480 "src/mir.tr"
    { void* _cfn_t2496 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2496 = (void*)(b->ix_stable); b->ix_stable = (TrMap*)_cfn_t2496; _tr_ar_coll(_cfo_t2496, ({ static const _TrDropDesc _tdd_t2495 = {_TR_DK_DICT, 0, 0}; &_tdd_t2495; })); }
#line 481 "src/mir.tr"
    { void* _cfn_t2498 = (void*)((void*)List_TrStr_new()); void* _cfo_t2498 = (void*)(b->ix_facts); b->ix_facts = (List_TrStr*)_cfn_t2498; _tr_ar_coll(_cfo_t2498, ({ static const _TrDropDesc _tdd_t2497 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2497; })); }
#line 482 "src/mir.tr"
    b->ix_off = 0LL;
#line 483 "src/mir.tr"
    { void* _cfn_t2500 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2500 = (void*)(b->ix_loopvar); b->ix_loopvar = (TrMap*)_cfn_t2500; _tr_ar_coll(_cfo_t2500, ({ static const _TrDropDesc _tdd_t2499 = {_TR_DK_DICT, 0, 0}; &_tdd_t2499; })); }
#line 484 "src/mir.tr"
    { void* _cfn_t2502 = (void*)(_tr_dict_new(8LL)); void* _cfo_t2502 = (void*)(b->ix_act); b->ix_act = (TrMap*)_cfn_t2502; _tr_ar_coll(_cfo_t2502, ({ static const _TrDropDesc _tdd_t2501 = {_TR_DK_DICT, 0, 0}; &_tdd_t2501; })); }
#line 485 "src/mir.tr"
    b->ix_loop_ok = 0LL;
#line 486 "src/mir.tr"
    return b;
}

__attribute__((hot)) void MirBuilder_mark_unchecked(MirBuilder* self, TrStr kind) {
#line 489 "src/mir.tr"
    if (_tr_str_eqv((self->unchecked), (_tr_str_lit_len("", 0LL)))) {
#line 489 "src/mir.tr"
        TrStr _sfo_t2503 = self->unchecked;
        self->unchecked = _tr_str_retain(kind);
        _tr_str_release(_sfo_t2503);
    }
}

__attribute__((hot)) void MirBuilder_mark_non_total(MirBuilder* self, TrStr reason) {
#line 492 "src/mir.tr"
    self->total = false;
#line 493 "src/mir.tr"
    if (_tr_str_eqv((self->non_total_reason), (_tr_str_lit_len("", 0LL)))) {
#line 493 "src/mir.tr"
        TrStr _sfo_t2504 = self->non_total_reason;
        self->non_total_reason = _tr_str_retain(reason);
        _tr_str_release(_sfo_t2504);
    }
}

__attribute__((hot)) TrStr MirBuilder_new_anf_tmp(MirBuilder* self) {
#line 496 "src/mir.tr"
    long long id = self->anf_count;
#line 497 "src/mir.tr"
    self->anf_count = (self->anf_count + 1LL);
#line 498 "src/mir.tr"
    return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(id)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("_anf", 4LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
}

__attribute__((hot)) void MirBuilder_record_borrow(MirBuilder* self, TrStr borrower, TrStr source, bool exclusive) {
#line 502 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 503 "src/mir.tr"
    TrStr _sfo_t2505 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t2505);
#line 504 "src/mir.tr"
    TrStr _sfo_t2506 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t2506);
#line 505 "src/mir.tr"
    e->decl_block = self->cur;
#line 506 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 507 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 508 "src/mir.tr"
    TrStr _sfo_t2507 = e->path;
    e->path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2507);
#line 509 "src/mir.tr"
    e->via_collection = false;
#line 510 "src/mir.tr"
    e->check_only = false;
#line 511 "src/mir.tr"
    TrStr _sfo_t2508 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2508);
#line 512 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_coll_borrow(MirBuilder* self, TrStr borrower, TrStr source, bool exclusive) {
#line 516 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 517 "src/mir.tr"
    TrStr _sfo_t2509 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t2509);
#line 518 "src/mir.tr"
    TrStr _sfo_t2510 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t2510);
#line 519 "src/mir.tr"
    e->decl_block = self->cur;
#line 520 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 521 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 522 "src/mir.tr"
    TrStr _sfo_t2511 = e->path;
    e->path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2511);
#line 523 "src/mir.tr"
    e->via_collection = true;
#line 524 "src/mir.tr"
    e->check_only = false;
#line 525 "src/mir.tr"
    TrStr _sfo_t2512 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2512);
#line 526 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_path_borrow(MirBuilder* self, TrStr borrower, TrStr source, TrStr path, bool exclusive) {
#line 532 "src/mir.tr"
    BorrowEdge* e = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 533 "src/mir.tr"
    TrStr _sfo_t2513 = e->borrower;
    e->borrower = _tr_str_retain(borrower);
    _tr_str_release(_sfo_t2513);
#line 534 "src/mir.tr"
    TrStr _sfo_t2514 = e->source;
    e->source = _tr_str_retain(source);
    _tr_str_release(_sfo_t2514);
#line 535 "src/mir.tr"
    e->decl_block = self->cur;
#line 536 "src/mir.tr"
    e->decl_idx = MirBuilder_cur_stmt_idx(self);
#line 537 "src/mir.tr"
    e->is_exclusive = exclusive;
#line 538 "src/mir.tr"
    TrStr _sfo_t2515 = e->path;
    e->path = _tr_str_retain(path);
    _tr_str_release(_sfo_t2515);
#line 539 "src/mir.tr"
    e->via_collection = true;
#line 540 "src/mir.tr"
    e->check_only = false;
#line 541 "src/mir.tr"
    TrStr _sfo_t2516 = e->chk_path;
    e->chk_path = _tr_str_lit_len("", 0LL);
    _tr_str_release(_sfo_t2516);
#line 542 "src/mir.tr"
    List_ptr_append(self->borrows, _tr_obj_retain(e));
    _tr_obj_release(e, _trdrop_BorrowEdge);
}

__attribute__((hot)) void MirBuilder_record_pwrite(MirBuilder* self, TrStr root, TrStr path) {
#line 546 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 546 "src/mir.tr"
        return;
    }
#line 547 "src/mir.tr"
    PWrite* w = ((PWrite*)_tr_obj_alloc(sizeof(PWrite)));
#line 548 "src/mir.tr"
    w->block = self->cur;
#line 549 "src/mir.tr"
    w->idx = (((MirBlock*)List_ptr_get(self->blocks, self->cur))->stmts->len - 1LL);
#line 550 "src/mir.tr"
    TrStr _sfo_t2517 = w->root;
    w->root = _tr_str_retain(root);
    _tr_str_release(_sfo_t2517);
#line 551 "src/mir.tr"
    TrStr _sfo_t2518 = w->path;
    w->path = _tr_str_retain(path);
    _tr_str_release(_sfo_t2518);
#line 552 "src/mir.tr"
    List_ptr_append(self->pwrites, _tr_obj_retain(w));
    _tr_obj_release(w, _trdrop_PWrite);
}

__attribute__((hot)) long long MirBuilder_cur_stmt_idx(MirBuilder* self) {
#line 556 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 556 "src/mir.tr"
        return (-1LL);
    }
#line 557 "src/mir.tr"
    return (((MirBlock*)List_ptr_get(self->blocks, self->cur))->stmts->len - 1LL);
}

__attribute__((hot)) long long MirBuilder_new_block(MirBuilder* self) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 561 "src/mir.tr"
    MirBlock* blk = ((MirBlock*)_tr_obj_alloc(sizeof(MirBlock)));
#line 562 "src/mir.tr"
    blk->id = self->blocks->len;
#line 563 "src/mir.tr"
    { void* _cfn_t2520 = (void*)((void*)List_ptr_new()); void* _cfo_t2520 = (void*)(blk->stmts); blk->stmts = (List_ptr*)_cfn_t2520; _tr_ar_coll(_cfo_t2520, ({ static const _TrDropDesc _tdd_t2519 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t2519; })); }
#line 564 "src/mir.tr"
    blk->term = box_mirterm(MirTerm_make_TUnset());
#line 565 "src/mir.tr"
    List_ptr_append(self->blocks, _tr_obj_retain(blk));
#line 566 "src/mir.tr"
    long long _trret224 = blk->id;
    _tr_obj_release(blk, _trdrop_MirBlock);
    return _trret224;
}

__attribute__((hot)) void MirBuilder_push_stmt(MirBuilder* self, MirStmt s) {
#line 569 "src/mir.tr"
    if ((self->cur >= 0LL)) {
#line 570 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(self->blocks, self->cur));
#line 571 "src/mir.tr"
        ({ __auto_type _ord_t2521 = (box_mirstmt(s)); List_ptr_append(blk->stmts, _ord_t2521); });
#line 575 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(blk->hir_block)) == ((unsigned long long)(0LL)))) {
#line 576 "src/mir.tr"
            HirBlock* _cltmp_t2522 = _tr_obj_retain(self->cur_hb);
            _tr_obj_release(blk->hir_block, _trdrop_HirBlock);
            blk->hir_block = _cltmp_t2522;
        }
    }
}

__attribute__((hot)) void MirBuilder_set_term(MirBuilder* self, MirTerm t) {
#line 579 "src/mir.tr"
    if ((self->cur >= 0LL)) {
#line 580 "src/mir.tr"
        __auto_type _asg_t2523 = box_mirterm(t);
        ((MirBlock*)List_ptr_get(self->blocks, self->cur))->term = _asg_t2523;
    }
}

__attribute__((hot)) bool MirBuilder_terminated(MirBuilder* self) {
#line 585 "src/mir.tr"
    if ((self->cur < 0LL)) {
#line 585 "src/mir.tr"
        return true;
    }
#line 586 "src/mir.tr"
    __auto_type _t2524 = _TR_PTR_DEREF(((MirBlock*)List_ptr_get(self->blocks, self->cur))->term);
    if (_t2524.tag == MirTerm_TUnset) {
        return false;
    } else if (1) {
        __auto_type _ = _t2524;
        return true;
    }
}

__attribute__((malloc,returns_nonnull,hot)) LiveSet* LiveSet_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2048 "src/mir.tr"
    LiveSet* s = ((LiveSet*)_tr_obj_alloc(sizeof(LiveSet)));
#line 2049 "src/mir.tr"
    { void* _cfn_t2526 = (void*)((void*)List_TrStr_new()); void* _cfo_t2526 = (void*)(s->items); s->items = (List_TrStr*)_cfn_t2526; _tr_ar_coll(_cfo_t2526, ({ static const _TrDropDesc _tdd_t2525 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2525; })); }
#line 2050 "src/mir.tr"
    return s;
}

__attribute__((hot)) bool LiveSet_has(LiveSet* self, TrStr s) {
#line 2053 "src/mir.tr"
    long long i = 0LL;
#line 2054 "src/mir.tr"
    while ((i < self->items->len)) {
#line 2055 "src/mir.tr"
        if (({ TrStr _cmpa_t2527 = (List_TrStr_get(self->items, i)); TrStr _cmpb_t2528 = (s); _Bool _cmpr_t2529 = _tr_str_eqv(_cmpa_t2527, _cmpb_t2528); _tr_str_release(_cmpa_t2527); _cmpr_t2529; })) {
#line 2055 "src/mir.tr"
            return true;
        }
#line 2056 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2057 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool LiveSet_add(LiveSet* self, TrStr s) {
#line 2060 "src/mir.tr"
    if (LiveSet_has(self, s)) {
#line 2060 "src/mir.tr"
        return false;
    }
#line 2061 "src/mir.tr"
    List_TrStr_append(self->items, s);
#line 2062 "src/mir.tr"
    return true;
}

__attribute__((hot)) bool LiveSet_union_in(LiveSet* self, LiveSet* other) {
#line 2066 "src/mir.tr"
    bool changed = false;
#line 2067 "src/mir.tr"
    long long i = 0LL;
#line 2068 "src/mir.tr"
    while ((i < other->items->len)) {
#line 2069 "src/mir.tr"
        if (({ TrStr _at_t2530 = (List_TrStr_get(other->items, i)); __auto_type _wr = (LiveSet_add(self, _at_t2530)); _tr_str_release(_at_t2530); _wr; })) {
#line 2069 "src/mir.tr"
            changed = true;
        }
#line 2070 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2071 "src/mir.tr"
    return changed;
}

__attribute__((hot)) bool LiveSet_union_except(LiveSet* self, LiveSet* src, LiveSet* block) {
#line 2075 "src/mir.tr"
    bool changed = false;
#line 2076 "src/mir.tr"
    long long i = 0LL;
#line 2077 "src/mir.tr"
    while ((i < src->items->len)) {
#line 2078 "src/mir.tr"
        if (({ TrStr _at_t2531 = (List_TrStr_get(src->items, i)); __auto_type _wr = ((!LiveSet_has(block, _at_t2531))); _tr_str_release(_at_t2531); _wr; })) {
#line 2079 "src/mir.tr"
            if (({ TrStr _at_t2532 = (List_TrStr_get(src->items, i)); __auto_type _wr = (LiveSet_add(self, _at_t2532)); _tr_str_release(_at_t2532); _wr; })) {
#line 2079 "src/mir.tr"
                changed = true;
            }
        }
#line 2080 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2081 "src/mir.tr"
    return changed;
}

__attribute__((hot)) LiveSet* LiveSet_clone(LiveSet* self) {
#line 2084 "src/mir.tr"
    LiveSet* r = LiveSet_init();
#line 2085 "src/mir.tr"
    long long i = 0LL;
#line 2086 "src/mir.tr"
    while ((i < self->items->len)) {
#line 2087 "src/mir.tr"
        ({ TrStr _ord_t2533 = (List_TrStr_get(self->items, i)); List_TrStr_append(r->items, _ord_t2533); _tr_str_release(_ord_t2533); });
#line 2088 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2089 "src/mir.tr"
    return r;
}

__attribute__((hot)) void LiveSet_retain_common(LiveSet* self, LiveSet* other) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2093 "src/mir.tr"
    List_TrStr* keep = (void*)List_TrStr_new();
#line 2094 "src/mir.tr"
    long long i = 0LL;
#line 2095 "src/mir.tr"
    while ((i < self->items->len)) {
#line 2096 "src/mir.tr"
        if (({ TrStr _at_t2535 = (List_TrStr_get(self->items, i)); __auto_type _wr = (LiveSet_has(other, _at_t2535)); _tr_str_release(_at_t2535); _wr; })) {
#line 2096 "src/mir.tr"
            ({ TrStr _at_t2536 = (List_TrStr_get(self->items, i)); List_TrStr_append(keep, _at_t2536); _tr_str_release(_at_t2536); });
        }
#line 2097 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2098 "src/mir.tr"
    { void* _cfn_t2538 = (void*)(((List_TrStr*)_tr_coll_retain(keep))); void* _cfo_t2538 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t2538; _tr_ar_coll(_cfo_t2538, ({ static const _TrDropDesc _tdd_t2537 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2537; })); }
    List_TrStr_free(keep);
}

__attribute__((hot)) bool LiveSet_equals(LiveSet* self, LiveSet* other) {
#line 2101 "src/mir.tr"
    if ((self->items->len != other->items->len)) {
#line 2101 "src/mir.tr"
        return false;
    }
#line 2102 "src/mir.tr"
    long long i = 0LL;
#line 2103 "src/mir.tr"
    while ((i < self->items->len)) {
#line 2104 "src/mir.tr"
        if (({ TrStr _at_t2539 = (List_TrStr_get(self->items, i)); __auto_type _wr = ((!LiveSet_has(other, _at_t2539))); _tr_str_release(_at_t2539); _wr; })) {
#line 2104 "src/mir.tr"
            return false;
        }
#line 2105 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2106 "src/mir.tr"
    return true;
}

__attribute__((hot)) void LiveSet_set_to(LiveSet* self, LiveSet* other) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2111 "src/mir.tr"
    List_TrStr* fresh = (void*)List_TrStr_new();
#line 2112 "src/mir.tr"
    long long i = 0LL;
#line 2113 "src/mir.tr"
    while ((i < other->items->len)) {
#line 2114 "src/mir.tr"
        ({ TrStr _at_t2541 = (List_TrStr_get(other->items, i)); List_TrStr_append(fresh, _at_t2541); _tr_str_release(_at_t2541); });
#line 2115 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2116 "src/mir.tr"
    { void* _cfn_t2543 = (void*)(((List_TrStr*)_tr_coll_retain(fresh))); void* _cfo_t2543 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t2543; _tr_ar_coll(_cfo_t2543, ({ static const _TrDropDesc _tdd_t2542 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2542; })); }
    List_TrStr_free(fresh);
}

__attribute__((hot)) void LiveSet__tr_fn_remove(LiveSet* self, TrStr s) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 2119 "src/mir.tr"
    List_TrStr* keep = (void*)List_TrStr_new();
#line 2120 "src/mir.tr"
    long long i = 0LL;
#line 2121 "src/mir.tr"
    while ((i < self->items->len)) {
#line 2122 "src/mir.tr"
        if (({ TrStr _cmpa_t2545 = (List_TrStr_get(self->items, i)); TrStr _cmpb_t2546 = (s); _Bool _cmpr_t2547 = !_tr_str_eqv(_cmpa_t2545, _cmpb_t2546); _tr_str_release(_cmpa_t2545); _cmpr_t2547; })) {
#line 2122 "src/mir.tr"
            ({ TrStr _at_t2548 = (List_TrStr_get(self->items, i)); List_TrStr_append(keep, _at_t2548); _tr_str_release(_at_t2548); });
        }
#line 2123 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2124 "src/mir.tr"
    { void* _cfn_t2550 = (void*)(((List_TrStr*)_tr_coll_retain(keep))); void* _cfo_t2550 = (void*)(self->items); self->items = (List_TrStr*)_cfn_t2550; _tr_ar_coll(_cfo_t2550, ({ static const _TrDropDesc _tdd_t2549 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2549; })); }
    List_TrStr_free(keep);
}

__attribute__((hot)) LiveSet* LiveSet_minus(LiveSet* self, LiveSet* other) {
#line 2128 "src/mir.tr"
    LiveSet* r = LiveSet_init();
#line 2129 "src/mir.tr"
    long long i = 0LL;
#line 2130 "src/mir.tr"
    while ((i < self->items->len)) {
#line 2131 "src/mir.tr"
        if (({ TrStr _at_t2551 = (List_TrStr_get(self->items, i)); __auto_type _wr = ((!LiveSet_has(other, _at_t2551))); _tr_str_release(_at_t2551); _wr; })) {
#line 2131 "src/mir.tr"
            ({ TrStr _ord_t2552 = (List_TrStr_get(self->items, i)); List_TrStr_append(r->items, _ord_t2552); _tr_str_release(_ord_t2552); });
        }
#line 2132 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2133 "src/mir.tr"
    return r;
}

__attribute__((malloc,returns_nonnull,hot)) MirSummary* MirSummary_init() {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3204 "src/mir.tr"
    MirSummary* s = ((MirSummary*)_tr_obj_alloc(sizeof(MirSummary)));
#line 3205 "src/mir.tr"
    { void* _cfn_t2554 = (void*)(_tr_dict_new(64LL)); void* _cfo_t2554 = (void*)(s->consumes); s->consumes = (TrMap*)_cfn_t2554; _tr_ar_coll(_cfo_t2554, ({ static const _TrDropDesc _tdd_t2553 = {_TR_DK_DICT, 0, 0}; &_tdd_t2553; })); }
#line 3206 "src/mir.tr"
    { void* _cfn_t2556 = (void*)(_tr_dict_new(64LL)); void* _cfo_t2556 = (void*)(s->returns_owned); s->returns_owned = (TrMap*)_cfn_t2556; _tr_ar_coll(_cfo_t2556, ({ static const _TrDropDesc _tdd_t2555 = {_TR_DK_DICT, 0, 0}; &_tdd_t2555; })); }
#line 3207 "src/mir.tr"
    s->param_count = 0LL;
#line 3208 "src/mir.tr"
    s->borrowed_count = 0LL;
#line 3209 "src/mir.tr"
    s->consumed_count = 0LL;
#line 3210 "src/mir.tr"
    s->owned_ret_count = 0LL;
#line 3211 "src/mir.tr"
    return s;
}

__attribute__((hot)) TrStr _pl_root(HirExpr* e) {
#line 30 "src/mir.tr"
    HirExpr* cur = e;
#line 31 "src/mir.tr"
    long long guard = 0LL;
#line 32 "src/mir.tr"
    while (((((unsigned long long)(intptr_t)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 33 "src/mir.tr"
        __auto_type _t2557 = _TR_PTR_DEREF(cur);
        if (_t2557.tag == HirExpr_EIdent) {
            __auto_type n = _t2557.data.EIdent.name;
            TrStr _trret214 = _tr_str_retain(n);
            return _trret214;
        } else if (_t2557.tag == HirExpr_EPropAccess) {
            __auto_type o = _t2557.data.EPropAccess.obj;
            cur = o;
        } else if (_t2557.tag == HirExpr_EIndex) {
            __auto_type o = _t2557.data.EIndex.obj;
            cur = o;
        } else if (1) {
            __auto_type _ = _t2557;
            return _tr_str_lit_len("", 0LL);
        }
#line 38 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 39 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _pl_path(HirExpr* e) {
#line 42 "src/mir.tr"
    List_TrStr* segs = (void*)List_TrStr_new();
#line 43 "src/mir.tr"
    HirExpr* cur = e;
#line 44 "src/mir.tr"
    long long guard = 0LL;
#line 45 "src/mir.tr"
    while (((((unsigned long long)(intptr_t)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 46 "src/mir.tr"
        __auto_type _t2559 = _TR_PTR_DEREF(cur);
        if (_t2559.tag == HirExpr_EPropAccess) {
            __auto_type o = _t2559.data.EPropAccess.obj;
__auto_type prop = _t2559.data.EPropAccess.prop;
#line 48 "src/mir.tr"
            List_TrStr_append(segs, prop);
#line 49 "src/mir.tr"
            cur = o;
        } else if (_t2559.tag == HirExpr_EIndex) {
            __auto_type o = _t2559.data.EIndex.obj;
__auto_type ix = _t2559.data.EIndex._tr_v_index;
#line 51 "src/mir.tr"
            ({ TrStr _at_t2560 = (_pl_index_seg(ix)); List_TrStr_append(segs, _at_t2560); _tr_str_release(_at_t2560); });
#line 52 "src/mir.tr"
            cur = o;
        } else if (1) {
            __auto_type _ = _t2559;
            cur = ((HirExpr*)(intptr_t)(0LL));
        }
#line 54 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 55 "src/mir.tr"
    TrStr out = _tr_str_lit_len("", 0LL);
#line 56 "src/mir.tr"
    long long i = (segs->len - 1LL);
#line 57 "src/mir.tr"
    while ((i >= 0LL)) {
#line 58 "src/mir.tr"
        if ((!_tr_str_eqv((out), (_tr_str_lit_len("", 0LL))))) {
#line 58 "src/mir.tr"
            ({ TrStr _ap_t2561 = (_tr_str_lit_len(".", 1LL)); _tr_str_append(&out, _ap_t2561); });
        }
#line 59 "src/mir.tr"
        ({ TrStr _ap_t2562 = (List_TrStr_get(segs, i)); _tr_str_append(&out, _ap_t2562); _tr_str_release(_ap_t2562); });
#line 60 "src/mir.tr"
        i = (i - 1LL);
    }
#line 61 "src/mir.tr"
    TrStr _trret215 = out;
    List_TrStr_free(segs);
    /* pass */
    return _trret215;
}

__attribute__((hot)) TrStr _pl_index_seg(HirExpr* ix) {
#line 66 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(ix)) == ((unsigned long long)(0LL)))) {
#line 66 "src/mir.tr"
        return _tr_str_lit_len("[]", 2LL);
    }
#line 67 "src/mir.tr"
    __auto_type _t2563 = _TR_PTR_DEREF(ix);
    if (_t2563.tag == HirExpr_ELitInt) {
        __auto_type v = _t2563.data.ELitInt.val;
#line 69 "src/mir.tr"
        if ((v >= 0LL)) {
#line 69 "src/mir.tr"
            return ({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(v)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("[", 1LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("]", 1LL))); _tr_str_release(_tr_cl); _tr_cres; });
        }
    } else if (1) {
        __auto_type _ = _t2563;
        /* pass */
    }
#line 71 "src/mir.tr"
    return _tr_str_lit_len("[]", 2LL);
}

__attribute__((hot)) bool _ix_loop_active(MirBuilder* b, TrStr n) {
#line 87 "src/mir.tr"
    if (((b->ix_loop_ok != 1LL) || (!_tr_dict_containsv(b->ix_loopvar, n)))) {
#line 87 "src/mir.tr"
        return false;
    }
#line 88 "src/mir.tr"
    long long c = ((long long)(uintptr_t)_tr_dict_getv(b->ix_loopvar, n));
#line 89 "src/mir.tr"
    if (((!_tr_dict_containsv(b->ix_stable, n)) || (((long long)(uintptr_t)_tr_dict_getv(b->ix_stable, n)) != (2LL * c)))) {
#line 89 "src/mir.tr"
        return false;
    }
#line 90 "src/mir.tr"
    return (_tr_dict_containsv(b->ix_act, n) && (((long long)(uintptr_t)_tr_dict_getv(b->ix_act, n)) == 1LL));
}

__attribute__((hot)) TrStr _ix_name_key(MirBuilder* b, TrStr n) {
#line 94 "src/mir.tr"
    if (_tr_dict_containsv(b->ix_canon, n)) {
#line 95 "src/mir.tr"
        TrStr k = _tr_str_retain(_tr_str_unbox(_tr_dict_getv(b->ix_canon, n)));
#line 96 "src/mir.tr"
        long long at = _tr_str_index_ofv((k), (_tr_str_lit_len("@", 1LL)));
#line 97 "src/mir.tr"
        if ((((at > 0LL) && ({ TrStr _ord_t2564 = (_tr_str_slicev((k), 0LL, at)); __auto_type _wr = (_tr_dict_containsv(b->ix_loopvar, _ord_t2564)); _tr_str_release(_ord_t2564); _wr; })) && ({ TrStr _at_t2565 = (_tr_str_slicev((k), 0LL, at)); __auto_type _wr = ((!_ix_loop_active(b, _at_t2565))); _tr_str_release(_at_t2565); _wr; }))) {
#line 97 "src/mir.tr"
            _tr_str_release(k);
            return _tr_str_lit_len("", 0LL);
        }
#line 98 "src/mir.tr"
        TrStr _trret216 = k;
        /* pass */
        return _trret216;
    }
#line 99 "src/mir.tr"
    if (_ix_loop_active(b, n)) {
#line 99 "src/mir.tr"
        return _tr_strx_concatv((n), (_tr_str_lit_len("@0", 2LL)));
    }
#line 100 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _pl_index_key_b(MirBuilder* b, HirExpr* ix) {
#line 103 "src/mir.tr"
    if (((((unsigned long long)(intptr_t)(ix)) == ((unsigned long long)(0LL))) || (b->ix_off > 0LL))) {
#line 103 "src/mir.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 104 "src/mir.tr"
    __auto_type _t2566 = _TR_PTR_DEREF(ix);
    if (_t2566.tag == HirExpr_EIdent) {
        __auto_type n = _t2566.data.EIdent.name;
#line 106 "src/mir.tr"
        TrStr _trret217 = _ix_name_key(b, n);
        return _trret217;
    } else if (_t2566.tag == HirExpr_EBinOp) {
        __auto_type op = _t2566.data.EBinOp.op;
__auto_type l = _t2566.data.EBinOp.left;
__auto_type r = _t2566.data.EBinOp.right;
#line 108 "src/mir.tr"
        if (((!_tr_str_eqv((op), (_tr_str_lit_len("+", 1LL)))) && (!_tr_str_eqv((op), (_tr_str_lit_len("-", 1LL)))))) {
#line 108 "src/mir.tr"
            return _tr_str_lit_len("", 0LL);
        }
#line 109 "src/mir.tr"
        TrStr kn = _tr_str_lit_len("", 0LL);
#line 110 "src/mir.tr"
        long long kc = 0LL;
#line 111 "src/mir.tr"
        bool have_c = false;
#line 112 "src/mir.tr"
        __auto_type _t2567 = _TR_PTR_DEREF(l);
        if (_t2567.tag == HirExpr_EIdent) {
            __auto_type ln = _t2567.data.EIdent.name;
#line 114 "src/mir.tr"
            TrStr _strtmp_t2568 = _ix_name_key(b, ln);
            _tr_str_release(kn);
            kn = _strtmp_t2568;
        } else if (_t2567.tag == HirExpr_ELitInt) {
            __auto_type lv = _t2567.data.ELitInt.val;
#line 116 "src/mir.tr"
            if (_tr_str_eqv((op), (_tr_str_lit_len("+", 1LL)))) {
#line 117 "src/mir.tr"
                kc = lv;
#line 118 "src/mir.tr"
                have_c = true;
            }
        } else if (1) {
            __auto_type _ = _t2567;
            /* pass */
        }
#line 120 "src/mir.tr"
        __auto_type _t2569 = _TR_PTR_DEREF(r);
        if (_t2569.tag == HirExpr_EIdent) {
            __auto_type rn = _t2569.data.EIdent.name;
#line 122 "src/mir.tr"
            if ((_tr_str_eqv((kn), (_tr_str_lit_len("", 0LL))) && have_c)) {
#line 122 "src/mir.tr"
                TrStr _strtmp_t2570 = _ix_name_key(b, rn);
                _tr_str_release(kn);
                kn = _strtmp_t2570;
            } else {
#line 123 "src/mir.tr"
                _tr_str_release(kn);
                return _tr_str_lit_len("", 0LL);
            }
        } else if (_t2569.tag == HirExpr_ELitInt) {
            __auto_type rv = _t2569.data.ELitInt.val;
#line 125 "src/mir.tr"
            if (have_c) {
#line 125 "src/mir.tr"
                _tr_str_release(kn);
                return _tr_str_lit_len("", 0LL);
            }
#line 126 "src/mir.tr"
            kc = rv;
#line 127 "src/mir.tr"
            if (_tr_str_eqv((op), (_tr_str_lit_len("-", 1LL)))) {
#line 127 "src/mir.tr"
                kc = (0LL - rv);
            }
        } else if (1) {
            __auto_type _ = _t2569;
            _tr_str_release(kn);
            return _tr_str_lit_len("", 0LL);
        }
#line 129 "src/mir.tr"
        if (_tr_str_eqv((kn), (_tr_str_lit_len("", 0LL)))) {
#line 129 "src/mir.tr"
            _tr_str_release(kn);
            return _tr_str_lit_len("", 0LL);
        }
#line 130 "src/mir.tr"
        long long at = _tr_str_index_ofv((kn), (_tr_str_lit_len("@", 1LL)));
#line 131 "src/mir.tr"
        if ((at < 0LL)) {
#line 131 "src/mir.tr"
            _tr_str_release(kn);
            return _tr_str_lit_len("", 0LL);
        }
#line 132 "src/mir.tr"
        TrStr _trret218 = ({ __auto_type _ord_t2572 = (({ TrStr _tr_cl = (_tr_str_slicev((kn), 0LL, at)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("@", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _rt_t2571 = (_tr_str_slicev((kn), (at + 1LL), _tr_str_lenv((kn)))); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t2572); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)((_tr_str_to_int(_tr_strz(_tr_str_slicev((kn), (at + 1LL), _tr_str_lenv((kn))))) + kc))))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _tr_str_release(_rt_t2571); _wr; });
        _tr_str_release(kn);
        return _trret218;
    } else if (1) {
        __auto_type _ = _t2566;
        /* pass */
    }
#line 134 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) TrStr _pl_index_seg_b(MirBuilder* b, HirExpr* ix) {
#line 137 "src/mir.tr"
    TrStr k = _pl_index_key_b(b, ix);
#line 138 "src/mir.tr"
    if (_tr_str_eqv((k), (_tr_str_lit_len("", 0LL)))) {
#line 138 "src/mir.tr"
        TrStr _trret219 = _pl_index_seg(ix);
        _tr_str_release(k);
        return _trret219;
    }
#line 139 "src/mir.tr"
    TrStr seg = _tr_strx_concatv((_tr_str_lit_len("[$", 2LL)), (k));
#line 140 "src/mir.tr"
    long long fi = 0LL;
#line 141 "src/mir.tr"
    while ((fi < b->ix_facts->len)) {
#line 142 "src/mir.tr"
        TrStr f = List_TrStr_get(b->ix_facts, fi);
#line 143 "src/mir.tr"
        long long bang = _tr_str_index_ofv((f), (_tr_str_lit_len("!", 1LL)));
#line 144 "src/mir.tr"
        if (({ TrStr _cmpa_t2573 = (_tr_str_slicev((f), 0LL, bang)); TrStr _cmpb_t2574 = (k); _Bool _cmpr_t2575 = _tr_str_eqv(_cmpa_t2573, _cmpb_t2574); _tr_str_release(_cmpa_t2573); _cmpr_t2575; })) {
#line 144 "src/mir.tr"
            ({ TrStr _ap_t2576 = (_tr_str_lit_len("#", 1LL)); TrStr _ap_t2577 = (_tr_str_slicev((f), (bang + 1LL), _tr_str_lenv((f)))); _tr_str_append(&seg, _ap_t2576); _tr_str_append(&seg, _ap_t2577); _tr_str_release(_ap_t2577); });
        } else if (({ TrStr _cmpa_t2578 = (_tr_str_slicev((f), (bang + 1LL), _tr_str_lenv((f)))); TrStr _cmpb_t2579 = (k); _Bool _cmpr_t2580 = _tr_str_eqv(_cmpa_t2578, _cmpb_t2579); _tr_str_release(_cmpa_t2578); _cmpr_t2580; })) {
#line 145 "src/mir.tr"
            ({ TrStr _ap_t2581 = (_tr_str_lit_len("#", 1LL)); TrStr _ap_t2582 = (_tr_str_slicev((f), 0LL, bang)); _tr_str_append(&seg, _ap_t2581); _tr_str_append(&seg, _ap_t2582); _tr_str_release(_ap_t2582); });
        }
#line 146 "src/mir.tr"
        fi = (fi + 1LL);
        _tr_str_release(f);
    }
#line 147 "src/mir.tr"
    TrStr _trret220 = _tr_strx_concatv((seg), (_tr_str_lit_len("]", 1LL)));
    _tr_str_release(k);
    _tr_str_release(seg);
    return _trret220;
}

__attribute__((hot)) TrStr _pl_path_b(MirBuilder* b, HirExpr* e) {
#line 151 "src/mir.tr"
    List_TrStr* segs = (void*)List_TrStr_new();
#line 152 "src/mir.tr"
    HirExpr* cur = e;
#line 153 "src/mir.tr"
    long long guard = 0LL;
#line 154 "src/mir.tr"
    while (((((unsigned long long)(intptr_t)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 155 "src/mir.tr"
        __auto_type _t2584 = _TR_PTR_DEREF(cur);
        if (_t2584.tag == HirExpr_EPropAccess) {
            __auto_type o = _t2584.data.EPropAccess.obj;
__auto_type prop = _t2584.data.EPropAccess.prop;
#line 157 "src/mir.tr"
            List_TrStr_append(segs, prop);
#line 158 "src/mir.tr"
            cur = o;
        } else if (_t2584.tag == HirExpr_EIndex) {
            __auto_type o = _t2584.data.EIndex.obj;
__auto_type ix = _t2584.data.EIndex._tr_v_index;
#line 160 "src/mir.tr"
            ({ TrStr _at_t2585 = (_pl_index_seg_b(b, ix)); List_TrStr_append(segs, _at_t2585); _tr_str_release(_at_t2585); });
#line 161 "src/mir.tr"
            cur = o;
        } else if (1) {
            __auto_type _ = _t2584;
            cur = ((HirExpr*)(intptr_t)(0LL));
        }
#line 163 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 164 "src/mir.tr"
    TrStr out = _tr_str_lit_len("", 0LL);
#line 165 "src/mir.tr"
    long long i = (segs->len - 1LL);
#line 166 "src/mir.tr"
    while ((i >= 0LL)) {
#line 167 "src/mir.tr"
        if ((!_tr_str_eqv((out), (_tr_str_lit_len("", 0LL))))) {
#line 167 "src/mir.tr"
            ({ TrStr _ap_t2586 = (_tr_str_lit_len(".", 1LL)); _tr_str_append(&out, _ap_t2586); });
        }
#line 168 "src/mir.tr"
        ({ TrStr _ap_t2587 = (List_TrStr_get(segs, i)); _tr_str_append(&out, _ap_t2587); _tr_str_release(_ap_t2587); });
#line 169 "src/mir.tr"
        i = (i - 1LL);
    }
#line 170 "src/mir.tr"
    TrStr _trret221 = out;
    List_TrStr_free(segs);
    /* pass */
    return _trret221;
}

__attribute__((hot)) TrStr _pl_path_bl(MirBuilder* b, HirExpr* e) {
#line 174 "src/mir.tr"
    b->ix_loop_ok = 1LL;
#line 175 "src/mir.tr"
    TrStr p = _pl_path_b(b, e);
#line 176 "src/mir.tr"
    b->ix_loop_ok = 0LL;
#line 177 "src/mir.tr"
    TrStr _trret222 = p;
    /* pass */
    return _trret222;
}

__attribute__((hot)) void _ix_range_facts(MirBuilder* b, TrStr v, HirExpr* it) {
#line 183 "src/mir.tr"
    if (((((unsigned long long)(intptr_t)(it)) == ((unsigned long long)(0LL))) || (!_tr_dict_containsv(b->ix_loopvar, v)))) {
#line 183 "src/mir.tr"
        return;
    }
#line 184 "src/mir.tr"
    HirExpr* lo = ((HirExpr*)(intptr_t)(0LL));
#line 185 "src/mir.tr"
    HirExpr* hi = ((HirExpr*)(intptr_t)(0LL));
#line 186 "src/mir.tr"
    __auto_type _t2588 = _TR_PTR_DEREF(it);
    if (_t2588.tag == HirExpr_ERange) {
        __auto_type rs = _t2588.data.ERange.start;
__auto_type re = _t2588.data.ERange.end;
__auto_type inc = _t2588.data.ERange.inclusive;
#line 188 "src/mir.tr"
        if ((!inc)) {
#line 189 "src/mir.tr"
            lo = rs;
#line 190 "src/mir.tr"
            hi = re;
        }
    } else if (_t2588.tag == HirExpr_ECall) {
        __auto_type cf = _t2588.data.ECall.callee;
__auto_type cargs = _t2588.data.ECall.args;
#line 192 "src/mir.tr"
        __auto_type _t2589 = _TR_PTR_DEREF(cf);
        if (_t2589.tag == HirExpr_EIdent) {
            __auto_type cn = _t2589.data.EIdent.name;
#line 194 "src/mir.tr"
            if (_tr_str_eqv((cn), (_tr_str_lit_len("range", 5LL)))) {
#line 195 "src/mir.tr"
                if ((cargs->len == 1LL)) {
#line 195 "src/mir.tr"
                    hi = ((HirExpr*)List_ptr_get(cargs, 0LL));
                } else if ((cargs->len == 2LL)) {
#line 197 "src/mir.tr"
                    lo = ((HirExpr*)List_ptr_get(cargs, 0LL));
#line 198 "src/mir.tr"
                    hi = ((HirExpr*)List_ptr_get(cargs, 1LL));
                }
            }
        } else if (1) {
            __auto_type _ = _t2589;
            /* pass */
        }
    } else if (1) {
        __auto_type _ = _t2588;
        /* pass */
    }
#line 201 "src/mir.tr"
    b->ix_loop_ok = 1LL;
#line 202 "src/mir.tr"
    TrStr kv = _tr_strx_concatv((v), (_tr_str_lit_len("@0", 2LL)));
#line 203 "src/mir.tr"
    TrStr klo = _pl_index_key_b(b, lo);
#line 204 "src/mir.tr"
    TrStr khi = _pl_index_key_b(b, hi);
#line 205 "src/mir.tr"
    b->ix_loop_ok = 0LL;
#line 206 "src/mir.tr"
    if ((!_tr_str_eqv((klo), (_tr_str_lit_len("", 0LL))))) {
#line 207 "src/mir.tr"
        long long at = _tr_str_index_ofv((klo), (_tr_str_lit_len("@", 1LL)));
#line 208 "src/mir.tr"
        long long m = ({ TrStr _rt_t2590 = (_tr_str_slicev((klo), (at + 1LL), _tr_str_lenv((klo)))); __auto_type _wr = (_tr_str_to_int(_tr_strz(_tr_str_slicev((klo), (at + 1LL), _tr_str_lenv((klo)))))); _tr_str_release(_rt_t2590); _wr; });
#line 209 "src/mir.tr"
        long long t = 0LL;
#line 210 "src/mir.tr"
        while (((t < m) && (t < 8LL))) {
#line 211 "src/mir.tr"
            ({ __auto_type _ord_t2591 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((kv), (_tr_str_lit_len("!", 1LL)))); TrStr _tr_cr = (_tr_str_slicev((klo), 0LL, at)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("@", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t2592 = (({ TrStr _tr_cl = (_ord_t2591); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(b->ix_facts, _ord_t2592); _tr_str_release(_ord_t2592); });
#line 212 "src/mir.tr"
            t = (t + 1LL);
        }
    }
#line 213 "src/mir.tr"
    if ((!_tr_str_eqv((khi), (_tr_str_lit_len("", 0LL))))) {
#line 214 "src/mir.tr"
        long long at2 = _tr_str_index_ofv((khi), (_tr_str_lit_len("@", 1LL)));
#line 215 "src/mir.tr"
        long long m2 = ({ TrStr _rt_t2593 = (_tr_str_slicev((khi), (at2 + 1LL), _tr_str_lenv((khi)))); __auto_type _wr = (_tr_str_to_int(_tr_strz(_tr_str_slicev((khi), (at2 + 1LL), _tr_str_lenv((khi)))))); _tr_str_release(_rt_t2593); _wr; });
#line 216 "src/mir.tr"
        long long t2 = m2;
#line 217 "src/mir.tr"
        while ((t2 < (m2 + 3LL))) {
#line 218 "src/mir.tr"
            ({ __auto_type _ord_t2594 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((kv), (_tr_str_lit_len("!", 1LL)))); TrStr _tr_cr = (_tr_str_slicev((khi), 0LL, at2)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("@", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _ord_t2595 = (({ TrStr _tr_cl = (_ord_t2594); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(t2)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(b->ix_facts, _ord_t2595); _tr_str_release(_ord_t2595); });
#line 219 "src/mir.tr"
            t2 = (t2 + 1LL);
        }
    }
    _tr_str_release(kv);
    _tr_str_release(klo);
    _tr_str_release(khi);
}

__attribute__((hot)) void _ix_cond_facts(MirBuilder* b, HirExpr* c, bool want) {
#line 224 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(c)) == ((unsigned long long)(0LL)))) {
#line 224 "src/mir.tr"
        return;
    }
#line 225 "src/mir.tr"
    __auto_type _t2596 = _TR_PTR_DEREF(c);
    if (_t2596.tag == HirExpr_EUnaryOp) {
        __auto_type op = _t2596.data.EUnaryOp.op;
__auto_type inner = _t2596.data.EUnaryOp.expr;
#line 227 "src/mir.tr"
        if ((_tr_str_eqv((op), (_tr_str_lit_len("not", 3LL))) || _tr_str_eqv((op), (_tr_str_lit_len("!", 1LL))))) {
#line 227 "src/mir.tr"
            _ix_cond_facts(b, inner, (!want));
        }
    } else if (_t2596.tag == HirExpr_EBinOp) {
        __auto_type op = _t2596.data.EBinOp.op;
__auto_type l = _t2596.data.EBinOp.left;
__auto_type r = _t2596.data.EBinOp.right;
#line 229 "src/mir.tr"
        if (((_tr_str_eqv((op), (_tr_str_lit_len("and", 3LL))) && want) || (_tr_str_eqv((op), (_tr_str_lit_len("or", 2LL))) && (!want)))) {
#line 230 "src/mir.tr"
            _ix_cond_facts(b, l, want);
#line 231 "src/mir.tr"
            _ix_cond_facts(b, r, want);
#line 232 "src/mir.tr"
            return;
        }
#line 233 "src/mir.tr"
        bool ne = false;
#line 234 "src/mir.tr"
        if ((want && ((_tr_str_eqv((op), (_tr_str_lit_len("!=", 2LL))) || _tr_str_eqv((op), (_tr_str_lit_len("<", 1LL)))) || _tr_str_eqv((op), (_tr_str_lit_len(">", 1LL)))))) {
#line 234 "src/mir.tr"
            ne = true;
        }
#line 235 "src/mir.tr"
        if (((!want) && ((_tr_str_eqv((op), (_tr_str_lit_len("==", 2LL))) || _tr_str_eqv((op), (_tr_str_lit_len("<=", 2LL)))) || _tr_str_eqv((op), (_tr_str_lit_len(">=", 2LL)))))) {
#line 235 "src/mir.tr"
            ne = true;
        }
#line 236 "src/mir.tr"
        if ((!ne)) {
#line 236 "src/mir.tr"
            return;
        }
#line 237 "src/mir.tr"
        TrStr kl = _pl_index_key_b(b, l);
#line 238 "src/mir.tr"
        TrStr kr = _pl_index_key_b(b, r);
#line 239 "src/mir.tr"
        if ((((!_tr_str_eqv((kl), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((kr), (_tr_str_lit_len("", 0LL))))) && (!_tr_str_eqv((kl), (kr))))) {
#line 239 "src/mir.tr"
            ({ TrStr _at_t2597 = (({ TrStr _tr_cl = (_tr_strx_concatv((kl), (_tr_str_lit_len("!", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (kr)); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(b->ix_facts, _at_t2597); _tr_str_release(_at_t2597); });
        }
        _tr_str_release(kl);
        _tr_str_release(kr);
    } else if (1) {
        __auto_type _ = _t2596;
        /* pass */
    }
}

__attribute__((hot)) bool _pl_sym_distinct(TrStr a, TrStr b) {
#line 244 "src/mir.tr"
    List_TrStr* pa = ({ TrStr _rt_t2598 = (_tr_str_slicev((a), 2LL, (_tr_str_lenv((a)) - 1LL))); __auto_type _wr = (_tr_str_splitv((_rt_t2598), (_tr_str_lit_len("#", 1LL)))); _tr_str_release(_rt_t2598); _wr; });
#line 245 "src/mir.tr"
    List_TrStr* pb = ({ TrStr _rt_t2600 = (_tr_str_slicev((b), 2LL, (_tr_str_lenv((b)) - 1LL))); __auto_type _wr = (_tr_str_splitv((_rt_t2600), (_tr_str_lit_len("#", 1LL)))); _tr_str_release(_rt_t2600); _wr; });
#line 246 "src/mir.tr"
    TrStr ka = List_TrStr_get(pa, 0LL);
#line 247 "src/mir.tr"
    TrStr kb = List_TrStr_get(pb, 0LL);
#line 248 "src/mir.tr"
    if (_tr_str_eqv((ka), (kb))) {
#line 248 "src/mir.tr"
        List_TrStr_free(pa);
        List_TrStr_free(pb);
        _tr_str_release(ka);
        _tr_str_release(kb);
        return false;
    }
#line 249 "src/mir.tr"
    long long aa = _tr_str_index_ofv((ka), (_tr_str_lit_len("@", 1LL)));
#line 250 "src/mir.tr"
    long long ab = _tr_str_index_ofv((kb), (_tr_str_lit_len("@", 1LL)));
#line 251 "src/mir.tr"
    if ((((aa > 0LL) && (ab > 0LL)) && ({ __auto_type _ord_t2602 = (_tr_str_slicev((ka), 0LL, aa)); __auto_type _wr = (({ TrStr _cmpa_t2603 = (_ord_t2602); TrStr _cmpb_t2604 = (_tr_str_slicev((kb), 0LL, ab)); _Bool _cmpr_t2605 = _tr_str_eqv(_cmpa_t2603, _cmpb_t2604); _tr_str_release(_cmpa_t2603); _tr_str_release(_cmpb_t2604); _cmpr_t2605; })); _wr; }))) {
#line 251 "src/mir.tr"
        List_TrStr_free(pa);
        List_TrStr_free(pb);
        _tr_str_release(ka);
        _tr_str_release(kb);
        return true;
    }
#line 252 "src/mir.tr"
    long long i = 1LL;
#line 253 "src/mir.tr"
    while ((i < pa->len)) {
#line 254 "src/mir.tr"
        if (({ TrStr _cmpa_t2606 = (List_TrStr_get(pa, i)); TrStr _cmpb_t2607 = (kb); _Bool _cmpr_t2608 = _tr_str_eqv(_cmpa_t2606, _cmpb_t2607); _tr_str_release(_cmpa_t2606); _cmpr_t2608; })) {
#line 254 "src/mir.tr"
            List_TrStr_free(pa);
            List_TrStr_free(pb);
            _tr_str_release(ka);
            _tr_str_release(kb);
            return true;
        }
#line 255 "src/mir.tr"
        i = (i + 1LL);
    }
#line 256 "src/mir.tr"
    i = 1LL;
#line 257 "src/mir.tr"
    while ((i < pb->len)) {
#line 258 "src/mir.tr"
        if (({ TrStr _cmpa_t2609 = (List_TrStr_get(pb, i)); TrStr _cmpb_t2610 = (ka); _Bool _cmpr_t2611 = _tr_str_eqv(_cmpa_t2609, _cmpb_t2610); _tr_str_release(_cmpa_t2609); _cmpr_t2611; })) {
#line 258 "src/mir.tr"
            List_TrStr_free(pa);
            List_TrStr_free(pb);
            _tr_str_release(ka);
            _tr_str_release(kb);
            return true;
        }
#line 259 "src/mir.tr"
        i = (i + 1LL);
    }
#line 260 "src/mir.tr"
    List_TrStr_free(pa);
    List_TrStr_free(pb);
    _tr_str_release(ka);
    _tr_str_release(kb);
    return false;
}

__attribute__((hot)) bool _pl_seg_may_alias(TrStr a, TrStr b) {
#line 265 "src/mir.tr"
    if (_tr_str_eqv((a), (b))) {
#line 265 "src/mir.tr"
        return true;
    }
#line 266 "src/mir.tr"
    if ((_tr_str_starts_withv((a), (_tr_str_lit_len("[", 1LL))) && _tr_str_starts_withv((b), (_tr_str_lit_len("[", 1LL))))) {
#line 267 "src/mir.tr"
        if ((_tr_str_starts_withv((a), (_tr_str_lit_len("[$", 2LL))) || _tr_str_starts_withv((b), (_tr_str_lit_len("[$", 2LL))))) {
#line 268 "src/mir.tr"
            if ((_tr_str_starts_withv((a), (_tr_str_lit_len("[$", 2LL))) && _tr_str_starts_withv((b), (_tr_str_lit_len("[$", 2LL))))) {
#line 268 "src/mir.tr"
                return (!_pl_sym_distinct(a, b));
            }
#line 269 "src/mir.tr"
            return true;
        }
#line 270 "src/mir.tr"
        return (_tr_str_eqv((a), (_tr_str_lit_len("[]", 2LL))) || _tr_str_eqv((b), (_tr_str_lit_len("[]", 2LL))));
    }
#line 271 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool _pl_overlap(TrStr a, TrStr b) {
#line 277 "src/mir.tr"
    if ((_tr_str_eqv((a), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((b), (_tr_str_lit_len("", 0LL))))) {
#line 277 "src/mir.tr"
        return true;
    }
#line 278 "src/mir.tr"
    if (_tr_str_eqv((a), (b))) {
#line 278 "src/mir.tr"
        return true;
    }
#line 279 "src/mir.tr"
    List_TrStr* sa = _tr_str_splitv((a), (_tr_str_lit_len(".", 1LL)));
#line 280 "src/mir.tr"
    List_TrStr* sb = _tr_str_splitv((b), (_tr_str_lit_len(".", 1LL)));
#line 281 "src/mir.tr"
    long long n = sa->len;
#line 282 "src/mir.tr"
    if ((sb->len < n)) {
#line 282 "src/mir.tr"
        n = sb->len;
    }
#line 283 "src/mir.tr"
    long long i = 0LL;
#line 284 "src/mir.tr"
    while ((i < n)) {
#line 285 "src/mir.tr"
        if (({ TrStr _at_t2612 = (List_TrStr_get(sa, i)); TrStr _at_t2613 = (List_TrStr_get(sb, i)); __auto_type _wr = ((!_pl_seg_may_alias(_at_t2612, _at_t2613))); _tr_str_release(_at_t2612); _tr_str_release(_at_t2613); _wr; })) {
#line 285 "src/mir.tr"
            List_TrStr_free(sa);
            List_TrStr_free(sb);
            return false;
        }
#line 286 "src/mir.tr"
        i = (i + 1LL);
    }
#line 287 "src/mir.tr"
    List_TrStr_free(sa);
    List_TrStr_free(sb);
    return true;
}

__attribute__((hot)) bool _is_mutating_call_on(HirExpr* val, TrStr source, TrMap* mm, TrStr bpath) {
#line 295 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(val)) == ((unsigned long long)(0LL)))) {
#line 295 "src/mir.tr"
        return false;
    }
#line 296 "src/mir.tr"
    __auto_type _t2614 = _TR_PTR_DEREF(val);
    if (_t2614.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2614.data.EMethodCall.obj;
__auto_type method = _t2614.data.EMethodCall.method;
#line 298 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(obj)) == ((unsigned long long)(0LL)))) {
#line 298 "src/mir.tr"
            return false;
        }
#line 299 "src/mir.tr"
        __auto_type _t2615 = _TR_PTR_DEREF(obj);
        if (_t2615.tag == HirExpr_EIdent) {
            __auto_type onm = _t2615.data.EIdent.name;
#line 301 "src/mir.tr"
            if ((!_tr_str_eqv((onm), (source)))) {
#line 301 "src/mir.tr"
                return false;
            }
#line 303 "src/mir.tr"
            if ((((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL))))) {
#line 304 "src/mir.tr"
                return true;
            }
#line 305 "src/mir.tr"
            return ({ TrStr _dkt_t2616 = (({ TrStr _tr_cl = (_tr_strx_concatv((hir_expr_type(obj)->name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_containsv(mm, _dkt_t2616)); _tr_str_release(_dkt_t2616); _wr; });
        } else if (_t2615.tag == HirExpr_EPropAccess) {
#line 307 "src/mir.tr"
            if (({ TrStr _cmpa_t2617 = (_pl_root(obj)); TrStr _cmpb_t2618 = (source); _Bool _cmpr_t2619 = !_tr_str_eqv(_cmpa_t2617, _cmpb_t2618); _tr_str_release(_cmpa_t2617); _cmpr_t2619; })) {
#line 307 "src/mir.tr"
                return false;
            }
#line 308 "src/mir.tr"
            if (({ TrStr _at_t2620 = (_pl_path(obj)); __auto_type _wr = ((!_pl_overlap(_at_t2620, bpath))); _tr_str_release(_at_t2620); _wr; })) {
#line 308 "src/mir.tr"
                return false;
            }
#line 309 "src/mir.tr"
            TrStr tn = _tr_str_retain(hir_expr_type(obj)->name);
#line 310 "src/mir.tr"
            if (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL))))) {
#line 311 "src/mir.tr"
                bool _trret223 = (((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL))));
                _tr_str_release(tn);
                return _trret223;
            }
#line 312 "src/mir.tr"
            { bool _pr_ret_t2622 = (({ TrStr _dkt_t2621 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_containsv(mm, _dkt_t2621)); _tr_str_release(_dkt_t2621); _wr; })); _tr_str_release(tn); return _pr_ret_t2622; }
        } else if (1) {
            __auto_type _ = _t2615;
            return false;
        }
    } else if (1) {
        __auto_type _ = _t2614;
        return false;
    }
}

__attribute__((hot)) MirStmt* box_mirstmt(MirStmt s) {
#line 335 "src/mir.tr"
    { /* unsafe block */
#line 336 "src/mir.tr"
        MirStmt* p = ((MirStmt*)_tr_c_calloc((size_t)(1LL), sizeof(MirStmt)));
#line 337 "src/mir.tr"
        (_TR_PTR_DEREF(p) = s);
#line 338 "src/mir.tr"
        return p;
    }
}

__attribute__((hot)) MirTerm* box_mirterm(MirTerm t) {
#line 341 "src/mir.tr"
    { /* unsafe block */
#line 342 "src/mir.tr"
        MirTerm* p = ((MirTerm*)_tr_c_calloc((size_t)(1LL), sizeof(MirTerm)));
#line 343 "src/mir.tr"
        (_TR_PTR_DEREF(p) = t);
#line 344 "src/mir.tr"
        return p;
    }
}

__attribute__((hot)) void _ix_count(MirBuilder* b, TrStr n) {
#line 599 "src/mir.tr"
    if (_tr_dict_containsv(b->ix_stable, n)) {
#line 599 "src/mir.tr"
        ({ __auto_type _ord_t2623 = ((((long long)(uintptr_t)_tr_dict_getv(b->ix_stable, n)) + 1LL)); _tr_dict_setv(b->ix_stable, n, _ord_t2623); });
    } else {
#line 600 "src/mir.tr"
        _tr_dict_setv(b->ix_stable, n, 1LL);
    }
}

__attribute__((hot)) void _ix_scan(MirBuilder* b, HirBlock* hb) {
#line 603 "src/mir.tr"
    long long i = 0LL;
#line 604 "src/mir.tr"
    while ((i < hb->stmts->len)) {
#line 605 "src/mir.tr"
        _ix_scan_stmt(b, ((HirStmt*)List_ptr_get(hb->stmts, i)));
#line 606 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _ix_scan_stmt(MirBuilder* b, HirStmt* sp) {
#line 609 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(sp)) == ((unsigned long long)(0LL)))) {
#line 609 "src/mir.tr"
        return;
    }
#line 610 "src/mir.tr"
    __auto_type _t2624 = _TR_PTR_DEREF(sp);
    if (_t2624.tag == HirStmt_SLet) {
        __auto_type n = _t2624.data.SLet.name;
        _ix_count(b, n);
    } else if (_t2624.tag == HirStmt_SMultiLet) {
        __auto_type ns = _t2624.data.SMultiLet.names;
#line 613 "src/mir.tr"
        long long k = 0LL;
#line 614 "src/mir.tr"
        while ((k < ns->len)) {
#line 615 "src/mir.tr"
            ({ TrStr _at_t2625 = (List_TrStr_get(ns, k)); _ix_count(b, _at_t2625); _tr_str_release(_at_t2625); });
#line 616 "src/mir.tr"
            ({ TrStr _at_t2626 = (List_TrStr_get(ns, k)); _ix_count(b, _at_t2626); _tr_str_release(_at_t2626); });
#line 617 "src/mir.tr"
            k = (k + 1LL);
        }
    } else if (_t2624.tag == HirStmt_SIf) {
        __auto_type t = _t2624.data.SIf.then_b;
__auto_type e = _t2624.data.SIf.else_b;
#line 619 "src/mir.tr"
        _ix_scan(b, t);
#line 620 "src/mir.tr"
        _ix_scan(b, e);
    } else if (_t2624.tag == HirStmt_SWhile) {
        __auto_type body = _t2624.data.SWhile.body;
        _ix_scan(b, body);
    } else if (_t2624.tag == HirStmt_SFor) {
        __auto_type v = _t2624.data.SFor.var;
__auto_type body = _t2624.data.SFor.body;
#line 623 "src/mir.tr"
        _ix_count(b, v);
#line 624 "src/mir.tr"
        _ix_count(b, v);
#line 625 "src/mir.tr"
        if (_tr_dict_containsv(b->ix_loopvar, v)) {
#line 625 "src/mir.tr"
            ({ __auto_type _ord_t2627 = ((((long long)(uintptr_t)_tr_dict_getv(b->ix_loopvar, v)) + 1LL)); _tr_dict_setv(b->ix_loopvar, v, _ord_t2627); });
        } else {
#line 626 "src/mir.tr"
            _tr_dict_setv(b->ix_loopvar, v, 1LL);
        }
#line 627 "src/mir.tr"
        _ix_scan(b, body);
    } else if (_t2624.tag == HirStmt_SForUnpack) {
        __auto_type vs = _t2624.data.SForUnpack.vars;
__auto_type body = _t2624.data.SForUnpack.body;
#line 629 "src/mir.tr"
        long long k2 = 0LL;
#line 630 "src/mir.tr"
        while ((k2 < vs->len)) {
#line 631 "src/mir.tr"
            ({ TrStr _at_t2628 = (List_TrStr_get(vs, k2)); _ix_count(b, _at_t2628); _tr_str_release(_at_t2628); });
#line 632 "src/mir.tr"
            ({ TrStr _at_t2629 = (List_TrStr_get(vs, k2)); _ix_count(b, _at_t2629); _tr_str_release(_at_t2629); });
#line 633 "src/mir.tr"
            k2 = (k2 + 1LL);
        }
#line 634 "src/mir.tr"
        _ix_scan(b, body);
    } else if (_t2624.tag == HirStmt_SMatch) {
        __auto_type arms = _t2624.data.SMatch.arms;
#line 636 "src/mir.tr"
        long long k3 = 0LL;
#line 637 "src/mir.tr"
        while ((k3 < arms->len)) {
#line 638 "src/mir.tr"
            _ix_scan(b, ((HirMatchArm*)List_ptr_get(arms, k3))->body);
#line 639 "src/mir.tr"
            k3 = (k3 + 1LL);
        }
    } else if (_t2624.tag == HirStmt_STry) {
        __auto_type tb = _t2624.data.STry.try_body;
__auto_type cs = _t2624.data.STry.catches;
__auto_type fb = _t2624.data.STry.finally_b;
#line 641 "src/mir.tr"
        _ix_scan(b, tb);
#line 642 "src/mir.tr"
        long long k4 = 0LL;
#line 643 "src/mir.tr"
        while ((k4 < cs->len)) {
#line 644 "src/mir.tr"
            HirCatchClause* cc = _TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(cs, k4)));
#line 645 "src/mir.tr"
            ({ TrStr _apt_t2630 = _tr_str_retain(cc->err_name); _ix_count(b, _apt_t2630); _tr_str_release(_apt_t2630); });
#line 646 "src/mir.tr"
            ({ TrStr _apt_t2631 = _tr_str_retain(cc->err_name); _ix_count(b, _apt_t2631); _tr_str_release(_apt_t2631); });
#line 647 "src/mir.tr"
            _ix_scan(b, cc->body);
#line 648 "src/mir.tr"
            k4 = (k4 + 1LL);
        }
#line 649 "src/mir.tr"
        _ix_scan(b, fb);
    } else if (_t2624.tag == HirStmt_SWith) {
        __auto_type als = _t2624.data.SWith.aliases;
__auto_type body = _t2624.data.SWith.body;
#line 651 "src/mir.tr"
        long long k5 = 0LL;
#line 652 "src/mir.tr"
        while ((k5 < als->len)) {
#line 653 "src/mir.tr"
            ({ TrStr _at_t2632 = (List_TrStr_get(als, k5)); _ix_count(b, _at_t2632); _tr_str_release(_at_t2632); });
#line 654 "src/mir.tr"
            ({ TrStr _at_t2633 = (List_TrStr_get(als, k5)); _ix_count(b, _at_t2633); _tr_str_release(_at_t2633); });
#line 655 "src/mir.tr"
            k5 = (k5 + 1LL);
        }
#line 656 "src/mir.tr"
        _ix_scan(b, body);
    } else if (_t2624.tag == HirStmt_SUnsafe) {
        __auto_type body = _t2624.data.SUnsafe.body;
        _ix_scan(b, body);
    } else if (_t2624.tag == HirStmt_STaskGroup) {
        __auto_type body = _t2624.data.STaskGroup.body;
        _ix_scan(b, body);
    } else if (_t2624.tag == HirStmt_SGpuBlock) {
        __auto_type body = _t2624.data.SGpuBlock.body;
        _ix_scan(b, body);
    } else if (_t2624.tag == HirStmt_SDefer) {
        __auto_type ds = _t2624.data.SDefer.stmt;
        _ix_scan_stmt(b, ds);
    } else if (_t2624.tag == HirStmt_SChanSelect) {
        __auto_type arms2 = _t2624.data.SChanSelect.cases;
#line 662 "src/mir.tr"
        long long k6 = 0LL;
#line 663 "src/mir.tr"
        while ((k6 < arms2->len)) {
#line 664 "src/mir.tr"
            HirChanSelectArm* sa = _TR_PTR_DEREF(((HirChanSelectArm**)List_ptr_get(arms2, k6)));
#line 665 "src/mir.tr"
            if ((!_tr_str_eqv((sa->var_name), (_tr_str_lit_len("", 0LL))))) {
#line 666 "src/mir.tr"
                ({ TrStr _apt_t2634 = _tr_str_retain(sa->var_name); _ix_count(b, _apt_t2634); _tr_str_release(_apt_t2634); });
#line 667 "src/mir.tr"
                ({ TrStr _apt_t2635 = _tr_str_retain(sa->var_name); _ix_count(b, _apt_t2635); _tr_str_release(_apt_t2635); });
            }
#line 668 "src/mir.tr"
            _ix_scan(b, sa->body);
#line 669 "src/mir.tr"
            k6 = (k6 + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t2624;
        /* pass */
    }
}

__attribute__((hot)) HirStmt _raise_view(HirStmt s) {
#line 675 "src/mir.tr"
    __auto_type _t2636 = s;
    if (_t2636.tag == HirStmt_SExpr) {
        __auto_type e = _t2636.data.SExpr.expr;
#line 677 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(e)) != ((unsigned long long)(0LL)))) {
#line 678 "src/mir.tr"
            __auto_type _t2637 = _TR_PTR_DEREF(e);
            if (_t2637.tag == HirExpr_ECall) {
                __auto_type callee = _t2637.data.ECall.callee;
__auto_type args = _t2637.data.ECall.args;
#line 680 "src/mir.tr"
                __auto_type _t2638 = _TR_PTR_DEREF(callee);
                if (_t2638.tag == HirExpr_EIdent) {
                    __auto_type n = _t2638.data.EIdent.name;
#line 682 "src/mir.tr"
                    if ((_tr_str_eqv((n), (_tr_str_lit_len("_tr_raise_local", 15LL))) && (args->len == 1LL))) {
#line 682 "src/mir.tr"
                        return HirStmt_ctor_SRaise(((HirExpr*)List_ptr_get(args, 0LL)));
                    }
                } else if (1) {
                    __auto_type _ = _t2638;
                    /* pass */
                }
            } else if (1) {
                __auto_type _ = _t2637;
                /* pass */
            }
        }
    } else if (1) {
        __auto_type _ = _t2636;
        /* pass */
    }
#line 686 "src/mir.tr"
    return s;
}

__attribute__((hot)) bool _ix_block_exits(HirBlock* hb) {
#line 690 "src/mir.tr"
    long long i = (hb->stmts->len - 1LL);
#line 691 "src/mir.tr"
    while ((i >= 0LL)) {
#line 692 "src/mir.tr"
        __auto_type _t2639 = _raise_view(_TR_PTR_DEREF(((HirStmt*)List_ptr_get(hb->stmts, i))));
        if (_t2639.tag == HirStmt_SLineMarker) {
            __auto_type _ = _t2639.data.SLineMarker.n;
            /* pass */
        } else if (_t2639.tag == HirStmt_SReturn) {
            __auto_type _ = _t2639.data.SReturn.val;
            return true;
        } else if (_t2639.tag == HirStmt_SRaise) {
            __auto_type _ = _t2639.data.SRaise.val;
            return true;
        } else if (_t2639.tag == HirStmt_SBreak) {
            __auto_type _ = _t2639.data.SBreak.val;
            return true;
        } else if (_t2639.tag == HirStmt_SContinue) {
            return true;
        } else if (1) {
            __auto_type _ = _t2639;
            return false;
        }
#line 699 "src/mir.tr"
        i = (i - 1LL);
    }
#line 700 "src/mir.tr"
    return false;
}

__attribute__((hot)) void lower_enclosing_finallies(MirBuilder* b, long long min_loop_depth) {
#line 705 "src/mir.tr"
    if (((b->try_finally_blocks->len == 0LL) || (b->in_finally > 0LL))) {
#line 705 "src/mir.tr"
        return;
    }
#line 706 "src/mir.tr"
    b->in_finally = (b->in_finally + 1LL);
#line 707 "src/mir.tr"
    long long fi = (b->try_finally_blocks->len - 1LL);
#line 708 "src/mir.tr"
    while ((fi >= 0LL)) {
#line 709 "src/mir.tr"
        if ((List_i64_get(b->try_loop_depth, fi) < min_loop_depth)) {
#line 709 "src/mir.tr"
            break;
        }
#line 710 "src/mir.tr"
        HirBlock* fb = ((HirBlock*)List_ptr_get(b->try_finally_blocks, fi));
#line 711 "src/mir.tr"
        if ((fb->stmts->len > 0LL)) {
#line 712 "src/mir.tr"
            lower_stmts(b, fb);
#line 713 "src/mir.tr"
            if (MirBuilder_terminated(b)) {
#line 713 "src/mir.tr"
                b->cur = MirBuilder_new_block(b);
            }
        }
#line 714 "src/mir.tr"
        fi = (fi - 1LL);
    }
#line 715 "src/mir.tr"
    b->in_finally = (b->in_finally - 1LL);
}

__attribute__((hot)) bool _expr_has_cf(HirExpr* e) {
#line 718 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 718 "src/mir.tr"
        return false;
    }
#line 719 "src/mir.tr"
    __auto_type _t2640 = _TR_PTR_DEREF(e);
    if (_t2640.tag == HirExpr_ETryExpr) {
        return true;
    } else if (_t2640.tag == HirExpr_EDo) {
        return true;
    } else if (_t2640.tag == HirExpr_EMatchExpr) {
        return true;
    } else if (_t2640.tag == HirExpr_ELoop) {
        return true;
    } else if (_t2640.tag == HirExpr_EWhileExpr) {
        return true;
    } else if (_t2640.tag == HirExpr_ETry) {
        return true;
    } else if (_t2640.tag == HirExpr_EBinOp) {
        __auto_type l = _t2640.data.EBinOp.left;
__auto_type r = _t2640.data.EBinOp.right;
        return (_expr_has_cf(l) || _expr_has_cf(r));
    } else if (_t2640.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2640.data.EUnaryOp.expr;
        return _expr_has_cf(x);
    } else if (_t2640.tag == HirExpr_ECall) {
        __auto_type callee = _t2640.data.ECall.callee;
__auto_type args = _t2640.data.ECall.args;
#line 729 "src/mir.tr"
        if (_expr_has_cf(callee)) {
#line 729 "src/mir.tr"
            return true;
        }
#line 730 "src/mir.tr"
        long long i = 0LL;
#line 731 "src/mir.tr"
        while ((i < args->len)) {
#line 732 "src/mir.tr"
            if (_expr_has_cf(((HirExpr*)List_ptr_get(args, i)))) {
#line 732 "src/mir.tr"
                return true;
            }
#line 733 "src/mir.tr"
            i = (i + 1LL);
        }
#line 734 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2640.data.EMethodCall.obj;
__auto_type args = _t2640.data.EMethodCall.args;
#line 736 "src/mir.tr"
        if (_expr_has_cf(obj)) {
#line 736 "src/mir.tr"
            return true;
        }
#line 737 "src/mir.tr"
        long long i = 0LL;
#line 738 "src/mir.tr"
        while ((i < args->len)) {
#line 739 "src/mir.tr"
            if (_expr_has_cf(((HirExpr*)List_ptr_get(args, i)))) {
#line 739 "src/mir.tr"
                return true;
            }
#line 740 "src/mir.tr"
            i = (i + 1LL);
        }
#line 741 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2640.data.EPropAccess.obj;
        return _expr_has_cf(obj);
    } else if (_t2640.tag == HirExpr_EIndex) {
        __auto_type obj = _t2640.data.EIndex.obj;
__auto_type idx = _t2640.data.EIndex._tr_v_index;
        return (_expr_has_cf(obj) || _expr_has_cf(idx));
    } else if (_t2640.tag == HirExpr_ECast) {
        __auto_type x = _t2640.data.ECast.expr;
        return _expr_has_cf(x);
    } else if (_t2640.tag == HirExpr_EAwait) {
        __auto_type x = _t2640.data.EAwait.expr;
        return _expr_has_cf(x);
    } else if (_t2640.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2640.data.EAwaitTimeout.expr;
__auto_type t = _t2640.data.EAwaitTimeout.timeout_ms;
        return (_expr_has_cf(x) || _expr_has_cf(t));
    } else if (_t2640.tag == HirExpr_EYield) {
        __auto_type x = _t2640.data.EYield.expr;
        return _expr_has_cf(x);
    } else if (_t2640.tag == HirExpr_EIfElse) {
        __auto_type c = _t2640.data.EIfElse.cond;
__auto_type t = _t2640.data.EIfElse.then_e;
__auto_type f = _t2640.data.EIfElse.else_e;
        return ((_expr_has_cf(c) || _expr_has_cf(t)) || _expr_has_cf(f));
    } else if (_t2640.tag == HirExpr_EFString) {
        __auto_type parts = _t2640.data.EFString.parts;
#line 750 "src/mir.tr"
        long long i = 0LL;
#line 751 "src/mir.tr"
        while ((i < parts->len)) {
#line 752 "src/mir.tr"
            HirFStringPart* p = ((HirFStringPart*)List_ptr_get(parts, i));
#line 753 "src/mir.tr"
            if ((p->is_expr && _expr_has_cf(p->expr))) {
#line 753 "src/mir.tr"
                return true;
            }
#line 754 "src/mir.tr"
            long long si = 0LL;
#line 755 "src/mir.tr"
            while ((si < p->spec_args->len)) {
#line 756 "src/mir.tr"
                if (_expr_has_cf(((HirExpr*)List_ptr_get(p->spec_args, si)))) {
#line 756 "src/mir.tr"
                    return true;
                }
#line 757 "src/mir.tr"
                si = (si + 1LL);
            }
#line 758 "src/mir.tr"
            i = (i + 1LL);
        }
#line 759 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_EList) {
        __auto_type items = _t2640.data.EList.items;
#line 761 "src/mir.tr"
        long long i = 0LL;
#line 762 "src/mir.tr"
        while ((i < items->len)) {
#line 763 "src/mir.tr"
            if (_expr_has_cf(((HirExpr*)List_ptr_get(items, i)))) {
#line 763 "src/mir.tr"
                return true;
            }
#line 764 "src/mir.tr"
            i = (i + 1LL);
        }
#line 765 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_ESet) {
        __auto_type items = _t2640.data.ESet.items;
#line 767 "src/mir.tr"
        long long i = 0LL;
#line 768 "src/mir.tr"
        while ((i < items->len)) {
#line 769 "src/mir.tr"
            if (_expr_has_cf(((HirExpr*)List_ptr_get(items, i)))) {
#line 769 "src/mir.tr"
                return true;
            }
#line 770 "src/mir.tr"
            i = (i + 1LL);
        }
#line 771 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_ETuple) {
        __auto_type items = _t2640.data.ETuple.items;
#line 773 "src/mir.tr"
        long long i = 0LL;
#line 774 "src/mir.tr"
        while ((i < items->len)) {
#line 775 "src/mir.tr"
            if (_expr_has_cf(((HirExpr*)List_ptr_get(items, i)))) {
#line 775 "src/mir.tr"
                return true;
            }
#line 776 "src/mir.tr"
            i = (i + 1LL);
        }
#line 777 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_EDict) {
        __auto_type ks = _t2640.data.EDict.keys;
__auto_type vs = _t2640.data.EDict.vals;
#line 779 "src/mir.tr"
        long long i = 0LL;
#line 780 "src/mir.tr"
        while ((i < ks->len)) {
#line 781 "src/mir.tr"
            if (_expr_has_cf(((HirExpr*)List_ptr_get(ks, i)))) {
#line 781 "src/mir.tr"
                return true;
            }
#line 782 "src/mir.tr"
            i = (i + 1LL);
        }
#line 783 "src/mir.tr"
        long long j = 0LL;
#line 784 "src/mir.tr"
        while ((j < vs->len)) {
#line 785 "src/mir.tr"
            if (_expr_has_cf(((HirExpr*)List_ptr_get(vs, j)))) {
#line 785 "src/mir.tr"
                return true;
            }
#line 786 "src/mir.tr"
            j = (j + 1LL);
        }
#line 787 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2640.data.ESuperMethodCall.args;
#line 789 "src/mir.tr"
        long long i = 0LL;
#line 790 "src/mir.tr"
        while ((i < args->len)) {
#line 791 "src/mir.tr"
            if (_expr_has_cf(((HirExpr*)List_ptr_get(args, i)))) {
#line 791 "src/mir.tr"
                return true;
            }
#line 792 "src/mir.tr"
            i = (i + 1LL);
        }
#line 793 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_ESlice) {
        __auto_type s = _t2640.data.ESlice.start;
__auto_type e2 = _t2640.data.ESlice.stop;
__auto_type st = _t2640.data.ESlice.step;
        return ((_expr_has_cf(s) || _expr_has_cf(e2)) || _expr_has_cf(st));
    } else if (_t2640.tag == HirExpr_ERange) {
        __auto_type s = _t2640.data.ERange.start;
__auto_type e2 = _t2640.data.ERange.end;
        return (_expr_has_cf(s) || _expr_has_cf(e2));
    } else if (_t2640.tag == HirExpr_EListComp) {
        __auto_type el = _t2640.data.EListComp.element;
__auto_type gens = _t2640.data.EListComp.generators;
#line 797 "src/mir.tr"
        if (_expr_has_cf(el)) {
#line 797 "src/mir.tr"
            return true;
        }
#line 798 "src/mir.tr"
        long long i = 0LL;
#line 799 "src/mir.tr"
        while ((i < gens->len)) {
#line 800 "src/mir.tr"
            HirComprehension* g = _TR_PTR_DEREF(((HirComprehension**)List_ptr_get(gens, i)));
#line 801 "src/mir.tr"
            if (_expr_has_cf(g->iter)) {
#line 801 "src/mir.tr"
                return true;
            }
#line 802 "src/mir.tr"
            long long ji = 0LL;
#line 803 "src/mir.tr"
            while ((ji < g->ifs->len)) {
#line 804 "src/mir.tr"
                if (_expr_has_cf(((HirExpr*)List_ptr_get(g->ifs, ji)))) {
#line 804 "src/mir.tr"
                    return true;
                }
#line 805 "src/mir.tr"
                ji = (ji + 1LL);
            }
#line 806 "src/mir.tr"
            i = (i + 1LL);
        }
#line 807 "src/mir.tr"
        return false;
    } else if (_t2640.tag == HirExpr_EGeneratorExpr) {
        __auto_type el = _t2640.data.EGeneratorExpr.element;
__auto_type gens = _t2640.data.EGeneratorExpr.generators;
#line 809 "src/mir.tr"
        if (_expr_has_cf(el)) {
#line 809 "src/mir.tr"
            return true;
        }
#line 810 "src/mir.tr"
        long long i = 0LL;
#line 811 "src/mir.tr"
        while ((i < gens->len)) {
#line 812 "src/mir.tr"
            HirComprehension* g = _TR_PTR_DEREF(((HirComprehension**)List_ptr_get(gens, i)));
#line 813 "src/mir.tr"
            if (_expr_has_cf(g->iter)) {
#line 813 "src/mir.tr"
                return true;
            }
#line 814 "src/mir.tr"
            long long ji = 0LL;
#line 815 "src/mir.tr"
            while ((ji < g->ifs->len)) {
#line 816 "src/mir.tr"
                if (_expr_has_cf(((HirExpr*)List_ptr_get(g->ifs, ji)))) {
#line 816 "src/mir.tr"
                    return true;
                }
#line 817 "src/mir.tr"
                ji = (ji + 1LL);
            }
#line 818 "src/mir.tr"
            i = (i + 1LL);
        }
#line 819 "src/mir.tr"
        return false;
    } else if (1) {
        __auto_type _ = _t2640;
        return false;
    }
}

__attribute__((hot)) void _lower_pat_bindings(MirBuilder* b, Pattern pat, HirExpr* subj) {
#line 824 "src/mir.tr"
    if ((!b->total_mode)) {
#line 824 "src/mir.tr"
        return;
    }
#line 825 "src/mir.tr"
    __auto_type _t2641 = pat;
    if (_t2641.tag == Pattern_PBind) {
        __auto_type nm = _t2641.data.PBind.name;
#line 827 "src/mir.tr"
        if (((!_tr_str_eqv((nm), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((nm), (_tr_str_lit_len("_", 1LL)))))) {
#line 827 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(nm, subj));
        }
    } else if (_t2641.tag == Pattern_PVariantBind) {
        __auto_type fld = _t2641.data.PVariantBind.field;
#line 829 "src/mir.tr"
        if (((!_tr_str_eqv((fld), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fld), (_tr_str_lit_len("_", 1LL)))))) {
#line 829 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(fld, subj));
        }
    } else if (_t2641.tag == Pattern_PVariantBindMany) {
        __auto_type flds = _t2641.data.PVariantBindMany.fields;
#line 831 "src/mir.tr"
        long long fi = 0LL;
#line 832 "src/mir.tr"
        while ((fi < flds->len)) {
#line 833 "src/mir.tr"
            TrStr fnm = List_TrStr_get(flds, fi);
#line 834 "src/mir.tr"
            if (((!_tr_str_eqv((fnm), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fnm), (_tr_str_lit_len("_", 1LL)))))) {
#line 834 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(fnm, subj));
            }
#line 835 "src/mir.tr"
            fi = (fi + 1LL);
            _tr_str_release(fnm);
        }
    } else if (_t2641.tag == Pattern_PTuple) {
        __auto_type fa = _t2641.data.PTuple.first;
__auto_type fb = _t2641.data.PTuple.second;
#line 837 "src/mir.tr"
        if (((!_tr_str_eqv((fa), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fa), (_tr_str_lit_len("_", 1LL)))))) {
#line 837 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(fa, subj));
        }
#line 838 "src/mir.tr"
        if (((!_tr_str_eqv((fb), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fb), (_tr_str_lit_len("_", 1LL)))))) {
#line 838 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(fb, subj));
        }
    } else if (_t2641.tag == Pattern_POr) {
        __auto_type pats = _t2641.data.POr.patterns;
#line 840 "src/mir.tr"
        if ((pats->len > 0LL)) {
#line 840 "src/mir.tr"
            _lower_pat_bindings(b, List_Pattern_get(pats, 0LL), subj);
        }
    } else if (_t2641.tag == Pattern_PVariantNested) {
        __auto_type subs = _t2641.data.PVariantNested.subs;
#line 842 "src/mir.tr"
        long long si = 0LL;
#line 843 "src/mir.tr"
        while ((si < subs->len)) {
#line 844 "src/mir.tr"
            _lower_pat_bindings(b, List_Pattern_get(subs, si), subj);
#line 845 "src/mir.tr"
            si = (si + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t2641;
        /* pass */
    }
}

__attribute__((hot)) void lower_try_total(MirBuilder* b, HirBlock* try_body, List_ptr* catches, HirBlock* finally_b) {
#line 850 "src/mir.tr"
    long long try_entry = MirBuilder_new_block(b);
#line 851 "src/mir.tr"
    long long try_body_bb = MirBuilder_new_block(b);
#line 852 "src/mir.tr"
    long long catch_dispatch = (-1LL);
#line 853 "src/mir.tr"
    if ((catches->len > 0LL)) {
#line 853 "src/mir.tr"
        catch_dispatch = MirBuilder_new_block(b);
    }
#line 854 "src/mir.tr"
    long long fin_bb = MirBuilder_new_block(b);
#line 855 "src/mir.tr"
    long long after_bb = MirBuilder_new_block(b);
#line 856 "src/mir.tr"
    if ((!MirBuilder_terminated(b))) {
#line 856 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_entry));
    }
#line 857 "src/mir.tr"
    b->cur = try_entry;
#line 858 "src/mir.tr"
    if ((catch_dispatch >= 0LL)) {
#line 859 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TBranch(((HirExpr*)(intptr_t)(0LL)), try_body_bb, catch_dispatch));
    } else {
#line 861 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_body_bb));
    }
#line 862 "src/mir.tr"
    List_i64_append(b->try_catch_targets, catch_dispatch);
#line 863 "src/mir.tr"
    List_ptr_append(b->try_finally_blocks, _tr_obj_retain(finally_b));
#line 864 "src/mir.tr"
    List_i64_append(b->try_loop_depth, b->loop_break->len);
#line 865 "src/mir.tr"
    b->cur = try_body_bb;
#line 866 "src/mir.tr"
    lower_stmts(b, try_body);
#line 867 "src/mir.tr"
    if ((!MirBuilder_terminated(b))) {
#line 867 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TGoto(fin_bb));
    }
#line 868 "src/mir.tr"
    List_i64_pop(b->try_catch_targets);
#line 869 "src/mir.tr"
    if ((catch_dispatch >= 0LL)) {
#line 870 "src/mir.tr"
        long long cur_disp = catch_dispatch;
#line 871 "src/mir.tr"
        long long tci = 0LL;
#line 872 "src/mir.tr"
        while ((tci < catches->len)) {
#line 873 "src/mir.tr"
            HirCatchClause* tcc = _TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, tci)));
#line 874 "src/mir.tr"
            long long cb = MirBuilder_new_block(b);
#line 875 "src/mir.tr"
            b->cur = cur_disp;
#line 876 "src/mir.tr"
            if (((tci + 1LL) < catches->len)) {
#line 877 "src/mir.tr"
                long long next_disp = MirBuilder_new_block(b);
#line 878 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TBranch(((HirExpr*)(intptr_t)(0LL)), cb, next_disp));
#line 879 "src/mir.tr"
                cur_disp = next_disp;
            } else {
#line 881 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(cb));
            }
#line 882 "src/mir.tr"
            b->cur = cb;
#line 883 "src/mir.tr"
            if (((!_tr_str_eqv((tcc->err_name), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((tcc->err_name), (_tr_str_lit_len("_", 1LL)))))) {
#line 884 "src/mir.tr"
                ({ TrStr _apt_t2642 = _tr_str_retain(tcc->err_name); MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(_apt_t2642, ((HirExpr*)(intptr_t)(0LL)))); _tr_str_release(_apt_t2642); });
            }
#line 885 "src/mir.tr"
            lower_stmts(b, tcc->body);
#line 886 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 886 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fin_bb));
            }
#line 887 "src/mir.tr"
            tci = (tci + 1LL);
        }
    }
#line 888 "src/mir.tr"
    { __auto_type _ds_t2643 = ((HirBlock*)List_ptr_pop(b->try_finally_blocks)); _tr_obj_release(_ds_t2643, _trdrop_HirBlock); }
#line 889 "src/mir.tr"
    List_i64_pop(b->try_loop_depth);
#line 890 "src/mir.tr"
    b->cur = fin_bb;
#line 891 "src/mir.tr"
    lower_stmts(b, finally_b);
#line 892 "src/mir.tr"
    if ((!MirBuilder_terminated(b))) {
#line 892 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TGoto(after_bb));
    }
#line 893 "src/mir.tr"
    b->cur = after_bb;
}

__attribute__((hot)) void lower_expr_effects(MirBuilder* b, HirExpr* e) {
#line 897 "src/mir.tr"
    if (((!b->total_mode) || (((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL))))) {
#line 897 "src/mir.tr"
        return;
    }
#line 898 "src/mir.tr"
    if ((!_expr_has_cf(e))) {
#line 898 "src/mir.tr"
        return;
    }
#line 899 "src/mir.tr"
    __auto_type _t2644 = _TR_PTR_DEREF(e);
    if (_t2644.tag == HirExpr_ETryExpr) {
        __auto_type inner = _t2644.data.ETryExpr.expr;
#line 901 "src/mir.tr"
        lower_expr_effects(b, inner);
#line 902 "src/mir.tr"
        long long ok_bb = MirBuilder_new_block(b);
#line 903 "src/mir.tr"
        long long err_bb = MirBuilder_new_block(b);
#line 904 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TUnwindBranch(inner, ok_bb, err_bb));
#line 905 "src/mir.tr"
        b->cur = err_bb;
#line 906 "src/mir.tr"
        lower_enclosing_finallies(b, 0LL);
#line 907 "src/mir.tr"
        lower_defers(b);
#line 908 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 908 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 909 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TRaise(((HirExpr*)(intptr_t)(0LL))));
#line 910 "src/mir.tr"
        b->cur = ok_bb;
    } else if (_t2644.tag == HirExpr_EDo) {
        __auto_type body = _t2644.data.EDo.body;
#line 912 "src/mir.tr"
        lower_stmts(b, body);
    } else if (_t2644.tag == HirExpr_ETry) {
        __auto_type tb = _t2644.data.ETry.try_body;
__auto_type cs = _t2644.data.ETry.catches;
__auto_type fb = _t2644.data.ETry.finally_b;
#line 914 "src/mir.tr"
        lower_try_total(b, tb, cs, fb);
    } else if (_t2644.tag == HirExpr_EMatchExpr) {
        __auto_type subj = _t2644.data.EMatchExpr.subj;
__auto_type arms = _t2644.data.EMatchExpr.arms;
#line 916 "src/mir.tr"
        lower_expr_effects(b, subj);
#line 917 "src/mir.tr"
        long long me_exit = MirBuilder_new_block(b);
#line 918 "src/mir.tr"
        long long mai = 0LL;
#line 919 "src/mir.tr"
        while ((mai < arms->len)) {
#line 920 "src/mir.tr"
            HirMatchArm* marm = ((HirMatchArm*)List_ptr_get(arms, mai));
#line 921 "src/mir.tr"
            long long arm_body = MirBuilder_new_block(b);
#line 922 "src/mir.tr"
            long long arm_next = MirBuilder_new_block(b);
#line 923 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(subj, arm_body, arm_next));
#line 924 "src/mir.tr"
            b->cur = arm_body;
#line 925 "src/mir.tr"
            _lower_pat_bindings(b, marm->pat, subj);
#line 926 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(marm->guard)) != ((unsigned long long)(0LL)))) {
#line 927 "src/mir.tr"
                lower_expr_effects(b, marm->guard);
#line 928 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(marm->guard));
            }
#line 929 "src/mir.tr"
            lower_stmts(b, marm->body);
#line 930 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 930 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(me_exit));
            }
#line 931 "src/mir.tr"
            b->cur = arm_next;
#line 932 "src/mir.tr"
            mai = (mai + 1LL);
        }
#line 933 "src/mir.tr"
        if ((!MirBuilder_terminated(b))) {
#line 933 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(me_exit));
        }
#line 934 "src/mir.tr"
        b->cur = me_exit;
    } else if (_t2644.tag == HirExpr_ELoop) {
        __auto_type body = _t2644.data.ELoop.body;
#line 936 "src/mir.tr"
        long long l_hdr = MirBuilder_new_block(b);
#line 937 "src/mir.tr"
        long long l_exit = MirBuilder_new_block(b);
#line 938 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TGoto(l_hdr));
#line 939 "src/mir.tr"
        b->cur = l_hdr;
#line 940 "src/mir.tr"
        List_i64_append(b->loop_continue, l_hdr);
#line 941 "src/mir.tr"
        List_i64_append(b->loop_break, l_exit);
#line 942 "src/mir.tr"
        lower_stmts(b, body);
#line 943 "src/mir.tr"
        List_i64_pop(b->loop_continue);
#line 944 "src/mir.tr"
        List_i64_pop(b->loop_break);
#line 945 "src/mir.tr"
        if ((!MirBuilder_terminated(b))) {
#line 945 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(l_hdr));
        }
#line 946 "src/mir.tr"
        b->cur = l_exit;
    } else if (_t2644.tag == HirExpr_EWhileExpr) {
        __auto_type cond = _t2644.data.EWhileExpr.cond;
__auto_type body = _t2644.data.EWhileExpr.body;
__auto_type else_body = _t2644.data.EWhileExpr.else_body;
#line 948 "src/mir.tr"
        long long w_hdr = MirBuilder_new_block(b);
#line 949 "src/mir.tr"
        long long w_body = MirBuilder_new_block(b);
#line 950 "src/mir.tr"
        long long w_else = MirBuilder_new_block(b);
#line 951 "src/mir.tr"
        long long w_exit = MirBuilder_new_block(b);
#line 952 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TGoto(w_hdr));
#line 953 "src/mir.tr"
        b->cur = w_hdr;
#line 954 "src/mir.tr"
        lower_expr_effects(b, cond);
#line 955 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, w_body, w_else));
#line 956 "src/mir.tr"
        b->cur = w_body;
#line 957 "src/mir.tr"
        List_i64_append(b->loop_continue, w_hdr);
#line 958 "src/mir.tr"
        List_i64_append(b->loop_break, w_exit);
#line 959 "src/mir.tr"
        lower_stmts(b, body);
#line 960 "src/mir.tr"
        List_i64_pop(b->loop_continue);
#line 961 "src/mir.tr"
        List_i64_pop(b->loop_break);
#line 962 "src/mir.tr"
        if ((!MirBuilder_terminated(b))) {
#line 962 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(w_hdr));
        }
#line 963 "src/mir.tr"
        b->cur = w_else;
#line 964 "src/mir.tr"
        lower_stmts(b, else_body);
#line 965 "src/mir.tr"
        if ((!MirBuilder_terminated(b))) {
#line 965 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(w_exit));
        }
#line 966 "src/mir.tr"
        b->cur = w_exit;
    } else if (_t2644.tag == HirExpr_EIfElse) {
        __auto_type c = _t2644.data.EIfElse.cond;
__auto_type t = _t2644.data.EIfElse.then_e;
__auto_type f = _t2644.data.EIfElse.else_e;
#line 968 "src/mir.tr"
        lower_expr_effects(b, c);
#line 969 "src/mir.tr"
        if ((_expr_has_cf(t) || _expr_has_cf(f))) {
#line 970 "src/mir.tr"
            long long tb = MirBuilder_new_block(b);
#line 971 "src/mir.tr"
            long long eb = MirBuilder_new_block(b);
#line 972 "src/mir.tr"
            long long jb = MirBuilder_new_block(b);
#line 973 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(c, tb, eb));
#line 974 "src/mir.tr"
            b->cur = tb;
#line 975 "src/mir.tr"
            lower_expr_effects(b, t);
#line 976 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 976 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 977 "src/mir.tr"
            b->cur = eb;
#line 978 "src/mir.tr"
            lower_expr_effects(b, f);
#line 979 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 979 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 980 "src/mir.tr"
            b->cur = jb;
        }
    } else if (_t2644.tag == HirExpr_EBinOp) {
        __auto_type l = _t2644.data.EBinOp.left;
__auto_type r = _t2644.data.EBinOp.right;
#line 982 "src/mir.tr"
        lower_expr_effects(b, l);
#line 983 "src/mir.tr"
        lower_expr_effects(b, r);
    } else if (_t2644.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2644.data.EUnaryOp.expr;
        lower_expr_effects(b, x);
    } else if (_t2644.tag == HirExpr_ECall) {
        __auto_type callee = _t2644.data.ECall.callee;
__auto_type args = _t2644.data.ECall.args;
#line 986 "src/mir.tr"
        lower_expr_effects(b, callee);
#line 987 "src/mir.tr"
        long long i = 0LL;
#line 988 "src/mir.tr"
        while ((i < args->len)) {
#line 989 "src/mir.tr"
            lower_expr_effects(b, ((HirExpr*)List_ptr_get(args, i)));
#line 990 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2644.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2644.data.EMethodCall.obj;
__auto_type args = _t2644.data.EMethodCall.args;
#line 992 "src/mir.tr"
        lower_expr_effects(b, obj);
#line 993 "src/mir.tr"
        long long i = 0LL;
#line 994 "src/mir.tr"
        while ((i < args->len)) {
#line 995 "src/mir.tr"
            lower_expr_effects(b, ((HirExpr*)List_ptr_get(args, i)));
#line 996 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2644.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2644.data.EPropAccess.obj;
        lower_expr_effects(b, obj);
    } else if (_t2644.tag == HirExpr_EIndex) {
        __auto_type obj = _t2644.data.EIndex.obj;
__auto_type idx = _t2644.data.EIndex._tr_v_index;
#line 999 "src/mir.tr"
        lower_expr_effects(b, obj);
#line 1000 "src/mir.tr"
        lower_expr_effects(b, idx);
    } else if (_t2644.tag == HirExpr_ECast) {
        __auto_type x = _t2644.data.ECast.expr;
        lower_expr_effects(b, x);
    } else if (_t2644.tag == HirExpr_EAwait) {
        __auto_type x = _t2644.data.EAwait.expr;
        lower_expr_effects(b, x);
    } else if (_t2644.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2644.data.EAwaitTimeout.expr;
__auto_type t = _t2644.data.EAwaitTimeout.timeout_ms;
#line 1004 "src/mir.tr"
        lower_expr_effects(b, x);
#line 1005 "src/mir.tr"
        lower_expr_effects(b, t);
    } else if (_t2644.tag == HirExpr_EYield) {
        __auto_type x = _t2644.data.EYield.expr;
        lower_expr_effects(b, x);
    } else if (_t2644.tag == HirExpr_EFString) {
        __auto_type parts = _t2644.data.EFString.parts;
#line 1008 "src/mir.tr"
        long long i = 0LL;
#line 1009 "src/mir.tr"
        while ((i < parts->len)) {
#line 1010 "src/mir.tr"
            HirFStringPart* p = ((HirFStringPart*)List_ptr_get(parts, i));
#line 1011 "src/mir.tr"
            if (p->is_expr) {
#line 1011 "src/mir.tr"
                lower_expr_effects(b, p->expr);
            }
#line 1012 "src/mir.tr"
            long long si = 0LL;
#line 1013 "src/mir.tr"
            while ((si < p->spec_args->len)) {
#line 1014 "src/mir.tr"
                lower_expr_effects(b, ((HirExpr*)List_ptr_get(p->spec_args, si)));
#line 1015 "src/mir.tr"
                si = (si + 1LL);
            }
#line 1016 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2644.tag == HirExpr_EList) {
        __auto_type items = _t2644.data.EList.items;
#line 1018 "src/mir.tr"
        long long i = 0LL;
#line 1019 "src/mir.tr"
        while ((i < items->len)) {
#line 1020 "src/mir.tr"
            lower_expr_effects(b, ((HirExpr*)List_ptr_get(items, i)));
#line 1021 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2644.tag == HirExpr_ESet) {
        __auto_type items = _t2644.data.ESet.items;
#line 1023 "src/mir.tr"
        long long i = 0LL;
#line 1024 "src/mir.tr"
        while ((i < items->len)) {
#line 1025 "src/mir.tr"
            lower_expr_effects(b, ((HirExpr*)List_ptr_get(items, i)));
#line 1026 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2644.tag == HirExpr_ETuple) {
        __auto_type items = _t2644.data.ETuple.items;
#line 1028 "src/mir.tr"
        long long i = 0LL;
#line 1029 "src/mir.tr"
        while ((i < items->len)) {
#line 1030 "src/mir.tr"
            lower_expr_effects(b, ((HirExpr*)List_ptr_get(items, i)));
#line 1031 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2644.tag == HirExpr_EDict) {
        __auto_type ks = _t2644.data.EDict.keys;
__auto_type vs = _t2644.data.EDict.vals;
#line 1033 "src/mir.tr"
        long long i = 0LL;
#line 1034 "src/mir.tr"
        while ((i < ks->len)) {
#line 1035 "src/mir.tr"
            lower_expr_effects(b, ((HirExpr*)List_ptr_get(ks, i)));
#line 1036 "src/mir.tr"
            i = (i + 1LL);
        }
#line 1037 "src/mir.tr"
        long long j = 0LL;
#line 1038 "src/mir.tr"
        while ((j < vs->len)) {
#line 1039 "src/mir.tr"
            lower_expr_effects(b, ((HirExpr*)List_ptr_get(vs, j)));
#line 1040 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (_t2644.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2644.data.ESuperMethodCall.args;
#line 1042 "src/mir.tr"
        long long i = 0LL;
#line 1043 "src/mir.tr"
        while ((i < args->len)) {
#line 1044 "src/mir.tr"
            lower_expr_effects(b, ((HirExpr*)List_ptr_get(args, i)));
#line 1045 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2644.tag == HirExpr_ESlice) {
        __auto_type s = _t2644.data.ESlice.start;
__auto_type e2 = _t2644.data.ESlice.stop;
__auto_type st = _t2644.data.ESlice.step;
#line 1047 "src/mir.tr"
        lower_expr_effects(b, s);
#line 1048 "src/mir.tr"
        lower_expr_effects(b, e2);
#line 1049 "src/mir.tr"
        lower_expr_effects(b, st);
    } else if (_t2644.tag == HirExpr_ERange) {
        __auto_type s = _t2644.data.ERange.start;
__auto_type e2 = _t2644.data.ERange.end;
#line 1051 "src/mir.tr"
        lower_expr_effects(b, s);
#line 1052 "src/mir.tr"
        lower_expr_effects(b, e2);
    } else if (_t2644.tag == HirExpr_EListComp) {
        __auto_type el = _t2644.data.EListComp.element;
__auto_type gens = _t2644.data.EListComp.generators;
#line 1054 "src/mir.tr"
        long long i = 0LL;
#line 1055 "src/mir.tr"
        while ((i < gens->len)) {
#line 1056 "src/mir.tr"
            HirComprehension* g = _TR_PTR_DEREF(((HirComprehension**)List_ptr_get(gens, i)));
#line 1057 "src/mir.tr"
            lower_expr_effects(b, g->iter);
#line 1058 "src/mir.tr"
            long long ji = 0LL;
#line 1059 "src/mir.tr"
            while ((ji < g->ifs->len)) {
#line 1060 "src/mir.tr"
                lower_expr_effects(b, ((HirExpr*)List_ptr_get(g->ifs, ji)));
#line 1061 "src/mir.tr"
                ji = (ji + 1LL);
            }
#line 1062 "src/mir.tr"
            i = (i + 1LL);
        }
#line 1063 "src/mir.tr"
        lower_expr_effects(b, el);
    } else if (_t2644.tag == HirExpr_EGeneratorExpr) {
        __auto_type el = _t2644.data.EGeneratorExpr.element;
__auto_type gens = _t2644.data.EGeneratorExpr.generators;
#line 1065 "src/mir.tr"
        long long i = 0LL;
#line 1066 "src/mir.tr"
        while ((i < gens->len)) {
#line 1067 "src/mir.tr"
            HirComprehension* g = _TR_PTR_DEREF(((HirComprehension**)List_ptr_get(gens, i)));
#line 1068 "src/mir.tr"
            lower_expr_effects(b, g->iter);
#line 1069 "src/mir.tr"
            long long ji = 0LL;
#line 1070 "src/mir.tr"
            while ((ji < g->ifs->len)) {
#line 1071 "src/mir.tr"
                lower_expr_effects(b, ((HirExpr*)List_ptr_get(g->ifs, ji)));
#line 1072 "src/mir.tr"
                ji = (ji + 1LL);
            }
#line 1073 "src/mir.tr"
            i = (i + 1LL);
        }
#line 1074 "src/mir.tr"
        lower_expr_effects(b, el);
    } else if (1) {
        __auto_type _ = _t2644;
        /* pass */
    }
}

__attribute__((hot)) bool _needs_anf_temp(HirExpr* e) {
#line 1082 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 1082 "src/mir.tr"
        return false;
    }
#line 1083 "src/mir.tr"
    __auto_type _t2645 = _TR_PTR_DEREF(e);
    if (_t2645.tag == HirExpr_ECall) {
        return true;
    } else if (_t2645.tag == HirExpr_EMethodCall) {
        return true;
    } else if (_t2645.tag == HirExpr_ESuperMethodCall) {
        return true;
    } else if (_t2645.tag == HirExpr_EList) {
        return true;
    } else if (_t2645.tag == HirExpr_ESet) {
        return true;
    } else if (_t2645.tag == HirExpr_EDict) {
        return true;
    } else if (_t2645.tag == HirExpr_ETuple) {
        return true;
    } else if (_t2645.tag == HirExpr_EFString) {
        return true;
    } else if (_t2645.tag == HirExpr_EClosure) {
        return true;
    } else if (_t2645.tag == HirExpr_EListComp) {
        return true;
    } else if (_t2645.tag == HirExpr_EGeneratorExpr) {
        return true;
    } else if (_t2645.tag == HirExpr_ETryExpr) {
        return true;
    } else if (_t2645.tag == HirExpr_EAwait) {
        return true;
    } else if (_t2645.tag == HirExpr_EAwaitTimeout) {
        return true;
    } else if (1) {
        __auto_type _ = _t2645;
        return false;
    }
}

__attribute__((hot)) void _anf_bind_operand(MirBuilder* b, HirExpr* e) {
#line 1101 "src/mir.tr"
    if (((!b->total_mode) || (((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL))))) {
#line 1101 "src/mir.tr"
        return;
    }
#line 1102 "src/mir.tr"
    anf_lower_children(b, e);
#line 1103 "src/mir.tr"
    if (_needs_anf_temp(e)) {
#line 1104 "src/mir.tr"
        TrStr tmp = MirBuilder_new_anf_tmp(b);
#line 1105 "src/mir.tr"
        MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(tmp, e));
        _tr_str_release(tmp);
    }
}

__attribute__((hot)) void anf_lower_children(MirBuilder* b, HirExpr* e) {
#line 1108 "src/mir.tr"
    if (((!b->total_mode) || (((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL))))) {
#line 1108 "src/mir.tr"
        return;
    }
#line 1109 "src/mir.tr"
    __auto_type _t2646 = _TR_PTR_DEREF(e);
    if (_t2646.tag == HirExpr_EBinOp) {
        __auto_type l = _t2646.data.EBinOp.left;
__auto_type r = _t2646.data.EBinOp.right;
#line 1111 "src/mir.tr"
        _anf_bind_operand(b, l);
#line 1112 "src/mir.tr"
        _anf_bind_operand(b, r);
    } else if (_t2646.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2646.data.EUnaryOp.expr;
        _anf_bind_operand(b, x);
    } else if (_t2646.tag == HirExpr_ECall) {
        __auto_type callee = _t2646.data.ECall.callee;
__auto_type args = _t2646.data.ECall.args;
#line 1115 "src/mir.tr"
        _anf_bind_operand(b, callee);
#line 1116 "src/mir.tr"
        long long i = 0LL;
#line 1117 "src/mir.tr"
        while ((i < args->len)) {
#line 1118 "src/mir.tr"
            _anf_bind_operand(b, ((HirExpr*)List_ptr_get(args, i)));
#line 1119 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2646.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2646.data.EMethodCall.obj;
__auto_type args = _t2646.data.EMethodCall.args;
#line 1121 "src/mir.tr"
        _anf_bind_operand(b, obj);
#line 1122 "src/mir.tr"
        long long i = 0LL;
#line 1123 "src/mir.tr"
        while ((i < args->len)) {
#line 1124 "src/mir.tr"
            _anf_bind_operand(b, ((HirExpr*)List_ptr_get(args, i)));
#line 1125 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2646.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2646.data.ESuperMethodCall.args;
#line 1127 "src/mir.tr"
        long long i = 0LL;
#line 1128 "src/mir.tr"
        while ((i < args->len)) {
#line 1129 "src/mir.tr"
            _anf_bind_operand(b, ((HirExpr*)List_ptr_get(args, i)));
#line 1130 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2646.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2646.data.EPropAccess.obj;
        _anf_bind_operand(b, obj);
    } else if (_t2646.tag == HirExpr_EIndex) {
        __auto_type obj = _t2646.data.EIndex.obj;
__auto_type idx = _t2646.data.EIndex._tr_v_index;
#line 1133 "src/mir.tr"
        _anf_bind_operand(b, obj);
#line 1134 "src/mir.tr"
        _anf_bind_operand(b, idx);
    } else if (_t2646.tag == HirExpr_ECast) {
        __auto_type x = _t2646.data.ECast.expr;
        _anf_bind_operand(b, x);
    } else if (_t2646.tag == HirExpr_EAwait) {
        __auto_type x = _t2646.data.EAwait.expr;
        _anf_bind_operand(b, x);
    } else if (_t2646.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2646.data.EAwaitTimeout.expr;
__auto_type t = _t2646.data.EAwaitTimeout.timeout_ms;
#line 1138 "src/mir.tr"
        _anf_bind_operand(b, x);
#line 1139 "src/mir.tr"
        _anf_bind_operand(b, t);
    } else if (_t2646.tag == HirExpr_EYield) {
        __auto_type x = _t2646.data.EYield.expr;
        _anf_bind_operand(b, x);
    } else if (_t2646.tag == HirExpr_ETryExpr) {
        __auto_type inner = _t2646.data.ETryExpr.expr;
        _anf_bind_operand(b, inner);
    } else if (_t2646.tag == HirExpr_EIfElse) {
        __auto_type c = _t2646.data.EIfElse.cond;
__auto_type t = _t2646.data.EIfElse.then_e;
__auto_type f = _t2646.data.EIfElse.else_e;
#line 1143 "src/mir.tr"
        _anf_bind_operand(b, c);
#line 1144 "src/mir.tr"
        _anf_bind_operand(b, t);
#line 1145 "src/mir.tr"
        _anf_bind_operand(b, f);
    } else if (_t2646.tag == HirExpr_EList) {
        __auto_type items = _t2646.data.EList.items;
#line 1147 "src/mir.tr"
        long long i = 0LL;
#line 1148 "src/mir.tr"
        while ((i < items->len)) {
#line 1149 "src/mir.tr"
            _anf_bind_operand(b, ((HirExpr*)List_ptr_get(items, i)));
#line 1150 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2646.tag == HirExpr_ESet) {
        __auto_type items = _t2646.data.ESet.items;
#line 1152 "src/mir.tr"
        long long i = 0LL;
#line 1153 "src/mir.tr"
        while ((i < items->len)) {
#line 1154 "src/mir.tr"
            _anf_bind_operand(b, ((HirExpr*)List_ptr_get(items, i)));
#line 1155 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2646.tag == HirExpr_ETuple) {
        __auto_type items = _t2646.data.ETuple.items;
#line 1157 "src/mir.tr"
        long long i = 0LL;
#line 1158 "src/mir.tr"
        while ((i < items->len)) {
#line 1159 "src/mir.tr"
            _anf_bind_operand(b, ((HirExpr*)List_ptr_get(items, i)));
#line 1160 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2646.tag == HirExpr_EDict) {
        __auto_type ks = _t2646.data.EDict.keys;
__auto_type vs = _t2646.data.EDict.vals;
#line 1162 "src/mir.tr"
        long long i = 0LL;
#line 1163 "src/mir.tr"
        while ((i < ks->len)) {
#line 1164 "src/mir.tr"
            _anf_bind_operand(b, ((HirExpr*)List_ptr_get(ks, i)));
#line 1165 "src/mir.tr"
            i = (i + 1LL);
        }
#line 1166 "src/mir.tr"
        long long j = 0LL;
#line 1167 "src/mir.tr"
        while ((j < vs->len)) {
#line 1168 "src/mir.tr"
            _anf_bind_operand(b, ((HirExpr*)List_ptr_get(vs, j)));
#line 1169 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (_t2646.tag == HirExpr_EFString) {
        __auto_type parts = _t2646.data.EFString.parts;
#line 1171 "src/mir.tr"
        long long i = 0LL;
#line 1172 "src/mir.tr"
        while ((i < parts->len)) {
#line 1173 "src/mir.tr"
            HirFStringPart* p = ((HirFStringPart*)List_ptr_get(parts, i));
#line 1174 "src/mir.tr"
            if (p->is_expr) {
#line 1174 "src/mir.tr"
                _anf_bind_operand(b, p->expr);
            }
#line 1175 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2646.tag == HirExpr_ESlice) {
        __auto_type s = _t2646.data.ESlice.start;
__auto_type e2 = _t2646.data.ESlice.stop;
__auto_type st = _t2646.data.ESlice.step;
#line 1177 "src/mir.tr"
        _anf_bind_operand(b, s);
#line 1178 "src/mir.tr"
        _anf_bind_operand(b, e2);
#line 1179 "src/mir.tr"
        _anf_bind_operand(b, st);
    } else if (_t2646.tag == HirExpr_ERange) {
        __auto_type s = _t2646.data.ERange.start;
__auto_type e2 = _t2646.data.ERange.end;
#line 1181 "src/mir.tr"
        _anf_bind_operand(b, s);
#line 1182 "src/mir.tr"
        _anf_bind_operand(b, e2);
    } else if (1) {
        __auto_type _ = _t2646;
        /* pass */
    }
}

__attribute__((hot)) void lower_stmts(MirBuilder* b, HirBlock* hb) {
#line 1187 "src/mir.tr"
    HirBlock* saved_hb = _tr_obj_retain(b->cur_hb);
#line 1188 "src/mir.tr"
    long long saved_facts = b->ix_facts->len;
#line 1189 "src/mir.tr"
    HirBlock* _cltmp_t2647 = _tr_obj_retain(hb);
    _tr_obj_release(b->cur_hb, _trdrop_HirBlock);
    b->cur_hb = _cltmp_t2647;
#line 1190 "src/mir.tr"
    long long i = 0LL;
#line 1191 "src/mir.tr"
    while ((i < hb->stmts->len)) {
#line 1192 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 1195 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 1196 "src/mir.tr"
        HirStmt* sp = ((HirStmt*)List_ptr_get(hb->stmts, i));
#line 1197 "src/mir.tr"
        __auto_type _t2648 = _raise_view(_TR_PTR_DEREF(sp));
        if (_t2648.tag == HirStmt_SLet) {
            __auto_type nm = _t2648.data.SLet.name;
__auto_type slet_m = _t2648.data.SLet.is_mut;
__auto_type slet_ty = _t2648.data.SLet.ty;
__auto_type val = _t2648.data.SLet.val;
#line 1199 "src/mir.tr"
            lower_expr_effects(b, val);
#line 1200 "src/mir.tr"
            anf_lower_children(b, val);
#line 1201 "src/mir.tr"
            if (b->total_mode) {
#line 1202 "src/mir.tr"
                AstType* _sty = slet_ty;
#line 1203 "src/mir.tr"
                if ((((_tr_str_eqv((_sty->name), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((_sty->name), (_tr_str_lit_len("auto", 4LL)))) || _tr_str_eqv((_sty->name), (_tr_str_lit_len("any", 3LL)))) && (((unsigned long long)(intptr_t)(val)) != ((unsigned long long)(0LL))))) {
#line 1204 "src/mir.tr"
                    _sty = hir_expr_type(val);
                }
#line 1205 "src/mir.tr"
                ({ __auto_type _ord_t2649 = (_is_rc_ty(_sty)); _tr_dict_setv(b->place_rc, nm, _ord_t2649); });
#line 1206 "src/mir.tr"
                if (_is_raii_ty(_sty)) {
#line 1206 "src/mir.tr"
                    bool _rp = LiveSet_add(b->raii_pinned, nm);
                }
            }
#line 1207 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(nm, val));
#line 1210 "src/mir.tr"
            if (((((!slet_m) && (!slet_ty->is_borrow)) && _tr_dict_containsv(b->ix_stable, nm)) && (((long long)(uintptr_t)_tr_dict_getv(b->ix_stable, nm)) == 1LL))) {
#line 1212 "src/mir.tr"
                b->ix_loop_ok = 1LL;
#line 1213 "src/mir.tr"
                TrStr sk = _pl_index_key_b(b, val);
#line 1214 "src/mir.tr"
                b->ix_loop_ok = 0LL;
#line 1215 "src/mir.tr"
                if ((_tr_str_eqv((sk), (_tr_str_lit_len("", 0LL))) && (b->loop_continue->len == 0LL))) {
#line 1215 "src/mir.tr"
                    TrStr _strtmp_t2650 = _tr_strx_concatv((nm), (_tr_str_lit_len("@0", 2LL)));
                    _tr_str_release(sk);
                    sk = _strtmp_t2650;
                }
#line 1216 "src/mir.tr"
                if ((!_tr_str_eqv((sk), (_tr_str_lit_len("", 0LL))))) {
#line 1216 "src/mir.tr"
                    _tr_dict_set_str(b->ix_canon, _tr_strz(nm), _tr_str_box(_tr_str_retain(sk)));
                }
                _tr_str_release(sk);
            }
#line 1221 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(val)) != ((unsigned long long)(0LL)))) {
#line 1222 "src/mir.tr"
                __auto_type _t2651 = _TR_PTR_DEREF(val);
                if (_t2651.tag == HirExpr_EClosure) {
                    __auto_type ccaps = _t2651.data.EClosure.captures;
#line 1224 "src/mir.tr"
                    long long cci = 0LL;
#line 1225 "src/mir.tr"
                    while ((cci < ccaps->len)) {
#line 1226 "src/mir.tr"
                        if ((!((HirParam*)List_ptr_get(ccaps, cci))->by_val)) {
#line 1226 "src/mir.tr"
                            ({ TrStr _apt_t2652 = _tr_str_retain(((HirParam*)List_ptr_get(ccaps, cci))->name); MirBuilder_record_borrow(b, nm, _apt_t2652, false); _tr_str_release(_apt_t2652); });
                        }
#line 1227 "src/mir.tr"
                        cci = (cci + 1LL);
                    }
                } else if (1) {
                    __auto_type _ = _t2651;
                    /* pass */
                }
            }
#line 1232 "src/mir.tr"
            if ((slet_ty->is_borrow && (((unsigned long long)(intptr_t)(val)) != ((unsigned long long)(0LL))))) {
#line 1233 "src/mir.tr"
                bool _slet_mut = false;
#line 1234 "src/mir.tr"
                __auto_type _t2653 = _TR_PTR_DEREF(sp);
                if (_t2653.tag == HirStmt_SLet) {
                    __auto_type _sm = _t2653.data.SLet.is_mut;
                    _slet_mut = _sm;
                } else if (1) {
                    __auto_type _ = _t2653;
                    /* pass */
                }
#line 1237 "src/mir.tr"
                __auto_type _t2654 = _TR_PTR_DEREF(val);
                if (_t2654.tag == HirExpr_EIdent) {
                    __auto_type src_nm = _t2654.data.EIdent.name;
                    MirBuilder_record_borrow(b, nm, src_nm, (_slet_mut || slet_ty->is_mut_borrow));
                } else if (_t2654.tag == HirExpr_EMethodCall) {
                    __auto_type mobj = _t2654.data.EMethodCall.obj;
__auto_type mmethod = _t2654.data.EMethodCall.method;
#line 1244 "src/mir.tr"
                    if ((_tr_str_eqv((mmethod), (_tr_str_lit_len("get", 3LL))) || _tr_str_eqv((mmethod), (_tr_str_lit_len("get_or", 6LL))))) {
#line 1245 "src/mir.tr"
                        __auto_type _t2655 = _TR_PTR_DEREF(mobj);
                        if (_t2655.tag == HirExpr_EIdent) {
                            __auto_type cnm = _t2655.data.EIdent.name;
                            MirBuilder_record_coll_borrow(b, nm, cnm, (_slet_mut || slet_ty->is_mut_borrow));
                        } else if (1) {
                            __auto_type _ = _t2655;
                            /* pass */
                        }
                    }
                } else if (_t2654.tag == HirExpr_EPropAccess) {
#line 1250 "src/mir.tr"
                    TrStr pb_root = _pl_root(val);
#line 1251 "src/mir.tr"
                    if ((!_tr_str_eqv((pb_root), (_tr_str_lit_len("", 0LL))))) {
#line 1251 "src/mir.tr"
                        ({ TrStr _ord_t2656 = (_pl_path_bl(b, val)); __auto_type _ord_t2657 = ((_slet_mut || slet_ty->is_mut_borrow)); MirBuilder_record_path_borrow(b, nm, pb_root, _ord_t2656, _ord_t2657); _tr_str_release(_ord_t2656); });
                    }
                    _tr_str_release(pb_root);
                } else if (_t2654.tag == HirExpr_EIndex) {
                    __auto_type iobj = _t2654.data.EIndex.obj;
#line 1254 "src/mir.tr"
                    __auto_type _t2658 = _TR_PTR_DEREF(iobj);
                    if (_t2658.tag == HirExpr_EIdent) {
                        __auto_type cnm2 = _t2658.data.EIdent.name;
#line 1256 "src/mir.tr"
                        MirBuilder_record_coll_borrow(b, nm, cnm2, (_slet_mut || slet_ty->is_mut_borrow));
#line 1257 "src/mir.tr"
                        __auto_type _asg_t2659 = _pl_path_bl(b, val);
                        ((BorrowEdge*)List_ptr_get(b->borrows, (b->borrows->len - 1LL)))->chk_path = _tr_str_retain(_asg_t2659);
                        _tr_str_release(_asg_t2659);
                    } else if (_t2658.tag == HirExpr_EPropAccess) {
#line 1262 "src/mir.tr"
                        TrStr ib_root = _pl_root(iobj);
#line 1263 "src/mir.tr"
                        if ((!_tr_str_eqv((ib_root), (_tr_str_lit_len("", 0LL))))) {
#line 1264 "src/mir.tr"
                            ({ TrStr _ord_t2660 = (_pl_path_bl(b, val)); __auto_type _ord_t2661 = ((_slet_mut || slet_ty->is_mut_borrow)); MirBuilder_record_path_borrow(b, nm, ib_root, _ord_t2660, _ord_t2661); _tr_str_release(_ord_t2660); });
#line 1265 "src/mir.tr"
                            ((BorrowEdge*)List_ptr_get(b->borrows, (b->borrows->len - 1LL)))->check_only = true;
                        }
                        _tr_str_release(ib_root);
                    } else if (1) {
                        __auto_type _ = _t2658;
                        /* pass */
                    }
                } else if (1) {
                    __auto_type _ = _t2654;
                    /* pass */
                }
            }
        } else if (_t2648.tag == HirStmt_SAssign) {
            __auto_type tgt = _t2648.data.SAssign.target;
__auto_type val = _t2648.data.SAssign.val;
#line 1269 "src/mir.tr"
            lower_expr_effects(b, val);
#line 1270 "src/mir.tr"
            anf_lower_children(b, val);
#line 1273 "src/mir.tr"
            __auto_type _t2662 = _TR_PTR_DEREF(tgt);
            if (_t2662.tag == HirExpr_EIdent) {
                __auto_type tn = _t2662.data.EIdent.name;
                MirBuilder_push_stmt(b, MirStmt_ctor_MAssign(tn, val));
            } else if (1) {
                __auto_type _ = _t2662;
#line 1276 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(val));
#line 1277 "src/mir.tr"
                TrStr pw_root = _pl_root(tgt);
#line 1278 "src/mir.tr"
                if ((!_tr_str_eqv((pw_root), (_tr_str_lit_len("", 0LL))))) {
#line 1278 "src/mir.tr"
                    ({ TrStr _at_t2663 = (_pl_path_bl(b, tgt)); MirBuilder_record_pwrite(b, pw_root, _at_t2663); _tr_str_release(_at_t2663); });
                }
#line 1280 "src/mir.tr"
                if (((!_tr_str_eqv((pw_root), (_tr_str_lit_len("", 0LL)))) && hir_expr_type(tgt)->is_borrow)) {
#line 1281 "src/mir.tr"
                    TrStr fr_src = _pl_root(val);
#line 1282 "src/mir.tr"
                    if (((!_tr_str_eqv((fr_src), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fr_src), (pw_root))))) {
#line 1283 "src/mir.tr"
                        __auto_type _t2664 = _TR_PTR_DEREF(val);
                        if (_t2664.tag == HirExpr_EIdent) {
                            MirBuilder_record_borrow(b, pw_root, fr_src, false);
                        } else if (1) {
                            __auto_type _ = _t2664;
                            ({ TrStr _at_t2665 = (_pl_path_b(b, val)); MirBuilder_record_path_borrow(b, pw_root, fr_src, _at_t2665, false); _tr_str_release(_at_t2665); });
                        }
                    }
                    _tr_str_release(fr_src);
                }
                _tr_str_release(pw_root);
            }
        } else if (_t2648.tag == HirStmt_SExpr) {
            __auto_type e = _t2648.data.SExpr.expr;
#line 1287 "src/mir.tr"
            lower_expr_effects(b, e);
#line 1288 "src/mir.tr"
            anf_lower_children(b, e);
#line 1289 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(e));
#line 1291 "src/mir.tr"
            __auto_type _t2666 = _TR_PTR_DEREF(e);
            if (_t2666.tag == HirExpr_EMethodCall) {
                __auto_type hobj = _t2666.data.EMethodCall.obj;
__auto_type hm = _t2666.data.EMethodCall.method;
__auto_type hargs = _t2666.data.EMethodCall.args;
#line 1293 "src/mir.tr"
                if (((_tr_str_eqv((hm), (_tr_str_lit_len("append", 6LL))) || _tr_str_eqv((hm), (_tr_str_lit_len("push", 4LL)))) || _tr_str_eqv((hm), (_tr_str_lit_len("insert", 6LL))))) {
#line 1294 "src/mir.tr"
                    __auto_type _t2667 = _TR_PTR_DEREF(hobj);
                    if (_t2667.tag == HirExpr_EIdent) {
                        __auto_type hname = _t2667.data.EIdent.name;
__auto_type hty = _t2667.data.EIdent.ty;
#line 1296 "src/mir.tr"
                        if (((hty->args->len > 0LL) && _TR_PTR_DEREF(((AstType**)List_ptr_get(hty->args, 0LL)))->is_borrow)) {
#line 1297 "src/mir.tr"
                            long long hai = 0LL;
#line 1298 "src/mir.tr"
                            while ((hai < hargs->len)) {
#line 1299 "src/mir.tr"
                                __auto_type _t2668 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(hargs, hai)));
                                if (_t2668.tag == HirExpr_EIdent) {
                                    __auto_type hsrc = _t2668.data.EIdent.name;
                                    MirBuilder_record_borrow(b, hname, hsrc, false);
                                } else if (1) {
                                    __auto_type _ = _t2668;
                                    /* pass */
                                }
#line 1302 "src/mir.tr"
                                hai = (hai + 1LL);
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t2667;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t2666;
                /* pass */
            }
        } else if (_t2648.tag == HirStmt_SReturn) {
            __auto_type v = _t2648.data.SReturn.val;
#line 1306 "src/mir.tr"
            lower_expr_effects(b, v);
#line 1307 "src/mir.tr"
            anf_lower_children(b, v);
#line 1308 "src/mir.tr"
            if (((b->total_mode && (b->try_finally_blocks->len > 0LL)) || ((b->defers->len > 0LL) && (b->in_defer == 0LL)))) {
#line 1309 "src/mir.tr"
                if ((((unsigned long long)(intptr_t)(v)) != ((unsigned long long)(0LL)))) {
#line 1309 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(v));
                }
#line 1310 "src/mir.tr"
                if (b->total_mode) {
#line 1310 "src/mir.tr"
                    lower_enclosing_finallies(b, 0LL);
                }
#line 1311 "src/mir.tr"
                lower_defers(b);
#line 1312 "src/mir.tr"
                if (MirBuilder_terminated(b)) {
#line 1312 "src/mir.tr"
                    b->cur = MirBuilder_new_block(b);
                }
            }
#line 1313 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TReturn(v));
        } else if (_t2648.tag == HirStmt_SIf) {
            __auto_type cond = _t2648.data.SIf.cond;
__auto_type then_b = _t2648.data.SIf.then_b;
__auto_type else_b = _t2648.data.SIf.else_b;
#line 1315 "src/mir.tr"
            lower_expr_effects(b, cond);
#line 1316 "src/mir.tr"
            anf_lower_children(b, cond);
#line 1317 "src/mir.tr"
            long long tb = MirBuilder_new_block(b);
#line 1318 "src/mir.tr"
            long long eb = MirBuilder_new_block(b);
#line 1319 "src/mir.tr"
            long long jb = MirBuilder_new_block(b);
#line 1323 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, tb, eb));
#line 1324 "src/mir.tr"
            long long if_facts = b->ix_facts->len;
#line 1325 "src/mir.tr"
            b->cur = tb;
#line 1326 "src/mir.tr"
            _ix_cond_facts(b, cond, true);
#line 1327 "src/mir.tr"
            lower_stmts(b, then_b);
#line 1328 "src/mir.tr"
            while ((b->ix_facts->len > if_facts)) {
#line 1328 "src/mir.tr"
                { TrStr _ds_t2669 = List_TrStr_pop(b->ix_facts); _tr_str_release(_ds_t2669); }
            }
#line 1329 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1329 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 1330 "src/mir.tr"
            b->cur = eb;
#line 1331 "src/mir.tr"
            _ix_cond_facts(b, cond, false);
#line 1332 "src/mir.tr"
            lower_stmts(b, else_b);
#line 1333 "src/mir.tr"
            while ((b->ix_facts->len > if_facts)) {
#line 1333 "src/mir.tr"
                { TrStr _ds_t2670 = List_TrStr_pop(b->ix_facts); _tr_str_release(_ds_t2670); }
            }
#line 1334 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1334 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(jb));
            }
#line 1335 "src/mir.tr"
            b->cur = jb;
#line 1337 "src/mir.tr"
            if (((else_b->stmts->len == 0LL) && _ix_block_exits(then_b))) {
#line 1337 "src/mir.tr"
                _ix_cond_facts(b, cond, false);
            }
        } else if (_t2648.tag == HirStmt_SWhile) {
            __auto_type cond = _t2648.data.SWhile.cond;
__auto_type body = _t2648.data.SWhile.body;
#line 1339 "src/mir.tr"
            long long hdr = MirBuilder_new_block(b);
#line 1340 "src/mir.tr"
            long long body_b = MirBuilder_new_block(b);
#line 1341 "src/mir.tr"
            long long exit_b = MirBuilder_new_block(b);
#line 1342 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(hdr));
#line 1343 "src/mir.tr"
            b->cur = hdr;
#line 1344 "src/mir.tr"
            lower_expr_effects(b, cond);
#line 1345 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(cond, body_b, exit_b));
#line 1346 "src/mir.tr"
            b->cur = body_b;
#line 1347 "src/mir.tr"
            List_i64_append(b->loop_continue, hdr);
#line 1348 "src/mir.tr"
            List_i64_append(b->loop_break, exit_b);
#line 1349 "src/mir.tr"
            lower_stmts(b, body);
#line 1350 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 1351 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 1352 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1352 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(hdr));
            }
#line 1353 "src/mir.tr"
            b->cur = exit_b;
        } else if (_t2648.tag == HirStmt_SFor) {
            __auto_type for_var = _t2648.data.SFor.var;
__auto_type fiter = _t2648.data.SFor.iter;
__auto_type fbody = _t2648.data.SFor.body;
#line 1360 "src/mir.tr"
            long long for_hdr = MirBuilder_new_block(b);
#line 1361 "src/mir.tr"
            long long for_body = MirBuilder_new_block(b);
#line 1362 "src/mir.tr"
            long long for_exit = MirBuilder_new_block(b);
#line 1363 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(for_hdr));
#line 1364 "src/mir.tr"
            b->cur = for_hdr;
#line 1365 "src/mir.tr"
            lower_expr_effects(b, fiter);
#line 1366 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(fiter, for_body, for_exit));
#line 1367 "src/mir.tr"
            b->cur = for_body;
#line 1368 "src/mir.tr"
            if (((b->total_mode && (!_tr_str_eqv((for_var), (_tr_str_lit_len("", 0LL))))) && (!_tr_str_eqv((for_var), (_tr_str_lit_len("_", 1LL)))))) {
#line 1368 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(for_var, fiter));
            }
#line 1369 "src/mir.tr"
            List_i64_append(b->loop_continue, for_hdr);
#line 1370 "src/mir.tr"
            List_i64_append(b->loop_break, for_exit);
#line 1371 "src/mir.tr"
            long long for_facts = b->ix_facts->len;
#line 1372 "src/mir.tr"
            _ix_range_facts(b, for_var, fiter);
#line 1373 "src/mir.tr"
            if (_tr_dict_containsv(b->ix_act, for_var)) {
#line 1373 "src/mir.tr"
                ({ __auto_type _ord_t2671 = ((((long long)(uintptr_t)_tr_dict_getv(b->ix_act, for_var)) + 1LL)); _tr_dict_setv(b->ix_act, for_var, _ord_t2671); });
            } else {
#line 1374 "src/mir.tr"
                _tr_dict_setv(b->ix_act, for_var, 1LL);
            }
#line 1375 "src/mir.tr"
            lower_stmts(b, fbody);
#line 1376 "src/mir.tr"
            ({ __auto_type _ord_t2672 = ((((long long)(uintptr_t)_tr_dict_getv(b->ix_act, for_var)) - 1LL)); _tr_dict_setv(b->ix_act, for_var, _ord_t2672); });
#line 1377 "src/mir.tr"
            while ((b->ix_facts->len > for_facts)) {
#line 1377 "src/mir.tr"
                { TrStr _ds_t2673 = List_TrStr_pop(b->ix_facts); _tr_str_release(_ds_t2673); }
            }
#line 1378 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 1379 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 1380 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1380 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(for_hdr));
            }
#line 1381 "src/mir.tr"
            b->cur = for_exit;
        } else if (_t2648.tag == HirStmt_SForUnpack) {
            __auto_type fuvars = _t2648.data.SForUnpack.vars;
__auto_type fuiter = _t2648.data.SForUnpack.iter;
__auto_type fubody = _t2648.data.SForUnpack.body;
#line 1383 "src/mir.tr"
            long long fu_hdr = MirBuilder_new_block(b);
#line 1384 "src/mir.tr"
            long long fu_body = MirBuilder_new_block(b);
#line 1385 "src/mir.tr"
            long long fu_exit = MirBuilder_new_block(b);
#line 1386 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TGoto(fu_hdr));
#line 1387 "src/mir.tr"
            b->cur = fu_hdr;
#line 1388 "src/mir.tr"
            lower_expr_effects(b, fuiter);
#line 1389 "src/mir.tr"
            MirBuilder_set_term(b, MirTerm_ctor_TBranch(fuiter, fu_body, fu_exit));
#line 1390 "src/mir.tr"
            b->cur = fu_body;
#line 1391 "src/mir.tr"
            if (b->total_mode) {
#line 1392 "src/mir.tr"
                long long fui = 0LL;
#line 1393 "src/mir.tr"
                while ((fui < fuvars->len)) {
#line 1394 "src/mir.tr"
                    TrStr fvn = List_TrStr_get(fuvars, fui);
#line 1395 "src/mir.tr"
                    if (((!_tr_str_eqv((fvn), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((fvn), (_tr_str_lit_len("_", 1LL)))))) {
#line 1395 "src/mir.tr"
                        MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(fvn, fuiter));
                    }
#line 1396 "src/mir.tr"
                    fui = (fui + 1LL);
                    _tr_str_release(fvn);
                }
            }
#line 1397 "src/mir.tr"
            List_i64_append(b->loop_continue, fu_hdr);
#line 1398 "src/mir.tr"
            List_i64_append(b->loop_break, fu_exit);
#line 1399 "src/mir.tr"
            lower_stmts(b, fubody);
#line 1400 "src/mir.tr"
            List_i64_pop(b->loop_continue);
#line 1401 "src/mir.tr"
            List_i64_pop(b->loop_break);
#line 1402 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1402 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fu_hdr));
            }
#line 1403 "src/mir.tr"
            b->cur = fu_exit;
        } else if (_t2648.tag == HirStmt_STry) {
            __auto_type try_body = _t2648.data.STry.try_body;
__auto_type catches = _t2648.data.STry.catches;
__auto_type finally_b = _t2648.data.STry.finally_b;
#line 1405 "src/mir.tr"
            if (b->total_mode) {
#line 1406 "src/mir.tr"
                lower_try_total(b, try_body, catches, finally_b);
#line 1407 "src/mir.tr"
                i = (i + 1LL);
#line 1408 "src/mir.tr"
                continue;
            }
#line 1415 "src/mir.tr"
            long long try_b = MirBuilder_new_block(b);
#line 1416 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1416 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_b));
            }
#line 1417 "src/mir.tr"
            b->cur = try_b;
#line 1418 "src/mir.tr"
            lower_stmts(b, try_body);
#line 1419 "src/mir.tr"
            long long tci = 0LL;
#line 1420 "src/mir.tr"
            while ((tci < catches->len)) {
#line 1421 "src/mir.tr"
                HirCatchClause* tcc = _TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, tci)));
#line 1422 "src/mir.tr"
                long long catch_b = MirBuilder_new_block(b);
#line 1423 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 1423 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(catch_b));
                }
#line 1424 "src/mir.tr"
                b->cur = catch_b;
#line 1425 "src/mir.tr"
                lower_stmts(b, tcc->body);
#line 1426 "src/mir.tr"
                tci = (tci + 1LL);
            }
#line 1427 "src/mir.tr"
            long long fin_b = MirBuilder_new_block(b);
#line 1428 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1428 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(fin_b));
            }
#line 1429 "src/mir.tr"
            b->cur = fin_b;
#line 1430 "src/mir.tr"
            lower_stmts(b, finally_b);
#line 1431 "src/mir.tr"
            long long try_after = MirBuilder_new_block(b);
#line 1432 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1432 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(try_after));
            }
#line 1433 "src/mir.tr"
            b->cur = try_after;
        } else if (_t2648.tag == HirStmt_SMatch) {
            __auto_type msubj = _t2648.data.SMatch.expr;
__auto_type marms = _t2648.data.SMatch.arms;
#line 1435 "src/mir.tr"
            lower_expr_effects(b, msubj);
#line 1441 "src/mir.tr"
            long long m_exit = MirBuilder_new_block(b);
#line 1442 "src/mir.tr"
            long long mai = 0LL;
#line 1443 "src/mir.tr"
            while ((mai < marms->len)) {
#line 1444 "src/mir.tr"
                HirMatchArm* marm = ((HirMatchArm*)List_ptr_get(marms, mai));
#line 1445 "src/mir.tr"
                long long arm_body = MirBuilder_new_block(b);
#line 1446 "src/mir.tr"
                long long arm_next = MirBuilder_new_block(b);
#line 1447 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TBranch(msubj, arm_body, arm_next));
#line 1448 "src/mir.tr"
                b->cur = arm_body;
#line 1449 "src/mir.tr"
                _lower_pat_bindings(b, marm->pat, msubj);
#line 1450 "src/mir.tr"
                if ((((unsigned long long)(intptr_t)(marm->guard)) != ((unsigned long long)(0LL)))) {
#line 1451 "src/mir.tr"
                    lower_expr_effects(b, marm->guard);
#line 1452 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(marm->guard));
                }
#line 1453 "src/mir.tr"
                b->ix_off = (b->ix_off + 1LL);
#line 1454 "src/mir.tr"
                lower_stmts(b, marm->body);
#line 1455 "src/mir.tr"
                b->ix_off = (b->ix_off - 1LL);
#line 1456 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 1456 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(m_exit));
                }
#line 1457 "src/mir.tr"
                b->cur = arm_next;
#line 1458 "src/mir.tr"
                mai = (mai + 1LL);
            }
#line 1459 "src/mir.tr"
            if ((!MirBuilder_terminated(b))) {
#line 1459 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(m_exit));
            }
#line 1460 "src/mir.tr"
            b->cur = m_exit;
        } else if (_t2648.tag == HirStmt_SAssert) {
            __auto_type acond = _t2648.data.SAssert.cond;
__auto_type amsg = _t2648.data.SAssert.msg;
#line 1462 "src/mir.tr"
            lower_expr_effects(b, acond);
#line 1463 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(acond));
#line 1464 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(amsg)) != ((unsigned long long)(0LL)))) {
#line 1465 "src/mir.tr"
                lower_expr_effects(b, amsg);
#line 1466 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(amsg));
            }
        } else if (_t2648.tag == HirStmt_SUnsafe) {
            __auto_type ubody = _t2648.data.SUnsafe.body;
#line 1486 "src/mir.tr"
            b->in_unsafe = (b->in_unsafe + 1LL);
#line 1487 "src/mir.tr"
            lower_stmts(b, ubody);
#line 1488 "src/mir.tr"
            b->in_unsafe = (b->in_unsafe - 1LL);
        } else if (_t2648.tag == HirStmt_SRaise) {
            __auto_type rval = _t2648.data.SRaise.val;
#line 1490 "src/mir.tr"
            if (b->total_mode) {
#line 1491 "src/mir.tr"
                lower_expr_effects(b, rval);
#line 1492 "src/mir.tr"
                if (((b->try_catch_targets->len > 0LL) && (List_i64_get(b->try_catch_targets, (b->try_catch_targets->len - 1LL)) >= 0LL))) {
#line 1493 "src/mir.tr"
                    if ((((unsigned long long)(intptr_t)(rval)) != ((unsigned long long)(0LL)))) {
#line 1493 "src/mir.tr"
                        MirBuilder_push_stmt(b, MirStmt_ctor_MEval(rval));
                    }
#line 1494 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->try_catch_targets, (b->try_catch_targets->len - 1LL))));
                } else {
#line 1496 "src/mir.tr"
                    if ((((unsigned long long)(intptr_t)(rval)) != ((unsigned long long)(0LL)))) {
#line 1496 "src/mir.tr"
                        MirBuilder_push_stmt(b, MirStmt_ctor_MEval(rval));
                    }
#line 1497 "src/mir.tr"
                    lower_enclosing_finallies(b, 0LL);
#line 1498 "src/mir.tr"
                    lower_defers(b);
#line 1499 "src/mir.tr"
                    if (MirBuilder_terminated(b)) {
#line 1499 "src/mir.tr"
                        b->cur = MirBuilder_new_block(b);
                    }
#line 1500 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TRaise(rval));
                }
            } else {
#line 1502 "src/mir.tr"
                if ((((unsigned long long)(intptr_t)(rval)) != ((unsigned long long)(0LL)))) {
#line 1503 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(rval));
                }
            }
        } else if (_t2648.tag == HirStmt_SWith) {
            __auto_type witems = _t2648.data.SWith.items;
__auto_type waliases = _t2648.data.SWith.aliases;
__auto_type wbody = _t2648.data.SWith.body;
#line 1505 "src/mir.tr"
            long long wi = 0LL;
#line 1506 "src/mir.tr"
            while ((wi < witems->len)) {
#line 1507 "src/mir.tr"
                HirExpr* witem = ((HirExpr*)List_ptr_get(witems, wi));
#line 1508 "src/mir.tr"
                lower_expr_effects(b, witem);
#line 1509 "src/mir.tr"
                if ((((b->total_mode && (wi < waliases->len)) && ({ TrStr _cmpa_t2674 = (List_TrStr_get(waliases, wi)); TrStr _cmpb_t2675 = (_tr_str_lit_len("", 0LL)); _Bool _cmpr_t2676 = !_tr_str_eqv(_cmpa_t2674, _cmpb_t2675); _tr_str_release(_cmpa_t2674); _cmpr_t2676; })) && ({ TrStr _cmpa_t2677 = (List_TrStr_get(waliases, wi)); TrStr _cmpb_t2678 = (_tr_str_lit_len("_", 1LL)); _Bool _cmpr_t2679 = !_tr_str_eqv(_cmpa_t2677, _cmpb_t2678); _tr_str_release(_cmpa_t2677); _cmpr_t2679; }))) {
#line 1510 "src/mir.tr"
                    ({ TrStr _at_t2680 = (List_TrStr_get(waliases, wi)); MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(_at_t2680, witem)); _tr_str_release(_at_t2680); });
                } else {
#line 1512 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(witem));
                }
#line 1513 "src/mir.tr"
                wi = (wi + 1LL);
            }
#line 1514 "src/mir.tr"
            lower_stmts(b, wbody);
        } else if (_t2648.tag == HirStmt_SMultiLet) {
            __auto_type mlnames = _t2648.data.SMultiLet.names;
__auto_type mlval = _t2648.data.SMultiLet.val;
#line 1516 "src/mir.tr"
            lower_expr_effects(b, mlval);
#line 1517 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(mlval));
#line 1518 "src/mir.tr"
            if (b->total_mode) {
#line 1519 "src/mir.tr"
                long long mli = 0LL;
#line 1520 "src/mir.tr"
                while ((mli < mlnames->len)) {
#line 1521 "src/mir.tr"
                    TrStr mln = List_TrStr_get(mlnames, mli);
#line 1522 "src/mir.tr"
                    if (((!_tr_str_eqv((mln), (_tr_str_lit_len("", 0LL)))) && (!_tr_str_eqv((mln), (_tr_str_lit_len("_", 1LL)))))) {
#line 1522 "src/mir.tr"
                        MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(mln, ((HirExpr*)(intptr_t)(0LL))));
                    }
#line 1523 "src/mir.tr"
                    mli = (mli + 1LL);
                    _tr_str_release(mln);
                }
            }
        } else if (_t2648.tag == HirStmt_SLineMarker) {
            __auto_type _ = _t2648.data.SLineMarker.n;
#line 1525 "src/mir.tr"
            /* pass */
        } else if (_t2648.tag == HirStmt_SAutoDrop) {
#line 1527 "src/mir.tr"
            /* pass */
        } else if (_t2648.tag == HirStmt_SBreak) {
            __auto_type bval = _t2648.data.SBreak.val;
#line 1530 "src/mir.tr"
            if ((b->total_mode && (((unsigned long long)(intptr_t)(bval)) != ((unsigned long long)(0LL))))) {
#line 1531 "src/mir.tr"
                lower_expr_effects(b, bval);
#line 1532 "src/mir.tr"
                MirBuilder_push_stmt(b, MirStmt_ctor_MEval(bval));
            }
#line 1533 "src/mir.tr"
            if ((b->loop_break->len > 0LL)) {
#line 1534 "src/mir.tr"
                if (b->total_mode) {
#line 1535 "src/mir.tr"
                    lower_enclosing_finallies(b, b->loop_break->len);
#line 1536 "src/mir.tr"
                    if (MirBuilder_terminated(b)) {
#line 1536 "src/mir.tr"
                        b->cur = MirBuilder_new_block(b);
                    }
                }
#line 1537 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->loop_break, (b->loop_break->len - 1LL))));
            } else {
#line 1539 "src/mir.tr"
                b->complete = false;
#line 1540 "src/mir.tr"
                MirBuilder_mark_non_total(b, _tr_str_lit_len("break_outside_loop", 18LL));
            }
        } else if (_t2648.tag == HirStmt_SContinue) {
#line 1544 "src/mir.tr"
            if ((b->loop_continue->len > 0LL)) {
#line 1545 "src/mir.tr"
                if (b->total_mode) {
#line 1546 "src/mir.tr"
                    lower_enclosing_finallies(b, b->loop_break->len);
#line 1547 "src/mir.tr"
                    if (MirBuilder_terminated(b)) {
#line 1547 "src/mir.tr"
                        b->cur = MirBuilder_new_block(b);
                    }
                }
#line 1548 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(List_i64_get(b->loop_continue, (b->loop_continue->len - 1LL))));
            } else {
#line 1550 "src/mir.tr"
                b->complete = false;
#line 1551 "src/mir.tr"
                MirBuilder_mark_non_total(b, _tr_str_lit_len("continue_outside_loop", 21LL));
            }
        } else if (_t2648.tag == HirStmt_SPass) {
#line 1558 "src/mir.tr"
            b->complete = false;
        } else if (_t2648.tag == HirStmt_SDefer) {
            __auto_type dstmt = _t2648.data.SDefer.stmt;
#line 1563 "src/mir.tr"
            b->complete = false;
#line 1564 "src/mir.tr"
            List_ptr_append(b->defers, dstmt);
        } else if (_t2648.tag == HirStmt_SSpawn) {
            __auto_type sexpr = _t2648.data.SSpawn.expr;
#line 1566 "src/mir.tr"
            b->complete = false;
#line 1567 "src/mir.tr"
            lower_expr_effects(b, sexpr);
#line 1568 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sexpr));
        } else if (_t2648.tag == HirStmt_STaskGroup) {
            __auto_type tgbody = _t2648.data.STaskGroup.body;
#line 1571 "src/mir.tr"
            b->complete = false;
#line 1572 "src/mir.tr"
            lower_stmts(b, tgbody);
        } else if (_t2648.tag == HirStmt_SGpuBlock) {
            __auto_type gbody = _t2648.data.SGpuBlock.body;
#line 1574 "src/mir.tr"
            b->complete = false;
#line 1575 "src/mir.tr"
            lower_stmts(b, gbody);
        } else if (_t2648.tag == HirStmt_SFree) {
            __auto_type fname = _t2648.data.SFree.name;
#line 1578 "src/mir.tr"
            b->complete = false;
#line 1579 "src/mir.tr"
            MirBuilder_push_stmt(b, MirStmt_ctor_MAssign(fname, ((HirExpr*)(intptr_t)(0LL))));
        } else if (_t2648.tag == HirStmt_SChanSelect) {
            __auto_type sarms = _t2648.data.SChanSelect.cases;
#line 1583 "src/mir.tr"
            b->complete = false;
#line 1584 "src/mir.tr"
            long long sel_exit = MirBuilder_new_block(b);
#line 1585 "src/mir.tr"
            long long sel_entry = b->cur;
#line 1586 "src/mir.tr"
            long long sai = 0LL;
#line 1587 "src/mir.tr"
            while ((sai < sarms->len)) {
#line 1588 "src/mir.tr"
                HirChanSelectArm* sarm = _TR_PTR_DEREF(((HirChanSelectArm**)List_ptr_get(sarms, sai)));
#line 1589 "src/mir.tr"
                long long sel_arm = MirBuilder_new_block(b);
#line 1590 "src/mir.tr"
                b->cur = sel_entry;
#line 1591 "src/mir.tr"
                if (((sai + 1LL) < sarms->len)) {
#line 1592 "src/mir.tr"
                    long long sel_next = MirBuilder_new_block(b);
#line 1593 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TBranch(sarm->chan_expr, sel_arm, sel_next));
#line 1594 "src/mir.tr"
                    sel_entry = sel_next;
                } else {
#line 1596 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_arm));
                }
#line 1597 "src/mir.tr"
                b->cur = sel_arm;
#line 1598 "src/mir.tr"
                if ((((unsigned long long)(intptr_t)(sarm->chan_expr)) != ((unsigned long long)(0LL)))) {
#line 1599 "src/mir.tr"
                    lower_expr_effects(b, sarm->chan_expr);
#line 1600 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->chan_expr));
                }
#line 1601 "src/mir.tr"
                if ((((unsigned long long)(intptr_t)(sarm->val_expr)) != ((unsigned long long)(0LL)))) {
#line 1602 "src/mir.tr"
                    lower_expr_effects(b, sarm->val_expr);
#line 1603 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->val_expr));
                }
#line 1604 "src/mir.tr"
                if ((((unsigned long long)(intptr_t)(sarm->timeout_ms)) != ((unsigned long long)(0LL)))) {
#line 1605 "src/mir.tr"
                    lower_expr_effects(b, sarm->timeout_ms);
#line 1606 "src/mir.tr"
                    MirBuilder_push_stmt(b, MirStmt_ctor_MEval(sarm->timeout_ms));
                }
#line 1607 "src/mir.tr"
                if (((b->total_mode && (!_tr_str_eqv((sarm->var_name), (_tr_str_lit_len("", 0LL))))) && (!_tr_str_eqv((sarm->var_name), (_tr_str_lit_len("_", 1LL)))))) {
#line 1608 "src/mir.tr"
                    ({ TrStr _apt_t2681 = _tr_str_retain(sarm->var_name); MirBuilder_push_stmt(b, MirStmt_ctor_MDeclare(_apt_t2681, sarm->chan_expr)); _tr_str_release(_apt_t2681); });
                }
#line 1609 "src/mir.tr"
                lower_stmts(b, sarm->body);
#line 1610 "src/mir.tr"
                if ((!MirBuilder_terminated(b))) {
#line 1610 "src/mir.tr"
                    MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_exit));
                }
#line 1611 "src/mir.tr"
                sai = (sai + 1LL);
            }
#line 1612 "src/mir.tr"
            if ((sarms->len == 0LL)) {
#line 1613 "src/mir.tr"
                b->cur = sel_entry;
#line 1614 "src/mir.tr"
                MirBuilder_set_term(b, MirTerm_ctor_TGoto(sel_exit));
            }
#line 1615 "src/mir.tr"
            b->cur = sel_exit;
        } else if (_t2648.tag == HirStmt_SAsm) {
#line 1620 "src/mir.tr"
            b->complete = false;
#line 1621 "src/mir.tr"
            if ((b->in_unsafe == 0LL)) {
#line 1621 "src/mir.tr"
                MirBuilder_mark_unchecked(b, _tr_str_lit_len("asm", 3LL));
            }
        } else if (1) {
            __auto_type _ = _t2648;
#line 1627 "src/mir.tr"
            b->complete = false;
#line 1628 "src/mir.tr"
            MirBuilder_mark_non_total(b, _tr_str_lit_len("unknown_stmt", 12LL));
#line 1629 "src/mir.tr"
            MirBuilder_mark_unchecked(b, _tr_str_lit_len("statement", 9LL));
        }
#line 1630 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1631 "src/mir.tr"
    while ((b->ix_facts->len > saved_facts)) {
#line 1631 "src/mir.tr"
        { TrStr _ds_t2682 = List_TrStr_pop(b->ix_facts); _tr_str_release(_ds_t2682); }
    }
#line 1632 "src/mir.tr"
    HirBlock* _cltmp_t2683 = _tr_obj_retain(saved_hb);
    _tr_obj_release(b->cur_hb, _trdrop_HirBlock);
    b->cur_hb = _cltmp_t2683;
    _tr_obj_release(saved_hb, _trdrop_HirBlock);
}

__attribute__((hot)) void lower_defers(MirBuilder* b) {
#line 1636 "src/mir.tr"
    if (((b->defers->len == 0LL) || (b->in_defer > 0LL))) {
#line 1636 "src/mir.tr"
        return;
    }
#line 1637 "src/mir.tr"
    b->in_defer = (b->in_defer + 1LL);
#line 1638 "src/mir.tr"
    long long di = (b->defers->len - 1LL);
#line 1639 "src/mir.tr"
    while ((di >= 0LL)) {
#line 1640 "src/mir.tr"
        HirBlock* dhb = HirBlock_init();
#line 1641 "src/mir.tr"
        ({ __auto_type _ord_t2684 = (((HirStmt*)List_ptr_get(b->defers, di))); List_ptr_append(dhb->stmts, _ord_t2684); });
#line 1642 "src/mir.tr"
        lower_stmts(b, dhb);
#line 1643 "src/mir.tr"
        di = (di - 1LL);
        _tr_obj_release(dhb, _trdrop_HirBlock);
    }
#line 1644 "src/mir.tr"
    b->in_defer = (b->in_defer - 1LL);
}

__attribute__((hot)) MirFunction* lower_function(HirFunction* hf) {
#line 1647 "src/mir.tr"
    return lower_function_ex(hf, false);
}

__attribute__((hot)) MirFunction* lower_function_total(HirFunction* hf) {
#line 1650 "src/mir.tr"
    return lower_function_ex(hf, true);
}

__attribute__((hot)) MirFunction* lower_function_ex(HirFunction* hf, bool total_mode) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 1653 "src/mir.tr"
    MirFunction* mf = ((MirFunction*)_tr_obj_alloc(sizeof(MirFunction)));
#line 1654 "src/mir.tr"
    TrStr _sfo_t2685 = mf->name;
    mf->name = _tr_str_retain(hf->name);
    _tr_str_release(_sfo_t2685);
#line 1655 "src/mir.tr"
    { void* _cfn_t2687 = (void*)((void*)List_TrStr_new()); void* _cfo_t2687 = (void*)(mf->params); mf->params = (List_TrStr*)_cfn_t2687; _tr_ar_coll(_cfo_t2687, ({ static const _TrDropDesc _tdd_t2686 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2686; })); }
#line 1656 "src/mir.tr"
    long long pi = 0LL;
#line 1657 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 1658 "src/mir.tr"
        ({ __auto_type _ord_t2688 = (((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(mf->params, _ord_t2688); });
#line 1659 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 1660 "src/mir.tr"
    MirBuilder* b = MirBuilder_init();
#line 1661 "src/mir.tr"
    b->total_mode = total_mode;
#line 1662 "src/mir.tr"
    if (total_mode) {
#line 1663 "src/mir.tr"
        long long pti = 0LL;
#line 1664 "src/mir.tr"
        while ((pti < hf->params->len)) {
#line 1665 "src/mir.tr"
            HirParam* hp = ((HirParam*)List_ptr_get(hf->params, pti));
#line 1666 "src/mir.tr"
            ({ __auto_type _ord_t2689 = (hp->name); __auto_type _ord_t2690 = (_is_rc_ty(hp->ty)); _tr_dict_setv(b->place_rc, _ord_t2689, _ord_t2690); });
#line 1667 "src/mir.tr"
            if (_is_raii_ty(hp->ty)) {
#line 1667 "src/mir.tr"
                bool _rp2 = ({ TrStr _apt_t2691 = _tr_str_retain(hp->name); __auto_type _wr = (LiveSet_add(b->raii_pinned, _apt_t2691)); _tr_str_release(_apt_t2691); _wr; });
            }
#line 1668 "src/mir.tr"
            pti = (pti + 1LL);
        }
    }
#line 1669 "src/mir.tr"
    b->cur = MirBuilder_new_block(b);
#line 1670 "src/mir.tr"
    if (hf->is_unsafe) {
#line 1670 "src/mir.tr"
        b->in_unsafe = 1LL;
    }
#line 1671 "src/mir.tr"
    long long ixp = 0LL;
#line 1672 "src/mir.tr"
    while ((ixp < hf->params->len)) {
#line 1673 "src/mir.tr"
        ({ TrStr _apt_t2692 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, ixp))->name); _ix_count(b, _apt_t2692); _tr_str_release(_apt_t2692); });
#line 1674 "src/mir.tr"
        ixp = (ixp + 1LL);
    }
#line 1675 "src/mir.tr"
    _ix_scan(b, hf->body);
#line 1676 "src/mir.tr"
    ixp = 0LL;
#line 1677 "src/mir.tr"
    while ((ixp < hf->params->len)) {
#line 1678 "src/mir.tr"
        HirParam* ixpp = ((HirParam*)List_ptr_get(hf->params, ixp));
#line 1679 "src/mir.tr"
        if (((!ixpp->ty->is_borrow) && (((long long)(uintptr_t)_tr_dict_getv(b->ix_stable, ixpp->name)) == 1LL))) {
#line 1679 "src/mir.tr"
            ({ TrStr _dvt_t2693 = (_tr_strx_concatv((ixpp->name), (_tr_str_lit_len("@0", 2LL)))); _tr_dict_set_str(b->ix_canon, _tr_strz(ixpp->name), _tr_str_box(_tr_str_retain(_dvt_t2693))); _tr_str_release(_dvt_t2693); });
        }
#line 1680 "src/mir.tr"
        ixp = (ixp + 1LL);
    }
#line 1681 "src/mir.tr"
    lower_stmts(b, hf->body);
#line 1682 "src/mir.tr"
    if ((!MirBuilder_terminated(b))) {
#line 1683 "src/mir.tr"
        lower_defers(b);
#line 1684 "src/mir.tr"
        if (MirBuilder_terminated(b)) {
#line 1684 "src/mir.tr"
            b->cur = MirBuilder_new_block(b);
        }
#line 1685 "src/mir.tr"
        MirBuilder_set_term(b, MirTerm_make_TReturnVoid());
    }
#line 1692 "src/mir.tr"
    long long rbi = 0LL;
#line 1693 "src/mir.tr"
    while ((rbi < b->blocks->len)) {
#line 1694 "src/mir.tr"
        MirBlock* rblk = ((MirBlock*)List_ptr_get(b->blocks, rbi));
#line 1695 "src/mir.tr"
        long long rsi = 0LL;
#line 1696 "src/mir.tr"
        while ((rsi < rblk->stmts->len)) {
#line 1697 "src/mir.tr"
            __auto_type _t2694 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(rblk->stmts, rsi)));
            if (_t2694.tag == MirStmt_MDeclare) {
                __auto_type rv = _t2694.data.MDeclare.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (_t2694.tag == MirStmt_MAssign) {
                __auto_type rv = _t2694.data.MAssign.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (_t2694.tag == MirStmt_MEval) {
                __auto_type rv = _t2694.data.MEval.value;
                collect_raw_borrows(rv, b->unsafe_pinned);
            } else if (1) {
                __auto_type _ = _t2694;
                /* pass */
            }
#line 1702 "src/mir.tr"
            rsi = (rsi + 1LL);
        }
#line 1703 "src/mir.tr"
        __auto_type _t2695 = _TR_PTR_DEREF(rblk->term);
        if (_t2695.tag == MirTerm_TBranch) {
            __auto_type rc = _t2695.data.TBranch.cond;
            collect_raw_borrows(rc, b->unsafe_pinned);
        } else if (_t2695.tag == MirTerm_TReturn) {
            __auto_type rv = _t2695.data.TReturn.value;
            collect_raw_borrows(rv, b->unsafe_pinned);
        } else if (_t2695.tag == MirTerm_TRaise) {
            __auto_type rv = _t2695.data.TRaise.value;
            collect_raw_borrows(rv, b->unsafe_pinned);
        } else if (_t2695.tag == MirTerm_TUnwindBranch) {
            __auto_type ue = _t2695.data.TUnwindBranch.expr;
            collect_raw_borrows(ue, b->unsafe_pinned);
        } else if (1) {
            __auto_type _ = _t2695;
            /* pass */
        }
#line 1709 "src/mir.tr"
        rbi = (rbi + 1LL);
    }
#line 1710 "src/mir.tr"
    { void* _cfn_t2698 = (void*)(((List_ptr*)_tr_coll_retain(b->blocks))); void* _cfo_t2698 = (void*)(mf->blocks); mf->blocks = (List_ptr*)_cfn_t2698; _tr_ar_coll(_cfo_t2698, ({ static const _TrDropDesc _tdd_t2696 = {_TR_DK_OBJ, 0, _trdrop_MirBlock}; static const _TrDropDesc _tdd_t2697 = {_TR_DK_LIST_PTR, &_tdd_t2696, 0}; &_tdd_t2697; })); }
#line 1711 "src/mir.tr"
    mf->complete = b->complete;
#line 1712 "src/mir.tr"
    TrStr _sfo_t2699 = mf->unchecked;
    mf->unchecked = _tr_str_retain(b->unchecked);
    _tr_str_release(_sfo_t2699);
#line 1713 "src/mir.tr"
    mf->total = b->total;
#line 1714 "src/mir.tr"
    TrStr _sfo_t2700 = mf->non_total_reason;
    mf->non_total_reason = _tr_str_retain(b->non_total_reason);
    _tr_str_release(_sfo_t2700);
#line 1715 "src/mir.tr"
    mf->total_mode = total_mode;
#line 1716 "src/mir.tr"
    { void* _cfn_t2702 = (void*)(((TrMap*)_tr_coll_retain(b->place_rc))); void* _cfo_t2702 = (void*)(mf->place_rc); mf->place_rc = (TrMap*)_cfn_t2702; _tr_ar_coll(_cfo_t2702, ({ static const _TrDropDesc _tdd_t2701 = {_TR_DK_DICT, 0, 0}; &_tdd_t2701; })); }
#line 1717 "src/mir.tr"
    LiveSet* _cltmp_t2703 = _tr_obj_retain(b->raii_pinned);
    _tr_obj_release(mf->raii_pinned, _trdrop_LiveSet);
    mf->raii_pinned = _cltmp_t2703;
#line 1718 "src/mir.tr"
    LiveSet* _cltmp_t2704 = _tr_obj_retain(b->unsafe_pinned);
    _tr_obj_release(mf->unsafe_pinned, _trdrop_LiveSet);
    mf->unsafe_pinned = _cltmp_t2704;
#line 1719 "src/mir.tr"
    { void* _cfn_t2707 = (void*)(((List_ptr*)_tr_coll_retain(b->borrows))); void* _cfo_t2707 = (void*)(mf->borrows); mf->borrows = (List_ptr*)_cfn_t2707; _tr_ar_coll(_cfo_t2707, ({ static const _TrDropDesc _tdd_t2705 = {_TR_DK_OBJ, 0, _trdrop_BorrowEdge}; static const _TrDropDesc _tdd_t2706 = {_TR_DK_LIST_PTR, &_tdd_t2705, 0}; &_tdd_t2706; })); }
#line 1720 "src/mir.tr"
    { void* _cfn_t2710 = (void*)(((List_ptr*)_tr_coll_retain(b->pwrites))); void* _cfo_t2710 = (void*)(mf->pwrites); mf->pwrites = (List_ptr*)_cfn_t2710; _tr_ar_coll(_cfo_t2710, ({ static const _TrDropDesc _tdd_t2708 = {_TR_DK_OBJ, 0, _trdrop_PWrite}; static const _TrDropDesc _tdd_t2709 = {_TR_DK_LIST_PTR, &_tdd_t2708, 0}; &_tdd_t2709; })); }
#line 1724 "src/mir.tr"
    long long hbi = 0LL;
#line 1725 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(hf->borrow_borrowers)) == ((unsigned long long)(0LL)))) {
#line 1725 "src/mir.tr"
        _tr_obj_release(b, _trdrop_MirBuilder);
        return mf;
    }
#line 1726 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(hf->borrow_sources)) == ((unsigned long long)(0LL)))) {
#line 1726 "src/mir.tr"
        _tr_obj_release(b, _trdrop_MirBuilder);
        return mf;
    }
#line 1727 "src/mir.tr"
    while (((hbi < hf->borrow_borrowers->len) && (hbi < hf->borrow_sources->len))) {
#line 1728 "src/mir.tr"
        bool he_dup = false;
#line 1729 "src/mir.tr"
        long long hdi = 0LL;
#line 1730 "src/mir.tr"
        while ((hdi < mf->borrows->len)) {
#line 1731 "src/mir.tr"
            if ((({ __auto_type _ord_t2711 = (((BorrowEdge*)List_ptr_get(mf->borrows, hdi))->borrower); __auto_type _wr = (({ TrStr _cmpa_t2712 = (_ord_t2711); TrStr _cmpb_t2713 = (List_TrStr_get(hf->borrow_borrowers, hbi)); _Bool _cmpr_t2714 = _tr_str_eqv(_cmpa_t2712, _cmpb_t2713); _tr_str_release(_cmpb_t2713); _cmpr_t2714; })); _wr; }) && ({ __auto_type _ord_t2715 = (((BorrowEdge*)List_ptr_get(mf->borrows, hdi))->source); __auto_type _wr = (({ TrStr _cmpa_t2716 = (_ord_t2715); TrStr _cmpb_t2717 = (List_TrStr_get(hf->borrow_sources, hbi)); _Bool _cmpr_t2718 = _tr_str_eqv(_cmpa_t2716, _cmpb_t2717); _tr_str_release(_cmpb_t2717); _cmpr_t2718; })); _wr; }))) {
#line 1731 "src/mir.tr"
                he_dup = true;
            }
#line 1732 "src/mir.tr"
            hdi = (hdi + 1LL);
        }
#line 1733 "src/mir.tr"
        if (he_dup) {
#line 1734 "src/mir.tr"
            hbi = (hbi + 1LL);
#line 1735 "src/mir.tr"
            continue;
        }
#line 1736 "src/mir.tr"
        BorrowEdge* he = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 1737 "src/mir.tr"
        TrStr _sfo_t2719 = he->borrower;
        he->borrower = List_TrStr_get(hf->borrow_borrowers, hbi);
        _tr_str_release(_sfo_t2719);
#line 1738 "src/mir.tr"
        TrStr _sfo_t2720 = he->source;
        he->source = List_TrStr_get(hf->borrow_sources, hbi);
        _tr_str_release(_sfo_t2720);
#line 1739 "src/mir.tr"
        TrStr _sfo_t2721 = he->path;
        he->path = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t2721);
#line 1740 "src/mir.tr"
        he->decl_idx = (-1LL);
#line 1741 "src/mir.tr"
        he->check_only = false;
#line 1742 "src/mir.tr"
        TrStr _sfo_t2722 = he->chk_path;
        he->chk_path = _tr_str_lit_len("", 0LL);
        _tr_str_release(_sfo_t2722);
#line 1743 "src/mir.tr"
        he->via_collection = false;
#line 1744 "src/mir.tr"
        he->decl_block = (-1LL);
#line 1746 "src/mir.tr"
        List_ptr_append(mf->borrows, _tr_obj_retain(he));
#line 1747 "src/mir.tr"
        hbi = (hbi + 1LL);
        _tr_obj_release(he, _trdrop_BorrowEdge);
    }
#line 1748 "src/mir.tr"
    _tr_obj_release(b, _trdrop_MirBuilder);
    return mf;
}

__attribute__((hot)) MirProgram* lower_program(HirProgram* hir) {
#line 1751 "src/mir.tr"
    MirProgram* mp = MirProgram_init();
#line 1752 "src/mir.tr"
    long long i = 0LL;
#line 1753 "src/mir.tr"
    while ((i < hir->functions->len)) {
#line 1754 "src/mir.tr"
        ({ MirFunction* _ord_t2723 = (lower_function_total(((HirFunction*)List_ptr_get(hir->functions, i)))); List_ptr_append(mp->functions, _tr_obj_retain(_ord_t2723)); _tr_obj_release(_ord_t2723, _trdrop_MirFunction); });
#line 1755 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1756 "src/mir.tr"
    long long ci = 0LL;
#line 1757 "src/mir.tr"
    while ((ci < hir->classes->len)) {
#line 1758 "src/mir.tr"
        HirClass* cls = ((HirClass*)List_ptr_get(hir->classes, ci));
#line 1759 "src/mir.tr"
        long long mi = 0LL;
#line 1760 "src/mir.tr"
        while ((mi < cls->methods->len)) {
#line 1761 "src/mir.tr"
            MirFunction* mf = lower_function_total(((HirFunction*)List_ptr_get(cls->methods, mi)));
#line 1762 "src/mir.tr"
            TrStr _sfo_t2724 = mf->name;
            mf->name = ({ TrStr _tr_cl = (_tr_strx_concatv((cls->name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (mf->name)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(_sfo_t2724);
#line 1763 "src/mir.tr"
            List_ptr_append(mp->functions, _tr_obj_retain(mf));
#line 1764 "src/mir.tr"
            mi = (mi + 1LL);
            _tr_obj_release(mf, _trdrop_MirFunction);
        }
#line 1765 "src/mir.tr"
        ci = (ci + 1LL);
    }
#line 1766 "src/mir.tr"
    long long ei = 0LL;
#line 1767 "src/mir.tr"
    while ((ei < hir->enums->len)) {
#line 1768 "src/mir.tr"
        HirEnum* en = ((HirEnum*)List_ptr_get(hir->enums, ei));
#line 1769 "src/mir.tr"
        long long emi = 0LL;
#line 1770 "src/mir.tr"
        while ((emi < en->methods->len)) {
#line 1771 "src/mir.tr"
            MirFunction* emf = lower_function_total(((HirFunction*)List_ptr_get(en->methods, emi)));
#line 1772 "src/mir.tr"
            TrStr _sfo_t2725 = emf->name;
            emf->name = ({ TrStr _tr_cl = (_tr_strx_concatv((en->name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (emf->name)); _tr_str_release(_tr_cl); _tr_cres; });
            _tr_str_release(_sfo_t2725);
#line 1773 "src/mir.tr"
            List_ptr_append(mp->functions, _tr_obj_retain(emf));
#line 1774 "src/mir.tr"
            emi = (emi + 1LL);
            _tr_obj_release(emf, _trdrop_MirFunction);
        }
#line 1775 "src/mir.tr"
        ei = (ei + 1LL);
    }
#line 1776 "src/mir.tr"
    long long ii = 0LL;
#line 1777 "src/mir.tr"
    while ((ii < hir->interfaces->len)) {
#line 1778 "src/mir.tr"
        HirInterface* iface = ((HirInterface*)List_ptr_get(hir->interfaces, ii));
#line 1779 "src/mir.tr"
        long long imi = 0LL;
#line 1780 "src/mir.tr"
        while ((imi < iface->methods->len)) {
#line 1781 "src/mir.tr"
            HirFunction* im = ((HirFunction*)List_ptr_get(iface->methods, imi));
#line 1782 "src/mir.tr"
            if ((im->body->stmts->len > 0LL)) {
#line 1783 "src/mir.tr"
                MirFunction* imf = lower_function_total(im);
#line 1784 "src/mir.tr"
                TrStr _sfo_t2726 = imf->name;
                imf->name = ({ TrStr _tr_cl = (_tr_strx_concatv((iface->name), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (imf->name)); _tr_str_release(_tr_cl); _tr_cres; });
                _tr_str_release(_sfo_t2726);
#line 1785 "src/mir.tr"
                List_ptr_append(mp->functions, _tr_obj_retain(imf));
                _tr_obj_release(imf, _trdrop_MirFunction);
            }
#line 1786 "src/mir.tr"
            imi = (imi + 1LL);
        }
#line 1787 "src/mir.tr"
        ii = (ii + 1LL);
    }
#line 1788 "src/mir.tr"
    return mp;
}

__attribute__((hot)) bool set_contains(List_TrStr* v, TrStr s) {
#line 1798 "src/mir.tr"
    long long i = 0LL;
#line 1799 "src/mir.tr"
    while ((i < v->len)) {
#line 1800 "src/mir.tr"
        if (({ TrStr _cmpa_t2727 = (List_TrStr_get(v, i)); TrStr _cmpb_t2728 = (s); _Bool _cmpr_t2729 = _tr_str_eqv(_cmpa_t2727, _cmpb_t2728); _tr_str_release(_cmpa_t2727); _cmpr_t2729; })) {
#line 1800 "src/mir.tr"
            return true;
        }
#line 1801 "src/mir.tr"
        i = (i + 1LL);
    }
#line 1802 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool set_add(List_TrStr* v, TrStr s) {
#line 1805 "src/mir.tr"
    if (set_contains(v, s)) {
#line 1805 "src/mir.tr"
        return false;
    }
#line 1806 "src/mir.tr"
    List_TrStr_append(v, s);
#line 1807 "src/mir.tr"
    return true;
}

__attribute__((hot)) void collect_uses(HirExpr* e, List_TrStr* out) {
#line 1811 "src/mir.tr"
    collect_uses_ex(e, out, false);
}

__attribute__((hot)) void collect_uses_ex(HirExpr* e, List_TrStr* out, bool total_mode) {
#line 1814 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 1814 "src/mir.tr"
        return;
    }
#line 1815 "src/mir.tr"
    __auto_type _t2730 = _TR_PTR_DEREF(e);
    if (_t2730.tag == HirExpr_EIdent) {
        __auto_type nm = _t2730.data.EIdent.name;
        set_add(out, nm);
    } else if (_t2730.tag == HirExpr_EBinOp) {
        __auto_type l = _t2730.data.EBinOp.left;
__auto_type r = _t2730.data.EBinOp.right;
#line 1818 "src/mir.tr"
        collect_uses_ex(l, out, total_mode);
#line 1819 "src/mir.tr"
        collect_uses_ex(r, out, total_mode);
    } else if (_t2730.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2730.data.EUnaryOp.expr;
        collect_uses_ex(x, out, total_mode);
    } else if (_t2730.tag == HirExpr_ECall) {
        __auto_type callee = _t2730.data.ECall.callee;
__auto_type args = _t2730.data.ECall.args;
#line 1822 "src/mir.tr"
        collect_uses_ex(callee, out, total_mode);
#line 1823 "src/mir.tr"
        long long i = 0LL;
#line 1824 "src/mir.tr"
        while ((i < args->len)) {
#line 1825 "src/mir.tr"
            collect_uses_ex(((HirExpr*)List_ptr_get(args, i)), out, total_mode);
#line 1826 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2730.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2730.data.EMethodCall.obj;
__auto_type args = _t2730.data.EMethodCall.args;
#line 1828 "src/mir.tr"
        collect_uses_ex(obj, out, total_mode);
#line 1829 "src/mir.tr"
        long long i = 0LL;
#line 1830 "src/mir.tr"
        while ((i < args->len)) {
#line 1831 "src/mir.tr"
            collect_uses_ex(((HirExpr*)List_ptr_get(args, i)), out, total_mode);
#line 1832 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2730.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2730.data.EPropAccess.obj;
        collect_uses_ex(obj, out, total_mode);
    } else if (_t2730.tag == HirExpr_EIndex) {
        __auto_type obj = _t2730.data.EIndex.obj;
__auto_type idx = _t2730.data.EIndex._tr_v_index;
#line 1835 "src/mir.tr"
        collect_uses_ex(obj, out, total_mode);
#line 1836 "src/mir.tr"
        collect_uses_ex(idx, out, total_mode);
    } else if (_t2730.tag == HirExpr_ECast) {
        __auto_type x = _t2730.data.ECast.expr;
        collect_uses_ex(x, out, total_mode);
    } else if (_t2730.tag == HirExpr_EAwait) {
        __auto_type x = _t2730.data.EAwait.expr;
        collect_uses_ex(x, out, total_mode);
    } else if (_t2730.tag == HirExpr_EIfElse) {
        __auto_type c = _t2730.data.EIfElse.cond;
__auto_type t = _t2730.data.EIfElse.then_e;
__auto_type f = _t2730.data.EIfElse.else_e;
#line 1840 "src/mir.tr"
        collect_uses_ex(c, out, total_mode);
#line 1841 "src/mir.tr"
        collect_uses_ex(t, out, total_mode);
#line 1842 "src/mir.tr"
        collect_uses_ex(f, out, total_mode);
    } else if (_t2730.tag == HirExpr_EFString) {
        __auto_type parts = _t2730.data.EFString.parts;
#line 1844 "src/mir.tr"
        if (total_mode) {
#line 1845 "src/mir.tr"
            long long i = 0LL;
#line 1846 "src/mir.tr"
            while ((i < parts->len)) {
#line 1847 "src/mir.tr"
                HirFStringPart* p = ((HirFStringPart*)List_ptr_get(parts, i));
#line 1848 "src/mir.tr"
                if (p->is_expr) {
#line 1848 "src/mir.tr"
                    collect_uses_ex(p->expr, out, true);
                }
#line 1849 "src/mir.tr"
                long long si = 0LL;
#line 1850 "src/mir.tr"
                while ((si < p->spec_args->len)) {
#line 1851 "src/mir.tr"
                    collect_uses_ex(((HirExpr*)List_ptr_get(p->spec_args, si)), out, true);
#line 1852 "src/mir.tr"
                    si = (si + 1LL);
                }
#line 1853 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_ETryExpr) {
        __auto_type inner = _t2730.data.ETryExpr.expr;
#line 1855 "src/mir.tr"
        if (total_mode) {
#line 1855 "src/mir.tr"
            collect_uses_ex(inner, out, true);
        }
    } else if (_t2730.tag == HirExpr_EClosure) {
        __auto_type captures = _t2730.data.EClosure.captures;
#line 1857 "src/mir.tr"
        if (total_mode) {
#line 1858 "src/mir.tr"
            long long i = 0LL;
#line 1859 "src/mir.tr"
            while ((i < captures->len)) {
#line 1860 "src/mir.tr"
                ({ TrStr _apt_t2731 = _tr_str_retain(((HirParam*)List_ptr_get(captures, i))->name); set_add(out, _apt_t2731); _tr_str_release(_apt_t2731); });
#line 1861 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2730.data.ESuperMethodCall.args;
#line 1863 "src/mir.tr"
        if (total_mode) {
#line 1864 "src/mir.tr"
            set_add(out, _tr_str_lit_len("self", 4LL));
#line 1865 "src/mir.tr"
            long long i = 0LL;
#line 1866 "src/mir.tr"
            while ((i < args->len)) {
#line 1867 "src/mir.tr"
                collect_uses_ex(((HirExpr*)List_ptr_get(args, i)), out, true);
#line 1868 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_ESuperPropAccess) {
#line 1870 "src/mir.tr"
        if (total_mode) {
#line 1870 "src/mir.tr"
            set_add(out, _tr_str_lit_len("self", 4LL));
        }
    } else if (_t2730.tag == HirExpr_EList) {
        __auto_type items = _t2730.data.EList.items;
#line 1872 "src/mir.tr"
        if (total_mode) {
#line 1873 "src/mir.tr"
            long long i = 0LL;
#line 1874 "src/mir.tr"
            while ((i < items->len)) {
#line 1875 "src/mir.tr"
                collect_uses_ex(((HirExpr*)List_ptr_get(items, i)), out, true);
#line 1876 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_ESet) {
        __auto_type items = _t2730.data.ESet.items;
#line 1878 "src/mir.tr"
        if (total_mode) {
#line 1879 "src/mir.tr"
            long long i = 0LL;
#line 1880 "src/mir.tr"
            while ((i < items->len)) {
#line 1881 "src/mir.tr"
                collect_uses_ex(((HirExpr*)List_ptr_get(items, i)), out, true);
#line 1882 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_ETuple) {
        __auto_type items = _t2730.data.ETuple.items;
#line 1884 "src/mir.tr"
        if (total_mode) {
#line 1885 "src/mir.tr"
            long long i = 0LL;
#line 1886 "src/mir.tr"
            while ((i < items->len)) {
#line 1887 "src/mir.tr"
                collect_uses_ex(((HirExpr*)List_ptr_get(items, i)), out, true);
#line 1888 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_EDict) {
        __auto_type ks = _t2730.data.EDict.keys;
__auto_type vs = _t2730.data.EDict.vals;
#line 1890 "src/mir.tr"
        if (total_mode) {
#line 1891 "src/mir.tr"
            long long i = 0LL;
#line 1892 "src/mir.tr"
            while ((i < ks->len)) {
#line 1893 "src/mir.tr"
                collect_uses_ex(((HirExpr*)List_ptr_get(ks, i)), out, true);
#line 1894 "src/mir.tr"
                i = (i + 1LL);
            }
#line 1895 "src/mir.tr"
            long long j = 0LL;
#line 1896 "src/mir.tr"
            while ((j < vs->len)) {
#line 1897 "src/mir.tr"
                collect_uses_ex(((HirExpr*)List_ptr_get(vs, j)), out, true);
#line 1898 "src/mir.tr"
                j = (j + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_EListComp) {
        __auto_type el = _t2730.data.EListComp.element;
__auto_type gens = _t2730.data.EListComp.generators;
#line 1900 "src/mir.tr"
        if (total_mode) {
#line 1901 "src/mir.tr"
            collect_uses_ex(el, out, true);
#line 1902 "src/mir.tr"
            long long i = 0LL;
#line 1903 "src/mir.tr"
            while ((i < gens->len)) {
#line 1904 "src/mir.tr"
                HirComprehension* g = _TR_PTR_DEREF(((HirComprehension**)List_ptr_get(gens, i)));
#line 1905 "src/mir.tr"
                collect_uses_ex(g->iter, out, true);
#line 1906 "src/mir.tr"
                long long ji = 0LL;
#line 1907 "src/mir.tr"
                while ((ji < g->ifs->len)) {
#line 1908 "src/mir.tr"
                    collect_uses_ex(((HirExpr*)List_ptr_get(g->ifs, ji)), out, true);
#line 1909 "src/mir.tr"
                    ji = (ji + 1LL);
                }
#line 1910 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_EGeneratorExpr) {
        __auto_type el = _t2730.data.EGeneratorExpr.element;
__auto_type gens = _t2730.data.EGeneratorExpr.generators;
#line 1912 "src/mir.tr"
        if (total_mode) {
#line 1913 "src/mir.tr"
            collect_uses_ex(el, out, true);
#line 1914 "src/mir.tr"
            long long i = 0LL;
#line 1915 "src/mir.tr"
            while ((i < gens->len)) {
#line 1916 "src/mir.tr"
                HirComprehension* g = _TR_PTR_DEREF(((HirComprehension**)List_ptr_get(gens, i)));
#line 1917 "src/mir.tr"
                collect_uses_ex(g->iter, out, true);
#line 1918 "src/mir.tr"
                long long ji = 0LL;
#line 1919 "src/mir.tr"
                while ((ji < g->ifs->len)) {
#line 1920 "src/mir.tr"
                    collect_uses_ex(((HirExpr*)List_ptr_get(g->ifs, ji)), out, true);
#line 1921 "src/mir.tr"
                    ji = (ji + 1LL);
                }
#line 1922 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2730.tag == HirExpr_ESlice) {
        __auto_type s = _t2730.data.ESlice.start;
__auto_type e2 = _t2730.data.ESlice.stop;
__auto_type st = _t2730.data.ESlice.step;
#line 1924 "src/mir.tr"
        if (total_mode) {
#line 1925 "src/mir.tr"
            collect_uses_ex(s, out, true);
#line 1926 "src/mir.tr"
            collect_uses_ex(e2, out, true);
#line 1927 "src/mir.tr"
            collect_uses_ex(st, out, true);
        }
    } else if (_t2730.tag == HirExpr_ERange) {
        __auto_type s = _t2730.data.ERange.start;
__auto_type e2 = _t2730.data.ERange.end;
#line 1929 "src/mir.tr"
        if (total_mode) {
#line 1930 "src/mir.tr"
            collect_uses_ex(s, out, true);
#line 1931 "src/mir.tr"
            collect_uses_ex(e2, out, true);
        }
    } else if (_t2730.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2730.data.EAwaitTimeout.expr;
__auto_type t = _t2730.data.EAwaitTimeout.timeout_ms;
#line 1933 "src/mir.tr"
        if (total_mode) {
#line 1934 "src/mir.tr"
            collect_uses_ex(x, out, true);
#line 1935 "src/mir.tr"
            collect_uses_ex(t, out, true);
        }
    } else if (_t2730.tag == HirExpr_EYield) {
        __auto_type x = _t2730.data.EYield.expr;
#line 1937 "src/mir.tr"
        if (total_mode) {
#line 1937 "src/mir.tr"
            collect_uses_ex(x, out, true);
        }
    } else if (1) {
        __auto_type _ = _t2730;
        /* pass */
    }
}

__attribute__((hot)) void collect_raw_borrows(HirExpr* e, LiveSet* out) {
#line 1952 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 1952 "src/mir.tr"
        return;
    }
#line 1953 "src/mir.tr"
    __auto_type _t2732 = _TR_PTR_DEREF(e);
    if (_t2732.tag == HirExpr_ECast) {
        __auto_type inner = _t2732.data.ECast.expr;
__auto_type ty = _t2732.data.ECast.target_ty;
#line 1955 "src/mir.tr"
        if (_tr_str_eqv((ty->name), (_tr_str_lit_len("Pointer", 7LL)))) {
#line 1956 "src/mir.tr"
            __auto_type _t2733 = _TR_PTR_DEREF(inner);
            if (_t2733.tag == HirExpr_EIdent) {
                __auto_type nm = _t2733.data.EIdent.name;
                bool _a = LiveSet_add(out, nm);
            } else if (1) {
                __auto_type _ = _t2733;
                /* pass */
            }
        }
#line 1959 "src/mir.tr"
        collect_raw_borrows(inner, out);
    } else if (_t2732.tag == HirExpr_EUnaryOp) {
        __auto_type op = _t2732.data.EUnaryOp.op;
__auto_type inner = _t2732.data.EUnaryOp.expr;
#line 1961 "src/mir.tr"
        if (_tr_str_eqv((op), (_tr_str_lit_len("&", 1LL)))) {
#line 1962 "src/mir.tr"
            __auto_type _t2734 = _TR_PTR_DEREF(inner);
            if (_t2734.tag == HirExpr_EIdent) {
                __auto_type nm = _t2734.data.EIdent.name;
                bool _b = LiveSet_add(out, nm);
            } else if (1) {
                __auto_type _ = _t2734;
                /* pass */
            }
        }
#line 1965 "src/mir.tr"
        collect_raw_borrows(inner, out);
    } else if (_t2732.tag == HirExpr_EBinOp) {
        __auto_type l = _t2732.data.EBinOp.left;
__auto_type r = _t2732.data.EBinOp.right;
#line 1967 "src/mir.tr"
        collect_raw_borrows(l, out);
#line 1968 "src/mir.tr"
        collect_raw_borrows(r, out);
    } else if (_t2732.tag == HirExpr_ECall) {
        __auto_type callee = _t2732.data.ECall.callee;
__auto_type args = _t2732.data.ECall.args;
#line 1970 "src/mir.tr"
        collect_raw_borrows(callee, out);
#line 1971 "src/mir.tr"
        long long i = 0LL;
#line 1972 "src/mir.tr"
        while ((i < args->len)) {
#line 1973 "src/mir.tr"
            collect_raw_borrows(((HirExpr*)List_ptr_get(args, i)), out);
#line 1974 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2732.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2732.data.EMethodCall.obj;
__auto_type args = _t2732.data.EMethodCall.args;
#line 1976 "src/mir.tr"
        collect_raw_borrows(obj, out);
#line 1977 "src/mir.tr"
        long long i = 0LL;
#line 1978 "src/mir.tr"
        while ((i < args->len)) {
#line 1979 "src/mir.tr"
            collect_raw_borrows(((HirExpr*)List_ptr_get(args, i)), out);
#line 1980 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2732.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2732.data.EPropAccess.obj;
        collect_raw_borrows(obj, out);
    } else if (_t2732.tag == HirExpr_EIndex) {
        __auto_type obj = _t2732.data.EIndex.obj;
__auto_type idx = _t2732.data.EIndex._tr_v_index;
#line 1983 "src/mir.tr"
        collect_raw_borrows(obj, out);
#line 1984 "src/mir.tr"
        collect_raw_borrows(idx, out);
    } else if (_t2732.tag == HirExpr_EAwait) {
        __auto_type x = _t2732.data.EAwait.expr;
        collect_raw_borrows(x, out);
    } else if (_t2732.tag == HirExpr_EIfElse) {
        __auto_type c = _t2732.data.EIfElse.cond;
__auto_type t = _t2732.data.EIfElse.then_e;
__auto_type f = _t2732.data.EIfElse.else_e;
#line 1987 "src/mir.tr"
        collect_raw_borrows(c, out);
#line 1988 "src/mir.tr"
        collect_raw_borrows(t, out);
#line 1989 "src/mir.tr"
        collect_raw_borrows(f, out);
    } else if (1) {
        __auto_type _ = _t2732;
        /* pass */
    }
}

__attribute__((hot)) void add_exposed_ex(HirExpr* e, List_TrStr* gen, List_TrStr* kill, bool total_mode) {
#line 1997 "src/mir.tr"
    List_TrStr* tmp = (void*)List_TrStr_new();
#line 1998 "src/mir.tr"
    collect_uses_ex(e, tmp, total_mode);
#line 1999 "src/mir.tr"
    long long i = 0LL;
#line 2000 "src/mir.tr"
    while ((i < tmp->len)) {
#line 2001 "src/mir.tr"
        if (({ TrStr _at_t2736 = (List_TrStr_get(tmp, i)); __auto_type _wr = ((!set_contains(kill, _at_t2736))); _tr_str_release(_at_t2736); _wr; })) {
#line 2001 "src/mir.tr"
            ({ TrStr _at_t2737 = (List_TrStr_get(tmp, i)); set_add(gen, _at_t2737); _tr_str_release(_at_t2737); });
        }
#line 2002 "src/mir.tr"
        i = (i + 1LL);
    }
    List_TrStr_free(tmp);
}

__attribute__((hot)) void block_use_def_ex(MirBlock* blk, List_TrStr* gen, List_TrStr* kill, bool total_mode) {
#line 2005 "src/mir.tr"
    long long i = 0LL;
#line 2006 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 2007 "src/mir.tr"
        __auto_type _t2738 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t2738.tag == MirStmt_MDeclare) {
            __auto_type p = _t2738.data.MDeclare.place;
__auto_type val = _t2738.data.MDeclare.value;
#line 2009 "src/mir.tr"
            add_exposed_ex(val, gen, kill, total_mode);
#line 2010 "src/mir.tr"
            set_add(kill, p);
        } else if (_t2738.tag == MirStmt_MAssign) {
            __auto_type p = _t2738.data.MAssign.place;
__auto_type val = _t2738.data.MAssign.value;
#line 2012 "src/mir.tr"
            add_exposed_ex(val, gen, kill, total_mode);
#line 2013 "src/mir.tr"
            set_add(kill, p);
        } else if (_t2738.tag == MirStmt_MEval) {
            __auto_type val = _t2738.data.MEval.value;
            add_exposed_ex(val, gen, kill, total_mode);
        } else if (1) {
            __auto_type _ = _t2738;
            /* pass */
        }
#line 2016 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2017 "src/mir.tr"
    __auto_type _t2739 = _TR_PTR_DEREF(blk->term);
    if (_t2739.tag == MirTerm_TBranch) {
        __auto_type cond = _t2739.data.TBranch.cond;
        add_exposed_ex(cond, gen, kill, total_mode);
    } else if (_t2739.tag == MirTerm_TReturn) {
        __auto_type val = _t2739.data.TReturn.value;
        add_exposed_ex(val, gen, kill, total_mode);
    } else if (_t2739.tag == MirTerm_TRaise) {
        __auto_type val = _t2739.data.TRaise.value;
        add_exposed_ex(val, gen, kill, total_mode);
    } else if (_t2739.tag == MirTerm_TUnwindBranch) {
        __auto_type expr = _t2739.data.TUnwindBranch.expr;
        add_exposed_ex(expr, gen, kill, total_mode);
    } else if (1) {
        __auto_type _ = _t2739;
        /* pass */
    }
}

__attribute__((hot)) void block_succs(MirBlock* blk, List_i64* out) {
#line 2025 "src/mir.tr"
    __auto_type _t2740 = _TR_PTR_DEREF(blk->term);
    if (_t2740.tag == MirTerm_TGoto) {
        __auto_type n = _t2740.data.TGoto.target;
        List_i64_append(out, n);
    } else if (_t2740.tag == MirTerm_TBranch) {
        __auto_type t = _t2740.data.TBranch.t;
__auto_type e = _t2740.data.TBranch.e;
#line 2028 "src/mir.tr"
        List_i64_append(out, t);
#line 2029 "src/mir.tr"
        List_i64_append(out, e);
    } else if (_t2740.tag == MirTerm_TUnwindBranch) {
        __auto_type ok_b = _t2740.data.TUnwindBranch.ok_bb;
__auto_type err_b = _t2740.data.TUnwindBranch.err_bb;
#line 2031 "src/mir.tr"
        List_i64_append(out, ok_b);
#line 2032 "src/mir.tr"
        List_i64_append(out, err_b);
    } else if (1) {
        __auto_type _ = _t2740;
        /* pass */
    }
}

__attribute__((hot)) List_ptr* compute_liveness(MirFunction* mf) {
#line 2140 "src/mir.tr"
    long long n = mf->blocks->len;
#line 2141 "src/mir.tr"
    List_ptr* uses = (void*)List_ptr_new();
#line 2142 "src/mir.tr"
    List_ptr* defs = (void*)List_ptr_new();
#line 2143 "src/mir.tr"
    List_ptr* live_in = (void*)List_ptr_new();
#line 2144 "src/mir.tr"
    List_ptr* live_out = (void*)List_ptr_new();
#line 2145 "src/mir.tr"
    long long i = 0LL;
#line 2146 "src/mir.tr"
    while ((i < n)) {
#line 2147 "src/mir.tr"
        LiveSet* u = LiveSet_init();
#line 2148 "src/mir.tr"
        LiveSet* d = LiveSet_init();
#line 2149 "src/mir.tr"
        block_use_def_ex(((MirBlock*)List_ptr_get(mf->blocks, i)), u->items, d->items, mf->total_mode);
#line 2150 "src/mir.tr"
        List_ptr_append(uses, _tr_obj_retain(u));
#line 2151 "src/mir.tr"
        List_ptr_append(defs, _tr_obj_retain(d));
#line 2152 "src/mir.tr"
        List_ptr_append(live_in, LiveSet_init());
#line 2153 "src/mir.tr"
        List_ptr_append(live_out, LiveSet_init());
#line 2154 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(u, _trdrop_LiveSet);
        _tr_obj_release(d, _trdrop_LiveSet);
    }
#line 2155 "src/mir.tr"
    bool changed = true;
#line 2156 "src/mir.tr"
    while (changed) {
#line 2157 "src/mir.tr"
        changed = false;
#line 2158 "src/mir.tr"
        long long bi = (n - 1LL);
#line 2159 "src/mir.tr"
        while ((bi >= 0LL)) {
#line 2160 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 2161 "src/mir.tr"
            List_i64* sl = (void*)List_i64_new();
#line 2162 "src/mir.tr"
            block_succs(blk, sl);
#line 2163 "src/mir.tr"
            long long si = 0LL;
#line 2164 "src/mir.tr"
            while ((si < sl->len)) {
#line 2165 "src/mir.tr"
                if (({ __auto_type _ord_t2748 = (((LiveSet*)List_ptr_get(live_out, bi))); __auto_type _ord_t2749 = (((LiveSet*)List_ptr_get(live_in, List_i64_get(sl, si)))); __auto_type _wr = (LiveSet_union_in(_ord_t2748, _ord_t2749)); _wr; })) {
#line 2165 "src/mir.tr"
                    changed = true;
                }
#line 2166 "src/mir.tr"
                si = (si + 1LL);
            }
#line 2167 "src/mir.tr"
            if (({ __auto_type _ord_t2750 = (((LiveSet*)List_ptr_get(live_in, bi))); __auto_type _ord_t2751 = (((LiveSet*)List_ptr_get(uses, bi))); __auto_type _wr = (LiveSet_union_in(_ord_t2750, _ord_t2751)); _wr; })) {
#line 2167 "src/mir.tr"
                changed = true;
            }
#line 2168 "src/mir.tr"
            if (({ __auto_type _ord_t2752 = (((LiveSet*)List_ptr_get(live_in, bi))); __auto_type _ord_t2753 = (((LiveSet*)List_ptr_get(live_out, bi))); __auto_type _ord_t2754 = (((LiveSet*)List_ptr_get(defs, bi))); __auto_type _wr = (LiveSet_union_except(_ord_t2752, _ord_t2753, _ord_t2754)); _wr; })) {
#line 2168 "src/mir.tr"
                changed = true;
            }
#line 2169 "src/mir.tr"
            bi = (bi - 1LL);
            List_i64_free(sl);
        }
    }
#line 2170 "src/mir.tr"
    List_ptr_free_obj(uses, _trdrop_LiveSet);
    List_ptr_free_obj(defs, _trdrop_LiveSet);
    List_ptr_free_obj(live_in, _trdrop_LiveSet);
    return live_out;
}

__attribute__((hot)) void collect_moves(HirExpr* e, List_TrStr* out) {
#line 2191 "src/mir.tr"
    collect_moves_ex(e, out, false);
}

__attribute__((hot)) void collect_moves_ex(HirExpr* e, List_TrStr* out, bool total_mode) {
#line 2194 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 2194 "src/mir.tr"
        return;
    }
#line 2195 "src/mir.tr"
    __auto_type _t2755 = _TR_PTR_DEREF(e);
    if (_t2755.tag == HirExpr_EIdent) {
        __auto_type nm = _t2755.data.EIdent.name;
__auto_type ismv = _t2755.data.EIdent.is_move;
#line 2197 "src/mir.tr"
        if (ismv) {
#line 2197 "src/mir.tr"
            set_add(out, nm);
        }
    } else if (_t2755.tag == HirExpr_EBinOp) {
        __auto_type l = _t2755.data.EBinOp.left;
__auto_type r = _t2755.data.EBinOp.right;
#line 2199 "src/mir.tr"
        collect_moves_ex(l, out, total_mode);
#line 2200 "src/mir.tr"
        collect_moves_ex(r, out, total_mode);
    } else if (_t2755.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2755.data.EUnaryOp.expr;
        collect_moves_ex(x, out, total_mode);
    } else if (_t2755.tag == HirExpr_ECall) {
        __auto_type callee = _t2755.data.ECall.callee;
__auto_type args = _t2755.data.ECall.args;
#line 2203 "src/mir.tr"
        collect_moves_ex(callee, out, total_mode);
#line 2204 "src/mir.tr"
        long long i = 0LL;
#line 2205 "src/mir.tr"
        while ((i < args->len)) {
#line 2206 "src/mir.tr"
            collect_moves_ex(((HirExpr*)List_ptr_get(args, i)), out, total_mode);
#line 2207 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2755.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2755.data.EMethodCall.obj;
__auto_type args = _t2755.data.EMethodCall.args;
#line 2209 "src/mir.tr"
        collect_moves_ex(obj, out, total_mode);
#line 2210 "src/mir.tr"
        long long i = 0LL;
#line 2211 "src/mir.tr"
        while ((i < args->len)) {
#line 2212 "src/mir.tr"
            collect_moves_ex(((HirExpr*)List_ptr_get(args, i)), out, total_mode);
#line 2213 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2755.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2755.data.EPropAccess.obj;
        collect_moves_ex(obj, out, total_mode);
    } else if (_t2755.tag == HirExpr_EIndex) {
        __auto_type obj = _t2755.data.EIndex.obj;
__auto_type idx = _t2755.data.EIndex._tr_v_index;
#line 2216 "src/mir.tr"
        collect_moves_ex(obj, out, total_mode);
#line 2217 "src/mir.tr"
        collect_moves_ex(idx, out, total_mode);
    } else if (_t2755.tag == HirExpr_ECast) {
        __auto_type x = _t2755.data.ECast.expr;
        collect_moves_ex(x, out, total_mode);
    } else if (_t2755.tag == HirExpr_EAwait) {
        __auto_type x = _t2755.data.EAwait.expr;
        collect_moves_ex(x, out, total_mode);
    } else if (_t2755.tag == HirExpr_EIfElse) {
        __auto_type c = _t2755.data.EIfElse.cond;
__auto_type t = _t2755.data.EIfElse.then_e;
__auto_type f = _t2755.data.EIfElse.else_e;
#line 2221 "src/mir.tr"
        collect_moves_ex(c, out, total_mode);
#line 2222 "src/mir.tr"
        collect_moves_ex(t, out, total_mode);
#line 2223 "src/mir.tr"
        collect_moves_ex(f, out, total_mode);
    } else if (_t2755.tag == HirExpr_ETryExpr) {
        __auto_type inner = _t2755.data.ETryExpr.expr;
#line 2225 "src/mir.tr"
        if (total_mode) {
#line 2225 "src/mir.tr"
            collect_moves_ex(inner, out, true);
        }
    } else if (_t2755.tag == HirExpr_EFString) {
        __auto_type parts = _t2755.data.EFString.parts;
#line 2227 "src/mir.tr"
        if (total_mode) {
#line 2228 "src/mir.tr"
            long long i = 0LL;
#line 2229 "src/mir.tr"
            while ((i < parts->len)) {
#line 2230 "src/mir.tr"
                HirFStringPart* p = ((HirFStringPart*)List_ptr_get(parts, i));
#line 2231 "src/mir.tr"
                if (p->is_expr) {
#line 2231 "src/mir.tr"
                    collect_moves_ex(p->expr, out, true);
                }
#line 2232 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2755.tag == HirExpr_EList) {
        __auto_type items = _t2755.data.EList.items;
#line 2234 "src/mir.tr"
        if (total_mode) {
#line 2235 "src/mir.tr"
            long long i = 0LL;
#line 2236 "src/mir.tr"
            while ((i < items->len)) {
#line 2237 "src/mir.tr"
                collect_moves_ex(((HirExpr*)List_ptr_get(items, i)), out, true);
#line 2238 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2755.tag == HirExpr_ESet) {
        __auto_type items = _t2755.data.ESet.items;
#line 2240 "src/mir.tr"
        if (total_mode) {
#line 2241 "src/mir.tr"
            long long i = 0LL;
#line 2242 "src/mir.tr"
            while ((i < items->len)) {
#line 2243 "src/mir.tr"
                collect_moves_ex(((HirExpr*)List_ptr_get(items, i)), out, true);
#line 2244 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2755.tag == HirExpr_ETuple) {
        __auto_type items = _t2755.data.ETuple.items;
#line 2246 "src/mir.tr"
        if (total_mode) {
#line 2247 "src/mir.tr"
            long long i = 0LL;
#line 2248 "src/mir.tr"
            while ((i < items->len)) {
#line 2249 "src/mir.tr"
                collect_moves_ex(((HirExpr*)List_ptr_get(items, i)), out, true);
#line 2250 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2755.tag == HirExpr_EDict) {
        __auto_type ks = _t2755.data.EDict.keys;
__auto_type vs = _t2755.data.EDict.vals;
#line 2252 "src/mir.tr"
        if (total_mode) {
#line 2253 "src/mir.tr"
            long long i = 0LL;
#line 2254 "src/mir.tr"
            while ((i < ks->len)) {
#line 2255 "src/mir.tr"
                collect_moves_ex(((HirExpr*)List_ptr_get(ks, i)), out, true);
#line 2256 "src/mir.tr"
                i = (i + 1LL);
            }
#line 2257 "src/mir.tr"
            long long j = 0LL;
#line 2258 "src/mir.tr"
            while ((j < vs->len)) {
#line 2259 "src/mir.tr"
                collect_moves_ex(((HirExpr*)List_ptr_get(vs, j)), out, true);
#line 2260 "src/mir.tr"
                j = (j + 1LL);
            }
        }
    } else if (_t2755.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2755.data.ESuperMethodCall.args;
#line 2262 "src/mir.tr"
        if (total_mode) {
#line 2263 "src/mir.tr"
            long long i = 0LL;
#line 2264 "src/mir.tr"
            while ((i < args->len)) {
#line 2265 "src/mir.tr"
                collect_moves_ex(((HirExpr*)List_ptr_get(args, i)), out, true);
#line 2266 "src/mir.tr"
                i = (i + 1LL);
            }
        }
    } else if (_t2755.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2755.data.EAwaitTimeout.expr;
__auto_type t = _t2755.data.EAwaitTimeout.timeout_ms;
#line 2268 "src/mir.tr"
        if (total_mode) {
#line 2269 "src/mir.tr"
            collect_moves_ex(x, out, true);
#line 2270 "src/mir.tr"
            collect_moves_ex(t, out, true);
        }
    } else if (_t2755.tag == HirExpr_EYield) {
        __auto_type x = _t2755.data.EYield.expr;
#line 2272 "src/mir.tr"
        if (total_mode) {
#line 2272 "src/mir.tr"
            collect_moves_ex(x, out, true);
        }
    } else if (_t2755.tag == HirExpr_ESlice) {
        __auto_type s = _t2755.data.ESlice.start;
__auto_type e2 = _t2755.data.ESlice.stop;
__auto_type st = _t2755.data.ESlice.step;
#line 2274 "src/mir.tr"
        if (total_mode) {
#line 2275 "src/mir.tr"
            collect_moves_ex(s, out, true);
#line 2276 "src/mir.tr"
            collect_moves_ex(e2, out, true);
#line 2277 "src/mir.tr"
            collect_moves_ex(st, out, true);
        }
    } else if (_t2755.tag == HirExpr_ERange) {
        __auto_type s = _t2755.data.ERange.start;
__auto_type e2 = _t2755.data.ERange.end;
#line 2279 "src/mir.tr"
        if (total_mode) {
#line 2280 "src/mir.tr"
            collect_moves_ex(s, out, true);
#line 2281 "src/mir.tr"
            collect_moves_ex(e2, out, true);
        }
    } else if (1) {
        __auto_type _ = _t2755;
        /* pass */
    }
}

__attribute__((hot)) bool is_free_fn(TrStr n) {
#line 2286 "src/mir.tr"
    return (((((_tr_str_eqv((n), (_tr_str_lit_len("dealloc", 7LL))) || _tr_str_eqv((n), (_tr_str_lit_len("free", 4LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_c_free", 10LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_free", 8LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_str_release", 15LL)))) || _tr_str_eqv((n), (_tr_str_lit_len("_tr_str_free", 12LL))));
}

__attribute__((hot)) TrStr free_target(HirExpr* arg) {
#line 2291 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(arg)) == ((unsigned long long)(0LL)))) {
#line 2291 "src/mir.tr"
        return _tr_str_lit_len("", 0LL);
    }
#line 2292 "src/mir.tr"
    __auto_type _t2756 = _TR_PTR_DEREF(arg);
    if (_t2756.tag == HirExpr_EIdent) {
        __auto_type n = _t2756.data.EIdent.name;
        TrStr _trret226 = _tr_str_retain(n);
        return _trret226;
    } else if (_t2756.tag == HirExpr_ECast) {
        __auto_type x = _t2756.data.ECast.expr;
        return free_target(x);
    } else if (1) {
        __auto_type _ = _t2756;
        return _tr_str_lit_len("", 0LL);
    }
}

__attribute__((hot)) void collect_frees(HirExpr* e, List_TrStr* out) {
#line 2305 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 2305 "src/mir.tr"
        return;
    }
#line 2306 "src/mir.tr"
    __auto_type _t2757 = _TR_PTR_DEREF(e);
    if (_t2757.tag == HirExpr_ECall) {
        __auto_type callee = _t2757.data.ECall.callee;
__auto_type args = _t2757.data.ECall.args;
#line 2308 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(callee)) != ((unsigned long long)(0LL)))) {
#line 2309 "src/mir.tr"
            __auto_type _t2758 = _TR_PTR_DEREF(callee);
            if (_t2758.tag == HirExpr_EIdent) {
                __auto_type cn = _t2758.data.EIdent.name;
#line 2311 "src/mir.tr"
                if ((is_free_fn(cn) && (args->len > 0LL))) {
#line 2312 "src/mir.tr"
                    TrStr ft = free_target(((HirExpr*)List_ptr_get(args, 0LL)));
#line 2313 "src/mir.tr"
                    if ((!_tr_str_eqv((ft), (_tr_str_lit_len("", 0LL))))) {
#line 2313 "src/mir.tr"
                        set_add(out, ft);
                    }
                    _tr_str_release(ft);
                }
            } else if (1) {
                __auto_type _ = _t2758;
                /* pass */
            }
        }
#line 2315 "src/mir.tr"
        collect_frees(callee, out);
#line 2316 "src/mir.tr"
        long long i = 0LL;
#line 2317 "src/mir.tr"
        while ((i < args->len)) {
#line 2318 "src/mir.tr"
            collect_frees(((HirExpr*)List_ptr_get(args, i)), out);
#line 2319 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2757.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2757.data.EMethodCall.obj;
__auto_type m = _t2757.data.EMethodCall.method;
__auto_type args = _t2757.data.EMethodCall.args;
#line 2321 "src/mir.tr"
        if (_tr_str_eqv((m), (_tr_str_lit_len("free", 4LL)))) {
#line 2322 "src/mir.tr"
            __auto_type _t2759 = _TR_PTR_DEREF(obj);
            if (_t2759.tag == HirExpr_EIdent) {
                __auto_type on = _t2759.data.EIdent.name;
                set_add(out, on);
            } else if (1) {
                __auto_type _ = _t2759;
                /* pass */
            }
        }
#line 2325 "src/mir.tr"
        collect_frees(obj, out);
#line 2326 "src/mir.tr"
        long long j = 0LL;
#line 2327 "src/mir.tr"
        while ((j < args->len)) {
#line 2328 "src/mir.tr"
            collect_frees(((HirExpr*)List_ptr_get(args, j)), out);
#line 2329 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (_t2757.tag == HirExpr_EBinOp) {
        __auto_type l = _t2757.data.EBinOp.left;
__auto_type r = _t2757.data.EBinOp.right;
#line 2331 "src/mir.tr"
        collect_frees(l, out);
#line 2332 "src/mir.tr"
        collect_frees(r, out);
    } else if (_t2757.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2757.data.EUnaryOp.expr;
        collect_frees(x, out);
    } else if (_t2757.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2757.data.EPropAccess.obj;
        collect_frees(obj, out);
    } else if (_t2757.tag == HirExpr_EIndex) {
        __auto_type obj = _t2757.data.EIndex.obj;
__auto_type idx = _t2757.data.EIndex._tr_v_index;
#line 2336 "src/mir.tr"
        collect_frees(obj, out);
#line 2337 "src/mir.tr"
        collect_frees(idx, out);
    } else if (_t2757.tag == HirExpr_ECast) {
        __auto_type x = _t2757.data.ECast.expr;
        collect_frees(x, out);
    } else if (_t2757.tag == HirExpr_EAwait) {
        __auto_type x = _t2757.data.EAwait.expr;
        collect_frees(x, out);
    } else if (1) {
        __auto_type _ = _t2757;
        /* pass */
    }
}

__attribute__((hot)) void block_gen_own(MirBlock* blk, List_TrStr* out) {
#line 2344 "src/mir.tr"
    long long i = 0LL;
#line 2345 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 2346 "src/mir.tr"
        __auto_type _t2760 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t2760.tag == MirStmt_MDeclare) {
            __auto_type p = _t2760.data.MDeclare.place;
#line 2348 "src/mir.tr"
            if ((!_tr_str_starts_withv((p), (_tr_str_lit_len("_anf", 4LL))))) {
#line 2348 "src/mir.tr"
                set_add(out, p);
            }
        } else if (_t2760.tag == MirStmt_MAssign) {
            __auto_type p = _t2760.data.MAssign.place;
            set_add(out, p);
        } else if (_t2760.tag == MirStmt_MEval) {
            __auto_type _ = _t2760.data.MEval.value;
            /* pass */
        } else if (1) {
            __auto_type _ = _t2760;
            /* pass */
        }
#line 2352 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void block_moves(MirBlock* blk, List_TrStr* out) {
#line 2356 "src/mir.tr"
    block_moves_ex(blk, out, false);
}

__attribute__((hot)) void block_moves_ex(MirBlock* blk, List_TrStr* out, bool total_mode) {
#line 2359 "src/mir.tr"
    long long i = 0LL;
#line 2360 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 2361 "src/mir.tr"
        __auto_type _t2761 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t2761.tag == MirStmt_MDeclare) {
            __auto_type val = _t2761.data.MDeclare.value;
#line 2363 "src/mir.tr"
            collect_moves_ex(val, out, total_mode);
#line 2364 "src/mir.tr"
            collect_frees(val, out);
        } else if (_t2761.tag == MirStmt_MAssign) {
            __auto_type val = _t2761.data.MAssign.value;
#line 2366 "src/mir.tr"
            collect_moves_ex(val, out, total_mode);
#line 2367 "src/mir.tr"
            collect_frees(val, out);
        } else if (_t2761.tag == MirStmt_MEval) {
            __auto_type val = _t2761.data.MEval.value;
#line 2369 "src/mir.tr"
            collect_moves_ex(val, out, total_mode);
#line 2370 "src/mir.tr"
            collect_frees(val, out);
        } else if (1) {
            __auto_type _ = _t2761;
            /* pass */
        }
#line 2372 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2373 "src/mir.tr"
    __auto_type _t2762 = _TR_PTR_DEREF(blk->term);
    if (_t2762.tag == MirTerm_TBranch) {
        __auto_type cond = _t2762.data.TBranch.cond;
        collect_moves_ex(cond, out, total_mode);
    } else if (_t2762.tag == MirTerm_TReturn) {
        __auto_type val = _t2762.data.TReturn.value;
#line 2376 "src/mir.tr"
        collect_moves_ex(val, out, total_mode);
#line 2380 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(val)) != ((unsigned long long)(0LL)))) {
#line 2381 "src/mir.tr"
            __auto_type _t2763 = _TR_PTR_DEREF(val);
            if (_t2763.tag == HirExpr_EIdent) {
                __auto_type rnm = _t2763.data.EIdent.name;
                set_add(out, rnm);
            } else if (1) {
                __auto_type _ = _t2763;
                /* pass */
            }
        }
    } else if (_t2762.tag == MirTerm_TRaise) {
        __auto_type val = _t2762.data.TRaise.value;
#line 2385 "src/mir.tr"
        collect_moves_ex(val, out, total_mode);
#line 2386 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(val)) != ((unsigned long long)(0LL)))) {
#line 2387 "src/mir.tr"
            __auto_type _t2764 = _TR_PTR_DEREF(val);
            if (_t2764.tag == HirExpr_EIdent) {
                __auto_type rnm = _t2764.data.EIdent.name;
                set_add(out, rnm);
            } else if (1) {
                __auto_type _ = _t2764;
                /* pass */
            }
        }
    } else if (_t2762.tag == MirTerm_TUnwindBranch) {
        __auto_type expr = _t2762.data.TUnwindBranch.expr;
        collect_moves_ex(expr, out, total_mode);
    } else if (1) {
        __auto_type _ = _t2762;
        /* pass */
    }
}

__attribute__((hot)) void preds_of(MirFunction* mf, long long b, List_i64* out) {
#line 2395 "src/mir.tr"
    long long i = 0LL;
#line 2396 "src/mir.tr"
    while ((i < mf->blocks->len)) {
#line 2397 "src/mir.tr"
        List_i64* sl = (void*)List_i64_new();
#line 2398 "src/mir.tr"
        block_succs(((MirBlock*)List_ptr_get(mf->blocks, i)), sl);
#line 2399 "src/mir.tr"
        long long j = 0LL;
#line 2400 "src/mir.tr"
        while ((j < sl->len)) {
#line 2401 "src/mir.tr"
            if ((List_i64_get(sl, j) == b)) {
#line 2401 "src/mir.tr"
                List_i64_append(out, i);
            }
#line 2402 "src/mir.tr"
            j = (j + 1LL);
        }
#line 2403 "src/mir.tr"
        i = (i + 1LL);
        List_i64_free(sl);
    }
}

__attribute__((hot)) List_ptr* compute_drops(MirFunction* mf, List_ptr* live_out) {
#line 2407 "src/mir.tr"
    long long n = mf->blocks->len;
#line 2408 "src/mir.tr"
    List_ptr* gen = (void*)List_ptr_new();
#line 2409 "src/mir.tr"
    List_ptr* kill = (void*)List_ptr_new();
#line 2410 "src/mir.tr"
    List_ptr* own_out = (void*)List_ptr_new();
#line 2411 "src/mir.tr"
    LiveSet* universe = LiveSet_init();
#line 2412 "src/mir.tr"
    long long i = 0LL;
#line 2413 "src/mir.tr"
    while ((i < n)) {
#line 2414 "src/mir.tr"
        LiveSet* g = LiveSet_init();
#line 2415 "src/mir.tr"
        LiveSet* k = LiveSet_init();
#line 2416 "src/mir.tr"
        block_gen_own(((MirBlock*)List_ptr_get(mf->blocks, i)), g->items);
#line 2417 "src/mir.tr"
        block_moves_ex(((MirBlock*)List_ptr_get(mf->blocks, i)), k->items, mf->total_mode);
#line 2418 "src/mir.tr"
        List_ptr_append(gen, _tr_obj_retain(g));
#line 2419 "src/mir.tr"
        List_ptr_append(kill, _tr_obj_retain(k));
#line 2420 "src/mir.tr"
        bool _u = LiveSet_union_in(universe, g);
#line 2421 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(g, _trdrop_LiveSet);
        _tr_obj_release(k, _trdrop_LiveSet);
    }
#line 2423 "src/mir.tr"
    i = 0LL;
#line 2424 "src/mir.tr"
    while ((i < n)) {
#line 2425 "src/mir.tr"
        List_ptr_append(own_out, LiveSet_clone(universe));
#line 2426 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2427 "src/mir.tr"
    bool changed = true;
#line 2428 "src/mir.tr"
    while (changed) {
#line 2429 "src/mir.tr"
        changed = false;
#line 2430 "src/mir.tr"
        long long b = 0LL;
#line 2431 "src/mir.tr"
        while ((b < n)) {
#line 2432 "src/mir.tr"
            List_i64* preds = (void*)List_i64_new();
#line 2433 "src/mir.tr"
            preds_of(mf, b, preds);
#line 2434 "src/mir.tr"
            LiveSet* own_in = LiveSet_init();
#line 2435 "src/mir.tr"
            if ((preds->len > 0LL)) {
#line 2436 "src/mir.tr"
                LiveSet* _cltmp_t2773 = LiveSet_clone(((LiveSet*)List_ptr_get(own_out, List_i64_get(preds, 0LL))));
                _tr_obj_release(own_in, _trdrop_LiveSet);
                own_in = _cltmp_t2773;
#line 2437 "src/mir.tr"
                long long pi = 1LL;
#line 2438 "src/mir.tr"
                while ((pi < preds->len)) {
#line 2439 "src/mir.tr"
                    LiveSet_retain_common(own_in, ((LiveSet*)List_ptr_get(own_out, List_i64_get(preds, pi))));
#line 2440 "src/mir.tr"
                    pi = (pi + 1LL);
                }
            }
#line 2441 "src/mir.tr"
            bool _g = LiveSet_union_in(own_in, ((LiveSet*)List_ptr_get(gen, b)));
#line 2445 "src/mir.tr"
            LiveSet* owned_b = LiveSet_minus(own_in, ((LiveSet*)List_ptr_get(kill, b)));
#line 2446 "src/mir.tr"
            LiveSet* new_oo = LiveSet_clone(owned_b);
#line 2447 "src/mir.tr"
            LiveSet_retain_common(new_oo, ((LiveSet*)List_ptr_get(live_out, b)));
#line 2448 "src/mir.tr"
            if ((!LiveSet_equals(new_oo, ((LiveSet*)List_ptr_get(own_out, b))))) {
#line 2449 "src/mir.tr"
                changed = true;
#line 2450 "src/mir.tr"
                LiveSet_set_to(((LiveSet*)List_ptr_get(own_out, b)), new_oo);
            }
#line 2451 "src/mir.tr"
            b = (b + 1LL);
            List_i64_free(preds);
            _tr_obj_release(own_in, _trdrop_LiveSet);
            _tr_obj_release(owned_b, _trdrop_LiveSet);
            _tr_obj_release(new_oo, _trdrop_LiveSet);
        }
    }
#line 2453 "src/mir.tr"
    List_ptr* drops = (void*)List_ptr_new();
#line 2454 "src/mir.tr"
    i = 0LL;
#line 2455 "src/mir.tr"
    while ((i < n)) {
#line 2456 "src/mir.tr"
        List_i64* preds2 = (void*)List_i64_new();
#line 2457 "src/mir.tr"
        preds_of(mf, i, preds2);
#line 2458 "src/mir.tr"
        LiveSet* own_in2 = LiveSet_init();
#line 2459 "src/mir.tr"
        if ((preds2->len > 0LL)) {
#line 2460 "src/mir.tr"
            LiveSet* _cltmp_t2775 = LiveSet_clone(((LiveSet*)List_ptr_get(own_out, List_i64_get(preds2, 0LL))));
            _tr_obj_release(own_in2, _trdrop_LiveSet);
            own_in2 = _cltmp_t2775;
#line 2461 "src/mir.tr"
            long long pj = 1LL;
#line 2462 "src/mir.tr"
            while ((pj < preds2->len)) {
#line 2463 "src/mir.tr"
                LiveSet_retain_common(own_in2, ((LiveSet*)List_ptr_get(own_out, List_i64_get(preds2, pj))));
#line 2464 "src/mir.tr"
                pj = (pj + 1LL);
            }
        }
#line 2465 "src/mir.tr"
        bool _g2 = LiveSet_union_in(own_in2, ((LiveSet*)List_ptr_get(gen, i)));
#line 2466 "src/mir.tr"
        LiveSet* owned_i = LiveSet_minus(own_in2, ((LiveSet*)List_ptr_get(kill, i)));
#line 2467 "src/mir.tr"
        LiveSet* dead_i = LiveSet_minus(owned_i, ((LiveSet*)List_ptr_get(live_out, i)));
#line 2468 "src/mir.tr"
        List_ptr_append(drops, LiveSet_minus(dead_i, mf->unsafe_pinned));
#line 2469 "src/mir.tr"
        i = (i + 1LL);
        List_i64_free(preds2);
        _tr_obj_release(own_in2, _trdrop_LiveSet);
        _tr_obj_release(owned_i, _trdrop_LiveSet);
        _tr_obj_release(dead_i, _trdrop_LiveSet);
    }
#line 2470 "src/mir.tr"
    List_ptr_free_obj(gen, _trdrop_LiveSet);
    List_ptr_free_obj(kill, _trdrop_LiveSet);
    List_ptr_free_obj(own_out, _trdrop_LiveSet);
    _tr_obj_release(universe, _trdrop_LiveSet);
    return drops;
}

__attribute__((hot)) long long last_use_in_block(MirBlock* blk, TrStr name) {
#line 2487 "src/mir.tr"
    long long last = (-1LL);
#line 2488 "src/mir.tr"
    long long si = 0LL;
#line 2489 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 2490 "src/mir.tr"
        List_TrStr* tmp = (void*)List_TrStr_new();
#line 2491 "src/mir.tr"
        __auto_type _t2777 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t2777.tag == MirStmt_MDeclare) {
            __auto_type val = _t2777.data.MDeclare.value;
            collect_uses(val, tmp);
        } else if (_t2777.tag == MirStmt_MAssign) {
            __auto_type val = _t2777.data.MAssign.value;
            collect_uses(val, tmp);
        } else if (_t2777.tag == MirStmt_MEval) {
            __auto_type val = _t2777.data.MEval.value;
            collect_uses(val, tmp);
        } else if (1) {
            __auto_type _ = _t2777;
            /* pass */
        }
#line 2496 "src/mir.tr"
        if (set_contains(tmp, name)) {
#line 2496 "src/mir.tr"
            last = si;
        }
#line 2497 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(tmp);
    }
#line 2498 "src/mir.tr"
    List_TrStr* tt = (void*)List_TrStr_new();
#line 2499 "src/mir.tr"
    __auto_type _t2779 = _TR_PTR_DEREF(blk->term);
    if (_t2779.tag == MirTerm_TBranch) {
        __auto_type cond = _t2779.data.TBranch.cond;
        collect_uses(cond, tt);
    } else if (_t2779.tag == MirTerm_TReturn) {
        __auto_type val = _t2779.data.TReturn.value;
        collect_uses(val, tt);
    } else if (_t2779.tag == MirTerm_TRaise) {
        __auto_type val = _t2779.data.TRaise.value;
        collect_uses(val, tt);
    } else if (_t2779.tag == MirTerm_TUnwindBranch) {
        __auto_type expr = _t2779.data.TUnwindBranch.expr;
        collect_uses(expr, tt);
    } else if (1) {
        __auto_type _ = _t2779;
        /* pass */
    }
#line 2505 "src/mir.tr"
    if (set_contains(tt, name)) {
#line 2505 "src/mir.tr"
        last = blk->stmts->len;
    }
#line 2506 "src/mir.tr"
    long long _trret227 = last;
    List_TrStr_free(tt);
    return _trret227;
}

__attribute__((hot)) List_bool* compute_borrow_outlives(MirFunction* mf, List_ptr* live_out) {
#line 2509 "src/mir.tr"
    List_bool* out = (void*)List_bool_new();
#line 2510 "src/mir.tr"
    long long i = 0LL;
#line 2511 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 2512 "src/mir.tr"
        BorrowEdge* edge = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 2513 "src/mir.tr"
        bool proven = true;
#line 2515 "src/mir.tr"
        long long bi = 0LL;
#line 2516 "src/mir.tr"
        while ((bi < mf->blocks->len)) {
#line 2517 "src/mir.tr"
            LiveSet* lo = ((LiveSet*)List_ptr_get(live_out, bi));
#line 2518 "src/mir.tr"
            if ((({ TrStr _apt_t2780 = _tr_str_retain(edge->borrower); __auto_type _wr = (LiveSet_has(lo, _apt_t2780)); _tr_str_release(_apt_t2780); _wr; }) && ({ TrStr _apt_t2781 = _tr_str_retain(edge->source); __auto_type _wr = ((!LiveSet_has(lo, _apt_t2781))); _tr_str_release(_apt_t2781); _wr; }))) {
#line 2519 "src/mir.tr"
                proven = false;
            }
#line 2520 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 2526 "src/mir.tr"
        long long db = edge->decl_block;
#line 2527 "src/mir.tr"
        if (((db >= 0LL) && (db < mf->blocks->len))) {
#line 2528 "src/mir.tr"
            if (({ __auto_type _ord_t2782 = (((LiveSet*)List_ptr_get(live_out, db))); __auto_type _ord_t2783 = (edge->source); __auto_type _wr = ((!LiveSet_has(_ord_t2782, _ord_t2783))); _wr; })) {
#line 2529 "src/mir.tr"
                MirBlock* dblk = ((MirBlock*)List_ptr_get(mf->blocks, db));
#line 2530 "src/mir.tr"
                long long src_last = ({ TrStr _apt_t2784 = _tr_str_retain(edge->source); __auto_type _wr = (last_use_in_block(dblk, _apt_t2784)); _tr_str_release(_apt_t2784); _wr; });
#line 2531 "src/mir.tr"
                long long bor_last = ({ TrStr _apt_t2785 = _tr_str_retain(edge->borrower); __auto_type _wr = (last_use_in_block(dblk, _apt_t2785)); _tr_str_release(_apt_t2785); _wr; });
#line 2532 "src/mir.tr"
                if (({ __auto_type _ord_t2786 = (((LiveSet*)List_ptr_get(live_out, db))); __auto_type _ord_t2787 = (edge->borrower); __auto_type _wr = (LiveSet_has(_ord_t2786, _ord_t2787)); _wr; })) {
#line 2533 "src/mir.tr"
                    bor_last = (dblk->stmts->len + 1LL);
                }
#line 2534 "src/mir.tr"
                if ((bor_last > src_last)) {
#line 2535 "src/mir.tr"
                    proven = false;
                }
            }
        }
#line 2536 "src/mir.tr"
        List_bool_append(out, proven);
#line 2537 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2538 "src/mir.tr"
    return out;
}

__attribute__((hot)) List_TrStr* mir_proven_borrows(HirFunction* hf) {
#line 2541 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 2542 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 2543 "src/mir.tr"
    if ((!mf->complete)) {
#line 2543 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 2544 "src/mir.tr"
    if ((mf->borrows->len == 0LL)) {
#line 2544 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 2545 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 2546 "src/mir.tr"
    List_bool* outl = compute_borrow_outlives(mf, live);
#line 2547 "src/mir.tr"
    long long i = 0LL;
#line 2548 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 2549 "src/mir.tr"
        BorrowEdge* edge = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 2553 "src/mir.tr"
        bool proven = List_bool_get(outl, i);
#line 2554 "src/mir.tr"
        if (edge->check_only) {
#line 2554 "src/mir.tr"
            proven = false;
        }
#line 2560 "src/mir.tr"
        if ((proven && edge->via_collection)) {
#line 2561 "src/mir.tr"
            long long bn = 0LL;
#line 2562 "src/mir.tr"
            while ((bn < mf->blocks->len)) {
#line 2563 "src/mir.tr"
                MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 2564 "src/mir.tr"
                LiveSet* lo = ((LiveSet*)List_ptr_get(live, bn));
#line 2565 "src/mir.tr"
                long long si = 0LL;
#line 2566 "src/mir.tr"
                while ((si < blk->stmts->len)) {
#line 2567 "src/mir.tr"
                    bool is_creation = false;
#line 2568 "src/mir.tr"
                    __auto_type _t2791 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
                    if (_t2791.tag == MirStmt_MDeclare) {
                        __auto_type dn = _t2791.data.MDeclare.place;
#line 2570 "src/mir.tr"
                        if (_tr_str_eqv((dn), (edge->borrower))) {
#line 2570 "src/mir.tr"
                            is_creation = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t2791;
                        /* pass */
                    }
#line 2572 "src/mir.tr"
                    if ((!is_creation)) {
#line 2573 "src/mir.tr"
                        List_TrStr* uses = (void*)List_TrStr_new();
#line 2574 "src/mir.tr"
                        __auto_type _t2793 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
                        if (_t2793.tag == MirStmt_MDeclare) {
                            __auto_type val = _t2793.data.MDeclare.value;
                            collect_uses(val, uses);
                        } else if (_t2793.tag == MirStmt_MAssign) {
                            __auto_type ap = _t2793.data.MAssign.place;
__auto_type val = _t2793.data.MAssign.value;
#line 2577 "src/mir.tr"
                            collect_uses(val, uses);
#line 2578 "src/mir.tr"
                            if (_tr_str_eqv((ap), (edge->source))) {
#line 2578 "src/mir.tr"
                                ({ TrStr _apt_t2794 = _tr_str_retain(edge->source); set_add(uses, _apt_t2794); _tr_str_release(_apt_t2794); });
                            }
                        } else if (_t2793.tag == MirStmt_MEval) {
                            __auto_type val = _t2793.data.MEval.value;
                            collect_uses(val, uses);
                        } else if (1) {
                            __auto_type _ = _t2793;
                            /* pass */
                        }
#line 2581 "src/mir.tr"
                        if (({ __auto_type _ord_t2796 = (mf->pwrites); TrStr _apt_t2795 = _tr_str_retain(edge->source); TrStr _apt_t2797 = _tr_str_retain(edge->path); __auto_type _wr = (_pwrite_hits(_ord_t2796, bn, si, _apt_t2795, _apt_t2797)); _tr_str_release(_apt_t2795); _tr_str_release(_apt_t2797); _wr; })) {
#line 2581 "src/mir.tr"
                            ({ TrStr _apt_t2798 = _tr_str_retain(edge->source); set_add(uses, _apt_t2798); _tr_str_release(_apt_t2798); });
                        }
#line 2582 "src/mir.tr"
                        if ((({ TrStr _apt_t2799 = _tr_str_retain(edge->source); __auto_type _wr = (set_contains(uses, _apt_t2799)); _tr_str_release(_apt_t2799); _wr; }) && ({ TrStr _apt_t2800 = _tr_str_retain(edge->borrower); __auto_type _wr = (borrower_live_after(blk, si, _apt_t2800, lo)); _tr_str_release(_apt_t2800); _wr; }))) {
#line 2583 "src/mir.tr"
                            proven = false;
                        }
                        List_TrStr_free(uses);
                    }
#line 2584 "src/mir.tr"
                    si = (si + 1LL);
                }
#line 2585 "src/mir.tr"
                bn = (bn + 1LL);
            }
        }
#line 2586 "src/mir.tr"
        if (proven) {
#line 2587 "src/mir.tr"
            ({ TrStr _apt_t2801 = _tr_str_retain(edge->borrower); List_TrStr_append(out, _apt_t2801); _tr_str_release(_apt_t2801); });
        }
#line 2588 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2589 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_ptr_free_obj(live, _trdrop_LiveSet);
    List_bool_free(outl);
    return out;
}

__attribute__((hot)) bool _pwrite_hits(List_ptr* pws, long long blk, long long idx, TrStr root, TrStr bpath) {
#line 2592 "src/mir.tr"
    long long i = 0LL;
#line 2593 "src/mir.tr"
    while ((i < pws->len)) {
#line 2594 "src/mir.tr"
        PWrite* w = ((PWrite*)List_ptr_get(pws, i));
#line 2595 "src/mir.tr"
        if (((((w->block == blk) && (w->idx == idx)) && _tr_str_eqv((w->root), (root))) && ({ TrStr _apt_t2802 = _tr_str_retain(w->path); __auto_type _wr = (_pl_overlap(_apt_t2802, bpath)); _tr_str_release(_apt_t2802); _wr; }))) {
#line 2595 "src/mir.tr"
            return true;
        }
#line 2596 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2597 "src/mir.tr"
    return false;
}

__attribute__((hot)) List_bool* _reach_from(MirFunction* mf, long long start) {
#line 2602 "src/mir.tr"
    List_bool* seen = (void*)List_bool_new();
#line 2603 "src/mir.tr"
    long long k = 0LL;
#line 2604 "src/mir.tr"
    while ((k < mf->blocks->len)) {
#line 2605 "src/mir.tr"
        List_bool_append(seen, false);
#line 2606 "src/mir.tr"
        k = (k + 1LL);
    }
#line 2607 "src/mir.tr"
    List_i64* work = (void*)List_i64_new();
#line 2608 "src/mir.tr"
    List_i64_append(work, start);
#line 2609 "src/mir.tr"
    bool first = true;
#line 2610 "src/mir.tr"
    while ((work->len > 0LL)) {
#line 2611 "src/mir.tr"
        long long cur = List_i64_get(work, (work->len - 1LL));
#line 2612 "src/mir.tr"
        List_i64_pop(work);
#line 2613 "src/mir.tr"
        List_i64* succ = (void*)List_i64_new();
#line 2614 "src/mir.tr"
        __auto_type _t2805 = _TR_PTR_DEREF(((MirBlock*)List_ptr_get(mf->blocks, cur))->term);
        if (_t2805.tag == MirTerm_TGoto) {
            __auto_type t = _t2805.data.TGoto.target;
            List_i64_append(succ, t);
        } else if (_t2805.tag == MirTerm_TBranch) {
            __auto_type t2 = _t2805.data.TBranch.t;
__auto_type e2 = _t2805.data.TBranch.e;
#line 2617 "src/mir.tr"
            List_i64_append(succ, t2);
#line 2618 "src/mir.tr"
            List_i64_append(succ, e2);
        } else if (_t2805.tag == MirTerm_TUnwindBranch) {
            __auto_type ok_b = _t2805.data.TUnwindBranch.ok_bb;
__auto_type err_b = _t2805.data.TUnwindBranch.err_bb;
#line 2620 "src/mir.tr"
            List_i64_append(succ, ok_b);
#line 2621 "src/mir.tr"
            List_i64_append(succ, err_b);
        } else if (1) {
            __auto_type _ = _t2805;
            /* pass */
        }
#line 2623 "src/mir.tr"
        long long si = 0LL;
#line 2624 "src/mir.tr"
        while ((si < succ->len)) {
#line 2625 "src/mir.tr"
            long long nx = List_i64_get(succ, si);
#line 2626 "src/mir.tr"
            if ((((nx >= 0LL) && (nx < seen->len)) && (!List_bool_get(seen, nx)))) {
#line 2627 "src/mir.tr"
                List_bool_set(seen, nx, true);
#line 2628 "src/mir.tr"
                List_i64_append(work, nx);
            }
#line 2629 "src/mir.tr"
            si = (si + 1LL);
        }
        List_i64_free(succ);
    }
#line 2630 "src/mir.tr"
    List_i64_free(work);
    return seen;
}

__attribute__((hot)) long long _decl_index(MirBlock* blk, TrStr name) {
#line 2634 "src/mir.tr"
    long long i = 0LL;
#line 2635 "src/mir.tr"
    while ((i < blk->stmts->len)) {
#line 2636 "src/mir.tr"
        __auto_type _t2806 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, i)));
        if (_t2806.tag == MirStmt_MDeclare) {
            __auto_type dn = _t2806.data.MDeclare.place;
#line 2638 "src/mir.tr"
            if (_tr_str_eqv((dn), (name))) {
#line 2638 "src/mir.tr"
                long long _trret228 = i;
                return _trret228;
            }
        } else if (1) {
            __auto_type _ = _t2806;
            /* pass */
        }
#line 2640 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2641 "src/mir.tr"
    return (-1LL);
}

__attribute__((hot)) bool borrower_live_after(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo) {
#line 2648 "src/mir.tr"
    long long si = (after_idx + 1LL);
#line 2649 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 2650 "src/mir.tr"
        List_TrStr* uses = (void*)List_TrStr_new();
#line 2651 "src/mir.tr"
        __auto_type _t2808 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t2808.tag == MirStmt_MDeclare) {
            __auto_type val = _t2808.data.MDeclare.value;
            collect_uses(val, uses);
        } else if (_t2808.tag == MirStmt_MAssign) {
            __auto_type val = _t2808.data.MAssign.value;
            collect_uses(val, uses);
        } else if (_t2808.tag == MirStmt_MEval) {
            __auto_type val = _t2808.data.MEval.value;
            collect_uses(val, uses);
        } else if (1) {
            __auto_type _ = _t2808;
            /* pass */
        }
#line 2656 "src/mir.tr"
        if (set_contains(uses, name)) {
#line 2656 "src/mir.tr"
            List_TrStr_free(uses);
            return true;
        }
#line 2657 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(uses);
    }
#line 2658 "src/mir.tr"
    List_TrStr* tu = (void*)List_TrStr_new();
#line 2659 "src/mir.tr"
    __auto_type _t2810 = _TR_PTR_DEREF(blk->term);
    if (_t2810.tag == MirTerm_TBranch) {
        __auto_type cond = _t2810.data.TBranch.cond;
        collect_uses(cond, tu);
    } else if (_t2810.tag == MirTerm_TReturn) {
        __auto_type val = _t2810.data.TReturn.value;
        collect_uses(val, tu);
    } else if (_t2810.tag == MirTerm_TRaise) {
        __auto_type val = _t2810.data.TRaise.value;
        collect_uses(val, tu);
    } else if (_t2810.tag == MirTerm_TUnwindBranch) {
        __auto_type expr = _t2810.data.TUnwindBranch.expr;
        collect_uses(expr, tu);
    } else if (1) {
        __auto_type _ = _t2810;
        /* pass */
    }
#line 2665 "src/mir.tr"
    if (set_contains(tu, name)) {
#line 2665 "src/mir.tr"
        List_TrStr_free(tu);
        return true;
    }
#line 2666 "src/mir.tr"
    bool _trret229 = LiveSet_has(lo, name);
    List_TrStr_free(tu);
    return _trret229;
}

__attribute__((hot)) bool borrower_live_after_k(MirBlock* blk, long long after_idx, TrStr name, LiveSet* lo) {
#line 2672 "src/mir.tr"
    long long si = (after_idx + 1LL);
#line 2673 "src/mir.tr"
    while ((si < blk->stmts->len)) {
#line 2674 "src/mir.tr"
        List_TrStr* uses = (void*)List_TrStr_new();
#line 2675 "src/mir.tr"
        TrStr defd = _tr_str_lit_len("", 0LL);
#line 2676 "src/mir.tr"
        __auto_type _t2812 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
        if (_t2812.tag == MirStmt_MDeclare) {
            __auto_type dp = _t2812.data.MDeclare.place;
__auto_type val = _t2812.data.MDeclare.value;
#line 2678 "src/mir.tr"
            collect_uses(val, uses);
#line 2679 "src/mir.tr"
            TrStr _strtmp_t2813 = _tr_str_retain(dp);
            _tr_str_release(defd);
            defd = _strtmp_t2813;
        } else if (_t2812.tag == MirStmt_MAssign) {
            __auto_type ap = _t2812.data.MAssign.place;
__auto_type val = _t2812.data.MAssign.value;
#line 2681 "src/mir.tr"
            collect_uses(val, uses);
#line 2682 "src/mir.tr"
            TrStr _strtmp_t2814 = _tr_str_retain(ap);
            _tr_str_release(defd);
            defd = _strtmp_t2814;
        } else if (_t2812.tag == MirStmt_MEval) {
            __auto_type val = _t2812.data.MEval.value;
            collect_uses(val, uses);
        } else if (1) {
            __auto_type _ = _t2812;
            /* pass */
        }
#line 2685 "src/mir.tr"
        if (set_contains(uses, name)) {
#line 2685 "src/mir.tr"
            List_TrStr_free(uses);
            _tr_str_release(defd);
            return true;
        }
#line 2686 "src/mir.tr"
        if (_tr_str_eqv((defd), (name))) {
#line 2686 "src/mir.tr"
            List_TrStr_free(uses);
            _tr_str_release(defd);
            return false;
        }
#line 2687 "src/mir.tr"
        si = (si + 1LL);
        List_TrStr_free(uses);
        _tr_str_release(defd);
    }
#line 2688 "src/mir.tr"
    return borrower_live_after(blk, blk->stmts->len, name, lo);
}

__attribute__((hot)) bool _borrow_live_at_creation(MirFunction* mf, List_ptr* live, BorrowEdge* a, BorrowEdge* c) {
#line 2693 "src/mir.tr"
    if (((((a->decl_block < 0LL) || (a->decl_block >= mf->blocks->len)) || (c->decl_block < 0LL)) || (c->decl_block >= mf->blocks->len))) {
#line 2693 "src/mir.tr"
        return false;
    }
#line 2694 "src/mir.tr"
    List_bool* reach = _reach_from(mf, a->decl_block);
#line 2695 "src/mir.tr"
    if ((!List_bool_get(reach, c->decl_block))) {
#line 2695 "src/mir.tr"
        List_bool_free(reach);
        return false;
    }
#line 2696 "src/mir.tr"
    MirBlock* cblk = ((MirBlock*)List_ptr_get(mf->blocks, c->decl_block));
#line 2697 "src/mir.tr"
    long long cidx = c->decl_idx;
#line 2698 "src/mir.tr"
    if ((cidx < 0LL)) {
#line 2698 "src/mir.tr"
        cidx = ({ TrStr _apt_t2816 = _tr_str_retain(c->borrower); __auto_type _wr = (_decl_index(cblk, _apt_t2816)); _tr_str_release(_apt_t2816); _wr; });
    }
#line 2699 "src/mir.tr"
    if ((cidx < 0LL)) {
#line 2699 "src/mir.tr"
        List_bool_free(reach);
        return false;
    }
#line 2700 "src/mir.tr"
    bool _trret230 = ({ TrStr _apt_t2817 = _tr_str_retain(a->borrower); __auto_type _wr = (borrower_live_after(cblk, (cidx - 1LL), _apt_t2817, ((LiveSet*)List_ptr_get(live, c->decl_block)))); _tr_str_release(_apt_t2817); _wr; });
    List_bool_free(reach);
    return _trret230;
}

__attribute__((hot)) TrStr mir_unchecked_kind(HirFunction* hf) {
#line 2709 "src/mir.tr"
    MirFunction* _trrf231 = lower_function(hf);
    TrStr _trret232 = _tr_str_retain(_trrf231->unchecked);
    _tr_obj_release(_trrf231, _trdrop_MirFunction);
    return _trret232;
}

__attribute__((hot)) void _add_ref_store_edges(MirFunction* mf, TrMap* mm) {
#line 2714 "src/mir.tr"
    long long bn = 0LL;
#line 2715 "src/mir.tr"
    while ((bn < mf->blocks->len)) {
#line 2716 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 2717 "src/mir.tr"
        long long si = 0LL;
#line 2718 "src/mir.tr"
        while ((si < blk->stmts->len)) {
#line 2719 "src/mir.tr"
            __auto_type _t2818 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
            if (_t2818.tag == MirStmt_MEval) {
                __auto_type v = _t2818.data.MEval.value;
#line 2721 "src/mir.tr"
                if ((((unsigned long long)(intptr_t)(v)) != ((unsigned long long)(0LL)))) {
#line 2722 "src/mir.tr"
                    __auto_type _t2819 = _TR_PTR_DEREF(v);
                    if (_t2819.tag == HirExpr_EMethodCall) {
                        __auto_type o = _t2819.data.EMethodCall.obj;
__auto_type m = _t2819.data.EMethodCall.method;
__auto_type args = _t2819.data.EMethodCall.args;
#line 2724 "src/mir.tr"
                        if ((((unsigned long long)(intptr_t)(o)) != ((unsigned long long)(0LL)))) {
#line 2725 "src/mir.tr"
                            __auto_type _t2820 = _TR_PTR_DEREF(o);
                            if (_t2820.tag == HirExpr_EIdent) {
                                __auto_type on = _t2820.data.EIdent.name;
__auto_type oty = _t2820.data.EIdent.ty;
#line 2727 "src/mir.tr"
                                long long k = 0LL;
#line 2728 "src/mir.tr"
                                while ((k < args->len)) {
#line 2729 "src/mir.tr"
                                    if (({ __auto_type _ord_t2821 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("@rs:", 4LL)), (oty->name))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(".", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (m)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(":", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _dkt_t2822 = (({ TrStr _tr_cl = (_ord_t2821); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(k)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); __auto_type _wr = (_tr_dict_containsv(mm, _dkt_t2822)); _tr_str_release(_dkt_t2822); _wr; })) {
#line 2730 "src/mir.tr"
                                        __auto_type _t2823 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, k)));
                                        if (_t2823.tag == HirExpr_EIdent) {
                                            __auto_type an = _t2823.data.EIdent.name;
#line 2732 "src/mir.tr"
                                            if ((!_tr_str_eqv((an), (on)))) {
#line 2733 "src/mir.tr"
                                                BorrowEdge* re = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 2734 "src/mir.tr"
                                                TrStr _sfo_t2824 = re->borrower;
                                                re->borrower = _tr_str_retain(on);
                                                _tr_str_release(_sfo_t2824);
#line 2735 "src/mir.tr"
                                                TrStr _sfo_t2825 = re->source;
                                                re->source = _tr_str_retain(an);
                                                _tr_str_release(_sfo_t2825);
#line 2736 "src/mir.tr"
                                                re->decl_block = bn;
#line 2737 "src/mir.tr"
                                                re->decl_idx = si;
#line 2738 "src/mir.tr"
                                                re->is_exclusive = false;
#line 2739 "src/mir.tr"
                                                TrStr _sfo_t2826 = re->path;
                                                re->path = _tr_str_lit_len("", 0LL);
                                                _tr_str_release(_sfo_t2826);
#line 2740 "src/mir.tr"
                                                TrStr _sfo_t2827 = re->chk_path;
                                                re->chk_path = _tr_str_lit_len("", 0LL);
                                                _tr_str_release(_sfo_t2827);
#line 2741 "src/mir.tr"
                                                re->check_only = true;
#line 2742 "src/mir.tr"
                                                re->via_collection = false;
#line 2743 "src/mir.tr"
                                                List_ptr_append(mf->borrows, _tr_obj_retain(re));
                                                _tr_obj_release(re, _trdrop_BorrowEdge);
                                            }
                                        } else if (1) {
                                            __auto_type _ = _t2823;
                                            /* pass */
                                        }
                                    }
#line 2745 "src/mir.tr"
                                    k = (k + 1LL);
                                }
                            } else if (1) {
                                __auto_type _ = _t2820;
                                /* pass */
                            }
                        }
                    } else if (1) {
                        __auto_type _ = _t2819;
                        /* pass */
                    }
                }
            } else if (1) {
                __auto_type _ = _t2818;
                /* pass */
            }
#line 2749 "src/mir.tr"
            si = (si + 1LL);
        }
#line 2750 "src/mir.tr"
        bn = (bn + 1LL);
    }
}

__attribute__((hot)) void _add_reborrow_edges(MirFunction* mf) {
#line 2756 "src/mir.tr"
    long long cap = ((mf->borrows->len * 4LL) + 8LL);
#line 2757 "src/mir.tr"
    long long i = 0LL;
#line 2758 "src/mir.tr"
    while (((i < mf->borrows->len) && (mf->borrows->len < cap))) {
#line 2759 "src/mir.tr"
        BorrowEdge* outer = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 2760 "src/mir.tr"
        if ((_tr_str_eqv((outer->path), (_tr_str_lit_len("", 0LL))) && (!outer->via_collection))) {
#line 2761 "src/mir.tr"
            long long n = mf->borrows->len;
#line 2762 "src/mir.tr"
            long long j = 0LL;
#line 2763 "src/mir.tr"
            while ((j < n)) {
#line 2764 "src/mir.tr"
                BorrowEdge* inner = ((BorrowEdge*)List_ptr_get(mf->borrows, j));
#line 2765 "src/mir.tr"
                if (((_tr_str_eqv((inner->borrower), (outer->source)) && (!_tr_str_eqv((inner->source), (outer->borrower)))) && (!_tr_str_eqv((inner->source), (outer->source))))) {
#line 2766 "src/mir.tr"
                    bool dup = false;
#line 2767 "src/mir.tr"
                    long long d = 0LL;
#line 2768 "src/mir.tr"
                    while ((d < mf->borrows->len)) {
#line 2769 "src/mir.tr"
                        BorrowEdge* ex = ((BorrowEdge*)List_ptr_get(mf->borrows, d));
#line 2770 "src/mir.tr"
                        if ((((_tr_str_eqv((ex->borrower), (outer->borrower)) && _tr_str_eqv((ex->source), (inner->source))) && _tr_str_eqv((ex->path), (inner->path))) && _tr_str_eqv((ex->chk_path), (inner->chk_path)))) {
#line 2770 "src/mir.tr"
                            dup = true;
                        }
#line 2771 "src/mir.tr"
                        d = (d + 1LL);
                    }
#line 2772 "src/mir.tr"
                    if (((!dup) && (mf->borrows->len < cap))) {
#line 2773 "src/mir.tr"
                        BorrowEdge* re = ((BorrowEdge*)_tr_obj_alloc(sizeof(BorrowEdge)));
#line 2774 "src/mir.tr"
                        TrStr _sfo_t2828 = re->borrower;
                        re->borrower = _tr_str_retain(outer->borrower);
                        _tr_str_release(_sfo_t2828);
#line 2775 "src/mir.tr"
                        TrStr _sfo_t2829 = re->source;
                        re->source = _tr_str_retain(inner->source);
                        _tr_str_release(_sfo_t2829);
#line 2776 "src/mir.tr"
                        re->decl_block = outer->decl_block;
#line 2777 "src/mir.tr"
                        re->decl_idx = outer->decl_idx;
#line 2778 "src/mir.tr"
                        re->is_exclusive = outer->is_exclusive;
#line 2779 "src/mir.tr"
                        TrStr _sfo_t2830 = re->path;
                        re->path = _tr_str_retain(inner->path);
                        _tr_str_release(_sfo_t2830);
#line 2780 "src/mir.tr"
                        TrStr _sfo_t2831 = re->chk_path;
                        re->chk_path = _tr_str_retain(inner->chk_path);
                        _tr_str_release(_sfo_t2831);
#line 2781 "src/mir.tr"
                        re->check_only = true;
#line 2782 "src/mir.tr"
                        re->via_collection = inner->via_collection;
#line 2783 "src/mir.tr"
                        List_ptr_append(mf->borrows, _tr_obj_retain(re));
                        _tr_obj_release(re, _trdrop_BorrowEdge);
                    }
                }
#line 2784 "src/mir.tr"
                j = (j + 1LL);
            }
        }
#line 2785 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) List_TrStr* mir_borrow_conflicts(HirFunction* hf, TrMap* mutating_methods) {
#line 2788 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 2789 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 2792 "src/mir.tr"
    if ((!_tr_str_eqv((mf->unchecked), (_tr_str_lit_len("", 0LL))))) {
#line 2792 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 2793 "src/mir.tr"
    _add_ref_store_edges(mf, mutating_methods);
#line 2794 "src/mir.tr"
    if ((mf->borrows->len == 0LL)) {
#line 2794 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        return out;
    }
#line 2795 "src/mir.tr"
    _add_reborrow_edges(mf);
#line 2796 "src/mir.tr"
    List_ptr* live = compute_liveness(mf);
#line 2803 "src/mir.tr"
    long long k = 0LL;
#line 2804 "src/mir.tr"
    while ((k < mf->borrows->len)) {
#line 2805 "src/mir.tr"
        BorrowEdge* be = ((BorrowEdge*)List_ptr_get(mf->borrows, k));
#line 2807 "src/mir.tr"
        List_bool* be_reach = (void*)List_bool_new();
#line 2808 "src/mir.tr"
        long long be_didx = (-1LL);
#line 2809 "src/mir.tr"
        if (((be->decl_block >= 0LL) && (be->decl_block < mf->blocks->len))) {
#line 2810 "src/mir.tr"
            { void* _cln_t2836 = (void*)(_reach_from(mf, be->decl_block)); void* _clo_t2836 = (void*)(be_reach); be_reach = (List_bool*)_cln_t2836; _tr_drop_val(_clo_t2836, ({ static const _TrDropDesc _tdd_t2835 = {_TR_DK_LIST_FLAT, 0, 0}; &_tdd_t2835; })); }
#line 2811 "src/mir.tr"
            be_didx = be->decl_idx;
#line 2812 "src/mir.tr"
            if ((be_didx < 0LL)) {
#line 2812 "src/mir.tr"
                be_didx = ({ __auto_type _ord_t2838 = (((MirBlock*)List_ptr_get(mf->blocks, be->decl_block))); TrStr _apt_t2837 = _tr_str_retain(be->borrower); __auto_type _wr = (_decl_index(_ord_t2838, _apt_t2837)); _tr_str_release(_apt_t2837); _wr; });
            }
        }
#line 2813 "src/mir.tr"
        long long bn = 0LL;
#line 2814 "src/mir.tr"
        while ((bn < mf->blocks->len)) {
#line 2815 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 2816 "src/mir.tr"
            LiveSet* lo = ((LiveSet*)List_ptr_get(live, bn));
#line 2817 "src/mir.tr"
            long long si = 0LL;
#line 2818 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 2819 "src/mir.tr"
                MirStmt* stmt = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 2820 "src/mir.tr"
                bool after_creation = true;
#line 2821 "src/mir.tr"
                if (((be_reach->len > 0LL) && (be_didx >= 0LL))) {
#line 2822 "src/mir.tr"
                    after_creation = List_bool_get(be_reach, bn);
#line 2823 "src/mir.tr"
                    if (((bn == be->decl_block) && (si > be_didx))) {
#line 2823 "src/mir.tr"
                        after_creation = true;
                    }
                }
#line 2824 "src/mir.tr"
                if ((!after_creation)) {
#line 2825 "src/mir.tr"
                    si = (si + 1LL);
#line 2826 "src/mir.tr"
                    continue;
                }
#line 2827 "src/mir.tr"
                TrStr invalid_desc = _tr_str_lit_len("", 0LL);
#line 2828 "src/mir.tr"
                HirExpr* sval = ((HirExpr*)(intptr_t)(0LL));
#line 2829 "src/mir.tr"
                __auto_type _t2839 = _TR_PTR_DEREF(stmt);
                if (_t2839.tag == MirStmt_MAssign) {
                    __auto_type wp = _t2839.data.MAssign.place;
__auto_type wv = _t2839.data.MAssign.value;
#line 2831 "src/mir.tr"
                    sval = wv;
#line 2832 "src/mir.tr"
                    if (_tr_str_eqv((wp), (be->source))) {
#line 2832 "src/mir.tr"
                        TrStr _strtmp_t2840 = _tr_str_lit_len("assign to", 9LL);
                        _tr_str_release(invalid_desc);
                        invalid_desc = _strtmp_t2840;
                    }
                } else if (_t2839.tag == MirStmt_MDeclare) {
                    __auto_type dv = _t2839.data.MDeclare.value;
                    sval = dv;
                } else if (_t2839.tag == MirStmt_MEval) {
                    __auto_type ev = _t2839.data.MEval.value;
                    sval = ev;
                } else if (1) {
                    __auto_type _ = _t2839;
                    /* pass */
                }
#line 2836 "src/mir.tr"
                if ((_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))) && ({ TrStr _apt_t2841 = _tr_str_retain(be->source); TrStr _apt_t2842 = _tr_str_retain(be->path); __auto_type _wr = (_is_mutating_call_on(sval, _apt_t2841, mutating_methods, _apt_t2842)); _tr_str_release(_apt_t2841); _tr_str_release(_apt_t2842); _wr; }))) {
#line 2837 "src/mir.tr"
                    TrStr _strtmp_t2843 = _tr_str_lit_len("call a mutating method on", 25LL);
                    _tr_str_release(invalid_desc);
                    invalid_desc = _strtmp_t2843;
                }
#line 2838 "src/mir.tr"
                TrStr be_cp = _tr_str_retain(be->path);
#line 2839 "src/mir.tr"
                if ((!_tr_str_eqv((be->chk_path), (_tr_str_lit_len("", 0LL))))) {
#line 2839 "src/mir.tr"
                    TrStr _strtmp_t2844 = _tr_str_retain(be->chk_path);
                    _tr_str_release(be_cp);
                    be_cp = _strtmp_t2844;
                }
#line 2840 "src/mir.tr"
                if ((_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))) && ({ __auto_type _ord_t2846 = (mf->pwrites); TrStr _apt_t2845 = _tr_str_retain(be->source); __auto_type _wr = (_pwrite_hits(_ord_t2846, bn, si, _apt_t2845, be_cp)); _tr_str_release(_apt_t2845); _wr; }))) {
#line 2841 "src/mir.tr"
                    TrStr _strtmp_t2847 = _tr_str_lit_len("assign to a part of", 19LL);
                    _tr_str_release(invalid_desc);
                    invalid_desc = _strtmp_t2847;
                }
#line 2842 "src/mir.tr"
                if ((!_tr_str_eqv((invalid_desc), (_tr_str_lit_len("", 0LL))))) {
#line 2843 "src/mir.tr"
                    if (({ TrStr _apt_t2848 = _tr_str_retain(be->borrower); __auto_type _wr = (borrower_live_after_k(blk, si, _apt_t2848, lo)); _tr_str_release(_apt_t2848); _wr; })) {
#line 2844 "src/mir.tr"
                        ({ TrStr _at_t2849 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot ", 7LL)), (invalid_desc))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" '", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (be->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while it is borrowed by '", 27LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (be->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' — the borrow is still live", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2849); _tr_str_release(_at_t2849); });
                    }
                } else if (be->is_exclusive) {
#line 2848 "src/mir.tr"
                    bool is_creation = false;
#line 2849 "src/mir.tr"
                    __auto_type _t2850 = _TR_PTR_DEREF(stmt);
                    if (_t2850.tag == MirStmt_MDeclare) {
                        __auto_type dn = _t2850.data.MDeclare.place;
#line 2851 "src/mir.tr"
                        if (_tr_str_eqv((dn), (be->borrower))) {
#line 2851 "src/mir.tr"
                            is_creation = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t2850;
                        /* pass */
                    }
#line 2853 "src/mir.tr"
                    if ((!is_creation)) {
#line 2854 "src/mir.tr"
                        List_TrStr* uses = (void*)List_TrStr_new();
#line 2855 "src/mir.tr"
                        __auto_type _t2852 = _TR_PTR_DEREF(stmt);
                        if (_t2852.tag == MirStmt_MDeclare) {
                            __auto_type val = _t2852.data.MDeclare.value;
                            collect_uses(val, uses);
                        } else if (_t2852.tag == MirStmt_MAssign) {
                            __auto_type val = _t2852.data.MAssign.value;
                            collect_uses(val, uses);
                        } else if (_t2852.tag == MirStmt_MEval) {
                            __auto_type val = _t2852.data.MEval.value;
                            collect_uses(val, uses);
                        } else if (1) {
                            __auto_type _ = _t2852;
                            /* pass */
                        }
#line 2860 "src/mir.tr"
                        if ((({ TrStr _apt_t2853 = _tr_str_retain(be->source); __auto_type _wr = (set_contains(uses, _apt_t2853)); _tr_str_release(_apt_t2853); _wr; }) && ({ TrStr _apt_t2854 = _tr_str_retain(be->borrower); __auto_type _wr = (borrower_live_after_k(blk, si, _apt_t2854, lo)); _tr_str_release(_apt_t2854); _wr; }))) {
#line 2861 "src/mir.tr"
                            ({ TrStr _at_t2855 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot use '", 12LL)), (be->source))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' while it is exclusively (mut) borrowed by '", 45LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (be->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2855); _tr_str_release(_at_t2855); });
                        }
                        List_TrStr_free(uses);
                    }
                }
#line 2862 "src/mir.tr"
                si = (si + 1LL);
                _tr_str_release(invalid_desc);
                _tr_str_release(be_cp);
            }
#line 2863 "src/mir.tr"
            bn = (bn + 1LL);
        }
#line 2864 "src/mir.tr"
        k = (k + 1LL);
        List_bool_free(be_reach);
    }
#line 2865 "src/mir.tr"
    if ((mf->borrows->len < 2LL)) {
#line 2865 "src/mir.tr"
        _tr_obj_release(mf, _trdrop_MirFunction);
        List_ptr_free_obj(live, _trdrop_LiveSet);
        return out;
    }
#line 2866 "src/mir.tr"
    long long i = 0LL;
#line 2867 "src/mir.tr"
    while ((i < mf->borrows->len)) {
#line 2868 "src/mir.tr"
        BorrowEdge* bi = ((BorrowEdge*)List_ptr_get(mf->borrows, i));
#line 2869 "src/mir.tr"
        if (((bi->decl_block >= 0LL) && (bi->decl_block < mf->blocks->len))) {
#line 2870 "src/mir.tr"
            long long j = (i + 1LL);
#line 2871 "src/mir.tr"
            while ((j < mf->borrows->len)) {
#line 2872 "src/mir.tr"
                BorrowEdge* bj = ((BorrowEdge*)List_ptr_get(mf->borrows, j));
#line 2873 "src/mir.tr"
                if ((((bj->decl_block == bi->decl_block) && _tr_str_eqv((bi->source), (bj->source))) && (bi->is_exclusive || bj->is_exclusive))) {
#line 2874 "src/mir.tr"
                    MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi->decl_block));
#line 2875 "src/mir.tr"
                    long long pi = 0LL;
#line 2876 "src/mir.tr"
                    long long pj = 0LL;
#line 2877 "src/mir.tr"
                    long long bk = 0LL;
#line 2878 "src/mir.tr"
                    while ((bk < blk->stmts->len)) {
#line 2879 "src/mir.tr"
                        __auto_type _t2856 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, bk)));
                        if (_t2856.tag == MirStmt_MDeclare) {
                            __auto_type dn = _t2856.data.MDeclare.place;
#line 2881 "src/mir.tr"
                            if (_tr_str_eqv((dn), (bi->borrower))) {
#line 2881 "src/mir.tr"
                                pi = bk;
                            }
#line 2882 "src/mir.tr"
                            if (_tr_str_eqv((dn), (bj->borrower))) {
#line 2882 "src/mir.tr"
                                pj = bk;
                            }
                        } else if (1) {
                            __auto_type _ = _t2856;
                            /* pass */
                        }
#line 2884 "src/mir.tr"
                        bk = (bk + 1LL);
                    }
#line 2885 "src/mir.tr"
                    long long ui = ({ TrStr _apt_t2857 = _tr_str_retain(bi->borrower); __auto_type _wr = (last_use_in_block(blk, _apt_t2857)); _tr_str_release(_apt_t2857); _wr; });
#line 2886 "src/mir.tr"
                    long long uj = ({ TrStr _apt_t2858 = _tr_str_retain(bj->borrower); __auto_type _wr = (last_use_in_block(blk, _apt_t2858)); _tr_str_release(_apt_t2858); _wr; });
#line 2887 "src/mir.tr"
                    if ((ui < pi)) {
#line 2887 "src/mir.tr"
                        ui = pi;
                    }
#line 2888 "src/mir.tr"
                    if ((uj < pj)) {
#line 2888 "src/mir.tr"
                        uj = pj;
                    }
#line 2889 "src/mir.tr"
                    if (((pi <= uj) && (pj <= ui))) {
#line 2890 "src/mir.tr"
                        TrStr kind = _tr_str_lit_len("a mutable borrow", 16LL);
#line 2891 "src/mir.tr"
                        if ((!(bi->is_exclusive && bj->is_exclusive))) {
#line 2891 "src/mir.tr"
                            TrStr _strtmp_t2859 = _tr_str_lit_len("a mutable and a shared borrow", 29LL);
                            _tr_str_release(kind);
                            kind = _strtmp_t2859;
                        }
#line 2892 "src/mir.tr"
                        ({ TrStr _at_t2860 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (bi->borrower))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (bj->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' are ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (kind)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (bi->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' that are live at the same time", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2860); _tr_str_release(_at_t2860); });
                        _tr_str_release(kind);
                    }
                } else if (((((bj->decl_block >= 0LL) && (bj->decl_block < mf->blocks->len)) && _tr_str_eqv((bi->source), (bj->source))) && (bi->is_exclusive || bj->is_exclusive))) {
#line 2898 "src/mir.tr"
                    if ((_borrow_live_at_creation(mf, live, bi, bj) || _borrow_live_at_creation(mf, live, bj, bi))) {
#line 2899 "src/mir.tr"
                        TrStr kind2 = _tr_str_lit_len("a mutable borrow", 16LL);
#line 2900 "src/mir.tr"
                        if ((!(bi->is_exclusive && bj->is_exclusive))) {
#line 2900 "src/mir.tr"
                            TrStr _strtmp_t2861 = _tr_str_lit_len("a mutable and a shared borrow", 29LL);
                            _tr_str_release(kind2);
                            kind2 = _strtmp_t2861;
                        }
#line 2901 "src/mir.tr"
                        ({ TrStr _at_t2862 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("'", 1LL)), (bi->borrower))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' and '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (bj->borrower)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' are ", 6LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (kind2)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" of '", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (bi->source)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' that are live at the same time", 32LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2862); _tr_str_release(_at_t2862); });
                        _tr_str_release(kind2);
                    }
                }
#line 2902 "src/mir.tr"
                j = (j + 1LL);
            }
        }
#line 2903 "src/mir.tr"
        i = (i + 1LL);
    }
#line 2904 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    List_ptr_free_obj(live, _trdrop_LiveSet);
    return out;
}

__attribute__((hot)) List_TrStr* mir_shared_ref_param_violations(HirFunction* hf, TrMap* mutating_methods) {
#line 2911 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 2913 "src/mir.tr"
    List_TrStr* shps = (void*)List_TrStr_new();
#line 2914 "src/mir.tr"
    long long pi = 0LL;
#line 2915 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 2916 "src/mir.tr"
        AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 2917 "src/mir.tr"
        if ((pty->is_borrow && (!pty->is_mut_borrow))) {
#line 2918 "src/mir.tr"
            ({ TrStr _apt_t2864 = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name); List_TrStr_append(shps, _apt_t2864); _tr_str_release(_apt_t2864); });
        }
#line 2919 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 2920 "src/mir.tr"
    if ((shps->len == 0LL)) {
#line 2920 "src/mir.tr"
        List_TrStr_free(shps);
        return out;
    }
#line 2921 "src/mir.tr"
    MirFunction* mf = lower_function(hf);
#line 2922 "src/mir.tr"
    long long sk = 0LL;
#line 2923 "src/mir.tr"
    while ((sk < shps->len)) {
#line 2924 "src/mir.tr"
        TrStr pn = List_TrStr_get(shps, sk);
#line 2925 "src/mir.tr"
        long long bn = 0LL;
#line 2926 "src/mir.tr"
        while ((bn < mf->blocks->len)) {
#line 2927 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bn));
#line 2928 "src/mir.tr"
            long long si = 0LL;
#line 2929 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 2930 "src/mir.tr"
                MirStmt* stmt = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 2931 "src/mir.tr"
                HirExpr* sval = ((HirExpr*)(intptr_t)(0LL));
#line 2932 "src/mir.tr"
                TrStr desc = _tr_str_lit_len("", 0LL);
#line 2933 "src/mir.tr"
                __auto_type _t2865 = _TR_PTR_DEREF(stmt);
                if (_t2865.tag == MirStmt_MAssign) {
                    __auto_type wp = _t2865.data.MAssign.place;
__auto_type wv = _t2865.data.MAssign.value;
#line 2935 "src/mir.tr"
                    sval = wv;
#line 2936 "src/mir.tr"
                    if (_tr_str_eqv((wp), (pn))) {
#line 2936 "src/mir.tr"
                        TrStr _strtmp_t2866 = _tr_str_lit_len("reassign", 8LL);
                        _tr_str_release(desc);
                        desc = _strtmp_t2866;
                    }
                } else if (_t2865.tag == MirStmt_MDeclare) {
                    __auto_type dv = _t2865.data.MDeclare.value;
                    sval = dv;
                } else if (_t2865.tag == MirStmt_MEval) {
                    __auto_type ev = _t2865.data.MEval.value;
                    sval = ev;
                } else if (1) {
                    __auto_type _ = _t2865;
                    /* pass */
                }
#line 2940 "src/mir.tr"
                if ((_tr_str_eqv((desc), (_tr_str_lit_len("", 0LL))) && _is_mutating_call_on(sval, pn, mutating_methods, _tr_str_lit_len("", 0LL)))) {
#line 2941 "src/mir.tr"
                    TrStr _strtmp_t2867 = _tr_str_lit_len("call a mutating method on", 25LL);
                    _tr_str_release(desc);
                    desc = _strtmp_t2867;
                }
#line 2942 "src/mir.tr"
                if ((!_tr_str_eqv((desc), (_tr_str_lit_len("", 0LL))))) {
#line 2943 "src/mir.tr"
                    ({ TrStr _at_t2868 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot ", 7LL)), (desc))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" '", 2LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2868); _tr_str_release(_at_t2868); });
                }
#line 2944 "src/mir.tr"
                si = (si + 1LL);
                _tr_str_release(desc);
            }
#line 2945 "src/mir.tr"
            bn = (bn + 1LL);
        }
#line 2946 "src/mir.tr"
        sk = (sk + 1LL);
        _tr_str_release(pn);
    }
#line 2947 "src/mir.tr"
    List_TrStr_free(shps);
    _tr_obj_release(mf, _trdrop_MirFunction);
    return out;
}

__attribute__((hot)) TrStr _b3_root_ident(HirExpr* e) {
#line 2954 "src/mir.tr"
    HirExpr* cur = e;
#line 2955 "src/mir.tr"
    long long guard = 0LL;
#line 2956 "src/mir.tr"
    while (((((unsigned long long)(intptr_t)(cur)) != ((unsigned long long)(0LL))) && (guard < 64LL))) {
#line 2957 "src/mir.tr"
        __auto_type _t2869 = _TR_PTR_DEREF(cur);
        if (_t2869.tag == HirExpr_EIdent) {
            __auto_type n = _t2869.data.EIdent.name;
            TrStr _trret233 = _tr_str_retain(n);
            return _trret233;
        } else if (_t2869.tag == HirExpr_EPropAccess) {
            __auto_type o = _t2869.data.EPropAccess.obj;
            cur = o;
        } else if (_t2869.tag == HirExpr_EIndex) {
            __auto_type o = _t2869.data.EIndex.obj;
            cur = o;
        } else if (1) {
            __auto_type _ = _t2869;
            return _tr_str_lit_len("", 0LL);
        }
#line 2962 "src/mir.tr"
        guard = (guard + 1LL);
    }
#line 2963 "src/mir.tr"
    return _tr_str_lit_len("", 0LL);
}

__attribute__((hot)) bool _b3_is_plain_ident(HirExpr* e) {
#line 2966 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 2966 "src/mir.tr"
        return false;
    }
#line 2967 "src/mir.tr"
    __auto_type _t2870 = _TR_PTR_DEREF(e);
    if (_t2870.tag == HirExpr_EIdent) {
        return true;
    } else if (1) {
        __auto_type _ = _t2870;
        return false;
    }
}

__attribute__((hot)) bool _b3_nested_mut_call(HirExpr* e, TrStr pn, TrMap* mm) {
#line 2972 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 2972 "src/mir.tr"
        return false;
    }
#line 2973 "src/mir.tr"
    __auto_type _t2871 = _TR_PTR_DEREF(e);
    if (_t2871.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2871.data.EMethodCall.obj;
__auto_type method = _t2871.data.EMethodCall.method;
#line 2975 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(obj)) == ((unsigned long long)(0LL)))) {
#line 2975 "src/mir.tr"
            return false;
        }
#line 2976 "src/mir.tr"
        if (_b3_is_plain_ident(obj)) {
#line 2976 "src/mir.tr"
            return false;
        }
#line 2977 "src/mir.tr"
        if (({ TrStr _cmpa_t2872 = (_b3_root_ident(obj)); TrStr _cmpb_t2873 = (pn); _Bool _cmpr_t2874 = !_tr_str_eqv(_cmpa_t2872, _cmpb_t2873); _tr_str_release(_cmpa_t2872); _cmpr_t2874; })) {
#line 2977 "src/mir.tr"
            return false;
        }
#line 2978 "src/mir.tr"
        TrStr tn = _tr_str_retain(hir_expr_type(obj)->name);
#line 2979 "src/mir.tr"
        if (((((_tr_str_eqv((tn), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Vec", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Dict", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Map", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Set", 3LL))))) {
#line 2980 "src/mir.tr"
            bool _trret234 = (((((((((_tr_str_eqv((method), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((method), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("remove", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("pop", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("clear", 5LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("extend", 6LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((method), (_tr_str_lit_len("set", 3LL))));
            _tr_str_release(tn);
            return _trret234;
        }
#line 2981 "src/mir.tr"
        { bool _pr_ret_t2876 = (({ TrStr _dkt_t2875 = (({ TrStr _tr_cl = (_tr_strx_concatv((tn), (_tr_str_lit_len(".", 1LL)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (method)); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (_tr_dict_containsv(mm, _dkt_t2875)); _tr_str_release(_dkt_t2875); _wr; })); _tr_str_release(tn); return _pr_ret_t2876; }
    } else if (1) {
        __auto_type _ = _t2871;
        return false;
    }
}

__attribute__((hot)) void _b3_block(HirBlock* b, TrStr pn, TrMap* mm, List_TrStr* out) {
#line 2985 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(b)) == ((unsigned long long)(0LL)))) {
#line 2985 "src/mir.tr"
        return;
    }
#line 2986 "src/mir.tr"
    long long i = 0LL;
#line 2987 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 2988 "src/mir.tr"
        _b3_stmt(((HirStmt*)List_ptr_get(b->stmts, i)), pn, mm, out);
#line 2989 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_stmt(HirStmt* s, TrStr pn, TrMap* mm, List_TrStr* out) {
#line 2992 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(s)) == ((unsigned long long)(0LL)))) {
#line 2992 "src/mir.tr"
        return;
    }
#line 2993 "src/mir.tr"
    __auto_type _t2877 = _TR_PTR_DEREF(s);
    if (_t2877.tag == HirStmt_SAssign) {
        __auto_type tgt = _t2877.data.SAssign.target;
__auto_type val = _t2877.data.SAssign.val;
#line 2995 "src/mir.tr"
        if ((((((unsigned long long)(intptr_t)(tgt)) != ((unsigned long long)(0LL))) && (!_b3_is_plain_ident(tgt))) && ({ TrStr _cmpa_t2878 = (_b3_root_ident(tgt)); TrStr _cmpb_t2879 = (pn); _Bool _cmpr_t2880 = _tr_str_eqv(_cmpa_t2878, _cmpb_t2879); _tr_str_release(_cmpa_t2878); _cmpr_t2880; }))) {
#line 2996 "src/mir.tr"
            ({ TrStr _at_t2881 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot assign through '", 23LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2881); _tr_str_release(_at_t2881); });
        } else if (_b3_nested_mut_call(val, pn, mm)) {
#line 2998 "src/mir.tr"
            ({ TrStr _at_t2882 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2882); _tr_str_release(_at_t2882); });
        }
    } else if (_t2877.tag == HirStmt_SExpr) {
        __auto_type e = _t2877.data.SExpr.expr;
#line 3000 "src/mir.tr"
        if (_b3_nested_mut_call(e, pn, mm)) {
#line 3001 "src/mir.tr"
            ({ TrStr _at_t2883 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2883); _tr_str_release(_at_t2883); });
        }
    } else if (_t2877.tag == HirStmt_SLet) {
        __auto_type v = _t2877.data.SLet.val;
#line 3003 "src/mir.tr"
        if (_b3_nested_mut_call(v, pn, mm)) {
#line 3004 "src/mir.tr"
            ({ TrStr _at_t2884 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on a part of '", 44LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' — it is a SHARED `ref` parameter (read-only)", 48LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2884); _tr_str_release(_at_t2884); });
        }
    } else if (_t2877.tag == HirStmt_SIf) {
        __auto_type tb = _t2877.data.SIf.then_b;
__auto_type eb = _t2877.data.SIf.else_b;
#line 3006 "src/mir.tr"
        _b3_block(tb, pn, mm, out);
#line 3007 "src/mir.tr"
        _b3_block(eb, pn, mm, out);
    } else if (_t2877.tag == HirStmt_SWhile) {
        __auto_type body = _t2877.data.SWhile.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2877.tag == HirStmt_SFor) {
        __auto_type body = _t2877.data.SFor.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2877.tag == HirStmt_SForUnpack) {
        __auto_type body = _t2877.data.SForUnpack.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2877.tag == HirStmt_SUnsafe) {
        __auto_type body = _t2877.data.SUnsafe.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2877.tag == HirStmt_SWith) {
        __auto_type body = _t2877.data.SWith.body;
        _b3_block(body, pn, mm, out);
    } else if (_t2877.tag == HirStmt_SMatch) {
        __auto_type arms = _t2877.data.SMatch.arms;
#line 3014 "src/mir.tr"
        long long i = 0LL;
#line 3015 "src/mir.tr"
        while ((i < arms->len)) {
#line 3016 "src/mir.tr"
            _b3_block(((HirMatchArm*)List_ptr_get(arms, i))->body, pn, mm, out);
#line 3017 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2877.tag == HirStmt_STry) {
        __auto_type tb = _t2877.data.STry.try_body;
__auto_type catches = _t2877.data.STry.catches;
__auto_type fb = _t2877.data.STry.finally_b;
#line 3019 "src/mir.tr"
        _b3_block(tb, pn, mm, out);
#line 3020 "src/mir.tr"
        long long i = 0LL;
#line 3021 "src/mir.tr"
        while ((i < catches->len)) {
#line 3022 "src/mir.tr"
            _b3_block(_TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, i)))->body, pn, mm, out);
#line 3023 "src/mir.tr"
            i = (i + 1LL);
        }
#line 3024 "src/mir.tr"
        _b3_block(fb, pn, mm, out);
    } else if (_t2877.tag == HirStmt_SDefer) {
        __auto_type inner = _t2877.data.SDefer.stmt;
        _b3_stmt(inner, pn, mm, out);
    } else if (1) {
        __auto_type _ = _t2877;
        /* pass */
    }
}

__attribute__((hot)) bool _b3_pass_to_mut(HirExpr* e, TrStr pn, TrMap* sigs) {
#line 3030 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 3030 "src/mir.tr"
        return false;
    }
#line 3031 "src/mir.tr"
    __auto_type _t2885 = _TR_PTR_DEREF(e);
    if (_t2885.tag == HirExpr_ECall) {
        __auto_type callee = _t2885.data.ECall.callee;
__auto_type args = _t2885.data.ECall.args;
#line 3033 "src/mir.tr"
        __auto_type _t2886 = _TR_PTR_DEREF(callee);
        if (_t2886.tag == HirExpr_EIdent) {
            __auto_type fnm = _t2886.data.EIdent.name;
#line 3035 "src/mir.tr"
            if (_tr_dict_containsv(sigs, fnm)) {
#line 3036 "src/mir.tr"
                AstType* sg = ((AstType*)(uintptr_t)_tr_dict_getv(sigs, fnm));
#line 3037 "src/mir.tr"
                long long k = 0LL;
#line 3038 "src/mir.tr"
                while (((k < args->len) && (k < (sg->args->len - 1LL)))) {
#line 3039 "src/mir.tr"
                    AstType** pt = ((AstType**)List_ptr_get(sg->args, k));
#line 3040 "src/mir.tr"
                    if (((((unsigned long long)(intptr_t)(pt)) != ((unsigned long long)(0LL))) && _TR_PTR_DEREF(pt)->is_mut_borrow)) {
#line 3041 "src/mir.tr"
                        __auto_type _t2887 = _TR_PTR_DEREF(((HirExpr*)List_ptr_get(args, k)));
                        if (_t2887.tag == HirExpr_EIdent) {
                            __auto_type an = _t2887.data.EIdent.name;
#line 3043 "src/mir.tr"
                            if (_tr_str_eqv((an), (pn))) {
#line 3043 "src/mir.tr"
                                return true;
                            }
                        } else if (1) {
                            __auto_type _ = _t2887;
                            /* pass */
                        }
                    }
#line 3045 "src/mir.tr"
                    k = (k + 1LL);
                }
            }
        } else if (1) {
            __auto_type _ = _t2886;
            /* pass */
        }
#line 3047 "src/mir.tr"
        long long j = 0LL;
#line 3048 "src/mir.tr"
        while ((j < args->len)) {
#line 3049 "src/mir.tr"
            if (_b3_pass_to_mut(((HirExpr*)List_ptr_get(args, j)), pn, sigs)) {
#line 3049 "src/mir.tr"
                return true;
            }
#line 3050 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (1) {
        __auto_type _ = _t2885;
        /* pass */
    }
#line 3052 "src/mir.tr"
    return false;
}

__attribute__((hot)) void _b3_stmt_pass(HirStmt* s, TrStr pn, TrMap* sigs, List_TrStr* out) {
#line 3055 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(s)) == ((unsigned long long)(0LL)))) {
#line 3055 "src/mir.tr"
        return;
    }
#line 3056 "src/mir.tr"
    __auto_type _t2888 = _TR_PTR_DEREF(s);
    if (_t2888.tag == HirStmt_SExpr) {
        __auto_type e = _t2888.data.SExpr.expr;
#line 3058 "src/mir.tr"
        if (_b3_pass_to_mut(e, pn, sigs)) {
#line 3058 "src/mir.tr"
            ({ TrStr _at_t2889 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2889); _tr_str_release(_at_t2889); });
        }
    } else if (_t2888.tag == HirStmt_SLet) {
        __auto_type v = _t2888.data.SLet.val;
#line 3060 "src/mir.tr"
        if (_b3_pass_to_mut(v, pn, sigs)) {
#line 3060 "src/mir.tr"
            ({ TrStr _at_t2890 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2890); _tr_str_release(_at_t2890); });
        }
    } else if (_t2888.tag == HirStmt_SAssign) {
        __auto_type v = _t2888.data.SAssign.val;
#line 3062 "src/mir.tr"
        if (_b3_pass_to_mut(v, pn, sigs)) {
#line 3062 "src/mir.tr"
            ({ TrStr _at_t2891 = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot pass '", 13LL)), (pn))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' to a `mut ref` parameter — it is a SHARED `ref` parameter (read-only)", 73LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2891); _tr_str_release(_at_t2891); });
        }
    } else if (_t2888.tag == HirStmt_SIf) {
        __auto_type tb = _t2888.data.SIf.then_b;
__auto_type eb = _t2888.data.SIf.else_b;
#line 3064 "src/mir.tr"
        _b3_block_pass(tb, pn, sigs, out);
#line 3065 "src/mir.tr"
        _b3_block_pass(eb, pn, sigs, out);
    } else if (_t2888.tag == HirStmt_SWhile) {
        __auto_type body = _t2888.data.SWhile.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2888.tag == HirStmt_SFor) {
        __auto_type body = _t2888.data.SFor.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2888.tag == HirStmt_SForUnpack) {
        __auto_type body = _t2888.data.SForUnpack.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2888.tag == HirStmt_SUnsafe) {
        __auto_type body = _t2888.data.SUnsafe.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2888.tag == HirStmt_SWith) {
        __auto_type body = _t2888.data.SWith.body;
        _b3_block_pass(body, pn, sigs, out);
    } else if (_t2888.tag == HirStmt_SMatch) {
        __auto_type arms = _t2888.data.SMatch.arms;
#line 3072 "src/mir.tr"
        long long i = 0LL;
#line 3073 "src/mir.tr"
        while ((i < arms->len)) {
#line 3074 "src/mir.tr"
            _b3_block_pass(((HirMatchArm*)List_ptr_get(arms, i))->body, pn, sigs, out);
#line 3075 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2888.tag == HirStmt_STry) {
        __auto_type tb = _t2888.data.STry.try_body;
__auto_type catches = _t2888.data.STry.catches;
__auto_type fb = _t2888.data.STry.finally_b;
#line 3077 "src/mir.tr"
        _b3_block_pass(tb, pn, sigs, out);
#line 3078 "src/mir.tr"
        long long i = 0LL;
#line 3079 "src/mir.tr"
        while ((i < catches->len)) {
#line 3080 "src/mir.tr"
            _b3_block_pass(_TR_PTR_DEREF(((HirCatchClause**)List_ptr_get(catches, i)))->body, pn, sigs, out);
#line 3081 "src/mir.tr"
            i = (i + 1LL);
        }
#line 3082 "src/mir.tr"
        _b3_block_pass(fb, pn, sigs, out);
    } else if (1) {
        __auto_type _ = _t2888;
        /* pass */
    }
}

__attribute__((hot)) void _b3_block_pass(HirBlock* b, TrStr pn, TrMap* sigs, List_TrStr* out) {
#line 3086 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(b)) == ((unsigned long long)(0LL)))) {
#line 3086 "src/mir.tr"
        return;
    }
#line 3087 "src/mir.tr"
    long long i = 0LL;
#line 3088 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 3089 "src/mir.tr"
        _b3_stmt_pass(((HirStmt*)List_ptr_get(b->stmts, i)), pn, sigs, out);
#line 3090 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_aliases(HirBlock* b, List_TrStr* names) {
#line 3095 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(b)) == ((unsigned long long)(0LL)))) {
#line 3095 "src/mir.tr"
        return;
    }
#line 3096 "src/mir.tr"
    long long i = 0LL;
#line 3097 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 3098 "src/mir.tr"
        __auto_type _t2892 = _TR_PTR_DEREF(((HirStmt*)List_ptr_get(b->stmts, i)));
        if (_t2892.tag == HirStmt_SLet) {
            __auto_type ln = _t2892.data.SLet.name;
__auto_type lv = _t2892.data.SLet.val;
#line 3100 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(lv)) != ((unsigned long long)(0LL)))) {
#line 3101 "src/mir.tr"
                __auto_type _t2893 = _TR_PTR_DEREF(lv);
                if (_t2893.tag == HirExpr_EIdent) {
                    __auto_type src = _t2893.data.EIdent.name;
#line 3103 "src/mir.tr"
                    long long k = 0LL;
#line 3104 "src/mir.tr"
                    bool known = false;
#line 3105 "src/mir.tr"
                    bool already = false;
#line 3106 "src/mir.tr"
                    while ((k < names->len)) {
#line 3107 "src/mir.tr"
                        if (({ TrStr _cmpa_t2894 = (List_TrStr_get(names, k)); TrStr _cmpb_t2895 = (src); _Bool _cmpr_t2896 = _tr_str_eqv(_cmpa_t2894, _cmpb_t2895); _tr_str_release(_cmpa_t2894); _cmpr_t2896; })) {
#line 3107 "src/mir.tr"
                            known = true;
                        }
#line 3108 "src/mir.tr"
                        if (({ TrStr _cmpa_t2897 = (List_TrStr_get(names, k)); TrStr _cmpb_t2898 = (ln); _Bool _cmpr_t2899 = _tr_str_eqv(_cmpa_t2897, _cmpb_t2898); _tr_str_release(_cmpa_t2897); _cmpr_t2899; })) {
#line 3108 "src/mir.tr"
                            already = true;
                        }
#line 3109 "src/mir.tr"
                        k = (k + 1LL);
                    }
#line 3110 "src/mir.tr"
                    if ((known && (!already))) {
#line 3110 "src/mir.tr"
                        List_TrStr_append(names, ln);
                    }
                } else if (1) {
                    __auto_type _ = _t2893;
                    /* pass */
                }
            }
        } else if (_t2892.tag == HirStmt_SIf) {
            __auto_type tb = _t2892.data.SIf.then_b;
__auto_type eb = _t2892.data.SIf.else_b;
#line 3113 "src/mir.tr"
            _b3_aliases(tb, names);
#line 3114 "src/mir.tr"
            _b3_aliases(eb, names);
        } else if (_t2892.tag == HirStmt_SWhile) {
            __auto_type body = _t2892.data.SWhile.body;
            _b3_aliases(body, names);
        } else if (_t2892.tag == HirStmt_SFor) {
            __auto_type body = _t2892.data.SFor.body;
            _b3_aliases(body, names);
        } else if (1) {
            __auto_type _ = _t2892;
            /* pass */
        }
#line 3118 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) void _b3_alias_mut(HirBlock* b, TrStr an, TrMap* mm, List_TrStr* out, TrStr pn) {
#line 3122 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(b)) == ((unsigned long long)(0LL)))) {
#line 3122 "src/mir.tr"
        return;
    }
#line 3123 "src/mir.tr"
    long long i = 0LL;
#line 3124 "src/mir.tr"
    while ((i < b->stmts->len)) {
#line 3125 "src/mir.tr"
        HirStmt* st = ((HirStmt*)List_ptr_get(b->stmts, i));
#line 3126 "src/mir.tr"
        HirExpr* ev = ((HirExpr*)(intptr_t)(0LL));
#line 3127 "src/mir.tr"
        __auto_type _t2900 = _TR_PTR_DEREF(st);
        if (_t2900.tag == HirStmt_SExpr) {
            __auto_type e = _t2900.data.SExpr.expr;
            ev = e;
        } else if (_t2900.tag == HirStmt_SLet) {
            __auto_type lv = _t2900.data.SLet.val;
            ev = lv;
        } else if (_t2900.tag == HirStmt_SAssign) {
            __auto_type av = _t2900.data.SAssign.val;
            ev = av;
        } else if (_t2900.tag == HirStmt_SIf) {
            __auto_type tb = _t2900.data.SIf.then_b;
__auto_type eb = _t2900.data.SIf.else_b;
#line 3132 "src/mir.tr"
            _b3_alias_mut(tb, an, mm, out, pn);
#line 3133 "src/mir.tr"
            _b3_alias_mut(eb, an, mm, out, pn);
        } else if (_t2900.tag == HirStmt_SWhile) {
            __auto_type body = _t2900.data.SWhile.body;
            _b3_alias_mut(body, an, mm, out, pn);
        } else if (_t2900.tag == HirStmt_SFor) {
            __auto_type body = _t2900.data.SFor.body;
            _b3_alias_mut(body, an, mm, out, pn);
        } else if (1) {
            __auto_type _ = _t2900;
            /* pass */
        }
#line 3137 "src/mir.tr"
        if (_is_mutating_call_on(ev, an, mm, _tr_str_lit_len("", 0LL))) {
#line 3138 "src/mir.tr"
            ({ TrStr _at_t2901 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("cannot call a mutating method on '", 34LL)), (an))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("', an alias of '", 16LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' — '", 7LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (pn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("' is a SHARED `ref` parameter (read-only)", 41LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(out, _at_t2901); _tr_str_release(_at_t2901); });
        }
#line 3139 "src/mir.tr"
        i = (i + 1LL);
    }
}

__attribute__((hot)) List_TrStr* mir_shared_ref_param_field_writes(HirFunction* hf, TrMap* mm, TrMap* sigs) {
#line 3142 "src/mir.tr"
    List_TrStr* out = (void*)List_TrStr_new();
#line 3143 "src/mir.tr"
    long long pi = 0LL;
#line 3144 "src/mir.tr"
    while ((pi < hf->params->len)) {
#line 3145 "src/mir.tr"
        AstType* pty = ((HirParam*)List_ptr_get(hf->params, pi))->ty;
#line 3146 "src/mir.tr"
        if ((pty->is_borrow && (!pty->is_mut_borrow))) {
#line 3147 "src/mir.tr"
            TrStr pn = _tr_str_retain(((HirParam*)List_ptr_get(hf->params, pi))->name);
#line 3148 "src/mir.tr"
            _b3_block(hf->body, pn, mm, out);
#line 3149 "src/mir.tr"
            List_TrStr* names = (void*)List_TrStr_new();
#line 3150 "src/mir.tr"
            List_TrStr_append(names, pn);
#line 3151 "src/mir.tr"
            _b3_aliases(hf->body, names);
#line 3152 "src/mir.tr"
            long long ni = 0LL;
#line 3153 "src/mir.tr"
            while ((ni < names->len)) {
#line 3154 "src/mir.tr"
                ({ __auto_type _ord_t2904 = (hf->body); TrStr _at_t2903 = (List_TrStr_get(names, ni)); _b3_block_pass(_ord_t2904, _at_t2903, sigs, out); _tr_str_release(_at_t2903); });
#line 3155 "src/mir.tr"
                if ((ni > 0LL)) {
#line 3155 "src/mir.tr"
                    ({ __auto_type _ord_t2906 = (hf->body); TrStr _at_t2905 = (List_TrStr_get(names, ni)); _b3_alias_mut(_ord_t2906, _at_t2905, mm, out, pn); _tr_str_release(_at_t2905); });
                }
#line 3156 "src/mir.tr"
                ni = (ni + 1LL);
            }
            _tr_str_release(pn);
            List_TrStr_free(names);
        }
#line 3157 "src/mir.tr"
        pi = (pi + 1LL);
    }
#line 3158 "src/mir.tr"
    return out;
}

__attribute__((hot)) TrStr set_str(List_TrStr* v) {
#line 3161 "src/mir.tr"
    TrStr s = _tr_str_lit_len("{", 1LL);
#line 3162 "src/mir.tr"
    long long i = 0LL;
#line 3163 "src/mir.tr"
    while ((i < v->len)) {
#line 3164 "src/mir.tr"
        if ((i > 0LL)) {
#line 3164 "src/mir.tr"
            TrStr _strtmp_t2908 = _tr_strx_concatv((s), (_tr_str_lit_len(", ", 2LL)));
            _tr_str_release(s);
            s = _strtmp_t2908;
        }
#line 3165 "src/mir.tr"
        TrStr _strtmp_t2910 = ({ TrStr _tr_cr = (List_TrStr_get(v, i)); TrStr _tr_cres = _tr_strx_concatv((s), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
        _tr_str_release(s);
        s = _strtmp_t2910;
#line 3166 "src/mir.tr"
        i = (i + 1LL);
    }
#line 3167 "src/mir.tr"
    TrStr _trret235 = _tr_strx_concatv((s), (_tr_str_lit_len("}", 1LL)));
    _tr_str_release(s);
    return _trret235;
}

__attribute__((hot)) TrStr term_str(MirTerm* t) {
#line 3171 "src/mir.tr"
    __auto_type _t2911 = _TR_PTR_DEREF(t);
    if (_t2911.tag == MirTerm_TGoto) {
        __auto_type n = _t2911.data.TGoto.target;
        return ({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(n)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("goto bb", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; });
    } else if (_t2911.tag == MirTerm_TBranch) {
        __auto_type tt = _t2911.data.TBranch.t;
__auto_type ee = _t2911.data.TBranch.e;
        return ({ __auto_type _ord_t2912 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(tt)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("branch <cond> ? bb", 18LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" : bb", 5LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t2912); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ee)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t2911.tag == MirTerm_TReturn) {
        __auto_type _ = _t2911.data.TReturn.value;
        return _tr_str_lit_len("return <expr>", 13LL);
    } else if (_t2911.tag == MirTerm_TReturnVoid) {
        return _tr_str_lit_len("return", 6LL);
    } else if (_t2911.tag == MirTerm_TRaise) {
        __auto_type _ = _t2911.data.TRaise.value;
        return _tr_str_lit_len("raise <expr>", 12LL);
    } else if (_t2911.tag == MirTerm_TUnwindBranch) {
        __auto_type ok_b = _t2911.data.TUnwindBranch.ok_bb;
__auto_type err_b = _t2911.data.TUnwindBranch.err_bb;
        return ({ __auto_type _ord_t2913 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ok_b)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("try? <expr> ? ok:bb", 19LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" : err:bb", 9LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t2913); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(err_b)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
    } else if (_t2911.tag == MirTerm_TUnset) {
        return _tr_str_lit_len("<unset>", 7LL);
    }
#line 3179 "src/mir.tr"
    return _tr_str_lit_len("<?>", 3LL);
}

__attribute__((hot)) TrStr stmt_str(MirStmt* s) {
#line 3182 "src/mir.tr"
    __auto_type _t2914 = _TR_PTR_DEREF(s);
    if (_t2914.tag == MirStmt_MDeclare) {
        __auto_type p = _t2914.data.MDeclare.place;
        TrStr _trret236 = ({ TrStr _tr_cl = (_tr_strx_concatv((_tr_str_lit_len("let ", 4LL)), (p))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(" = <expr>", 9LL))); _tr_str_release(_tr_cl); _tr_cres; });
        return _trret236;
    } else if (_t2914.tag == MirStmt_MAssign) {
        __auto_type p = _t2914.data.MAssign.place;
        TrStr _trret237 = _tr_strx_concatv((p), (_tr_str_lit_len(" = <expr>", 9LL)));
        return _trret237;
    } else if (_t2914.tag == MirStmt_MEval) {
        __auto_type _ = _t2914.data.MEval.value;
        return _tr_str_lit_len("eval <expr>", 11LL);
    } else if (_t2914.tag == MirStmt_MDup) {
        __auto_type p = _t2914.data.MDup.place;
        TrStr _trret238 = _tr_strx_concatv((_tr_str_lit_len("dup ", 4LL)), (p));
        return _trret238;
    } else if (_t2914.tag == MirStmt_MDrop) {
        __auto_type p = _t2914.data.MDrop.place;
        TrStr _trret239 = _tr_strx_concatv((_tr_str_lit_len("drop ", 5LL)), (p));
        return _trret239;
    }
#line 3188 "src/mir.tr"
    return _tr_str_lit_len("<?>", 3LL);
}

__attribute__((hot)) bool _mir_is_value_elem_read(HirExpr* e, TrStr nm) {
#line 3215 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 3215 "src/mir.tr"
        return false;
    }
#line 3216 "src/mir.tr"
    __auto_type _t2915 = _TR_PTR_DEREF(e);
    if (_t2915.tag == HirExpr_EIndex) {
        __auto_type o = _t2915.data.EIndex.obj;
__auto_type ix = _t2915.data.EIndex._tr_v_index;
__auto_type ety = _t2915.data.EIndex.ty;
#line 3218 "src/mir.tr"
        TrStr en = _tr_str_retain(ety->name);
#line 3219 "src/mir.tr"
        if ((!((((_tr_str_eqv((en), (_tr_str_lit_len("str", 3LL))) || _tr_str_eqv((en), (_tr_str_lit_len("int", 3LL)))) || _tr_str_eqv((en), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((en), (_tr_str_lit_len("bool", 4LL)))) || _tr_str_eqv((en), (_tr_str_lit_len("char", 4LL)))))) {
#line 3219 "src/mir.tr"
            _tr_str_release(en);
            return false;
        }
#line 3220 "src/mir.tr"
        __auto_type _t2916 = _TR_PTR_DEREF(o);
        if (_t2916.tag == HirExpr_EIdent) {
            __auto_type on = _t2916.data.EIdent.name;
__auto_type oty = _t2916.data.EIdent.ty;
#line 3222 "src/mir.tr"
            if (((!_tr_str_eqv((on), (nm))) || (!(_tr_str_eqv((oty->name), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((oty->name), (_tr_str_lit_len("Vec", 3LL))))))) {
#line 3222 "src/mir.tr"
                _tr_str_release(en);
                return false;
            }
        } else if (1) {
            __auto_type _ = _t2916;
            _tr_str_release(en);
            return false;
        }
#line 3224 "src/mir.tr"
        List_TrStr* iu = (void*)List_TrStr_new();
#line 3225 "src/mir.tr"
        collect_uses_ex(ix, iu, true);
#line 3226 "src/mir.tr"
        bool _trret240 = (!set_contains(iu, nm));
        _tr_str_release(en);
        List_TrStr_free(iu);
        return _trret240;
    } else if (1) {
        __auto_type _ = _t2915;
        return false;
    }
}

__attribute__((hot)) bool _mir_only_value_reads(HirExpr* e, TrStr nm) {
#line 3232 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 3232 "src/mir.tr"
        return true;
    }
#line 3233 "src/mir.tr"
    List_TrStr* u = (void*)List_TrStr_new();
#line 3234 "src/mir.tr"
    collect_uses_ex(e, u, true);
#line 3235 "src/mir.tr"
    if ((!set_contains(u, nm))) {
#line 3235 "src/mir.tr"
        List_TrStr_free(u);
        return true;
    }
#line 3236 "src/mir.tr"
    if (_mir_is_value_elem_read(e, nm)) {
#line 3236 "src/mir.tr"
        List_TrStr_free(u);
        return true;
    }
#line 3237 "src/mir.tr"
    __auto_type _t2919 = _TR_PTR_DEREF(e);
    if (_t2919.tag == HirExpr_ECall) {
        __auto_type callee = _t2919.data.ECall.callee;
__auto_type args = _t2919.data.ECall.args;
#line 3239 "src/mir.tr"
        long long i = 0LL;
#line 3240 "src/mir.tr"
        while ((i < args->len)) {
#line 3241 "src/mir.tr"
            if ((!_mir_only_value_reads(((HirExpr*)List_ptr_get(args, i)), nm))) {
#line 3241 "src/mir.tr"
                List_TrStr_free(u);
                return false;
            }
#line 3242 "src/mir.tr"
            i = (i + 1LL);
        }
#line 3243 "src/mir.tr"
        bool _trret241 = _mir_only_value_reads(callee, nm);
        List_TrStr_free(u);
        return _trret241;
    } else if (_t2919.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2919.data.EMethodCall.obj;
__auto_type m = _t2919.data.EMethodCall.method;
__auto_type args = _t2919.data.EMethodCall.args;
#line 3245 "src/mir.tr"
        long long i = 0LL;
#line 3246 "src/mir.tr"
        while ((i < args->len)) {
#line 3247 "src/mir.tr"
            if ((!_mir_only_value_reads(((HirExpr*)List_ptr_get(args, i)), nm))) {
#line 3247 "src/mir.tr"
                List_TrStr_free(u);
                return false;
            }
#line 3248 "src/mir.tr"
            i = (i + 1LL);
        }
#line 3249 "src/mir.tr"
        __auto_type _t2920 = _TR_PTR_DEREF(obj);
        if (_t2920.tag == HirExpr_EIdent) {
            __auto_type on = _t2920.data.EIdent.name;
__auto_type oty = _t2920.data.EIdent.ty;
#line 3251 "src/mir.tr"
            if (_tr_str_eqv((on), (nm))) {
#line 3251 "src/mir.tr"
                bool _trret242 = ((_tr_str_eqv((m), (_tr_str_lit_len("len", 3LL))) && (args->len == 0LL)) && (_tr_str_eqv((oty->name), (_tr_str_lit_len("List", 4LL))) || _tr_str_eqv((oty->name), (_tr_str_lit_len("Vec", 3LL)))));
                List_TrStr_free(u);
                return _trret242;
            }
        } else if (1) {
            __auto_type _ = _t2920;
            /* pass */
        }
#line 3253 "src/mir.tr"
        bool _trret243 = _mir_only_value_reads(obj, nm);
        List_TrStr_free(u);
        return _trret243;
    } else if (_t2919.tag == HirExpr_EBinOp) {
        __auto_type l = _t2919.data.EBinOp.left;
__auto_type r = _t2919.data.EBinOp.right;
        bool _trret244 = (_mir_only_value_reads(l, nm) && _mir_only_value_reads(r, nm));
        List_TrStr_free(u);
        return _trret244;
    } else if (_t2919.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2919.data.EUnaryOp.expr;
        bool _trret245 = _mir_only_value_reads(x, nm);
        List_TrStr_free(u);
        return _trret245;
    } else if (_t2919.tag == HirExpr_ETryExpr) {
        __auto_type x = _t2919.data.ETryExpr.expr;
        bool _trret246 = _mir_only_value_reads(x, nm);
        List_TrStr_free(u);
        return _trret246;
    } else if (1) {
        __auto_type _ = _t2919;
        List_TrStr_free(u);
        return false;
    }
    List_TrStr_free(u);
}

__attribute__((hot)) bool _mir_expr_consumes_name(HirExpr* e, TrStr nm, TrMap* consumes) {
#line 3260 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 3260 "src/mir.tr"
        return false;
    }
#line 3261 "src/mir.tr"
    __auto_type _t2921 = _TR_PTR_DEREF(e);
    if (_t2921.tag == HirExpr_EIdent) {
        __auto_type n = _t2921.data.EIdent.name;
__auto_type ismv = _t2921.data.EIdent.is_move;
        bool _trret247 = (_tr_str_eqv((n), (nm)) && ismv);
        return _trret247;
    } else if (_t2921.tag == HirExpr_ECall) {
        __auto_type callee = _t2921.data.ECall.callee;
__auto_type args = _t2921.data.ECall.args;
#line 3264 "src/mir.tr"
        TrStr cname = _tr_str_lit_len("", 0LL);
#line 3265 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(callee)) != ((unsigned long long)(0LL)))) {
#line 3266 "src/mir.tr"
            __auto_type _t2922 = _TR_PTR_DEREF(callee);
            if (_t2922.tag == HirExpr_EIdent) {
                __auto_type cn = _t2922.data.EIdent.name;
                TrStr _strtmp_t2923 = _tr_str_retain(cn);
                _tr_str_release(cname);
                cname = _strtmp_t2923;
            } else if (1) {
                __auto_type _ = _t2922;
                /* pass */
            }
        }
#line 3269 "src/mir.tr"
        long long ai = 0LL;
#line 3270 "src/mir.tr"
        while ((ai < args->len)) {
#line 3271 "src/mir.tr"
            HirExpr* arg = ((HirExpr*)List_ptr_get(args, ai));
#line 3272 "src/mir.tr"
            List_TrStr* arg_uses = (void*)List_TrStr_new();
#line 3273 "src/mir.tr"
            collect_uses_ex(arg, arg_uses, true);
#line 3275 "src/mir.tr"
            if ((set_contains(arg_uses, nm) && _mir_only_value_reads(arg, nm))) {
#line 3276 "src/mir.tr"
                ai = (ai + 1LL);
#line 3277 "src/mir.tr"
                List_TrStr_free(arg_uses);
                continue;
            }
#line 3278 "src/mir.tr"
            if (set_contains(arg_uses, nm)) {
#line 3279 "src/mir.tr"
                TrStr ck = ({ TrStr _tr_cl = (_tr_strx_concatv((cname), (_tr_str_lit_len("#", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ai)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 3280 "src/mir.tr"
                if (((_tr_str_eqv((cname), (_tr_str_lit_len("", 0LL))) || (!_tr_dict_containsv(consumes, ck))) || ((bool)(uintptr_t)_tr_dict_getv(consumes, ck)))) {
#line 3281 "src/mir.tr"
                    _tr_str_release(cname);
                    List_TrStr_free(arg_uses);
                    _tr_str_release(ck);
                    return true;
                }
                _tr_str_release(ck);
            }
#line 3282 "src/mir.tr"
            if (_mir_expr_consumes_name(arg, nm, consumes)) {
#line 3282 "src/mir.tr"
                _tr_str_release(cname);
                List_TrStr_free(arg_uses);
                return true;
            }
#line 3283 "src/mir.tr"
            ai = (ai + 1LL);
            List_TrStr_free(arg_uses);
        }
#line 3284 "src/mir.tr"
        _tr_str_release(cname);
        return false;
    } else if (_t2921.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2921.data.EMethodCall.obj;
__auto_type m = _t2921.data.EMethodCall.method;
__auto_type args = _t2921.data.EMethodCall.args;
#line 3286 "src/mir.tr"
        if (((((((_tr_str_eqv((m), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("extend", 6LL))))) {
#line 3287 "src/mir.tr"
            long long ai = 0LL;
#line 3288 "src/mir.tr"
            while ((ai < args->len)) {
#line 3289 "src/mir.tr"
                List_TrStr* au = (void*)List_TrStr_new();
#line 3290 "src/mir.tr"
                collect_uses_ex(((HirExpr*)List_ptr_get(args, ai)), au, true);
#line 3291 "src/mir.tr"
                if (set_contains(au, nm)) {
#line 3291 "src/mir.tr"
                    List_TrStr_free(au);
                    return true;
                }
#line 3292 "src/mir.tr"
                ai = (ai + 1LL);
                List_TrStr_free(au);
            }
        }
#line 3293 "src/mir.tr"
        if (_mir_expr_consumes_name(obj, nm, consumes)) {
#line 3293 "src/mir.tr"
            return true;
        }
#line 3294 "src/mir.tr"
        long long aj = 0LL;
#line 3295 "src/mir.tr"
        while ((aj < args->len)) {
#line 3296 "src/mir.tr"
            if (_mir_expr_consumes_name(((HirExpr*)List_ptr_get(args, aj)), nm, consumes)) {
#line 3296 "src/mir.tr"
                return true;
            }
#line 3297 "src/mir.tr"
            aj = (aj + 1LL);
        }
#line 3298 "src/mir.tr"
        return false;
    } else if (_t2921.tag == HirExpr_EClosure) {
        __auto_type caps = _t2921.data.EClosure.captures;
#line 3300 "src/mir.tr"
        long long ci = 0LL;
#line 3301 "src/mir.tr"
        while ((ci < caps->len)) {
#line 3302 "src/mir.tr"
            if (_tr_str_eqv((((HirParam*)List_ptr_get(caps, ci))->name), (nm))) {
#line 3302 "src/mir.tr"
                return true;
            }
#line 3303 "src/mir.tr"
            ci = (ci + 1LL);
        }
#line 3304 "src/mir.tr"
        return false;
    } else if (_t2921.tag == HirExpr_EList) {
        __auto_type items = _t2921.data.EList.items;
#line 3306 "src/mir.tr"
        long long i = 0LL;
#line 3307 "src/mir.tr"
        while ((i < items->len)) {
#line 3308 "src/mir.tr"
            List_TrStr* iu = (void*)List_TrStr_new();
#line 3309 "src/mir.tr"
            collect_uses_ex(((HirExpr*)List_ptr_get(items, i)), iu, true);
#line 3310 "src/mir.tr"
            if (set_contains(iu, nm)) {
#line 3310 "src/mir.tr"
                List_TrStr_free(iu);
                return true;
            }
#line 3311 "src/mir.tr"
            i = (i + 1LL);
            List_TrStr_free(iu);
        }
#line 3312 "src/mir.tr"
        return false;
    } else if (_t2921.tag == HirExpr_ESet) {
        __auto_type items = _t2921.data.ESet.items;
#line 3314 "src/mir.tr"
        long long i = 0LL;
#line 3315 "src/mir.tr"
        while ((i < items->len)) {
#line 3316 "src/mir.tr"
            List_TrStr* iu = (void*)List_TrStr_new();
#line 3317 "src/mir.tr"
            collect_uses_ex(((HirExpr*)List_ptr_get(items, i)), iu, true);
#line 3318 "src/mir.tr"
            if (set_contains(iu, nm)) {
#line 3318 "src/mir.tr"
                List_TrStr_free(iu);
                return true;
            }
#line 3319 "src/mir.tr"
            i = (i + 1LL);
            List_TrStr_free(iu);
        }
#line 3320 "src/mir.tr"
        return false;
    } else if (_t2921.tag == HirExpr_ETuple) {
        __auto_type items = _t2921.data.ETuple.items;
#line 3322 "src/mir.tr"
        long long i = 0LL;
#line 3323 "src/mir.tr"
        while ((i < items->len)) {
#line 3324 "src/mir.tr"
            List_TrStr* iu = (void*)List_TrStr_new();
#line 3325 "src/mir.tr"
            collect_uses_ex(((HirExpr*)List_ptr_get(items, i)), iu, true);
#line 3326 "src/mir.tr"
            if (set_contains(iu, nm)) {
#line 3326 "src/mir.tr"
                List_TrStr_free(iu);
                return true;
            }
#line 3327 "src/mir.tr"
            i = (i + 1LL);
            List_TrStr_free(iu);
        }
#line 3328 "src/mir.tr"
        return false;
    } else if (_t2921.tag == HirExpr_EDict) {
        __auto_type ks = _t2921.data.EDict.keys;
__auto_type vs = _t2921.data.EDict.vals;
#line 3330 "src/mir.tr"
        long long i = 0LL;
#line 3331 "src/mir.tr"
        while ((i < ks->len)) {
#line 3332 "src/mir.tr"
            List_TrStr* ku = (void*)List_TrStr_new();
#line 3333 "src/mir.tr"
            collect_uses_ex(((HirExpr*)List_ptr_get(ks, i)), ku, true);
#line 3334 "src/mir.tr"
            if (set_contains(ku, nm)) {
#line 3334 "src/mir.tr"
                List_TrStr_free(ku);
                return true;
            }
#line 3335 "src/mir.tr"
            i = (i + 1LL);
            List_TrStr_free(ku);
        }
#line 3336 "src/mir.tr"
        long long j = 0LL;
#line 3337 "src/mir.tr"
        while ((j < vs->len)) {
#line 3338 "src/mir.tr"
            List_TrStr* vu = (void*)List_TrStr_new();
#line 3339 "src/mir.tr"
            collect_uses_ex(((HirExpr*)List_ptr_get(vs, j)), vu, true);
#line 3340 "src/mir.tr"
            if (set_contains(vu, nm)) {
#line 3340 "src/mir.tr"
                List_TrStr_free(vu);
                return true;
            }
#line 3341 "src/mir.tr"
            j = (j + 1LL);
            List_TrStr_free(vu);
        }
#line 3342 "src/mir.tr"
        return false;
    } else if (_t2921.tag == HirExpr_EBinOp) {
        __auto_type l = _t2921.data.EBinOp.left;
__auto_type r = _t2921.data.EBinOp.right;
#line 3344 "src/mir.tr"
        return (_mir_expr_consumes_name(l, nm, consumes) || _mir_expr_consumes_name(r, nm, consumes));
    } else if (_t2921.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2921.data.EUnaryOp.expr;
        return _mir_expr_consumes_name(x, nm, consumes);
    } else if (_t2921.tag == HirExpr_EIfElse) {
        __auto_type c = _t2921.data.EIfElse.cond;
__auto_type t = _t2921.data.EIfElse.then_e;
__auto_type f = _t2921.data.EIfElse.else_e;
#line 3347 "src/mir.tr"
        return ((_mir_expr_consumes_name(c, nm, consumes) || _mir_expr_consumes_name(t, nm, consumes)) || _mir_expr_consumes_name(f, nm, consumes));
    } else if (1) {
        __auto_type _ = _t2921;
        return false;
    }
}

__attribute__((hot)) bool _mir_fn_consumes_param(MirFunction* f, TrStr pname, TrMap* consumes) {
#line 3351 "src/mir.tr"
    long long bi = 0LL;
#line 3352 "src/mir.tr"
    while ((bi < f->blocks->len)) {
#line 3353 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(f->blocks, bi));
#line 3354 "src/mir.tr"
        long long si = 0LL;
#line 3355 "src/mir.tr"
        while ((si < blk->stmts->len)) {
#line 3356 "src/mir.tr"
            HirExpr* ev = ((HirExpr*)(intptr_t)(0LL));
#line 3357 "src/mir.tr"
            __auto_type _t2931 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
            if (_t2931.tag == MirStmt_MDeclare) {
                __auto_type v = _t2931.data.MDeclare.value;
                ev = v;
            } else if (_t2931.tag == MirStmt_MAssign) {
                __auto_type v = _t2931.data.MAssign.value;
                ev = v;
            } else if (_t2931.tag == MirStmt_MEval) {
                __auto_type v = _t2931.data.MEval.value;
                ev = v;
            } else if (1) {
                __auto_type _ = _t2931;
                /* pass */
            }
#line 3362 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(ev)) != ((unsigned long long)(0LL)))) {
#line 3363 "src/mir.tr"
                if (_mir_expr_consumes_name(ev, pname, consumes)) {
#line 3363 "src/mir.tr"
                    return true;
                }
#line 3364 "src/mir.tr"
                List_TrStr* fr = (void*)List_TrStr_new();
#line 3365 "src/mir.tr"
                collect_frees(ev, fr);
#line 3366 "src/mir.tr"
                if (set_contains(fr, pname)) {
#line 3366 "src/mir.tr"
                    List_TrStr_free(fr);
                    return true;
                }
                List_TrStr_free(fr);
            }
#line 3367 "src/mir.tr"
            si = (si + 1LL);
        }
#line 3368 "src/mir.tr"
        __auto_type _t2933 = _TR_PTR_DEREF(blk->term);
        if (_t2933.tag == MirTerm_TReturn) {
            __auto_type rv = _t2933.data.TReturn.value;
#line 3370 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(rv)) != ((unsigned long long)(0LL)))) {
#line 3371 "src/mir.tr"
                List_TrStr* ru = (void*)List_TrStr_new();
#line 3372 "src/mir.tr"
                collect_uses_ex(rv, ru, true);
#line 3373 "src/mir.tr"
                if ((set_contains(ru, pname) && (!_mir_only_value_reads(rv, pname)))) {
#line 3373 "src/mir.tr"
                    List_TrStr_free(ru);
                    return true;
                }
                List_TrStr_free(ru);
            }
        } else if (_t2933.tag == MirTerm_TRaise) {
            __auto_type rv = _t2933.data.TRaise.value;
#line 3375 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(rv)) != ((unsigned long long)(0LL)))) {
#line 3376 "src/mir.tr"
                List_TrStr* ru = (void*)List_TrStr_new();
#line 3377 "src/mir.tr"
                collect_uses_ex(rv, ru, true);
#line 3378 "src/mir.tr"
                if (set_contains(ru, pname)) {
#line 3378 "src/mir.tr"
                    List_TrStr_free(ru);
                    return true;
                }
                List_TrStr_free(ru);
            }
        } else if (_t2933.tag == MirTerm_TBranch) {
            __auto_type c = _t2933.data.TBranch.cond;
#line 3380 "src/mir.tr"
            if (_mir_expr_consumes_name(c, pname, consumes)) {
#line 3380 "src/mir.tr"
                return true;
            }
        } else if (_t2933.tag == MirTerm_TUnwindBranch) {
            __auto_type u = _t2933.data.TUnwindBranch.expr;
#line 3382 "src/mir.tr"
            if (_mir_expr_consumes_name(u, pname, consumes)) {
#line 3382 "src/mir.tr"
                return true;
            }
        } else if (1) {
            __auto_type _ = _t2933;
            /* pass */
        }
#line 3384 "src/mir.tr"
        bi = (bi + 1LL);
    }
#line 3385 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool _mir_ret_expr_owned(HirExpr* e, TrMap* returns_owned) {
#line 3388 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 3388 "src/mir.tr"
        return true;
    }
#line 3389 "src/mir.tr"
    __auto_type _t2936 = _TR_PTR_DEREF(e);
    if (_t2936.tag == HirExpr_EIndex) {
        return false;
    } else if (_t2936.tag == HirExpr_EMethodCall) {
        __auto_type m = _t2936.data.EMethodCall.method;
#line 3392 "src/mir.tr"
        if (((_tr_str_eqv((m), (_tr_str_lit_len("get", 3LL))) || _tr_str_eqv((m), (_tr_str_lit_len("first", 5LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("last", 4LL))))) {
#line 3392 "src/mir.tr"
            return false;
        }
#line 3393 "src/mir.tr"
        return true;
    } else if (_t2936.tag == HirExpr_ECall) {
        __auto_type callee = _t2936.data.ECall.callee;
#line 3395 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(callee)) != ((unsigned long long)(0LL)))) {
#line 3396 "src/mir.tr"
            __auto_type _t2937 = _TR_PTR_DEREF(callee);
            if (_t2937.tag == HirExpr_EIdent) {
                __auto_type cn = _t2937.data.EIdent.name;
#line 3398 "src/mir.tr"
                if (_tr_dict_containsv(returns_owned, cn)) {
#line 3398 "src/mir.tr"
                    bool _trret248 = ((bool)(uintptr_t)_tr_dict_getv(returns_owned, cn));
                    return _trret248;
                }
            } else if (1) {
                __auto_type _ = _t2937;
                /* pass */
            }
        }
#line 3400 "src/mir.tr"
        return true;
    } else if (_t2936.tag == HirExpr_EIfElse) {
        __auto_type t = _t2936.data.EIfElse.then_e;
__auto_type f = _t2936.data.EIfElse.else_e;
#line 3402 "src/mir.tr"
        return (_mir_ret_expr_owned(t, returns_owned) && _mir_ret_expr_owned(f, returns_owned));
    } else if (1) {
        __auto_type _ = _t2936;
        return true;
    }
}

__attribute__((hot)) MirSummary* compute_mir_summaries(MirProgram* mp) {
#line 3406 "src/mir.tr"
    MirSummary* sum = MirSummary_init();
#line 3407 "src/mir.tr"
    long long fi = 0LL;
#line 3408 "src/mir.tr"
    while ((fi < mp->functions->len)) {
#line 3409 "src/mir.tr"
        MirFunction* f = ((MirFunction*)List_ptr_get(mp->functions, fi));
#line 3410 "src/mir.tr"
        _tr_dict_setv(sum->returns_owned, f->name, true);
#line 3411 "src/mir.tr"
        long long pi = 0LL;
#line 3412 "src/mir.tr"
        while ((pi < f->params->len)) {
#line 3413 "src/mir.tr"
            if (({ TrStr _cmpa_t2938 = (List_TrStr_get(f->params, pi)); TrStr _cmpb_t2939 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t2940 = !_tr_str_eqv(_cmpa_t2938, _cmpb_t2939); _tr_str_release(_cmpa_t2938); _cmpr_t2940; })) {
#line 3414 "src/mir.tr"
                ({ __auto_type _ord_t2941 = (_tr_strx_concatv((f->name), (_tr_str_lit_len("#", 1LL)))); TrStr _ord_t2942 = (({ TrStr _tr_cl = (_ord_t2941); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _tr_dict_setv(sum->consumes, _ord_t2942, false); _tr_str_release(_ord_t2942); });
            }
#line 3415 "src/mir.tr"
            pi = (pi + 1LL);
        }
#line 3416 "src/mir.tr"
        fi = (fi + 1LL);
    }
#line 3418 "src/mir.tr"
    bool changed = true;
#line 3419 "src/mir.tr"
    long long iter = 0LL;
#line 3420 "src/mir.tr"
    while ((changed && (iter < 8LL))) {
#line 3421 "src/mir.tr"
        changed = false;
#line 3422 "src/mir.tr"
        iter = (iter + 1LL);
#line 3423 "src/mir.tr"
        long long i = 0LL;
#line 3424 "src/mir.tr"
        while ((i < mp->functions->len)) {
#line 3425 "src/mir.tr"
            MirFunction* f = ((MirFunction*)List_ptr_get(mp->functions, i));
#line 3426 "src/mir.tr"
            long long pi = 0LL;
#line 3427 "src/mir.tr"
            while ((pi < f->params->len)) {
#line 3428 "src/mir.tr"
                TrStr pname = List_TrStr_get(f->params, pi);
#line 3429 "src/mir.tr"
                if ((!_tr_str_eqv((pname), (_tr_str_lit_len("self", 4LL))))) {
#line 3430 "src/mir.tr"
                    TrStr k = ({ __auto_type _ord_t2943 = (_tr_strx_concatv((f->name), (_tr_str_lit_len("#", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t2943); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 3431 "src/mir.tr"
                    if ((_tr_dict_containsv(sum->consumes, k) && (!((bool)(uintptr_t)_tr_dict_getv(sum->consumes, k))))) {
#line 3432 "src/mir.tr"
                        if (_mir_fn_consumes_param(f, pname, sum->consumes)) {
#line 3433 "src/mir.tr"
                            _tr_dict_setv(sum->consumes, k, true);
#line 3434 "src/mir.tr"
                            changed = true;
                        }
                    }
                    _tr_str_release(k);
                }
#line 3435 "src/mir.tr"
                pi = (pi + 1LL);
                _tr_str_release(pname);
            }
#line 3436 "src/mir.tr"
            i = (i + 1LL);
        }
    }
#line 3438 "src/mir.tr"
    bool rchanged = true;
#line 3439 "src/mir.tr"
    long long riter = 0LL;
#line 3440 "src/mir.tr"
    while ((rchanged && (riter < 8LL))) {
#line 3441 "src/mir.tr"
        rchanged = false;
#line 3442 "src/mir.tr"
        riter = (riter + 1LL);
#line 3443 "src/mir.tr"
        long long i = 0LL;
#line 3444 "src/mir.tr"
        while ((i < mp->functions->len)) {
#line 3445 "src/mir.tr"
            MirFunction* f = ((MirFunction*)List_ptr_get(mp->functions, i));
#line 3446 "src/mir.tr"
            if ((_tr_dict_containsv(sum->returns_owned, f->name) && ((bool)(uintptr_t)_tr_dict_getv(sum->returns_owned, f->name)))) {
#line 3447 "src/mir.tr"
                long long bi = 0LL;
#line 3448 "src/mir.tr"
                while ((bi < f->blocks->len)) {
#line 3449 "src/mir.tr"
                    __auto_type _t2944 = _TR_PTR_DEREF(((MirBlock*)List_ptr_get(f->blocks, bi))->term);
                    if (_t2944.tag == MirTerm_TReturn) {
                        __auto_type rv = _t2944.data.TReturn.value;
#line 3451 "src/mir.tr"
                        if ((!_mir_ret_expr_owned(rv, sum->returns_owned))) {
#line 3452 "src/mir.tr"
                            _tr_dict_setv(sum->returns_owned, f->name, false);
#line 3453 "src/mir.tr"
                            rchanged = true;
                        }
                    } else if (1) {
                        __auto_type _ = _t2944;
                        /* pass */
                    }
#line 3455 "src/mir.tr"
                    bi = (bi + 1LL);
                }
            }
#line 3456 "src/mir.tr"
            i = (i + 1LL);
        }
    }
#line 3458 "src/mir.tr"
    long long ti = 0LL;
#line 3459 "src/mir.tr"
    while ((ti < mp->functions->len)) {
#line 3460 "src/mir.tr"
        MirFunction* f = ((MirFunction*)List_ptr_get(mp->functions, ti));
#line 3461 "src/mir.tr"
        if ((_tr_dict_containsv(sum->returns_owned, f->name) && ((bool)(uintptr_t)_tr_dict_getv(sum->returns_owned, f->name)))) {
#line 3462 "src/mir.tr"
            sum->owned_ret_count = (sum->owned_ret_count + 1LL);
        }
#line 3463 "src/mir.tr"
        long long pi = 0LL;
#line 3464 "src/mir.tr"
        while ((pi < f->params->len)) {
#line 3465 "src/mir.tr"
            if (({ TrStr _cmpa_t2945 = (List_TrStr_get(f->params, pi)); TrStr _cmpb_t2946 = (_tr_str_lit_len("self", 4LL)); _Bool _cmpr_t2947 = !_tr_str_eqv(_cmpa_t2945, _cmpb_t2946); _tr_str_release(_cmpa_t2945); _cmpr_t2947; })) {
#line 3466 "src/mir.tr"
                TrStr k = ({ __auto_type _ord_t2948 = (_tr_strx_concatv((f->name), (_tr_str_lit_len("#", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t2948); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 3467 "src/mir.tr"
                sum->param_count = (sum->param_count + 1LL);
#line 3468 "src/mir.tr"
                if ((_tr_dict_containsv(sum->consumes, k) && ((bool)(uintptr_t)_tr_dict_getv(sum->consumes, k)))) {
#line 3469 "src/mir.tr"
                    sum->consumed_count = (sum->consumed_count + 1LL);
                } else {
#line 3471 "src/mir.tr"
                    sum->borrowed_count = (sum->borrowed_count + 1LL);
                }
                _tr_str_release(k);
            }
#line 3472 "src/mir.tr"
            pi = (pi + 1LL);
        }
#line 3473 "src/mir.tr"
        ti = (ti + 1LL);
    }
#line 3474 "src/mir.tr"
    return sum;
}

__attribute__((hot)) TrStr dump_mir(MirProgram* mp) {
#line 3477 "src/mir.tr"
    StringBuilder* sb = StringBuilder_init(65536LL);
#line 3478 "src/mir.tr"
    long long n_complete = 0LL;
#line 3479 "src/mir.tr"
    long long n_total = 0LL;
#line 3480 "src/mir.tr"
    long long n_non_total = 0LL;
#line 3481 "src/mir.tr"
    long long fi = 0LL;
#line 3482 "src/mir.tr"
    while ((fi < mp->functions->len)) {
#line 3483 "src/mir.tr"
        MirFunction* f = ((MirFunction*)List_ptr_get(mp->functions, fi));
#line 3484 "src/mir.tr"
        TrStr tag = _tr_str_lit_len(" [complete]", 11LL);
#line 3485 "src/mir.tr"
        if (f->complete) {
#line 3485 "src/mir.tr"
            n_complete = (n_complete + 1LL);
        } else {
#line 3486 "src/mir.tr"
            TrStr _strtmp_t2949 = _tr_str_lit_len(" [INCOMPLETE - falls back to HIR]", 33LL);
            _tr_str_release(tag);
            tag = _strtmp_t2949;
        }
#line 3487 "src/mir.tr"
        if (f->total) {
#line 3488 "src/mir.tr"
            n_total = (n_total + 1LL);
#line 3489 "src/mir.tr"
            ({ TrStr _ap_t2950 = (_tr_str_lit_len(" [total]", 8LL)); _tr_str_append(&tag, _ap_t2950); });
        } else {
#line 3491 "src/mir.tr"
            n_non_total = (n_non_total + 1LL);
#line 3492 "src/mir.tr"
            ({ TrStr _ap_t2951 = (_tr_str_lit_len(" [NON-TOTAL: ", 13LL)); TrStr _ap_t2952 = (f->non_total_reason); TrStr _ap_t2953 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&tag, _ap_t2951); _tr_str_append(&tag, _ap_t2952); _tr_str_append(&tag, _ap_t2953); });
        }
#line 3493 "src/mir.tr"
        if ((!_tr_str_eqv((f->unchecked), (_tr_str_lit_len("", 0LL))))) {
#line 3493 "src/mir.tr"
            ({ TrStr _ap_t2954 = (_tr_str_lit_len(" [UNCHECKED: ", 13LL)); TrStr _ap_t2955 = (f->unchecked); TrStr _ap_t2956 = (_tr_str_lit_len("]", 1LL)); _tr_str_append(&tag, _ap_t2954); _tr_str_append(&tag, _ap_t2955); _tr_str_append(&tag, _ap_t2956); });
        }
#line 3494 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len("fn ", 3LL));
#line 3495 "src/mir.tr"
        StringBuilder_append(sb, f->name);
#line 3496 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len("(", 1LL));
#line 3497 "src/mir.tr"
        ({ TrStr _sbt_t2957 = (_tr_str_wrap(_tr_int_to_str((long long)(f->params->len)))); StringBuilder_append(sb, _sbt_t2957); _tr_str_release(_sbt_t2957); });
#line 3498 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" params), ", 10LL));
#line 3499 "src/mir.tr"
        ({ TrStr _sbt_t2958 = (_tr_str_wrap(_tr_int_to_str((long long)(f->blocks->len)))); StringBuilder_append(sb, _sbt_t2958); _tr_str_release(_sbt_t2958); });
#line 3500 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" blocks", 7LL));
#line 3501 "src/mir.tr"
        StringBuilder_append(sb, tag);
#line 3502 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(":\n", 2LL));
#line 3503 "src/mir.tr"
        List_ptr* live = compute_liveness(f);
#line 3504 "src/mir.tr"
        List_ptr* drops = compute_drops(f, live);
#line 3505 "src/mir.tr"
        if ((f->borrows->len > 0LL)) {
#line 3506 "src/mir.tr"
            List_bool* outl = compute_borrow_outlives(f, live);
#line 3507 "src/mir.tr"
            long long ei = 0LL;
#line 3508 "src/mir.tr"
            while ((ei < f->borrows->len)) {
#line 3509 "src/mir.tr"
                BorrowEdge* ed = ((BorrowEdge*)List_ptr_get(f->borrows, ei));
#line 3510 "src/mir.tr"
                TrStr verdict = _tr_str_lit_len("NEEDS-EXTENSION", 15LL);
#line 3511 "src/mir.tr"
                if (List_bool_get(outl, ei)) {
#line 3511 "src/mir.tr"
                    TrStr _strtmp_t2964 = _tr_str_lit_len("PROVEN", 6LL);
                    _tr_str_release(verdict);
                    verdict = _strtmp_t2964;
                }
#line 3512 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len("  ; borrow ", 11LL));
#line 3513 "src/mir.tr"
                StringBuilder_append(sb, ed->borrower);
#line 3514 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len(" <- ", 4LL));
#line 3515 "src/mir.tr"
                StringBuilder_append(sb, ed->source);
#line 3516 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len(" : ", 3LL));
#line 3517 "src/mir.tr"
                StringBuilder_append(sb, verdict);
#line 3518 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len("\n", 1LL));
#line 3519 "src/mir.tr"
                ei = (ei + 1LL);
                _tr_str_release(verdict);
            }
            List_bool_free(outl);
        }
#line 3520 "src/mir.tr"
        long long bi = 0LL;
#line 3521 "src/mir.tr"
        while ((bi < f->blocks->len)) {
#line 3522 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(f->blocks, bi));
#line 3523 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("  bb", 4LL));
#line 3524 "src/mir.tr"
            ({ TrStr _sbt_t2965 = (_tr_str_wrap(_tr_int_to_str((long long)(blk->id)))); StringBuilder_append(sb, _sbt_t2965); _tr_str_release(_sbt_t2965); });
#line 3525 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len(":\n", 2LL));
#line 3526 "src/mir.tr"
            long long si = 0LL;
#line 3527 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 3528 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len("    ", 4LL));
#line 3529 "src/mir.tr"
                ({ TrStr _sbt_t2966 = (stmt_str(((MirStmt*)List_ptr_get(blk->stmts, si)))); StringBuilder_append(sb, _sbt_t2966); _tr_str_release(_sbt_t2966); });
#line 3530 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len("\n", 1LL));
#line 3531 "src/mir.tr"
                si = (si + 1LL);
            }
#line 3532 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("    ", 4LL));
#line 3533 "src/mir.tr"
            ({ TrStr _sbt_t2967 = (term_str(blk->term)); StringBuilder_append(sb, _sbt_t2967); _tr_str_release(_sbt_t2967); });
#line 3534 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\n    ; live_out ", 16LL));
#line 3535 "src/mir.tr"
            ({ TrStr _sbt_t2968 = (set_str(((LiveSet*)List_ptr_get(live, blk->id))->items)); StringBuilder_append(sb, _sbt_t2968); _tr_str_release(_sbt_t2968); });
#line 3536 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\n    ; drop ", 12LL));
#line 3537 "src/mir.tr"
            ({ TrStr _sbt_t2969 = (set_str(((LiveSet*)List_ptr_get(drops, blk->id))->items)); StringBuilder_append(sb, _sbt_t2969); _tr_str_release(_sbt_t2969); });
#line 3538 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\n", 1LL));
#line 3539 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 3540 "src/mir.tr"
        fi = (fi + 1LL);
        _tr_str_release(tag);
        List_ptr_free_obj(live, _trdrop_LiveSet);
        List_ptr_free_obj(drops, _trdrop_LiveSet);
    }
#line 3541 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len("; MIR summary: ", 15LL));
#line 3542 "src/mir.tr"
    ({ TrStr _sbt_t2970 = (_tr_str_wrap(_tr_int_to_str((long long)(mp->functions->len)))); StringBuilder_append(sb, _sbt_t2970); _tr_str_release(_sbt_t2970); });
#line 3543 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" functions, ", 12LL));
#line 3544 "src/mir.tr"
    ({ TrStr _sbt_t2971 = (_tr_str_wrap(_tr_int_to_str((long long)(n_complete)))); StringBuilder_append(sb, _sbt_t2971); _tr_str_release(_sbt_t2971); });
#line 3545 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" complete, ", 11LL));
#line 3546 "src/mir.tr"
    ({ TrStr _sbt_t2972 = (_tr_str_wrap(_tr_int_to_str((long long)(n_total)))); StringBuilder_append(sb, _sbt_t2972); _tr_str_release(_sbt_t2972); });
#line 3547 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" total, ", 8LL));
#line 3548 "src/mir.tr"
    ({ TrStr _sbt_t2973 = (_tr_str_wrap(_tr_int_to_str((long long)(n_non_total)))); StringBuilder_append(sb, _sbt_t2973); _tr_str_release(_sbt_t2973); });
#line 3549 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" non-total\n", 11LL));
#line 3550 "src/mir.tr"
    MirSummary* msum = compute_mir_summaries(mp);
#line 3551 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len("; MIR summaries: ", 17LL));
#line 3552 "src/mir.tr"
    ({ TrStr _sbt_t2974 = (_tr_str_wrap(_tr_int_to_str((long long)(msum->param_count)))); StringBuilder_append(sb, _sbt_t2974); _tr_str_release(_sbt_t2974); });
#line 3553 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" params (", 9LL));
#line 3554 "src/mir.tr"
    ({ TrStr _sbt_t2975 = (_tr_str_wrap(_tr_int_to_str((long long)(msum->borrowed_count)))); StringBuilder_append(sb, _sbt_t2975); _tr_str_release(_sbt_t2975); });
#line 3555 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" borrowed, ", 11LL));
#line 3556 "src/mir.tr"
    ({ TrStr _sbt_t2976 = (_tr_str_wrap(_tr_int_to_str((long long)(msum->consumed_count)))); StringBuilder_append(sb, _sbt_t2976); _tr_str_release(_sbt_t2976); });
#line 3557 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" consumed), ", 12LL));
#line 3558 "src/mir.tr"
    ({ TrStr _sbt_t2977 = (_tr_str_wrap(_tr_int_to_str((long long)(msum->owned_ret_count)))); StringBuilder_append(sb, _sbt_t2977); _tr_str_release(_sbt_t2977); });
#line 3559 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len("/", 1LL));
#line 3560 "src/mir.tr"
    ({ TrStr _sbt_t2978 = (_tr_str_wrap(_tr_int_to_str((long long)(mp->functions->len)))); StringBuilder_append(sb, _sbt_t2978); _tr_str_release(_sbt_t2978); });
#line 3561 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" returns-owned\n", 15LL));
#line 3562 "src/mir.tr"
    TrStr _trret249 = ({ StringObj* _uf_t2979 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t2979)); { if (_uf_t2979) { if (_uf_t2979->data) _tr_free(_uf_t2979->data); _tr_free(_uf_t2979); } } _wr; });
    _tr_obj_release(msum, _trdrop_MirSummary);
    StringBuilder__tr_fn_free(sb);
    return _trret249;
}

__attribute__((hot)) bool _is_scalar_tyname(TrStr tn) {
#line 3579 "src/mir.tr"
    if ((((((_tr_str_eqv((tn), (_tr_str_lit_len("", 0LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("int", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("i8", 2LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("i16", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("i32", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("i64", 3LL))))) {
#line 3579 "src/mir.tr"
        return true;
    }
#line 3580 "src/mir.tr"
    if (((((_tr_str_eqv((tn), (_tr_str_lit_len("uint", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("u8", 2LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("u16", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("u32", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("u64", 3LL))))) {
#line 3580 "src/mir.tr"
        return true;
    }
#line 3581 "src/mir.tr"
    if (((((_tr_str_eqv((tn), (_tr_str_lit_len("usize", 5LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("isize", 5LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("float", 5LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("f32", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("f64", 3LL))))) {
#line 3581 "src/mir.tr"
        return true;
    }
#line 3582 "src/mir.tr"
    if (((((_tr_str_eqv((tn), (_tr_str_lit_len("bool", 4LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("char", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("void", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("none", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("None", 4LL))))) {
#line 3582 "src/mir.tr"
        return true;
    }
#line 3583 "src/mir.tr"
    if (((((_tr_str_eqv((tn), (_tr_str_lit_len("Pointer", 7LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("Ptr", 3LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("FnPtr", 5LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("auto", 4LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("any", 3LL))))) {
#line 3583 "src/mir.tr"
        return true;
    }
#line 3584 "src/mir.tr"
    return false;
}

__attribute__((hot)) bool _is_rc_ty(AstType* ty) {
#line 3587 "src/mir.tr"
    if ((ty->is_borrow || ty->is_mut_borrow)) {
#line 3587 "src/mir.tr"
        return false;
    }
#line 3588 "src/mir.tr"
    return ({ TrStr _apt_t2980 = _tr_str_retain(ty->name); __auto_type _wr = ((!_is_scalar_tyname(_apt_t2980))); _tr_str_release(_apt_t2980); _wr; });
}

__attribute__((hot)) bool _is_raii_ty(AstType* ty) {
#line 3591 "src/mir.tr"
    TrStr tn = _tr_str_retain(ty->name);
#line 3592 "src/mir.tr"
    bool _trret250 = ((((((_tr_str_eqv((tn), (_tr_str_lit_len("MutexGuard", 10LL))) || _tr_str_eqv((tn), (_tr_str_lit_len("RwLockReadGuard", 15LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("RwLockWriteGuard", 16LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Shared", 6LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("Thread", 6LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("JoinHandle", 10LL)))) || _tr_str_eqv((tn), (_tr_str_lit_len("File", 4LL))));
    _tr_str_release(tn);
    return _trret250;
}

__attribute__((hot)) List_bool* _perceus_reachable(MirFunction* mf) {
#line 3635 "src/mir.tr"
    long long n = mf->blocks->len;
#line 3636 "src/mir.tr"
    List_bool* reach = (void*)List_bool_new();
#line 3637 "src/mir.tr"
    long long i = 0LL;
#line 3638 "src/mir.tr"
    if (reach->len == 0 && (long long)(i) == 0 && (long long)(n) >= 0 && (long long)(n) <= 1000000000LL) {
        size_t _zf_t2981 = (size_t)(n);
        if (_zf_t2981 > 0) {
            if (reach->data) free(reach->data);
            reach->data = (_Bool*)calloc(_zf_t2981, sizeof(_Bool));
            reach->capacity = _zf_t2981;
            reach->len = _zf_t2981;
        }
        i = (long long)_zf_t2981;
    } else {
        while ((i < n)) {
#line 3639 "src/mir.tr"
            List_bool_append(reach, false);
#line 3640 "src/mir.tr"
            i = (i + 1LL);
        }
    }
#line 3641 "src/mir.tr"
    if ((n == 0LL)) {
#line 3641 "src/mir.tr"
        return reach;
    }
#line 3642 "src/mir.tr"
    List_bool_set(reach, 0LL, true);
#line 3643 "src/mir.tr"
    List_i64* work = (void*)List_i64_new();
#line 3644 "src/mir.tr"
    List_i64_append(work, 0LL);
#line 3645 "src/mir.tr"
    while ((work->len > 0LL)) {
#line 3646 "src/mir.tr"
        long long b = List_i64_get(work, (work->len - 1LL));
#line 3647 "src/mir.tr"
        List_i64_pop(work);
#line 3648 "src/mir.tr"
        List_i64* sl = (void*)List_i64_new();
#line 3649 "src/mir.tr"
        block_succs(((MirBlock*)List_ptr_get(mf->blocks, b)), sl);
#line 3650 "src/mir.tr"
        long long si = 0LL;
#line 3651 "src/mir.tr"
        while ((si < sl->len)) {
#line 3652 "src/mir.tr"
            long long nx = List_i64_get(sl, si);
#line 3653 "src/mir.tr"
            if ((((nx >= 0LL) && (nx < n)) && (!List_bool_get(reach, nx)))) {
#line 3654 "src/mir.tr"
                List_bool_set(reach, nx, true);
#line 3655 "src/mir.tr"
                List_i64_append(work, nx);
            }
#line 3656 "src/mir.tr"
            si = (si + 1LL);
        }
        List_i64_free(sl);
    }
#line 3657 "src/mir.tr"
    List_i64_free(work);
    return reach;
}

__attribute__((hot)) bool _is_storing_method(TrStr m) {
#line 3660 "src/mir.tr"
    return (((((((_tr_str_eqv((m), (_tr_str_lit_len("push", 4LL))) || _tr_str_eqv((m), (_tr_str_lit_len("append", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("insert", 6LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("set", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("put", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("add", 3LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("send", 4LL)))) || _tr_str_eqv((m), (_tr_str_lit_len("spawn", 5LL))));
}

__attribute__((hot)) void _perceus_expr_uses(HirExpr* e, MirSummary* sum, LiveSet* rc_places, List_TrStr* consumed, List_TrStr* borrowed) {
#line 3666 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 3666 "src/mir.tr"
        return;
    }
#line 3667 "src/mir.tr"
    __auto_type _t2984 = _TR_PTR_DEREF(e);
    if (_t2984.tag == HirExpr_EIdent) {
        __auto_type nm = _t2984.data.EIdent.name;
#line 3669 "src/mir.tr"
        if (LiveSet_has(rc_places, nm)) {
#line 3669 "src/mir.tr"
            set_add(borrowed, nm);
        }
    } else if (_t2984.tag == HirExpr_EBinOp) {
        __auto_type l = _t2984.data.EBinOp.left;
__auto_type r = _t2984.data.EBinOp.right;
#line 3671 "src/mir.tr"
        _perceus_expr_uses(l, sum, rc_places, consumed, borrowed);
#line 3672 "src/mir.tr"
        _perceus_expr_uses(r, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_EUnaryOp) {
        __auto_type x = _t2984.data.EUnaryOp.expr;
#line 3674 "src/mir.tr"
        _perceus_expr_uses(x, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_ECall) {
        __auto_type callee = _t2984.data.ECall.callee;
__auto_type args = _t2984.data.ECall.args;
#line 3676 "src/mir.tr"
        TrStr cname = _tr_str_lit_len("", 0LL);
#line 3677 "src/mir.tr"
        if ((((unsigned long long)(intptr_t)(callee)) != ((unsigned long long)(0LL)))) {
#line 3678 "src/mir.tr"
            __auto_type _t2985 = _TR_PTR_DEREF(callee);
            if (_t2985.tag == HirExpr_EIdent) {
                __auto_type cn = _t2985.data.EIdent.name;
                TrStr _strtmp_t2986 = _tr_str_retain(cn);
                _tr_str_release(cname);
                cname = _strtmp_t2986;
            } else if (1) {
                __auto_type _ = _t2985;
                _perceus_expr_uses(callee, sum, rc_places, consumed, borrowed);
            }
        }
#line 3681 "src/mir.tr"
        long long ai = 0LL;
#line 3682 "src/mir.tr"
        while ((ai < args->len)) {
#line 3683 "src/mir.tr"
            HirExpr* a = ((HirExpr*)List_ptr_get(args, ai));
#line 3684 "src/mir.tr"
            bool is_cons = false;
#line 3685 "src/mir.tr"
            if ((!_tr_str_eqv((cname), (_tr_str_lit_len("", 0LL))))) {
#line 3686 "src/mir.tr"
                TrStr ck = ({ TrStr _tr_cl = (_tr_strx_concatv((cname), (_tr_str_lit_len("#", 1LL)))); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(ai)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; });
#line 3687 "src/mir.tr"
                if ((_tr_dict_containsv(sum->consumes, ck) && ((bool)(uintptr_t)_tr_dict_getv(sum->consumes, ck)))) {
#line 3687 "src/mir.tr"
                    is_cons = true;
                }
                _tr_str_release(ck);
            }
#line 3688 "src/mir.tr"
            if ((is_cons && (((unsigned long long)(intptr_t)(a)) != ((unsigned long long)(0LL))))) {
#line 3689 "src/mir.tr"
                __auto_type _t2987 = _TR_PTR_DEREF(a);
                if (_t2987.tag == HirExpr_EIdent) {
                    __auto_type anm = _t2987.data.EIdent.name;
#line 3691 "src/mir.tr"
                    if (LiveSet_has(rc_places, anm)) {
#line 3691 "src/mir.tr"
                        List_TrStr_append(consumed, anm);
                    }
                } else if (1) {
                    __auto_type _ = _t2987;
                    _perceus_expr_uses(a, sum, rc_places, consumed, borrowed);
                }
            } else {
#line 3694 "src/mir.tr"
                _perceus_expr_uses(a, sum, rc_places, consumed, borrowed);
            }
#line 3695 "src/mir.tr"
            ai = (ai + 1LL);
        }
        _tr_str_release(cname);
    } else if (_t2984.tag == HirExpr_EMethodCall) {
        __auto_type obj = _t2984.data.EMethodCall.obj;
__auto_type m = _t2984.data.EMethodCall.method;
__auto_type args = _t2984.data.EMethodCall.args;
#line 3697 "src/mir.tr"
        _perceus_expr_uses(obj, sum, rc_places, consumed, borrowed);
#line 3698 "src/mir.tr"
        bool stores = _is_storing_method(m);
#line 3699 "src/mir.tr"
        long long ai = 0LL;
#line 3700 "src/mir.tr"
        while ((ai < args->len)) {
#line 3701 "src/mir.tr"
            HirExpr* a = ((HirExpr*)List_ptr_get(args, ai));
#line 3702 "src/mir.tr"
            if ((stores && (((unsigned long long)(intptr_t)(a)) != ((unsigned long long)(0LL))))) {
#line 3703 "src/mir.tr"
                __auto_type _t2988 = _TR_PTR_DEREF(a);
                if (_t2988.tag == HirExpr_EIdent) {
                    __auto_type anm = _t2988.data.EIdent.name;
#line 3705 "src/mir.tr"
                    if (LiveSet_has(rc_places, anm)) {
#line 3705 "src/mir.tr"
                        List_TrStr_append(consumed, anm);
                    }
                } else if (1) {
                    __auto_type _ = _t2988;
                    _perceus_expr_uses(a, sum, rc_places, consumed, borrowed);
                }
            } else {
#line 3708 "src/mir.tr"
                _perceus_expr_uses(a, sum, rc_places, consumed, borrowed);
            }
#line 3709 "src/mir.tr"
            ai = (ai + 1LL);
        }
    } else if (_t2984.tag == HirExpr_ESuperMethodCall) {
        __auto_type args = _t2984.data.ESuperMethodCall.args;
#line 3711 "src/mir.tr"
        long long ai = 0LL;
#line 3712 "src/mir.tr"
        while ((ai < args->len)) {
#line 3713 "src/mir.tr"
            _perceus_expr_uses(((HirExpr*)List_ptr_get(args, ai)), sum, rc_places, consumed, borrowed);
#line 3714 "src/mir.tr"
            ai = (ai + 1LL);
        }
    } else if (_t2984.tag == HirExpr_EPropAccess) {
        __auto_type obj = _t2984.data.EPropAccess.obj;
#line 3716 "src/mir.tr"
        _perceus_expr_uses(obj, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_EIndex) {
        __auto_type obj = _t2984.data.EIndex.obj;
__auto_type idx = _t2984.data.EIndex._tr_v_index;
#line 3718 "src/mir.tr"
        _perceus_expr_uses(obj, sum, rc_places, consumed, borrowed);
#line 3719 "src/mir.tr"
        _perceus_expr_uses(idx, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_ECast) {
        __auto_type x = _t2984.data.ECast.expr;
#line 3721 "src/mir.tr"
        _perceus_expr_uses(x, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_EAwait) {
        __auto_type x = _t2984.data.EAwait.expr;
#line 3723 "src/mir.tr"
        _perceus_expr_uses(x, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_EAwaitTimeout) {
        __auto_type x = _t2984.data.EAwaitTimeout.expr;
__auto_type t = _t2984.data.EAwaitTimeout.timeout_ms;
#line 3725 "src/mir.tr"
        _perceus_expr_uses(x, sum, rc_places, consumed, borrowed);
#line 3726 "src/mir.tr"
        _perceus_expr_uses(t, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_ETryExpr) {
        __auto_type x = _t2984.data.ETryExpr.expr;
#line 3728 "src/mir.tr"
        _perceus_expr_uses(x, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_EYield) {
        __auto_type x = _t2984.data.EYield.expr;
#line 3730 "src/mir.tr"
        _perceus_expr_uses(x, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_EIfElse) {
        __auto_type c = _t2984.data.EIfElse.cond;
__auto_type t = _t2984.data.EIfElse.then_e;
__auto_type f = _t2984.data.EIfElse.else_e;
#line 3732 "src/mir.tr"
        _perceus_expr_uses(c, sum, rc_places, consumed, borrowed);
#line 3733 "src/mir.tr"
        _perceus_expr_uses(t, sum, rc_places, consumed, borrowed);
#line 3734 "src/mir.tr"
        _perceus_expr_uses(f, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_EFString) {
        __auto_type parts = _t2984.data.EFString.parts;
#line 3736 "src/mir.tr"
        long long i = 0LL;
#line 3737 "src/mir.tr"
        while ((i < parts->len)) {
#line 3738 "src/mir.tr"
            HirFStringPart* p = ((HirFStringPart*)List_ptr_get(parts, i));
#line 3739 "src/mir.tr"
            if (p->is_expr) {
#line 3739 "src/mir.tr"
                _perceus_expr_uses(p->expr, sum, rc_places, consumed, borrowed);
            }
#line 3740 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2984.tag == HirExpr_EList) {
        __auto_type items = _t2984.data.EList.items;
#line 3742 "src/mir.tr"
        long long i = 0LL;
#line 3743 "src/mir.tr"
        while ((i < items->len)) {
#line 3744 "src/mir.tr"
            HirExpr* it = ((HirExpr*)List_ptr_get(items, i));
#line 3745 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(it)) != ((unsigned long long)(0LL)))) {
#line 3746 "src/mir.tr"
                __auto_type _t2989 = _TR_PTR_DEREF(it);
                if (_t2989.tag == HirExpr_EIdent) {
                    __auto_type inm = _t2989.data.EIdent.name;
#line 3748 "src/mir.tr"
                    if (LiveSet_has(rc_places, inm)) {
#line 3748 "src/mir.tr"
                        List_TrStr_append(consumed, inm);
                    }
                } else if (1) {
                    __auto_type _ = _t2989;
                    _perceus_expr_uses(it, sum, rc_places, consumed, borrowed);
                }
            }
#line 3750 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2984.tag == HirExpr_ESet) {
        __auto_type items = _t2984.data.ESet.items;
#line 3752 "src/mir.tr"
        long long i = 0LL;
#line 3753 "src/mir.tr"
        while ((i < items->len)) {
#line 3754 "src/mir.tr"
            HirExpr* it = ((HirExpr*)List_ptr_get(items, i));
#line 3755 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(it)) != ((unsigned long long)(0LL)))) {
#line 3756 "src/mir.tr"
                __auto_type _t2990 = _TR_PTR_DEREF(it);
                if (_t2990.tag == HirExpr_EIdent) {
                    __auto_type inm = _t2990.data.EIdent.name;
#line 3758 "src/mir.tr"
                    if (LiveSet_has(rc_places, inm)) {
#line 3758 "src/mir.tr"
                        List_TrStr_append(consumed, inm);
                    }
                } else if (1) {
                    __auto_type _ = _t2990;
                    _perceus_expr_uses(it, sum, rc_places, consumed, borrowed);
                }
            }
#line 3760 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2984.tag == HirExpr_ETuple) {
        __auto_type items = _t2984.data.ETuple.items;
#line 3762 "src/mir.tr"
        long long i = 0LL;
#line 3763 "src/mir.tr"
        while ((i < items->len)) {
#line 3764 "src/mir.tr"
            HirExpr* it = ((HirExpr*)List_ptr_get(items, i));
#line 3765 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(it)) != ((unsigned long long)(0LL)))) {
#line 3766 "src/mir.tr"
                __auto_type _t2991 = _TR_PTR_DEREF(it);
                if (_t2991.tag == HirExpr_EIdent) {
                    __auto_type inm = _t2991.data.EIdent.name;
#line 3768 "src/mir.tr"
                    if (LiveSet_has(rc_places, inm)) {
#line 3768 "src/mir.tr"
                        List_TrStr_append(consumed, inm);
                    }
                } else if (1) {
                    __auto_type _ = _t2991;
                    _perceus_expr_uses(it, sum, rc_places, consumed, borrowed);
                }
            }
#line 3770 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2984.tag == HirExpr_EDict) {
        __auto_type ks = _t2984.data.EDict.keys;
__auto_type vs = _t2984.data.EDict.vals;
#line 3772 "src/mir.tr"
        long long i = 0LL;
#line 3773 "src/mir.tr"
        while ((i < ks->len)) {
#line 3774 "src/mir.tr"
            HirExpr* k = ((HirExpr*)List_ptr_get(ks, i));
#line 3775 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(k)) != ((unsigned long long)(0LL)))) {
#line 3776 "src/mir.tr"
                __auto_type _t2992 = _TR_PTR_DEREF(k);
                if (_t2992.tag == HirExpr_EIdent) {
                    __auto_type knm = _t2992.data.EIdent.name;
#line 3778 "src/mir.tr"
                    if (LiveSet_has(rc_places, knm)) {
#line 3778 "src/mir.tr"
                        List_TrStr_append(consumed, knm);
                    }
                } else if (1) {
                    __auto_type _ = _t2992;
                    _perceus_expr_uses(k, sum, rc_places, consumed, borrowed);
                }
            }
#line 3780 "src/mir.tr"
            i = (i + 1LL);
        }
#line 3781 "src/mir.tr"
        long long j = 0LL;
#line 3782 "src/mir.tr"
        while ((j < vs->len)) {
#line 3783 "src/mir.tr"
            HirExpr* v = ((HirExpr*)List_ptr_get(vs, j));
#line 3784 "src/mir.tr"
            if ((((unsigned long long)(intptr_t)(v)) != ((unsigned long long)(0LL)))) {
#line 3785 "src/mir.tr"
                __auto_type _t2993 = _TR_PTR_DEREF(v);
                if (_t2993.tag == HirExpr_EIdent) {
                    __auto_type vnm = _t2993.data.EIdent.name;
#line 3787 "src/mir.tr"
                    if (LiveSet_has(rc_places, vnm)) {
#line 3787 "src/mir.tr"
                        List_TrStr_append(consumed, vnm);
                    }
                } else if (1) {
                    __auto_type _ = _t2993;
                    _perceus_expr_uses(v, sum, rc_places, consumed, borrowed);
                }
            }
#line 3789 "src/mir.tr"
            j = (j + 1LL);
        }
    } else if (_t2984.tag == HirExpr_EClosure) {
        __auto_type ccaps = _t2984.data.EClosure.captures;
#line 3791 "src/mir.tr"
        long long i = 0LL;
#line 3792 "src/mir.tr"
        while ((i < ccaps->len)) {
#line 3793 "src/mir.tr"
            HirParam* cap = ((HirParam*)List_ptr_get(ccaps, i));
#line 3794 "src/mir.tr"
            if (({ TrStr _apt_t2994 = _tr_str_retain(cap->name); __auto_type _wr = (LiveSet_has(rc_places, _apt_t2994)); _tr_str_release(_apt_t2994); _wr; })) {
#line 3795 "src/mir.tr"
                if (cap->by_val) {
#line 3795 "src/mir.tr"
                    ({ TrStr _apt_t2995 = _tr_str_retain(cap->name); List_TrStr_append(consumed, _apt_t2995); _tr_str_release(_apt_t2995); });
                } else {
#line 3796 "src/mir.tr"
                    ({ TrStr _apt_t2996 = _tr_str_retain(cap->name); set_add(borrowed, _apt_t2996); _tr_str_release(_apt_t2996); });
                }
            }
#line 3797 "src/mir.tr"
            i = (i + 1LL);
        }
    } else if (_t2984.tag == HirExpr_ESlice) {
        __auto_type s = _t2984.data.ESlice.start;
__auto_type e2 = _t2984.data.ESlice.stop;
__auto_type st = _t2984.data.ESlice.step;
#line 3799 "src/mir.tr"
        _perceus_expr_uses(s, sum, rc_places, consumed, borrowed);
#line 3800 "src/mir.tr"
        _perceus_expr_uses(e2, sum, rc_places, consumed, borrowed);
#line 3801 "src/mir.tr"
        _perceus_expr_uses(st, sum, rc_places, consumed, borrowed);
    } else if (_t2984.tag == HirExpr_ERange) {
        __auto_type s = _t2984.data.ERange.start;
__auto_type e2 = _t2984.data.ERange.end;
#line 3803 "src/mir.tr"
        _perceus_expr_uses(s, sum, rc_places, consumed, borrowed);
#line 3804 "src/mir.tr"
        _perceus_expr_uses(e2, sum, rc_places, consumed, borrowed);
    } else if (1) {
        __auto_type _ = _t2984;
        /* pass */
    }
}

__attribute__((hot)) void _perceus_val_uses(HirExpr* e, MirSummary* sum, LiveSet* rc_places, List_TrStr* consumed, List_TrStr* borrowed) {
#line 3810 "src/mir.tr"
    if ((((unsigned long long)(intptr_t)(e)) == ((unsigned long long)(0LL)))) {
#line 3810 "src/mir.tr"
        return;
    }
#line 3811 "src/mir.tr"
    __auto_type _t2997 = _TR_PTR_DEREF(e);
    if (_t2997.tag == HirExpr_EIdent) {
        __auto_type nm = _t2997.data.EIdent.name;
#line 3813 "src/mir.tr"
        if (LiveSet_has(rc_places, nm)) {
#line 3813 "src/mir.tr"
            List_TrStr_append(consumed, nm);
        }
    } else if (1) {
        __auto_type _ = _t2997;
#line 3815 "src/mir.tr"
        _perceus_expr_uses(e, sum, rc_places, consumed, borrowed);
    }
}

__attribute__((hot)) long long _perceus_find_edge_drop(PerceusFunction* pf, long long from_bb, long long to_bb) {
#line 3818 "src/mir.tr"
    long long i = 0LL;
#line 3819 "src/mir.tr"
    while ((i < pf->edge_drops->len)) {
#line 3820 "src/mir.tr"
        PerceusEdgeDrop* ed = ((PerceusEdgeDrop*)List_ptr_get(pf->edge_drops, i));
#line 3821 "src/mir.tr"
        if (((ed->from_bb == from_bb) && (ed->to_bb == to_bb))) {
#line 3821 "src/mir.tr"
            long long _trret251 = i;
            return _trret251;
        }
#line 3822 "src/mir.tr"
        i = (i + 1LL);
    }
#line 3823 "src/mir.tr"
    return (-1LL);
}

__attribute__((hot)) void _perceus_add_edge_drop(PerceusFunction* pf, long long from_bb, long long to_bb, bool is_err, TrStr place) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3826 "src/mir.tr"
    long long idx = _perceus_find_edge_drop(pf, from_bb, to_bb);
#line 3827 "src/mir.tr"
    if ((idx < 0LL)) {
#line 3828 "src/mir.tr"
        PerceusEdgeDrop* ed = ((PerceusEdgeDrop*)_tr_obj_alloc(sizeof(PerceusEdgeDrop)));
#line 3829 "src/mir.tr"
        ed->from_bb = from_bb;
#line 3830 "src/mir.tr"
        ed->to_bb = to_bb;
#line 3831 "src/mir.tr"
        ed->is_err_edge = is_err;
#line 3832 "src/mir.tr"
        { void* _cfn_t2999 = (void*)((void*)List_TrStr_new()); void* _cfo_t2999 = (void*)(ed->places); ed->places = (List_TrStr*)_cfn_t2999; _tr_ar_coll(_cfo_t2999, ({ static const _TrDropDesc _tdd_t2998 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t2998; })); }
#line 3833 "src/mir.tr"
        List_TrStr_append(ed->places, place);
#line 3834 "src/mir.tr"
        List_ptr_append(pf->edge_drops, _tr_obj_retain(ed));
#line 3835 "src/mir.tr"
        pf->n_edge_drops = (pf->n_edge_drops + 1LL);
#line 3836 "src/mir.tr"
        if (is_err) {
#line 3836 "src/mir.tr"
            pf->n_err_edge_drops = (pf->n_err_edge_drops + 1LL);
        }
        _tr_obj_release(ed, _trdrop_PerceusEdgeDrop);
    } else {
#line 3838 "src/mir.tr"
        PerceusEdgeDrop* ed2 = ((PerceusEdgeDrop*)List_ptr_get(pf->edge_drops, idx));
#line 3839 "src/mir.tr"
        if ((!set_contains(ed2->places, place))) {
#line 3840 "src/mir.tr"
            List_TrStr_append(ed2->places, place);
#line 3841 "src/mir.tr"
            pf->n_edge_drops = (pf->n_edge_drops + 1LL);
#line 3842 "src/mir.tr"
            if (ed2->is_err_edge) {
#line 3842 "src/mir.tr"
                pf->n_err_edge_drops = (pf->n_err_edge_drops + 1LL);
            }
        }
    }
}

__attribute__((hot)) PerceusFunction* perceus_insert_fn(MirFunction* mf, MirSummary* sum) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 3846 "src/mir.tr"
    PerceusFunction* pf = ((PerceusFunction*)_tr_obj_alloc(sizeof(PerceusFunction)));
#line 3847 "src/mir.tr"
    TrStr _sfo_t3000 = pf->name;
    pf->name = _tr_str_retain(mf->name);
    _tr_str_release(_sfo_t3000);
#line 3848 "src/mir.tr"
    pf->total = mf->total;
#line 3849 "src/mir.tr"
    TrStr _sfo_t3001 = pf->non_total_reason;
    pf->non_total_reason = _tr_str_retain(mf->non_total_reason);
    _tr_str_release(_sfo_t3001);
#line 3850 "src/mir.tr"
    { void* _cfn_t3003 = (void*)(((List_TrStr*)_tr_coll_retain(mf->params))); void* _cfo_t3003 = (void*)(pf->params); pf->params = (List_TrStr*)_cfn_t3003; _tr_ar_coll(_cfo_t3003, ({ static const _TrDropDesc _tdd_t3002 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t3002; })); }
#line 3851 "src/mir.tr"
    LiveSet* _cltmp_t3004 = LiveSet_init();
    _tr_obj_release(pf->borrowed_params, _trdrop_LiveSet);
    pf->borrowed_params = _cltmp_t3004;
#line 3852 "src/mir.tr"
    LiveSet* _cltmp_t3005 = LiveSet_init();
    _tr_obj_release(pf->consumed_params, _trdrop_LiveSet);
    pf->consumed_params = _cltmp_t3005;
#line 3853 "src/mir.tr"
    LiveSet* _cltmp_t3006 = LiveSet_init();
    _tr_obj_release(pf->rc_places, _trdrop_LiveSet);
    pf->rc_places = _cltmp_t3006;
#line 3854 "src/mir.tr"
    LiveSet* _cltmp_t3007 = LiveSet_clone(mf->raii_pinned);
    _tr_obj_release(pf->raii_pinned, _trdrop_LiveSet);
    pf->raii_pinned = _cltmp_t3007;
#line 3855 "src/mir.tr"
    bool _up = LiveSet_union_in(pf->raii_pinned, mf->unsafe_pinned);
#line 3856 "src/mir.tr"
    { void* _cfn_t3010 = (void*)((void*)List_ptr_new()); void* _cfo_t3010 = (void*)(pf->blocks); pf->blocks = (List_ptr*)_cfn_t3010; _tr_ar_coll(_cfo_t3010, ({ static const _TrDropDesc _tdd_t3008 = {_TR_DK_OBJ, 0, _trdrop_PerceusBlock}; static const _TrDropDesc _tdd_t3009 = {_TR_DK_LIST_PTR, &_tdd_t3008, 0}; &_tdd_t3009; })); }
#line 3857 "src/mir.tr"
    { void* _cfn_t3013 = (void*)((void*)List_ptr_new()); void* _cfo_t3013 = (void*)(pf->edge_drops); pf->edge_drops = (List_ptr*)_cfn_t3013; _tr_ar_coll(_cfo_t3013, ({ static const _TrDropDesc _tdd_t3011 = {_TR_DK_OBJ, 0, _trdrop_PerceusEdgeDrop}; static const _TrDropDesc _tdd_t3012 = {_TR_DK_LIST_PTR, &_tdd_t3011, 0}; &_tdd_t3012; })); }
#line 3858 "src/mir.tr"
    pf->n_dups = 0LL;
#line 3859 "src/mir.tr"
    pf->n_drops = 0LL;
#line 3860 "src/mir.tr"
    pf->n_edge_drops = 0LL;
#line 3861 "src/mir.tr"
    pf->n_err_edge_drops = 0LL;
#line 3862 "src/mir.tr"
    pf->n_last_use_moves = 0LL;
#line 3863 "src/mir.tr"
    { void* _cfn_t3015 = (void*)((void*)List_TrStr_new()); void* _cfo_t3015 = (void*)(pf->violations); pf->violations = (List_TrStr*)_cfn_t3015; _tr_ar_coll(_cfo_t3015, ({ static const _TrDropDesc _tdd_t3014 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t3014; })); }
#line 3865 "src/mir.tr"
    long long n = mf->blocks->len;
#line 3866 "src/mir.tr"
    List_bool* reach = _perceus_reachable(mf);
#line 3869 "src/mir.tr"
    long long pi = 0LL;
#line 3870 "src/mir.tr"
    while ((pi < mf->params->len)) {
#line 3871 "src/mir.tr"
        TrStr pn = List_TrStr_get(mf->params, pi);
#line 3872 "src/mir.tr"
        bool is_rc = false;
#line 3873 "src/mir.tr"
        if (_tr_dict_containsv(mf->place_rc, pn)) {
#line 3873 "src/mir.tr"
            is_rc = ((bool)(uintptr_t)_tr_dict_getv(mf->place_rc, pn));
        }
#line 3874 "src/mir.tr"
        if (is_rc) {
#line 3875 "src/mir.tr"
            bool _a = LiveSet_add(pf->rc_places, pn);
#line 3876 "src/mir.tr"
            TrStr ck = ({ __auto_type _ord_t3017 = (_tr_strx_concatv((mf->name), (_tr_str_lit_len("#", 1LL)))); __auto_type _wr = (({ TrStr _tr_cl = (_ord_t3017); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(pi)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); _wr; });
#line 3877 "src/mir.tr"
            if ((((!_tr_str_eqv((pn), (_tr_str_lit_len("self", 4LL)))) && _tr_dict_containsv(sum->consumes, ck)) && ((bool)(uintptr_t)_tr_dict_getv(sum->consumes, ck)))) {
#line 3878 "src/mir.tr"
                bool _c = LiveSet_add(pf->consumed_params, pn);
            } else {
#line 3880 "src/mir.tr"
                bool _b = LiveSet_add(pf->borrowed_params, pn);
            }
            _tr_str_release(ck);
        }
#line 3881 "src/mir.tr"
        pi = (pi + 1LL);
        _tr_str_release(pn);
    }
#line 3883 "src/mir.tr"
    long long bi = 0LL;
#line 3884 "src/mir.tr"
    while ((bi < n)) {
#line 3885 "src/mir.tr"
        if (List_bool_get(reach, bi)) {
#line 3886 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 3887 "src/mir.tr"
            long long si = 0LL;
#line 3888 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 3889 "src/mir.tr"
                __auto_type _t3018 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
                if (_t3018.tag == MirStmt_MDeclare) {
                    __auto_type dn = _t3018.data.MDeclare.place;
__auto_type dv = _t3018.data.MDeclare.value;
#line 3891 "src/mir.tr"
                    bool drc = false;
#line 3892 "src/mir.tr"
                    if (_tr_dict_containsv(mf->place_rc, dn)) {
#line 3893 "src/mir.tr"
                        drc = ((bool)(uintptr_t)_tr_dict_getv(mf->place_rc, dn));
                    } else if ((((unsigned long long)(intptr_t)(dv)) != ((unsigned long long)(0LL)))) {
#line 3895 "src/mir.tr"
                        drc = _is_rc_ty(hir_expr_type(dv));
                    }
#line 3896 "src/mir.tr"
                    if (drc) {
#line 3897 "src/mir.tr"
                        bool _da = LiveSet_add(pf->rc_places, dn);
                    }
                } else if (1) {
                    __auto_type _ = _t3018;
                    /* pass */
                }
#line 3899 "src/mir.tr"
                si = (si + 1LL);
            }
        }
#line 3900 "src/mir.tr"
        bi = (bi + 1LL);
    }
#line 3903 "src/mir.tr"
    LiveSet* owned_rc = LiveSet_minus(pf->rc_places, pf->borrowed_params);
#line 3906 "src/mir.tr"
    List_ptr* uses = (void*)List_ptr_new();
#line 3907 "src/mir.tr"
    List_ptr* defs = (void*)List_ptr_new();
#line 3908 "src/mir.tr"
    List_ptr* live_in = (void*)List_ptr_new();
#line 3909 "src/mir.tr"
    List_ptr* live_out = (void*)List_ptr_new();
#line 3910 "src/mir.tr"
    bi = 0LL;
#line 3911 "src/mir.tr"
    while ((bi < n)) {
#line 3912 "src/mir.tr"
        LiveSet* u = LiveSet_init();
#line 3913 "src/mir.tr"
        LiveSet* d = LiveSet_init();
#line 3914 "src/mir.tr"
        if (List_bool_get(reach, bi)) {
#line 3915 "src/mir.tr"
            block_use_def_ex(((MirBlock*)List_ptr_get(mf->blocks, bi)), u->items, d->items, true);
#line 3916 "src/mir.tr"
            LiveSet_retain_common(u, owned_rc);
#line 3917 "src/mir.tr"
            LiveSet_retain_common(d, owned_rc);
        }
#line 3918 "src/mir.tr"
        List_ptr_append(uses, _tr_obj_retain(u));
#line 3919 "src/mir.tr"
        List_ptr_append(defs, _tr_obj_retain(d));
#line 3920 "src/mir.tr"
        List_ptr_append(live_in, LiveSet_init());
#line 3921 "src/mir.tr"
        List_ptr_append(live_out, LiveSet_init());
#line 3922 "src/mir.tr"
        bi = (bi + 1LL);
        _tr_obj_release(u, _trdrop_LiveSet);
        _tr_obj_release(d, _trdrop_LiveSet);
    }
#line 3923 "src/mir.tr"
    bool lchanged = true;
#line 3924 "src/mir.tr"
    while (lchanged) {
#line 3925 "src/mir.tr"
        lchanged = false;
#line 3926 "src/mir.tr"
        long long b = (n - 1LL);
#line 3927 "src/mir.tr"
        while ((b >= 0LL)) {
#line 3928 "src/mir.tr"
            if (List_bool_get(reach, b)) {
#line 3929 "src/mir.tr"
                List_i64* sl = (void*)List_i64_new();
#line 3930 "src/mir.tr"
                block_succs(((MirBlock*)List_ptr_get(mf->blocks, b)), sl);
#line 3931 "src/mir.tr"
                long long si = 0LL;
#line 3932 "src/mir.tr"
                while ((si < sl->len)) {
#line 3933 "src/mir.tr"
                    long long s = List_i64_get(sl, si);
#line 3934 "src/mir.tr"
                    if ((((s >= 0LL) && (s < n)) && List_bool_get(reach, s))) {
#line 3935 "src/mir.tr"
                        if (({ __auto_type _ord_t3028 = (((LiveSet*)List_ptr_get(live_out, b))); __auto_type _ord_t3029 = (((LiveSet*)List_ptr_get(live_in, s))); __auto_type _wr = (LiveSet_union_in(_ord_t3028, _ord_t3029)); _wr; })) {
#line 3935 "src/mir.tr"
                            lchanged = true;
                        }
                    }
#line 3936 "src/mir.tr"
                    si = (si + 1LL);
                }
#line 3937 "src/mir.tr"
                if (({ __auto_type _ord_t3030 = (((LiveSet*)List_ptr_get(live_in, b))); __auto_type _ord_t3031 = (((LiveSet*)List_ptr_get(uses, b))); __auto_type _wr = (LiveSet_union_in(_ord_t3030, _ord_t3031)); _wr; })) {
#line 3937 "src/mir.tr"
                    lchanged = true;
                }
#line 3938 "src/mir.tr"
                if (({ __auto_type _ord_t3032 = (((LiveSet*)List_ptr_get(live_in, b))); __auto_type _ord_t3033 = (((LiveSet*)List_ptr_get(live_out, b))); __auto_type _ord_t3034 = (((LiveSet*)List_ptr_get(defs, b))); __auto_type _wr = (LiveSet_union_except(_ord_t3032, _ord_t3033, _ord_t3034)); _wr; })) {
#line 3938 "src/mir.tr"
                    lchanged = true;
                }
                List_i64_free(sl);
            }
#line 3939 "src/mir.tr"
            b = (b - 1LL);
        }
    }
#line 3942 "src/mir.tr"
    List_ptr* decls_in_blk = (void*)List_ptr_new();
#line 3943 "src/mir.tr"
    bi = 0LL;
#line 3944 "src/mir.tr"
    while ((bi < n)) {
#line 3945 "src/mir.tr"
        LiveSet* dd = LiveSet_init();
#line 3946 "src/mir.tr"
        if (List_bool_get(reach, bi)) {
#line 3947 "src/mir.tr"
            MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 3948 "src/mir.tr"
            long long si = 0LL;
#line 3949 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 3950 "src/mir.tr"
                __auto_type _t3037 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
                if (_t3037.tag == MirStmt_MDeclare) {
                    __auto_type dn = _t3037.data.MDeclare.place;
#line 3952 "src/mir.tr"
                    if (LiveSet_has(owned_rc, dn)) {
#line 3952 "src/mir.tr"
                        bool _x = LiveSet_add(dd, dn);
                    }
                } else if (_t3037.tag == MirStmt_MAssign) {
                    __auto_type an = _t3037.data.MAssign.place;
#line 3954 "src/mir.tr"
                    if (LiveSet_has(owned_rc, an)) {
#line 3954 "src/mir.tr"
                        bool _y = LiveSet_add(dd, an);
                    }
                } else if (1) {
                    __auto_type _ = _t3037;
                    /* pass */
                }
#line 3956 "src/mir.tr"
                si = (si + 1LL);
            }
        }
#line 3957 "src/mir.tr"
        List_ptr_append(decls_in_blk, _tr_obj_retain(dd));
#line 3958 "src/mir.tr"
        bi = (bi + 1LL);
        _tr_obj_release(dd, _trdrop_LiveSet);
    }
#line 3960 "src/mir.tr"
    List_ptr* must_in = (void*)List_ptr_new();
#line 3961 "src/mir.tr"
    List_bool* has_in = (void*)List_bool_new();
#line 3962 "src/mir.tr"
    List_bool* in_work = (void*)List_bool_new();
#line 3963 "src/mir.tr"
    bi = 0LL;
#line 3964 "src/mir.tr"
    while ((bi < n)) {
#line 3965 "src/mir.tr"
        List_ptr_append(must_in, LiveSet_init());
#line 3966 "src/mir.tr"
        List_bool_append(has_in, false);
#line 3967 "src/mir.tr"
        List_bool_append(in_work, false);
#line 3968 "src/mir.tr"
        bi = (bi + 1LL);
    }
#line 3969 "src/mir.tr"
    List_i64* mwork = (void*)List_i64_new();
#line 3970 "src/mir.tr"
    if ((n > 0LL)) {
#line 3971 "src/mir.tr"
        ({ __auto_type _ord_t3043 = (((LiveSet*)List_ptr_get(must_in, 0LL))); __auto_type _ord_t3044 = (pf->consumed_params); LiveSet_set_to(_ord_t3043, _ord_t3044); });
#line 3972 "src/mir.tr"
        List_bool_set(has_in, 0LL, true);
#line 3973 "src/mir.tr"
        List_bool_set(in_work, 0LL, true);
#line 3974 "src/mir.tr"
        List_i64_append(mwork, 0LL);
    }
#line 3975 "src/mir.tr"
    long long mw_head = 0LL;
#line 3976 "src/mir.tr"
    while ((mw_head < mwork->len)) {
#line 3977 "src/mir.tr"
        long long b = List_i64_get(mwork, mw_head);
#line 3978 "src/mir.tr"
        mw_head = (mw_head + 1LL);
#line 3979 "src/mir.tr"
        List_bool_set(in_work, b, false);
#line 3980 "src/mir.tr"
        LiveSet* cur_out = LiveSet_clone(((LiveSet*)List_ptr_get(must_in, b)));
#line 3981 "src/mir.tr"
        bool _uo = LiveSet_union_in(cur_out, ((LiveSet*)List_ptr_get(decls_in_blk, b)));
#line 3982 "src/mir.tr"
        List_i64* sl = (void*)List_i64_new();
#line 3983 "src/mir.tr"
        block_succs(((MirBlock*)List_ptr_get(mf->blocks, b)), sl);
#line 3984 "src/mir.tr"
        long long si = 0LL;
#line 3985 "src/mir.tr"
        while ((si < sl->len)) {
#line 3986 "src/mir.tr"
            long long sc = List_i64_get(sl, si);
#line 3987 "src/mir.tr"
            if ((((sc >= 0LL) && (sc < n)) && List_bool_get(reach, sc))) {
#line 3988 "src/mir.tr"
                bool s_changed = false;
#line 3989 "src/mir.tr"
                if ((!List_bool_get(has_in, sc))) {
#line 3990 "src/mir.tr"
                    LiveSet_set_to(((LiveSet*)List_ptr_get(must_in, sc)), cur_out);
#line 3991 "src/mir.tr"
                    List_bool_set(has_in, sc, true);
#line 3992 "src/mir.tr"
                    s_changed = true;
                } else {
#line 3994 "src/mir.tr"
                    long long before_len = ((LiveSet*)List_ptr_get(must_in, sc))->items->len;
#line 3995 "src/mir.tr"
                    LiveSet_retain_common(((LiveSet*)List_ptr_get(must_in, sc)), cur_out);
#line 3996 "src/mir.tr"
                    if ((((LiveSet*)List_ptr_get(must_in, sc))->items->len != before_len)) {
#line 3996 "src/mir.tr"
                        s_changed = true;
                    }
                }
#line 3997 "src/mir.tr"
                if ((s_changed && (!List_bool_get(in_work, sc)))) {
#line 3998 "src/mir.tr"
                    List_bool_set(in_work, sc, true);
#line 3999 "src/mir.tr"
                    List_i64_append(mwork, sc);
                }
            }
#line 4000 "src/mir.tr"
            si = (si + 1LL);
        }
        List_i64_free(sl);
        _tr_obj_release(cur_out, _trdrop_LiveSet);
    }
#line 4005 "src/mir.tr"
    List_ptr* req_in = (void*)List_ptr_new();
#line 4006 "src/mir.tr"
    bi = 0LL;
#line 4007 "src/mir.tr"
    while ((bi < n)) {
#line 4008 "src/mir.tr"
        if ((bi == 0LL)) {
#line 4009 "src/mir.tr"
            List_ptr_append(req_in, LiveSet_clone(pf->consumed_params));
        } else if (List_bool_get(reach, bi)) {
#line 4011 "src/mir.tr"
            LiveSet* rq = LiveSet_clone(((LiveSet*)List_ptr_get(live_in, bi)));
#line 4012 "src/mir.tr"
            LiveSet_retain_common(rq, ((LiveSet*)List_ptr_get(must_in, bi)));
#line 4013 "src/mir.tr"
            List_ptr_append(req_in, _tr_obj_retain(rq));
            _tr_obj_release(rq, _trdrop_LiveSet);
        } else {
#line 4015 "src/mir.tr"
            List_ptr_append(req_in, LiveSet_init());
        }
#line 4016 "src/mir.tr"
        bi = (bi + 1LL);
    }
#line 4019 "src/mir.tr"
    bi = 0LL;
#line 4020 "src/mir.tr"
    while ((bi < n)) {
#line 4021 "src/mir.tr"
        MirBlock* blk = ((MirBlock*)List_ptr_get(mf->blocks, bi));
#line 4022 "src/mir.tr"
        PerceusBlock* pblk = ((PerceusBlock*)_tr_obj_alloc(sizeof(PerceusBlock)));
#line 4023 "src/mir.tr"
        pblk->id = blk->id;
#line 4024 "src/mir.tr"
        { void* _cfn_t3049 = (void*)((void*)List_ptr_new()); void* _cfo_t3049 = (void*)(pblk->stmts); pblk->stmts = (List_ptr*)_cfn_t3049; _tr_ar_coll(_cfo_t3049, ({ static const _TrDropDesc _tdd_t3048 = {_TR_DK_LIST_PTR, 0, 0}; &_tdd_t3048; })); }
#line 4025 "src/mir.tr"
        pblk->term = blk->term;
#line 4027 "src/mir.tr"
        if ((!List_bool_get(reach, bi))) {
#line 4028 "src/mir.tr"
            List_ptr_append(pf->blocks, _tr_obj_retain(pblk));
#line 4029 "src/mir.tr"
            bi = (bi + 1LL);
#line 4030 "src/mir.tr"
            _tr_obj_release(pblk, _trdrop_PerceusBlock);
            continue;
        }
#line 4033 "src/mir.tr"
        List_ptr* avail_before = (void*)List_ptr_new();
#line 4034 "src/mir.tr"
        LiveSet* cur_av = LiveSet_clone(((LiveSet*)List_ptr_get(req_in, bi)));
#line 4035 "src/mir.tr"
        long long fsi = 0LL;
#line 4036 "src/mir.tr"
        while ((fsi < blk->stmts->len)) {
#line 4037 "src/mir.tr"
            List_ptr_append(avail_before, LiveSet_clone(cur_av));
#line 4038 "src/mir.tr"
            __auto_type _t3052 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, fsi)));
            if (_t3052.tag == MirStmt_MDeclare) {
                __auto_type dn = _t3052.data.MDeclare.place;
#line 4040 "src/mir.tr"
                if (LiveSet_has(owned_rc, dn)) {
#line 4040 "src/mir.tr"
                    bool _da2 = LiveSet_add(cur_av, dn);
                }
            } else if (_t3052.tag == MirStmt_MAssign) {
                __auto_type an = _t3052.data.MAssign.place;
#line 4042 "src/mir.tr"
                if (LiveSet_has(owned_rc, an)) {
#line 4042 "src/mir.tr"
                    bool _aa2 = LiveSet_add(cur_av, an);
                }
            } else if (1) {
                __auto_type _ = _t3052;
                /* pass */
            }
#line 4044 "src/mir.tr"
            fsi = (fsi + 1LL);
        }
#line 4045 "src/mir.tr"
        List_ptr_append(avail_before, LiveSet_clone(cur_av));
#line 4048 "src/mir.tr"
        List_i64* succs = (void*)List_i64_new();
#line 4049 "src/mir.tr"
        block_succs(blk, succs);
#line 4050 "src/mir.tr"
        LiveSet* out_needed = LiveSet_init();
#line 4051 "src/mir.tr"
        long long sci = 0LL;
#line 4052 "src/mir.tr"
        while ((sci < succs->len)) {
#line 4053 "src/mir.tr"
            long long sc = List_i64_get(succs, sci);
#line 4054 "src/mir.tr"
            if ((((sc >= 0LL) && (sc < n)) && List_bool_get(reach, sc))) {
#line 4055 "src/mir.tr"
                bool _uo2 = LiveSet_union_in(out_needed, ((LiveSet*)List_ptr_get(req_in, sc)));
            }
#line 4056 "src/mir.tr"
            sci = (sci + 1LL);
        }
#line 4059 "src/mir.tr"
        bool term_is_unwind = false;
#line 4060 "src/mir.tr"
        long long unwind_err_bb = (-1LL);
#line 4061 "src/mir.tr"
        __auto_type _t3054 = _TR_PTR_DEREF(blk->term);
        if (_t3054.tag == MirTerm_TUnwindBranch) {
            __auto_type eb = _t3054.data.TUnwindBranch.err_bb;
#line 4063 "src/mir.tr"
            term_is_unwind = true;
#line 4064 "src/mir.tr"
            unwind_err_bb = eb;
        } else if (1) {
            __auto_type _ = _t3054;
            /* pass */
        }
#line 4067 "src/mir.tr"
        sci = 0LL;
#line 4068 "src/mir.tr"
        while ((sci < succs->len)) {
#line 4069 "src/mir.tr"
            long long sc = List_i64_get(succs, sci);
#line 4070 "src/mir.tr"
            if ((((sc >= 0LL) && (sc < n)) && List_bool_get(reach, sc))) {
#line 4071 "src/mir.tr"
                LiveSet* diff = LiveSet_minus(out_needed, ((LiveSet*)List_ptr_get(req_in, sc)));
#line 4072 "src/mir.tr"
                bool is_err = (term_is_unwind && (sc == unwind_err_bb));
#line 4073 "src/mir.tr"
                long long di = 0LL;
#line 4074 "src/mir.tr"
                while ((di < diff->items->len)) {
#line 4075 "src/mir.tr"
                    ({ TrStr _at_t3055 = (List_TrStr_get(diff->items, di)); _perceus_add_edge_drop(pf, bi, sc, is_err, _at_t3055); _tr_str_release(_at_t3055); });
#line 4076 "src/mir.tr"
                    di = (di + 1LL);
                }
                _tr_obj_release(diff, _trdrop_LiveSet);
            }
#line 4077 "src/mir.tr"
            sci = (sci + 1LL);
        }
#line 4079 "src/mir.tr"
        LiveSet* live = LiveSet_clone(out_needed);
#line 4080 "src/mir.tr"
        List_ptr* rev = (void*)List_ptr_new();
#line 4083 "src/mir.tr"
        List_TrStr* t_cons = (void*)List_TrStr_new();
#line 4084 "src/mir.tr"
        List_TrStr* t_borr = (void*)List_TrStr_new();
#line 4085 "src/mir.tr"
        __auto_type _t3059 = _TR_PTR_DEREF(blk->term);
        if (_t3059.tag == MirTerm_TReturn) {
            __auto_type rv = _t3059.data.TReturn.value;
#line 4087 "src/mir.tr"
            _perceus_val_uses(rv, sum, pf->rc_places, t_cons, t_borr);
        } else if (_t3059.tag == MirTerm_TRaise) {
            __auto_type rv = _t3059.data.TRaise.value;
#line 4089 "src/mir.tr"
            _perceus_val_uses(rv, sum, pf->rc_places, t_cons, t_borr);
        } else if (_t3059.tag == MirTerm_TBranch) {
            __auto_type cond = _t3059.data.TBranch.cond;
#line 4091 "src/mir.tr"
            _perceus_expr_uses(cond, sum, pf->rc_places, t_cons, t_borr);
        } else if (_t3059.tag == MirTerm_TUnwindBranch) {
            __auto_type expr = _t3059.data.TUnwindBranch.expr;
#line 4093 "src/mir.tr"
            _perceus_expr_uses(expr, sum, pf->rc_places, t_cons, t_borr);
        } else if (1) {
            __auto_type _ = _t3059;
            /* pass */
        }
#line 4096 "src/mir.tr"
        long long tbi = 0LL;
#line 4097 "src/mir.tr"
        while ((tbi < t_borr->len)) {
#line 4098 "src/mir.tr"
            TrStr tb = List_TrStr_get(t_borr, tbi);
#line 4099 "src/mir.tr"
            if (((LiveSet_has(owned_rc, tb) && LiveSet_has(cur_av, tb)) && (!LiveSet_has(live, tb)))) {
#line 4100 "src/mir.tr"
                if ((succs->len > 0LL)) {
#line 4101 "src/mir.tr"
                    long long esci = 0LL;
#line 4102 "src/mir.tr"
                    while ((esci < succs->len)) {
#line 4103 "src/mir.tr"
                        long long esc = List_i64_get(succs, esci);
#line 4104 "src/mir.tr"
                        if ((((esc >= 0LL) && (esc < n)) && List_bool_get(reach, esc))) {
#line 4105 "src/mir.tr"
                            _perceus_add_edge_drop(pf, bi, esc, (term_is_unwind && (esc == unwind_err_bb)), tb);
                        }
#line 4106 "src/mir.tr"
                        esci = (esci + 1LL);
                    }
#line 4107 "src/mir.tr"
                    bool _tl = LiveSet_add(live, tb);
                } else if ((!set_contains(t_cons, tb))) {
#line 4109 "src/mir.tr"
                    List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDrop(tb)));
#line 4110 "src/mir.tr"
                    pf->n_drops = (pf->n_drops + 1LL);
#line 4111 "src/mir.tr"
                    bool _tl = LiveSet_add(live, tb);
                }
            }
#line 4112 "src/mir.tr"
            tbi = (tbi + 1LL);
            _tr_str_release(tb);
        }
#line 4114 "src/mir.tr"
        long long tci = (t_cons->len - 1LL);
#line 4115 "src/mir.tr"
        while ((tci >= 0LL)) {
#line 4116 "src/mir.tr"
            TrStr tc = List_TrStr_get(t_cons, tci);
#line 4117 "src/mir.tr"
            if (LiveSet_has(pf->borrowed_params, tc)) {
#line 4118 "src/mir.tr"
                List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDup(tc)));
#line 4119 "src/mir.tr"
                pf->n_dups = (pf->n_dups + 1LL);
            } else if ((LiveSet_has(owned_rc, tc) && LiveSet_has(cur_av, tc))) {
#line 4121 "src/mir.tr"
                if ((LiveSet_has(live, tc) || ((succs->len > 0LL) && set_contains(t_borr, tc)))) {
#line 4122 "src/mir.tr"
                    List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDup(tc)));
#line 4123 "src/mir.tr"
                    pf->n_dups = (pf->n_dups + 1LL);
                } else {
#line 4125 "src/mir.tr"
                    pf->n_last_use_moves = (pf->n_last_use_moves + 1LL);
#line 4126 "src/mir.tr"
                    bool _tl2 = LiveSet_add(live, tc);
                }
            }
#line 4127 "src/mir.tr"
            tci = (tci - 1LL);
            _tr_str_release(tc);
        }
#line 4130 "src/mir.tr"
        long long si = (blk->stmts->len - 1LL);
#line 4131 "src/mir.tr"
        while ((si >= 0LL)) {
#line 4132 "src/mir.tr"
            MirStmt* sp = ((MirStmt*)List_ptr_get(blk->stmts, si));
#line 4133 "src/mir.tr"
            LiveSet* av_pre = ((LiveSet*)List_ptr_get(avail_before, si));
#line 4134 "src/mir.tr"
            List_TrStr* s_cons = (void*)List_TrStr_new();
#line 4135 "src/mir.tr"
            List_TrStr* s_borr = (void*)List_TrStr_new();
#line 4136 "src/mir.tr"
            TrStr def_place = _tr_str_lit_len("", 0LL);
#line 4137 "src/mir.tr"
            bool is_assign_or_decl = false;
#line 4138 "src/mir.tr"
            __auto_type _t3062 = _TR_PTR_DEREF(sp);
            if (_t3062.tag == MirStmt_MDeclare) {
                __auto_type p = _t3062.data.MDeclare.place;
__auto_type val = _t3062.data.MDeclare.value;
#line 4140 "src/mir.tr"
                TrStr _strtmp_t3063 = _tr_str_retain(p);
                _tr_str_release(def_place);
                def_place = _strtmp_t3063;
#line 4141 "src/mir.tr"
                is_assign_or_decl = true;
#line 4142 "src/mir.tr"
                _perceus_val_uses(val, sum, pf->rc_places, s_cons, s_borr);
            } else if (_t3062.tag == MirStmt_MAssign) {
                __auto_type p = _t3062.data.MAssign.place;
__auto_type val = _t3062.data.MAssign.value;
#line 4144 "src/mir.tr"
                TrStr _strtmp_t3064 = _tr_str_retain(p);
                _tr_str_release(def_place);
                def_place = _strtmp_t3064;
#line 4145 "src/mir.tr"
                is_assign_or_decl = true;
#line 4146 "src/mir.tr"
                _perceus_val_uses(val, sum, pf->rc_places, s_cons, s_borr);
            } else if (_t3062.tag == MirStmt_MEval) {
                __auto_type val = _t3062.data.MEval.value;
#line 4148 "src/mir.tr"
                _perceus_expr_uses(val, sum, pf->rc_places, s_cons, s_borr);
            } else if (1) {
                __auto_type _ = _t3062;
                /* pass */
            }
#line 4151 "src/mir.tr"
            if ((is_assign_or_decl && LiveSet_has(owned_rc, def_place))) {
#line 4152 "src/mir.tr"
                if ((!LiveSet_has(live, def_place))) {
#line 4153 "src/mir.tr"
                    List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDrop(def_place)));
#line 4154 "src/mir.tr"
                    pf->n_drops = (pf->n_drops + 1LL);
                } else {
#line 4156 "src/mir.tr"
                    LiveSet__tr_fn_remove(live, def_place);
                }
            }
#line 4158 "src/mir.tr"
            List_TrStr* after_borr_drops = (void*)List_TrStr_new();
#line 4159 "src/mir.tr"
            long long bbi = 0LL;
#line 4160 "src/mir.tr"
            while ((bbi < s_borr->len)) {
#line 4161 "src/mir.tr"
                TrStr bn = List_TrStr_get(s_borr, bbi);
#line 4162 "src/mir.tr"
                if (((LiveSet_has(owned_rc, bn) && LiveSet_has(av_pre, bn)) && (!LiveSet_has(live, bn)))) {
#line 4163 "src/mir.tr"
                    if ((!(is_assign_or_decl && _tr_str_eqv((bn), (def_place))))) {
#line 4164 "src/mir.tr"
                        set_add(after_borr_drops, bn);
#line 4165 "src/mir.tr"
                        List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDrop(bn)));
#line 4166 "src/mir.tr"
                        pf->n_drops = (pf->n_drops + 1LL);
                    }
                }
#line 4167 "src/mir.tr"
                bbi = (bbi + 1LL);
                _tr_str_release(bn);
            }
#line 4169 "src/mir.tr"
            List_ptr_append(rev, sp);
#line 4171 "src/mir.tr"
            if (((is_assign_or_decl && LiveSet_has(owned_rc, def_place)) && LiveSet_has(av_pre, def_place))) {
#line 4172 "src/mir.tr"
                if ((!set_contains(s_cons, def_place))) {
#line 4173 "src/mir.tr"
                    if ((!set_contains(s_borr, def_place))) {
#line 4174 "src/mir.tr"
                        List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDrop(def_place)));
#line 4175 "src/mir.tr"
                        pf->n_drops = (pf->n_drops + 1LL);
#line 4176 "src/mir.tr"
                        bool _la = LiveSet_add(live, def_place);
                    } else {
#line 4178 "src/mir.tr"
                        bool _la2 = LiveSet_add(live, def_place);
                    }
                }
            }
#line 4180 "src/mir.tr"
            long long adi = 0LL;
#line 4181 "src/mir.tr"
            while ((adi < after_borr_drops->len)) {
#line 4182 "src/mir.tr"
                bool _la3 = ({ TrStr _at_t3066 = (List_TrStr_get(after_borr_drops, adi)); __auto_type _wr = (LiveSet_add(live, _at_t3066)); _tr_str_release(_at_t3066); _wr; });
#line 4183 "src/mir.tr"
                adi = (adi + 1LL);
            }
#line 4185 "src/mir.tr"
            long long sci2 = (s_cons->len - 1LL);
#line 4186 "src/mir.tr"
            while ((sci2 >= 0LL)) {
#line 4187 "src/mir.tr"
                TrStr cn = List_TrStr_get(s_cons, sci2);
#line 4188 "src/mir.tr"
                if (LiveSet_has(pf->borrowed_params, cn)) {
#line 4189 "src/mir.tr"
                    List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDup(cn)));
#line 4190 "src/mir.tr"
                    pf->n_dups = (pf->n_dups + 1LL);
                } else if ((LiveSet_has(owned_rc, cn) && LiveSet_has(av_pre, cn))) {
#line 4192 "src/mir.tr"
                    if ((LiveSet_has(live, cn) || set_contains(s_borr, cn))) {
#line 4193 "src/mir.tr"
                        List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDup(cn)));
#line 4194 "src/mir.tr"
                        pf->n_dups = (pf->n_dups + 1LL);
                    } else {
#line 4196 "src/mir.tr"
                        pf->n_last_use_moves = (pf->n_last_use_moves + 1LL);
#line 4197 "src/mir.tr"
                        bool _lc = LiveSet_add(live, cn);
                    }
                }
#line 4198 "src/mir.tr"
                sci2 = (sci2 - 1LL);
                _tr_str_release(cn);
            }
#line 4200 "src/mir.tr"
            si = (si - 1LL);
            List_TrStr_free(s_cons);
            List_TrStr_free(s_borr);
            _tr_str_release(def_place);
            List_TrStr_free(after_borr_drops);
        }
#line 4202 "src/mir.tr"
        LiveSet* entry_dead = LiveSet_minus(((LiveSet*)List_ptr_get(req_in, bi)), live);
#line 4203 "src/mir.tr"
        long long edi = 0LL;
#line 4204 "src/mir.tr"
        while ((edi < entry_dead->items->len)) {
#line 4205 "src/mir.tr"
            ({ TrStr _at_t3067 = (List_TrStr_get(entry_dead->items, edi)); List_ptr_append(rev, box_mirstmt(MirStmt_ctor_MDrop(_at_t3067))); _tr_str_release(_at_t3067); });
#line 4206 "src/mir.tr"
            pf->n_drops = (pf->n_drops + 1LL);
#line 4207 "src/mir.tr"
            edi = (edi + 1LL);
        }
#line 4209 "src/mir.tr"
        long long ri = (rev->len - 1LL);
#line 4210 "src/mir.tr"
        while ((ri >= 0LL)) {
#line 4211 "src/mir.tr"
            ({ __auto_type _ord_t3068 = (((MirStmt*)List_ptr_get(rev, ri))); List_ptr_append(pblk->stmts, _ord_t3068); });
#line 4212 "src/mir.tr"
            ri = (ri - 1LL);
        }
#line 4213 "src/mir.tr"
        List_ptr_append(pf->blocks, _tr_obj_retain(pblk));
#line 4214 "src/mir.tr"
        bi = (bi + 1LL);
        _tr_obj_release(pblk, _trdrop_PerceusBlock);
        List_ptr_free_obj(avail_before, _trdrop_LiveSet);
        _tr_obj_release(cur_av, _trdrop_LiveSet);
        List_i64_free(succs);
        _tr_obj_release(out_needed, _trdrop_LiveSet);
        _tr_obj_release(live, _trdrop_LiveSet);
        List_TrStr_free(t_cons);
        List_TrStr_free(t_borr);
        _tr_obj_release(entry_dead, _trdrop_LiveSet);
        List_ptr_free(rev);
    }
#line 4216 "src/mir.tr"
    List_bool_free(reach);
    _tr_obj_release(owned_rc, _trdrop_LiveSet);
    List_ptr_free_obj(uses, _trdrop_LiveSet);
    List_ptr_free_obj(defs, _trdrop_LiveSet);
    List_ptr_free_obj(live_in, _trdrop_LiveSet);
    List_ptr_free_obj(live_out, _trdrop_LiveSet);
    List_ptr_free_obj(decls_in_blk, _trdrop_LiveSet);
    List_ptr_free_obj(must_in, _trdrop_LiveSet);
    List_bool_free(has_in);
    List_bool_free(in_work);
    List_i64_free(mwork);
    List_ptr_free_obj(req_in, _trdrop_LiveSet);
    return pf;
}

__attribute__((hot)) bool _take_one_dup(List_TrStr* buf, TrStr name) {
#line 4219 "src/mir.tr"
    long long i = 0LL;
#line 4220 "src/mir.tr"
    while ((i < buf->len)) {
#line 4221 "src/mir.tr"
        if (({ TrStr _cmpa_t3069 = (List_TrStr_get(buf, i)); TrStr _cmpb_t3070 = (name); _Bool _cmpr_t3071 = _tr_str_eqv(_cmpa_t3069, _cmpb_t3070); _tr_str_release(_cmpa_t3069); _cmpr_t3071; })) {
#line 4222 "src/mir.tr"
            List_TrStr_set(buf, i, _tr_str_lit_len("", 0LL));
#line 4223 "src/mir.tr"
            return true;
        }
#line 4224 "src/mir.tr"
        i = (i + 1LL);
    }
#line 4225 "src/mir.tr"
    return false;
}

__attribute__((hot)) List_TrStr* verify_perceus_fn(PerceusFunction* pf, MirSummary* sum) {
#line 4229 "src/mir.tr"
    List_TrStr* errs = (void*)List_TrStr_new();
#line 4230 "src/mir.tr"
    if ((!pf->total)) {
#line 4231 "src/mir.tr"
        ({ TrStr _at_t3072 = (_tr_strx_concatv((_tr_str_lit_len("non-total: ", 11LL)), (pf->non_total_reason))); List_TrStr_append(errs, _at_t3072); _tr_str_release(_at_t3072); });
    }
#line 4232 "src/mir.tr"
    long long n = pf->blocks->len;
#line 4233 "src/mir.tr"
    if ((n == 0LL)) {
#line 4233 "src/mir.tr"
        return errs;
    }
#line 4235 "src/mir.tr"
    LiveSet* owned_rc = LiveSet_minus(pf->rc_places, pf->borrowed_params);
#line 4236 "src/mir.tr"
    List_bool* entry_seen = (void*)List_bool_new();
#line 4237 "src/mir.tr"
    List_ptr* entry_state = (void*)List_ptr_new();
#line 4238 "src/mir.tr"
    long long i = 0LL;
#line 4239 "src/mir.tr"
    while ((i < n)) {
#line 4240 "src/mir.tr"
        List_bool_append(entry_seen, false);
#line 4241 "src/mir.tr"
        List_ptr_append(entry_state, LiveSet_init());
#line 4242 "src/mir.tr"
        i = (i + 1LL);
    }
#line 4244 "src/mir.tr"
    List_bool_set(entry_seen, 0LL, true);
#line 4245 "src/mir.tr"
    ({ __auto_type _ord_t3076 = (((LiveSet*)List_ptr_get(entry_state, 0LL))); __auto_type _ord_t3077 = (pf->consumed_params); LiveSet_set_to(_ord_t3076, _ord_t3077); });
#line 4246 "src/mir.tr"
    List_i64* work = (void*)List_i64_new();
#line 4247 "src/mir.tr"
    List_i64_append(work, 0LL);
#line 4249 "src/mir.tr"
    while ((work->len > 0LL)) {
#line 4250 "src/mir.tr"
        long long bi = List_i64_get(work, (work->len - 1LL));
#line 4251 "src/mir.tr"
        List_i64_pop(work);
#line 4252 "src/mir.tr"
        PerceusBlock* blk = ((PerceusBlock*)List_ptr_get(pf->blocks, bi));
#line 4253 "src/mir.tr"
        LiveSet* st = LiveSet_clone(((LiveSet*)List_ptr_get(entry_state, bi)));
#line 4254 "src/mir.tr"
        List_TrStr* dup_buf = (void*)List_TrStr_new();
#line 4256 "src/mir.tr"
        long long si = 0LL;
#line 4257 "src/mir.tr"
        while ((si < blk->stmts->len)) {
#line 4258 "src/mir.tr"
            __auto_type _t3080 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
            if (_t3080.tag == MirStmt_MDup) {
                __auto_type p = _t3080.data.MDup.place;
#line 4260 "src/mir.tr"
                if ((LiveSet_has(owned_rc, p) && (!LiveSet_has(st, p)))) {
#line 4261 "src/mir.tr"
                    ({ TrStr _at_t3081 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": dup-after-drop of '", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3081); _tr_str_release(_at_t3081); });
                }
#line 4262 "src/mir.tr"
                List_TrStr_append(dup_buf, p);
            } else if (_t3080.tag == MirStmt_MDrop) {
                __auto_type p = _t3080.data.MDrop.place;
#line 4264 "src/mir.tr"
                if ((!LiveSet_has(owned_rc, p))) {
#line 4265 "src/mir.tr"
                    ({ TrStr _at_t3082 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": drop of non-owned '", 21LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3082); _tr_str_release(_at_t3082); });
                } else if ((!LiveSet_has(st, p))) {
#line 4267 "src/mir.tr"
                    ({ TrStr _at_t3083 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": double-drop or drop-before-init of '", 38LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (p)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3083); _tr_str_release(_at_t3083); });
                } else {
#line 4269 "src/mir.tr"
                    LiveSet__tr_fn_remove(st, p);
                }
            } else if (_t3080.tag == MirStmt_MDeclare) {
                __auto_type p = _t3080.data.MDeclare.place;
__auto_type val = _t3080.data.MDeclare.value;
#line 4271 "src/mir.tr"
                List_TrStr* cons = (void*)List_TrStr_new();
#line 4272 "src/mir.tr"
                List_TrStr* borr = (void*)List_TrStr_new();
#line 4273 "src/mir.tr"
                _perceus_val_uses(val, sum, pf->rc_places, cons, borr);
#line 4274 "src/mir.tr"
                long long bbi = 0LL;
#line 4275 "src/mir.tr"
                while ((bbi < borr->len)) {
#line 4276 "src/mir.tr"
                    TrStr bn = List_TrStr_get(borr, bbi);
#line 4277 "src/mir.tr"
                    if ((LiveSet_has(owned_rc, bn) && (!LiveSet_has(st, bn)))) {
#line 4278 "src/mir.tr"
                        ({ TrStr _at_t3086 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": use-after-drop (borrow) of '", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (bn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3086); _tr_str_release(_at_t3086); });
                    }
#line 4279 "src/mir.tr"
                    bbi = (bbi + 1LL);
                    _tr_str_release(bn);
                }
#line 4280 "src/mir.tr"
                long long cci = 0LL;
#line 4281 "src/mir.tr"
                while ((cci < cons->len)) {
#line 4282 "src/mir.tr"
                    TrStr cn = List_TrStr_get(cons, cci);
#line 4283 "src/mir.tr"
                    if (LiveSet_has(owned_rc, cn)) {
#line 4284 "src/mir.tr"
                        if ((!LiveSet_has(st, cn))) {
#line 4285 "src/mir.tr"
                            ({ TrStr _at_t3087 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": use-after-drop (consume) of '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3087); _tr_str_release(_at_t3087); });
                        } else if ((!_take_one_dup(dup_buf, cn))) {
#line 4287 "src/mir.tr"
                            LiveSet__tr_fn_remove(st, cn);
                        }
                    }
#line 4288 "src/mir.tr"
                    cci = (cci + 1LL);
                    _tr_str_release(cn);
                }
#line 4289 "src/mir.tr"
                { void* _cln_t3089 = (void*)((void*)List_TrStr_new()); void* _clo_t3089 = (void*)(dup_buf); dup_buf = (List_TrStr*)_cln_t3089; _tr_drop_val(_clo_t3089, ({ static const _TrDropDesc _tdd_t3088 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t3088; })); }
#line 4290 "src/mir.tr"
                if (LiveSet_has(owned_rc, p)) {
#line 4291 "src/mir.tr"
                    bool _pa = LiveSet_add(st, p);
                }
                List_TrStr_free(cons);
                List_TrStr_free(borr);
            } else if (_t3080.tag == MirStmt_MAssign) {
                __auto_type p = _t3080.data.MAssign.place;
__auto_type val = _t3080.data.MAssign.value;
#line 4293 "src/mir.tr"
                List_TrStr* cons = (void*)List_TrStr_new();
#line 4294 "src/mir.tr"
                List_TrStr* borr = (void*)List_TrStr_new();
#line 4295 "src/mir.tr"
                _perceus_val_uses(val, sum, pf->rc_places, cons, borr);
#line 4296 "src/mir.tr"
                long long bbi = 0LL;
#line 4297 "src/mir.tr"
                while ((bbi < borr->len)) {
#line 4298 "src/mir.tr"
                    TrStr bn = List_TrStr_get(borr, bbi);
#line 4299 "src/mir.tr"
                    if ((LiveSet_has(owned_rc, bn) && (!LiveSet_has(st, bn)))) {
#line 4300 "src/mir.tr"
                        ({ TrStr _at_t3092 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": use-after-drop (borrow) of '", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (bn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3092); _tr_str_release(_at_t3092); });
                    }
#line 4301 "src/mir.tr"
                    bbi = (bbi + 1LL);
                    _tr_str_release(bn);
                }
#line 4302 "src/mir.tr"
                long long cci = 0LL;
#line 4303 "src/mir.tr"
                while ((cci < cons->len)) {
#line 4304 "src/mir.tr"
                    TrStr cn = List_TrStr_get(cons, cci);
#line 4305 "src/mir.tr"
                    if (LiveSet_has(owned_rc, cn)) {
#line 4306 "src/mir.tr"
                        if ((!LiveSet_has(st, cn))) {
#line 4307 "src/mir.tr"
                            ({ TrStr _at_t3093 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": use-after-drop (consume) of '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3093); _tr_str_release(_at_t3093); });
                        } else if ((!_take_one_dup(dup_buf, cn))) {
#line 4309 "src/mir.tr"
                            LiveSet__tr_fn_remove(st, cn);
                        }
                    }
#line 4310 "src/mir.tr"
                    cci = (cci + 1LL);
                    _tr_str_release(cn);
                }
#line 4311 "src/mir.tr"
                { void* _cln_t3095 = (void*)((void*)List_TrStr_new()); void* _clo_t3095 = (void*)(dup_buf); dup_buf = (List_TrStr*)_cln_t3095; _tr_drop_val(_clo_t3095, ({ static const _TrDropDesc _tdd_t3094 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t3094; })); }
#line 4312 "src/mir.tr"
                if (LiveSet_has(owned_rc, p)) {
#line 4313 "src/mir.tr"
                    bool _pa2 = LiveSet_add(st, p);
                }
                List_TrStr_free(cons);
                List_TrStr_free(borr);
            } else if (_t3080.tag == MirStmt_MEval) {
                __auto_type val = _t3080.data.MEval.value;
#line 4315 "src/mir.tr"
                List_TrStr* cons = (void*)List_TrStr_new();
#line 4316 "src/mir.tr"
                List_TrStr* borr = (void*)List_TrStr_new();
#line 4317 "src/mir.tr"
                _perceus_expr_uses(val, sum, pf->rc_places, cons, borr);
#line 4318 "src/mir.tr"
                long long bbi = 0LL;
#line 4319 "src/mir.tr"
                while ((bbi < borr->len)) {
#line 4320 "src/mir.tr"
                    TrStr bn = List_TrStr_get(borr, bbi);
#line 4321 "src/mir.tr"
                    if ((LiveSet_has(owned_rc, bn) && (!LiveSet_has(st, bn)))) {
#line 4322 "src/mir.tr"
                        ({ TrStr _at_t3098 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": use-after-drop (borrow) of '", 30LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (bn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3098); _tr_str_release(_at_t3098); });
                    }
#line 4323 "src/mir.tr"
                    bbi = (bbi + 1LL);
                    _tr_str_release(bn);
                }
#line 4324 "src/mir.tr"
                long long cci = 0LL;
#line 4325 "src/mir.tr"
                while ((cci < cons->len)) {
#line 4326 "src/mir.tr"
                    TrStr cn = List_TrStr_get(cons, cci);
#line 4327 "src/mir.tr"
                    if (LiveSet_has(owned_rc, cn)) {
#line 4328 "src/mir.tr"
                        if ((!LiveSet_has(st, cn))) {
#line 4329 "src/mir.tr"
                            ({ TrStr _at_t3099 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": use-after-drop (consume) of '", 31LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (cn)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3099); _tr_str_release(_at_t3099); });
                        } else if ((!_take_one_dup(dup_buf, cn))) {
#line 4331 "src/mir.tr"
                            LiveSet__tr_fn_remove(st, cn);
                        }
                    }
#line 4332 "src/mir.tr"
                    cci = (cci + 1LL);
                    _tr_str_release(cn);
                }
#line 4333 "src/mir.tr"
                { void* _cln_t3101 = (void*)((void*)List_TrStr_new()); void* _clo_t3101 = (void*)(dup_buf); dup_buf = (List_TrStr*)_cln_t3101; _tr_drop_val(_clo_t3101, ({ static const _TrDropDesc _tdd_t3100 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t3100; })); }
                List_TrStr_free(cons);
                List_TrStr_free(borr);
            }
#line 4334 "src/mir.tr"
            si = (si + 1LL);
        }
#line 4336 "src/mir.tr"
        List_TrStr* tcons = (void*)List_TrStr_new();
#line 4337 "src/mir.tr"
        List_TrStr* tborr = (void*)List_TrStr_new();
#line 4338 "src/mir.tr"
        bool is_exit = false;
#line 4339 "src/mir.tr"
        __auto_type _t3104 = _TR_PTR_DEREF(blk->term);
        if (_t3104.tag == MirTerm_TReturn) {
            __auto_type rv = _t3104.data.TReturn.value;
#line 4341 "src/mir.tr"
            is_exit = true;
#line 4342 "src/mir.tr"
            _perceus_val_uses(rv, sum, pf->rc_places, tcons, tborr);
        } else if (_t3104.tag == MirTerm_TRaise) {
            __auto_type rv = _t3104.data.TRaise.value;
#line 4344 "src/mir.tr"
            is_exit = true;
#line 4345 "src/mir.tr"
            _perceus_val_uses(rv, sum, pf->rc_places, tcons, tborr);
        } else if (_t3104.tag == MirTerm_TReturnVoid) {
#line 4347 "src/mir.tr"
            is_exit = true;
        } else if (_t3104.tag == MirTerm_TBranch) {
            __auto_type cond = _t3104.data.TBranch.cond;
#line 4349 "src/mir.tr"
            _perceus_expr_uses(cond, sum, pf->rc_places, tcons, tborr);
        } else if (_t3104.tag == MirTerm_TUnwindBranch) {
            __auto_type expr = _t3104.data.TUnwindBranch.expr;
#line 4351 "src/mir.tr"
            _perceus_expr_uses(expr, sum, pf->rc_places, tcons, tborr);
        } else if (1) {
            __auto_type _ = _t3104;
            /* pass */
        }
#line 4354 "src/mir.tr"
        long long tbi = 0LL;
#line 4355 "src/mir.tr"
        while ((tbi < tborr->len)) {
#line 4356 "src/mir.tr"
            TrStr tb = List_TrStr_get(tborr, tbi);
#line 4357 "src/mir.tr"
            if ((LiveSet_has(owned_rc, tb) && (!LiveSet_has(st, tb)))) {
#line 4358 "src/mir.tr"
                if ((!is_exit)) {
#line 4359 "src/mir.tr"
                    ({ TrStr _at_t3105 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": term use-after-drop (borrow) of '", 35LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tb)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3105); _tr_str_release(_at_t3105); });
                }
            }
#line 4360 "src/mir.tr"
            tbi = (tbi + 1LL);
            _tr_str_release(tb);
        }
#line 4361 "src/mir.tr"
        long long tci = 0LL;
#line 4362 "src/mir.tr"
        while ((tci < tcons->len)) {
#line 4363 "src/mir.tr"
            TrStr tc = List_TrStr_get(tcons, tci);
#line 4364 "src/mir.tr"
            if (LiveSet_has(owned_rc, tc)) {
#line 4365 "src/mir.tr"
                if ((!LiveSet_has(st, tc))) {
#line 4366 "src/mir.tr"
                    ({ TrStr _at_t3106 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": term use-after-drop (consume) of '", 36LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (tc)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3106); _tr_str_release(_at_t3106); });
                } else if ((!_take_one_dup(dup_buf, tc))) {
#line 4368 "src/mir.tr"
                    LiveSet__tr_fn_remove(st, tc);
                }
            }
#line 4369 "src/mir.tr"
            tci = (tci + 1LL);
            _tr_str_release(tc);
        }
#line 4371 "src/mir.tr"
        if (is_exit) {
#line 4372 "src/mir.tr"
            if ((st->items->len > 0LL)) {
#line 4373 "src/mir.tr"
                ({ __auto_type _ord_t3107 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("bb", 2LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": leak at exit ", 15LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t3108 = (({ TrStr _tr_cl = (_ord_t3107); TrStr _tr_cr = (set_str(st->items)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); List_TrStr_append(errs, _at_t3108); _tr_str_release(_at_t3108); });
            }
        } else {
#line 4375 "src/mir.tr"
            List_i64* sl = (void*)List_i64_new();
#line 4376 "src/mir.tr"
            __auto_type _t3110 = _TR_PTR_DEREF(blk->term);
            if (_t3110.tag == MirTerm_TGoto) {
                __auto_type t = _t3110.data.TGoto.target;
                List_i64_append(sl, t);
            } else if (_t3110.tag == MirTerm_TBranch) {
                __auto_type t = _t3110.data.TBranch.t;
__auto_type e = _t3110.data.TBranch.e;
#line 4379 "src/mir.tr"
                List_i64_append(sl, t);
#line 4380 "src/mir.tr"
                List_i64_append(sl, e);
            } else if (_t3110.tag == MirTerm_TUnwindBranch) {
                __auto_type ok_b = _t3110.data.TUnwindBranch.ok_bb;
__auto_type err_b = _t3110.data.TUnwindBranch.err_bb;
#line 4382 "src/mir.tr"
                List_i64_append(sl, ok_b);
#line 4383 "src/mir.tr"
                List_i64_append(sl, err_b);
            } else if (1) {
                __auto_type _ = _t3110;
                /* pass */
            }
#line 4385 "src/mir.tr"
            long long sci = 0LL;
#line 4386 "src/mir.tr"
            while ((sci < sl->len)) {
#line 4387 "src/mir.tr"
                long long sc = List_i64_get(sl, sci);
#line 4388 "src/mir.tr"
                if (((sc >= 0LL) && (sc < n))) {
#line 4389 "src/mir.tr"
                    LiveSet* edge_st = LiveSet_clone(st);
#line 4390 "src/mir.tr"
                    long long eidx = _perceus_find_edge_drop(pf, bi, sc);
#line 4391 "src/mir.tr"
                    if ((eidx >= 0LL)) {
#line 4392 "src/mir.tr"
                        PerceusEdgeDrop* ed = ((PerceusEdgeDrop*)List_ptr_get(pf->edge_drops, eidx));
#line 4393 "src/mir.tr"
                        long long edi = 0LL;
#line 4394 "src/mir.tr"
                        while ((edi < ed->places->len)) {
#line 4395 "src/mir.tr"
                            TrStr ep = List_TrStr_get(ed->places, edi);
#line 4396 "src/mir.tr"
                            if ((!LiveSet_has(edge_st, ep))) {
#line 4397 "src/mir.tr"
                                ({ __auto_type _ord_t3111 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("edge bb", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("->bb", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t3112 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t3111); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sc)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": double-drop of '", 18LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (ep)); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("'", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3112); _tr_str_release(_at_t3112); });
                            } else {
#line 4399 "src/mir.tr"
                                LiveSet__tr_fn_remove(edge_st, ep);
                            }
#line 4400 "src/mir.tr"
                            edi = (edi + 1LL);
                            _tr_str_release(ep);
                        }
                    }
#line 4401 "src/mir.tr"
                    if ((!List_bool_get(entry_seen, sc))) {
#line 4402 "src/mir.tr"
                        List_bool_set(entry_seen, sc, true);
#line 4403 "src/mir.tr"
                        LiveSet_set_to(((LiveSet*)List_ptr_get(entry_state, sc)), edge_st);
#line 4404 "src/mir.tr"
                        List_i64_append(work, sc);
                    } else if ((!LiveSet_equals(((LiveSet*)List_ptr_get(entry_state, sc)), edge_st))) {
#line 4406 "src/mir.tr"
                        ({ __auto_type _ord_t3113 = (({ TrStr _tr_cl = (({ TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(bi)))); TrStr _tr_cres = _tr_strx_concatv((_tr_str_lit_len("edge bb", 7LL)), _tr_cr); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len("->bb", 4LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t3114 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t3113); TrStr _tr_cr = (_tr_str_wrap(_tr_int_to_str((long long)(sc)))); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(": unbalanced join (got ", 23LL))); _tr_str_release(_tr_cl); _tr_cres; })); __auto_type _ord_t3115 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t3114); TrStr _tr_cr = (set_str(edge_st->items)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(", expected ", 11LL))); _tr_str_release(_tr_cl); _tr_cres; })); TrStr _at_t3116 = (({ TrStr _tr_cl = (({ TrStr _tr_cl = (_ord_t3115); TrStr _tr_cr = (set_str(((LiveSet*)List_ptr_get(entry_state, sc))->items)); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, _tr_cr); _tr_str_release(_tr_cl); _tr_str_release(_tr_cr); _tr_cres; })); TrStr _tr_cres = _tr_strx_concatv_fresh(_tr_cl, (_tr_str_lit_len(")", 1LL))); _tr_str_release(_tr_cl); _tr_cres; })); List_TrStr_append(errs, _at_t3116); _tr_str_release(_at_t3116); });
                    }
                    _tr_obj_release(edge_st, _trdrop_LiveSet);
                }
#line 4407 "src/mir.tr"
                sci = (sci + 1LL);
            }
            List_i64_free(sl);
        }
        _tr_obj_release(st, _trdrop_LiveSet);
        List_TrStr_free(dup_buf);
        List_TrStr_free(tcons);
        List_TrStr_free(tborr);
    }
#line 4409 "src/mir.tr"
    _tr_obj_release(owned_rc, _trdrop_LiveSet);
    List_bool_free(entry_seen);
    List_ptr_free_obj(entry_state, _trdrop_LiveSet);
    List_i64_free(work);
    return errs;
}

__attribute__((hot)) PerceusProgram* perceus_program(MirProgram* mp, MirSummary* sum) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 4412 "src/mir.tr"
    PerceusProgram* pp = ((PerceusProgram*)_tr_obj_alloc(sizeof(PerceusProgram)));
#line 4413 "src/mir.tr"
    { void* _cfn_t3119 = (void*)((void*)List_ptr_new()); void* _cfo_t3119 = (void*)(pp->functions); pp->functions = (List_ptr*)_cfn_t3119; _tr_ar_coll(_cfo_t3119, ({ static const _TrDropDesc _tdd_t3117 = {_TR_DK_OBJ, 0, _trdrop_PerceusFunction}; static const _TrDropDesc _tdd_t3118 = {_TR_DK_LIST_PTR, &_tdd_t3117, 0}; &_tdd_t3118; })); }
#line 4414 "src/mir.tr"
    pp->total_fns = 0LL;
#line 4415 "src/mir.tr"
    pp->non_total_fns = 0LL;
#line 4416 "src/mir.tr"
    pp->total_dups = 0LL;
#line 4417 "src/mir.tr"
    pp->total_drops = 0LL;
#line 4418 "src/mir.tr"
    pp->total_edge_drops = 0LL;
#line 4419 "src/mir.tr"
    pp->total_err_edge_drops = 0LL;
#line 4420 "src/mir.tr"
    pp->total_last_use_moves = 0LL;
#line 4421 "src/mir.tr"
    pp->total_violations = 0LL;
#line 4422 "src/mir.tr"
    long long i = 0LL;
#line 4423 "src/mir.tr"
    while ((i < mp->functions->len)) {
#line 4424 "src/mir.tr"
        MirFunction* mf = ((MirFunction*)List_ptr_get(mp->functions, i));
#line 4425 "src/mir.tr"
        PerceusFunction* pf = perceus_insert_fn(mf, sum);
#line 4426 "src/mir.tr"
        { void* _cfn_t3121 = (void*)(verify_perceus_fn(pf, sum)); void* _cfo_t3121 = (void*)(pf->violations); pf->violations = (List_TrStr*)_cfn_t3121; _tr_ar_coll(_cfo_t3121, ({ static const _TrDropDesc _tdd_t3120 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t3120; })); }
#line 4427 "src/mir.tr"
        if (pf->total) {
#line 4427 "src/mir.tr"
            pp->total_fns = (pp->total_fns + 1LL);
        } else {
#line 4428 "src/mir.tr"
            pp->non_total_fns = (pp->non_total_fns + 1LL);
        }
#line 4429 "src/mir.tr"
        pp->total_dups = (pp->total_dups + pf->n_dups);
#line 4430 "src/mir.tr"
        pp->total_drops = (pp->total_drops + pf->n_drops);
#line 4431 "src/mir.tr"
        pp->total_edge_drops = (pp->total_edge_drops + pf->n_edge_drops);
#line 4432 "src/mir.tr"
        pp->total_err_edge_drops = (pp->total_err_edge_drops + pf->n_err_edge_drops);
#line 4433 "src/mir.tr"
        pp->total_last_use_moves = (pp->total_last_use_moves + pf->n_last_use_moves);
#line 4434 "src/mir.tr"
        pp->total_violations = (pp->total_violations + pf->violations->len);
#line 4435 "src/mir.tr"
        List_ptr_append(pp->functions, _tr_obj_retain(pf));
#line 4436 "src/mir.tr"
        i = (i + 1LL);
        _tr_obj_release(pf, _trdrop_PerceusFunction);
    }
#line 4437 "src/mir.tr"
    return pp;
}

__attribute__((hot)) TrStr dump_perceus(PerceusProgram* pp) {
#line 4440 "src/mir.tr"
    StringBuilder* sb = StringBuilder_init(65536LL);
#line 4441 "src/mir.tr"
    long long fi = 0LL;
#line 4442 "src/mir.tr"
    while ((fi < pp->functions->len)) {
#line 4443 "src/mir.tr"
        PerceusFunction* pf = ((PerceusFunction*)List_ptr_get(pp->functions, fi));
#line 4444 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len("fn ", 3LL));
#line 4445 "src/mir.tr"
        StringBuilder_append(sb, pf->name);
#line 4446 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" [rc=", 5LL));
#line 4447 "src/mir.tr"
        ({ TrStr _sbt_t3122 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->rc_places->items->len)))); StringBuilder_append(sb, _sbt_t3122); _tr_str_release(_sbt_t3122); });
#line 4448 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" dups=", 6LL));
#line 4449 "src/mir.tr"
        ({ TrStr _sbt_t3123 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_dups)))); StringBuilder_append(sb, _sbt_t3123); _tr_str_release(_sbt_t3123); });
#line 4450 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" drops=", 7LL));
#line 4451 "src/mir.tr"
        ({ TrStr _sbt_t3124 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_drops)))); StringBuilder_append(sb, _sbt_t3124); _tr_str_release(_sbt_t3124); });
#line 4452 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" edge_drops=", 12LL));
#line 4453 "src/mir.tr"
        ({ TrStr _sbt_t3125 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_edge_drops)))); StringBuilder_append(sb, _sbt_t3125); _tr_str_release(_sbt_t3125); });
#line 4454 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" err_drops=", 11LL));
#line 4455 "src/mir.tr"
        ({ TrStr _sbt_t3126 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_err_edge_drops)))); StringBuilder_append(sb, _sbt_t3126); _tr_str_release(_sbt_t3126); });
#line 4456 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len(" moves=", 7LL));
#line 4457 "src/mir.tr"
        ({ TrStr _sbt_t3127 = (_tr_str_wrap(_tr_int_to_str((long long)(pf->n_last_use_moves)))); StringBuilder_append(sb, _sbt_t3127); _tr_str_release(_sbt_t3127); });
#line 4458 "src/mir.tr"
        StringBuilder_append(sb, _tr_str_lit_len("]:\n", 3LL));
#line 4459 "src/mir.tr"
        long long bi = 0LL;
#line 4460 "src/mir.tr"
        while ((bi < pf->blocks->len)) {
#line 4461 "src/mir.tr"
            PerceusBlock* blk = ((PerceusBlock*)List_ptr_get(pf->blocks, bi));
#line 4462 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("  bb", 4LL));
#line 4463 "src/mir.tr"
            ({ TrStr _sbt_t3128 = (_tr_str_wrap(_tr_int_to_str((long long)(blk->id)))); StringBuilder_append(sb, _sbt_t3128); _tr_str_release(_sbt_t3128); });
#line 4464 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len(":\n", 2LL));
#line 4465 "src/mir.tr"
            long long si = 0LL;
#line 4466 "src/mir.tr"
            while ((si < blk->stmts->len)) {
#line 4467 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len("    ", 4LL));
#line 4468 "src/mir.tr"
                ({ TrStr _sbt_t3129 = (stmt_str(((MirStmt*)List_ptr_get(blk->stmts, si)))); StringBuilder_append(sb, _sbt_t3129); _tr_str_release(_sbt_t3129); });
#line 4469 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len("\n", 1LL));
#line 4470 "src/mir.tr"
                si = (si + 1LL);
            }
#line 4471 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("    ", 4LL));
#line 4472 "src/mir.tr"
            ({ TrStr _sbt_t3130 = (term_str(blk->term)); StringBuilder_append(sb, _sbt_t3130); _tr_str_release(_sbt_t3130); });
#line 4473 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\n", 1LL));
#line 4474 "src/mir.tr"
            bi = (bi + 1LL);
        }
#line 4475 "src/mir.tr"
        long long ei = 0LL;
#line 4476 "src/mir.tr"
        while ((ei < pf->edge_drops->len)) {
#line 4477 "src/mir.tr"
            PerceusEdgeDrop* ed = ((PerceusEdgeDrop*)List_ptr_get(pf->edge_drops, ei));
#line 4478 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("  ; edge bb", 11LL));
#line 4479 "src/mir.tr"
            ({ TrStr _sbt_t3131 = (_tr_str_wrap(_tr_int_to_str((long long)(ed->from_bb)))); StringBuilder_append(sb, _sbt_t3131); _tr_str_release(_sbt_t3131); });
#line 4480 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("->bb", 4LL));
#line 4481 "src/mir.tr"
            ({ TrStr _sbt_t3132 = (_tr_str_wrap(_tr_int_to_str((long long)(ed->to_bb)))); StringBuilder_append(sb, _sbt_t3132); _tr_str_release(_sbt_t3132); });
#line 4482 "src/mir.tr"
            if (ed->is_err_edge) {
#line 4482 "src/mir.tr"
                StringBuilder_append(sb, _tr_str_lit_len(" [err]", 6LL));
            }
#line 4483 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len(" drop ", 6LL));
#line 4484 "src/mir.tr"
            ({ TrStr _sbt_t3133 = (set_str(ed->places)); StringBuilder_append(sb, _sbt_t3133); _tr_str_release(_sbt_t3133); });
#line 4485 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\n", 1LL));
#line 4486 "src/mir.tr"
            ei = (ei + 1LL);
        }
#line 4487 "src/mir.tr"
        long long vi = 0LL;
#line 4488 "src/mir.tr"
        while ((vi < pf->violations->len)) {
#line 4489 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("  ; [VIOLATION] ", 16LL));
#line 4490 "src/mir.tr"
            ({ TrStr _sbt_t3134 = (List_TrStr_get(pf->violations, vi)); StringBuilder_append(sb, _sbt_t3134); _tr_str_release(_sbt_t3134); });
#line 4491 "src/mir.tr"
            StringBuilder_append(sb, _tr_str_lit_len("\n", 1LL));
#line 4492 "src/mir.tr"
            vi = (vi + 1LL);
        }
#line 4493 "src/mir.tr"
        fi = (fi + 1LL);
    }
#line 4494 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len("; Perceus summary: ", 19LL));
#line 4495 "src/mir.tr"
    ({ TrStr _sbt_t3135 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->functions->len)))); StringBuilder_append(sb, _sbt_t3135); _tr_str_release(_sbt_t3135); });
#line 4496 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" functions, ", 12LL));
#line 4497 "src/mir.tr"
    ({ TrStr _sbt_t3136 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->total_fns)))); StringBuilder_append(sb, _sbt_t3136); _tr_str_release(_sbt_t3136); });
#line 4498 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" total, ", 8LL));
#line 4499 "src/mir.tr"
    ({ TrStr _sbt_t3137 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->non_total_fns)))); StringBuilder_append(sb, _sbt_t3137); _tr_str_release(_sbt_t3137); });
#line 4500 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" non-total, ", 12LL));
#line 4501 "src/mir.tr"
    ({ TrStr _sbt_t3138 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->total_dups)))); StringBuilder_append(sb, _sbt_t3138); _tr_str_release(_sbt_t3138); });
#line 4502 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" dups, ", 7LL));
#line 4503 "src/mir.tr"
    ({ TrStr _sbt_t3139 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->total_drops)))); StringBuilder_append(sb, _sbt_t3139); _tr_str_release(_sbt_t3139); });
#line 4504 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" drops, ", 8LL));
#line 4505 "src/mir.tr"
    ({ TrStr _sbt_t3140 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->total_edge_drops)))); StringBuilder_append(sb, _sbt_t3140); _tr_str_release(_sbt_t3140); });
#line 4506 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" edge_drops (", 13LL));
#line 4507 "src/mir.tr"
    ({ TrStr _sbt_t3141 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->total_err_edge_drops)))); StringBuilder_append(sb, _sbt_t3141); _tr_str_release(_sbt_t3141); });
#line 4508 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" err), ", 7LL));
#line 4509 "src/mir.tr"
    ({ TrStr _sbt_t3142 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->total_last_use_moves)))); StringBuilder_append(sb, _sbt_t3142); _tr_str_release(_sbt_t3142); });
#line 4510 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" moves, ", 8LL));
#line 4511 "src/mir.tr"
    ({ TrStr _sbt_t3143 = (_tr_str_wrap(_tr_int_to_str((long long)(pp->total_violations)))); StringBuilder_append(sb, _sbt_t3143); _tr_str_release(_sbt_t3143); });
#line 4512 "src/mir.tr"
    StringBuilder_append(sb, _tr_str_lit_len(" violations\n", 12LL));
#line 4513 "src/mir.tr"
    return ({ StringObj* _uf_t3144 = (StringBuilder_to_string(sb)); __auto_type _wr = (StringObj_as_str(_uf_t3144)); { if (_uf_t3144) { if (_uf_t3144->data) _tr_free(_uf_t3144->data); _tr_free(_uf_t3144); } } _wr; });
}

__attribute__((hot)) bool perceus_drops_place(PerceusFunction* pf, TrStr name) {
#line 4517 "src/mir.tr"
    long long bi = 0LL;
#line 4518 "src/mir.tr"
    while ((bi < pf->blocks->len)) {
#line 4519 "src/mir.tr"
        PerceusBlock* blk = ((PerceusBlock*)List_ptr_get(pf->blocks, bi));
#line 4520 "src/mir.tr"
        long long si = 0LL;
#line 4521 "src/mir.tr"
        while ((si < blk->stmts->len)) {
#line 4522 "src/mir.tr"
            __auto_type _t3145 = _TR_PTR_DEREF(((MirStmt*)List_ptr_get(blk->stmts, si)));
            if (_t3145.tag == MirStmt_MDrop) {
                __auto_type p = _t3145.data.MDrop.place;
#line 4524 "src/mir.tr"
                if (_tr_str_eqv((p), (name))) {
#line 4524 "src/mir.tr"
                    return true;
                }
            } else if (1) {
                __auto_type _ = _t3145;
                /* pass */
            }
#line 4526 "src/mir.tr"
            si = (si + 1LL);
        }
#line 4527 "src/mir.tr"
        bi = (bi + 1LL);
    }
#line 4528 "src/mir.tr"
    long long ei = 0LL;
#line 4529 "src/mir.tr"
    while ((ei < pf->edge_drops->len)) {
#line 4530 "src/mir.tr"
        if (set_contains(((PerceusEdgeDrop*)List_ptr_get(pf->edge_drops, ei))->places, name)) {
#line 4530 "src/mir.tr"
            return true;
        }
#line 4531 "src/mir.tr"
        ei = (ei + 1LL);
    }
#line 4532 "src/mir.tr"
    return false;
}

__attribute__((hot)) PerceusFunction* perceus_fn_info(HirFunction* hf, MirSummary* sum) {
    size_t _tr_armark __attribute__((cleanup(_tr_ar_cleanup))) = _tr_ar_mark();
#line 4535 "src/mir.tr"
    MirFunction* mf = lower_function_total(hf);
#line 4536 "src/mir.tr"
    PerceusFunction* pf = perceus_insert_fn(mf, sum);
#line 4537 "src/mir.tr"
    { void* _cfn_t3147 = (void*)(verify_perceus_fn(pf, sum)); void* _cfo_t3147 = (void*)(pf->violations); pf->violations = (List_TrStr*)_cfn_t3147; _tr_ar_coll(_cfo_t3147, ({ static const _TrDropDesc _tdd_t3146 = {_TR_DK_LIST_STR, 0, 0}; &_tdd_t3146; })); }
#line 4538 "src/mir.tr"
    _tr_obj_release(mf, _trdrop_MirFunction);
    return pf;
}

